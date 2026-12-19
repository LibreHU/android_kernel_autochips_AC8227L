/*
 * CPT 1024 x 600 LVDS panel of the Jancar AC8227L head units (PCB JAC10003).
 *
 * Rebuilt from the stock Jancar V1.1.80R6 kernel (cpt_1024_lvds.c, no source published), whose debug
 * information gives the functions, the variables and the LCM_PARAMS layout. The LK turns the panel on,
 * then passes "lcm=1-cpt_1024_lvds" and "display_bit=N" on the kernel command line: lcm_init() has
 * nothing to do, the driver gives the panel timings to the display driver and handles suspend / resume.
 *
 * Timings are the stock defaults. When the MetaZone holds a panel record (key 0x101DF = 0x51525354),
 * its values replace them, as in the stock driver; without a MetaZone driver, the weak MetaZone_Read()
 * of mt8127_stubs.c fails and the defaults stay.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 */

#include <linux/bitops.h>
#include <linux/err.h>
#include <linux/gpio.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/of.h>
#include <linux/of_gpio.h>
#include <linux/string.h>
#include "lcm_drv.h"
#include <linux/mtk_tpd_blank.h>
#include "cpt_1024_lvds.h"

/* Stock defaults */
#define FRAME_WIDTH		1024
#define FRAME_HEIGHT		600
#define DPI_PLL_CLOCK		52
#define HSYNC_PULSE_WIDTH	120
#define HSYNC_BACK_PORCH	120
#define HSYNC_FRONT_PORCH	80
#define VSYNC_PULSE_WIDTH	10
#define VSYNC_BACK_PORCH	10
#define VSYNC_FRONT_PORCH	15

/* MetaZone keys read by the stock driver (32-bit values) */
#define MZ_LCM_MAGIC		0x101DF
#define MZ_LCM_MAGIC_VALUE	0x51525354
#define MZ_LCM_WIDTH		0x101DD
#define MZ_LCM_HEIGHT		0x101DE
#define MZ_LCM_POLARITY		0x101E0	/* bits 0-3: clk, de, vsync, hsync; a set bit selects polarity 0 */
#define MZ_LCM_VE_JE_MODE	0x101E1	/* LVDS mapping: 0 VESA, 1 JEIDA */
#define MZ_LCM_VFP		0x101E4
#define MZ_LCM_VBP		0x101E5
#define MZ_LCM_VPW		0x101E6
#define MZ_LCM_HFP		0x101E7
#define MZ_LCM_HBP		0x101E8
#define MZ_LCM_HPW		0x101E9
#define MZ_LCM_CLOCK		0x101EA
#define MZ_LCD_POWER_DELAY	0x101A4	/* ms; above 2, resume pulses PMIC register 0x506 bit 14 */

#define PMIC_LCD_POWER_REG	0x506
#define PMIC_LCD_POWER_SHIFT	14

#define MDELAY(n) (lcm_util.mdelay(n))

/* drivers/misc/autochips/metazone (weak stand-in in drivers/misc/mediatek/mt8127_stubs.c) */
u32 MetaZone_Read(unsigned int u4Idx, unsigned int *pu4Data);
/* drivers/misc/mediatek/power/mt8127/pmic_mt6323.c */
void pmic_lock(void);
void pmic_unlock(void);
u32 pmic_config_interface(u32 RegNum, u32 val, u32 MASK, u32 SHIFT);

static LCM_UTIL_FUNCS lcm_util;
static unsigned int lcd_power_delay;
/* shared with nt35532_fhd_dsi_vdo_truly, as in the stock kernel */
int GPIO_LCD_PWR_EN = -1;
int GPIO_LCD_RST = -1;
int GPIO_LCD_SYS5V = -1;

