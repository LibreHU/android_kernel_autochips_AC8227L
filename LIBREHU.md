# LibreHU notes: kernel base for the Autochips AC8227L

This branch is the MediaTek MT8127 kernel base chosen for AC8227L head units
(AC8227L = MediaTek MT8127 derivative: 4x Cortex-A7, 32-bit ARMv7, Mali-450 MP4).

## Source

- Repository: https://github.com/amazon-oss/android_kernel_amazon_mt8127
- Branch: `cm-14.1`, commit `5b09641236e6d94fd08e135679ab86f88bbfc528` (2026-11-13)
- Imported as one commit without the upstream history, to keep this repository small.
- Kernel 3.10.96. MediaTek MT8127 BSP as shipped by Amazon, maintained for LineageOS.

## Why this base

It is the most complete public MT8127 kernel found, and it builds and boots on
real MT8127 hardware (LineageOS devices). It covers the AC8227L parts:

| Part | Stock AC8227L | This tree |
|---|---|---|
| SoC | MT8127 (renamed AC8227L) | `ARCH_MT8127`, `mt8127_defconfig` |
| PMIC | MT6323 | MT6323 drivers |
| Connectivity | MT8127 consys (`conn_soc`) + MT6627 RF (FM firmware `mt6627_fm_*`), MT6625L | `connectivity/combo`, `conn_soc`, MT6627 / MT6625 support |
| GPU | Mali-450 MP4 (Utgard) | `drivers/misc/mediatek/gpu/mt8127/mali` |

Trees that were checked and not kept: Iscle's AC8227L 3.18.119 tree (connectivity and
MT8127 Mali code removed, does not build), the MT6580 ALPS 3.18.79 tree (other SoC),
Goshin 3.18.19, f-izzo 3.10.54, Lenovo TB3-710F 3.10.108.

## What is not in this tree

The stock kernel is **Linux 3.18.22** (GCC 4.8, built February 2020). It is Autochips'
own MediaTek ALPS 3.18 tree. Its device tree renames every MT8127 block to
`mediatek,ac8227l-*` and adds Autochips drivers that no public tree has:

- `atc,metazone`, `atc,metazone-mem` (config store)
- `mediatek,ac8227l-backcar` (reverse camera), `atc,tvd` (TV decoder / AV-in)
- `Autochips,de-interlance`, `Autochips,noisereduce`, `Autochips,tve`, `Autochips,writechannel`
- `autochips,dualarm-dev` (second ARM core), `autochips,tda7729`, `autochips,xyaudio37xx` (audio)
- LVDS / TVE display outputs (`mediatek,ac8227l-disp-lvds`, `-disp-tve`)

These have to be ported or written. The stock device tree cannot be used as is
with this kernel (different compatibles).

## License

GPL-2.0, see `COPYING`.
