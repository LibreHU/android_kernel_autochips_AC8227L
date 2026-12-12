// SPDX-License-Identifier: GPL-2.0
/*
 * Jancar GPIO helpers of the stock AC8227L kernel (CONFIG_JANCAR_GPIOS, drivers/misc/jancar/gpios/gpios.c
 * of the Jancar V1.1.80R6 kernel). Jancar did not publish the source: this file is rebuilt from the
 * stock kernel binary (symbols, strings and disassembly), with the same names and behaviour.
 *
 * - /dev/gpios_ioctl: the ioctl argument points to an int N; the pin is the "ac8227l_pin_N" GPIO of
 *   the "mediatek,ac8227l-gpio-ioctl" DT node. 0x6b00 drives it high, 0x6b01 low, 0x6b02 makes it an
 *   input, 0x6b03 returns its level. Used by the Jancar userspace (libJanCarIVI.so).
 * - /proc/jancar/app_mute: "0" releases, anything else sets the mute pin (ac8227l_pin_26); a read gives
 *   "<pin level>_<app mute state>".
 * - led_kthread: drives ac8227l_pin_46 from metazone item 0x101a3, read every second
 *   (0x5a5b5c5d or 0x5a5b5c5f: blink, 0x5a5b5c5e: on, 0: off).
 * - ac8227l_pin_24 is driven low at boot.
 *
 * As in the stock kernel, gpio_request() errors are ignored: a pin may already belong to another
 * driver and is still driven.
 */

#include <linux/delay.h>
#include <linux/fs.h>
#include <linux/gpio.h>
#include <linux/init.h>
#include <linux/kthread.h>
#include <linux/miscdevice.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_gpio.h>
#include <linux/proc_fs.h>
#include <linux/ratelimit.h>
#include <linux/uaccess.h>

#ifdef CONFIG_ATC_METAZONE
unsigned int MetaZone_Read(unsigned int u4Idx, unsigned int *pu4Data);
#endif

#define GPIO_IOCTL_COMPATIBLE	"mediatek,ac8227l-gpio-ioctl"
#define GPIO_IOCTL_LABEL	"ac8227l_pin_ioctl"

#define GPIO_IOCTL_SET_HIGH	0x6b00
#define GPIO_IOCTL_SET_LOW	0x6b01
#define GPIO_IOCTL_SET_INPUT	0x6b02
#define GPIO_IOCTL_GET_VALUE	0x6b03

#define LED_MTZ_IDX		0x101a3
#define LED_MTZ_BLINK		0x5a5b5c5d
#define LED_MTZ_ON		0x5a5b5c5e
#define LED_MTZ_BLINK2		0x5a5b5c5f

/* -EINVAL until read from the DT: GPIO 0 is a real pin, never drive it by mistake */
static int gpio_pin_ctrl_46 = -EINVAL;	/* LED */
static int jancar_app_mute_status;
static int gpio_pin_ctrl_26 = -EINVAL;	/* mute */
static struct device_node *gpio_ioctl_node;
static int gpio_pin_ctrl_24 = -EINVAL;

/*
 * Kernel side mute request. In the stock kernel this variable sits in the audio codec driver and
 * nothing writes it: app_mute only releases the mute pin while it is 0.
 */
int jancar_kernel_mute_status;
EXPORT_SYMBOL(jancar_kernel_mute_status);

static int gpio_ioctl_get_pin(const char *name)
{
	int gpio;

	gpio_ioctl_node = of_find_compatible_node(NULL, NULL, GPIO_IOCTL_COMPATIBLE);
	if (!gpio_ioctl_node)
		return -ENODEV;

	gpio = of_get_named_gpio(gpio_ioctl_node, name, 0);
	/*
	 * The stock driver calls gpio_request() even for a pin missing from the DT, and gpiolib then
	 * prints a WARNING with a stack dump for each call ("invalid GPIO -2"). Same result, no dump.
	 */
	if (!gpio_is_valid(gpio)) {
		pr_info_ratelimited("[jancar] gpios_ioctl: %s is not in the DT (%d)\n", name, gpio);
		return gpio;
	}
	gpio_request(gpio, GPIO_IOCTL_LABEL);
	return gpio;
}

static long misc_gpio_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	char name[32];
	int pin = 0;
	int gpio;

	memset(name, 0, sizeof(name));
	if (copy_from_user(&pin, (void __user *)arg, sizeof(pin))) {
		pr_info("[jancar]copy_from_user data:%d error.\n", pin);
		return -1;
	}
	snprintf(name, sizeof(name), "ac8227l_pin_%d", pin);

	switch (cmd) {
	case GPIO_IOCTL_SET_HIGH:
		gpio = gpio_ioctl_get_pin(name);
		if (!gpio_is_valid(gpio))
			return 0;
		gpio_direction_output(gpio, 1);
		return 0;
	case GPIO_IOCTL_SET_LOW:
		gpio = gpio_ioctl_get_pin(name);
		if (!gpio_is_valid(gpio))
			return 0;
		gpio_direction_output(gpio, 0);
		return 0;
	case GPIO_IOCTL_SET_INPUT:
		gpio = gpio_ioctl_get_pin(name);
		if (!gpio_is_valid(gpio))
			return 0;
		gpio_direction_input(gpio);
		return 0;
	case GPIO_IOCTL_GET_VALUE:
		gpio = gpio_ioctl_get_pin(name);
		if (!gpio_is_valid(gpio))
			return 0;
		return gpio_get_value(gpio);
	default:
		pr_info("cmd:%d not support!!!\n", cmd);
		return 0;
	}
}

