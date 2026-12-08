/*
 * Bring-up aids for test kernels on the AC8227L units (same method as the AC8257 / UJC201 kernel,
 * drivers/misc/librehu/bringup_reboot.c of android_kernel_autochips_ac8257_4.9).
 *
 * Inactive unless "ac8227l_bringup.enable=1" (or retry / oneshot below) is on the command line: the
 * CI adds it to recovery_test_ac8227l.img only, so boot_ac8227l.img (daily kernel) is not affected.
 *
 * Why: the LK of these units (V1.1.21R7 lk.img, boot mode selection) starts the RECOVERY partition
 * when, in this order,
 *   1. the RTC recovery flag is set (RTC_PDN1 bits 4-5 = 1, set by "reboot recovery" in arch_reset);
 *      the LK only reads it and nothing in this kernel clears it;
 *   2. the MetaZone boot counter 0x101A2 (INTO_RECOVERY_COUNT) is above 4; the LK adds 1 at each
 *      boot and the stock Android (Jancar settings app) sets it back to 0 once booted;
 *   3. the MISC partition starts with "boot-recovery" (bootloader message; Android writes it when
 *      it wants recovery).
 * None of these depends on how the previous boot ended. With a test kernel in RECOVERY, any of them
 * left set means: test kernel crashes, LK starts it again, and so on, and the only way out
 * (preloader FASTBOOT handshake after a power cut) loses the RAM, so the log of the crash too.
 *
 * So, when active, this file:
 *   - clears the three requests early (RTC flag at the late initcall, counter and MISC as soon as
 *     the MetaZone and the eMMC answer): a crash of the test kernel then ends in a normal boot of
 *     BOOTIMG (stock kernel), whose /proc/last_kmsg (MTK RAM console) and /sys/fs/pstore hold the
 *     log of the test kernel;
 *   - panics "panic_secs" seconds after boot (CONFIG_AC8227L_BRINGUP_PANIC_SECS, 0 = never), so a
 *     test kernel stuck in userspace (black screen, no adb) also reboots with its log kept
 *     (CONFIG_PANIC_TIMEOUT=1: warm reset by the watchdog, the DRAM keeps its content);
 *   - turns restarts asked by userspace into that panic ("intercept_reboot"): Android rebooting
 *     itself into recovery would otherwise start the test kernel again. Power-off is left alone.
 *
 * Other modes (command line):
 *   ac8227l_bringup.retry=1      the requests are left set until the boot has lasted "retry_secs"
 *                                (default 90): a boot that hangs before then starts the test kernel
 *                                again, which then shows the log of the failed boot. Loops until one
 *                                boot lasts retry_secs; way out: FASTBOOT handshake, then flash
 *                                misc-zero.img and the stock recovery, and cut the power (the RTC
 *                                flag lives in the RTC domain).
 *   ac8227l_bringup.oneshot=1    for a test kernel in BOOTIMG: writes "boot-recovery" into MISC
 *                                early and keeps it there, so whatever ends the boot (timed panic,
 *                                hang, power cut) the next boot starts RECOVERY, which must hold a
 *                                kernel known to boot (a recovery_test image of a good build, which
 *                                clears the request again).
 *
 * At run time, as root, in /sys/module/ac8227l_bringup/parameters/:
 *   panic_secs        write N: timed panic N seconds from now (0 disarms it); read: last value set
 *   time_left         read only: seconds before the timed panic, 0 when disarmed
 *   intercept_reboot  1: restarts become a panic; 0: normal restarts ("adb reboot bootloader")
 *   enable, retry, retry_secs, oneshot: read only, as given on the command line
 *
 * This program is free software; you can redistribute it and/or modify it under the terms of the
 * GNU General Public License version 2 as published by the Free Software Foundation.
 */
#include <linux/blkdev.h>
#include <linux/buffer_head.h>
#include <linux/fs.h>
#include <linux/genhd.h>
#include <linux/init.h>
#include <linux/jiffies.h>
#include <linux/kernel.h>
#include <linux/major.h>
#include <linux/moduleparam.h>
#include <linux/notifier.h>
#include <linux/reboot.h>
#include <linux/string.h>
#include <linux/workqueue.h>
#include <mt-plat/mtk_rtc.h>
#include "metazone/metazone.h"
#include "metazone/metazone_ioctl.h"

