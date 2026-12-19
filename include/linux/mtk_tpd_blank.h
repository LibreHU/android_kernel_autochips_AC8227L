/* Shared panel and touch supply on Jancar head units. GPL v2. */
#ifndef _LINUX_MTK_TPD_BLANK_H
#define _LINUX_MTK_TPD_BLANK_H

#include <linux/types.h>

#ifdef CONFIG_TOUCHSCREEN_MTK
void tpd_panel_power_off(void (*power_off)(void));
bool tpd_panel_power_retained(void);
void tpd_panel_shutdown(void);
#else
static inline void tpd_panel_power_off(void (*power_off)(void))
{
	power_off();
}

static inline void tpd_panel_shutdown(void)
{
}

static inline bool tpd_panel_power_retained(void)
{
	return false;
}
#endif
#endif
