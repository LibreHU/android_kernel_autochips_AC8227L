# Boot menu (JCAC10003)

Derived from the device tree `tools/bootmenu` (TWRP branch). The kernel CI builds one experimental
`boot_bootmenu_ac8227l.img` for the two [stock profiles](../../../docs/STOCK.md) from r80 onwards.

The menu fills 1024 × 600, 1280 × 720 and 1280 × 800 screens. The renderer selects a native
layout from the visible dimensions of fb0, independently of the Android profile. A portrait
framebuffer (720 × 1280 or 800 × 1280) rotates clockwise. Other large panels retain a centred
1024 × 600 layout. Jancar GT9xx touch uses the raw 600-unit landscape Y axis on these units.
Each card takes its hit area from its displayed position. Inverted X has no effect on selection.

Android starts after 3 seconds. Touch pauses the countdown. Release on the same card to confirm.

| Choice | Effect |
|---|---|
| TWRP | `boot-recovery` in `MISC`, then a reboot: the LK starts the `RECOVERY` partition |
| Android | `/init.stock` takes the name `/init` back and runs: init, ueventd, watchdogd and SELinux as the stock |
| Fastboot | `bootonce-bootloader` in `MISC`, then a reboot: fastboot of a **modified** LK only; a stock LK ignores it and starts Android |

No screen (no fb0 or unknown format): Android at once.

- `bootmenu.c`: static ARM32 (Cortex-A7), no libc, direct system calls.
- `build.sh`: clang + lld; `gen_ui.py` (Pillow, Roboto fonts under the Apache 2.0 licence in `fonts/`) writes
  `ui_data.h` and per-resolution previews. The default binary expects two stock profiles.
  For an existing single Android ramdisk (e.g. LineageOS), build with `sh build.sh --single /absolute/output/path`.
  This version restores only `/init.stock` and needs no VENDOR probe.
- `ramdisk_bootmenu.py` stores the common files once, with the menu at `/init`, the 21R7 binary
  at `/init.stock` and four 80R6 alternatives suffixed `.80r6`. Unexpected differences fail the build.
- `profiles.h` checks the read-only VENDOR build and Jancar import layout. Only when unreadable,
  the two known panel indices provide a fallback. PID 1 restores the selected files in RAM and
  removes the unused variants before executing Android. An inconsistent profile disables Android.
- `test_profiles.py` runs the same selection and file operations on ARM under QEMU. It checks both
  stock trees, including the two executables, modes and symlinks. No device or mount is required.

From this directory with clang, lld, Pillow and qemu-user installed, run the checks as follows.

```sh
tmp=$(mktemp -d)
sh build.sh
sh build.sh --display-test "$tmp/display-test"
qemu-arm "$tmp/display-test"
python3 ramdisk_bootmenu.py ../stock/boot_ramdisk_v1.1.21r7.cpio.gz \
  ../stock/boot_ramdisk_v1.1.80r6.cpio.gz bootmenu "$tmp/dual.gz"
sh build.sh "$tmp/profile-test"
python3 test_profiles.py "$tmp/profile-test" "$tmp/dual.gz"
```

Append two extracted vendor directories (21R7 first) to the last command to check real build properties
and Jancar script placement. Hardware validation is pending. Keep the original boot image for recovery.
