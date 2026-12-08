// SPDX-License-Identifier: GPL-2.0
/*
 * Jancar IR output of the stock AC8227L kernel (drivers/misc/jancar/ir_tv/irtv.c of the Jancar V1.1.80R6
 * kernel). Jancar did not publish the source: this file is rebuilt from the stock kernel binary (debug
 * information, symbols and disassembly), with the same names, timings and ioctls.
 *
 * /dev/ir_tv sends NEC frames on the "ac8227l_pin_35" GPIO of the "mediatek,ac8227l-gpio-ioctl" DT node,
 * without a carrier: the pin is low during a mark and high during a space (wired IR output to a TV or
 * rear screen). Used by libJanCarIVI.so of ivi-services (IRTV::sendCode, IRTV::sendTouch):
 * - RR_IR_TV_SEND_CODE, _IOW('j', 0x40, int): bytes 0, 1 and 2 of the int are sent as address, second
 *   address byte and command, then the inverted command, the end burst and one NEC repeat code.
 * - RR_IR_TV_SEND_TOUCH, _IOW('j', 0x41, int): the 4 bytes of the int are sent as they are, end burst
 *   without repeat code.
 * Bytes go out LSB first. Every delay is shortened by GPIO_SET_TIME (15 us), the time the stock kernel
 * allowed for driving the pin.
 *
 * As in the stock kernel, the frame is sent under a spinlock (no preemption: up to 86 ms, 140 ms with the
 * repeat code) and the ioctl returns 0 for an unknown command.
 */

#include <linux/delay.h>
#include <linux/fs.h>
#include <linux/gpio.h>
#include <linux/init.h>
#include <linux/ioctl.h>
#include <linux/miscdevice.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_gpio.h>
#include <linux/spinlock.h>
#include <linux/uaccess.h>

#define IR_TV_COMPATIBLE	"mediatek,ac8227l-gpio-ioctl"
#define IR_TV_LABEL		"ac8227l_pin_ioctl"
#define IR_TV_PIN		35

#define RR_IR_TV_SEND_CODE	_IOW('j', 0x40, int)	/* 0x40046a40 */
#define RR_IR_TV_SEND_TOUCH	_IOW('j', 0x41, int)	/* 0x40046a41 */

/*
 * Microseconds taken off each delay. A global variable as in the stock kernel: static, GCC folds it to a
 * constant and udelay(9000 - 15) becomes a link error (__bad_udelay, constant delays are limited to 2 ms).
 */
int GPIO_SET_TIME = 15;

/* -EINVAL until read from the DT: GPIO 0 is a real pin, never drive it by mistake */
static int gpio_pin_ctrl = -EINVAL;
static DEFINE_SPINLOCK(lock);

static void init_Gpio(void)
{
	struct device_node *node;
	char name[32];

	memset(name, 0, sizeof(name));
	snprintf(name, sizeof(name), "ac8227l_pin_%d", IR_TV_PIN);
	node = of_find_compatible_node(NULL, NULL, IR_TV_COMPATIBLE);
	if (node) {
		gpio_pin_ctrl = of_get_named_gpio(node, name, 0);
		/*
		 * The stock kernel requested the pin before each edge and ignored the error (the pin may
		 * belong to /dev/gpios_ioctl). Requested once here; GPIO_SET_TIME keeps the stock value.
		 */
		if (gpio_is_valid(gpio_pin_ctrl))
			gpio_request(gpio_pin_ctrl, IR_TV_LABEL);
	}
}

static void irGpioH(void)
{
	if (gpio_is_valid(gpio_pin_ctrl))
		gpio_direction_output(gpio_pin_ctrl, 1);
}

static void irGpioL(void)
{
	if (gpio_is_valid(gpio_pin_ctrl))
		gpio_direction_output(gpio_pin_ctrl, 0);
}

/* 9 ms mark, 4.5 ms space */
static void sendHead(void)
{
	irGpioL();
	udelay(9000 - GPIO_SET_TIME);
	irGpioH();
	udelay(4500 - GPIO_SET_TIME);
}

/* end burst (560 us); repeat == 1: 41 ms gap, then a NEC repeat code (9 ms, 2.3 ms, 600 us) */
static void sendEnd(int repeat)
{
	irGpioL();
	udelay(560 - GPIO_SET_TIME);
	irGpioH();

	if (repeat != 1)
		return;
	mdelay(41);
	irGpioL();
	udelay(9000 - GPIO_SET_TIME);
	irGpioH();
	udelay(2000);
	udelay(300);
	irGpioL();
	udelay(600);
	irGpioH();
}

static void sendBit0(void)
{
	irGpioL();
	udelay(560 - GPIO_SET_TIME);
	irGpioH();
	udelay(560 - GPIO_SET_TIME);
}

static void sendBit1(void)
{
	irGpioL();
	udelay(560 - GPIO_SET_TIME);
	irGpioH();
	udelay(1690 - GPIO_SET_TIME);
}

static void sendByte(u8 data)
{
	int i;

	for (i = 0; i < 8; i++) {
		if (data & 1)
			sendBit1();
		else
			sendBit0();
		data >>= 1;
	}
}

/* NEC frame: address, second address byte, command, inverted command, end burst and repeat code */
static void sendBytes(u8 addr, u8 addr2, u8 cmd)
{
	spin_lock(&lock);
	sendHead();
	sendByte(addr);
	sendByte(addr2);
	sendByte(cmd);
	sendByte(~cmd);
	sendEnd(1);
	spin_unlock(&lock);
}

/* 4 bytes as they are, end burst only */
static void send2Bytes(u8 b0, u8 b1, u8 b2, u8 b3)
{
	spin_lock(&lock);
	sendHead();
	sendByte(b0);
	sendByte(b1);
	sendByte(b2);
	sendByte(b3);
	sendEnd(0);
	spin_unlock(&lock);
}

static long misc_ir_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	u8 data[4];

	if (copy_from_user(data, (void __user *)arg, sizeof(data)))
		return -1;

	switch (cmd) {
	case RR_IR_TV_SEND_CODE:
		sendBytes(data[0], data[1], data[2]);
		break;
	case RR_IR_TV_SEND_TOUCH:
		send2Bytes(data[0], data[1], data[2], data[3]);
		break;
	default:
		break;
	}
	return 0;
}

static const struct file_operations ir_ioctl_fops = {
	.unlocked_ioctl = misc_ir_ioctl,
};

static struct miscdevice misc_ir_dev = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "ir_tv",
	.fops = &ir_ioctl_fops,
};

static int __init misc_ir_init(void)
{
	int ret;

	ret = misc_register(&misc_ir_dev);
	init_Gpio();
	if (ret)
		pr_info("Unable to register misc_ir device.\n");
	return ret;
}

static void __exit misc_ir_exit(void)
{
	misc_deregister(&misc_ir_dev);
	pr_info("leave off %s\n", __func__);
}

module_init(misc_ir_init);
module_exit(misc_ir_exit);
MODULE_DESCRIPTION("Jancar wired IR output (/dev/ir_tv)");
MODULE_LICENSE("GPL");
