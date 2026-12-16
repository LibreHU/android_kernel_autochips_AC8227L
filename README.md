# android_kernel_autochips_ac8227l

Kernel work for car head units built on the **Autochips AC8227L**, a derivative of the
MediaTek MT8127 (4× Cortex-A7, 32-bit ARMv7, Mali-450 MP4 "Utgard" GPU). Stock units run
Android 8.1 on a MediaTek ALPS **3.18.79** kernel with a device tree.

**Status: bring-up.** `main` holds a MediaTek ALPS 3.18.79 tree with the MT8127 platform code added. Tested on a
JCAC10003 unit with the `recovery_test` image only (stock `BOOTIMG` untouched): since 09/12/2026 it boots
Android; display, touch and backlight work since r56, MCU, Wi-Fi and Bluetooth since r58; not complete yet. Test log and fixes:
[docs/STATUS.md](docs/STATUS.md). Do not flash it to `BOOTIMG`.

## What is on `main`

| Part | Origin | Notes |
|---|---|---|
| Core kernel, MediaTek ALPS O1 framework | [obraxys/kernel_3.18.79](https://github.com/obraxys/kernel_3.18.79) (commit `c1cd3e2`, 2018-09-09), merged as the second parent of the switch commit | MediaTek ALPS 3.18.79 for the MT6580, a 32-bit Cortex-A7 SoC like the MT8127. Same kernel version and Android release (O1 = 8.1) as the stock AC8227L kernel. The shared MediaTek makefiles already know `ARCH_MT8127`. |
| MT8127 platform code (378 files) | [Iscle/android_kernel_autochips_ac8227l](https://github.com/Iscle/android_kernel_autochips_ac8227l) (commits `3e25118`, `947d777`, 2021) | `drivers/misc/mediatek/*/mt8127` (dramc, m4u, pmic_wrap, power, thermal, usb20, video, videocodec…), MT8127 sound (`sound/soc/mediatek/mt8127`), clocks, pinctrl, scpsys, MT6323 PMIC core, MMC host, keypad, `mt8127.dts`, `ac8227l_dtbo.dts`, `8227L_demo.dts`. |
| `ac8227l_defconfig` | Stock Jancar config (IKCONFIG of `JCAC10003-OC2-V1.1.80R6`), through Iscle's defconfig | Platform `mt8127` instead of `ac8227l`. Audited on 08/12/2026 ([docs/AUDIT.md](docs/AUDIT.md)): no gap left with the Android 8.1 `android-base.cfg` for 3.18, vermagic `3.18.79+ SMP preempt mod_unload modversions ARMv7` like the stock vendor modules. |
| Autochips drivers (`drivers/misc/autochips/`) | [android_kernel_autochips_ac8257_4.9](https://github.com/LibreHU/android_kernel_autochips_ac8257_4.9) (`stable-4.9.337`, `086ddcb8d`), same driver family as the stock kernel | ARM2 link (`dualarm`), config store (`metazone`), reverse camera (`backcar`), AV-in (`avin`), TV decoder (`tvd`), write channel, de-interlacer, noise reduction, `arm2_log`, `boot_state`, `libosal`. Back-ported to 3.18, stock device-tree names, stock `vdi` power domain, stock reserved-memory layout. Built, not tried on a unit: [docs/AUTOCHIPS.md](docs/AUTOCHIPS.md). |
| Panel | `nt35532_fhd_dsi_vdo_truly`, `cpt_1024_lvds` | MIPI DSI (timings and init table from the MetaZone, portrait 720×1280 units such as JAC_8229C2; tried on a JAC_8229C2 on 2026-12-16 with kernel r78: screen OK) and 1024×600 LVDS drivers rebuilt from the stock ones; the LK picks one with `lcm_index=` (0 MIPI, 1 LVDS). |
| Jancar drivers (`drivers/misc/jancar/`) | Rebuilt from the stock kernel binary (debug info + disassembly) | `/dev/gpios_ioctl` + `/proc/jancar/app_mute` + LED (`gpios`), wired IR output `/dev/ir_tv` (`ir_tv`), anti-copy chip check `/proc/mfi_encrypt` (`mfi_encrypt`, not the Apple MFi chip), IR remote keymap `rc-jancar`. Built, not tried on a unit. |
| CarPlay (parts 1 and 2 of 3) | AC8257 `carplay.c` and `f_iap2.c` + stock behaviour | iPhone role switch (`/sys/carplay`), MUSB session hooks, MUSB attributes and `/sys/atc2ctl`, software-forced USB role (`a_host` / `b_peripheral`), `iap2` and `ncm` gadget functions (`/dev/iAP2Dev`, CarPlay uevents), `/sys/class/dual_role_usb/otg`, as in the stock kernel. The CarPlay call PCM is still missing: [docs/CARPLAY.md](docs/CARPLAY.md). |

The previous base, the Amazon MT8127 kernel 3.10.96 with its CI, is kept on the branch
[`mt8127-3.10.96`](https://github.com/LibreHU/android_kernel_autochips_ac8227l/tree/mt8127-3.10.96).

Details and the part-by-part comparison with the stock kernel: [LIBREHU.md](LIBREHU.md).

Full reference (French), every subsystem with its source, interfaces, stock comparison and test state:
[docs/KERNEL.md](docs/KERNEL.md); every commit and CI build: [docs/HISTORY.md](docs/HISTORY.md).

Documentation (French): [docs/README.md](docs/README.md): build, status, how the tree was put together, stock
firmware analysis (boot.img, mounts, device tree), MCU protocol, porting plan from the AC8257 tree.

## Looked at, not kept as main

| Tree | Kernel | Reason |
|---|---|---|
| [amazon-oss/android_kernel_amazon_mt8127](https://github.com/amazon-oss/android_kernel_amazon_mt8127) | 3.10.96 | Most complete public MT8127 BSP, builds and boots on MT8127 tablets, but no device tree: the Autochips drivers (device-tree drivers) do not fit. Kept on branch `mt8127-3.10.96`. |
| [Iscle/android_kernel_autochips_ac8227l](https://github.com/Iscle/android_kernel_autochips_ac8227l) | 3.18.119 | Its MT8127 platform code is used here. Its core is a MediaTek tree for the MT6735 / MT6755 (Huawei), not O1; the author's last commit says "still not building". |
| [Goshin/android_kernel_mediatek](https://github.com/Goshin/android_kernel_mediatek) | 3.18.19 | Generic MediaTek tree with only a trial MT8127 defconfig; Midgard GPU driver, no Utgard. |
| [f-izzo/android_kernel_amazon_mt8127d](https://github.com/f-izzo/android_kernel_amazon_mt8127d) | 3.10.54 | Original Amazon source drop; the amazon-oss tree is the same family with later fixes. |
| [andrew264/android_kernel_lenovo_mt8127](https://github.com/andrew264/android_kernel_lenovo_mt8127) | 3.10.108 | Lenovo MT8127 tree, same generation as amazon-oss. |

## Known gaps

- Autochips drivers are built but not tried. Still missing: the Linux-side reverse-camera path of the stock
  `avin` driver, part of `tvd`, `wch` and `di` (stock code the AC8257 tree does not have), CMDQ, the
  `ATC_AOSP_ENHANCEMENT` core changes, TVE ([docs/AUTOCHIPS.md](docs/AUTOCHIPS.md)).
- CarPlay: call PCM ([docs/CARPLAY.md](docs/CARPLAY.md)); stock USB "DVR" mode (`usb0=dvre`).
- The reserved memory and the reverse-camera GPIO follow the JCAC10003 firmware (V1.1.80R6 and V1.1.21R7 have the
  same device tree, ODMDTBO, ARM2 and kernel config). Other models use
  another layout (JCAC10S08 for example). The stock preloader reads the `/reserved-memory/` nodes by name from
  the boot image and halts the unit if one is missing: never rename them.
- The device tree is still the MT8127 one for the rest. The stock AC8227L device tree renames every
  MT8127 block to `mediatek,ac8227l-*`.
- Wi-Fi, Bluetooth, GPS and FM are out-of-tree MediaTek modules on stock units too
  (`wmt_drv.ko`, `wlan_drv_gen2.ko`, `bt_drv.ko`, `gps_drv.ko`, `fmradio_drv.ko`, combo chip
  `CONSYS_8127`, FM `MT6627`). This tree only has the connectivity adapter. They are built with `MODVERSIONS`:
  the CI publishes `Module.symvers` to check their symbol CRCs against each build ([docs/AUDIT.md](docs/AUDIT.md)).
- Stock command-line keys not handled yet: `usb0=` / `usb1=` DVR mode, `usbo=` / `usb1=` port speed, `cpu_config=`
  ([docs/STOCK.md](docs/STOCK.md)).
- Mali-450 GPU: MT8127 platform glue from the BQ Aquaris M10 3.18 kernel (GPL), checked against the stock binary,
  not confirmed on a unit yet.

## Build

CI: [.github/workflows/build.yml](.github/workflows/build.yml), on every push to `main`.

```bash
mkdir -p out
make O=out ARCH=arm SUBARCH=arm TARGET_ARCH=arm CROSS_COMPILE=arm-linux-androideabi- ac8227l_defconfig
make O=out ARCH=arm SUBARCH=arm TARGET_ARCH=arm CROSS_COMPILE=arm-linux-androideabi- HOSTCC="gcc -fcommon" -j"$(nproc)"
```

Toolchain: AOSP GCC 4.9 `arm-linux-androideabi` (LineageOS mirror, branch `lineage-17.1`),
the compiler MediaTek ALPS O1 uses for 32-bit kernels. Stock kernels are built with Linaro
GCC 6.3.1 (2017.05); the Linaro release server no longer serves it.
Output: `out/arch/arm/boot/zImage-dtb` (kernel + `ac8227l_dtbo.dtb`). The CI keeps it with
`.config`, `System.map`, `Module.symvers` and the build log as artifacts, and in the `latest-main` prerelease,
with untested boot / recovery images packed with the stock V1.1.21R7 ramdisks of the project owner's unit
(`tools/ac8227l/`, [docs/BUILD.md](docs/BUILD.md)).

## Next steps

1. Get `main` building in CI.
2. ~~Port the Autochips drivers from the AC8257 4.9 tree.~~ Built (07/12/2026); rebuild the stock-only parts.
3. Write the AC8227L device tree from the stock one (base DTB + `ODMDTBO` overlay), one per model.
4. ~~Add the `CPT_1024_LVDS` panel and the TDA7729 codec~~ (done).
5. ~~Audit the kernel; rebuild the Jancar drivers~~ (08/12/2026); finish CarPlay (call PCM; iAP2 and NCM done 08/12/2026).

## License

GPL-2.0, as the imported sources (see `COPYING`). Credit to MediaTek, Autochips, the
obraxys and Iscle trees, the amazon-oss / LineageOS contributors and the original vendors.
