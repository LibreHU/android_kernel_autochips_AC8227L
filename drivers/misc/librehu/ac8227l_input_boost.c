/*
 * Touch input boost for the AC8227L: on a new touch contact, the minimum CPU frequency is raised to
 * freq_khz for duration_ms, so that the interactive governor does not start a scroll or a tap at the
 * lowest frequency.
 *
 * Same behaviour and tunables as ac8257_input_boost.c of the AC8257 4.9 kernel of LibreHU, which goes
 * through a floor of its own cpufreq driver. The MT8127 cpufreq driver of this 3.18 tree has no such
 * floor and the MediaTek perfmgr touch boost has no MT8127 part (perfmgr/<platform>/ is missing, so
 * perfmgr_boost() is never built): the floor is applied here with a cpufreq policy notifier
 * (CPUFREQ_ADJUST raises policy->min, never above policy->max) and cpufreq_update_policy(), which works
 * with every governor and keeps the thermal and user limits of policy->max.
 *
 * Tunables in /sys/module/ac8227l_input_boost/parameters/: freq_khz (1040000; 0 disables),
 * duration_ms (100).
 *
 * Copyright (C) 2026 LibreHU
 *
 * This program is free software; you can redistribute it and/or modify it under the terms of the
 * GNU General Public License version 2 as published by the Free Software Foundation.
 */
#include <linux/cpu.h>
#include <linux/cpufreq.h>
#include <linux/init.h>
#include <linux/input.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/slab.h>
#include <linux/workqueue.h>

static unsigned int freq_khz = 1040000;	/* DVFS_F2 of mt_cpufreq.c, in every MT8127 table */
module_param(freq_khz, uint, 0644);
static unsigned int duration_ms = 100;
module_param(duration_ms, uint, 0644);

static unsigned int boost_floor_khz;	/* floor applied by the notifier, 0 = none */
static DEFINE_MUTEX(boost_lock);	/* boost_on and boost_off may run on two CPUs */
static void ac8227l_boost_on(struct work_struct *w);
static void ac8227l_boost_off(struct work_struct *w);
static DECLARE_WORK(boost_on_work, ac8227l_boost_on);
static DECLARE_DELAYED_WORK(boost_off_work, ac8227l_boost_off);

static int ac8227l_boost_policy_notifier(struct notifier_block *nb, unsigned long event, void *data)
{
	struct cpufreq_policy *policy = data;
	unsigned int floor = ACCESS_ONCE(boost_floor_khz);

	if (event != CPUFREQ_ADJUST || !floor)
		return NOTIFY_OK;
	/* raises policy->min to the floor, capped by policy->max (thermal or user limit) */
	cpufreq_verify_within_limits(policy, min(floor, policy->max), policy->max);
	return NOTIFY_OK;
}

static struct notifier_block ac8227l_boost_nb = {
	.notifier_call = ac8227l_boost_policy_notifier,
};

/* one cpufreq_update_policy() per policy (the 4 cores of the MT8127 share one) */
static void ac8227l_boost_update(void)
{
	static struct cpumask done;	/* under boost_lock */
	struct cpufreq_policy *policy;
	unsigned int cpu;

	cpumask_clear(&done);
	get_online_cpus();
	for_each_online_cpu(cpu) {
		if (cpumask_test_cpu(cpu, &done))
			continue;
		policy = cpufreq_cpu_get(cpu);
		if (!policy)
			continue;
		cpumask_or(&done, &done, policy->cpus);
		cpufreq_cpu_put(policy);
		cpufreq_update_policy(cpu);
	}
	put_online_cpus();
}

static void ac8227l_boost_on(struct work_struct *w)
{
	mutex_lock(&boost_lock);
	if (!boost_floor_khz && freq_khz) {
		boost_floor_khz = freq_khz;
		ac8227l_boost_update();
	}
	mutex_unlock(&boost_lock);
	mod_delayed_work(system_wq, &boost_off_work, msecs_to_jiffies(duration_ms));
}

static void ac8227l_boost_off(struct work_struct *w)
{
	mutex_lock(&boost_lock);
	if (boost_floor_khz) {
		boost_floor_khz = 0;
		ac8227l_boost_update();
	}
	mutex_unlock(&boost_lock);
}

static void ac8227l_boost_event(struct input_handle *handle, unsigned int type,
				unsigned int code, int value)
{
	/* a new contact (BTN_TOUCH down or a new tracking id) */
	if ((type == EV_KEY && code == BTN_TOUCH && value) ||
	    (type == EV_ABS && code == ABS_MT_TRACKING_ID && value >= 0))
		queue_work(system_highpri_wq, &boost_on_work);
}

static int ac8227l_boost_connect(struct input_handler *handler, struct input_dev *dev,
				 const struct input_device_id *id)
{
	struct input_handle *handle;
	int ret;

	handle = kzalloc(sizeof(*handle), GFP_KERNEL);
	if (!handle)
		return -ENOMEM;
	handle->dev = dev;
	handle->handler = handler;
	handle->name = "ac8227l_input_boost";
	ret = input_register_handle(handle);
	if (ret)
		goto err_free;
	ret = input_open_device(handle);
	if (ret)
		goto err_unregister;
	return 0;
err_unregister:
	input_unregister_handle(handle);
err_free:
	kfree(handle);
	return ret;
}

static void ac8227l_boost_disconnect(struct input_handle *handle)
{
	input_close_device(handle);
	input_unregister_handle(handle);
	kfree(handle);
}

/* touchscreens only */
static const struct input_device_id ac8227l_boost_ids[] = {
	{
		.flags = INPUT_DEVICE_ID_MATCH_EVBIT | INPUT_DEVICE_ID_MATCH_ABSBIT,
		.evbit = { BIT_MASK(EV_ABS) },
		.absbit = { [BIT_WORD(ABS_MT_POSITION_X)] = BIT_MASK(ABS_MT_POSITION_X) },
	},
	{ },
};

static struct input_handler ac8227l_boost_handler = {
	.event = ac8227l_boost_event,
	.connect = ac8227l_boost_connect,
	.disconnect = ac8227l_boost_disconnect,
	.name = "ac8227l_input_boost",
	.id_table = ac8227l_boost_ids,
};

static int __init ac8227l_input_boost_init(void)
{
	int ret;

	ret = cpufreq_register_notifier(&ac8227l_boost_nb, CPUFREQ_POLICY_NOTIFIER);
	if (ret)
		return ret;
	ret = input_register_handler(&ac8227l_boost_handler);
	if (ret)
		cpufreq_unregister_notifier(&ac8227l_boost_nb, CPUFREQ_POLICY_NOTIFIER);
	return ret;
}
late_initcall(ac8227l_input_boost_init);

MODULE_DESCRIPTION("AC8227L touch input boost");
MODULE_LICENSE("GPL v2");
