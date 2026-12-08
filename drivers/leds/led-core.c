/*
 * LED Class Core
 *
 * Copyright 2005-2006 Openedhand Ltd.
 *
 * Author: Richard Purdie <rpurdie@openedhand.com>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 *
 */

#include <linux/kernel.h>
#include <linux/leds.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/rwsem.h>
#include "leds.h"

#ifdef CONFIG_ATC_METAZONE
#include "metazone/metazone.h"
#include "metazone/metazone_ioctl.h"

/*
 * Jancar backlight range (stock 3.18.79 kernel of the AC8227L units, rebuilt from the binary).
 * MetaZone 0x101D7 = 0x51525354 marks a valid range, 0x101D8 = top, 0x101D9 = bottom (0..255).
 * Written by the min_brightness / max_brightness attributes of led-class.c (percent, 0..100):
 * top = 255 - min_brightness * 255 / 100, bottom = 255 - max_brightness * 255 / 100.
 * The stock firmware writes them from /jancar/config/jac_settings.json (recovery and factory settings).
 * Without the marker the stock defaults stay: top 202, bottom 0.
 */
#define MZ_JANCAR_BL_MAGIC_IDX	0x101D7
#define MZ_JANCAR_BL_TOP_IDX	0x101D8
#define MZ_JANCAR_BL_BOTTOM_IDX	0x101D9
#define MZ_JANCAR_BL_MAGIC	0x51525354

unsigned int led_jancar_top = 202;
EXPORT_SYMBOL_GPL(led_jancar_top);
unsigned int led_jancar_bottom;
EXPORT_SYMBOL_GPL(led_jancar_bottom);
static bool led_jancar_loaded;

void led_jancar_load_range(void)
{
	unsigned int magic = 0;

	if (led_jancar_loaded)
		return;
	/* The stock kernel tries once; retry while the MetaZone driver is not up yet. */
	if (MetaZone_Read(MZ_JANCAR_BL_MAGIC_IDX, &magic) == MZ_NO_INIT)
		return;
	led_jancar_loaded = true;
	if (magic != MZ_JANCAR_BL_MAGIC)
		return;
	MetaZone_Read(MZ_JANCAR_BL_TOP_IDX, &led_jancar_top);
	MetaZone_Read(MZ_JANCAR_BL_BOTTOM_IDX, &led_jancar_bottom);
	pr_info("leds: Jancar backlight range %u..%u\n", led_jancar_bottom, led_jancar_top);
}
EXPORT_SYMBOL_GPL(led_jancar_load_range);
#endif

DECLARE_RWSEM(leds_list_lock);
EXPORT_SYMBOL_GPL(leds_list_lock);

LIST_HEAD(leds_list);
EXPORT_SYMBOL_GPL(leds_list);

static void led_set_software_blink(struct led_classdev *led_cdev,
				   unsigned long delay_on,
				   unsigned long delay_off)
{
	int current_brightness;

	current_brightness = led_get_brightness(led_cdev);
	if (current_brightness)
		led_cdev->blink_brightness = current_brightness;
	if (!led_cdev->blink_brightness)
		led_cdev->blink_brightness = led_cdev->max_brightness;

	led_cdev->blink_delay_on = delay_on;
	led_cdev->blink_delay_off = delay_off;

	/* never on - just set to off */
	if (!delay_on) {
		__led_set_brightness(led_cdev, LED_OFF);
		return;
	}

	/* never off - just set to brightness */
	if (!delay_off) {
		__led_set_brightness(led_cdev, led_cdev->blink_brightness);
		return;
	}

	mod_timer(&led_cdev->blink_timer, jiffies + 1);
}


static void led_blink_setup(struct led_classdev *led_cdev,
		     unsigned long *delay_on,
		     unsigned long *delay_off)
{
	if (!(led_cdev->flags & LED_BLINK_ONESHOT) &&
	    led_cdev->blink_set &&
	    !led_cdev->blink_set(led_cdev, delay_on, delay_off))
		return;

	/* blink with 1 Hz as default if nothing specified */
	if (!*delay_on && !*delay_off)
		*delay_on = *delay_off = 500;

	led_set_software_blink(led_cdev, *delay_on, *delay_off);
}

void led_blink_set(struct led_classdev *led_cdev,
		   unsigned long *delay_on,
		   unsigned long *delay_off)
{
	del_timer_sync(&led_cdev->blink_timer);

	led_cdev->flags &= ~LED_BLINK_ONESHOT;
	led_cdev->flags &= ~LED_BLINK_ONESHOT_STOP;

	led_blink_setup(led_cdev, delay_on, delay_off);
}
EXPORT_SYMBOL(led_blink_set);

void led_blink_set_oneshot(struct led_classdev *led_cdev,
			   unsigned long *delay_on,
			   unsigned long *delay_off,
			   int invert)
{
	if ((led_cdev->flags & LED_BLINK_ONESHOT) &&
	     timer_pending(&led_cdev->blink_timer))
		return;

	led_cdev->flags |= LED_BLINK_ONESHOT;
	led_cdev->flags &= ~LED_BLINK_ONESHOT_STOP;

	if (invert)
		led_cdev->flags |= LED_BLINK_INVERT;
	else
		led_cdev->flags &= ~LED_BLINK_INVERT;

	led_blink_setup(led_cdev, delay_on, delay_off);
}
EXPORT_SYMBOL(led_blink_set_oneshot);

void led_stop_software_blink(struct led_classdev *led_cdev)
{
	del_timer_sync(&led_cdev->blink_timer);
	led_cdev->blink_delay_on = 0;
	led_cdev->blink_delay_off = 0;
}
EXPORT_SYMBOL_GPL(led_stop_software_blink);

void led_set_brightness(struct led_classdev *led_cdev,
			enum led_brightness brightness)
{
	/* delay brightness setting if need to stop soft-blink timer */
	if (led_cdev->blink_delay_on || led_cdev->blink_delay_off) {
		led_cdev->delayed_set_value = brightness;
		schedule_work(&led_cdev->set_brightness_work);
		return;
	}

	__led_set_brightness(led_cdev, brightness);
}
EXPORT_SYMBOL(led_set_brightness);

int led_update_brightness(struct led_classdev *led_cdev)
{
	int ret = 0;

	if (led_cdev->brightness_get) {
		ret = led_cdev->brightness_get(led_cdev);
		if (ret >= 0) {
			led_cdev->brightness = ret;
			return 0;
		}
	}

	return ret;
}
EXPORT_SYMBOL(led_update_brightness);
