# État du noyau `main`

Rien n'est testé sur une unité. Ce tableau suit la compilation.

| Étape | État |
|---|---|
| Configuration (`ac8227l_defconfig`) | OK |
| Compilation de tous les objets | OK depuis `226f727` |
| Édition de liens de `vmlinux` | corrections dans `c8c3846` (CI en cours au moment de l'écriture) |
| `zImage-dtb` | pas encore produit |
| Images boot / recovery de test | à faire ([PORTING.md](PORTING.md)) |
| Démarrage sur une unité | pas essayé |

## Options coupées dans `ac8227l_defconfig` (le stock les a)
| Option | Raison | À faire |
|---|---|---|
| `MTK_GPU_SUPPORT` (Mali-450) | en-têtes GED / Mali MT8127 absents (`mt_gpufreq.h`, `platform_pmm.h`) | colle Mali Utgard MT8127 |
| `MTK_IMGSENSOR` | `SENSOR_DRVNAME_*` / `sensor_version` absents pour MT8127 | capteur `tp9950_yuv` du stock (`CUSTOM_KERNEL_IMGSENSOR`) |
| `MTK_VIDEOCODEC_DRIVER` | `hal_types_private.h` inclut `stdio.h` | corriger l'en-tête |
| `MTK_USBFSH` | `musbfsh_core.h` absent | USB 1.1 (port 2) |
| `MTK_CONN_MD`, `MTK_CONN_LTE_IDC_SUPPORT` | pas de modem sur un autoradio (le stock les a aussi coupés) | rien |

## Remplacés par des stubs faibles (`drivers/misc/mediatek/mt8127_stubs.c`)
`Enable_BATDRV_LOG`, `mt_get_charger_type` (hôte USB standard), `get_dynamic_period` (période SPM par défaut),
`vdec_power_on_off` (faux), `mt_irq_dump_status`. Un vrai pilote les remplace dès qu'il est compilé.

## Manque encore (par rapport au stock)
Pilotes Autochips (ARM2, metazone, recul, TVD / AV-in, désentrelaceur, réduction de bruit, write channel, TVE,
chemin LVDS), Jancar (`gpios`, `ir_tv`, `mfi_encrypt`), panneau `CPT_1024_LVDS`, codec TDA7729, device tree AC8227L
(compatibles `mediatek,ac8227l-*`), connectivité hors arbre. Détail : [STOCK.md](STOCK.md), plan : [PORTING.md](PORTING.md).
