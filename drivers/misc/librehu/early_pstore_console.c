/*
 * Bring-up aid: copies the kernel log into the pstore console zone from setup_arch() on, right after
 * paging_init(), so that a test kernel dying before the MTK RAM console (console_initcall) and ramoops
 * (postcore_initcall) register still leaves its log, readable from the next (stock) boot in
 * /sys/fs/pstore/console-ramoops*. Port of the AC8257 kernel's early_pstore_console.c to ARM32 / 3.18.
 *
 * Only with "ac8227l_bringup.enable=1" on the command line (recovery_test image of the CI), like the
 * other tools of ac8227l_bringup.c.
 *
 * The zone is written in the persistent_ram format (fs/pstore/ram_core.c, no ECC: ramoops.ecc is 0)
 * where the MediaTek ramoops of this tree puts its first console zone (cprz, the one read back as
 * console-ramoops): CONFIG_PSTORE_MEM_ADDR, then the dump records (4 KiB each), then cprz. With the
 * stock sizes (0x83F10000 + 0xe0000, console 64 KiB twice, ftrace 4 KiB, pmsg 64 KiB) that is
 * 0x83FBF000; the stock kernel has the same configuration, so it finds the zone where ramoops
 * expects it. The zone is "reserved-memory" without no-map in the device tree: it is in the linear
 * map once paging_init() has run. Each write is cleaned to DRAM: the DRAM survives the watchdog reset
 * of a panic, the caches do not.
 *
 * What the previous boot left in the zone is kept (a line marks where this boot starts). ramoops,
 * when it registers, stops this console first (ac8227l_early_pstore_console_stop()), then reads the
 * zone as the previous boot's console: on a boot that gets that far, console-ramoops ends with the
 * start of the current boot. This program is free software; GPL v2.
 */
#include <linux/console.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/memblock.h>
#include <linux/mm.h>
#include <linux/string.h>
#include <linux/ac8227l_early_pstore_console.h>
#include <asm/cacheflush.h>
#include <asm/memory.h>

#define PERSISTENT_RAM_SIG	0x43474244	/* DBGC, as in ram_core.c */
#define RAMOOPS_RECORD_SIZE	4096		/* ram.c defaults (MIN_MEM_SIZE) */
#define RAMOOPS_FTRACE_SIZE	4096

struct persistent_ram_buffer {
	u32 sig;
	u32 start;
	u32 size;
	u8 data[0];
};

static struct persistent_ram_buffer *buf;
static u32 data_size;
static bool epc_enabled;

/* Same switch as ac8227l_bringup.c (its module parameter is parsed later, after setup_arch()). */
static int __init epc_enable_setup(char *str)
{
	if (str && strtobool(str, &epc_enabled))
		epc_enabled = false;
	return 0;
}
early_param("ac8227l_bringup.enable", epc_enable_setup);

static void epc_copy(const char *s, u32 count)
{
	u32 start = buf->start;

	while (count) {
		u32 n = min(count, data_size - start);

		memcpy(buf->data + start, s, n);
		__cpuc_flush_dcache_area(buf->data + start, n);
		s += n;
		count -= n;
		start = (start + n) % data_size;
		if (buf->size < data_size)
			buf->size = min(buf->size + n, data_size);
	}
	buf->start = start;
	__cpuc_flush_dcache_area(buf, sizeof(*buf));
}

static void epc_write(struct console *con, const char *s, unsigned int count)
{
	if (buf)
		epc_copy(s, count);
}

static struct console ac8227l_epc = {
	.name	= "ac8227lepc",
	.write	= epc_write,
	.flags	= CON_PRINTBUFFER | CON_ENABLED | CON_ANYTIME,
	.index	= -1,
};

/* From setup_arch(), right after paging_init(). */
void __init ac8227l_early_pstore_console_init(void)
{
	unsigned long dump = CONFIG_PSTORE_MEM_SIZE - 2 * CONFIG_PSTORE_CONSOLE_SIZE -
			     RAMOOPS_FTRACE_SIZE - CONFIG_PSTORE_PMSG_SIZE;
	phys_addr_t pa = CONFIG_PSTORE_MEM_ADDR + dump / RAMOOPS_RECORD_SIZE * RAMOOPS_RECORD_SIZE;
	static const char mark[] = "\n==== ac8227l early pstore console ====\n";

	if (!epc_enabled)
		return;
	/* Lowmem only (linear map), and reserved in the device tree, or Linux may hand it out. */
	if (pa + CONFIG_PSTORE_CONSOLE_SIZE > __pa(high_memory) ||
	    !memblock_is_region_reserved(pa, CONFIG_PSTORE_CONSOLE_SIZE)) {
		pr_err("ac8227l: early pstore console: zone %pa not reserved lowmem\n", &pa);
		return;
	}
	buf = phys_to_virt(pa);
	data_size = CONFIG_PSTORE_CONSOLE_SIZE - sizeof(*buf);
	if (buf->sig != PERSISTENT_RAM_SIG || buf->size > data_size || buf->start > buf->size) {
		buf->sig = PERSISTENT_RAM_SIG;
		buf->start = 0;
		buf->size = 0;
	}
	epc_copy(mark, sizeof(mark) - 1);
	register_console(&ac8227l_epc);
	pr_info("ac8227l: early pstore console at %pa\n", &pa);
}

/* ramoops takes the zone over. */
void ac8227l_early_pstore_console_stop(void)
{
	if (!buf)
		return;
	unregister_console(&ac8227l_epc);
	buf = NULL;
}
