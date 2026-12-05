# android_kernel_autochips_ac8227l

Kernel work for car head units built on the **Autochips AC8227L**, a derivative of the
MediaTek MT8127 (4× Cortex-A7, 32-bit ARMv7, Mali-450 MP4 "Utgard" GPU). Stock units run
Android 8.1 on a 3.18 kernel.

**Status: starting point.** The branches below are imported bases. None of them builds or
boots on an AC8227L unit yet.

## Branches

| Branch | Kernel | What it is | Why it is here |
|---|---|---|---|
| `base/iscle-ac8227l-3.18.119` | 3.18.119 | Iscle's tree: MediaTek ALPS 3.18 with MT8127 files, `arch/arm/configs/ac8227l_defconfig` (project `8227L_demo`, `CONSYS_8127`, Mali-450, LVDS panel `cpt_clap070wp03xg_lvds`, 1280×800) and `arch/arm/boot/dts/8227L_demo.dts`. Full upstream history (3 commits). The author's last commit says "still not building". | **Main base.** Same kernel series as stock (3.18) and already aimed at the AC8227L. |
| `base/alps-o1-mt6580-3.18.79` | 3.18.79 | MediaTek ALPS 3.18.79 tree for the MT6580 (32-bit Cortex-A7, Mali Utgard), committed as "aosp_8.1" by its author, with build notes in `readme`. Full upstream history (1 commit). | Reference for Android 8.1-era ALPS 3.18 code on a close 32-bit SoC. The kernel version matches one of the versions reported for stock units. |
| `base/amazon-mt8127-3.10.96` | 3.10.96 | Amazon MT8127 kernel as maintained for LineageOS (`cm-14.1`). Snapshot without history; the commit message gives the source commit. | Complete MT8127 drivers that the 3.18 bases lack: connectivity (`combo`, `conn_soc`: WMT, Wi-Fi, BT, GPS, FM) and the Mali-450 driver in `drivers/misc/mediatek/gpu/mt8127/mali`. |

`main` holds this README only.

## Sources

- Iscle: <https://github.com/Iscle/android_kernel_autochips_ac8227l> (branch `ac8227l`, commit `947d777`)
- obraxys: <https://github.com/obraxys/kernel_3.18.79> (branch `master`, commit `c1cd3e2`)
- amazon-oss: <https://github.com/amazon-oss/android_kernel_amazon_mt8127> (branch `cm-14.1`, commit `5b09641`)

## Looked at, not imported

| Tree | Kernel | Reason |
|---|---|---|
| [Goshin/android_kernel_mediatek](https://github.com/Goshin/android_kernel_mediatek) | 3.18.19 | Generic MediaTek tree with only a trial MT8127 defconfig; Midgard GPU driver, no Utgard. |
| [f-izzo/android_kernel_amazon_mt8127d](https://github.com/f-izzo/android_kernel_amazon_mt8127d) | 3.10.54 | Original Amazon source drop; the amazon-oss tree is the same family with later fixes. |
| [andrew264/android_kernel_lenovo_mt8127](https://github.com/andrew264/android_kernel_lenovo_mt8127) | 3.10.108 | Lenovo MT8127 tree, same generation as amazon-oss. Fallback if a driver is missing there. |

## Known gaps

- Autochips-specific drivers are in none of these trees (display and LVDS path, reverse
  camera, AV-in / TV decoder, MCU link...). They have to come from the stock kernel of a unit.
- `ac8227l_defconfig` enables `CONFIG_MTK_COMBO_CHIP_CONSYS_8127`, but the Iscle tree has no
  `conn_soc` driver. The amazon-oss tree has one.
- Both 3.18 bases carry the generic Mali Utgard driver (`drivers/gpu/arm/mali`) with only the
  ARM reference platform (`platform/arm`). The MT8127 platform code is in the amazon-oss tree.
- The exact stock kernel version is not confirmed: owners report 3.18.22 and 3.18.79.
  Read `/proc/version` and `/proc/config.gz` on a unit to settle it.

## Next steps

1. Create a working branch from `base/iscle-ac8227l-3.18.119` and make it build
   (the obraxys `readme` builds with a Linaro GCC 6.4.1 `arm-eabi` toolchain).
2. Port `conn_soc` / `combo` and compare the Mali driver with the amazon-oss tree.
3. Compare against the stock kernel config and device tree of an AC8227L unit.

## License

GPL-2.0, as the imported sources (see `COPYING` in each base branch). Credit to Iscle,
obraxys, the amazon-oss / LineageOS contributors, MediaTek and the original vendors.