#define EMMC_DEVT		MKDEV(MMC_BLOCK_MAJOR, 0)	/* mmcblk0 */
#define MISC_VOLNAME		"MISC"				/* GPT name, upper case on these units */
#define BCB_COMMAND_SIZE	32				/* struct bootloader_message.command */
#define MZ_RECOVERY_COUNT_IDX	(MZ_WR_IDX_START + 0x1a2)	/* 0x101A2, INTO_RECOVERY_COUNT */
#define EARLY_TRIES		15				/* MISC / MetaZone: every 2 s for 30 s */

static bool bu_enable;
static bool bu_retry;
static bool bu_oneshot;
static int bu_retry_secs = 90;
static int bu_panic_secs = CONFIG_AC8227L_BRINGUP_PANIC_SECS;
static bool bu_intercept_reboot = true;
static bool bu_ready;			/* set by the late initcall, when active */
static unsigned long bu_panic_deadline;	/* jiffies, valid while the work is pending */

static inline bool bu_active(void)
{
	return bu_enable || bu_retry || bu_oneshot;
}

/*
 * MISC sector 0, command field. set: write "boot-recovery" (unless already there); !set: clear an
 * AOSP command ("boot-recovery", "boot-bootloader"...), leave anything else ("bootonce-bootloader"
 * of the patched LK, garbage). Returns false if the eMMC or the partition is not there yet.
 */
static bool bu_misc_command(bool set)
{
	struct disk_part_iter piter;
	struct hd_struct *part;
	struct block_device *bdev = NULL;
	struct buffer_head *bh;
	struct gendisk *disk;
	int partno;

	disk = get_gendisk(EMMC_DEVT, &partno);
	if (!disk)
		return false;
	disk_part_iter_init(&piter, disk, 0);
	while ((part = disk_part_iter_next(&piter))) {
		if (part->info && !strcmp((char *)part->info->volname, MISC_VOLNAME)) {
			bdev = bdget(part_devt(part));
			break;
		}
	}
	disk_part_iter_exit(&piter);
	put_disk(disk);
	if (!bdev)
		return false;
	if (blkdev_get(bdev, FMODE_READ | FMODE_WRITE, NULL))
		return false;	/* blkdev_get() dropped the reference */

	bh = __bread(bdev, 0, 512);
	if (bh) {
		if (set) {
			if (strncmp(bh->b_data, "boot-recovery", BCB_COMMAND_SIZE)) {
				pr_info("ac8227l bring-up: MISC command set to \"boot-recovery\"\n");
				memset(bh->b_data, 0, BCB_COMMAND_SIZE);
				strcpy(bh->b_data, "boot-recovery");
				mark_buffer_dirty(bh);
				sync_dirty_buffer(bh);
			}
		} else if (!strncmp(bh->b_data, "boot-", 5)) {
			pr_info("ac8227l bring-up: clearing MISC command \"%.*s\"\n",
				BCB_COMMAND_SIZE, bh->b_data);
			memset(bh->b_data, 0, BCB_COMMAND_SIZE);
			mark_buffer_dirty(bh);
			sync_dirty_buffer(bh);
		}
		brelse(bh);
	}
	blkdev_put(bdev, FMODE_READ | FMODE_WRITE);
	return bh != NULL;
}

/* Returns false while the MetaZone driver has not read the partition yet. */
static bool bu_counter_clear(void)
{
	unsigned int count = 0;
	unsigned int ret = MetaZone_Read(MZ_RECOVERY_COUNT_IDX, &count);

	if (ret == MZ_NO_INIT)
		return false;
	if (ret != MZ_SUCCESS || !count)	/* no value stored, or already 0 */
		return true;
	pr_info("ac8227l bring-up: LK boot counter (MetaZone 0x101A2) %u -> 0\n", count);
	if (MetaZone_Write(MZ_RECOVERY_COUNT_IDX, 0) == MZ_SUCCESS)
		MetaZone_Flush(1);
	return true;
}

static void bu_rtc_clear(void)
{
	if (rtc_clear_recovery())
		pr_info("ac8227l bring-up: RTC recovery flag cleared\n");
}

/* Clear (or, oneshot, set) the recovery requests; again every 2 s until the eMMC answers. */
static void bu_requests_work_fn(struct work_struct *work)
{
	static int tries;
	static bool misc_done, counter_done;

	if (!misc_done)
		misc_done = bu_misc_command(bu_oneshot);
	if (!counter_done)
		counter_done = bu_counter_clear();
	if ((!misc_done || !counter_done) && ++tries < EARLY_TRIES) {
		schedule_delayed_work(to_delayed_work(work), 2 * HZ);
		return;
	}
	if (!misc_done)
		pr_err("ac8227l bring-up: MISC partition not found, its command is left as is\n");
	if (!counter_done)
		pr_err("ac8227l bring-up: MetaZone not ready, LK boot counter left as is\n");
}

