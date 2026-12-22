# Historique du noyau AC8227L (`main`), commit par commit et build par build

Généré depuis git et la liste des builds GitHub Actions. **rN** = numéro du build CI (`run_number`) sur `main`. Un commit poussé avec d'autres est compilé par le build du dernier ; les commits `[skip ci]` (documentation) n'ont pas de build. Messages de commit recopiés tels quels (anglais), sans les lignes de co-auteur. Essais sur l'unité : [STATUS.md](STATUS.md) ; vue par sous-système : [KERNEL.md](KERNEL.md).

Les SHA des r79 à r81 désignent les sources après réécriture de l’historique le 19/12. Les images déjà compilées gardent leur identifiant de build d’origine.

## Builds

| Build | Commit | Date (UTC) | CI | Essai sur une unité (JCAC10003 sauf carte nommée) |
|---|---|---|---|---|
| r91 | `80af57833` docs: audit of 22/12/2026, what was fixed and what stays open | 2026-12-22 22:30 | vert | Corrections de sécurité ([AUDIT.md](AUDIT.md)) : code générique essayé sous QEMU, pas essayé sur une unité ; 621 symboles des modules du stock inchangés |
| r89 | `ba26dbcc8` docs, ci: the ARM2 handover is built in; Node 24 actions; gen_ui without getdata() | 2026-12-22 12:31 | vert | Relecture du 22/12/2026 (tactile, CarPlay, `gpios`) |
| r84 | `bb4cf3730` Input: GT928: log a failed request_irq() | 2026-12-22 08:48 | vert |  |
| r81 | `ab08b121d` AC8227L: render native full-screen boot menus at 1280x800 and 1280x720 | 2026-12-17 12:13 | vert | Affichage et tactile simulés sous QEMU, validation matérielle en attente |
| r80 | `ae7eda383` AC8227L: select the stock 21R7 or 80R6 root in one boot menu image | 2026-12-17 07:38 | vert | Sélection 21R7 et 80R6 vérifiée sous QEMU, essais sur cartes en attente |
| r79 | `ffe5830b2` AC8227L: build WMT, Gen2 Wi-Fi, Bluetooth, GPS and MT6627 FM into the kernel | 2026-12-17 07:14 | vert |  |
| r78 | `3da995cfb` lcm: MetaZone MIPI DSI panel driver (stock nt35532_fhd_dsi_vdo_truly) | 2026-12-16 19:37 | vert | JAC_8229C2 (V1.1.80R6, écran MIPI 720 × 1280), avec le ramdisk V1.1.80R6 de l'unité : **démarre, écran OK** ; noirs plus profonds que le stock (PQ Jancar refusé, [MISSING.md](MISSING.md)) |
| r77 | `6d4b3f28d` docs: fixes taken from the Jancar AC8257 kernel (touch, dualarm, backcar, LMK, KEY_JERRY) | 2026-12-16 12:31 | vert |  |
| r75 | `9ad5f172e` ci: boot image always with the boot menu | 2026-12-13 02:15 | vert |  |
| r72 | `bdd84964a` ci: boot_bootmenu_ac8227l.img, this kernel with the boot menu as /init | 2026-12-12 12:36 | vert |  |
| r71 | `3a9297c17` btcvsd: AUDIO_INFRA_BASE_VIRTUAL __maybe_unused; docs: audit of 12/12, r65 to r70 | 2026-12-12 12:35 | annulé |  |
| r70 | `77f9eea16` sound: CarPlay voice call PCM "Carplay_Voice_Call_Playback", as the stock kernel | 2026-12-12 12:29 | vert |  |
| r69 | `5063dff4e` mtkfb: LVDS supply and lcm_index as the stock; ion_drv: include linux/of.h | 2026-12-12 12:22 | vert |  |
| r68 | `75823544a` usb21: dual_role_init is unused on port 1 (no warning) | 2026-12-12 12:18 | **échec** |  |
| r67 | `3ce8ff20c` usb21: second USB port of the AC8227L, as the stock kernel | 2026-12-12 12:09 | vert |  |
| r66 | `ecd6c4596` gpios: include linux/ratelimit.h for pr_info_ratelimited | 2026-12-12 12:03 | vert |  |
| r65 | `feae158f8` gt9xx_config 0666 as the stock; no stack dump in the MTK fsnotify hook | 2026-12-12 11:58 | **échec** |  |
| r64 | `3110c2f9c` thermal: mt8127: no battery thermal zone, as the stock kernel | 2026-12-12 03:07 | vert | fonctionne ; `ioctl` MetaZone refusés (ordre des champs), avertissements gpiolib et fsnotify, 1 port USB (journaux : dépôt privé) |
| r63 | `412ced84d` btcvsd: static definitions in the mt8127 header (infra_base link clash) | 2026-12-12 02:50 | vert | pas encore essayé (DL2, BT CVSD, `gt9xx_disabletp`, sans clavier MCE, chemin MetaZone) |
| r62 | `fe5447a4a` metazone: partition path of the AC8227L | 2026-12-12 02:45 | **échec** |  |
| r61 | `2a6efc4bc` ASoC mt8127: DL2 PCM "MultiMedia2_PLayback", as the stock Jancar kernel | 2026-12-12 02:39 | **échec** |  |
| r60 | `f77a75bed` auxadc: jancar_board_id and jancar_aux, as the stock kernel | 2026-12-12 02:16 | vert | fonctionne ; `jancar_board_id` lu par `thermal_manager` ; faux clavier « MCE IR Keyboard/Mouse » (clavier virtuel caché) ; MetaZone illisible (mauvais chemin) ; encodeur vidéo actif |
| r59 | `4847e67e8` defconfig: video codec driver on, as in the stock kernel | 2026-12-12 02:05 | vert |  |
| r58 | `35a5b82c0` uart: no DMA and no hardware flow control on any port, as the stock kernel | 2026-12-12 02:01 | vert | **MCU, Wi-Fi, BT OK** ; panique minutée à 150 s (voulue) |
| r57 | `4d134b479` defconfig: DEBUG_BUGVERBOSE off again, as in the stock kernel | 2026-12-12 01:51 | vert |  |
| r56 | `82fc5e80d` fix(ac8227l): match Mali PP resources to stock dual-core GPU | 2026-12-10 01:54 | vert | **affichage, tactile, luminosité OK** ; pas de Wi-Fi / BT / GPS / FM / MCU ; scrcpy plante |
| r55 | `278f1c90c` bring-up: paced markers in the Mali, MFG and SMI init | 2026-12-10 01:14 | vert |  |
| r54 | `c2165aac4` bring-up: keep the test console off the UART, keep the mfg_sel boot parent on | 2026-12-10 01:02 | vert | même arrêt à 3,037 s ; la ram console / pstore est lente |
| r53 | `6aff7c843` bring-up: trace the 3 s hang (UART console, MFG power, SMI init) | 2026-12-10 00:40 | vert | même arrêt à 3,036 s, aucun message `[UART]` |
| r52 | `27431b1f6` mtkfb: map the stock ARM2 display buffers in the M4U | 2026-12-09 23:51 | vert | logo brouillé puis reset ; journal arrêté à 3,03 s (2e `mali_probe`, console UART bloquante) |
| r51 | `9c5f1ecbd` mali: defer the probe until the MFG driver is ready | 2026-12-09 23:09 | vert | **écran allumé** ; fautes M4U `DISP_OVL_0` (réserve ARM2) puis reset par le watchdog |
| r50 | `de30f4de1` gpu: enable the Mali-450 GPU with the MT8127 platform glue | 2026-12-09 22:56 | vert | panique à 1,43 s dans `mali_probe` (Mali avant le pilote MFG) |
| r49 | `7dada42a3` uart: accept the stock mediatek,ac8227l-uart compatible | 2026-12-09 22:20 | vert | **Android démarre** (adb) ; écran noir : `mtkfb` sans tampon, pas de GPU (`EGL_BAD_ALLOC`) |
| r48 | `c75a1ac41` dts/cpufreq: put mtcpufreq under /odm with the stock compatible | 2026-12-09 22:06 | vert | panique à 3,01 s dans `tty_init_dev` : « ttyMT driver does not set tty->port » |
| r47 | `707b7c198` mfd: mt6397: treat the MT6350 (chip ID 0x1050/0x2050) as an MT6323 like the stock kernel | 2026-12-09 21:49 | vert | `BUG` `mt_cpufreq.c:925` à 2,87 s : régulateur factice (phandles renumérotés par l'ODMDTBO) |
| r46 | `b8a17ed1b` mfd: mt6397: register at arch_initcall like the stock kernel, no NULL domain removal | 2026-12-09 21:38 | vert |  |
| r45 | `7f272b24e` trustzone: use the SMC calling convention on ARM32 like the stock kernel | 2026-12-09 21:20 | vert | panique à 1,57 s : PMIC MT6350 inconnu (« unsupported chip: 8272 ») puis `irq_domain_remove(NULL)` |
| r44 | `cc976ac11` librehu: early pstore console for test kernels (ARM32 port of the AC8257 one) | 2026-12-09 06:16 | vert |  |
| r43 | `7d1119845` librehu: bring-up tools for test kernels in the recovery partition | 2026-12-08 23:35 | vert |  |
| r42 | `cc3668d94` leds: Jancar backlight range from MetaZone, like the stock kernel | 2026-12-08 13:38 | vert |  |
| r41 | `83f98602f` mkbootimg: MediaTek KERNEL header like the stock boot.img | 2026-12-08 09:42 | vert |  |
| r40 | `963421218` dts: consys: stock compatible mediatek,ac8227l-consys first | 2026-12-08 09:16 | vert |  |
| r39 | `721f73c60` touch: GT928: weak ti_touchscreen_flag (link error) | 2026-12-08 09:09 | vert |  |
| r38 | `2854a6bdd` touch: GT928 and focaltech_touch of the AC8257 tree, retry at screen on; wmt bridge autok_cb | 2026-12-08 08:59 | **échec** |  |
| r37 | `7edec276a` modversions: match the stock struct layouts the vendor modules were built against | 2026-12-08 08:51 | vert |  |
| r36 | `380d7f0a9` ci: pack test images with the V1.1.21R7 ramdisks, publish Module.symvers; disable BLK_DEV_BSG | 2026-12-08 08:38 | vert |  |
| r35 | `090182a7d` usb: CarPlay part 2: iap2 and ncm gadget functions, forced USB role, dual_role_usb | 2026-12-08 07:59 | vert |  |
| r34 | `ae74b6308` usb20: CarPlay part 1: role switch driver, MUSB session hooks, atc2ctl | 2026-12-08 07:37 | vert |  |
| r33 | `5a13315b1` jancar: rebuild mfi_encrypt (anti-copy chip check, /proc/mfi_encrypt) | 2026-12-08 07:24 | vert |  |
| r32 | `c1e58b6dc` jancar: ir_tv: keep GPIO_SET_TIME global as in the stock kernel | 2026-12-08 04:00 | vert |  |
| r31 | `8e50b3e4f` jancar: rebuild ir_tv and the rc-jancar keymap, stock IR receiver config | 2026-12-08 03:55 | **échec** |  |
| r30 | `a00913226` audit: stock and Android O-MR1 config, vermagic, driver fixes | 2026-12-08 03:43 | vert |  |
| r29 | `9ed7cdf26` docs: DT checked against a running stock unit, Jancar gpios, metazone reserved | 2026-12-07 22:59 | vert |  |
| r28 | `f9529aeb3` docs: AUTOCHIPS / STATUS: memblock release, ARM2 display IRQ, SD quick boot, TDA7729 | 2026-12-07 22:35 | vert |  |
| r27 | `03c9783c2` docs: Autochips drivers, reserved memory per model, preloader lookup | 2026-12-07 20:33 | vert |  |
| r26 | `1e8738bec` usb: mt8127: no pinctrl or IDDIG IRQ calls without their resources | 2026-12-07 19:51 | vert |  |
| r25 | `fc11e6528` scripts: make a missing depmod a warning again | 2026-12-07 19:47 | annulé |  |
| r24 | `3aab90c99` scripts: fail when depmod is unavailable | 2026-12-07 19:46 | annulé |  |
| r23 | `805296f74` treewide: remove executable mode from source and Kconfig files | 2026-12-07 19:46 | annulé |  |
| r22 | `55cc0bffb` usb: mt8127: handle an unavailable IDDIG pinctrl state | 2026-12-07 19:46 | annulé |  |
| r21 | `7343b6720` sched: guard rq stats without cpufreq policy | 2026-12-07 19:46 | annulé |  |
| r20 | `f8f73834f` thermal: propagate failed sensor temperature reads | 2026-12-07 19:45 | annulé |  |
| r19 | `54cf899ec` thermal: handle thermal zone registration failures | 2026-12-07 19:45 | annulé |  |
| r18 | `3af18d2e0` videocodec: use opaque debug output handle in kernel header | 2026-12-07 19:45 | annulé |  |
| r17 | `713e00706` smi: balance failed runtime PM gets | 2026-12-07 19:45 | annulé |  |
| r16 | `dd1e0576a` ARM: crypto: retain generated bit-sliced AES assembly | 2026-12-07 19:45 | annulé |  |
| r15 | `5c219b651` power: mt8127: keep MT6323 child IRQ private | 2026-12-07 19:45 | annulé |  |
| r14 | `9a11386da` fix: use shared MT8127 UART state | 2026-12-07 19:45 | annulé |  |
| r13 | `9b8e7cc39` smi: guard unavailable platform variant during late init | 2026-12-07 19:45 | annulé |  |
| r12 | `1e8738bec` usb: mt8127: no pinctrl or IDDIG IRQ calls without their resources | 2026-12-07 19:43 | annulé |  |
| r11 | `f2dc55da1` lcm: add the stock cpt_1024_lvds panel; DT fstab/odm nodes for the ODMDTBO | 2026-12-06 15:29 | vert |  |
| r10 | `25dd8ac7b` imgsensor: add the TP9950 / TP9951 rear camera decoder (tp9950_yuv) | 2026-12-06 05:07 | vert |  |
| r9 | `9478c2ec4` ci: pack boot images with the stock V1.1.80R6 ramdisks | 2026-12-06 01:36 | vert |  |
| r8 | `34a656725` mmc block: also skip the PMT reserve variables with the GPT scheme | 2026-12-06 01:31 | vert |  |
| r7 | `c8c3846f3` Fix the vmlinux link of the MT8127 build on 3.18.79 | 2026-12-06 01:26 | **échec** |  |
| r6 | `226f72765` Fix the remaining MT8127 build errors on 3.18.79 | 2026-12-06 01:12 | **échec** |  |
| r5 | `746ec0122` Fix the first MT8127 build errors on 3.18.79 | 2026-12-06 01:05 | **échec** |  |
| r4 | `246ea1132` Switch main to MediaTek ALPS 3.18.79 with the MT8127 platform | 2026-12-06 00:56 | **échec** |  |
| r3 | `c6f748eda` ci: merge ford.config on top of mt8127_defconfig | 2026-12-06 00:36 | vert |  |
| r2 | `985c8a819` ci: create the output directory before configuring | 2026-12-06 00:33 | **échec** |  |
| r1 | `951b050e8` Add README and CI build workflow | 2026-12-06 00:31 | **échec** |  |

## Commits

### 09/09/2018

#### `c1cd3e25b` aosp_8.1

09/09/2018 22:36 · compilé dans r8 · 53766 fichier(s)

<details><summary>Fichiers (53766, par dossier)</summary>

- `"drivers` : 1
- `.gitignore` : 1
- `.mailmap` : 1
- `Android.mk` : 1
- `COPYING` : 1
- `CREDITS` : 1
- `CleanSpec.mk` : 1
- `Documentation` : 3544
- `Kbuild` : 1
- `Kconfig` : 1
- `MAINTAINERS` : 1
- `Makefile` : 1
- `README` : 1
- `REPORTING-BUGS` : 1
- `android` : 1
- `arch` : 14849
- `block` : 81
- `build.sh` : 1
- `build_kernel.sh` : 1
- `clean.sh` : 1
- `copy_kernel-dtb.sh` : 1
- `copy_kernel.sh` : 1
- `crypto` : 132
- `drivers` : 23402
- `firmware` : 153
- `fs` : 1870
- `include` : 3999
- `init` : 14
- `ipc` : 15
- `kernel` : 317
- `lib` : 271
- `mm` : 97
- `net` : 1533
- `samples` : 46
- `scripts` : 275
- `security` : 176
- `sound` : 1794
- `tools` : 1147
- `usr` : 5
- `virt` : 20
- … 7 autres dossiers

</details>

### 05/12/2026

#### `e5e0a93c6` Import Amazon MT8127 kernel 3.10.96 (LineageOS cm-14.1 tree)

05/12/2026 19:37 · compilé dans r3 · 48428 fichier(s)

```text
Snapshot of the full source tree, without history, to keep this
repository small. Upstream history is in the source repository.

Source: https://github.com/amazon-oss/android_kernel_amazon_mt8127
Branch: cm-14.1
Commit: 5b09641236e6d94fd08e135679ab86f88bbfc528 (2026-11-13)
Kernel: 3.10.96, MediaTek MT8127 (Amazon Fire tablets)

Used as a reference for working MT8127 drivers that the 3.18 base
lacks: connectivity (WMT, Wi-Fi, BT, GPS, FM: combo and conn_soc)
and the Mali-450 (Utgard) GPU driver under
drivers/misc/mediatek/gpu/mt8127/mali.

License: GPL-2.0 (see COPYING).
```

<details><summary>Fichiers (48428, par dossier)</summary>

- `.gitignore` : 1
- `.mailmap` : 1
- `AndroidKernel.mk` : 1
- `COPYING` : 1
- `CREDITS` : 1
- `CleanSpec.mk` : 1
- `Documentation` : 2572
- `Kbuild` : 1
- `Kconfig` : 1
- `MAINTAINERS` : 1
- `Makefile` : 1
- `README` : 1
- `REPORTING-BUGS` : 1
- `android` : 3
- `arch` : 16793
- `block` : 65
- `build.sh` : 1
- `crypto` : 113
- `drivers` : 18536
- `firmware` : 149
- `fs` : 1727
- `include` : 3766
- `init` : 13
- `ipc` : 15
- `kernel` : 324
- `lib` : 236
- `mm` : 83
- `net` : 1425
- `samples` : 33
- `scripts` : 247
- `security` : 166
- `sound` : 1480
- `tools` : 651
- `usr` : 4
- `virt` : 14

</details>

#### `dd25d56e3` Add README describing the imported kernel bases

05/12/2026 19:38 · compilé dans r3 · 1 fichier(s)

<details><summary>Fichiers</summary>

- `A` `README.md`

</details>

#### `0e63e5dd1` README: note the generic Mali Utgard driver in the 3.18 bases

05/12/2026 19:38 · compilé dans r3 · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `README.md`

</details>

### 06/12/2026

#### `91eb94e47` Add LIBREHU.md: why this MT8127 base, what the AC8227L still needs

06/12/2026 00:01 · compilé dans r3 · 1 fichier(s)

<details><summary>Fichiers</summary>

- `A` `LIBREHU.md`

</details>

#### `4b2367941` Put the MT8127 kernel base on main

06/12/2026 00:09 · compilé dans r3; fusion · 0 fichier(s)

```text
main now holds the amazon-oss MT8127 3.10.96 tree (branch mt8127-3.10.96)
with LIBREHU.md. The earlier README-only content is replaced.
```

#### `951b050e8` Add README and CI build workflow

06/12/2026 00:31 · build r1 (**échec**) · 3 fichier(s)

```text
README.md from the previous main, updated for the 3.10.96 base now on main.
CI: mt8127_defconfig with AOSP GCC 4.9 ARM, zImage + config as artifacts
and latest-main prerelease.
```

<details><summary>Fichiers</summary>

- `A` `.github/workflows/build.yml`
- `M` `LIBREHU.md`
- `A` `README.md`

</details>

#### `985c8a819` ci: create the output directory before configuring

06/12/2026 00:33 · build r2 (**échec**) · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `.github/workflows/build.yml`

</details>

#### `c6f748eda` ci: merge ford.config on top of mt8127_defconfig

06/12/2026 00:36 · build r3 (vert) · 2 fichier(s)

```text
mt8127_defconfig alone leaves CONFIG_ARCH_MTK_PROJECT empty, so the
board headers (board-custom.h) are not found.
```

<details><summary>Fichiers</summary>

- `M` `.github/workflows/build.yml`
- `M` `README.md`

</details>

#### `246ea1132` Switch main to MediaTek ALPS 3.18.79 with the MT8127 platform

06/12/2026 00:55 · build r4 (**échec**); fusion · 390 fichier(s)

```text
Stock AC8227L units run a MediaTek ALPS O1 3.18.79 kernel with a device
tree, and the Autochips drivers (ARM2 link, metazone, reverse camera,
TV decoder...) are device-tree drivers. The 3.10.96 Amazon base has no
device tree, so main moves to a 3.18.79 tree. The 3.10.96 base and its
CI stay on the mt8127-3.10.96 branch.

- Core: obraxys/kernel_3.18.79 c1cd3e25b (ALPS O1 3.18.79, MT6580),
  merged as second parent.
- MT8127 platform: the 378 files added in Iscle's AC8227L tree
  (9581a83..947d777), plus its MT6323 PMIC core and MT8127 cases in
  mt_emi_bm.c.
- Placeholder LVDS panel cpt_clap070wp03xg_lvds in the LCM list.
- ac8227l_defconfig from the stock Jancar config (platform mt8127).
- CI for ac8227l_defconfig with AOSP GCC 4.9, make -k with an error
  summary; README and LIBREHU notes rewritten for 3.18.
```

<details><summary>Fichiers (390, par dossier)</summary>

- `.github` : 1
- `LIBREHU.md` : 1
- `README.md` : 1
- `arch` : 7
- `drivers` : 334
- `include` : 3
- `sound` : 42
- `tools` : 1

</details>

#### `746ec0122` Fix the first MT8127 build errors on 3.18.79

06/12/2026 01:05 · build r5 (**échec**) · 7 fichier(s)

```text
- arch/arm/boot/dts/include/dt-bindings symlink, missing from the ALPS tree
  (mt8127.dts includes dt-bindings/clock/mt8127-clk.h).
- struct mt6323_chip in include/linux/mfd/mt6323/core.h (same fields as
  mt6397_chip), used by pmic_mt6323.c and mt6323-core.c.
- WD_SW_RESET_* reset modes in the mt8127 wd_api.h (aee, wdk).
- i2c-mtk: upper_32_bits() for the DMA address high word (32-bit dma_addr_t).
- mtkfb: bl_state only with CONFIG_LOG_JANK (-Werror unused variable).
- base/power: no hps/v1 for MT8127 (platform header missing).
- ac8227l_defconfig: USB 1.1 host, CONN_MD (LTE IDC), Mali + GED, camera
  sensors and video codec off until their MT8127 parts are in the tree.
```

<details><summary>Fichiers</summary>

- `A` `arch/arm/boot/dts/include/dt-bindings`
- `M` `arch/arm/configs/ac8227l_defconfig`
- `M` `drivers/i2c/busses/i2c-mtk.c`
- `M` `drivers/misc/mediatek/base/power/Makefile`
- `M` `drivers/misc/mediatek/include/mt-plat/mt8127/include/mach/wd_api.h`
- `M` `drivers/misc/mediatek/video/mt8127/videox/mtkfb.c`
- `M` `include/linux/mfd/mt6323/core.h`

</details>

#### `226f72765` Fix the remaining MT8127 build errors on 3.18.79

06/12/2026 01:12 · build r6 (**échec**) · 3 fichier(s)

```text
- clk: drop clkdbg_mt8127.o / clkchk_mt8127.o, no public tree has them (debug only)
- scripts/multiple_dtbo.py: write the ODMDTBO image in binary mode, so the
  script also runs on Python 3 (the CI runner's python)
- emi_bwl: make EMI_BASE_ADDR weak, emi_mpu defines it too
```

<details><summary>Fichiers</summary>

- `M` `drivers/clk/mediatek/Makefile`
- `M` `drivers/misc/mediatek/emi_bwl/mt8127/emi_bwl.c`
- `M` `scripts/multiple_dtbo.py`

</details>

#### `c8c3846f3` Fix the vmlinux link of the MT8127 build on 3.18.79

06/12/2026 01:26 · build r7 (**échec**) · 5 fichier(s)

```text
- dsi_drv: lcm_mdelay() uses mdelay(); udelay(10000) is __bad_udelay on ARM
- mmc block: skip msdc_get_info() with the GPT scheme (mt_sd_misc.c is
  only built without it, and GPT has no PMT reserve)
- mtkfb: lcd_mipi_write sysfs warns instead of calling lcd_mipi_reg_write(),
  declared but implemented by no MT8127 tree
- mt8127_stubs.c: weak stand-ins for drivers not built yet (battery /
  charger, video decoder, MediaTek GIC): Enable_BATDRV_LOG,
  mt_get_charger_type (standard USB host, like the thermal fallback),
  get_dynamic_period, vdec_power_on_off, mt_irq_dump_status
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/Makefile`
- `A` `drivers/misc/mediatek/mt8127_stubs.c`
- `M` `drivers/misc/mediatek/video/mt8127/dispsys/dsi_drv.c`
- `M` `drivers/misc/mediatek/video/mt8127/videox/mtkfb.c`
- `M` `drivers/mmc/card/block.c`

</details>

#### `5f2a2b05a` docs: add docs/ (build, status, tree, stock firmware, MCU, porting plan) [skip ci]

06/12/2026 01:30 · documentation, pas de build · 8 fichier(s)

<details><summary>Fichiers</summary>

- `M` `README.md`
- `A` `docs/BUILD.md`
- `A` `docs/MCU.md`
- `A` `docs/PORTING.md`
- `A` `docs/README.md`
- `A` `docs/STATUS.md`
- `A` `docs/STOCK.md`
- `A` `docs/TREE.md`

</details>

#### `34a656725` mmc block: also skip the PMT reserve variables with the GPT scheme

06/12/2026 01:31 · build r8 (vert) · 1 fichier(s)

```text
drivers/mmc/card builds with -Werror: l_reserve / s_info were left unused.
```

<details><summary>Fichiers</summary>

- `M` `drivers/mmc/card/block.c`

</details>

#### `9478c2ec4` ci: pack boot images with the stock V1.1.80R6 ramdisks

06/12/2026 01:36 · build r9 (vert) · 5 fichier(s)

```text
- tools/ac8227l/mkbootimg.py: header v0 with the stock parameters (page
  2048, kernel 0x80008000, ramdisk 0x84000000, tags 0x86900000,
  buildvariant=user); with the stock kernel and ramdisk it rebuilds the
  stock boot.img / recovery.img byte for byte, minus their 256-byte
  signature
- tools/ac8227l/stock: stock boot and recovery ramdisks (published with
  the project owner's permission)
- CI: boot_ac8227l.img, recovery_test_ac8227l.img (same image for the
  recovery partition) and recovery_ac8227l.img (stock recovery ramdisk),
  16 MiB each, in the artifact and the latest-main prerelease
```

<details><summary>Fichiers</summary>

- `M` `.github/workflows/build.yml`
- `A` `tools/ac8227l/mkbootimg.py`
- `A` `tools/ac8227l/stock/README.md`
- `A` `tools/ac8227l/stock/boot_ramdisk_v1.1.80r6.cpio.gz`
- `A` `tools/ac8227l/stock/recovery_ramdisk_v1.1.80r6.cpio.gz`

</details>

#### `4d3918583` docs: first green build, boot images, checks before a first try [skip ci]

06/12/2026 01:38 · documentation, pas de build · 2 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/BUILD.md`
- `M` `docs/STATUS.md`

</details>

#### `25dd8ac7b` imgsensor: add the TP9950 / TP9951 rear camera decoder (tp9950_yuv)

06/12/2026 05:07 · build r10 (vert) · 13 fichier(s)

```text
Rebuilt from the stock Jancar V1.1.80R6 kernel: same chip detection,
format detection and I2C sequences (register tables taken by running
the stock init functions in an emulator), same /proc files and the
KDIMGSENSORIOC_X_GET_SIGNAL_STATUS ioctl. A differential test against
the emulated stock driver (538 cases) shows no difference.

- kd_imgsensor_define.h: ACDK_SENSOR_INFO_STRUCT laid out as the stock
  camera HAL expects (216 bytes), SensorGetSignalStatus hook
- kd_sensorlist: tp9950_yuv entry, GET_SIGNAL_STATUS ioctl, Huawei
  hardware-info ioctl only when it is defined
- kd_camera_hw.c: TP9950 power on / off as the stock kernel, VOL_3300,
  cntVCAMAF counted on VCAMAF (was VCAMIO)
- defconfig: CONFIG_MTK_IMGSENSOR=y, CUSTOM_KERNEL_IMGSENSOR=tp9950_yuv
- docs: CAMERA.md, STATUS.md
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/configs/ac8227l_defconfig`
- `A` `docs/CAMERA.md`
- `M` `docs/README.md`
- `M` `docs/STATUS.md`
- `M` `drivers/misc/mediatek/imgsensor/inc/kd_imgsensor.h`
- `M` `drivers/misc/mediatek/imgsensor/inc/kd_imgsensor_define.h`
- `M` `drivers/misc/mediatek/imgsensor/src/mt8127/camera_hw/kd_camera_hw.c`
- `M` `drivers/misc/mediatek/imgsensor/src/mt8127/kd_sensorlist.c`
- `M` `drivers/misc/mediatek/imgsensor/src/mt8127/kd_sensorlist.h`
- `A` `drivers/misc/mediatek/imgsensor/src/mt8127/tp9950_yuv/Makefile`
- `A` `drivers/misc/mediatek/imgsensor/src/mt8127/tp9950_yuv/tp9950_regs.h`
- `A` `drivers/misc/mediatek/imgsensor/src/mt8127/tp9950_yuv/tp9950_yuv_sensor.c`
- `A` `drivers/misc/mediatek/imgsensor/src/mt8127/tp9950_yuv/tp9950_yuv_sensor.h`

</details>

#### `a17b44f9c` docs: camera driver builds in CI [skip ci]

06/12/2026 05:12 · documentation, pas de build · 2 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/CAMERA.md`
- `M` `docs/STATUS.md`

</details>

#### `18923e648` docs: full table of what main lacks versus the stock kernel [skip ci]

06/12/2026 15:09 · documentation, pas de build · 3 fichier(s)

```text
MISSING.md lists the 113 stock files we do not have and the 74 files
that miss functions, with the AC8257 4.9 file to port from. Built from
the stock vmlinux DWARF (function names only).
```

<details><summary>Fichiers</summary>

- `A` `docs/MISSING.md`
- `M` `docs/README.md`
- `M` `docs/STATUS.md`

</details>

#### `eb7acf991` docs: what the stock does to keep the display and boot [skip ci]

06/12/2026 15:16 · documentation, pas de build · 2 fichier(s)

```text
From the stock vmlinux, LK and ODMDTBO: the LK passes
lcm=1-cpt_1024_lvds; the stock cpt_1024_lvds panel driver (defaults,
metazone keys, GPIOs, supplies) is described; our DT lacks the fstab
and odm labels the ODMDTBO overlay needs; our single LCM driver
(1280x800) is used whatever lcm= says.
```

<details><summary>Fichiers</summary>

- `M` `docs/MISSING.md`
- `M` `docs/STATUS.md`

</details>

#### `f2dc55da1` lcm: add the stock cpt_1024_lvds panel; DT fstab/odm nodes for the ODMDTBO

06/12/2026 15:29 · build r11 (vert) · 15 fichier(s)

```text
The AC8227L head units (PCB JAC10003) have a 1024 x 600 LVDS panel that the
stock LK turns on and passes as "lcm=1-cpt_1024_lvds". We built the 1280 x 800
clap070 driver, and with a single LCM driver disp_hal picks it whatever lcm=
says.

- lcm/cpt_1024_lvds: rebuilt from the stock V1.1.80R6 kernel (DWARF and
  disassembly): stock default timings, MetaZone override (key 0x101DF),
  RGB666 when display_bit=6, suspend / resume as stock (lcm_power_gpio,
  vgp1 3.3 V, PMIC 0x506 bit 14 power delay).
- lcm_drv.h: dpi.lvds_ve_je_mode (VESA / JEIDA), as in the stock layout.
- dpi_drv.c: LVDSTX_ANA_CTL2 = 0x00c10fbf and JEIDA R/G/B_SEL = 0x492492,
  as the stock DPI_ConfigLVDS / DPI_LVDS_Enable.
- mt8127_stubs.c: weak MetaZone_Read that fails, so the panel keeps its
  defaults until the MetaZone driver is ported.
- defconfig: CUSTOM_KERNEL_LCM="cpt_1024_lvds", LCM 1024 x 600.
- DT: empty firmware/android/fstab and odm nodes of the stock DT. The LK
  applies the ODMDTBO overlay through their labels; without them the whole
  overlay fails (no fstab for Android, no lcm_power_gpio).
- CI: clk_ignore_unused on the boot / recovery command line for the first
  tests, so the display clocks the LK turned on stay on.
- docs: MISSING.md, STATUS.md, BUILD.md.

Not tested on a unit.
```

<details><summary>Fichiers</summary>

- `M` `.github/workflows/build.yml`
- `M` `arch/arm/boot/dts/ac8227l_dtbo.dts`
- `M` `arch/arm/configs/ac8227l_defconfig`
- `M` `docs/BUILD.md`
- `M` `docs/MISSING.md`
- `M` `docs/STATUS.md`
- `A` `drivers/misc/mediatek/lcm/cpt_1024_lvds/Makefile`
- `A` `drivers/misc/mediatek/lcm/cpt_1024_lvds/cpt_1024_lvds.c`
- `A` `drivers/misc/mediatek/lcm/cpt_1024_lvds/cpt_1024_lvds.h`
- `A` `drivers/misc/mediatek/lcm/cpt_1024_lvds/lcm_drv_cpt_1024_lvds.c`
- `M` `drivers/misc/mediatek/lcm/inc/lcm_drv.h`
- `M` `drivers/misc/mediatek/lcm/mt65xx_lcm_list.c`
- `M` `drivers/misc/mediatek/lcm/mt65xx_lcm_list.h`
- `M` `drivers/misc/mediatek/mt8127_stubs.c`
- `M` `drivers/misc/mediatek/video/mt8127/dispsys/dpi_drv.c`

</details>

#### `b68383079` docs: what the stock LK does (boot.img, ODMDTBO, verified boot, recovery counter, USB upgrade) [skip ci]

06/12/2026 15:55 · documentation, pas de build · 3 fichier(s)

<details><summary>Fichiers</summary>

- `A` `docs/LK.md`
- `M` `docs/README.md`
- `M` `docs/STOCK.md`

</details>

### 05/12/2026

#### `dd1e0576a` ARM: crypto: retain generated bit-sliced AES assembly

05/12/2026 18:08 · build r16 (annulé) · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `arch/arm/crypto/Makefile`

</details>

#### `5c219b651` power: mt8127: keep MT6323 child IRQ private

05/12/2026 18:10 · build r15 (annulé) · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/power/mt8127/pmic_mt6323.c`

</details>

#### `9b8e7cc39` smi: guard unavailable platform variant during late init

05/12/2026 18:10 · build r13 (annulé) · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/smi/variant/smi_variant.c`

</details>

#### `9a11386da` fix: use shared MT8127 UART state

05/12/2026 18:09 · build r14 (annulé) · 3 fichier(s)

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/uart/include/mtk_uart.h`
- `M` `drivers/misc/mediatek/uart/mt8127/platform_uart.c`
- `M` `drivers/misc/mediatek/uart/uart.c`

</details>

#### `3af18d2e0` videocodec: use opaque debug output handle in kernel header

05/12/2026 18:12 · build r18 (annulé) · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/videocodec/include/hal_types_private.h`

</details>

#### `713e00706` smi: balance failed runtime PM gets

05/12/2026 18:17 · build r17 (annulé) · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/smi/variant/smi_variant.c`

</details>

#### `f8f73834f` thermal: propagate failed sensor temperature reads

05/12/2026 18:18 · build r20 (annulé) · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/thermal/mtk_thermal_monitor.c`

</details>

#### `54cf899ec` thermal: handle thermal zone registration failures

05/12/2026 18:18 · build r19 (annulé) · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/thermal/mtk_thermal_monitor.c`

</details>

#### `7343b6720` sched: guard rq stats without cpufreq policy

05/12/2026 18:21 · build r21 (annulé) · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/sched/rq_stats.c`

</details>

#### `805296f74` treewide: remove executable mode from source and Kconfig files

05/12/2026 18:24 · build r23 (annulé) · 5 fichier(s)

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/gpu/ged/src/ged_log.c`
- `M` `drivers/misc/mediatek/gpu/gpu_mali/mali_midgard/mali-r18p0/drivers/gpu/arm/midgard/mali_kbase_defs.h`
- `M` `drivers/misc/mediatek/gpu/gpu_mali/mali_midgard/mali-r18p0/drivers/gpu/arm/midgard/mali_kbase_jd.c`
- `M` `drivers/misc/mediatek/gpu/gpu_mali/mali_midgard/mali-r18p0/drivers/gpu/arm/midgard/mali_kbase_softjobs.c`
- `M` `drivers/misc/mediatek/sensors-1.0/alsps/stk3x1x/Kconfig`

</details>

### 06/12/2026

#### `fd6f6f664` ARM: dts: add the AC8227L stock ADAU1701 overlay target

06/12/2026 23:48 · compilé dans r26 · 1 fichier(s)

```text
The stock ODMDTBO references adau1701. Add the matching node so the bootloader can apply the overlay.
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/boot/dts/mt8127.dts`

</details>

#### `55cc0bffb` usb: mt8127: handle an unavailable IDDIG pinctrl state

06/12/2026 23:48 · build r22 (annulé) · 1 fichier(s)

```text
Skip external IDDIG IRQ setup when state lookup or selection fails. Check request_irq before enabling wake.
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/usb20/mt8127/usb20_host.c`

</details>

### 05/12/2026

#### `3aab90c99` scripts: fail when depmod is unavailable

05/12/2026 18:10 · build r24 (annulé) · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `scripts/depmod.sh`

</details>

### 07/12/2026

#### `41b9eba56` docs: merged fixes from PRs #1-#13

07/12/2026 19:35 · compilé dans r26 · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/STATUS.md`

</details>

#### `fc11e6528` scripts: make a missing depmod a warning again

07/12/2026 19:35 · build r25 (annulé) · 1 fichier(s)

```text
Follow-up to PR #2: like upstream 914b087 ("kbuild: make missing $DEPMOD a
Warning instead of an Error"), print the warning and exit 0 so modules_install
does not fail on hosts without kmod.
```

<details><summary>Fichiers</summary>

- `M` `scripts/depmod.sh`

</details>

#### `1e8738bec` usb: mt8127: no pinctrl or IDDIG IRQ calls without their resources

07/12/2026 19:43 · build r12 (annulé), build r26 (vert) · 1 fichier(s)

```text
Follow-up to PR #13, same rules as the AC8257 Autochips driver
(musb_set_vbus_by_gpio checks the pinctrl handle and states first,
and the IDDIG interrupt is optional):
- a failed devm_pinctrl_get() leaves pinctrl NULL instead of an ERR_PTR,
  and drvvbus/IDDIG setup is skipped without a handle;
- VBUS and drvvbus_init states go through usb_pinctrl_select(), which
  skips a missing handle or state;
- switch_int_to_device/host/host_and_mask do nothing until request_irq()
  succeeded, so they no longer call enable_irq(0)/disable_irq(0).

The stock V1.1.80R6 kernel never requests the external IDDIG IRQ
(mt_usb_otg_init has no request_irq) and its ODMDTBO keeps only the
three VBUS states, so on that firmware the IRQ path is now skipped.
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/usb20/mt8127/usb20_host.c`

</details>

#### `788a68610` docs: STATUS: note the usb20_host pinctrl and IDDIG follow-up [skip ci]

07/12/2026 19:56 · documentation, pas de build · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/STATUS.md`

</details>

#### `4a4a0ea6d` autochips: import the ATC drivers from the AC8257 4.9 tree

07/12/2026 20:32 · compilé dans r27 · 115 fichier(s)

```text
drivers/misc/autochips from LibreHU/android_kernel_autochips_ac8257_4.9,
branch stable-4.9.337, commit 086ddcb8d, unchanged: libosal, boot_state,
arm2_log, metazone, dualarm, backcar, avin, tvd, wch, di, nr and the
shared headers. Same driver family as the stock AC8227L kernel
(V1.1.80R6): almost every stock function of these files exists there.

Not hooked into the build yet; the next commit adapts them to 3.18 and
to the stock AC8227L device tree.
```

<details><summary>Fichiers (115, par dossier)</summary>

- `drivers/misc/autochips` : 115

</details>

#### `05e9c9e58` autochips: build the ATC drivers for the AC8227L

07/12/2026 20:33 · compilé dans r27 · 27 fichier(s)

```text
Adapt the AC8257 4.9 Autochips drivers to kernel 3.18 and to the stock
AC8227L (JCAC10003 V1.1.80R6) device tree, and build them.

- Kconfig: menu ATC_SOLUTION with one option per driver, all y like the
  stock config (dualarm and arm2_log were obj-y in the AC8257 tree).
- inc/atc_of.h: look up the stock node name first (atc-wchvdi,
  atc-wchdi-disp, atc-noisereduce, atc-tvd, atc-arm2-mdp-out,
  atc-metazone-mem, atc-arm2-log-mem, atc-arm2-backcar-ui), then the
  AC8257 one. tvd also matches the stock "atc,tvd".
- 3.18 API: vb2_v4l2_buffer shim and queue_setup prototype (avin),
  memremap through ioremap_cache and ion_import_dma_buf (di),
  sw_sync_timeline for the di fences, MediaTek include path (tvd).
- backcar: stock 01.01.01 behaviour: backcar_gpio / mcu_notify / SW1
  GPIOs, raw level of the reverse GPIO, ARM2 UI and frame regions; no
  ISP, sensor or reserved-CPU calls; CMDQ and memblock release are
  no-ops while those are missing from this tree.
- dualarm: hold the stock "vdi" power domain (runtime PM), ARM2 base
  0x90000000 (u4ARM2Start is not called, as on stock).
- scpsys: "vdi" domain of the stock kernel (id 5, SPM 0x224, status bit
  14, SRAM bits 8-11, ack bit 12).
- DT: stock V1.1.80R6 reserved-memory layout with labels (node names
  kept: the stock preloader reads them from the boot image), registers
  and interrupts of wch, tvd, nr, di and dualarm, dualarm power domain,
  reverse signal on GPIO 43 active low.

Built with the CI toolchain (GCC 4.9): zImage-dtb links, no new warning
outside nr (which keeps the AC8257 -w). Not tried on a unit.
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/boot/dts/mt8127.dts`
- `M` `arch/arm/configs/ac8227l_defconfig`
- `M` `drivers/misc/Kconfig`
- `M` `drivers/misc/Makefile`
- `M` `drivers/misc/autochips/Kconfig`
- `M` `drivers/misc/autochips/Makefile`
- `M` `drivers/misc/autochips/arm2_log/Makefile`
- `M` `drivers/misc/autochips/arm2_log/atc_arm2_log.c`
- `M` `drivers/misc/autochips/avin/inc/atc_capture.h`
- `M` `drivers/misc/autochips/avin/src/avin_mod.c`
- `M` `drivers/misc/autochips/backcar/Makefile`
- `M` `drivers/misc/autochips/backcar/backcar.c`
- `M` `drivers/misc/autochips/di/di/di_drv.c`
- `M` `drivers/misc/autochips/di/di/di_hal.c`
- `M` `drivers/misc/autochips/di/di/di_if.c`
- `M` `drivers/misc/autochips/di/inc/di_hal.h`
- `M` `drivers/misc/autochips/dualarm/ac8257.h`
- `M` `drivers/misc/autochips/dualarm/dualarm.c`
- `A` `drivers/misc/autochips/inc/atc_of.h`
- `M` `drivers/misc/autochips/metazone/Makefile`
- `M` `drivers/misc/autochips/metazone/metazone_drv.c`
- `M` `drivers/misc/autochips/nr/src/nr_drv.c`
- `M` `drivers/misc/autochips/tvd/Makefile`
- `M` `drivers/misc/autochips/tvd/src/tvd_mod.c`
- `M` `drivers/misc/autochips/wch/wch_drv.c`
- `M` `drivers/soc/mediatek/mtk-scpsys-mt8127.c`
- `M` `include/dt-bindings/power/mt8127-power.h`

</details>

#### `03c9783c2` docs: Autochips drivers, reserved memory per model, preloader lookup

07/12/2026 20:33 · build r27 (vert) · 7 fichier(s)

```text
New docs/AUTOCHIPS.md: what was ported from the AC8257 tree and how,
stock device-tree names, the reserved-memory layouts of JCAC10003
V1.1.80R6 and JCAC10S08 (and the old one of this repository), the
stock preloader reading /reserved-memory/<name> from the boot image,
reverse-camera GPIOs per model, and the stock parts still missing.
README, STATUS, PORTING, MISSING, STOCK and docs/README updated; 1024x600
panel confirmed on a JCAC10003 unit.
```

<details><summary>Fichiers</summary>

- `M` `README.md`
- `A` `docs/AUTOCHIPS.md`
- `M` `docs/MISSING.md`
- `M` `docs/PORTING.md`
- `M` `docs/README.md`
- `M` `docs/STATUS.md`
- `M` `docs/STOCK.md`

</details>

#### `41b918da8` docs: STATUS: CI r27 builds the Autochips drivers [skip ci]

07/12/2026 20:37 · documentation, pas de build · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/STATUS.md`

</details>

#### `a44dcfd52` mm, mtkfb, mmc: stock AC8227L memblock release, ARM2 display IRQ, SD quick boot

07/12/2026 22:27 · compilé dans r28 · 8 fichier(s)

```text
- mm: free_memblock_runtime() and its helpers (MEMBLK_RELEASE_POLICY,
  already y in ac8227l_defconfig like the stock config), back-ported
  from the AC8257 4.9 tree: backcar gives the ARM2 rear camera regions
  back once Android shows the camera, as on stock. debugfs test files
  memblock/{4k,4m,32m,release,4kk}.
- mtkfb: ARM2 display messages through dualarm module 1 (start / stop /
  exit of the fast rear camera, bArm2BackCarExit), and the unused end of
  the LK framebuffer region given back at probe, with the stock size
  formula. displayPathSwitchMode() is not rebuilt yet.
- mmc: boot_state notifier (b_is_enter_qb set on suspend / shutdown
  start, cleared on resume start); no SD card scan meanwhile, like the
  stock mmc_sd_init_card() and mmc_attach_sd().

Built with the CI toolchain; not tried on a unit.
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/video/mt8127/videox/mtkfb.c`
- `M` `drivers/mmc/core/core.c`
- `M` `drivers/mmc/core/core.h`
- `M` `drivers/mmc/core/sd.c`
- `M` `include/linux/memblock.h`
- `M` `mm/Kconfig`
- `M` `mm/memblock.c`
- `M` `mm/page_alloc.c`

</details>

#### `2b6079c20` ASoC: tda7729: Autochips TDA7729 driver with the stock AC8227L behaviour

07/12/2026 22:32 · compilé dans r28 · 6 fichier(s)

```text
From the AC8257 4.9 tree, as the stock AC8227L kernel builds it: the
MT6323 codec probe adds the TDA7729* mixer controls on every unit (the
Autochips audio HALs and libJancarhw use them), the i2c driver only binds
to an "autochips,tda7729" node (none in the JCAC10003 / JCAC10S08 device
trees: those units drive a BD37534 from user space).

Stock behaviour kept: tda7729_write() returns -EAGAIN while no chip was
probed and does one transfer (no 200 x 20 ms retry loop), suspend hook.
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/configs/ac8227l_defconfig`
- `M` `sound/soc/codecs/Kconfig`
- `M` `sound/soc/codecs/Makefile`
- `A` `sound/soc/codecs/tda7729.c`
- `A` `sound/soc/codecs/tda7729.h`
- `M` `sound/soc/mediatek/mt8127/mt_soc_codec_63xx.c`

</details>

#### `f9529aeb3` docs: AUTOCHIPS / STATUS: memblock release, ARM2 display IRQ, SD quick boot, TDA7729

07/12/2026 22:34 · build r28 (vert) · 2 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/AUTOCHIPS.md`
- `M` `docs/STATUS.md`

</details>

#### `33e616df5` atc: arm2_log seq dump and metazone reserved API like the stock kernel

07/12/2026 22:40 · compilé dans r29 · 2 fichier(s)

```text
arm2_log: drop the streaming worker/poll/timer of the AC8257 driver and
dump the ARM2 log ring once per read (current and last boot), with the
same validity check and three-part ring walk as the stock AC8227L kernel.

metazone: restore MetaZone_{Read,Write}Reserved and their _Offset
variants plus the matching MTZ_IOControl cases; the stock kernel has and
uses them. Reads copy from the ioremapped zone with memcpy_fromio. Add
the stock reserved-memory callback (its compatible never matches the
stock DT node, kept for parity).
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/autochips/arm2_log/atc_arm2_log.c`
- `M` `drivers/misc/autochips/metazone/metazone_drv.c`

</details>

#### `ef00c997f` dts: ac8227l: match the device tree of a running stock JCAC10003

07/12/2026 22:58 · compilé dans r29 · 2 fichier(s)

```text
Compared with the device tree read on a running stock unit (with the
ODMDTBO overlay that the LK applies) and aligned the differences:

- usb0: VBUS on GPIO45 in GPIO mode, no IDDIG pin ("#iddig_gpio" as in
  the stock DT); usb1: VBUS on GPIO38, enabled, usb0 clocks, 16 eps,
  8 DMA channels
- HDMI disabled (no HDMI on this board, the old node drove GPIO27)
- SD slot without sd-uhs-sdr50/sdr104
- NFC override removed (bare template node, as in the stock DT)
- uart0 pinctrl "default" state; uart3 rx set/clear states and rx_gpios
- NFI interrupt 96, dramc_nao second compatible, TVE reg and clocks
- gpio_ioctl node with the 66 "ac8227l_pin_N" pins of the stock DT

The reserved-memory nodes were already identical.
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/boot/dts/ac8227l_dtbo.dts`
- `M` `arch/arm/boot/dts/mt8127.dts`

</details>

#### `5618942dc` jancar: rebuild the stock gpios driver (/dev/gpios_ioctl)

07/12/2026 22:58 · compilé dans r29 · 7 fichier(s)

```text
CONFIG_JANCAR_GPIOS of the stock AC8227L kernel, rebuilt from the stock
binary since Jancar did not publish it: /dev/gpios_ioctl (ioctls
0x6b00-0x6b03 on the "ac8227l_pin_N" pins of the gpio_ioctl DT node),
/proc/jancar/app_mute (mute pin 26), the LED thread of pin 46 driven by
metazone item 0x101a3, and pin 24 driven low at boot.
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/configs/ac8227l_defconfig`
- `M` `drivers/misc/Kconfig`
- `M` `drivers/misc/Makefile`
- `A` `drivers/misc/jancar/Kconfig`
- `A` `drivers/misc/jancar/Makefile`
- `A` `drivers/misc/jancar/gpios/Makefile`
- `A` `drivers/misc/jancar/gpios/gpios.c`

</details>

#### `9ed7cdf26` docs: DT checked against a running stock unit, Jancar gpios, metazone reserved

07/12/2026 22:59 · build r29 (vert) · 2 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/AUTOCHIPS.md`
- `M` `docs/STATUS.md`

</details>

### 08/12/2026

#### `a00913226` audit: stock and Android O-MR1 config, vermagic, driver fixes

08/12/2026 03:43 · build r30 (vert) · 11 fichier(s)

```text
Config (same values as the stock Jancar kernel, 0 gap left with the
o-mr1 android-3.18 android-base.cfg):
- DEVMEM, DEVKMEM, USELIB, INET_LRO off (required by Android)
- LOCALVERSION_AUTO and ARM_PATCH_PHYS_VIRT off: vermagic is now
  "3.18.79+ SMP preempt mod_unload modversions ARMv7" like the stock
  /vendor/lib/modules/*.ko
- SLUB_DEBUG and DEBUG_PREEMPT off, frame pointers instead of
  ARM_UNWIND (no more EXIDX link warnings), VT / PS2 off
- USB_NET_RNDIS_HOST on (phone USB tethering), as in the stock kernel

Code:
- tda7729: bounded %14s and NUL-terminated buffer in the debug proc
  write (stack overflow with a long word)
- emi_mpu: pass the module name to aee_kernel_exception()
- memblock: free_memblock_runtime() no longer depends on DEBUG_FS
- jancar gpios: copy only the written bytes, never drive GPIO 0 when
  the DT node is missing
- metazone: cap ioctl buffer sizes at the 1 MiB reserved region
- wch: %19s so wch_disable / garbage_log match, NUL-terminated buffers
- tvd: NUL-terminated proc buffer

Report: docs/AUDIT.md
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/configs/ac8227l_defconfig`
- `A` `docs/AUDIT.md`
- `M` `docs/README.md`
- `M` `docs/STATUS.md`
- `M` `drivers/misc/autochips/metazone/metazone_drv.c`
- `M` `drivers/misc/autochips/tvd/src/tvd_mod.c`
- `M` `drivers/misc/autochips/wch/wch_drv.c`
- `M` `drivers/misc/jancar/gpios/gpios.c`
- `M` `drivers/misc/mediatek/emi_mpu/mt8127/emi_mpu.c`
- `M` `mm/memblock.c`
- `M` `sound/soc/codecs/tda7729.c`

</details>

#### `8e50b3e4f` jancar: rebuild ir_tv and the rc-jancar keymap, stock IR receiver config

08/12/2026 03:54 · build r31 (**échec**) · 11 fichier(s)

```text
- drivers/misc/jancar/ir_tv/irtv.c: /dev/ir_tv of the stock kernel,
  rebuilt from the stock binary (debug info + disassembly). NEC frames
  without carrier on ac8227l_pin_35, same timings (GPIO_SET_TIME 15 us)
  and ioctls: RR_IR_TV_SEND_CODE _IOW('j', 0x40, int) sends address,
  address 2, command, ~command and a repeat code; RR_IR_TV_SEND_TOUCH
  _IOW('j', 0x41, int) sends 4 raw bytes. Called by libJanCarIVI.so
  (IRTV::sendCode / IRTV::sendTouch). Never drives GPIO 0 when the DT
  node is missing; the pin is requested once instead of at every edge.
- drivers/media/rc/keymaps/rc-jancar.c: NEC keymap of the stock kernel,
  scancode N gives key N (1 to KEY_MAX), used by the gpio-ir-receiver
  node of the stock ODMDTBO.
- defconfig: MEDIA_RC_SUPPORT, RC_CORE, IR_GPIO_CIR and the decoders
  as in the stock kernel, JANCAR_IR_TV.
- docs: MISSING / STATUS / AUDIT. mfi_encrypt is decoded (Jancar
  anti-copy check with a key in the stock kernel, unused by the
  JCAC10003 userspace) but not added.
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/configs/ac8227l_defconfig`
- `M` `docs/AUDIT.md`
- `M` `docs/MISSING.md`
- `M` `docs/STATUS.md`
- `M` `drivers/media/rc/keymaps/Makefile`
- `A` `drivers/media/rc/keymaps/rc-jancar.c`
- `M` `drivers/misc/jancar/Kconfig`
- `M` `drivers/misc/jancar/Makefile`
- `A` `drivers/misc/jancar/ir_tv/Makefile`
- `A` `drivers/misc/jancar/ir_tv/irtv.c`
- `M` `include/media/rc-map.h`

</details>

#### `a21d16294` docs: STOCK: mfi_encrypt is the Jancar anti-copy chip [skip ci]

08/12/2026 03:56 · documentation, pas de build · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/STOCK.md`

</details>

#### `c1e58b6dc` jancar: ir_tv: keep GPIO_SET_TIME global as in the stock kernel

08/12/2026 04:00 · build r32 (vert) · 1 fichier(s)

```text
As a static variable that nothing writes, GCC folded it to 15 and
udelay(9000 - GPIO_SET_TIME) became a constant delay over 2 ms, which
links to __bad_udelay (CI run 47982502799). The stock kernel has it as a
global data symbol.
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/jancar/ir_tv/irtv.c`

</details>

#### `71d9b1000` docs: STATUS / AUDIT: CI r32 green after the audit [skip ci]

08/12/2026 04:07 · documentation, pas de build · 2 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/AUDIT.md`
- `M` `docs/STATUS.md`

</details>

#### `5a13315b1` jancar: rebuild mfi_encrypt (anti-copy chip check, /proc/mfi_encrypt)

08/12/2026 07:24 · build r33 (vert) · 7 fichier(s)

```text
I2C driver of the "jancar,mfi_encrypt" chip (0x62 in the stock ODMDTBO),
rebuilt from the stock kernel binary. Not the Apple MFi coprocessor: a
read of /proc/mfi_encrypt writes register 0xA0 with 8 random bytes,
reads 10 bytes back 50 ms later, turns them into 8 bytes with
EDesEn_Crypt() and the 16-byte key of the stock kernel, and gives "1"
when they match the challenge, "0" otherwise. Writes are ignored.

EDesEn_Crypt() was checked against a step-by-step translation of the
stock assembly on 10000 random answers (0 difference). Not tried on a
chip.

Only change: the read returns the length of the text and never copies
more than asked (the stock one returned the requested size).
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/configs/ac8227l_defconfig`
- `M` `docs/MISSING.md`
- `M` `docs/STATUS.md`
- `M` `drivers/misc/jancar/Kconfig`
- `M` `drivers/misc/jancar/Makefile`
- `A` `drivers/misc/jancar/mfi_encrypt/Makefile`
- `A` `drivers/misc/jancar/mfi_encrypt/mfi_encrypt.c`

</details>

#### `ae74b6308` usb20: CarPlay part 1: role switch driver, MUSB session hooks, atc2ctl

08/12/2026 07:37 · build r34 (vert) · 10 fichier(s)

```text
- usb20/mt8127/carplay.c: the AC8257 "carplay" USB driver, which has the
  same functions as the stock AC8227L one: asks an iPhone (05ac:12a8) on
  the OTG port to become USB host (Apple requests 0x53 / 0x51) through
  /sys/carplay/role, /sys/carplay/carplay{enable,connect}status and the
  carplay=connect / carplay=disconnect uevents. OTG path of the stock
  kernel ("/mt_usb/musb-hdrc.0.auto/"), sysfs_streq() for the values,
  kobject_get_path() results freed.
- musb_core: the stock CarPlay hooks (bus suspend during a session ->
  SOF counter check, b_wait_acon timeout, suspend / resume); "mode"
  also accepts a_host / b_peripheral, the names the stock init scripts
  write. Unlike the AC8257 code, no VBUS toggling or IRQ affinity (the
  stock kernel has none) and the SOF check only replaces the HNP timer
  during a CarPlay session.
- MUSB attributes: MediaTek had them compiled out (#undef CONFIG_SYSFS);
  kept with ATC_CARPLAY_FEATURE, also under /sys/atc2ctl as in the
  stock kernel. The handlers use mtk_musb (the atc2ctl kobject is not a
  device). srp_store wrote a long into an unsigned short (kstrtol):
  fixed with kstrtoul.
- CONFIG_ATC_CARPLAY_FEATURE (stock option name) in the defconfig.
- docs: CARPLAY.md, README, STATUS, MISSING.
```

<details><summary>Fichiers</summary>

- `M` `README.md`
- `M` `arch/arm/configs/ac8227l_defconfig`
- `A` `docs/CARPLAY.md`
- `M` `docs/MISSING.md`
- `M` `docs/README.md`
- `M` `docs/STATUS.md`
- `M` `drivers/misc/mediatek/usb20/Kconfig`
- `M` `drivers/misc/mediatek/usb20/mt8127/Makefile`
- `A` `drivers/misc/mediatek/usb20/mt8127/carplay.c`
- `M` `drivers/misc/mediatek/usb20/musb_core.c`

</details>

#### `090182a7d` usb: CarPlay part 2: iap2 and ncm gadget functions, forced USB role, dual_role_usb

08/12/2026 07:59 · build r35 (vert) · 12 fichier(s)

```text
- f_iap2.c: AutoChips iAP2 function (AC8257) ported to 3.18: /dev/iAP2Dev,
  carplay_gadget_iap2 uevents, sets g_carplay_setalt; fixes positive
  -ENODEV, poll without device, configfs mutex leak, double misc_register;
  per-transfer messages moved to pr_debug.
- f_ncm.c: stock CarPlay uevent "carplay=interface<N>" (carplay_gadget_ncm),
  NULL-safe notify request free in ncm_unbind.
- android.c: ncm and iap2 functions rebuilt from the stock kernel (same
  order and messages), f_ncm.c / f_iap2.c built inside android.c as stock;
  ncm_ethaddr parsed with %hhx (stock wrote ints past ethaddr[5]).
- usb20: wire .set_mode as the stock kernel: mt_usb_set_mode() keeps the
  forced role and reruns the ID pin work, which uses it instead of probing
  the ID pin, so "b_peripheral" / "a_host" (CarPlay init scripts) work.
- musb_core.c: /sys/class/dual_role_usb/otg rebuilt from the stock kernel
  (state from "otg=host"/"otg=dev", data_role switches the controller).
- docs: CARPLAY, STATUS, MISSING, README.
```

<details><summary>Fichiers</summary>

- `M` `README.md`
- `M` `docs/CARPLAY.md`
- `M` `docs/MISSING.md`
- `M` `docs/README.md`
- `M` `docs/STATUS.md`
- `M` `drivers/misc/mediatek/usb20/mt8127/usb20.c`
- `M` `drivers/misc/mediatek/usb20/mt8127/usb20_host.c`
- `M` `drivers/misc/mediatek/usb20/musb_core.c`
- `M` `drivers/misc/mediatek/usb20/musb_core.h`
- `M` `drivers/usb/gadget/android.c`
- `A` `drivers/usb/gadget/function/f_iap2.c`
- `M` `drivers/usb/gadget/function/f_ncm.c`

</details>

#### `380d7f0a9` ci: pack test images with the V1.1.21R7 ramdisks, publish Module.symvers; disable BLK_DEV_BSG

08/12/2026 08:37 · build r36 (vert) · 11 fichier(s)

```text
The project owner's JCAC10003 unit runs V1.1.21R7: its root imports /init.jancar.rc from the ramdisk and its
vendor partition has no init.jancar.rc, so the V1.1.80R6 ramdisk loaded no Jancar init script on that unit.
mkbootimg.py gets --cmdline (V1.1.21R7 boots with buildvariant=userdebug) and rebuilds both V1.1.21R7 stock
images byte for byte up to their signature.

BLK_DEV_BSG adds bsg_dev to struct request_queue, which changes the MODVERSIONS CRC of exported symbols whose
types reach it (cdev_add through struct inode): off as in the stock config. Module.symvers is published to check
the six stock connectivity modules against each build.

Docs: V1.1.21R7 vs V1.1.80R6, stock command-line keys, module CRC check.
```

<details><summary>Fichiers</summary>

- `M` `.github/workflows/build.yml`
- `M` `README.md`
- `M` `arch/arm/configs/ac8227l_defconfig`
- `M` `docs/AUDIT.md`
- `M` `docs/BUILD.md`
- `M` `docs/STATUS.md`
- `M` `docs/STOCK.md`
- `M` `tools/ac8227l/mkbootimg.py`
- `M` `tools/ac8227l/stock/README.md`
- `A` `tools/ac8227l/stock/boot_ramdisk_v1.1.21r7.cpio.gz`
- `A` `tools/ac8227l/stock/recovery_ramdisk_v1.1.21r7.cpio.gz`

</details>

#### `7edec276a` modversions: match the stock struct layouts the vendor modules were built against

08/12/2026 08:51 · build r37 (vert) · 9 fichier(s)

```text
The six stock connectivity modules of /vendor/lib/modules (V1.1.21R7) were refused by r36: 212 of 573 kernel
symbol CRCs differed, module_layout included. gdb ptype on the stock V1.1.80R6 vmlinux (debug info) against our
objects, for the 840 types genksyms expands, found 5 differences:

- struct bug_entry: file/line from DEBUG_BUGVERBOSE (reached through struct module): off as in the stock config
- struct super_block: Autochips s_storage_full: STORAGE_FULL_WRITE_FORBIDDEN Kconfig (stock option, already in
  the defconfig), field and the stock exports set_fs_full/set_fs_not_full/get_fs_full_flag; the stock write
  refusal itself is not ported
- struct mmc_card/mmc_host/mmc_host_ops: Autochips fields of the stock kernel, same places, under the new
  MMC_ATC_STOCK_ABI option (used by the sdio_* CRCs of the Wi-Fi module)

After the fix, the 291 exports of the objects built locally all have the CRC the stock modules expect.
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/configs/ac8227l_defconfig`
- `M` `docs/AUDIT.md`
- `M` `docs/STATUS.md`
- `M` `drivers/mmc/Kconfig`
- `M` `fs/Kconfig`
- `M` `fs/super.c`
- `M` `include/linux/fs.h`
- `M` `include/linux/mmc/card.h`
- `M` `include/linux/mmc/host.h`

</details>

#### `2854a6bdd` touch: GT928 and focaltech_touch of the AC8257 tree, retry at screen on; wmt bridge autok_cb

08/12/2026 08:59 · build r38 (**échec**) · 33 fichier(s)

```text
Touch, as in the LibreHU AC8257 4.9 kernel:
- GT928: the Jancar version (GT911 of the JCAC10003 unit), with the stock gt9xx_props calibration
  (A..F/Div of /jancar/config/pointercal.xml) under JANCAR_SOLUTION
- focaltech_touch (the stock AC8227L kernel has the same files), tried after GT928; its tpd GPIO globals
  renamed (GT928 defines the same names)
- mtk_tpd: drivers tried again 1 s after each screen on (20 times) and on mtk_tpd.retry_probe when none was
  found at boot; tpd_remove() only unregisters a registered input device; stock compatible
  mediatek,ac8227l-touch
- GT1151 no longer built unconditionally (the stock kernel does not have it)

Connectivity: struct wmt_platform_bridge gets the stock autok_cb and mtk_wcn_cmb_stub_1vautok_for_dvfs(): r37
had one CRC left different from the stock wmt_drv.ko (wmt_export_platform_bridge_register); now 0x84d2c007
as expected.
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/configs/ac8227l_defconfig`
- `M` `docs/AUDIT.md`
- `M` `docs/README.md`
- `M` `docs/STATUS.md`
- `A` `docs/TOUCH.md`
- `M` `drivers/input/touchscreen/mediatek/GT928/Makefile`
- `M` `drivers/input/touchscreen/mediatek/GT928/goodix_tool.c`
- `M` `drivers/input/touchscreen/mediatek/GT928/gt9xx_driver.c`
- `M` `drivers/input/touchscreen/mediatek/GT928/gt9xx_update.c`
- `M` `drivers/input/touchscreen/mediatek/GT928/tpd_custom_gt9xx.h`
- `M` `drivers/input/touchscreen/mediatek/Kconfig`
- `M` `drivers/input/touchscreen/mediatek/Makefile`
- `A` `drivers/input/touchscreen/mediatek/focaltech_touch/Kconfig`
- `A` `drivers/input/touchscreen/mediatek/focaltech_touch/Makefile`
- `A` `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_common.h`
- `A` `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_config.h`
- `A` `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_core.c`
- `A` `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_core.h`
- `A` `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_esdcheck.c`
- `A` `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_ex_fun.c`
- `A` `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_ex_mode.c`
- `A` `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_flash.c`
- `A` `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_flash.h`
- `A` `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_flash/Makefile`
- `A` `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_flash/focaltech_upgrade_ft5446.c`
- `A` `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_gesture.c`
- `A` `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_i2c.c`
- `A` `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_point_report_check.c`
- `A` `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_proximity.c`
- `M` `drivers/input/touchscreen/mediatek/mtk_tpd.c`
- `M` `drivers/misc/mediatek/connectivity/common/wmt_build_in_adapter.c`
- `M` `drivers/misc/mediatek/connectivity/common/wmt_build_in_adapter.h`
- `M` `drivers/misc/mediatek/include/mt-plat/mtk_wcn_cmb_stub.h`

</details>

#### `721f73c60` touch: GT928: weak ti_touchscreen_flag (link error)

08/12/2026 09:09 · build r39 (vert) · 1 fichier(s)

```text
The AC8257 GT9xx driver reads ti_touchscreen_flag, defined by the Autochips TI link touch manager
(atc_touchpad_menager.c) that this tree does not have: weak definition at 0.
```

<details><summary>Fichiers</summary>

- `M` `drivers/input/touchscreen/mediatek/GT928/gt9xx_driver.c`

</details>

#### `963421218` dts: consys: stock compatible mediatek,ac8227l-consys first

08/12/2026 09:16 · build r40 (vert) · 3 fichier(s)

```text
The stock wmt_drv.ko of /vendor/lib/modules only looks for mediatek,ac8227l-consys (and names of other
chips), not mediatek,mt8127-consys: without it no Wi-Fi, Bluetooth, GPS or FM even with matching symbol CRCs
(r39: 0 of 573 different). The MT8127 name stays second.
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/boot/dts/mt8127.dts`
- `M` `docs/AUDIT.md`
- `M` `docs/STATUS.md`

</details>

#### `24cbe3009` docs: STATUS: CRC 0/573, consys name, boot menu in the device tree [skip ci]

08/12/2026 09:19 · documentation, pas de build · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/STATUS.md`

</details>

#### `83f98602f` mkbootimg: MediaTek KERNEL header like the stock boot.img

08/12/2026 09:42 · build r41 (vert) · 4 fichier(s)

```text
The stock kernel section starts with the 512-byte MediaTek image header (magic 0x58881688, size, name KERNEL,
0xff padding). The stock LK boots both, but the test images now match the stock layout: header added to a bare
zImage-dtb (--no-mtk-header to skip it). Stock boot.img V1.1.21R7 still rebuilt byte for byte from its bare
kernel or its full kernel section (without the 256-byte signature, which cannot be made without the OEM key).

Docs: what the V1.1.21R7 LK checks (signature only when the secro policy asks for it, fastboot boot path without
verification), safest first test in recovery.
```

<details><summary>Fichiers</summary>

- `M` `docs/BUILD.md`
- `M` `docs/LK.md`
- `M` `docs/STATUS.md`
- `M` `tools/ac8227l/mkbootimg.py`

</details>

#### `3a4f32d7a` docs: STATUS: stock sw_wp_en eMMC write protection not implemented [skip ci]

08/12/2026 11:08 · documentation, pas de build · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/STATUS.md`

</details>

#### `cc3668d94` leds: Jancar backlight range from MetaZone, like the stock kernel

08/12/2026 13:38 · build r42 (vert) · 5 fichier(s)

```text
The stock 3.18.79 kernel of the AC8227L units maps every LED brightness into a
range stored in MetaZone: 0x101D7 = 0x51525354 marks it, 0x101D8 is the top and
0x101D9 the bottom (0..255). Both come from read-write min_brightness and
max_brightness class attributes that take a percent and store
255 - percent * 255 / 100 (the stock firmware writes them from
/jancar/config/jac_settings.json). Without the marker the stock defaults stay:
0..202. Rebuilt from the stock binary (led-class.c / leds.h).

Differences: the range is read again while MetaZone is not up yet (the stock
reads once), and the mapping uses signed math so a reversed range stays in 0..255.
```

<details><summary>Fichiers</summary>

- `M` `docs/STATUS.md`
- `M` `drivers/leds/Makefile`
- `M` `drivers/leds/led-class.c`
- `M` `drivers/leds/led-core.c`
- `M` `drivers/leds/leds.h`

</details>

#### `de877ba74` docs: LK: reboot bootloader does not reach fastboot (RTC check disabled by Jancar) [skip ci]

08/12/2026 18:22 · documentation, pas de build · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/LK.md`

</details>

#### `c791caacc` docs: LK: fastboot through the preloader FASTBOOT handshake [skip ci]

08/12/2026 18:33 · documentation, pas de build · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/LK.md`

</details>

#### `90e8484b7` docs: LK: no fastboot boot command, unlock confirm reads the SoC keypad matrix [skip ci]

08/12/2026 18:58 · documentation, pas de build · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/LK.md`

</details>

#### `7d1119845` librehu: bring-up tools for test kernels in the recovery partition

08/12/2026 23:35 · build r43 (vert) · 11 fichier(s)

```text
Same method as the AC8257 / UJC201 kernel (drivers/misc/librehu/bringup_reboot.c):
inactive unless ac8227l_bringup.enable=1 is on the command line, which the CI
adds to recovery_test_ac8227l.img only.

The V1.1.21R7 LK starts RECOVERY on the RTC recovery flag (only read, never
cleared), then the MetaZone 0x101A2 boot counter (> 4), then a "boot-recovery"
MISC command, whatever ended the previous boot. Any of them left set loops on
the test kernel, and the way out (preloader FASTBOOT after a power cut) loses
the log. When active:
- clear the three requests early (rtc_clear_recovery() added to the MTK RTC
  code), so a crash ends with a normal boot of the stock kernel, which keeps
  the test kernel log in /proc/last_kmsg and pstore;
- timed panic (CONFIG_AC8227L_BRINGUP_PANIC_SECS, 150 s, panic_secs param);
- userspace restarts turned into the same panic (power-off left alone);
- retry and oneshot modes as on the AC8257, untested here.

Also CONFIG_DEBUG_BUGVERBOSE=y, and the recovery_test image gets
initcall_debug ignore_loglevel log_buf_len=2M (workflow_dispatch input
test_cmdline to change it). Docs: BUILD.md "Tester un noyau", LK.md order of
the recovery requests.
```

<details><summary>Fichiers</summary>

- `M` `.github/workflows/build.yml`
- `M` `arch/arm/configs/ac8227l_defconfig`
- `M` `docs/BUILD.md`
- `M` `docs/LK.md`
- `M` `drivers/misc/Kconfig`
- `M` `drivers/misc/Makefile`
- `A` `drivers/misc/librehu/Kconfig`
- `A` `drivers/misc/librehu/Makefile`
- `A` `drivers/misc/librehu/ac8227l_bringup.c`
- `M` `drivers/misc/mediatek/include/mt-plat/mtk_rtc.h`
- `M` `drivers/misc/mediatek/rtc/mtk_rtc_common.c`

</details>

### 09/12/2026

#### `cc976ac11` librehu: early pstore console for test kernels (ARM32 port of the AC8257 one)

09/12/2026 06:16 · build r44 (vert) · 8 fichier(s)

```text
Copies the kernel log into the ramoops console zone (cprz, 0x83FBF000 with the
stock pstore layout, persistent_ram format, no ECC) from setup_arch(), right
after paging_init(), so that a test kernel dying before the MTK RAM console
(console_initcall) and ramoops (postcore_initcall) still leaves its log in
/sys/fs/pstore/console-ramoops* of the next stock boot.

Same switch as the other bring-up tools (ac8227l_bringup.enable=1, read as an
early parameter), so only the recovery_test image has it. The zone must be
reserved lowmem (reserved-memory without no-map in the DT); each write is
cleaned to DRAM. ramoops stops it before taking the zone over.
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/configs/ac8227l_defconfig`
- `M` `arch/arm/kernel/setup.c`
- `M` `docs/BUILD.md`
- `M` `drivers/misc/librehu/Kconfig`
- `M` `drivers/misc/librehu/Makefile`
- `A` `drivers/misc/librehu/early_pstore_console.c`
- `M` `fs/pstore/ram.c`
- `A` `include/linux/ac8227l_early_pstore_console.h`

</details>

#### `7f272b24e` trustzone: use the SMC calling convention on ARM32 like the stock kernel

09/12/2026 21:20 · build r45 (vert) · 2 fichier(s)

```text
The AC8227L secure monitor only handles SMCCC calls (function ID 0x32000008
in r0). With the legacy call (session handle in r0) the SMC comes back with
r0 untouched, KREE_InitTZ() returns MTEE_SESSION_HANDLE_SYSTEM (0xFFFF1234)
and mtee_probe() hits BUG() 0.27 s into boot (seen on a JCAC10003 unit).

Enable ARM_SMC_CALLING_CONVENTION for CONFIG_ARCH_MT8127 and rewrite the
ARM32 branch (it used x0..x5 register names and never compiled) with the
register use of the stock 21R7 tz_service_call: r0 = function ID, r1 =
handle, r2 = op, r3 = arg1, r4 = arg2, r5 = REE buffer; REE service command
in r2, call again with the function ID, result in r3.
```

<details><summary>Fichiers</summary>

- `M` `docs/STATUS.md`
- `M` `drivers/misc/mediatek/trustzone/tz_system.c`

</details>

#### `815988a81` docs: BUILD: the boot partition is BOOTIMG for fastboot [skip ci]

09/12/2026 21:26 · documentation, pas de build · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/BUILD.md`

</details>

#### `423eed357` docs: STATUS: TEE fix built and checked in the zImage [skip ci]

09/12/2026 21:27 · documentation, pas de build · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/STATUS.md`

</details>

#### `b8a17ed1b` mfd: mt6397: register at arch_initcall like the stock kernel, no NULL domain removal

09/12/2026 21:38 · build r46 (vert) · 2 fichier(s)

```text
On a JCAC10003 unit the MT6323 child of the PMIC wrapper was probed at
module_init time, 1.57 s into boot, read chip ID 0x2050 ('unsupported chip:
8272') and the error path called irq_domain_remove() on a NULL domain:
kernel oops and panic.

The stock 21R7 kernel has the same probe (same chip IDs, same CID register,
same error path) but registers the driver at arch_initcall
(__initcall_mt6397_driver_init3), right after the postcore PMIC wrapper, so
the PMIC is probed before the drivers that use it. Do the same, and only
remove the IRQ domain when one was created.
```

<details><summary>Fichiers</summary>

- `M` `docs/STATUS.md`
- `M` `drivers/mfd/mt6397-core.c`

</details>

#### `707b7c198` mfd: mt6397: treat the MT6350 (chip ID 0x1050/0x2050) as an MT6323 like the stock kernel

09/12/2026 21:49 · build r47 (vert) · 2 fichier(s)

```text
JCAC10003 boards carry an MT6350 PMIC. Its chip ID register reads 0x2050
(also on the running stock system, through pmic_access), which our probe
rejected as unsupported. The stock 21R7 mt6397_probe maps 0x1050 and 0x2050
to the MT6323 code right after platform_get_irq() and takes the MT6323 path
(same interrupt registers, same six cells). Do the same; the compiled
sequence matches the stock one instruction for instruction.
```

<details><summary>Fichiers</summary>

- `M` `docs/STATUS.md`
- `M` `drivers/mfd/mt6397-core.c`

</details>

#### `c75a1ac41` dts/cpufreq: put mtcpufreq under /odm with the stock compatible

09/12/2026 22:06 · build r48 (vert) · 3 fichier(s)

```text
On a JCAC10003 unit the kernel hit BUG() in mt_cpufreq_volt_set() 2.87 s
into boot: regulator_set_voltage() returned -EINVAL on a dummy regulator
('/mtcpufreq: could not find phandle'). The LK applies the stock ODM
overlay on top of our DT; its fragment on &odm redefines the MT6323
regulators with new phandles, so our /mtcpufreq node kept pointing to a
phandle that no longer existed.

Move the node to /odm/mtcpufreq with the stock compatible
mediatek,ac8227l-cpufreq, like the stock DT, so the overlay merges into it,
and accept that compatible in the cpufreq driver. Checked with fdtoverlay
and the unit's odm.dtbo: one cpufreq node, reg-vproc-supply resolves to
buck_vproc, no other dangling supply.
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/boot/dts/ac8227l_dtbo.dts`
- `M` `docs/STATUS.md`
- `M` `drivers/misc/mediatek/base/power/mt8127/mt_cpufreq.c`

</details>

#### `7dada42a3` uart: accept the stock mediatek,ac8227l-uart compatible

09/12/2026 22:19 · build r49 (vert) · 3 fichier(s)

```text
On a JCAC10003 unit kernel_init crashed 3.01 s into boot when opening
/dev/console: the LK passes console=ttyMT0, but no ttyMT port existed
('ttyMT driver does not set tty->port') because our UART nodes used
mediatek,mt8127-uart, which the MediaTek UART driver does not match.
The stock DT has the same four nodes (same registers, IRQs, clocks,
pinctrl, cell-index) with mediatek,ac8227l-uart, and the stock driver
matches it.

Use mediatek,ac8227l-uart (then mediatek,mt8127-uart) in the nodes and
add both to the driver table.
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/boot/dts/mt8127.dts`
- `M` `docs/STATUS.md`
- `M` `drivers/misc/mediatek/uart/uart.c`

</details>

#### `095b1bc80` mtkfb: take the frame buffer from the stock atc-framebuffer node

09/12/2026 22:46 · compilé dans r50 · 2 fichier(s)

```text
The AC8227L LK passes no "atag,videolfb" in /chosen, so fb_base_pa and
vramsize stayed 0 and mtkfb_probe failed with -ENOMEM ("unable to
allocate memory for frame buffer"): no /dev/graphics/fb0, hwcomposer
aborted in a loop and the screen stayed black (r49 test on JCAC10003).

Like the stock kernel (mtkfb_parse_tag_videolfb), read base and size
from the reserved-memory node "atc-framebuffer" (reg = <0 base 0 size>)
and keep "atag,videolfb" as a fallback.

The region is RAM in the linear map (not no-map), so ioremap_nocache()
returns NULL on ARM. The stock disphal_allocate_fb uses __va(pa): do the
same when the whole region is lowmem, else keep ioremap.
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/video/mt8127/videox/disp_hal.c`
- `M` `drivers/misc/mediatek/video/mt8127/videox/mtkfb.c`

</details>

#### `de30f4de1` gpu: enable the Mali-450 GPU with the MT8127 platform glue

09/12/2026 22:56 · build r50 (vert) · 8 fichier(s)

```text
r49 on JCAC10003 booted Android but SurfaceFlinger died in a loop:
eglInitialize() = EGL_BAD_ALLOC, "no suitable EGLConfig found". The
stock kernel builds Mali Utgard r8p0-00dev0 (MTK_GPU_SUPPORT=y) with a
platform/ac8227l glue; our tree had no MT8127 glue, so the GPU was off.

- platform/mt8127: Mali-450 glue from the BQ Aquaris M10 3.18 kernel
  (GPL, same mali_r8p0-00dev0 path). Compared with the stock vmlinux:
  same functions, strings and mali_gpu_data. Stock differences kept:
  ac8227l-mfg / ac8227l-scpsys compatibles (with the mt8127 ones), GPU
  powered on at the end of mali_pmm_init, MFG power domain suspend and
  resume chained with mali_pm_suspend/resume (dev.pm_domain at 0x10c,
  as in the stock).
- GED: the stock has no GPU DVFS driver and builds GED against inline
  stubs (one level). Add the same stub mt_gpufreq.h in ged/include,
  seen by GED only.
- ac8227l_defconfig: MTK_GPU_SUPPORT=y like the stock IKCONFIG.
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/configs/ac8227l_defconfig`
- `M` `docs/STATUS.md`
- `A` `drivers/misc/mediatek/gpu/ged/include/mt_gpufreq.h`
- `A` `drivers/misc/mediatek/gpu/gpu_mali/mali_utgard/mali/mali_r8p0-00dev0/platform/mt8127/arm_core_scaling.c`
- `A` `drivers/misc/mediatek/gpu/gpu_mali/mali_utgard/mali/mali_r8p0-00dev0/platform/mt8127/arm_core_scaling.h`
- `A` `drivers/misc/mediatek/gpu/gpu_mali/mali_utgard/mali/mali_r8p0-00dev0/platform/mt8127/platform.c`
- `A` `drivers/misc/mediatek/gpu/gpu_mali/mali_utgard/mali/mali_r8p0-00dev0/platform/mt8127/platform_pmm.c`
- `A` `drivers/misc/mediatek/gpu/gpu_mali/mali_utgard/mali/mali_r8p0-00dev0/platform/mt8127/platform_pmm.h`

</details>

#### `9c5f1ecbd` mali: defer the probe until the MFG driver is ready

09/12/2026 23:08 · build r51 (vert) · 2 fichier(s)

```text
r50 on JCAC10003 panicked at 1.43 s in mali_probe: "mali_clk_enable![-1]"
then the debug assert of mali_mmu_raw_reset() on Mali_PP2_MMU. Mali
probed at device_initcall, before the MFG driver of platform_pmm.c
(late_initcall), so mfg_start was NULL and the GPU was never clocked.

Like the stock kernel and the BQ Aquaris M10 tree, return -EPROBE_DEFER
while mtk_mfg_is_ready() is false ("mfg is not ready, Mali id defer"),
and register Mali at late_initcall right before mfg_driver_init, as in
the stock initcall table (__initcall_mali_module_init7).
```

<details><summary>Fichiers</summary>

- `M` `docs/STATUS.md`
- `M` `drivers/misc/mediatek/gpu/gpu_mali/mali_utgard/mali/mali_r8p0-00dev0/linux/mali_kernel_linux.c`

</details>

#### `27431b1f6` mtkfb: map the stock ARM2 display buffers in the M4U

09/12/2026 23:51 · build r52 (vert) · 4 fichier(s)

```text
r51 on JCAC10003 lit the panel (plain blue), then at 31 s DISP_OVL_0 hit
M4U translation faults in a loop on 0x94504000-0x94628000 (the ARM2 rear
camera UI reserve at 0x94500000, right after the frame buffer) until
the hardware watchdog reset the unit.

The stock mtkfb_probe reads the four ARM2 reserved-memory nodes
(atc-wchdi-disp, atc-arm2-backcar-ui, atc-arm2-backcar-frame,
atc-arm2-mdp-out) in mtkfb_parse_tag_videolfb and maps each one 1:1 in
the M4U with disphal_config_m4u_table (m4u_fill_linear_pagetable) right
after disphal_allocate_fb. Do the same.
```

<details><summary>Fichiers</summary>

- `M` `docs/STATUS.md`
- `M` `drivers/misc/mediatek/video/mt8127/videox/disp_hal.c`
- `M` `drivers/misc/mediatek/video/mt8127/videox/disp_hal.h`
- `M` `drivers/misc/mediatek/video/mt8127/videox/mtkfb.c`

</details>

#### `d44484925` docs: unit test log (r45 to r52), GPU and display status [skip ci]

09/12/2026 23:53 · documentation, pas de build · 6 fichier(s)

```text
- STATUS.md: table of the JCAC10003 tests (result, cause, fix, build)
  instead of one long cell.
- MISSING.md: Mali-450 ported; mtkfb takes the frame buffer from
  atc-framebuffer and maps the ARM2 buffers in the M4U (rows 8 and 9).
- AUTOCHIPS.md: the ARM2 reserves read by mtkfb.
- BUILD.md: take dmesg and logcat right away during a test.
- README.md, docs/README.md: status is bring-up (Android boots, panel
  lit), still recovery_test only.
```

<details><summary>Fichiers</summary>

- `M` `README.md`
- `M` `docs/AUTOCHIPS.md`
- `M` `docs/BUILD.md`
- `M` `docs/MISSING.md`
- `M` `docs/README.md`
- `M` `docs/STATUS.md`

</details>

### 10/12/2026

#### `6aff7c843` bring-up: trace the 3 s hang (UART console, MFG power, SMI init)

10/12/2026 00:40 · build r53 (vert) · 4 fichier(s)

```text
The JCAC10003 stops around 3.03 s, right when the deferred Mali probe
powers the GPU while smi_init_late runs. In r51 PID 1 was stuck in
mtk_uart_console_write with the timeout counter at 5001: the console
UART had stopped sending and every message cost 5000 register reads
with interrupts off.

- uart: after a console timeout, skip the UART for one second and log
  once the line status and the UART clock chain (ram console only).
- mali mt8127 glue: read the SPM power status before touching the MFG
  registers; power the MFG domain through genpd if it is off, leave the
  clock gate alone if it stays off. Print the real scp_start mapping.
- smi: trace each step of smi_common_init.
- docs: r51 and r52 results.
```

<details><summary>Fichiers</summary>

- `M` `docs/STATUS.md`
- `M` `drivers/misc/mediatek/gpu/gpu_mali/mali_utgard/mali/mali_r8p0-00dev0/platform/mt8127/platform_pmm.c`
- `M` `drivers/misc/mediatek/smi/variant/smi_variant.c`
- `M` `drivers/misc/mediatek/uart/uart.c`

</details>

#### `c2165aac4` bring-up: keep the test console off the UART, keep the mfg_sel boot parent on

10/12/2026 01:02 · build r54 (vert) · 4 fichier(s)

```text
r53 stopped at the same point (second mali_probe at 3.036 s) with no
UART timeout message: a full hang. The CPU that writes the console
spends about 1 ms per line on the UART with interrupts off, so the
last messages of the Mali init, on another CPU, never reached the ram
console.

- uart: "librehu_mute_uart_console" keeps the console off the UART
  (ram console and pstore only); the recovery_test image sets it.
- mali mt8127 glue: log the mfg_sel parent left by the boot loader and
  its ancestors (prepare/enable counts, rate), then keep that parent
  enabled before clk_set_parent(): dropping the last reference on it
  powers its PLL down while the hardware may still run on it.
- docs: r53 result.
```

<details><summary>Fichiers</summary>

- `M` `.github/workflows/build.yml`
- `M` `docs/STATUS.md`
- `M` `drivers/misc/mediatek/gpu/gpu_mali/mali_utgard/mali/mali_r8p0-00dev0/platform/mt8127/platform_pmm.c`
- `M` `drivers/misc/mediatek/uart/uart.c`

</details>

#### `278f1c90c` bring-up: paced markers in the Mali, MFG and SMI init

10/12/2026 01:14 · build r55 (vert) · 4 fichier(s)

```text
r54 still stopped right after the second mali_probe(), with the UART
off the console: the ram console and pstore take about 0.6 ms per line,
so the CPU that writes the console stays behind the Mali init running
on another CPU and the last steps are lost on the hang.

Print a marker and sleep 20 ms at each step of mali_probe(),
mali_pmm_init(), mali_mfgsys_init(), the first mfg_enable_gpu() and
smi_common_init(), so that every step reaches the ram console before
the next one runs.
```

<details><summary>Fichiers</summary>

- `M` `docs/STATUS.md`
- `M` `drivers/misc/mediatek/gpu/gpu_mali/mali_utgard/mali/mali_r8p0-00dev0/linux/mali_kernel_linux.c`
- `M` `drivers/misc/mediatek/gpu/gpu_mali/mali_utgard/mali/mali_r8p0-00dev0/platform/mt8127/platform_pmm.c`
- `M` `drivers/misc/mediatek/smi/variant/smi_variant.c`

</details>

#### `82fc5e80d` fix(ac8227l): match Mali PP resources to stock dual-core GPU

10/12/2026 02:54 · build r56 (vert) · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `arch/arm/boot/dts/ac8227l_dtbo.dts`

</details>

### 12/12/2026

#### `4d134b479` defconfig: DEBUG_BUGVERBOSE off again, as in the stock kernel

12/12/2026 01:51 · build r57 (vert) · 1 fichier(s)

```text
Commit 7d1119845 turned it back on. It adds file and line to struct
bug_entry, which struct module points to, so module_layout and 3678
other exported CRCs no longer matched the stock modules:
wmt_drv.ko was refused ("disagrees about version of symbol
module_layout") and Wi-Fi, Bluetooth, GPS and FM stayed off.
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/configs/ac8227l_defconfig`

</details>

#### `35a5b82c0` uart: no DMA and no hardware flow control on any port, as the stock kernel

12/12/2026 02:00 · build r58 (vert) · 1 fichier(s)

```text
The stock mtk_uart_default_settings (V1.1.80R6 vmlinux) has tx_mode,
rx_mode and hw_flow at 0 on every port. The MT8127 table put uart0 and
uart1 in VFIFO DMA with hw_flow. On the JCAC10003 the MCU is on
ttyMT1 (uart1, opened by com.jancar.services, lsof under the stock
kernel) and the CAN box on ttyMT2: under r56 ttyMT1 took 1 interrupt
and no DMA interrupt, and JAC_V1 logged "mcu is not sync time to
Arm?", while the CAN box on uart2 (no DMA) was heard.
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/uart/mt8127/platform_uart.c`

</details>

#### `228384267` docs: MCU on ttyMT1, CAN box on ttyMT2, UART without DMA as the stock [skip ci]

12/12/2026 02:01 · documentation, pas de build · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/MCU.md`

</details>

#### `4847e67e8` defconfig: video codec driver on, as in the stock kernel

12/12/2026 02:05 · build r59 (vert) · 2 fichier(s)

```text
The stock kernel has the MT8127 vcodec driver built in (/dev/Vcodec). Without it the vendor
OMX H.264 encoder cannot run and MediaCodec users fail: scrcpy dies with an
IllegalStateException in MediaCodec.dequeueOutputBuffer on r56. The device tree already has
the venc, vdecsys and VDEC nodes (same registers and interrupts as the stock DT).
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/configs/ac8227l_defconfig`
- `M` `docs/STATUS.md`

</details>

#### `4eac3fa7c` docs: r56 to r58 on the JCAC10003, MCU, Wi-Fi and BT work [skip ci]

12/12/2026 02:12 · documentation, pas de build · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/STATUS.md`

</details>

#### `f77a75bed` auxadc: jancar_board_id and jancar_aux, as the stock kernel

12/12/2026 02:15 · build r60 (vert) · 2 fichier(s)

```text
Jancar's stock kernel shows the board id of the AC8227L boards in
/sys/devices/virtual/mtk-adc-cali/mtk-adc-cali/jancar_board_id; the Jancar apps show it and
pick their settings from it. Our kernel had no such node, so the board id was missing.

Same reading as the stock kernel (show_jancar_board_id and its table JancarBoardid,
disassembled from the vmlinux of firmware V1.1.80R6): raw values of AUXADC channels 14 and
15 matched within +-0x88 to its table of 129 boards, first match wins, "00_NULL" when none
matches, "NULL" when a channel cannot be read, no newline. jancar_aux as the stock (write a
channel, read "data[0].data[1]"), with the channel checked. jancar_board_adc gives the two
raw values, for a board missing from the table (as in the AC8257 kernel).
```

<details><summary>Fichiers</summary>

- `M` `docs/MISSING.md`
- `M` `drivers/misc/mediatek/auxadc/mt_auxadc.c`

</details>

#### `7cf1253a4` docs: what the kernel still lacks against the stock (12/12) [skip ci]

12/12/2026 02:21 · documentation, pas de build · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/MISSING.md`

</details>

#### `fbaddb01e` defconfig: BT CVSD on as the stock, no MCE IR keyboard decoder

12/12/2026 02:38 · compilé dans r63 · 2 fichier(s)

```text
CONFIG_MTK_BTCVSD=y: the stock kernel has the BT CVSD driver (misc device /dev/ebc, Bluetooth call audio of
the vendor audio HAL); the DT node btcvsd@18000000 was already there. AudDrv_BTCVSD.c included <mach/irqs.h>,
which MT8127 does not have and the driver does not use (IRQ and registers come from the DT): include removed.

CONFIG_IR_MCE_KBD_DECODER off: it registers "MCE IR Keyboard/Mouse (gpio-rc-recv)" for the IR receiver, an
alphabetic keyboard (dumpsys input: KeyboardType 2) and a mouse for Android's InputReader, so Android believes
a physical keyboard is plugged in and hides the soft keyboard (r60 logs of the JCAC10003). Same fix as the
AC8257 kernel (b04f94e35b). The Jancar remote is NEC, not affected.
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/configs/ac8227l_defconfig`
- `M` `drivers/misc/mediatek/btcvsd/AudDrv_BTCVSD.c`

</details>

#### `ededd3883` gt9xx: /proc/gt9xx_disabletp as the stock Jancar driver

12/12/2026 02:38 · compilé dans r63 · 1 fichier(s)

```text
The stock GT9xx driver (V1.1.80R6, disassembled) has /proc/gt9xx_disabletp (0666), used by the Jancar apps
to lock the touch screen (screen off, standby clock):
  - write: first character, a digit, sets the mode; read: "%d\n";
  - 0 = normal; 1 = a touch left of abs_x_max sends KEY 0x2a0 (wake-up key) press and release instead of the
    touch, touches beyond still pass; 2 or more = touches ignored;
  - suspend sets 1, resume sets 0; the input device gets EV_KEY 0x2a0.
```

<details><summary>Fichiers</summary>

- `M` `drivers/input/touchscreen/mediatek/GT928/gt9xx_driver.c`

</details>

#### `2a6efc4bc` ASoC mt8127: DL2 PCM "MultiMedia2_PLayback", as the stock Jancar kernel

12/12/2026 02:39 · build r61 (**échec**) · 9 fichier(s)

```text
The stock kernel has 15 PCM devices, ours 13: the stock audio HAL looks its PCMs up by stream name and did not
find "MultiMedia2_PLayback" (2nd playback memory interface, DL2). New mt_soc_pcm_dl2.c, built from our DL1
driver and what the stock mtk_pcm_dl2_prepare / mtk_pcm_dl2_trigger do (disassembled):
  - DL2 buffer in DRAM (16 KiB), I07 / I08 to O03 / O04 (DAC) and O00 / O01 (2nd I2S out);
  - prepare: O03 / O04 format (24 bit for 32-bit samples), 2nd I2S out (AFE_I2S_CON3 = rate << 8 | 0xb),
    I2S DAC out, IRQ1 counter and rate (left alone while DL1 plays);
  - IRQ1 paces DL1 and DL2 as in the stock mt_afe_irq_handler; DL1 and DL2 turn IRQ1 off only when the other
    one is stopped.
CPU DAI mt8127-soc-dl2dai-driver, codec DAI mt8127-soc-codec-tx-dai2, DAI link "MultiMedia_DL2" appended last
(the PCM device numbers of the other links do not move), DT node mediatek,mt8127-soc-dl2-pcm.
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/boot/dts/mt8127.dts`
- `M` `sound/soc/mediatek/mt8127/Makefile`
- `M` `sound/soc/mediatek/mt8127/mt_soc_afe_control.c`
- `M` `sound/soc/mediatek/mt8127/mt_soc_afe_def.h`
- `M` `sound/soc/mediatek/mt8127/mt_soc_codec_63xx.c`
- `M` `sound/soc/mediatek/mt8127/mt_soc_dai_stub.c`
- `M` `sound/soc/mediatek/mt8127/mt_soc_machine.c`
- `M` `sound/soc/mediatek/mt8127/mt_soc_pcm_dl1.c`
- `A` `sound/soc/mediatek/mt8127/mt_soc_pcm_dl2.c`

</details>

#### `aa69de5cb` btcvsd: struct time_buffer_info in the mt8127 header

12/12/2026 02:45 · compilé dans r63 · 1 fichier(s)

```text
r61 failed to build: AudDrv_BTCVSD.c uses struct time_buffer_info for the GET_BTCVSD_RX/TX_TIME_BUFFER_INFO
ioctls, but only the mt6580 / mt6570 headers define it. Same definition added to inc/mt8127.
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/btcvsd/inc/mt8127/AudDrv_BTCVSD.h`

</details>

#### `fe5447a4a` metazone: partition path of the AC8227L

12/12/2026 02:45 · build r62 (**échec**) · 1 fichier(s)

```text
The driver came from the AC8257 kernel and opened /dev/block/platform/bootdevice/by-name/metazone, which does
not exist on the JCAC10003: every MetaZone read failed in the r60 logs ("[MTZ] open ... file error", "DW read
... no data"). The stock Jancar kernel (V1.1.80R6) opens /dev/block/platform/soc/11230000.mmc/by-name/METAZONE,
the path Android mounts the other partitions from (/proc/mounts of r60).
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/autochips/metazone/metazone_drv.c`

</details>

#### `412ced84d` btcvsd: static definitions in the mt8127 header (infra_base link clash)

12/12/2026 02:50 · build r63 (vert) · 1 fichier(s)

```text
r62 failed at link time: "drivers/i2c/built-in.o: multiple definition of 'infra_base'". The mt8127
AudDrv_BTCVSD.h defines its globals (infra_base, register offsets, base pointers, IRQ number, buffers) and
i2c-mtk.c has its own global infra_base. AudDrv_BTCVSD.c is the only file that includes the header: all its
definitions are now static.
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/btcvsd/inc/mt8127/AudDrv_BTCVSD.h`

</details>

#### `887eb9208` docs: full kernel reference (KERNEL.md), commit and build history (HISTORY.md), r60 to r63 [skip ci]

12/12/2026 02:58 · documentation, pas de build · 6 fichier(s)

```text
- docs/KERNEL.md: hardware, boot chain, tree, CI and build checks, every defconfig change with its reason, device
  tree rules, each subsystem (source, interfaces, stock comparison, test state), interfaces created by LibreHU,
  test method, known problems.
- docs/HISTORY.md: generated from git and the GitHub Actions run list: every build rN with its result and the
  unit test, every commit with its full message and files.
- STATUS.md: r60 test (board id read, fake MCE IR keyboard, MetaZone path), r61 / r62 build failures, r63 green.
- MISSING.md: BT CVSD, gt9xx_disabletp and DL2 done in r63; cpu_config needs nothing.
- README.md, docs/README.md: links and status.
```

<details><summary>Fichiers</summary>

- `M` `README.md`
- `A` `docs/HISTORY.md`
- `A` `docs/KERNEL.md`
- `M` `docs/MISSING.md`
- `M` `docs/README.md`
- `M` `docs/STATUS.md`

</details>

#### `5c91b4f39` mtkfb: MTKFB_GET_CHANGED_MODE (ioctl 0x80014fcc), as the stock kernel

12/12/2026 03:07 · compilé dans r64 · 2 fichier(s)

```text
The stock composer@2.1 polls ioctl 0x80014fcc, _IOR('O', 204, 1 byte), several times a second: in the r60 logs
"mtkfb_ioctl 0x80014fcc(Invalid) Not support" about 4 600 times in 7 minutes, from 15.9 s on. The stock Jancar
mtkfb_ioctl (V1.1.80R6, disassembled) handles it: access_ok, then copy_to_user of the one-byte changedMode,
-EFAULT on a bad pointer. Commands 200 to 205 (0x4fc8 to 0x4fcd) are the stock rear display path (rear_disp_open,
rear_disp_close, displayPathSwitchMode), not in this tree yet: changedMode stays 0, the value the composer reads
while no rear display path is switched.
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/video/mt8127/videox/mtkfb.c`
- `M` `drivers/misc/mediatek/video/mt8127/videox/mtkfb.h`

</details>

#### `3110c2f9c` thermal: mt8127: no battery thermal zone, as the stock kernel

12/12/2026 03:07 · build r64 (vert) · 1 fichier(s)

```text
The stock Jancar kernel has no mtktsbattery code (no mtkts_battery_* or read_tbat_value symbol in its vmlinux);
ours built mtk_ts_battery.o, whose weak read_tbat_value() logged "E_WF: read_tbat_value doesn't exist" every 5 s
(61 times in the r60 log) and returned 30. The unit has no battery. mt_idle has weak fallbacks for the two timer
hooks, and nothing on MT8127 calls them.
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/thermal/mt8127/Makefile`

</details>

#### `d6f73a9a0` docs: r64, mtkfb ioctl 204 and no battery thermal zone [skip ci]

12/12/2026 03:14 · documentation, pas de build · 3 fichier(s)

```text
KERNEL.md (display ioctl, thermal, interfaces, build r64 with its image hash), STATUS.md (r64 row), HISTORY.md
regenerated.
```

<details><summary>Fichiers</summary>

- `M` `docs/HISTORY.md`
- `M` `docs/KERNEL.md`
- `M` `docs/STATUS.md`

</details>

#### `42ca69b45` metazone: Win32 ioctl layout of the stock AC8227L kernel

12/12/2026 11:58 · compilé dans r66 · 2 fichier(s)

```text
The stock V1.1.80R6 mtz_ioctl copies a 20-byte struct and reads it as
{pInBuf, InSize, pOutBuf, OutSize, pBytesReturned} (DeviceIoControl
order). The AC8257 port had the two sizes first, so each MetaZone ioctl
from Android took a user pointer as the in size and failed:
"[MTZ] ioctl buffer too large (in 3197842404, out 4)" in the r64 logs.
Reorder WIN32_IOCTL_DATA and MTZ_IOCTL_DATA_32.
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/autochips/inc/metazone/metazone_ioctl.h`
- `M` `drivers/misc/autochips/metazone/metazone_drv.c`

</details>

#### `b5b5424ef` gpio users: skip pins missing from the DT instead of a gpiolib WARNING

12/12/2026 11:58 · compilé dans r66 · 2 fichier(s)

```text
r64: backcar GPIO_Init (IOCTL_BC_GPIOINIT) and the Jancar gpios_ioctl
called gpio_request(-ENOENT) for pins absent from the DT, as the stock
does, and gpiolib printed "invalid GPIO -2" with a stack dump. Check
gpio_is_valid() first; the result for user space is the same.
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/autochips/backcar/backcar.c`
- `M` `drivers/misc/jancar/gpios/gpios.c`

</details>

#### `feae158f8` gt9xx_config 0666 as the stock; no stack dump in the MTK fsnotify hook

12/12/2026 11:58 · build r65 (**échec**) · 2 fichier(s)

```text
- /proc/gt9xx_config: the stock creates it 0666 (proc_create mode
  0x1b6). With 0660 com.jancar.services got "Permission denied" 148
  times in the r64 logs.
- fsnotify: the MediaTek debug hook printed a WARNING (and tainted the
  kernel) for any file named *spm* or *wakeup_sources*, such as a log
  copy. Keep the info line only.
```

<details><summary>Fichiers</summary>

- `M` `drivers/input/touchscreen/mediatek/GT928/gt9xx_driver.c`
- `M` `fs/notify/fsnotify.c`

</details>

#### `ecd6c4596` gpios: include linux/ratelimit.h for pr_info_ratelimited

12/12/2026 12:03 · build r66 (vert) · 1 fichier(s)

```text
Fixes the r65 build (DEFINE_RATELIMIT_STATE undeclared).
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/jancar/gpios/gpios.c`

</details>

#### `3ce8ff20c` usb21: second USB port of the AC8227L, as the stock kernel

12/12/2026 12:09 · build r67 (vert) · 28 fichier(s)

```text
The stock V1.1.80R6 kernel drives the second MUSB controller
(0x11270000, SPI 33, DT "mediatek,ac8227l-usb11") with "usb21", a
host-only copy of usb20 whose globals carry an h_ prefix (h_mtk_musb,
h_musb_interrupt, h_usb_phy_poweron...).

- drivers/misc/mediatek/usb21: copy of usb20 made by
  tools/usb21/mk_usb21.py, with the port 1 differences seen in the
  stock code: PHY registers at SIF + 0x900 (h_usb_phy_poweron writes
  0x96b, 0x96e, 0x91a... where port 0 writes 0x86b, 0x86e, 0x81a),
  clocks usb0_main + usb1_main + usb1_mcu + usb_slv (h_usb_enable_clock),
  own driver names, host mode at probe, no gadget (empty hooks).
- h_rename.h renames the 121 usb20 globals used by the copy (list from
  the System.map address ranges of usb20/built-in.o).
- CONFIG_MTK_USB21=y; DT usb1 node enabled with drvvbus <&pio 38 0>.
- DT usb0: drvvbus <&pio 45 0> as the stock ODM overlay; the base value
  <35 0> was not a phandle and of_get_named_gpio() failed.
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/boot/dts/mt8127.dts`
- `M` `arch/arm/configs/ac8227l_defconfig`
- `M` `drivers/misc/mediatek/Makefile`
- `M` `drivers/misc/mediatek/usb20/Kconfig`
- `A` `drivers/misc/mediatek/usb21/Makefile`
- `A` `drivers/misc/mediatek/usb21/h_rename.h`
- `A` `drivers/misc/mediatek/usb21/h_stubs.c`
- `A` `drivers/misc/mediatek/usb21/h_usb20.c`
- `A` `drivers/misc/mediatek/usb21/h_usb20_host.c`
- `A` `drivers/misc/mediatek/usb21/h_usb20_phy.c`
- `A` `drivers/misc/mediatek/usb21/mtk_musb.h`
- `A` `drivers/misc/mediatek/usb21/mtk_musb_reg.h`
- `A` `drivers/misc/mediatek/usb21/mtk_qmu.h`
- `A` `drivers/misc/mediatek/usb21/musb.h`
- `A` `drivers/misc/mediatek/usb21/musb_core.c`
- `A` `drivers/misc/mediatek/usb21/musb_core.h`
- `A` `drivers/misc/mediatek/usb21/musb_debug.h`
- `A` `drivers/misc/mediatek/usb21/musb_dma.h`
- `A` `drivers/misc/mediatek/usb21/musb_gadget.h`
- `A` `drivers/misc/mediatek/usb21/musb_host.c`
- `A` `drivers/misc/mediatek/usb21/musb_host.h`
- `A` `drivers/misc/mediatek/usb21/musb_io.h`
- `A` `drivers/misc/mediatek/usb21/musb_qmu.h`
- `A` `drivers/misc/mediatek/usb21/musb_virthub.c`
- `A` `drivers/misc/mediatek/usb21/musbhsdma.c`
- `A` `drivers/misc/mediatek/usb21/musbhsdma.h`
- `A` `drivers/misc/mediatek/usb21/usb20.h`
- `A` `tools/usb21/mk_usb21.py`

</details>

#### `52d1a9315` ion: reserved heap "ion_reserved_mm_heap" of the stock AC8227L kernel

12/12/2026 12:18 · compilé dans r69 · 3 fichier(s)

```text
The stock V1.1.80R6 ion_drv_platform_heaps has a 4th heap of type and
id 5 (ION_HEAP_TYPE_CUSTOM) named ion_reserved_mm_heap, on the
"atc-wchdi-disp" reserved-memory zone (reserve_memory_display_fn,
0x90600000, 20 MiB), with ion_reserved_heap_* ops (gen_pool, M4U MVA in
phys). Ours had an empty carveout there, so a request for heap 5 failed:
r64 logs, gralloc "[ION]ION_IOC_ALLOC handle is invalid. ret = -19" x3.

- ion_drv.c: heap 5 instead of the empty carveout, base and size from
  the atc-wchdi-disp zone (no zone = no heap, as the stock).
- ion_mm_heap.c: reserved heap ops; buffers carry an ion_mm_buffer_info
  so ION_MM_CONFIG_BUFFER / debug info and the M4U mapping work as for
  the multimedia heap. No write through the linear map (no-map zone).
```

<details><summary>Fichiers</summary>

- `M` `drivers/staging/android/ion/mtk/ion_drv.c`
- `M` `drivers/staging/android/ion/mtk/ion_drv.h`
- `M` `drivers/staging/android/ion/mtk/ion_mm_heap.c`

</details>

#### `75823544a` usb21: dual_role_init is unused on port 1 (no warning)

12/12/2026 12:18 · build r68 (**échec**) · 2 fichier(s)

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/usb21/musb_core.c`
- `M` `tools/usb21/mk_usb21.py`

</details>

#### `5063dff4e` mtkfb: LVDS supply and lcm_index as the stock; ion_drv: include linux/of.h

12/12/2026 12:22 · build r69 (vert) · 4 fichier(s)

```text
- ion_drv.c: RESERVEDMEM_OF_DECLARE needs _OF_DECLARE from linux/of.h (r68 failed).
- mtkfb: "reg-lvds" regulator (PMIC VIO28 on the JCAC10003) set to 2.8 V and enabled at probe,
  disabled at shutdown, as the stock mtkfb_lvds_supply_enable / _disable. Not fatal when missing.
- disp_hal: with several LCM drivers built in, take the panel from "lcm_index=" on the command line
  (stock lcm_get_index) instead of compare_id probing.
- ac8227l_dtbo.dts: &mtkfb reg-lvds-supply = <&mt6323_vio28_reg>, as the stock DT.
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/boot/dts/ac8227l_dtbo.dts`
- `M` `drivers/misc/mediatek/video/mt8127/videox/disp_hal.c`
- `M` `drivers/misc/mediatek/video/mt8127/videox/mtkfb.c`
- `M` `drivers/staging/android/ion/mtk/ion_drv.c`

</details>

#### `77f9eea16` sound: CarPlay voice call PCM "Carplay_Voice_Call_Playback", as the stock kernel

12/12/2026 12:28 · build r70 (vert) · 6 fichier(s)

```text
The stock Jancar AC8227L kernel has sound/soc/mediatek/ac8227l/mt_soc_pcm_carplay_call.c. Disassembled
12/12/2026: it is the DL2 driver with the AFE hardware gain 1 in the path (I07/I08 -> O13/O14, I10/I11 ->
O03/O04 and O00/O01), gain ramp 0x40 at prepare, and the mixer control "Audio Carplay Voice Call Volume"
(0..0x80000, default 0x10000) applied at once while DL2 runs. Same memory interface and buffer as DL2.

- mt_soc_pcm_carplay_call.c: built from our mt_soc_pcm_dl2.c with these differences.
- CPU DAI stub "mt8127-soc-carplaydai-driver", DAI link "Carplay_Voice_Call_Playback" (last, so the PCM
  device numbers of the other links do not move), codec DAI tx-dai2 as the stock.
- mt8127.dts: platform node "mediatek,mt8127-soc-carplay-call-pcm".
```

<details><summary>Fichiers</summary>

- `M` `arch/arm/boot/dts/mt8127.dts`
- `M` `sound/soc/mediatek/mt8127/Makefile`
- `M` `sound/soc/mediatek/mt8127/mt_soc_afe_def.h`
- `M` `sound/soc/mediatek/mt8127/mt_soc_dai_stub.c`
- `M` `sound/soc/mediatek/mt8127/mt_soc_machine.c`
- `A` `sound/soc/mediatek/mt8127/mt_soc_pcm_carplay_call.c`

</details>

#### `3a9297c17` btcvsd: AUDIO_INFRA_BASE_VIRTUAL __maybe_unused; docs: audit of 12/12, r65 to r70

12/12/2026 12:35 · build r71 (annulé) · 5 fichier(s)

```text
- AudDrv_BTCVSD.h (mt8127): the variable is used only by the non-DT path, last warning of ours in the build.
- AUDIT.md: review of everything changed since the 08/12 audit (user entry points, CRC checks, warnings).
- MISSING.md: usb21 port, ION reserved heap, LVDS supply, lcm_index and CarPlay voice PCM done; DVR mode left.
- STATUS.md, HISTORY.md: builds r65 to r70, unit result of r64.
```

<details><summary>Fichiers</summary>

- `M` `docs/AUDIT.md`
- `M` `docs/HISTORY.md`
- `M` `docs/MISSING.md`
- `M` `docs/STATUS.md`
- `M` `drivers/misc/mediatek/btcvsd/inc/mt8127/AudDrv_BTCVSD.h`

</details>

#### `bdd84964a` ci: boot_bootmenu_ac8227l.img, this kernel with the boot menu as /init

12/12/2026 12:36 · build r72 (vert) · 12 fichier(s)

```text
- tools/ac8227l/bootmenu: copy of tools/bootmenu of the device tree (branch TWRP): bootmenu.c (static ARM32,
  no libc), build.sh (clang + lld), gen_ui.py (Pillow, Roboto fonts, Apache 2.0), plus ramdisk_bootmenu.py
  (/init -> /init.stock, menu -> /init in a stock ramdisk).
- build.yml: clang, lld and python3-pil on the runner; the menu is built and packed with the stock V1.1.21R7
  Android ramdisk and this kernel into boot_bootmenu_ac8227l.img (16 MiB), listed in the release notes.
- BUILD.md: the new image and how it is made.
```

<details><summary>Fichiers</summary>

- `M` `.github/workflows/build.yml`
- `M` `docs/BUILD.md`
- `A` `tools/ac8227l/bootmenu/.gitignore`
- `A` `tools/ac8227l/bootmenu/README.md`
- `A` `tools/ac8227l/bootmenu/bootmenu.c`
- `A` `tools/ac8227l/bootmenu/build.sh`
- `A` `tools/ac8227l/bootmenu/fonts/LICENSE`
- `A` `tools/ac8227l/bootmenu/fonts/Roboto-Bold.ttf`
- `A` `tools/ac8227l/bootmenu/fonts/Roboto-Medium.ttf`
- `A` `tools/ac8227l/bootmenu/fonts/Roboto-Regular.ttf`
- `A` `tools/ac8227l/bootmenu/gen_ui.py`
- `A` `tools/ac8227l/bootmenu/ramdisk_bootmenu.py`

</details>

### 13/12/2026

#### `9ad5f172e` ci: boot image always with the boot menu

13/12/2026 02:15 · build r75 (vert) · 3 fichier(s)

```text
The release keeps boot_bootmenu_ac8227l.img as the only boot image;
boot_ac8227l.img (no menu) is no longer built and is removed from the
latest-main release. Back to stock: the stock boot.img. Docs updated.
```

<details><summary>Fichiers</summary>

- `M` `.github/workflows/build.yml`
- `M` `docs/BUILD.md`
- `M` `docs/KERNEL.md`

</details>

### 16/12/2026

#### `eab548c5c` touch: mtk_tpd: fixes of the Jancar AC8257 sources and own ones

16/12/2026 12:30 · compilé dans r77 · 1 fichier(s)

```text
- tpd_get_dts_info(): drop the node reference
- tpd_gpio_as_int() / tpd_gpio_output(): skip a missing pinctrl or state
- fb notifier: ignore an event without data
- tpd_driver_remove(): skip empty slots
- touch_resume workqueue: fall back to system_wq
- tpd_probe(): log a pinctrl failure, kzalloc, no dangling tpd, no leak
  on an LCM size error
- tpd_driver_add(): look for the name first, report a full list
```

<details><summary>Fichiers</summary>

- `M` `drivers/input/touchscreen/mediatek/mtk_tpd.c`

</details>

#### `9e8256be0` touch: focaltech: fixes of the Jancar AC8257 sources, optional power states

16/12/2026 12:30 · compilé dans r77 · 1 fichier(s)

```text
- fts_input_report_key(): key_down cleared on the device data, not
  data[index]
- probe: i2c_set_clientdata(), reset fts_data and clientdata on error
- remove: stop the thread, free the IRQ, reset fts_data
- event thread also wakes on kthread_stop() (the Jancar remove waited
  forever)
- state_focal_power_output0/1 are optional: the AC8227L device trees
  have none; tpd_gpio_output_focal() skips missing states instead of
  passing an error pointer to pinctrl
```

<details><summary>Fichiers</summary>

- `M` `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_core.c`

</details>

#### `bafb02800` input: KEY_JERRY_* codes; gt928: proc and tool bounds

16/12/2026 12:30 · compilé dans r77 · 3 fichier(s)

```text
- include/uapi/linux/input.h: Jancar KEY_JERRY_POWER..MENU (0x290-0x295)
  and KEY_JERRY_WAKEUP (0x2a0), free up to Linux 4.19
- gt9xx_driver: local KEY_JERRY_WAKEUP only when not defined; config
  proc write copies at most count bytes, NUL-terminated, %14s
- goodix_tool: read through a vzalloc buffer and copy_to_user, header
  checked before use, data copied with copy_from_user, IC_TYPE bounded
  (same code as the AC8257 4.9 and 4.19 kernels)
```

<details><summary>Fichiers</summary>

- `M` `drivers/input/touchscreen/mediatek/GT928/goodix_tool.c`
- `M` `drivers/input/touchscreen/mediatek/GT928/gt9xx_driver.c`
- `M` `include/uapi/linux/input.h`

</details>

#### `b86e9b5f5` autochips: dualarm and backcar ARM2 handover fixes

16/12/2026 12:30 · compilé dans r77 · 2 fichier(s)

```text
- dual_hal: spin_lock_irqsave() (the lock is also taken from the
  interrupt path), bounded 50 ms wait for the previous message instead
  of an endless busy loop
- backcar APP_READY: static wait queue woken only by MSG_ARM2_RESPONSE,
  10 s limit (1 s from suspend); on timeout the ARM2 clocks and memory
  are kept and APP_READY is not sent twice; no wake lock from suspend;
  suspend refused with -EBUSY when the ARM2 does not stop
- copy_to_user() errors return -EFAULT; no copy without a user buffer
- free_memblock_runtime() only for regions read from the DT
(same code as the AC8257 4.9 and 4.19 kernels; ARM2 parts build with
CONFIG_ATC_ARM2_ENABLE only)
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/autochips/backcar/backcar.c`
- `M` `drivers/misc/autochips/dualarm/dual_hal.c`

</details>

#### `4e26502f7` lowmemorykiller: never kill librehu.service and jancar.services

16/12/2026 12:30 · compilé dans r77 · 1 fichier(s)

```text
Comm list in /sys/module/lowmemorykiller/parameters/protect, same code
as the AC8257 4.9 and 4.19 kernels. The stock AC8227L kernel protects
nothing; the Jancar AC8257 one skips jancar.services.
```

<details><summary>Fichiers</summary>

- `M` `drivers/staging/android/lowmemorykiller.c`

</details>

#### `6d4b3f28d` docs: fixes taken from the Jancar AC8257 kernel (touch, dualarm, backcar, LMK, KEY_JERRY)

16/12/2026 12:30 · build r77 (vert) · 3 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/AUTOCHIPS.md`
- `M` `docs/STATUS.md`
- `M` `docs/TOUCH.md`

</details>

#### `9d47dc263` docs: status, Jancar AC8257 fixes built in r77

16/12/2026 12:39 · compilé dans r78 · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/STATUS.md`

</details>

#### `fa4bb29c1` docs: what the AC8227L kernel still lacks after the Jancar AC8257 fixes

16/12/2026 13:58 · compilé dans r78 · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/MISSING.md`

</details>

#### `c211e18b4` docs: MISSING wording

16/12/2026 13:58 · compilé dans r78 · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/MISSING.md`

</details>

#### `2de638eef` docs: LK, the patched LK made by tools/lkpatch [skip ci]

16/12/2026 17:07 · documentation, pas de build · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/LK.md`

</details>

#### `3da995cfb` lcm: MetaZone MIPI DSI panel driver (stock nt35532_fhd_dsi_vdo_truly)

16/12/2026 19:37 · build r78 (vert) · 15 fichier(s)

```text
The stock AC8227L kernels build two panel drivers, nt35532_fhd_dsi_vdo_truly
then cpt_1024_lvds, and the LK picks one with lcm_index= (0 on MIPI boards
such as JAC_8229C2 with a portrait 720x1280 panel, 1 on the 1024x600 LVDS
JCAC10003). With only cpt_1024_lvds built, a MIPI panel got LVDS timings
and showed nothing usable.

Rebuild the MIPI driver from the stock debug information: DSI timings,
lane count and clock from the MetaZone panel record, init table from the
MetaZone binary items 0x100A5.., suspend / resume sequence with VMCH and
the panel GPIOs shared with cpt_1024_lvds. The table parser checks its
bounds (the stock one does not). Without lcm_index=, fall back to
cpt_1024_lvds instead of driver 0.

Boot menu: on a portrait framebuffer, draw the menu turned 90 degrees
clockwise (as the stock logo) and centred, with touch X inverted as in the
stock pointercal files.
```

<details><summary>Fichiers</summary>

- `M` `README.md`
- `M` `arch/arm/configs/ac8227l_defconfig`
- `M` `docs/KERNEL.md`
- `M` `docs/MISSING.md`
- `M` `docs/STOCK.md`
- `M` `drivers/misc/mediatek/lcm/cpt_1024_lvds/cpt_1024_lvds.c`
- `M` `drivers/misc/mediatek/lcm/cpt_1024_lvds/cpt_1024_lvds.h`
- `M` `drivers/misc/mediatek/lcm/mt65xx_lcm_list.c`
- `M` `drivers/misc/mediatek/lcm/mt65xx_lcm_list.h`
- `A` `drivers/misc/mediatek/lcm/nt35532_fhd_dsi_vdo_truly/Makefile`
- `A` `drivers/misc/mediatek/lcm/nt35532_fhd_dsi_vdo_truly/nt35532_fhd_dsi_vdo_truly.c`
- `M` `drivers/misc/mediatek/mt8127_stubs.c`
- `M` `drivers/misc/mediatek/video/mt8127/videox/disp_hal.c`
- `M` `tools/ac8227l/bootmenu/README.md`
- `M` `tools/ac8227l/bootmenu/bootmenu.c`

</details>

#### `f73ced086` docs: r78 tried on a JAC_8229C2 (MIPI screen OK), PQ param size vs stock [skip ci]

16/12/2026 22:54 · documentation, pas de build · 4 fichier(s)

```text
- STATUS: trials on the JAC_8229C2 board (V1.1.80R6, MIPI 720x1280): the
  old kernel gave an unusable screen (LVDS settings), r78 with the unit's
  own V1.1.80R6 ramdisk boots with the screen OK; ramdisk must match the
  firmware of the unit.
- MISSING: DISP_PQ_PARAM is 0x30 bytes in the stock (u4Contrast,
  u4Brightness), 0x28 here, so the PQ ioctls of /vendor/bin/pq and of the
  Jancar picture settings are refused (deeper blacks); DDP_GAMMA_SUPPORT.
- HISTORY: builds r71 to r78.
```

<details><summary>Fichiers</summary>

- `M` `README.md`
- `M` `docs/HISTORY.md`
- `M` `docs/MISSING.md`
- `M` `docs/STATUS.md`

</details>

### 17/12/2026

#### `ffe5830b2` AC8227L: build WMT, Gen2 Wi-Fi, Bluetooth, GPS and MT6627 FM into the kernel

17/12/2026 08:14 · build r79 (vert) · 308 fichier(s)

```text
Adapt MediaTek O1 drivers to MT8127 and initialize clients once from wmt_loader. Keep the vendor firmware, reject duplicate modules and check the six driver entry points in System.map. Hardware testing pending.

Agent: OpenAI Codex
```

<details><summary>Fichiers (308, par dossier)</summary>

- `.github` : 1
- `README.md` : 1
- `arch` : 1
- `docs` : 1
- `drivers` : 303
- `kernel` : 1

</details>

#### `ae7eda383` AC8227L: select the stock 21R7 or 80R6 root in one boot menu image

17/12/2026 08:38 · build r80 (vert) · 7 fichier(s)

```text
Agent: OpenAI Codex
```

<details><summary>Fichiers</summary>

- `M` `.github/workflows/build.yml`
- `M` `tools/ac8227l/bootmenu/bootmenu.c`
- `M` `tools/ac8227l/bootmenu/build.sh`
- `A` `tools/ac8227l/bootmenu/profiles.h`
- `M` `tools/ac8227l/bootmenu/ramdisk_bootmenu.py`
- `A` `tools/ac8227l/bootmenu/test_profiles.c`
- `A` `tools/ac8227l/bootmenu/test_profiles.py`

</details>

#### `055fa4d73` docs: document r80 ramdisk selection, QEMU checks and recovery scope [skip ci]

17/12/2026 08:43 · documentation, pas de build · 8 fichier(s)

```text
Agent: OpenAI Codex
```

<details><summary>Fichiers</summary>

- `M` `README.md`
- `M` `docs/BUILD.md`
- `M` `docs/CONNECTIVITY.md`
- `M` `docs/HISTORY.md`
- `M` `docs/STATUS.md`
- `M` `docs/STOCK.md`
- `M` `tools/ac8227l/bootmenu/README.md`
- `M` `tools/ac8227l/stock/README.md`

</details>

#### `ab08b121d` AC8227L: render native full-screen boot menus at 1280x800 and 1280x720

17/12/2026 13:13 · build r81 (vert) · 7 fichier(s)

```text
Agent: OpenAI Codex
```

<details><summary>Fichiers</summary>

- `M` `.github/workflows/build.yml`
- `M` `tools/ac8227l/bootmenu/.gitignore`
- `M` `tools/ac8227l/bootmenu/README.md`
- `M` `tools/ac8227l/bootmenu/bootmenu.c`
- `M` `tools/ac8227l/bootmenu/build.sh`
- `M` `tools/ac8227l/bootmenu/gen_ui.py`
- `A` `tools/ac8227l/bootmenu/test_display.c`

</details>

#### `bb2fd19ef` docs: record r81 native boot menu checks and image hash [skip ci]

17/12/2026 13:21 · documentation, pas de build · 2 fichier(s)

```text
Agent: OpenAI Codex
```

<details><summary>Fichiers</summary>

- `M` `docs/HISTORY.md`
- `M` `docs/STATUS.md`

</details>

### 19/12/2026

#### `804b6be2d` docs: link kernel builds to their current source revisions [skip ci]

19/12/2026 19:42 · documentation, pas de build · 2 fichier(s)

```text
Agent: OpenAI Codex
```

<details><summary>Fichiers</summary>

- `M` `docs/HISTORY.md`
- `M` `docs/STATUS.md`

</details>

### 22/12/2026

#### `3b84130b9` docs: LK.md, who shows the boot logo, LK of the AC8257 (UJC201) [skip ci]

22/12/2026 01:06 · documentation, pas de build · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/LK.md`

</details>

#### `43fde88ba` docs: LK.md, secure boot state seen on a UJC201 [skip ci]

22/12/2026 01:11 · documentation, pas de build · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/LK.md`

</details>

#### `66027d4be` docs: UJC201 preloader and lk2 [skip ci]

22/12/2026 01:27 · documentation, pas de build · 1 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/LK.md`

</details>

#### `bb4cf3730` Input: GT928: log a failed request_irq()

22/12/2026 08:46 · build r84 (vert) · 1 fichier(s)

```text
request_irq() returns 0 or a negative error: 'ret > 0' was never true and a failure stayed silent.

Same fix as in https://github.com/ItzHoffe/android_kernel_autochips_ac8257_4.9
```

<details><summary>Fichiers</summary>

- `M` `drivers/input/touchscreen/mediatek/GT928/gt9xx_driver.c`

</details>

#### `0019286d3` touch: focaltech: no overflow of the debug proc write

22/12/2026 12:31 · compilé dans r89 · 1 fichier(s)

```text
PROC_HW_RESET copied up to 511 bytes of the user into a 25-byte stack buffer, and /proc/ftxxxx-debug was 0777: any app could crash the kernel once a FocalTech panel was found. Compare in place, mode 0660.
```

<details><summary>Fichiers</summary>

- `M` `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_ex_fun.c`

</details>

#### `cf52f8785` usb: CarPlay helper and iAP2 gadget: locking and unplug fixes

22/12/2026 12:31 · compilé dans r89 · 3 fichier(s)

```text
carplay: the mutex is ready before the first USB event, a reference is held on the iPhone's usb_device, allocations are checked, and the OTG timer (softirq, musb->lock held) no longer takes the mutex: carplayLinkLost() clears the state and lets the work do the rest.

f_iap2: read() looks at "online" before rx_req, which unbind frees; write() stops when no request comes back within 1 s instead of looping and returning -EIO in the end anyway.
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/usb20/mt8127/carplay.c`
- `M` `drivers/misc/mediatek/usb20/musb_core.c`
- `M` `drivers/usb/gadget/function/f_iap2.c`

</details>

#### `bcacc34b5` gpios, memblock, bring-up traces: small cleanups

22/12/2026 12:31 · compilé dans r89 · 5 fichier(s)

```text
gpios: pins missing from the DT are skipped at boot too (no gpiolib WARNING), references of the DT node are dropped.
memblock: the debugfs files 4k, 4m, 32m, 4kk and release are gone, each read of the first four leaked its pages.
Mali, MFG, SMI init: the 20 ms pauses of the r54 bring-up are gone, their hang was the third Mali PP core (r56).
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/jancar/gpios/gpios.c`
- `M` `drivers/misc/mediatek/gpu/gpu_mali/mali_utgard/mali/mali_r8p0-00dev0/linux/mali_kernel_linux.c`
- `M` `drivers/misc/mediatek/gpu/gpu_mali/mali_utgard/mali/mali_r8p0-00dev0/platform/mt8127/platform_pmm.c`
- `M` `drivers/misc/mediatek/smi/variant/smi_variant.c`
- `M` `mm/memblock.c`

</details>

#### `ba26dbcc8` docs, ci: the ARM2 handover is built in; Node 24 actions; gen_ui without getdata()

22/12/2026 12:31 · build r89 (vert) · 8 fichier(s)

<details><summary>Fichiers</summary>

- `M` `.github/workflows/build.yml`
- `M` `docs/AUTOCHIPS.md`
- `M` `docs/HISTORY.md`
- `M` `docs/KERNEL.md`
- `M` `docs/MISSING.md`
- `M` `docs/STATUS.md`
- `M` `tools/ac8227l/bootmenu/bootmenu.c`
- `M` `tools/ac8227l/bootmenu/gen_ui.py`

</details>

#### `a501930e3` thermal, camera, cmdq debug: small bounds

22/12/2026 22:29 · compilé dans r91 · 3 fichier(s)

```text
- mtk_ts_wmt: writes to the pid and wfd files limited to the buffer, trip count and cooler names checked, a zero
  denominator is refused.
- camera_isp: callback index '>=', register table allocation checked, mmap length unsigned, the buffer count of the
  shared table is read once and bounded by the table size.
- ddp_cmdq_debug: the rotator dump writes 34 values.
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/cameraisp/src/mt8127/camera_isp.c`
- `M` `drivers/misc/mediatek/thermal/mt8127/mtk_ts_wmt.c`
- `M` `drivers/misc/mediatek/video/mt8127/dispsys/ddp_cmdq_debug.c`

</details>

#### `2a72c6135` dispsys: no mmap on mtk_disp

22/12/2026 22:29 · compilé dans r91 · 1 fichier(s)

```text
The handler mapped any physical page and any length asked by user space. No program of the stock vendor (V1.1.21R7) maps
this node: hwcomposer, pq and atci_service use the ioctls only. LOCK_RESOURCE and UNLOCK_RESOURCE accept 0 to 31.
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/video/mt8127/dispsys/ddp_drv.c`

</details>

#### `de0fadaac` cmdq: check what user space submits

22/12/2026 22:29 · compilé dans r91 · 3 fichier(s)

```text
- command size: 16 bytes to the largest DMA buffer, multiple of 8;
- the debug scenario is for the kernel only;
- mutex ids are checked and only the file that locked a mutex can unlock it;
- status, debug level and timeout files go through seq_file or simple_read_from_buffer();
- a task that failed leaves its thread before it is freed; one unlock too many removed after a late completion;
- secure contexts are freed with their last reference.
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/video/mt8127/dispsys/ddp_cmdq.c`
- `M` `drivers/misc/mediatek/video/mt8127/dispsys/ddp_cmdq_sec.c`
- `M` `drivers/misc/mediatek/video/mt8127/dispsys/ddp_cmdq_test.c`

</details>

#### `9c72e0a0d` wlan gen2: lengths of the private commands and of received elements

22/12/2026 22:29 · compilé dans r91 · 18 fichier(s)

```text
- GET_STRING is limited to the size announced in the private table (512), the NDIS commands to their buffer, the WAPI key
  command needs a full key, the scan and TSPEC dumps count what is left;
- keyStructBuf had 320 bytes for a 560-byte key structure and was cleared as 1024 bytes from gl_cfg80211.c: 1024 on both
  sides now;
- Wi-Fi Direct key command: the whole structure and the announced key have to be there;
- ADDTS: the user priority is 0 to 7;
- received frames: the length of an element is checked before its fields are read (country, HT, BSS load, channel switch,
  TSPEC, challenge text, measurement requests, neighbor report, BSS transition request, QoS map, SA Query, TDLS setup,
  DHCP options), the block ack and traffic stream tables are indexed with a checked TID, and the copies of the
  association answer and of the hotspot beacon stop at the end of their buffers;
- measurement requests: one entry per triggered TSM, no nesting in beacon table mode;
- 802.11w: a management frame that is refused is dropped, without a chip reset, its category is read from the frame, and
  an SA Query ends with the connection.
```

<details><summary>Fichiers</summary>

- `M` `drivers/misc/mediatek/connectivity/combo/wlan/core/gen2/common/wlan_bow.c`
- `M` `drivers/misc/mediatek/connectivity/combo/wlan/core/gen2/common/wlan_oid.c`
- `M` `drivers/misc/mediatek/connectivity/combo/wlan/core/gen2/mgmt/ais_fsm.c`
- `M` `drivers/misc/mediatek/connectivity/combo/wlan/core/gen2/mgmt/assoc.c`
- `M` `drivers/misc/mediatek/connectivity/combo/wlan/core/gen2/mgmt/auth.c`
- `M` `drivers/misc/mediatek/connectivity/combo/wlan/core/gen2/mgmt/p2p_func.c`
- `M` `drivers/misc/mediatek/connectivity/combo/wlan/core/gen2/mgmt/qosmap.c`
- `M` `drivers/misc/mediatek/connectivity/combo/wlan/core/gen2/mgmt/rlm.c`
- `M` `drivers/misc/mediatek/connectivity/combo/wlan/core/gen2/mgmt/rsn.c`
- `M` `drivers/misc/mediatek/connectivity/combo/wlan/core/gen2/mgmt/scan.c`
- `M` `drivers/misc/mediatek/connectivity/combo/wlan/core/gen2/mgmt/tdls.c`
- `M` `drivers/misc/mediatek/connectivity/combo/wlan/core/gen2/mgmt/wmm.c`
- `M` `drivers/misc/mediatek/connectivity/combo/wlan/core/gen2/mgmt/wnm.c`
- `M` `drivers/misc/mediatek/connectivity/combo/wlan/core/gen2/nic/nic_rx.c`
- `M` `drivers/misc/mediatek/connectivity/combo/wlan/core/gen2/nic/que_mgt.c`
- `M` `drivers/misc/mediatek/connectivity/combo/wlan/core/gen2/os/linux/gl_p2p.c`
- `M` `drivers/misc/mediatek/connectivity/combo/wlan/core/gen2/os/linux/gl_wext.c`
- `M` `drivers/misc/mediatek/connectivity/combo/wlan/core/gen2/os/linux/gl_wext_priv.c`

</details>

#### `1b77f5e99` usb host: bounds in the camera, sound and HID descriptor parsers

22/12/2026 22:29 · compilé dans r91 · 21 fichier(s)

```text
Backports, in the form of the 3.18 / 4.4 stable trees:
- uvcvideo: CVE-2024-53104 (ecf2b43018da), 782b6a718651, 47bb117911b0, 68035c80e129, c6ef3a7fa97e, 9dd0627d8d62;
- usb-audio: CVE-2024-53197 (b909df18ce2a, f7d306b47a24), CVE-2024-53150 (a3dd4d63eeb4), CVE-2018-19824 (5f8cf7125826),
  CVE-2019-15927 (f4351a199cc1), CVE-2019-15117 (daac07156b33), CVE-2019-15118 (19bce474c45b), 0125de38122f,
  0718a78f6a9f; descriptor lengths checked in the mixer, stream, format and endpoint code;
- HID: CVE-2024-50302 (177f25d1292c), CVE-2020-0465 (35556bed836f, 4f3882177240), 8ec321e96e05, b12fece4c648, ec61b4191858,
  a6b87bfc2ab5, 6be388f4a35d; hidraw frees the reports that nobody has read when it is closed (a5623a203cff);
- usbcore: CVE-2025-39760 (cf16f408364e), CVE-2018-20169 (704620afc70c, exported prototype kept), 81cf4a45360f.
```

<details><summary>Fichiers</summary>

- `M` `drivers/hid/hid-core.c`
- `M` `drivers/hid/hid-input.c`
- `M` `drivers/hid/hid-multitouch.c`
- `M` `drivers/hid/hidraw.c`
- `M` `drivers/hid/usbhid/hid-core.c`
- `M` `drivers/media/usb/uvc/uvc_ctrl.c`
- `M` `drivers/media/usb/uvc/uvc_driver.c`
- `M` `drivers/media/usb/uvc/uvc_status.c`
- `M` `drivers/media/usb/uvc/uvc_video.c`
- `M` `drivers/usb/core/config.c`
- `M` `drivers/usb/core/usb.c`
- `M` `include/linux/hid.h`
- `M` `include/linux/usb.h`
- `M` `sound/usb/card.c`
- `M` `sound/usb/clock.c`
- `M` `sound/usb/endpoint.c`
- `M` `sound/usb/format.c`
- `M` `sound/usb/midi.c`
- `M` `sound/usb/mixer.c`
- `M` `sound/usb/quirks.c`
- `M` `sound/usb/stream.c`

</details>

#### `e958d3399` ALSA: pcm: free the channel map with the stream

22/12/2026 22:29 · compilé dans r91 · 1 fichier(s)

```text
Backport of a8ff48cb7083. When a sound card is freed before it is registered (a USB card whose probe fails), its channel
map control was freed after the PCM and wrote into it. Seen with SLUB debugging and an emulated USB sound card.
```

<details><summary>Fichiers</summary>

- `M` `sound/core/pcm.c`

</details>

#### `18f938718` usb gadget: control requests bounded by the ep0 buffer

22/12/2026 22:29 · compilé dans r91 · 6 fichier(s)

```text
- CVE-2021-39685 (153a2d7e3350, f08adf5add9a): IN requests are cut to 1024 bytes, longer OUT requests are stalled, in
  composite.c and android.c; the ep0 buffer is cleared at allocation (86ebbc11bb3f);
- CVE-2022-25258 (75e5b4849b81), CVE-2022-25375 (38ea1eac7d88, 65f3324f4b6f), aaaba1c86d04 (static lock);
- f_ncm: lengths and offsets of a received NTB checked against the received size (2b74b0a04d3e); the receive list lock is
  initialised;
- f_accessory: a HID report bigger than the ep0 buffer is dropped, and the completions check under the lock that the
  HID device is still registered.
```

<details><summary>Fichiers</summary>

- `M` `drivers/usb/gadget/android.c`
- `M` `drivers/usb/gadget/composite.c`
- `M` `drivers/usb/gadget/function/f_accessory.c`
- `M` `drivers/usb/gadget/function/f_ncm.c`
- `M` `drivers/usb/gadget/function/rndis.c`
- `M` `drivers/usb/gadget/function/u_ether.c`

</details>

#### `e8af1bd7b` tcp: no queue growth by fragmentation

22/12/2026 22:29 · compilé dans r91 · 1 fichier(s)

```text
CVE-2019-11478 (f070ef2ac667, b617158dc096, b6653b3629e5), in the 4.4 stable form. Segments not sent yet are exempt, as in
mainline, so that a smaller SO_SNDBUF cannot stall a connection. No SNMP counter: struct linux_mib keeps its layout.
```

<details><summary>Fichiers</summary>

- `M` `net/ipv4/tcp_output.c`

</details>

#### `873e7bf1e` net: dst: the socket drops its route before releasing it

22/12/2026 22:29 · compilé dans r91 · 5 fichier(s)

```text
CVE-2024-36971 (92f1655aa2b2) without the change of the dst_ops prototype: the method only answers that the route has to
go, dst_negative_advice() then replaces it and releases the reference.
```

<details><summary>Fichiers</summary>

- `M` `include/net/sock.h`
- `M` `net/decnet/dn_route.c`
- `M` `net/ipv4/route.c`
- `M` `net/ipv6/route.c`
- `M` `net/xfrm/xfrm_policy.c`

</details>

#### `1d3243062` af_unix: MSG_PEEK and connect() against the garbage collector

22/12/2026 22:29 · compilé dans r91 · 3 fichier(s)

```text
CVE-2021-0920 (cbcf01128d0a) and CVE-2024-26923 (47d8ac011fe1).
```

<details><summary>Fichiers</summary>

- `M` `include/net/af_unix.h`
- `M` `net/unix/af_unix.c`
- `M` `net/unix/garbage.c`

</details>

#### `725029e19` posix-cpu-timers, hw_breakpoint: races and error path

22/12/2026 22:29 · compilé dans r91 · 2 fichier(s)

```text
- CVE-2025-38352 (f90fff1e152d): no timer expiry for a task that is already past exit_notify();
- CVE-2018-1000199 (f67b15037a7a): a refused change leaves the breakpoint disabled (file identical to 3.18.140).
```

<details><summary>Fichiers</summary>

- `M` `kernel/events/hw_breakpoint.c`
- `M` `kernel/time/posix-cpu-timers.c`

</details>

#### `a3a2fbe58` epoll: hold a reference on the files of the check list

22/12/2026 22:29 · compilé dans r91 · 1 fichier(s)

```text
CVE-2020-0466 (a9ed4a6560b8) with its follow-ups, CVE-2021-1048 (77f4689de17c, 52c479697c9b); the name of the wakeup source
comes from a dentry snapshot (3701cb59d892).
```

<details><summary>Fichiers</summary>

- `M` `fs/eventpoll.c`

</details>

#### `e50a8f134` binder: thread, buffer and reference lifetimes

22/12/2026 22:29 · compilé dans r91 · 2 fichier(s)

```text
- CVE-2019-2215 (f5cb779ba163) and CVE-2020-0030 (5eeb2ca02a2f): pollers leave the thread's queue when it exits;
- CVE-2020-0423 (f3277cbfba76): work items are dequeued and typed under one lock;
- CVE-2022-20421 (a0e44c64b606): a new reference that failed is cleaned up;
- CVE-2019-2213 (a370003cc301), CVE-2019-2025 (7bada55ab506), CVE-2019-1999 (5cec2d2e5839, f867c771f988),
  CVE-2018-9465 (7f3dc0088b98), CVE-2018-20510 (8ca86f1639ec);
- f88982679f54, 1909a671dbc3, 3091c21d3e93, cfd0d84ba28c, da1b9564e85b;
- a file passed to a receiver that has just exited is released.
```

<details><summary>Fichiers</summary>

- `M` `drivers/staging/android/binder.c`
- `M` `drivers/staging/android/binder_alloc.c`

</details>

#### `80af57833` docs: audit of 22/12/2026, what was fixed and what stays open

22/12/2026 22:30 · build r91 (vert) · 2 fichier(s)

<details><summary>Fichiers</summary>

- `M` `docs/AUDIT.md`
- `M` `docs/STATUS.md`

</details>

