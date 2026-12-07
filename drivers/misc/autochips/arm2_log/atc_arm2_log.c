#include <linux/slab.h>
#include <linux/atomic.h>
#include <linux/console.h>
#include <linux/delay.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/poll.h>
#include <linux/wait.h>
#include <linux/timer.h>
#include <linux/platform_device.h>
#include <linux/proc_fs.h>
#include <linux/string.h>
#include <linux/seq_file.h>
#include <linux/uaccess.h>
#include <linux/vmalloc.h>
#include <linux/mm.h>
#include <linux/fs.h>
#include <linux/file.h>
#include <linux/kthread.h>
#include <linux/of.h>
#include <linux/of_fdt.h>
#include <linux/of_reserved_mem.h>
#include <linux/pstore.h>
#include "atc_of.h"
#include <asm/io.h>
#include <asm/cacheflush.h>


typedef struct Arm2Log {
    /* console buffer*/
    u32       log_init;
    u32       log_write_over_flag;
    u32       log_reserve_size;
    u32       log_write_data_offset;
    u32       log_read_data_offset;
    u32       log_drop_count;
    u32       atc_log_read;
}TArm2Log, *PTARm2Log;

void *_pArm2Log = NULL;
static TArm2Log *_pCurArm2Header = NULL;
static void *_pArm2Reserve = NULL;
static TArm2Log *_pLastArm2Header = NULL;
static void *_pLastArm2Log = NULL;

/*
 * AC8227L: /proc/arm2_log and /proc/last_arm2_log are seq_file snapshots of the
 * ARM2 ring buffer, as in the stock kernel (the AC8257 tree streams
 * /proc/arm2_log with a poll timer instead). Read by /vendor/bin/save_arm2_log.
 */
static int arm2_log_dump(struct seq_file *m, TArm2Log *hdr, void *data, const char *name)
{
	pr_info("log_overwrite_flag:[%d],log_data_offset[%d],log_reserve_size[%d]\n",
		hdr->log_write_over_flag, hdr->log_write_data_offset, hdr->log_reserve_size);
	seq_printf(m, "************************_pArm2Header************************\n");
	seq_printf(m, "log_overwrite_flag:[%d],log_data_offset[%d],log_reserve_size[%d]\n",
		   hdr->log_write_over_flag, hdr->log_write_data_offset, hdr->log_reserve_size);

	if (hdr->log_init != 1 || hdr->log_write_data_offset > hdr->log_reserve_size ||
	    hdr->log_reserve_size < hdr->log_read_data_offset) {
		pr_err("last_arm2_log_show  err:inlavid info--\n");
		return -EINVAL;
	}

	if (!data) {
		seq_printf(m, "NO VALID DATA.\n");
		return 0;
	}

	pr_info("cur_arm2_log_show data\n");
	seq_printf(m, "*************Arm2 log*************\n");
	if (hdr->log_write_over_flag) {
		/* ring buffer wrapped: kept head, then oldest part, then newest part */
		seq_printf(m, "************************ARM2 Log Part1************************\n");
		seq_write(m, data, hdr->log_read_data_offset);
		seq_printf(m, "************************ARM2 Log Part2************************\n");
		seq_write(m, data + hdr->log_write_data_offset,
			  hdr->log_reserve_size - hdr->log_write_data_offset);
		if (hdr->log_write_data_offset > hdr->log_read_data_offset) {
			seq_printf(m, "************************ARM2 Log Part3************************\n");
			seq_write(m, data + hdr->log_read_data_offset,
				  hdr->log_write_data_offset - hdr->log_read_data_offset);
		}
	} else {
		seq_write(m, data, hdr->log_write_data_offset);
	}
	return 0;
}

static int cur_arm2_log_show(struct seq_file *m, void *v)
{
	int ret;

	pr_info("cur_arm2_log_show ++\n");
	if (!m)
		return -EINVAL;
	if (!_pCurArm2Header) {
		pr_err("arm2_log_show _pCurArm2Header NULL\n");
		return -EINVAL;
	}
	ret = arm2_log_dump(m, _pCurArm2Header, _pArm2Reserve, "cur");
	if (!ret)
		pr_info("cur_arm2_log_show --\n");
	return ret;
}