static DECLARE_DELAYED_WORK(bu_requests_work, bu_requests_work_fn);

/* retry: the boot lasted retry_secs, let the next one be a normal boot again. */
static void bu_retry_work_fn(struct work_struct *work)
{
	pr_info("ac8227l bring-up: boot lasted %d s, clearing the recovery requests\n", bu_retry_secs);
	bu_retry = false;
	bu_rtc_clear();
	schedule_delayed_work(&bu_requests_work, 0);
}

static DECLARE_DELAYED_WORK(bu_retry_work, bu_retry_work_fn);

static void bu_panic_work_fn(struct work_struct *work)
{
	panic("ac8227l bring-up: timed panic (%d s), to keep the log in the RAM console", bu_panic_secs);
}

static DECLARE_DELAYED_WORK(bu_panic_work, bu_panic_work_fn);

static void bu_arm(void)
{
	if (bu_panic_secs > 0) {
		bu_panic_deadline = jiffies + bu_panic_secs * HZ;
		mod_delayed_work(system_wq, &bu_panic_work, bu_panic_secs * HZ);
		pr_info("ac8227l bring-up: timed panic in %d s\n", bu_panic_secs);
	} else {
		cancel_delayed_work(&bu_panic_work);
		pr_info("ac8227l bring-up: timed panic disabled\n");
	}
}

static int bu_panic_secs_set(const char *val, const struct kernel_param *kp)
{
	int secs, ret = kstrtoint(val, 0, &secs);

	if (ret)
		return ret;
	if (secs < 0 || secs > INT_MAX / HZ)
		return -EINVAL;
	bu_panic_secs = secs;
	if (bu_ready)		/* from the command line, the initcall arms it */
		bu_arm();
	return 0;
}

static const struct kernel_param_ops bu_panic_secs_ops = {
	.set = bu_panic_secs_set,
	.get = param_get_int,
};
module_param_cb(panic_secs, &bu_panic_secs_ops, &bu_panic_secs, 0644);

static int bu_time_left_get(char *buf, const struct kernel_param *kp)
{
	long left = 0;

	if (delayed_work_pending(&bu_panic_work))
		left = max_t(long, 0, (long)(bu_panic_deadline - jiffies)) / HZ;
	return scnprintf(buf, PAGE_SIZE, "%ld\n", left);
}

static const struct kernel_param_ops bu_time_left_ops = {
	.get = bu_time_left_get,
};
module_param_cb(time_left, &bu_time_left_ops, NULL, 0444);

module_param_named(enable, bu_enable, bool, 0444);
module_param_named(retry, bu_retry, bool, 0444);
module_param_named(retry_secs, bu_retry_secs, int, 0444);
module_param_named(oneshot, bu_oneshot, bool, 0444);
module_param_named(intercept_reboot, bu_intercept_reboot, bool, 0644);

static int bu_reboot_notify(struct notifier_block *nb, unsigned long code, void *cmd)
{
	if (!bu_intercept_reboot || code != SYS_RESTART)
		return NOTIFY_DONE;
	panic("ac8227l bring-up: restart requested (\"%s\"), turned into a panic",
	      cmd ? (char *)cmd : "");
	return NOTIFY_DONE;
}

static struct notifier_block bu_reboot_nb = {
	.notifier_call = bu_reboot_notify,
	.priority = INT_MAX,
};

static int __init ac8227l_bringup_init(void)
{
	if (!bu_active())
		return 0;
	pr_info("ac8227l bring-up: active (retry %d, oneshot %d)\n", bu_retry, bu_oneshot);
	bu_ready = true;
	bu_arm();
	register_reboot_notifier(&bu_reboot_nb);
	if (bu_retry) {
		schedule_delayed_work(&bu_retry_work, max(bu_retry_secs, 1) * HZ);
		pr_info("ac8227l bring-up: recovery requests kept for %d s\n", bu_retry_secs);
		return 0;
	}
	if (!bu_oneshot)
		bu_rtc_clear();
	schedule_delayed_work(&bu_requests_work, 0);
	return 0;
}
late_initcall(ac8227l_bringup_init);
