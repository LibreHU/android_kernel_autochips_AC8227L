// SPDX-License-Identifier: GPL-2.0
/*
 * Keymap "rc-jancar" of the stock Jancar AC8227L kernel (drivers/media/rc/keymaps/rc-jancar.c of the
 * V1.1.80R6 kernel, not published). Rebuilt from the stock kernel binary: NEC, 767 entries where scancode N
 * gives the Linux key code N (1 to KEY_MAX). The stock device tree uses it for its "gpio-ir-receiver"
 * node (linux,rc-map-name = "rc-jancar").
 *
 * The stock table is a static array; here it is filled at init with the same values.
 */

#include <linux/init.h>
#include <linux/input.h>
#include <linux/module.h>
#include <media/rc-map.h>

static struct rc_map_table jancar[KEY_MAX];

static struct rc_map_list jancar_map = {
	.map = {
		.scan    = jancar,
		.size    = ARRAY_SIZE(jancar),
		.rc_type = RC_TYPE_NEC,
		.name    = RC_MAP_JANCAR,
	}
};

static int __init init_rc_map_jancar(void)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(jancar); i++) {
		jancar[i].scancode = i + 1;
		jancar[i].keycode = i + 1;
	}
	return rc_map_register(&jancar_map);
}

static void __exit exit_rc_map_jancar(void)
{
	rc_map_unregister(&jancar_map);
}

module_init(init_rc_map_jancar)
module_exit(exit_rc_map_jancar)

MODULE_LICENSE("GPL");
