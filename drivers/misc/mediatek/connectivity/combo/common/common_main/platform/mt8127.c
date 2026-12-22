/*
 * Copyright (C) 2016 MediaTek Inc.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See http://www.gnu.org/licenses/gpl-2.0.html for more details.
 */
/* AC8227L: MT8127 power domain, two register windows and MT6323 rails.
 * Adapted from the MediaTek MT8163 platform, using the AC8227L DT layout.
 */
#include <linux/clk.h>
#include <linux/delay.h>
#include <linux/regulator/consumer.h>
#include <connectivity_build_in_adapter.h>
#include "osal_typedef.h"
#include "mtk_wcn_consys_hw.h"

#define MCU_CHIP_ID 0x008
#define MCU_CPUPCR  0x160
#define INFRA_EMI   0x310
#define INFRA_OSC   0x800
#define OSC_EN      BIT(17)

static struct platform_device *my_pdev;
static struct clk *bus;
static struct regulator *vcn18, *vcn28, *vcn33_bt, *vcn33_wifi;

EMI_CTRL_STATE_OFFSET mtk_wcn_emi_state_off = {
	.emi_apmem_ctrl_state = EXP_APMEM_CTRL_STATE,
	.emi_apmem_ctrl_host_sync_state = EXP_APMEM_CTRL_HOST_SYNC_STATE,
	.emi_apmem_ctrl_host_sync_num = EXP_APMEM_CTRL_HOST_SYNC_NUM,
	.emi_apmem_ctrl_chip_sync_state = EXP_APMEM_CTRL_CHIP_SYNC_STATE,
	.emi_apmem_ctrl_chip_sync_num = EXP_APMEM_CTRL_CHIP_SYNC_NUM,
	.emi_apmem_ctrl_chip_sync_addr = EXP_APMEM_CTRL_CHIP_SYNC_ADDR,
	.emi_apmem_ctrl_chip_sync_len = EXP_APMEM_CTRL_CHIP_SYNC_LEN,
	.emi_apmem_ctrl_chip_print_buff_start = EXP_APMEM_CTRL_CHIP_PRINT_BUFF_START,
	.emi_apmem_ctrl_chip_print_buff_len = EXP_APMEM_CTRL_CHIP_PRINT_BUFF_LEN,
	.emi_apmem_ctrl_chip_print_buff_idx = EXP_APMEM_CTRL_CHIP_PRINT_BUFF_IDX,
	.emi_apmem_ctrl_chip_int_status = EXP_APMEM_CTRL_CHIP_INT_STATUS,
	.emi_apmem_ctrl_chip_paded_dump_end = EXP_APMEM_CTRL_CHIP_PAGED_DUMP_END,
	.emi_apmem_ctrl_host_outband_assert_w1 = EXP_APMEM_CTRL_HOST_OUTBAND_ASSERT_W1,
};

CONSYS_EMI_ADDR_INFO mtk_wcn_emi_addr_info = {
	.emi_phy_addr = 0xf0080000,
	.paged_trace_off = 0x400,
	.paged_dump_off = 0x8400,
	.full_dump_off = 0x10400,
	.p_ecso = &mtk_wcn_emi_state_off,
};

static INT32 consys_hw_power_ctrl(MTK_WCN_BOOL enable)
{
	int ret;

	if (enable) {
		ret = pm_runtime_get_sync(&my_pdev->dev);
		if (ret < 0) {
			pm_runtime_put_noidle(&my_pdev->dev);
			return ret;
		}
		device_init_wakeup(&my_pdev->dev, true);
	} else {
		device_init_wakeup(&my_pdev->dev, false);
		pm_runtime_put_sync(&my_pdev->dev);
	}
	return 0;
}

static INT32 consys_ahb_clock_ctrl(MTK_WCN_BOOL enable)
{
	if (enable)
		return clk_prepare_enable(bus);
	clk_disable_unprepare(bus);
	return 0;
}

static INT32 polling_consys_chipid(VOID)
{
	int i;

	/* No AP_RGU or SPM mappings on this platform, even on timeout. */
	for (i = 0; i < 10; i++) {
		if (CONSYS_REG_READ(conn_reg.mcu_base + MCU_CHIP_ID) == 0x8127)
			return 0;
		msleep(20);
	}
	pr_err("AC8227L: CONSYS chip ID timeout\n");
	return -ETIMEDOUT;
}

static int rail(struct regulator *reg, unsigned int uv, bool on)
{
	int ret;

	if (IS_ERR_OR_NULL(reg))
		return -ENODEV;
	if (!on)
		return regulator_disable(reg);
	ret = regulator_set_voltage(reg, uv, uv);
	return ret ? ret : regulator_enable(reg);
}

static INT32 consys_hw_vcn18_ctrl(MTK_WCN_BOOL enable)
{
	KERNEL_upmu_set_vcn_1v8_lp_mode_set(0);
	return rail(vcn18, 1800000, enable);
}

static VOID consys_vcn28_hw_mode_ctrl(UINT32 enable)
{
	KERNEL_upmu_set_vcn28_on_ctrl(enable);
}

static INT32 consys_hw_vcn28_ctrl(UINT32 enable)
{
	return rail(vcn28, 2800000, enable);
}

static INT32 consys_hw_wifi_vcn33_ctrl(UINT32 enable)
{
	int ret;

	if (!enable)
		KERNEL_upmu_set_vcn33_on_ctrl_wifi(0);
	ret = rail(vcn33_wifi, 3300000, enable);
	if (!ret && enable)
		KERNEL_upmu_set_vcn33_on_ctrl_wifi(1);
	return ret;
}