static int cur_arm2_log_file_open(struct inode *inode, struct file *file)
{
	return single_open(file, cur_arm2_log_show, inode->i_private);
}

static int last_arm2_log_show(struct seq_file *m, void *v)
{
	int ret;

	pr_info("last_arm2_log_show ++\n");
	if (!m)
		return -EINVAL;
	if (!_pLastArm2Header) {
		pr_err("arm2_log_show _pArm2Header NULL\n");
		return -EINVAL;
	}
	ret = arm2_log_dump(m, _pLastArm2Header, _pLastArm2Log, "last");
	if (!ret)
		pr_info("last_arm2_log_show --\n");
	return ret;
}

static int last_arm2_log_file_open(struct inode *inode, struct file *file)
{
	return single_open(file, last_arm2_log_show, inode->i_private);
}

static const struct file_operations cur_arm2_log_file_ops = {
    .owner = THIS_MODULE,
    .open = cur_arm2_log_file_open,
    .read = seq_read,
    .llseek = seq_lseek,
    .release = single_release,
};

static const struct file_operations last_arm2_log_file_ops = {
    .owner = THIS_MODULE,
    .open = last_arm2_log_file_open,
    .read = seq_read,
    .llseek = seq_lseek,
    .release = single_release,
};

static int __init arm2_log_init(void)
{
    struct device_node *node = NULL;
    void *bufp = NULL;
    unsigned int pra_dts[4]={0};
    unsigned int base_phys_addr, base_size;
    struct proc_dir_entry *cur_entry;
    struct proc_dir_entry *last_entry;

    node = atc_of_find("atc-arm2-log-mem", "autochips,arm2-log");

    if (node) {
        if (of_property_read_u32_array(node,"reg",(u32 *)pra_dts,4)) {
            pr_err("[MTZ] faild get reserved addr and size in dts!\r\n");
            return 0;
        }
        base_phys_addr = (unsigned long)pra_dts[1];
        base_size = pra_dts[3];
        pr_err("base_phys_addr[0x%x],base_size[0x%x]\n", base_phys_addr, base_size);
        bufp = ioremap_wc(base_phys_addr,base_size);
        if (bufp){
            _pArm2Log = bufp;
            _pCurArm2Header = (TArm2Log*)_pArm2Log;
            _pArm2Reserve = (void *)(_pArm2Log + sizeof(TArm2Log));
            _pLastArm2Header = (TArm2Log*)(_pArm2Log +sizeof(TArm2Log) + _pCurArm2Header->log_reserve_size);
            _pLastArm2Log = (void *)((void*)_pLastArm2Header + sizeof(TArm2Log));
            pr_err("_pCurArm2Header[0x%p],_pArm2Reserve[0x%p] _pLastArm2Header[0x%p],_pLastArm2Log[0x%p]\n", _pCurArm2Header, _pArm2Reserve,_pLastArm2Header, _pLastArm2Log);

        }else {
            pr_err("ram_console: ioremap failed, [0x%x, 0x%x]\n", base_phys_addr, base_size);
            return 0;
        }
    } else {
	    pr_err("Can not find arm2-log node!");
        return 0;
    }

    cur_entry = proc_create("arm2_log", 0444, NULL, &cur_arm2_log_file_ops);
    last_entry = proc_create("last_arm2_log", 0444, NULL, &last_arm2_log_file_ops);
    if (!cur_entry) {
        pr_err("ram_console: failed to create proc arm2_log\n");
        return 0;
    }
    if (!last_entry) {
        pr_err("ram_console: failed to create proc last_arm2_log\n");
        return 0;
    }



    return 0;
}


module_init(arm2_log_init);

MODULE_DESCRIPTION("atc arm2_log driver");
MODULE_LICENSE(ATC_KERNEL_LINUX_LICENSE);
