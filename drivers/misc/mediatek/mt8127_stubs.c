/*
 * Weak stand-ins for functions of MediaTek drivers that are not built for the
 * AC8227L (MT8127) yet: battery / charger, video decoder, MediaTek GIC,
 * Autochips MetaZone.
 * Built-in callers (USB, PMIC charger, SPM, cpufreq, I2C) need the symbols to
 * link. A real driver, once enabled, overrides them.
 *
 * Head units have no battery: the charger type is reported as a standard USB
 * host, the value the MT8127 thermal code (mtk_cooler_bcct.c) also falls back to.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 */

#include <linux/kernel.h>
#include <linux/types.h>
#include <mt-plat/charging.h>

/* drivers/power/mediatek/battery_common.c */
int Enable_BATDRV_LOG __weak = BAT_LOG_CRTI;

CHARGER_TYPE __weak mt_get_charger_type(void)
{
	return STANDARD_HOST;
}

/* drivers/power/mediatek/battery_meter.c; 0 makes the SPM use its default wake period */
int __weak get_dynamic_period(int first_use, int first_wakeup_time, int battery_capacity_level)
{
	return 0;
}

/* videocodec/mt8127/videocodec_kernel_driver.c: is the video decoder powered (cpufreq keeps DVFS off then) */
bool __weak vdec_power_on_off(void)
{
	return false;
}

/* MediaTek GIC driver (irq-mt-gic.c); only used in I2C error dumps */
void __weak mt_irq_dump_status(int irq)
{
	pr_info("mt_irq_dump_status(%d): not available on this kernel\n", irq);
}

/*
 * drivers/misc/autochips/metazone (not ported yet). Non-zero = no value: the LCM driver
 * (cpt_1024_lvds) keeps its default timings.
 */
u32 __weak MetaZone_Read(unsigned int u4Idx, unsigned int *pu4Data)
{
	return 1;
}

u32 __weak MetaZone_ReadBinary(unsigned int u4Idx, char *pbData, unsigned int u4Size)
{
	return 1;
}
