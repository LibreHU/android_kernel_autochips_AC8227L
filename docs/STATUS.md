# État du noyau `main`

Premier essai sur une unité le 09/12/2026 (voir la dernière ligne). Ce tableau suit la compilation.

| Étape | État |
|---|---|
| Configuration (`ac8227l_defconfig`) | OK |
| Compilation de tous les objets | OK depuis `226f727` |
| Édition de liens de `vmlinux` | OK depuis `34a6567` (CI r8, 06/12/2026) |
| `zImage-dtb` | OK : 5 878 678 octets, DTB ajouté `ac8227l_dtbo` ; `Linux version 3.18.79-g34a65672 (dokt@librehu) (gcc version 4.9.x 20150123 (prerelease))` |
| Images boot / recovery de test | `9478c2e` : `boot_ac8227l.img`, `recovery_test_ac8227l.img`, `recovery_ac8227l.img` (ramdisks stock V1.1.21R7 depuis le 08/12/2026, [BUILD.md](BUILD.md)) |
| Boot menu | fait côté arbre device (branche `twrp`, `tools/bootmenu/`, release `bootmenu-8227l-1` : noyau stock V1.1.21R7 + menu) ; pas encore dans les images de ce noyau |
| Pilotes Autochips (`drivers/misc/autochips/`, 11 pilotes) | compilés (07/12/2026, CI verte `r27-03c9783c2`, `zImage-dtb` 6 004 103 octets), pas essayés ([AUTOCHIPS.md](AUTOCHIPS.md)) |
| Suite Autochips (07/12/2026) : libération des réserves (`free_memblock_runtime`), messages ARM2 → `mtkfb`, SD en veille rapide, TDA7729 | compilés, pas essayés ([AUTOCHIPS.md](AUTOCHIPS.md)) |
| Caméra de recul TP9950 / TP9951 (`tp9950_yuv`, `MTK_IMGSENSOR`) | compilée sans avertissement (CI build 10, `25dd8ac`), pas essayée sur une unité ([CAMERA.md](CAMERA.md)) |
| Audit (08/12/2026) : config alignée sur Android O-MR1 et sur le stock (vermagic `3.18.79+` des modules stock), 7 bugs corrigés | CI verte `r32-c1e58b6dc` (avec `ir_tv`, `rc-jancar`, IR) : `Linux version 3.18.79+`, plus que 9 avertissements génériques ([AUDIT.md](AUDIT.md)) |
| CarPlay, partie 1 (08/12/2026) : bascule de rôle `carplay.c`, crochets MUSB, attributs MUSB + `/sys/atc2ctl` | CI verte (r34-ae74b6308), pas essayé ([CARPLAY.md](CARPLAY.md)) |
| CarPlay, partie 2 (08/12/2026) : fonctions gadget `iap2` + `ncm` (`android.c`), rôle USB forcé (`set_mode`), `/sys/class/dual_role_usb/otg` | CI verte (r35-090182a7d), pas essayé ([CARPLAY.md](CARPLAY.md)) |
| Dump de l'unité JCAC10003 V1.1.21R7 (08/12/2026) : images de test avec les ramdisks V1.1.21R7, `Module.symvers` publié | CI verte `r36-380d7f0a9` ([STOCK.md](STOCK.md)) |
| CRC des modules stock Wi-Fi / BT / GPS / FM (08/12/2026) : `BLK_DEV_BSG` et `DEBUG_BUGVERBOSE` coupés, champs Autochips de `super_block` et des structures MMC | r36 : 212 écarts sur 573 symboles ; r37-7edec276a : 1 ; **r39-721f73c60 : 0** ([AUDIT.md](AUDIT.md)). Nœud DT `consys` : nom stock `mediatek,ac8227l-consys` ajouté (seul nom que cherche `wmt_drv.ko`), CI à suivre |
| Tactile (08/12/2026) : GT928 Jancar (GT911 de l'unité, calibration `gt9xx_props`), FocalTech, nouvelle tentative à l'allumage, compatible `mediatek,ac8227l-touch` | CI verte `r39-721f73c60`, pas essayé ([TOUCH.md](TOUCH.md)) |
| Plage de rétroéclairage Jancar (08/12/2026) : reconstruite du noyau stock. MetaZone `0x101D7` = `0x51525354` (marque), `0x101D8` = haut, `0x101D9` = bas (0 à 255) ; toute luminosité passe par `bas + valeur × (haut − bas) / 255`. Attributs `min_brightness` / `max_brightness` (pourcentage, écrits depuis `jac_settings.json` par le recovery et les réglages usine : `haut = 255 − min × 2,55`, `bas = 255 − max × 2,55`). Sans marque : 0 à 202 comme le stock (`drivers/leds/`) | compilé en local, CI à suivre |
| Démarrage sur une unité | 09/12/2026, JCAC10003 (image en `RECOVERY`) : panique à 0,27 s, `BUG()` de `mtee_probe` (`KREE_InitTZ()` renvoie `0xFFFF1234`). Cause : appel au TEE en convention ancienne (handle dans `r0`), ignoré par le moniteur sécurisé, qui ne prend que le SMCCC (`r0 = 0x32000008`, comme le noyau stock 21R7 : `tz_service_call` de son `vmlinux`). Corrigé dans `tz_system.c` (même registres que le stock, compilé et comparé au désassemblage du stock), CI verte (run 48408045454, `7f272b24e`, `tz_service_call` vérifié dans le `zImage` : `r0 = 0x32000008` avant les deux `smc`). 2ᵉ essai (r45) : TEE passé, panique à 1,57 s : `mt6397` lit le CID `0x2050` (« unsupported chip: 8272 ») puis `irq_domain_remove(NULL)`. Le PMIC de la carte est un **MT6350** (vu sur le PCB ; le stock lit aussi `0x2050` par `pmic_access`) : le `mt6397_probe` stock remplace `0x1050` / `0x2050` par `0x23` (MT6323, mêmes registres d'interruption, mêmes 6 cellules). Corrigé pareil, plus `arch_initcall` comme le stock et pas de `irq_domain_remove` sans domaine ; CI à suivre, à retester 3ᵉ essai (r47) : PMIC passé, panique à 2,87 s : `BUG` `mt_cpufreq.c:925` (`regulator_set_voltage(1300)` = -22, régulateur factice : « /mtcpufreq: could not find phandle »). Le LK applique l'overlay ODM stock (cible `&odm`) qui redonne d'autres phandles aux régulateurs MT6323 : notre `/mtcpufreq` pointait vers un phandle disparu. Corrigé : nœud déplacé en `/odm/mtcpufreq` avec le compatible stock `mediatek,ac8227l-cpufreq` (fusionné par l'overlay, vérifié avec `fdtoverlay` + `odm.dtbo` de l'unité : un seul nœud, alimentation valide) et compatible ajouté au pilote ; CI à suivre, à retester. 4ᵉ essai (r48) : cpufreq passé, outils de bring-up actifs (2,90 s), panique à 3,01 s : ouverture de `/dev/console` (`console=ttyMT0` donné par le LK) → « ttyMT driver does not set tty->port » puis NULL dans `tty_init_dev` : aucun port `ttyMT` créé, nos nœuds UART étaient en `mediatek,mt8127-uart`, absent de la table du pilote `uart.c` ; le stock les a en `mediatek,ac8227l-uart` (contenu identique) et son pilote connaît ce compatible. Corrigé : nœuds en `mediatek,ac8227l-uart`, `mediatek,mt8127-uart` et les deux dans la table ; CI verte (r49). 5ᵉ essai (r49) : **le noyau démarre Android** (init, zygote, `system_server`, adb, `uname` = notre build), rétroéclairage réglé, écran noir puis panique minutée du bring-up à 153 s (voulue). Deux causes : (1) `mtkfb` : « unable to allocate memory for frame buffer » (probe -12, pas de `/dev/graphics/fb0`, hwcomposer en boucle) : le LK ne passe pas `atag,videolfb` ; le stock lit base et taille dans le nœud `reserved-memory` `atc-framebuffer` et mappe par `__va()` (notre `ioremap_nocache` refuse la RAM). Corrigé pareil (`095b1bc80`). (2) pas de Mali : `eglInitialize` = `EGL_BAD_ALLOC`, SurfaceFlinger « no suitable EGLConfig » ; `MTK_GPU_SUPPORT` était coupé faute de colle MT8127. Colle Mali-450 r8p0 `platform/mt8127` reprise du noyau 3.18 GPL de la BQ Aquaris M10 (même chemin `mali_r8p0-00dev0`), comparée au `vmlinux` stock (`platform/ac8227l`) : mêmes fonctions et chaînes ; écarts du stock reportés (compatibles `ac8227l-mfg` / `ac8227l-scpsys`, GPU allumé à la fin de `mali_pmm_init`, suspend/resume du domaine MFG chaînés avec `mali_pm_*`, offsets vérifiés) ; GED avec un `mt_gpufreq.h` bouchon (1 niveau, comme le stock qui n'a pas de pilote gpufreq) ; `MTK_GPU_SUPPORT=y` comme le stock. CI verte (r50). 6ᵉ essai (r50) : panique à 1,43 s dans `mali_probe` : `mali_clk_enable![-1]` puis assertion debug `mali_mmu_raw_reset()` (`0xCAFEB000 == DTE_ADDR`) sur `Mali_PP2_MMU` : Mali sondait (device_initcall) avant le pilote MFG (late_initcall), donc `mfg_start` nul et GPU jamais horlogé. Le stock (et BQ) renvoie `-EPROBE_DEFER` tant que `mtk_mfg_is_ready()` est faux (« mfg is not ready, Mali id defer ») et lance Mali en late_initcall juste avant `mfg_driver_init`. Corrigé pareil ; CI verte (r51). 7ᵉ essai (r51) : **l'écran s'allume** (bleu uni), puis à 31 s une avalanche de fautes M4U `larb=0,port=DISP_OVL_0` sur `0x94504000`–`0x94628000` (réserve ARM2 `arm2_backcar_ui@94500000`, juste après le framebuffer) et reset par le watchdog matériel. Le `mtkfb_probe` stock lit les 4 tampons ARM2 (`atc-wchdi-disp`, `atc-arm2-backcar-ui`, `atc-arm2-backcar-frame`, `atc-arm2-mdp-out`) et les mappe 1:1 dans le M4U (`disphal_config_m4u_table` → `m4u_fill_linear_pagetable`) juste après `disphal_allocate_fb`. Porté pareil ; CI à suivre, à retester. |

## Avant un premier essai
- **Écran et montage** (ajoutés le 06/12/2026, pas essayés) : pilote d'écran `cpt_1024_lvds` reconstruit du stock
  (réglages par défaut 1024 × 600 ; écran 1024 × 600 confirmé sur une unité JCAC10003 le 07/12/2026), nœuds DT `fstab` / `odm` (sans eux
  l'ODMDTBO ne s'applique pas et Android ne monte pas `/system`), `clk_ignore_unused` dans la ligne de commande des
  images. Le pilote `metazone` est compilé depuis le 07/12/2026 : l'écran prend les réglages de l'unité (taille,
  VESA / JEIDA) s'il la lit bien, sinon les réglages par défaut.
  Détail : [MISSING.md](MISSING.md), section « Affichage et démarrage ».
- **Signature des images** : les boot.img / recovery.img stock finissent par 256 octets de signature. Nos images
  (et le boot menu, et TWRP) n'en ont pas : impossible sans la clé, inutile de recopier celle du stock. Le LK ne
  vérifie que si la politique de `secro` le demande ; sur l'unité JCAC10003, impossible à dire sans essai
  (`seccfg` vide). En-tête, adresses, ramdisk et en-tête MTK `KERNEL` : comme le stock depuis le 08/12/2026
  ([BUILD.md](BUILD.md), [LK.md](LK.md)). Premier essai : en **recovery**, `boot` stock intact.
- **Modules stock** (Wi-Fi, Bluetooth, GPS, FM de `/vendor/lib/modules`) : vermagic `3.18.79+` réglé par l'audit ;
  CRC des symboles (`MODVERSIONS`) : 0 écart sur 573 depuis `r39-721f73c60` ([AUDIT.md](AUDIT.md)) ; nœud DT
  `consys` avec le nom stock `mediatek,ac8227l-consys` (`963421218`). Si un écart revient : pas de Wi-Fi,
  Bluetooth, GPS ni FM (`disagrees about version of symbol` dans `dmesg`).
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
([AUTOCHIPS.md](AUTOCHIPS.md)), `MTK_BTCVSD` (son Bluetooth CVSD), connectivité hors arbre. Protection d'écriture logicielle de l'eMMC (`sw_wp_en` en debugfs : le `msdc` stock refuse écritures et effacements
dans les partitions `RO` de sa table interne, LK / TEE / ARM2 / boot / recovery / ODMDTBO / vendor / system, quand le
rc du vendor l'active dans `on fs`) : seul le champ de `struct mmc_host` existe chez nous (ABI), pas le contrôle ; notre
noyau laisse donc tout écrire. Faits le 08/12/2026 :
`ir_tv`, `mfi_encrypt` ([MISSING.md](MISSING.md#jancar)), keymap `rc-jancar`,
télécommande IR (`RC_CORE`, `IR_GPIO_CIR`, décodeurs comme le stock), `USB_NET_RNDIS_HOST` ([AUDIT.md](AUDIT.md)). Le device tree a été comparé au DT d'une
unité stock en marche (07/12/2026) : voir [AUTOCHIPS.md](AUTOCHIPS.md#device-tree). Tableau complet, fichier par fichier : [MISSING.md](MISSING.md) ; détail : [STOCK.md](STOCK.md) ; plan :
[PORTING.md](PORTING.md).
