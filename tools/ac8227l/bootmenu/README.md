# Boot menu (JCAC10003)

Derived from the device tree `tools/bootmenu` (TWRP branch). The kernel CI builds one experimental
`boot_bootmenu_ac8227l.img` for the two [stock profiles](../../../docs/STOCK.md) from r80 onwards.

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
python3 ramdisk_bootmenu.py ../stock/boot_ramdisk_v1.1.21r7.cpio.gz \
  ../stock/boot_ramdisk_v1.1.80r6.cpio.gz bootmenu "$tmp/dual.gz"
sh build.sh "$tmp/profile-test"
python3 test_profiles.py "$tmp/profile-test" "$tmp/dual.gz"
```

Append two extracted vendor directories (21R7 first) to the last command to check real build properties
and Jancar script placement. Hardware validation is pending. Keep the original boot image for recovery.
