# android_kernel_autochips_ac8227l

Kernel work for car head units built on the **Autochips AC8227L**, a derivative of the
MediaTek MT8127 (4× Cortex-A7, 32-bit ARMv7, Mali-450 MP4 "Utgard" GPU). Stock units run
Android 8.1 on a 3.18 kernel.

**Status: starting point.** `main` holds the imported MT8127 base. It builds in CI
(see below) but does not boot on an AC8227L unit yet.

## What is on `main`

| Kernel | What it is | Why it is here |
|---|---|---|
| 3.10.96 | Amazon MT8127 kernel as maintained for LineageOS (`cm-14.1`). Snapshot without history. | Most complete public MT8127 BSP: MT6323 PMIC, connectivity (`combo`, `conn_soc`: WMT, Wi-Fi, BT, GPS, FM, MT6627 / MT6625L), Mali-450 driver in `drivers/misc/mediatek/gpu/mt8127/mali`. Builds and boots on real MT8127 devices. |

Details and the part-by-part comparison with the stock kernel: [LIBREHU.md](LIBREHU.md).

## Sources

- amazon-oss: <https://github.com/amazon-oss/android_kernel_amazon_mt8127> (branch `cm-14.1`, commit `5b09641`)

## Looked at, not kept

| Tree | Kernel | Reason |
|---|---|---|
| [Iscle/android_kernel_autochips_ac8227l](https://github.com/Iscle/android_kernel_autochips_ac8227l) | 3.18.119 | Aimed at the AC8227L (`ac8227l_defconfig`, `8227L_demo.dts`), but connectivity (`conn_soc`) and the MT8127 Mali platform code are missing; the author's last commit says "still not building". |
| [obraxys/kernel_3.18.79](https://github.com/obraxys/kernel_3.18.79) | 3.18.79 | MediaTek ALPS 3.18.79 for the MT6580 (other SoC). Same 3.18.79 version as recent stock kernels. |
| [Goshin/android_kernel_mediatek](https://github.com/Goshin/android_kernel_mediatek) | 3.18.19 | Generic MediaTek tree with only a trial MT8127 defconfig; Midgard GPU driver, no Utgard. |
| [f-izzo/android_kernel_amazon_mt8127d](https://github.com/f-izzo/android_kernel_amazon_mt8127d) | 3.10.54 | Original Amazon source drop; the amazon-oss tree is the same family with later fixes. |
| [andrew264/android_kernel_lenovo_mt8127](https://github.com/andrew264/android_kernel_lenovo_mt8127) | 3.10.108 | Lenovo MT8127 tree, same generation as amazon-oss. Fallback if a driver is missing there. |

## Known gaps

- Recent stock kernels are **Linux 3.18.79+** (Linaro GCC 6.3.1, built November 2025); older
  units ran 3.18.22. Both are Autochips' own MediaTek ALPS 3.18 tree, with a device tree.
- This 3.10 tree has **no device tree** for the MT8127 (board files in `arch/arm/mach-mt8127/`).
  The stock device tree renames every MT8127 block to `mediatek,ac8227l-*` and cannot be used as is.
- Autochips-specific drivers are not in this tree: ARM2 coprocessor link (`autochips,dualarm-dev`),
  config store (`atc,metazone`), reverse camera (`backcar`), TV decoder / AV-in (`atc,tvd`),
  de-interlacer, noise reduction, write channel, TVE, LVDS display path, TDA7729 audio.
  The 4.9 versions of most of them are in
  [android_kernel_autochips_ac8257_4.9](https://github.com/LibreHU/android_kernel_autochips_ac8257_4.9)
  (`drivers/misc/autochips/`); they are device-tree drivers.

## Build

CI: [.github/workflows/build.yml](.github/workflows/build.yml), on every push to `main`.

```bash
mkdir -p out
ARCH=arm CROSS_COMPILE=arm-linux-androideabi- scripts/kconfig/merge_config.sh -O out \
  arch/arm/configs/mt8127_defconfig arch/arm/configs/ford.config
make O=out ARCH=arm CROSS_COMPILE=arm-linux-androideabi- HOSTCC="gcc -fcommon" -j"$(nproc)"
```

`ford.config` sets the board (`CONFIG_ARCH_MTK_PROJECT="ford"`, Amazon Fire 7 2015: MT8127,
1024×600 LVDS), the closest board of this tree. Toolchain: AOSP GCC 4.9 `arm-linux-androideabi` (LineageOS mirror, branch `lineage-17.1`).
Output: `out/arch/arm/boot/zImage`. The CI keeps it with `.config`, `System.map` and the build
log as artifacts, and in the `latest-main` prerelease. No boot image is packed yet: the kernel
does not boot on AC8227L units.

## Next steps

1. Keep `main` building in CI.
2. Port the Autochips drivers from the AC8257 4.9 tree.
3. Compare against the stock kernel config and device tree of an AC8227L unit.

## License

GPL-2.0, as the imported sources (see `COPYING`). Credit to the amazon-oss / LineageOS
contributors, MediaTek, Autochips and the original vendors.
