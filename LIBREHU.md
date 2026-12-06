# LibreHU notes: kernel base for the Autochips AC8227L

`main` is a MediaTek ALPS 3.18.79 tree with the MT8127 platform code added, aimed at
AC8227L head units (AC8227L = MediaTek MT8127 derivative: 4x Cortex-A7, 32-bit ARMv7,
Mali-450 MP4).

## How the tree was put together

1. Core: [obraxys/kernel_3.18.79](https://github.com/obraxys/kernel_3.18.79), commit
   `c1cd3e25b` ("aosp_8.1", 2018-09-09). MediaTek ALPS O1 3.18.79 for the MT6580.
2. MT8127 platform: the 378 files Iscle added in
   [Iscle/android_kernel_autochips_ac8227l](https://github.com/Iscle/android_kernel_autochips_ac8227l)
   (`9581a83..947d777`). None of them exists in the obraxys tree. Of Iscle's 9 edits to shared
   files, only these are kept: MT6323 PMIC core in `drivers/mfd/Kconfig` and `Makefile`, MT8127
   cases in `drivers/misc/mediatek/emi_mbw/mt_emi_bm.c`. The others commented out code for
   other SoCs or changed whitespace.
3. Placeholder panel `cpt_clap070wp03xg_lvds` from the MediaTek 3.18 tree Iscle started from,
   added to the LCM list.
4. `arch/arm/configs/ac8227l_defconfig`: Iscle's defconfig, itself the stock Jancar config
   with platform `mt8127`.

## Stock kernel (reference)

`JCAC10003-OC2-V1.1.80R6` (November 2025): `Linux version 3.18.79+ (jac0416@jacxp) (gcc
version 6.3.1 20170404 (Linaro GCC 6.3-2017.05))`. Debug info of the stock `vmlinux` lists the
source files Jancar compiles in, among them:

- `drivers/misc/autochips/`: `arm2_log`, `avin`, `backcar`, `boot_state`, `di/{di,pmx,vdp}`,
  `dualarm`, `libosal`, `nr/AC8227L`, `tvd`, `wch`. Same layout as the AC8257 4.9 tree.
- `drivers/misc/jancar/`: `gpios`, `ir_tv`, `mfi_encrypt`.
- `drivers/misc/mediatek/*/ac8227l`: the same platform directories as the `mt8127` ones here
  (dramc, emi_bwl, freqhopping, jpeg, leds, m4u, pmic_wrap, power, pwm, thermal, uart, usb20,
  usb21, vibrator, video, videocodec), plus `tve`, `metazone`, `lcm/CPT_1024_LVDS`.
- `sound/soc/mediatek/ac8227l/`, codecs `tda7729` and `mt6392-codec`.
- `drivers/clk/mediatek/clk-ac8227l.c`, `drivers/clocksource/arch_timer_ac8227l.c`.
- Touch: GT928 (stock config `TOUCHSCREEN_MTK_GT928`), focaltech, hyn, jadard, synaptics_dsx.

Wi-Fi, Bluetooth, GPS and FM come as out-of-tree modules built for `3.18.79+`
(`wmt_drv.ko`, `wmt_chrdev_wifi.ko`, `wlan_drv_gen2.ko`, `bt_drv.ko`, `gps_drv.ko`,
`fmradio_drv.ko`).

## Stock device tree

The stock device tree renames every MT8127 block to `mediatek,ac8227l-*` and adds:

- `atc,metazone`, `atc,metazone-mem` (config store)
- `mediatek,ac8227l-backcar` (reverse camera), `atc,tvd` (TV decoder / AV-in)
- `Autochips,de-interlance`, `Autochips,noisereduce`, `Autochips,tve`, `Autochips,writechannel`
- `autochips,dualarm-dev` (second ARM core), `autochips,tda7729`, `autochips,xyaudio37xx` (audio)
- LVDS / TVE display outputs (`mediatek,ac8227l-disp-lvds`, `-disp-tve`)
- reserved memory for the ARM2 core, metazone, reverse camera frames, TV decoder buffers

The 4.9 versions of most of these drivers are in
https://github.com/LibreHU/android_kernel_autochips_ac8257_4.9 (`drivers/misc/autochips/`).
Board parts (I2C sound processor, touch, MFi chip, keys) are in the `ODMDTBO` overlay
partition of stock units.

## License

GPL-2.0, see `COPYING`.