static INT32 consys_hw_bt_vcn33_ctrl(UINT32 enable)
{
	int ret;

	if (!enable)
		KERNEL_upmu_set_vcn33_on_ctrl_bt(0);
	ret = rail(vcn33_bt, 3300000, enable);
	if (!ret && enable)
		KERNEL_upmu_set_vcn33_on_ctrl_bt(1);
	return ret;
}

static UINT32 consys_soc_chipid_get(VOID)
{
	return 0x8127;
}

static UINT32 consys_emi_set_remapping_reg(VOID)
{
	SIZE_T reg = conn_reg.topckgen_base + INFRA_EMI;
	u32 value = CONSYS_REG_READ(reg) | (gConEmiPhyBase >> 20) | BIT(12);

	CONSYS_REG_WRITE(reg, value);
	return 0;
}

static INT32 consys_clk_get_from_dts(struct platform_device *pdev)
{
	bus = devm_clk_get(&pdev->dev, "bus");
	return PTR_ERR_OR_ZERO(bus);
}

static INT32 consys_pmic_get_from_dts(struct platform_device *pdev)
{
	vcn18 = devm_regulator_get(&pdev->dev, "vcn18");
	vcn28 = devm_regulator_get(&pdev->dev, "vcn28");
	vcn33_bt = devm_regulator_get(&pdev->dev, "vcn33_bt");
	vcn33_wifi = devm_regulator_get(&pdev->dev, "vcn33_wifi");
	if (IS_ERR(vcn18) || IS_ERR(vcn28) || IS_ERR(vcn33_bt) || IS_ERR(vcn33_wifi))
		return -ENODEV;
	return 0;
}

static INT32 consys_read_irq_info_from_dts(struct platform_device *pdev, INT32 *irq_num, UINT32 *irq_flag)
{
	struct device_node *np = pdev->dev.of_node;

	*irq_num = irq_of_parse_and_map(np, 0);
	if (!*irq_num)
		return -EINVAL;
	return of_property_read_u32_index(np, "interrupts", 2, irq_flag);
}

static INT32 consys_read_reg_from_dts(struct platform_device *pdev)
{
	struct device_node *np = pdev->dev.of_node;

	conn_reg.mcu_base = (SIZE_T)of_iomap(np, 0);
	if (!conn_reg.mcu_base)
		return -ENOMEM;
	conn_reg.topckgen_base = (SIZE_T)of_iomap(np, 1);
	if (!conn_reg.topckgen_base) {
		iounmap((void __iomem *)conn_reg.mcu_base);
		conn_reg.mcu_base = 0;
		return -ENOMEM;
	}
	return 0;
}

static VOID force_trigger_assert_debug_pin(VOID)
{
	SIZE_T reg = conn_reg.topckgen_base + INFRA_OSC;

	CONSYS_REG_WRITE(reg, CONSYS_REG_READ(reg) & ~OSC_EN);
	usleep_range(64, 96);
	CONSYS_REG_WRITE(reg, CONSYS_REG_READ(reg) | OSC_EN);
}

INT32 mtk_wcn_consys_jtag_set_for_mcu(VOID)
{
	return 0;
}

UINT32 mtk_wcn_consys_jtag_flag_ctrl(UINT32 en)
{
	return 0;
}

static UINT32 consys_read_cpupcr(VOID)
{
#ifdef CONFIG_OF		/*use DT */
	return CONSYS_REG_READ(conn_reg.mcu_base + MCU_CPUPCR);
#endif
}

static P_CONSYS_EMI_ADDR_INFO consys_soc_get_emi_phy_add(VOID)
{
	return &mtk_wcn_emi_addr_info;
}

static MTK_WCN_BOOL consys_need_store_pdev(VOID)
{
	return MTK_WCN_BOOL_TRUE;
}

static UINT32 consys_store_pdev(struct platform_device *pdev)
{
	my_pdev = pdev;
	return 0;
}

WMT_CONSYS_IC_OPS consys_ic_ops = {
	.consys_ic_hw_power_ctrl = consys_hw_power_ctrl,
	.consys_ic_ahb_clock_ctrl = consys_ahb_clock_ctrl,
	.polling_consys_ic_chipid = polling_consys_chipid,
	.consys_ic_hw_vcn18_ctrl = consys_hw_vcn18_ctrl,
	.consys_ic_vcn28_hw_mode_ctrl = consys_vcn28_hw_mode_ctrl,
	.consys_ic_hw_vcn28_ctrl = consys_hw_vcn28_ctrl,
	.consys_ic_hw_wifi_vcn33_ctrl = consys_hw_wifi_vcn33_ctrl,
	.consys_ic_hw_bt_vcn33_ctrl = consys_hw_bt_vcn33_ctrl,
	.consys_ic_soc_chipid_get = consys_soc_chipid_get,
	.consys_ic_emi_set_remapping_reg = consys_emi_set_remapping_reg,
	.consys_ic_clk_get_from_dts = consys_clk_get_from_dts,
	.consys_ic_pmic_get_from_dts = consys_pmic_get_from_dts,
	.consys_ic_read_irq_info_from_dts = consys_read_irq_info_from_dts,
	.consys_ic_read_reg_from_dts = consys_read_reg_from_dts,
	.consys_ic_read_cpupcr = consys_read_cpupcr,
	.ic_force_trigger_assert_debug_pin = force_trigger_assert_debug_pin,
	.consys_ic_soc_get_emi_phy_add = consys_soc_get_emi_phy_add,
	.consys_ic_need_store_pdev = consys_need_store_pdev,
	.consys_ic_store_pdev = consys_store_pdev,
};
P_WMT_CONSYS_IC_OPS mtk_wcn_get_consys_ic_ops(VOID)
{
	return &consys_ic_ops;
}