static const struct file_operations gpios_ioctl_fops = {
	.unlocked_ioctl = misc_gpio_ioctl,
};

static struct miscdevice gpio_pin_ctrl = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "gpios_ioctl",
	.fops = &gpios_ioctl_fops,
};

static ssize_t jancar_app_mute_write_proc(struct file *file, const char __user *buf, size_t count,
					  loff_t *ppos)
{
	char val[4] = { 0 };

	if (count > sizeof(val)) {
		pr_info("size not match [4<%ld]", (long)count);
		return -EFAULT;
	}
	/* only the bytes written: the stock kernel copied 4 bytes even for "0" */
	if (copy_from_user(val, buf, count)) {
		pr_info("copy from user fail 2");
		return -EFAULT;
	}
	if (!gpio_is_valid(gpio_pin_ctrl_26))
		return -ENODEV;

	if (val[0] == '0') {
		jancar_app_mute_status = 0;
		if (!jancar_kernel_mute_status)
			gpio_direction_output(gpio_pin_ctrl_26, 0);
	} else {
		jancar_app_mute_status = 1;
		gpio_direction_output(gpio_pin_ctrl_26, 1);
	}
	return count;
}

static ssize_t jancar_app_mute_read_proc(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	char val[8] = { 0 };
	int len;

	len = sprintf(val, "%01d_%01d\n",
		      gpio_is_valid(gpio_pin_ctrl_26) && gpio_get_value(gpio_pin_ctrl_26) != 0,
		      jancar_app_mute_status);
	return simple_read_from_buffer(buf, count, ppos, val, len);
}

static const struct file_operations jancar_app_mute_proc_fops = {
	.read = jancar_app_mute_read_proc,
	.write = jancar_app_mute_write_proc,
};

#ifdef CONFIG_ATC_METAZONE
static void led_set(int on)
{
	if (gpio_is_valid(gpio_pin_ctrl_46))
		gpio_direction_output(gpio_pin_ctrl_46, on);
}

static void led_wait(unsigned int *val)
{
	msleep(1000);
	MetaZone_Read(LED_MTZ_IDX, val);
}

static int led_kthread(void *arg)
{
	unsigned int val = 0;
	int on = 0;

	for (;;) {
		/* idle until the userspace asks for blinking */
		do {
			led_wait(&val);
		} while (val != LED_MTZ_BLINK);

		for (;;) {
			if (val == LED_MTZ_BLINK || val == LED_MTZ_BLINK2) {
				on ^= 1;
				led_set(on);
			} else if (val == LED_MTZ_ON) {
				led_set(1);
			} else if (val == 0) {
				led_set(0);
				led_wait(&val);
				if (val == LED_MTZ_BLINK)
					continue;
				led_wait(&val);
				if (val != LED_MTZ_BLINK)
					break;
				continue;
			}
			led_wait(&val);
		}
	}
	return 0;
}
#endif

static int __init misc_gpio_init(void)
{
#ifdef CONFIG_ATC_METAZONE
	struct task_struct *task;
#endif
	struct proc_dir_entry *dir;
	int ret;

	ret = misc_register(&gpio_pin_ctrl);

	gpio_ioctl_node = of_find_compatible_node(NULL, NULL, GPIO_IOCTL_COMPATIBLE);
	if (gpio_ioctl_node) {
		gpio_pin_ctrl_46 = of_get_named_gpio(gpio_ioctl_node, "ac8227l_pin_46", 0);
		gpio_request(gpio_pin_ctrl_46, GPIO_IOCTL_LABEL);
#ifdef CONFIG_ATC_METAZONE
		task = kthread_run(led_kthread, NULL, "led_kthread");
		if (IS_ERR(task))
			pr_info("led_kthread: %ld\n", PTR_ERR(task));
#endif
	}
	if (ret)
		pr_info("Unable to register misc_gpio device.\n");

	dir = proc_mkdir("jancar", NULL);
	if (dir)
		proc_create("jancar/app_mute", 0666, NULL, &jancar_app_mute_proc_fops);

	gpio_ioctl_node = of_find_compatible_node(NULL, NULL, GPIO_IOCTL_COMPATIBLE);
	if (gpio_ioctl_node) {
		gpio_pin_ctrl_26 = of_get_named_gpio(gpio_ioctl_node, "ac8227l_pin_26", 0);
		gpio_request(gpio_pin_ctrl_26, GPIO_IOCTL_LABEL);
		gpio_pin_ctrl_24 = of_get_named_gpio(gpio_ioctl_node, "ac8227l_pin_24", 0);
		gpio_request(gpio_pin_ctrl_24, GPIO_IOCTL_LABEL);
		if (gpio_is_valid(gpio_pin_ctrl_24))
			gpio_direction_output(gpio_pin_ctrl_24, 0);
	}
	return ret;
}

static void __exit misc_gpio_exit(void)
{
	misc_deregister(&gpio_pin_ctrl);
}

module_init(misc_gpio_init);
module_exit(misc_gpio_exit);
MODULE_DESCRIPTION("Jancar GPIO helpers (/dev/gpios_ioctl, /proc/jancar/app_mute, LED)");
MODULE_LICENSE("GPL");
