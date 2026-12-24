# État du noyau `main`

Vue complète par sous-système : [KERNEL.md](KERNEL.md) ; chaque commit et chaque build : [HISTORY.md](HISTORY.md).

Premiers essais sur une unité le 09/12/2026 : voir [Essais sur l'unité JCAC10003](#essais-sur-lunité-jcac10003). Ce tableau suit la compilation.

| Étape | État |
|---|---|
| Configuration (`ac8227l_defconfig`) | OK |
| Compilation de tous les objets | OK depuis `226f727` |
| Édition de liens de `vmlinux` | OK depuis `34a6567` (CI r8, 06/12/2026) |
| `zImage-dtb` | OK : 5 878 678 octets, DTB ajouté `ac8227l_dtbo` ; `Linux version 3.18.79-g34a65672 (dokt@librehu) (gcc version 4.9.x 20150123 (prerelease))` |
| Images boot / recovery de test | r80, BOOTIMG 21R7 + 80R6, les deux images de recovery restent en 21R7 ([BUILD.md](BUILD.md)) |
| Boot menu | intégré au noyau via le ramdisk de la CI, sélection du profil par VENDOR ([STOCK.md](STOCK.md)), validation matérielle en attente |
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
| Suite des logs r64 et parité stock (12/12/2026) : `ioctl` MetaZone dans l'ordre Win32 (r66), 2e port USB `usb21` (r67), tas ION réservé + alimentation LVDS + `lcm_index` (r69), PCM `Carplay_Voice_Call_Playback` (r70) | CI verte, 0 CRC changé ; pas encore essayé sur l'unité ([MISSING.md](MISSING.md), [AUDIT.md](AUDIT.md)) |
| Correctifs du noyau Jancar AC8257 (16/12/2026) : `mtk_tpd`, FocalTech (états d'alimentation facultatifs, retrait qui ne bloque plus), GT928 / `goodix_tool`, `dualarm` (attente bornée), `backcar` (passage de main ARM2, libération des réserves), tueur de mémoire (`librehu.service` et `jancar.services` épargnés, `/sys/module/lowmemorykiller/parameters/protect`), codes `KEY_JERRY_*` | CI verte `r77-6d4b3f28d` (9 avertissements génériques, aucun dans ces fichiers), pas essayé ([TOUCH.md](TOUCH.md), [AUTOCHIPS.md](AUTOCHIPS.md)) |
| Écran MIPI des cartes JAC_8229C2 (16/12/2026) : pilote `nt35532_fhd_dsi_vdo_truly` reconstruit du stock (réglages et table d'init MIPI lus en MetaZone), choisi par `lcm_index=0` ; menu de démarrage tourné sur fb portrait | CI verte `r78-3da995cfb` ; **essayé sur une JAC_8229C2 le 16/12/2026 : démarre, écran OK** ([Essais sur la carte JAC_8229C2](#essais-sur-la-carte-jac_8229c2-écran-mipi-720--1280)) |
| Relecture du 22/12/2026 : `focaltech_touch` (`/proc/ftxxxx-debug` : tampon de 25 octets rempli avec jusqu'à 512 octets, ouvert à toutes les applis ; comparaison bornée, mode 0660), `f_iap2` (écriture sans fin si l'iPhone ne lit plus, lecture pendant le débranchement), `carplay.c` (verrou prêt dès le départ, référence sur l'iPhone, plus de mutex dans la minuterie OTG), `gpios` (broches absentes du DT au démarrage), fichiers debugfs `memblock/4k`… retirés (mémoire perdue à chaque lecture), pauses de 20 ms des essais r54 retirées (init Mali, MFG et SMI ; la cause était PP2, corrigée en r56) | compilé, pas essayé sur une unité |
| Audit de sécurité du 22/12/2026 (r89) : affichage, Wi-Fi, caméra, USB, binder, epoll, sockets, TCP, minuteries ([AUDIT.md](AUDIT.md)) | essayé sous QEMU pour le code générique, compilé pour les pilotes MediaTek, pas essayé sur une unité |
| KernelSU 32 bits (24/12/2026) : root appli par appli, règles SELinux échangées sans arrêter la machine | compilé et lié ; 40 + 22 contrôles passés dans le simulateur ; pas essayé sur une unité ([KERNELSU.md](KERNELSU.md)) |
| Démarrage sur une unité | 09/12/2026, JCAC10003 (image `recovery_test` en `RECOVERY`) : **Android démarre depuis r49** (adb, `uname` = notre build), **écran allumé depuis r51**, **tactile et luminosité depuis r56**, **MCU, Wi-Fi et BT depuis r58**, identifiant de carte depuis r60 ; r63 à essayer (DL2, BT CVSD, `gt9xx_disabletp`, sans faux clavier IR, MetaZone lue) ; détail et correctifs dans [Essais sur l'unité JCAC10003](#essais-sur-lunité-jcac10003) |

## Essais sur l'unité JCAC10003
Méthode `recovery_test` ([BUILD.md](BUILD.md)) : l'image va dans `RECOVERY`, `BOOTIMG` reste stock. Chaque cause a
été trouvée dans le journal du noyau testé (`/proc/last_kmsg`, pstore) puis comparée au `vmlinux` stock V1.1.21R7
(désassemblé) ; chaque correctif reprend ce que fait le stock. Journaux : dépôt privé du projet seulement.

| Essai | Résultat | Cause | Correctif (commit, build suivant) |
|---|---|---|---|
| 1 (image du 09/12) | panique à 0,27 s, `BUG()` de `mtee_probe` (`KREE_InitTZ()` = `0xFFFF1234`) | appel au TEE en convention ancienne (handle dans `r0`) ; le moniteur sécurisé ne prend que le SMCCC (`r0 = 0x32000008`, comme `tz_service_call` du stock) | `tz_system.c` aux registres du stock, `7f272b24e` (r45) |
| r45 | panique à 1,57 s : `mt6397` « unsupported chip: 8272 » puis `irq_domain_remove(NULL)` | PMIC **MT6350** (CID `0x2050`) ; le `mt6397_probe` stock remplace `0x1050` / `0x2050` par `0x23` (MT6323) | même remplacement, `arch_initcall` comme le stock, pas de `irq_domain_remove` sans domaine : `b8a17ed1b`, `707b7c198` (r47) |
| r47 | `BUG` `mt_cpufreq.c:925` à 2,87 s (`regulator_set_voltage` = -22, régulateur factice) | l'overlay ODM stock (cible `&odm`) redonne d'autres phandles aux régulateurs MT6323 : notre `/mtcpufreq` pointait vers un phandle disparu | nœud `/odm/mtcpufreq` au compatible stock `mediatek,ac8227l-cpufreq`, ajouté au pilote : `c75a1ac41` (r48) |
| r48 | panique à 3,01 s dans `tty_init_dev` (« ttyMT driver does not set tty->port ») | `console=ttyMT0` du LK sans port : nœuds UART en `mediatek,mt8127-uart`, absent de `uart.c` ; le stock les a en `mediatek,ac8227l-uart` | les deux compatibles dans le DT et la table : `7dada42a3` (r49) |
| r49 | **Android démarre** (init, zygote, `system_server`, adb) ; rétroéclairage réglé, écran noir ; panique minutée à 153 s (voulue) | (1) `mtkfb` : « unable to allocate memory for frame buffer » (pas de `atag,videolfb` du LK) ; (2) Mali absent : `EGL_BAD_ALLOC`, SurfaceFlinger « no suitable EGLConfig » | (1) base et taille lues dans le nœud `atc-framebuffer` et mappage `__va()` comme le stock, `095b1bc80` ; (2) Mali-450 r8p0 + GED (colle `platform/mt8127` du noyau BQ Aquaris M10, comparée au stock), `de30f4de1` (r50) |
| r50 | panique à 1,43 s dans `mali_probe` : `mali_clk_enable![-1]`, assertion `mali_mmu_raw_reset()` sur `Mali_PP2_MMU` | Mali sondait avant le pilote MFG (horloges du GPU) | `-EPROBE_DEFER` tant que `mtk_mfg_is_ready()` est faux, `late_initcall` comme le stock : `9c5f1ecbd` (r51) |
| r51 | **écran allumé** (bleu uni), puis fautes M4U `larb=0,port=DISP_OVL_0` en boucle sur `0x94504000`–`0x94628000` à 31 s et reset par le watchdog matériel | l'OVL lit la réserve ARM2 `arm2_backcar_ui@94500000`, absente du M4U ; le `mtkfb_probe` stock y mappe les 4 tampons ARM2 | `disphal_config_m4u_table` (mappage 1:1) des 4 tampons comme le stock : `27431b1f6` (r52) ; relu avec r52 : PID 1 était déjà bloqué vers 3,5 s dans `mtk_uart_console_write` (délai UART dépassé, IRQ coupées), `/init` jamais lancé |
| r52 | logo du LK qui se brouille puis reset quelques secondes après ; journaux arrêtés à 3,03 s sur le 2e `mali_probe()` (après le pilote MFG, en même temps que `smi_init_late`) | pas encore établie : l'UART console cesse d'émettre à ce moment (r51) et chaque message coûte alors 5 000 lectures IRQ coupées ; l'init Mali écrit dans les registres MFG avant que le runtime PM n'allume le domaine MFG (comme le stock, qui compte sur le LK) | build de diagnostic : console UART sautée 1 s après un délai dépassé (état des horloges UART noté une fois), état SPM des domaines DISP / MFG lu avant tout accès MFG (domaine allumé par genpd s'il est éteint), repères dans `smi_common_init` : `6aff7c843` (r53) |
| r53 | même arrêt, même instant (3,036 s, 2e `mali_probe()`), aucun message `[UART]` : blocage total, pas un simple arrêt de l'UART | la console UART (~1 ms par ligne, IRQ coupées) met le CPU qui écrit la console en retard : les derniers messages de l'init Mali, sur un autre CPU, sont perdus au blocage. Le nœud `bring-up` stock (axi, mem, ddrphycfg, rtc, mm, dbgclk, uart0 gardés allumés) est déjà chez nous | console hors UART pour l'image de test (`librehu_mute_uart_console`), parent de `mfg_sel` laissé par le LK noté puis gardé allumé avant `clk_set_parent` (sinon son PLL peut être coupé) : `c2165aac4` (r54) |
| r54 | même arrêt (3,037218, 2e `mali_probe()`) ; les lignes restent espacées d'environ 0,6 ms sans l'UART : c'est la ram console / pstore qui est lente, le CPU qui écrit la console reste en retard | table scpsys stock relue (offsets, SRAM, protection bus, horloges) : identique à la nôtre | repères `LHU:` suivis de 20 ms de pause à chaque étape de l'init Mali / MFG (`mali_probe`, `mali_pmm_init`, `mali_mfgsys_init`, `mfg_enable_gpu`) et de `smi_common_init` : chaque étape atteint la ram console avant la suivante (r55, à essayer) |
| r56 (`82fc5e80d`) | **affichage, tactile, luminosité OK** ; pas de Wi-Fi, BT, GPS, FM, MCU ; scrcpy plante (`IllegalStateException` dans `MediaCodec.dequeueOutputBuffer`) | Mali limité à PP0 + PP1 (PP2 faisait l'assertion de r50) ; `DEBUG_BUGVERBOSE` remis par erreur le 08/12 : `module_layout` différent, les modules stock (`wmt_drv.ko`…) sont refusés ; UART du MCU (`ttyMT1`) en DMA VFIFO + contrôle de flux matériel alors que le stock n'en a sur aucun port ; pas de pilote `MTK_VIDEOCODEC_DRIVER` (`/dev/Vcodec`) | `4d134b479` (r57) : `DEBUG_BUGVERBOSE` coupé, 0 CRC différent du stock ; `35a5b82c0` (r58) : tous les ports UART sans DMA ni `hw_flow` ([MCU.md](MCU.md)) ; `4847e67e8` (r59) : pilote vidéo activé |
| r58 (`35a5b82c0`, 12/12) | **MCU, Wi-Fi et BT OK** ; panique minutée à 150 s (voulue, `ac8227l_bringup`) | — | r59 (`4847e67e8`) : pilote vidéo (scrcpy, encodeur H.264 matériel) ; r60 (`f77a75bed`) : `jancar_board_id` / `jancar_aux` |
| r60 (`f77a75bed`, 12/12) | fonctionne : `jancar_board_id` lu au démarrage (`thermal_manager`), encodeur vidéo matériel actif (`MtkOmxVencEncod`) ; **Android croit à un clavier physique** et cache le clavier virtuel ; MetaZone illisible | (1) `IR_MCE_KBD_DECODER` crée « MCE IR Keyboard/Mouse (gpio-rc-recv) », clavier alphabétique (`dumpsys input` : `KeyboardType 2`) ; (2) le pilote `metazone` venu de l'AC8257 ouvre `/dev/block/platform/bootdevice/by-name/metazone`, absent ici (« [MTZ] open … file error » × 16) ; le stock ouvre `/dev/block/platform/soc/11230000.mmc/by-name/METAZONE` | (1) décodeur coupé, comme l'AC8257 : `fbaddb01e` ; (2) chemin du stock : `fe5447a4a` ; avec les ajouts du 12/12 (BT CVSD, `gt9xx_disabletp`, DL2 : `fbaddb01e`, `ededd3883`, `2a6efc4bc`) |
| r61, r62 (CI) | échecs de compilation | r61 : `struct time_buffer_info` absente de l'en-tête BT CVSD MT8127 ; r62 : `multiple definition of 'infra_base'` (en-tête BT CVSD contre `i2c-mtk.c`) | `aa69de5cb`, `412ced84d` : **r63 vert**, 0 CRC changé, `module_layout` `0xad738591`, à essayer |
| r64 (CI, 12/12) | relecture d'un diagnostic externe des logs r60 | `composer@2.1` appelle l'ioctl `0x80014fcc` (`_IOR('O', 204, 1 octet)`) plusieurs fois par seconde : le `mtkfb_ioctl` stock renvoie l'octet `changedMode`, le nôtre « Not support » ; zone thermique batterie absente du stock, la nôtre écrit « read_tbat_value doesn't exist » toutes les 5 s | `5c91b4f39` (ioctl 204 comme le stock), `3110c2f9c` (pas de zone batterie) |

## Menu plein écran r81 du 17/12/2026

[Sources r81](https://github.com/LibreHU/android_kernel_autochips_AC8227L/commit/ab08b121d). SHA-256 de `boot_bootmenu_ac8227l.img` (16 Mio)
`cebad2b145d91430c25f151e2e2fe38a2ef8ce513a18560f7708502f6ca5226c`.

Le menu choisit son rendu suivant les dimensions visibles de fb0. Il occupe tout l’écran
en 1280 × 800 et en 1280 × 720, y compris lorsque le framebuffer est tourné. Le visuel
1024 × 600 reste identique. Le test ARM contrôle les pixels, le pas entre les lignes,
la barre de progression et les zones tactiles dans les deux orientations en 16 et 32 bits.
Les tests des deux profils de la r80 passent sur le ramdisk publié. Restent à vérifier
sur carte l’affichage, le tactile et le démarrage. Cette image contient les racines Android
stock. LineageOS intègre séparément un menu compilé pour sa propre racine.

## Image commune r80 du 17/12/2026

[Sources r80](https://github.com/LibreHU/android_kernel_autochips_AC8227L/commit/ae7eda383). SHA-256 de `boot_bootmenu_ac8227l.img` (16 Mio)
`694107e7c96fc174d5a0b8117b78aa87fede835c0b9abb6a1a22218698ebde8d`.

- Ramdisk extrait de la publication, contrôlé sous QEMU ARM avec les deux vendors. Les fichiers
  et liens rétablis correspondent aux archives d’origine (31 entrées pour 21R7, 30 pour 80R6).
- Essai complémentaire du binaire du menu publié comme PID 1 dans QEMU vexpress-a9
  (Linux ARM 6.12, sans écran ni `lcm_index`). Une copie de chaque partition ext4 a été présentée
  sur une carte SD virtuelle avec GPT. Montage en lecture seule, démontage, sélection par VENDOR
  et exécution de la cible attendue réussis dans les deux cas. Pour observer le relais, deux
  programmes témoins ont remplacé les deux `init` Android dans cette copie de test.
- **À valider** sur JAC_829C1 et JAC_8229C2 avec le noyau AC8227L, les vrais `init`, la dalle,
  le tactile et les radios. Vérifier particulièrement la ligne commune `buildvariant=user` sur 21R7.

## Essais sur la carte JAC_8229C2 (écran MIPI 720 × 1280)
Carte `JAC_8229C2_VER_06` (`961AM CP 2+64GB ASP_AHD_MIPI`), firmware stock V1.1.80R6, dalle MIPI DSI 720 × 1280 portrait
montée en paysage (même dalle que l'UJC201 AC8257). Le LK passe `lcm_index=0` (les JCAC10003 LVDS : `lcm_index=1`).

| Essai | Résultat | Cause | Correctif |
|---|---|---|---|
| `boot` = image GitHub de ce noyau (avant r78) | écran inutilisable | un seul pilote d'écran compilé (`cpt_1024_lvds`) : réglages LVDS envoyés à une dalle MIPI | pilote MIPI `nt35532_fhd_dsi_vdo_truly` (`3da995cfb`, r78) |
| `boot` = noyau r78 + ramdisk stock V1.1.80R6 **de l'unité** + menu de démarrage (16/12/2026) | **démarre jusqu'à Android, écran OK** | — | — |
| idem : rendu | noirs plus profonds qu'avec le noyau stock (jugé plus beau) | `DISP_PQ_PARAM` stock = 0x30 octets (`u4Contrast`, `u4Brightness` ajoutés par Autochips / Jancar), le nôtre 0x28 : les ioctl PQ de `/vendor/bin/pq` (`0x40307839`, `0x4030783b`) et des réglages d'image Jancar sont refusés, le moteur COLOR garde les valeurs MediaTek | ouvert : porter la structure stock ou garder ce rendu ([MISSING.md](MISSING.md)) |
| Wi-Fi, BT, GPS, FM | absents (attendu) | `wmt_drv.ko` / `wlan_drv_gen2.ko` du vendor V1.1.80R6 attendent d'autres CRC que ce noyau | connectivité intégrée au noyau, en cours |

Règles tirées de ces essais :
- le ramdisk doit venir du **même firmware** que le système de l'unité : V1.1.21R7 garde `/init.jancar.rc` dans le
  ramdisk, V1.1.80R6 l'importe de `/vendor/etc/init/init.jancar.rc` (et `/dev/input/*` passe de `0660` à `0664`) ;
  jusqu’à r79, `boot_bootmenu_ac8227l.img` de la CI contient uniquement le 21R7. À partir de r80,
  vérifier sur chaque carte la ligne `bootmenu: ramdisk (VENDOR)` suivie du bon profil, le démarrage
  complet, les droits des entrées, les services Jancar et les [radios](CONNECTIVITY.md) ;
- sauvegarde complète avant tout essai ; une JAC_8229C2 a redémarré en boucle après l'écriture d'anciennes images
  (3 demandes de recovery persistantes du LK stock : drapeau RTC, compteur MetaZone `0x101A2`, `boot-recovery` dans
  `MISC`), retour par sa sauvegarde.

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

`MTK_VIDEOCODEC_DRIVER` réactivé (r59) : sans `/dev/Vcodec`, l'encodeur H.264 matériel (OMX MTK) ne marche pas et
scrcpy plante (`IllegalStateException` dans `MediaCodec.dequeueOutputBuffer`). Sous r60, l'encodeur tourne
(`MtkOmxVencEncod` actif plusieurs minutes, un seul `EncHWLockEvent TimeOut` au premier verrou). `MTK_BTCVSD` activé
(r63, `/dev/ebc`).

## Options coupées dans `ac8227l_defconfig` (le stock les a)
| Option | Raison | À faire |
|---|---|---|
| `MTK_USBFSH` | `musbfsh_core.h` absent | USB 1.1 (port 2) |
| `MTK_CONN_MD`, `MTK_CONN_LTE_IDC_SUPPORT` | pas de modem sur un autoradio (le stock les a aussi coupés) | rien |

## Remplacés par des stubs faibles (`drivers/misc/mediatek/mt8127_stubs.c`)
`Enable_BATDRV_LOG`, `mt_get_charger_type` (hôte USB standard), `get_dynamic_period` (période SPM par défaut),
`vdec_power_on_off` (faux), `mt_irq_dump_status`, `MetaZone_Read` (remplacé depuis le 07/12/2026 par le vrai
pilote `metazone`). Un vrai pilote les remplace dès qu'il est compilé.

## Manque encore (par rapport au stock)
Parties stock des pilotes Autochips absentes de l'AC8257 (chemin de recul côté Linux d'`avin`, morceaux de `tvd`,
`wch`, `di`, zone réservée de la metazone), TVE, chemin LVDS, libération des réserves après le recul, CMDQ
([AUTOCHIPS.md](AUTOCHIPS.md)), connectivité hors arbre. Protection d'écriture logicielle de l'eMMC (`sw_wp_en` en debugfs : le `msdc` stock refuse écritures et effacements
dans les partitions `RO` de sa table interne, LK / TEE / ARM2 / boot / recovery / ODMDTBO / vendor / system, quand le
rc du vendor l'active dans `on fs`) : seul le champ de `struct mmc_host` existe chez nous (ABI), pas le contrôle ; notre
noyau laisse donc tout écrire. Faits le 08/12/2026 :
`ir_tv`, `mfi_encrypt` ([MISSING.md](MISSING.md#jancar)), keymap `rc-jancar`,
télécommande IR (`RC_CORE`, `IR_GPIO_CIR`, décodeurs comme le stock), `USB_NET_RNDIS_HOST` ([AUDIT.md](AUDIT.md)). Le device tree a été comparé au DT d'une
unité stock en marche (07/12/2026) : voir [AUTOCHIPS.md](AUTOCHIPS.md#device-tree). Tableau complet, fichier par fichier : [MISSING.md](MISSING.md) ; détail : [STOCK.md](STOCK.md) ; plan :
[PORTING.md](PORTING.md).
