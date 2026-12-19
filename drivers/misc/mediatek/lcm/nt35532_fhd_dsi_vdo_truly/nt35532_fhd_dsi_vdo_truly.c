/*
 * MIPI DSI panel of the Jancar AC8227L head units (stock name nt35532_fhd_dsi_vdo_truly).
 *
 * Despite its name, the stock driver is not tied to an NT35532 panel: the panel timings and the whole
 * MIPI init table come from the MetaZone, written by Jancar for each panel. Units with a portrait
 * 720 x 1280 panel (PCB JAC_8229C2, same panel as the AC8257 UJC201) use it; the LK passes
 * "lcm_index=0" for them and "lcm_index=1" (cpt_1024_lvds) for the 1024 x 600 LVDS units.
 *
 * Rebuilt from the stock Jancar kernels (V1.1.21R7 debug information: functions, variables, line
 * numbers, LCM_PARAMS layout; same code in V1.1.80R6). Differences with the stock driver:
 * - the MetaZone MIPI table is parsed with bounds checks (the stock code trusts the lengths and can
 *   write past init_setting[] or read past its 1000-byte buffer);
 * - the unused default NT35532 table is not kept (the stock driver only sends the MetaZone table).
 *
 * MetaZone MIPI table (binary items 0x100A5..0x100AE, 100 bytes each, total length at 0x101DB):
 *   <n> <cmd> <n - 1 parameter bytes>   DCS / generic command
 *   0x03 0xFF 0xFF <ms>                 delay
 *   0x00                                end
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 */

#include <linux/gpio.h>
#include <linux/kernel.h>
#include <linux/string.h>
#include "lcm_drv.h"
#include <linux/mtk_tpd_blank.h>
#include "../cpt_1024_lvds/cpt_1024_lvds.h"

/* Stock defaults, replaced by the MetaZone panel record */
#define FRAME_WIDTH		1024
#define FRAME_HEIGHT		600

#define REGFLAG_UDELAY		0xFFFB
#define REGFLAG_DELAY		0xFFFC
#define REGFLAG_END_OF_TABLE	0xFFFD

/* MetaZone keys read by the stock driver (32-bit values) */
#define MZ_LCM_MAGIC		0x101DF
#define MZ_LCM_MAGIC_VALUE	0x51525354
#define MZ_LCM_LANE_NUM		0x101DA
#define MZ_LCM_MIPI_LEN		0x101DB	/* length of the MIPI init table, bytes */
#define MZ_LCM_CLOCK		0x101DC
#define MZ_LCM_WIDTH		0x101DD
#define MZ_LCM_HEIGHT		0x101DE
#define MZ_LCM_VFP		0x101E4
#define MZ_LCM_VBP		0x101E5
#define MZ_LCM_VPW		0x101E6
#define MZ_LCM_HFP		0x101E7
#define MZ_LCM_HBP		0x101E8
#define MZ_LCM_HPW		0x101E9
#define MZ_LCD_POWER_DELAY	0x101A4	/* ms; above 2, resume cuts the panel power first */
#define MZ_LCM_MIPI_BIN_FIRST	0x100A5	/* binary items holding the MIPI table */
#define MZ_LCM_MIPI_BIN_END	0x100B0
#define MZ_BIN_ITEM_SIZE	100
#define MIPI_TABLE_MAX		1000

#define PMIC_VMCH_REG		0x506	/* upmu_set_rg_vmch_en() in the stock driver */
#define PMIC_VMCH_SHIFT		14

#define INIT_TABLE_SIZE		400
#define PARA_LIST_SIZE		96

#define UDELAY(n) (lcm_util.udelay(n))
#define MDELAY(n) (lcm_util.mdelay(n))
#define dsi_set_cmdq_V2(cmd, count, ppara, force_update) \
	lcm_util.dsi_set_cmdq_V2(cmd, count, ppara, force_update)

/* drivers/misc/autochips/metazone (weak stand-ins in drivers/misc/mediatek/mt8127_stubs.c) */
u32 MetaZone_Read(unsigned int u4Idx, unsigned int *pu4Data);
u32 MetaZone_ReadBinary(unsigned int u4Idx, char *pbData, unsigned int u4Size);
/* drivers/misc/mediatek/power/mt8127/pmic_mt6323.c */
void pmic_lock(void);
void pmic_unlock(void);
u32 pmic_config_interface(u32 RegNum, u32 val, u32 MASK, u32 SHIFT);

struct LCM_setting_table {
	unsigned int cmd;
	unsigned char count;
	unsigned char para_list[PARA_LIST_SIZE];
};

static LCM_UTIL_FUNCS lcm_util;
static int lcd_power_delay;
static int mipi_para_line;	/* entries of init_setting[] to send */