void lcm_get_gpio(void)
{
	struct device_node *lcm = of_find_compatible_node(NULL, NULL, "mediatek,lcm");
	struct device_node *pins = of_find_compatible_node(NULL, NULL, "mediatek,ac8227l-gpio-ioctl");

	/* read like the stock driver; the stock suspend / resume only use the power GPIO */
	if (pins) {
		GPIO_LCD_RST = of_get_named_gpio(pins, "ac8227l_pin_47", 0);
		GPIO_LCD_SYS5V = of_get_named_gpio(pins, "ac8227l_pin_23", 0);
	}
	GPIO_LCD_PWR_EN = of_get_named_gpio(lcm, "lcm_power_gpio", 0);
	pr_info("[LCM] cpt_1024_lvds: power gpio %d, reset gpio %d, 5V gpio %d\n",
		GPIO_LCD_PWR_EN, GPIO_LCD_RST, GPIO_LCD_SYS5V);
	of_node_put(pins);
	of_node_put(lcm);
}

static void lcm_set_gpio_output(int gpio, unsigned int output)
{
	if (!gpio_is_valid(gpio))
		return;
	gpio_direction_output(gpio, output);
	gpio_set_value(gpio, output);
}

/* value of display_bit= on the kernel command line (written by the LK), 0 if absent */
static int get_display_bit(void)
{
	static const char key[] = "display_bit=";
	char buf[8] = { 0 };
	const char *p = strstr(saved_command_line, key);
	size_t n = 0;

	if (!p)
		return 0;
	p += sizeof(key) - 1;
	while (p[n] && p[n] != ' ' && n < sizeof(buf) - 1)
		n++;
	memcpy(buf, p, n);
	return simple_strtol(buf, NULL, 10);
}

static void lcm_set_util_funcs(const LCM_UTIL_FUNCS *util)
{
	memcpy(&lcm_util, util, sizeof(LCM_UTIL_FUNCS));
}

static void lcm_get_params(LCM_PARAMS *params)
{
	int display_bit = get_display_bit();
	unsigned int magic = 0, pol = 0;

	pr_info("lcm_get_params iDisplay_bit(%d)\n", display_bit);
	memset(params, 0, sizeof(LCM_PARAMS));

	params->type = LCM_TYPE_DPI;
	params->ctrl = LCM_CTRL_SERIAL_DBI;
	params->width = FRAME_WIDTH;
	params->height = FRAME_HEIGHT;
	params->io_select_mode = 0;

	params->dpi.PLL_CLOCK = DPI_PLL_CLOCK;
	params->dpi.ssc_disable = 1;
	params->dpi.clk_pol = LCM_POLARITY_FALLING;
	params->dpi.de_pol = LCM_POLARITY_RISING;
	params->dpi.vsync_pol = LCM_POLARITY_FALLING;
	params->dpi.hsync_pol = LCM_POLARITY_FALLING;
	params->dpi.hsync_pulse_width = HSYNC_PULSE_WIDTH;
	params->dpi.hsync_back_porch = HSYNC_BACK_PORCH;
	params->dpi.hsync_front_porch = HSYNC_FRONT_PORCH;
	params->dpi.vsync_pulse_width = VSYNC_PULSE_WIDTH;
	params->dpi.vsync_back_porch = VSYNC_BACK_PORCH;
	params->dpi.vsync_front_porch = VSYNC_FRONT_PORCH;
	params->dpi.format = display_bit == 6 ? LCM_DPI_FORMAT_RGB666 : LCM_DPI_FORMAT_RGB888;
	params->dpi.rgb_order = LCM_COLOR_ORDER_RGB;
	params->dpi.is_serial_output = 0;
	params->dpi.lvds_tx_en = 1;
	params->dpi.intermediat_buffer_num = 0;
	params->dpi.io_driving_current = LCM_DRIVING_CURRENT_2MA;

	MetaZone_Read(MZ_LCM_MAGIC, &magic);
	if (magic != MZ_LCM_MAGIC_VALUE)
		return;

	MetaZone_Read(MZ_LCM_POLARITY, &pol);
	params->dpi.clk_pol = (pol & BIT(0)) ? LCM_POLARITY_RISING : LCM_POLARITY_FALLING;
	params->dpi.de_pol = (pol & BIT(1)) ? LCM_POLARITY_RISING : LCM_POLARITY_FALLING;
	params->dpi.vsync_pol = (pol & BIT(2)) ? LCM_POLARITY_RISING : LCM_POLARITY_FALLING;
	params->dpi.hsync_pol = (pol & BIT(3)) ? LCM_POLARITY_RISING : LCM_POLARITY_FALLING;
	MetaZone_Read(MZ_LCM_CLOCK, &params->dpi.PLL_CLOCK);
	MetaZone_Read(MZ_LCM_HPW, &params->dpi.hsync_pulse_width);
	MetaZone_Read(MZ_LCM_HBP, &params->dpi.hsync_back_porch);
	MetaZone_Read(MZ_LCM_HFP, &params->dpi.hsync_front_porch);
	MetaZone_Read(MZ_LCM_VPW, &params->dpi.vsync_pulse_width);
	MetaZone_Read(MZ_LCM_VBP, &params->dpi.vsync_back_porch);
	MetaZone_Read(MZ_LCM_VFP, &params->dpi.vsync_front_porch);
	MetaZone_Read(MZ_LCM_HEIGHT, &params->height);
	MetaZone_Read(MZ_LCM_WIDTH, &params->width);
	MetaZone_Read(MZ_LCM_VE_JE_MODE, &params->dpi.lvds_ve_je_mode);
	MetaZone_Read(MZ_LCD_POWER_DELAY, &lcd_power_delay);

	pr_info("[LCM] lcm_config_params(): clk(%u) hpw(%u) hbp(%u) hfp(%u) vpw(%u) vbp(%u) vfp(%u)\n",
		params->dpi.PLL_CLOCK, params->dpi.hsync_pulse_width, params->dpi.hsync_back_porch,
		params->dpi.hsync_front_porch, params->dpi.vsync_pulse_width, params->dpi.vsync_back_porch,
		params->dpi.vsync_front_porch);
	pr_info("[LCM] height(%u) width(%u) lcm_pol(%u) ve_je_mode(%u)\n", params->height, params->width, pol,
		params->dpi.lvds_ve_je_mode);
}

