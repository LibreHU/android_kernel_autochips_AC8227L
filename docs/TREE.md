# Assemblage de l'arbre `main`

| Partie | Origine | Remarques |
|---|---|---|
| Cœur, cadre MediaTek ALPS O1 | [obraxys/kernel_3.18.79](https://github.com/obraxys/kernel_3.18.79), commit `c1cd3e25b` (« aosp_8.1 », 09/09/2018), second parent du commit de bascule `246ea11` | ALPS O1 3.18.79 pour le MT6580 (Cortex-A7 32 bits comme le MT8127). Les Makefile MediaTek communs connaissent déjà `ARCH_MT8127`. |
| Plateforme MT8127 (378 fichiers) | [Iscle/android_kernel_autochips_ac8227l](https://github.com/Iscle/android_kernel_autochips_ac8227l), `9581a83..947d777` | `drivers/misc/mediatek/*/mt8127`, son `sound/soc/mediatek/mt8127`, horloges, pinctrl, scpsys, PMIC MT6323, MMC, clavier, `mt8127.dts`, `ac8227l_dtbo.dts`, `8227L_demo.dts`. Aucun de ces fichiers n'existe chez obraxys. |
| Fichiers partagés modifiés par Iscle | 9 fichiers | Gardés : `drivers/mfd/Kconfig` / `Makefile` (MT6323), `emi_mbw/mt_emi_bm.c` (cas MT8127). Les autres commentaient du code d'autres SoC ou changeaient des espaces. |
| `ac8227l_defconfig` | defconfig d'Iscle = config stock (`IKCONFIG` de V1.1.80R6) avec la plateforme `mt8127` | voir les options coupées dans [STATUS.md](STATUS.md) |
| Panneau provisoire | `cpt_clap070wp03xg_lvds` (1280 × 800 LVDS) de l'arbre MediaTek 3.18 d'Iscle | pour que l'affichage compile ; le stock utilise `CPT_1024_LVDS` (1024 × 600) |

## Corrections de compilation (commits sur `main`)
| Commit | Correction |
|---|---|
| `746ec01` | lien `arch/arm/boot/dts/include/dt-bindings` (absent chez obraxys) ; `struct mt6323_chip` dans `include/linux/mfd/mt6323/core.h` ; `WD_SW_RESET_*` pour `wd_api.h` MT8127 ; `upper_32_bits()` dans `i2c-mtk.c` ; `bl_state` sous `CONFIG_LOG_JANK` (mtkfb) ; hotplug `hps` retiré pour MT8127 ; options sans source MT8127 coupées (USBFSH, CONN_MD, LTE_IDC, GPU, IMGSENSOR, VIDEOCODEC) |
| `226f727` | `clkdbg_mt8127.o` / `clkchk_mt8127.o` retirés (aucun arbre public ne les a) ; `multiple_dtbo.py` en binaire (Python 3) ; `EMI_BASE_ADDR` faible dans `emi_bwl` (défini aussi par `emi_mpu`) |
| `c8c3846` | édition de liens : `lcm_mdelay()` par `mdelay()` (`__bad_udelay`) ; `msdc_get_info()` sauté avec le schéma GPT ; `lcd_mipi_reg_write()` (déclaré, jamais écrit) retiré de mtkfb ; `drivers/misc/mediatek/mt8127_stubs.c` : remplaçants faibles pour batterie / chargeur, décodeur vidéo, GIC MediaTek |

Méthode : commits sans arbre de travail (index temporaire, `commit-tree`), CI après chaque lot, `-k` pour voir toutes
les erreurs d'un coup.

## Regardés, pas gardés comme base
| Arbre | Noyau | Raison |
|---|---|---|
| amazon-oss/android_kernel_amazon_mt8127 | 3.10.96 | BSP MT8127 le plus complet, mais sans device tree : les pilotes Autochips (device tree) ne s'y adaptent pas. Branche `mt8127-3.10.96`. |
| Iscle/android_kernel_autochips_ac8227l | 3.18.119 | sa plateforme MT8127 est reprise ; son cœur est un arbre MT6735 / MT6755 (Huawei), pas O1 ; dernier commit de l'auteur : « still not building ». |
| Goshin/android_kernel_mediatek | 3.18.19 | arbre générique, defconfig MT8127 d'essai seulement, GPU Midgard. |