static struct LCM_setting_table lcm_suspend_setting[] = {
	{ 0x28, 0, {} },		/* display off */
	{ 0x10, 0, {} },		/* sleep in */
	{ REGFLAG_DELAY, 120, {} },
};

static struct LCM_setting_table init_setting[INIT_TABLE_SIZE];

static void lcm_set_gpio_output(int gpio, unsigned int output)
{
	if (!gpio_is_valid(gpio))
		return;
	gpio_direction_output(gpio, output);
	gpio_set_value(gpio, output);
}

static void vmch_set(unsigned int on)
{
	pmic_lock();
	pmic_config_interface(PMIC_VMCH_REG, on, 1, PMIC_VMCH_SHIFT);
	pmic_unlock();
}

static void push_table(struct LCM_setting_table *table, unsigned int count, unsigned char force_update)
{
	unsigned int i;

	for (i = 0; i < count; i++) {
		unsigned int cmd = table[i].cmd;

		switch (cmd) {
		case REGFLAG_DELAY:
			MDELAY(table[i].count);
			break;
		case REGFLAG_UDELAY:
			UDELAY(table[i].count);
			break;
		case REGFLAG_END_OF_TABLE:
			break;
		default:
			dsi_set_cmdq_V2(cmd, table[i].count, table[i].para_list, force_update);
		}
	}
}

static void lcm_set_util_funcs(const LCM_UTIL_FUNCS *util)
{
	memcpy(&lcm_util, util, sizeof(LCM_UTIL_FUNCS));
}

/* Read the MetaZone MIPI table into init_setting[] and set mipi_para_line. */
static void jac_lcm_analysis_mipi_params_form_metazone(void)
{
	static char data[MIPI_TABLE_MAX];	/* stock: on the stack */
	unsigned int total = 0, item;
	int left, i = 0;
	const char *p = data, *end;

	MetaZone_Read(MZ_LCM_MIPI_LEN, &total);
	if (total == 0) {
		pr_info("[LCM] no mipi para\n");
		return;
	}
	if (total > MIPI_TABLE_MAX) {
		pr_info("[LCM] mipi para to big\n");
		return;
	}

	memset(data, 0, sizeof(data));
	for (item = MZ_LCM_MIPI_BIN_FIRST, left = total; left > 0 && item < MZ_LCM_MIPI_BIN_END;
	     item++, left -= MZ_BIN_ITEM_SIZE)
		MetaZone_ReadBinary(item, data + (item - MZ_LCM_MIPI_BIN_FIRST) * MZ_BIN_ITEM_SIZE,
				    MZ_BIN_ITEM_SIZE);
	pr_info("total :%d\n", total);

	end = data + total;
	while (p < end && i < INIT_TABLE_SIZE) {
		unsigned char count = p[0];

		if (count == 0)
			break;
		if (count == 3 && p + 4 <= end && (unsigned char)p[1] == 0xFF && (unsigned char)p[2] == 0xFF) {
			init_setting[i].cmd = REGFLAG_DELAY;
			init_setting[i].count = p[3];
		} else {
			if (p + 1 + count > end || count - 1 > PARA_LIST_SIZE) {
				pr_err("[LCM] mipi[%d]: bad length %u, table cut\n", i, count);
				break;
			}
			init_setting[i].cmd = (unsigned char)p[1];
			init_setting[i].count = count - 1;
			memcpy(init_setting[i].para_list, p + 2, count - 1);
		}
		pr_info("mipi[%d]:%x, %d\n", i, init_setting[i].cmd, init_setting[i].count);
		p += count + 1;
		i++;
	}
	mipi_para_line = i;
}