static void lcm_init(void)
{
}

/* resume with a MetaZone power delay: PMIC register 0x506 bit 14 off, wait, on (stock behaviour) */
static int set_lcd_power_delay_kthread(void *unused)
{
	pmic_lock();
	pmic_config_interface(PMIC_LCD_POWER_REG, 0, 1, PMIC_LCD_POWER_SHIFT);
	pmic_unlock();
	MDELAY(lcd_power_delay);
	pmic_lock();
	pmic_config_interface(PMIC_LCD_POWER_REG, 1, 1, PMIC_LCD_POWER_SHIFT);
	pmic_unlock();
	return 0;
}

static void lvds_power_off(void)
{
	lcm_set_gpio_output(GPIO_LCD_PWR_EN, 0);
	MDELAY(20);
	pr_info("[LCM] cpt_1024_lvds suspend\n");
	lcm_vgp_supply_disable();
}

static void lcm_suspend(void)
{
	tpd_panel_power_off(lvds_power_off);
}

static void lcm_resume(void)
{
	if (tpd_panel_power_retained())
		return;

	if ((int)lcd_power_delay > 2) {
		struct task_struct *t = kthread_create(set_lcd_power_delay_kthread, NULL,
						       "set_lcd_power_delay_kthread");

		if (!IS_ERR(t))
			wake_up_process(t);
	}
	lcm_vgp_supply_enable();
	pr_info("[LCM] cpt_1024_lvds resume\n");
	lcm_set_gpio_output(GPIO_LCD_PWR_EN, 1);
}

LCM_DRIVER cpt_1024_lvds_lcm_drv = {
	.name = "cpt_1024_lvds",
	.set_util_funcs = lcm_set_util_funcs,
	.get_params = lcm_get_params,
	.init = lcm_init,
	.suspend = lcm_suspend,
	.resume = lcm_resume,
};
