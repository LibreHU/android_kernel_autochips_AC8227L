# État du noyau `main`

Ce tableau suit la compilation du noyau. Les essais recovery sur une unité JCAC10003
concernent des images dérivées de `f2dc55da1` avec des correctifs locaux.

| Étape | État |
|---|---|
| Configuration (`ac8227l_defconfig`) | OK |
| Compilation de tous les objets | OK depuis `226f727` |
| Édition de liens de `vmlinux` | OK depuis `34a6567` (CI r8, 06/12/2026) |
| `zImage-dtb` | OK : 5 878 678 octets, DTB ajouté `ac8227l_dtbo` ; `Linux version 3.18.79-g34a65672 (dokt@librehu) (gcc version 4.9.x 20150123 (prerelease))` |
| Images boot / recovery de test | `9478c2e` : `boot_ac8227l.img`, `recovery_test_ac8227l.img`, `recovery_ac8227l.img` (ramdisks stock, [BUILD.md](BUILD.md)) |
| Boot menu | à faire ([PORTING.md](PORTING.md)) |
| Pilotes Autochips (`drivers/misc/autochips/`, 11 pilotes) | compilés (07/12/2026, CI verte `r27-03c9783c2`, `zImage-dtb` 6 004 103 octets), pas essayés ([AUTOCHIPS.md](AUTOCHIPS.md)) |
| Suite Autochips (07/12/2026) : libération des réserves (`free_memblock_runtime`), messages ARM2 → `mtkfb`, SD en veille rapide, TDA7729 | compilés, pas essayés ([AUTOCHIPS.md](AUTOCHIPS.md)) |
| Caméra de recul TP9950 / TP9951 (`tp9950_yuv`, `MTK_IMGSENSOR`) | compilée sans avertissement (CI build 10, `25dd8ac`), pas essayée sur une unité ([CAMERA.md](CAMERA.md)) |
| Démarrage sur une unité | recovery de diagnostic validé avec une image dérivée de `f2dc55da1` ; `main` actuel reste à essayer |

## Essais recovery sur JCAC10003

Sur l'unité testée, LK a chargé les images ci-dessous depuis la partition RECOVERY.
Les images de banc utilisent un noyau ARM32 dérivé de `f2dc55da1`, un DTB AC8227L
avec les adaptations de banc, et l'en-tête MediaTek. La base, les correctifs locaux
et le ramdisk comptent ensemble dans le résultat.

| Image de banc | Résultat |
|---|---|
| v8, ramdisk recovery stock | Les gardes DVFS et framebuffer ont été observées. PID 1 a demandé un redémarrage `RESTART2` vers une cible vide à environ 34 s. LK a ensuite chargé BOOTIMG. L'action d'init à l'origine de la demande reste inconnue. |
| v9, ramdisk de diagnostic H7 | Même noyau, DTB et ligne de commande que v8. Console USB CDC ACM opérationnelle, avec le même identifiant de démarrage à 377 et 437 s. L'UART montre le noyau en activité jusqu'à 581 s sans redémarrage observé. |
| TWRP 3.7.0_9-0, essai sans framebuffer | TWRP a commencé à démarrer, puis PID 1 a demandé un redémarrage vers `bootloader` à environ 27 s. ADB n'a pas été observé pendant le démarrage TWRP. L'affichage et le tactile restent à valider. |

SHA-256 de l'image RECOVERY v9, sur 16 Mio :
`8581f408a56dcda9ebc7726a84ca1c4f5ed5a06217d7310fafa58742b91b76fc`.

Le démarrage via BOOTIMG avec le noyau du projet et le menu Android / TWRP / Fastboot
restent à valider. La garde framebuffer du banc laisse l'affichage sous le contrôle
du firmware et ne valide pas le pilote d'écran.

## Avant un premier essai
- **Écran et montage** (ajoutés le 06/12/2026, pas essayés) : pilote d'écran `cpt_1024_lvds` reconstruit du stock
  (réglages par défaut 1024 × 600 ; écran 1024 × 600 confirmé sur une unité JCAC10003 le 07/12/2026), nœuds DT `fstab` / `odm` (sans eux
  l'ODMDTBO ne s'applique pas et Android ne monte pas `/system`), `clk_ignore_unused` dans la ligne de commande des
  images. Le pilote `metazone` est compilé depuis le 07/12/2026 : l'écran prend les réglages de l'unité (taille,
  VESA / JEIDA) s'il la lit bien, sinon les réglages par défaut.
  Détail : [MISSING.md](MISSING.md), section « Affichage et démarrage ».
- **Signature des images** : les boot.img / recovery.img stock finissent par 256 octets de signature (vérification
  du LK MediaTek : chaînes `verified boot`, états green / yellow / orange / red). Nos images ne l'ont pas : un LK
  verrouillé les refusera probablement. Vérifier d'abord l'état du LK (`fastboot getvar unlocked`, ou l'état
  `orange` affiché au démarrage). La configuration de démarrage sécurisé est lue dans `SECRO`.
- **Version** : `3.18.79-g34a65672` ; les modules stock de connectivité attendent `3.18.79+` (vermagic) : régler
  `LOCALVERSION` avant de les charger.
