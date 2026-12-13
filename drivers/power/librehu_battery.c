/*
 * LibreHU: a battery always full, on mains, for head units without a battery (Jancar JCAC10003, AC8227L).
 *
 * The AC8227L configuration builds no MediaTek battery or gauge driver (the stock config has none either):
 * no power supply of type battery exists, the health HAL logs "healthd: No battery devices found" and gives
 * a level of 0, which the stock Android hides and LineageOS shows (0-1 %, seen on the AC8257 UJC201).
 * Here Android reads a battery at 100 %, full, 4.2 V, 25 C, and mains online. Each one is registered late
 * and only when no other power supply already has its name ("battery", "ac"). Off with
 * librehu_battery.enable=0 on the kernel command line.
 *
 * Port of drivers/power/supply/librehu_battery.c of the AC8257 4.9 kernel of LibreHU to the 3.18
 * power_supply API (struct power_supply filled by the driver, power_supply_register_no_ws()).
 *
 * Copyright (C) 2026 LibreHU
 *
 * This program is free software; you can redistribute it and/or modify it under the terms of the
 * GNU General Public License version 2 as published by the Free Software Foundation.
 */

#include <linux/device.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/power_supply.h>

static bool enable = true;
module_param(enable, bool, 0444);
MODULE_PARM_DESC(enable, "register the full battery and mains power supplies (default: yes)");

static enum power_supply_property librehu_battery_props[] = {
	POWER_SUPPLY_PROP_STATUS,
	POWER_SUPPLY_PROP_HEALTH,
	POWER_SUPPLY_PROP_PRESENT,
	POWER_SUPPLY_PROP_TECHNOLOGY,
	POWER_SUPPLY_PROP_CAPACITY,
	POWER_SUPPLY_PROP_VOLTAGE_NOW,
	POWER_SUPPLY_PROP_TEMP,
};

static enum power_supply_property librehu_ac_props[] = {
	POWER_SUPPLY_PROP_ONLINE,
};

static int librehu_battery_get_property(struct power_supply *psy, enum power_supply_property psp,
					union power_supply_propval *val)
{
	switch (psp) {
	case POWER_SUPPLY_PROP_STATUS:
		val->intval = POWER_SUPPLY_STATUS_FULL;
		break;
	case POWER_SUPPLY_PROP_HEALTH:
		val->intval = POWER_SUPPLY_HEALTH_GOOD;
		break;
	case POWER_SUPPLY_PROP_PRESENT:
		val->intval = 1;
		break;
	case POWER_SUPPLY_PROP_TECHNOLOGY:
		val->intval = POWER_SUPPLY_TECHNOLOGY_LION;
		break;
	case POWER_SUPPLY_PROP_CAPACITY:
		val->intval = 100;
		break;
	case POWER_SUPPLY_PROP_VOLTAGE_NOW:
		val->intval = 4200000; /* uV */
		break;
	case POWER_SUPPLY_PROP_TEMP:
		val->intval = 250; /* tenths of a degree Celsius */
		break;
	default:
		return -EINVAL;
	}
	return 0;
}

static int librehu_ac_get_property(struct power_supply *psy, enum power_supply_property psp,
				   union power_supply_propval *val)
{
	if (psp != POWER_SUPPLY_PROP_ONLINE)
		return -EINVAL;
	val->intval = 1;
	return 0;
}

static struct power_supply librehu_battery_psy = {
	.name = "battery",
	.type = POWER_SUPPLY_TYPE_BATTERY,
	.properties = librehu_battery_props,
	.num_properties = ARRAY_SIZE(librehu_battery_props),
	.get_property = librehu_battery_get_property,
	.no_thermal = true,	/* a constant 25 C must not become a thermal zone */
};

static struct power_supply librehu_ac_psy = {
	.name = "ac",
	.type = POWER_SUPPLY_TYPE_MAINS,
	.properties = librehu_ac_props,
	.num_properties = ARRAY_SIZE(librehu_ac_props),
	.get_property = librehu_ac_get_property,
};

/*
 * A power supply of that name already registered (a real driver): left alone. In 3.18,
 * power_supply_get_by_name() returns the supply with a reference on its device (class_find_device()),
 * dropped here.
 */
static bool librehu_power_supply_exists(const char *name)
{
	struct power_supply *psy = power_supply_get_by_name(name);

	if (!psy)
		return false;
	put_device(psy->dev);
	return true;
}

static void librehu_register(struct platform_device *pdev, struct power_supply *psy)
{
	int ret;

	if (librehu_power_supply_exists(psy->name)) {
		pr_info("librehu_battery: %s already registered, kept\n", psy->name);
		return;
	}
	ret = power_supply_register_no_ws(&pdev->dev, psy);
	if (ret) {
		pr_err("librehu_battery: %s not registered (%d)\n", psy->name, ret);
		return;
	}
	pr_info("librehu_battery: %s registered (full, on mains)\n", psy->name);
}

/* After the real power supply drivers (late), so that one of them keeps its name. */
static int __init librehu_battery_init(void)
{
	struct platform_device *pdev;

	if (!enable) {
		pr_info("librehu_battery: off (librehu_battery.enable=0)\n");
		return 0;
	}
	pdev = platform_device_register_simple("librehu-battery", -1, NULL, 0);
	if (IS_ERR(pdev))
		return PTR_ERR(pdev);
	librehu_register(pdev, &librehu_ac_psy);
	librehu_register(pdev, &librehu_battery_psy);
	return 0;
}
late_initcall(librehu_battery_init);

MODULE_DESCRIPTION("LibreHU: battery always full on mains (head unit without battery)");
MODULE_LICENSE("GPL");
