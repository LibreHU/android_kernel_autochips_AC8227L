/*
 * Device tree helpers for the Autochips drivers ported from the AC8257 kernel.
 *
 * The stock AC8227L device tree names the reserved memory regions "atc-*" (atc-tvd, atc-wchvdi,
 * atc-noisereduce, atc-metazone-mem, atc-arm2-log-mem...), the AC8257 one "autochips,*". The stock
 * AC8227L drivers look up the "atc-*" names; these helpers try the stock name first, then the AC8257 one.
 *
 * This program is free software; you can redistribute it and/or modify it under the terms of the GNU
 * General Public License version 2 as published by the Free Software Foundation.
 */
#ifndef ATC_OF_H
#define ATC_OF_H

#include <linux/of.h>

/* Node by its stock AC8227L compatible, else by its AC8257 compatible (may be NULL). */
static inline struct device_node *atc_of_find(const char *stock, const char *ac8257)
{
	struct device_node *np = of_find_compatible_node(NULL, NULL, stock);

	if (!np && ac8257)
		np = of_find_compatible_node(NULL, NULL, ac8257);
	return np;
}

#endif /* ATC_OF_H */
