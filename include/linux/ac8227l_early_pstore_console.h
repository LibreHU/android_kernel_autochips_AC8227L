/*
 * Early kernel log in the pstore console zone (bring-up aid of the AC8227L kernel).
 * drivers/misc/librehu/early_pstore_console.c
 */
#ifndef _LINUX_AC8227L_EARLY_PSTORE_CONSOLE_H
#define _LINUX_AC8227L_EARLY_PSTORE_CONSOLE_H

#ifdef CONFIG_AC8227L_EARLY_PSTORE_CONSOLE
void ac8227l_early_pstore_console_init(void);
void ac8227l_early_pstore_console_stop(void);
#else
static inline void ac8227l_early_pstore_console_init(void) { }
static inline void ac8227l_early_pstore_console_stop(void) { }
#endif

#endif