static void lcm_get_params(LCM_PARAMS *params)
{
	unsigned int magic = 0;

	memset(params, 0, sizeof(LCM_PARAMS));

	params->type = LCM_TYPE_DSI;
	params->width = FRAME_WIDTH;
	params->height = FRAME_HEIGHT;

	params->dsi.mode = SYNC_PULSE_VDO_MODE;
	params->dsi.LANE_NUM = LCM_FOUR_LANE;
	params->dsi.data_format.color_order = LCM_COLOR_ORDER_RGB;
	params->dsi.data_format.trans_seq = LCM_DSI_TRANS_SEQ_MSB_FIRST;
	params->dsi.data_format.padding = LCM_DSI_PADDING_ON_LSB;
	params->dsi.data_format.format = LCM_DSI_FORMAT_RGB888;
	params->dsi.PS = LCM_PACKED_PS_24BIT_RGB888;
	params->dsi.packet_size = 256;
	params->dsi.vertical_sync_active = 2;
	params->dsi.vertical_backporch = 23;
	params->dsi.vertical_frontporch = 10;
	params->dsi.vertical_active_line = FRAME_HEIGHT;
	params->dsi.horizontal_sync_active = 40;
	params->dsi.horizontal_backporch = 160;
	params->dsi.horizontal_frontporch = 120;
	params->dsi.horizontal_active_pixel = FRAME_WIDTH;
	params->dsi.CLK_HS_POST = 36;
	params->dsi.PLL_CLOCK = 170;
	params->dsi.ssc_disable = 1;
	params->dsi.cont_clock = 1;

	MetaZone_Read(MZ_LCM_MAGIC, &magic);
	pr_info("[LCM] lcm_config_enable():%X\n", magic);
	if (magic == MZ_LCM_MAGIC_VALUE) {
		MetaZone_Read(MZ_LCM_LANE_NUM, &params->dsi.LANE_NUM);
		MetaZone_Read(MZ_LCM_CLOCK, &params->dsi.PLL_CLOCK);
		MetaZone_Read(MZ_LCM_HPW, &params->dsi.horizontal_sync_active);
		MetaZone_Read(MZ_LCM_HBP, &params->dsi.horizontal_backporch);
		MetaZone_Read(MZ_LCM_HFP, &params->dsi.horizontal_frontporch);
		MetaZone_Read(MZ_LCM_VPW, &params->dsi.vertical_sync_active);
		MetaZone_Read(MZ_LCM_VBP, &params->dsi.vertical_backporch);
		MetaZone_Read(MZ_LCM_VFP, &params->dsi.vertical_frontporch);
		MetaZone_Read(MZ_LCM_HEIGHT, &params->height);
		MetaZone_Read(MZ_LCM_WIDTH, &params->width);
		MetaZone_Read(MZ_LCD_POWER_DELAY, (unsigned int *)&lcd_power_delay);
		params->dsi.vertical_active_line = params->height;
		params->dsi.horizontal_active_pixel = params->width;

		pr_info("[LCM] lcm_config_params():\n");
		pr_info("[LCM]  mipi lane(%d)\n", params->dsi.LANE_NUM);
		pr_info("[LCM]  clk(%d)\n", params->dsi.PLL_CLOCK);
		pr_info("[LCM]  hpw(%d)\n", params->dsi.horizontal_sync_active);
		pr_info("[LCM]  hbp(%d)\n", params->dsi.horizontal_backporch);
		pr_info("[LCM]  hfp(%d)\n", params->dsi.horizontal_frontporch);
		pr_info("[LCM]  vpw(%d)\n", params->dsi.vertical_sync_active);
		pr_info("[LCM]  vbp(%d)\n", params->dsi.vertical_backporch);
		pr_info("[LCM]  vfp(%d)\n", params->dsi.vertical_frontporch);
		pr_info("[LCM]  height(%d)\n", params->height);
		pr_info("[LCM]  width(%d)\n", params->width);
		pr_info("[LCM]  lcd_power_delay(%d)\n", lcd_power_delay);
	}
	jac_lcm_analysis_mipi_params_form_metazone();
}

/* The LK has already turned the panel on and sent the init table. */
static void lcm_init(void)
{
}

static void mipi_power_off(void)
{
	lcm_vgp_supply_disable();
	vmch_set(0);
}

static void lcm_suspend(void)
{
	pr_info("[LCM] lcm_suspend()\n");
	push_table(lcm_suspend_setting, ARRAY_SIZE(lcm_suspend_setting), 1);
	tpd_panel_power_off(mipi_power_off);
}

static void lcm_resume(void)
{
	bool retained = tpd_panel_power_retained();

	if (!retained)
		lcm_vgp_supply_enable();
	pr_info("[LCM] lcm_resume()\n");
	lcm_set_gpio_output(GPIO_LCD_PWR_EN, 1);
	lcm_set_gpio_output(GPIO_LCD_RST, 0);
	if (!retained && lcd_power_delay > 2) {
		/* full power cycle of the panel, as the stock driver */
		vmch_set(0);
		lcm_set_gpio_output(GPIO_LCD_PWR_EN, 0);
		lcm_set_gpio_output(GPIO_LCD_SYS5V, 0);
		MDELAY(lcd_power_delay);
		vmch_set(1);
		lcm_set_gpio_output(GPIO_LCD_PWR_EN, 1);
		lcm_set_gpio_output(GPIO_LCD_SYS5V, 1);
	}
	MDELAY(20);
	lcm_set_gpio_output(GPIO_LCD_RST, 1);
	MDELAY(30);
	push_table(init_setting, mipi_para_line, 1);
}

LCM_DRIVER nt35532_fhd_dsi_vdo_truly_lcm_drv = {
	.name = "nt35532_fhd_dsi_vdo_truly",
	.set_util_funcs = lcm_set_util_funcs,
	.get_params = lcm_get_params,
	.init = lcm_init,
	.suspend = lcm_suspend,
	.resume = lcm_resume,
};