- **Mémoire réservée** (07/12/2026) : carte du firmware JCAC10003 V1.1.80R6. Le preloader stock lit ces nœuds par
  leur nom dans le DT du boot.img pour charger l'ARM2 et s'arrête s'il en manque un. Avant un essai, comparer
  `adb shell ls /proc/device-tree/reserved-memory` de l'unité avec `mt8127.dts` : autre carte (autre modèle ou
  autre version) = ne pas démarrer ce noyau ([AUTOCHIPS.md](AUTOCHIPS.md)).
- **Device tree** : le DTB ajouté est le `ac8227l_dtbo.dts` d'Iscle (blocs `mediatek,mt8127-*`), pas le DT stock
  (`mediatek,ac8227l-*`) ; le LK lui applique la surcouche ODMDTBO stock, dont les symboles (`i2c0`, `lcm`, `mmc0`…)
  doivent exister.

## Correctifs de Reo fusionnés (PR #1 à #13, 07/12/2026)
Compilés ensemble avec `ac8227l_defconfig` et GCC 4.9 de la CI, sans avertissement dans les fichiers touchés ; pas
essayés sur une unité, sauf la garde IDDIG et le nœud `adau1701` (banc de Reo, voir la PR #13).
- MT6323 : l'IRQ reste dans l'état privé du pilote (#3). SMI : garde si la variante n'a pas été trouvée (#4),
  compteur runtime PM équilibré en cas d'échec (#8). UART : `dump_uart_reg` lit le vrai tableau `mtk_uarts` (#5).
- Thermique : erreurs de lecture remontées (#9), échec d'enregistrement d'une zone nettoyé (#10). `rq_stats` :
  plus de lecture d'une politique cpufreq non initialisée ni de division par zéro sans cpufreq (#11).
- USB : si l'état pinctrl `iddig_irq_init` manque (l'ODMDTBO stock V1.1.80R6 ne garde que les 3 états VBUS de
  `usb0`), l'IRQ IDDIG n'est pas demandée au lieu d'un oops dans `pinctrl_select_state()` (#13). Suite (`1e8738b`) :
  sans poignée pinctrl ou sans l'état voulu, VBUS est laissé tel quel ; sans IRQ IDDIG demandée, les bascules
  hôte / périphérique ne touchent plus à l'IRQ (fini `enable_irq(0)`). Mêmes règles que le pilote USB de l'AC8257.
- DT : nœud `adau1701` (libellé visé par l'ODMDTBO d'une autre version du firmware stock ; absent de celle de la
  V1.1.80R6), aucun pilote ne s'y attache (#13).
- Divers : `aesbs-core.S` gardé entre deux builds (#1), en-tête videocodec (#6), modes de fichiers (#12),
  `depmod.sh` avertit si depmod manque (#2, ramené à un avertissement comme l'amont `914b087`).
- PR #7 fermée : même correctif déjà dans `main` (`25dd8ac`).

## Options coupées dans `ac8227l_defconfig` (le stock les a)
| Option | Raison | À faire |
|---|---|---|
| `MTK_GPU_SUPPORT` (Mali-450) | en-têtes GED / Mali MT8127 absents (`mt_gpufreq.h`, `platform_pmm.h`) | colle Mali Utgard MT8127 |
| `MTK_VIDEOCODEC_DRIVER` | en-tête corrigé (PR #6, plus de `stdio.h`) ; pilote pas encore essayé | réactiver et compiler |
| `MTK_USBFSH` | `musbfsh_core.h` absent | USB 1.1 (port 2) |
| `MTK_CONN_MD`, `MTK_CONN_LTE_IDC_SUPPORT` | pas de modem sur un autoradio (le stock les a aussi coupés) | rien |

## Remplacés par des stubs faibles (`drivers/misc/mediatek/mt8127_stubs.c`)
`Enable_BATDRV_LOG`, `mt_get_charger_type` (hôte USB standard), `get_dynamic_period` (période SPM par défaut),
`vdec_power_on_off` (faux), `mt_irq_dump_status`, `MetaZone_Read` (remplacé depuis le 07/12/2026 par le vrai
pilote `metazone`). Un vrai pilote les remplace dès qu'il est compilé.

## Manque encore (par rapport au stock)
Parties stock des pilotes Autochips absentes de l'AC8257 (chemin de recul côté Linux d'`avin`, morceaux de `tvd`,
`wch`, `di`, zone réservée de la metazone), TVE, chemin LVDS, libération des réserves après le recul, CMDQ
([AUTOCHIPS.md](AUTOCHIPS.md)), Jancar (`ir_tv`, `mfi_encrypt`, keymap `rc-jancar` ; `gpios` fait), télécommande
IR (`RC_CORE`, `IR_GPIO_CIR`, décodeurs : le stock les active, nœud `gpio-ir-receiver` de l'ODMDTBO), `MTK_BTCVSD`
(son Bluetooth CVSD), `USB_NET_RNDIS_HOST`, connectivité hors arbre. Le device tree a été comparé au DT d'une
unité stock en marche (07/12/2026) : voir [AUTOCHIPS.md](AUTOCHIPS.md#device-tree). Tableau complet, fichier par fichier : [MISSING.md](MISSING.md) ; détail : [STOCK.md](STOCK.md) ; plan :
[PORTING.md](PORTING.md).
