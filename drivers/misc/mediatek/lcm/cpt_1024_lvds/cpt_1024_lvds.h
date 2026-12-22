/*
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 */

#ifndef __CPT_1024_LVDS_H__
#define __CPT_1024_LVDS_H__

void lcm_get_gpio(void);

/* panel GPIOs read from the device tree by lcm_get_gpio(), -1 when absent */
extern int GPIO_LCD_PWR_EN;
extern int GPIO_LCD_RST;
extern int GPIO_LCD_SYS5V;

#endif
