/*
 * GPU DVFS interface seen by GED on the AC8227L (MT8127 derivative).
 *
 * The AC8227L has no GPU DVFS driver: the stock kernel builds GED against inline stubs, one fixed
 * level (its ged_monitor_3D_fence_work_cb compares the bottom level with 0 and sets it to 0, so
 * mt_gpufreq_get_dvfs_table_num() is 1 there) and no gpufreq symbols but two weak thermal ones.
 * Do the same here, so GED builds without an mt8127 gpufreq driver. Only GED includes this file
 * (drivers/misc/mediatek/gpu/ged/include); the thermal drivers keep their own mt_gpufreq.h.
 *
 * This program is free software; you can redistribute it and/or modify it under the terms of the
 * GNU General Public License version 2 as published by the Free Software Foundation.
 */

#ifndef __GED_AC8227L_MT_GPUFREQ_H__
#define __GED_AC8227L_MT_GPUFREQ_H__

static inline unsigned int mt_gpufreq_get_dvfs_table_num(void)
{
	return 1;
}

/* Fixed MFG clock, not reported: the stock GED returns 0 for the frequency queries. */
static inline unsigned int mt_gpufreq_get_freq_by_idx(unsigned int idx)
{
	return 0;
}

static inline unsigned int mt_gpufreq_get_cur_freq_index(void)
{
	return 0;
}

static inline unsigned int mt_gpufreq_get_thermal_limit_index(void)
{
	return 0;
}

static inline void mt_gpufreq_input_boost_notify_registerCB(void (*pCB)(unsigned int))
{
}

static inline void mt_gpufreq_power_limit_notify_registerCB(void (*pCB)(unsigned int))
{
}

#endif /* __GED_AC8227L_MT_GPUFREQ_H__ */
