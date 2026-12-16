# Boot menu (JCAC10003)

Copy of `tools/bootmenu` of the device tree [`android_device_alps_8227l_demo`](https://github.com/LibreHU/android_device_alps_8227l_demo)
(branch `TWRP`, full documentation in French in its `README.md`), so that the kernel CI builds
`boot_bootmenu_ac8227l.img`: this kernel + the stock V1.1.21R7 Android ramdisk with the menu as `/init`.

At boot: TWRP / Android / Fastboot on the 1024 x 600 screen, Android by itself after 3 s; a touch pauses, a touch on
a card chooses. On a portrait framebuffer (MIPI 720 x 1280 or 800 x 1280 panel mounted in landscape, as on the
JAC_8229C2 or the UJC201) the menu is turned 90 degrees clockwise, like the stock logo, and centred; touch X is
inverted as in the stock `pointercal` files.

| Choice | Effect |
|---|---|
| TWRP | `boot-recovery` in `MISC`, then a reboot: the LK starts the `RECOVERY` partition |
| Android | `/init.stock` takes the name `/init` back and runs: init, ueventd, watchdogd and SELinux as the stock |
| Fastboot | `bootonce-bootloader` in `MISC`, then a reboot: fastboot of a **modified** LK only; a stock LK ignores it and starts Android |

No screen (no fb0 or unknown format): Android at once.

- `bootmenu.c`: static ARM32 (Cortex-A7), no libc, direct system calls.
- `build.sh`: clang + lld; `gen_ui.py` (Pillow, Roboto fonts under the Apache 2.0 licence in `fonts/`) writes
  `ui_data.h`.
- `ramdisk_bootmenu.py`: `/init` -> `/init.stock`, bootmenu -> `/init` in a stock ramdisk.

Not tried on a unit with this kernel. Back: flash `boot_ac8227l.img` or the stock `boot.img` (SP Flash Tool,
Download tab, BOOTIMG only; never Format All nor Firmware Upgrade).
