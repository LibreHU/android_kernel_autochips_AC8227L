# Audit du noyau AC8227L (08/12/2026)

Audit de `main` à `9ed7cdf26` : configuration, points d'entrée des pilotes ajoutés (ioctl, `/proc`, sysfs, mmap),
code porté dans `mm/`, avertissements du build CI. Rien n'est essayé sur une unité : les corrections sont
compilées avec la toolchain de la CI (GCC 4.9 AOSP), pas testées.

## Références

- Configuration requise par Android 8.1 pour un noyau 3.18 : `o-mr1/android-3.18/android-base.cfg` du dépôt AOSP
  [kernel/configs](https://android.googlesource.com/kernel/configs/+/refs/heads/pie-release/o-mr1/android-3.18/).
  Le dossier o-mr1 n'a pas de `android-recommended.cfg` pour la 3.18 ; celui de `p/android-4.4` sert d'indication.
- Configuration du noyau stock Jancar (`/proc/config.gz` intégré) : V1.1.80R6 et V1.1.21R7 (unité JCAC10003) ont la
  **même** configuration (0 option différente).
- Modules stock de `/vendor/lib/modules` (`wmt_drv`, `wmt_chrdev_wifi`, `wlan_drv_gen2`, `bt_drv`, `gps_drv`,
  `fmradio_drv`) : `vermagic=3.18.79+ SMP preempt mod_unload modversions ARMv7`.

## Configuration

| Constat | Avant | Après |
|---|---|---|
| `android-base.cfg` o-mr1 3.18 (154 options) | 4 écarts : `DEVMEM`, `DEVKMEM`, `USELIB`, `INET_LRO` actifs (valeurs par défaut du Kconfig, pas dans le defconfig) | **0 écart** |
| Version du noyau | `3.18.79-g<sha>` (`LOCALVERSION_AUTO`) | `3.18.79+`, comme le stock |
| vermagic | `… ARMv7 p2v8` (`ARM_PATCH_PHYS_VIRT`) : les modules stock sont refusés | `… modversions ARMv7`, comme le stock (`PHYS_OFFSET=0x80000000` fixe) |
| Mise en page des structures (CRC MODVERSIONS) | `SLUB_DEBUG`, `DEBUG_PREEMPT` actifs (absents du stock) | coupés comme le stock |
| Champ `bsg_dev` de `struct request_queue` (CRC MODVERSIONS, ajout du 08/12/2026) | `BLK_DEV_BSG` actif (valeur par défaut du Kconfig) : change le CRC de tout symbole exporté dont les types y mènent (`cdev_add`… par `struct inode`) | coupé comme le stock |
| Pile d'appels | `ARM_UNWIND` (10 avertissements `EXIDX` à l'édition de liens) | pointeurs de cadre (`FRAME_POINTER`), comme le stock |
| Console texte, PS/2 | `VT`, `SERIO`, `INPUT_MOUSE`, `INPUT_MOUSEDEV`, `KEYBOARD_ATKBD` actifs | coupés comme le stock |
| Partage de connexion USB d'un téléphone Android | `USB_NET_RNDIS_HOST` absent | actif, comme le stock |

Les valeurs sont dans un bloc commenté à la fin de `arch/arm/configs/ac8227l_defconfig`.

Écarts restants avec le stock (95 options), connus et suivis ailleurs :
- noms de plateforme : `ARCH_MT8127`, `COMMON_CLK_MT8127`, `PINCTRL_MT8127`, `MTK_SCPSYS_MT8127`, `MTK_PLATFORM="mt8127"`
  au lieu des noms `AC8227L` (même matériel, [TREE.md](TREE.md)) ;
- pilotes stock pas encore là : `MTK_GPU_SUPPORT`, `MTK_VIDEOCODEC_DRIVER`, `MTK_TVE`, `MTK_BTCVSD`, `MTK_USBFSH`,
  `MTK_DRAMC`, `MTK_LASTPC`, `ATC_CARPLAY_FEATURE` (+ `USB_F_NCM`), `ATC_CONTROL_LVDS_SUPP`, `MMC_ATC_SW_WP`,
  `STORAGE_FULL_WRITE_FORBIDDEN`, `ATC_AOSP_ENHANCEMENT` ([MISSING.md](MISSING.md)) ;
- télécommande IR : faite dans la foulée (`MEDIA_RC_SUPPORT`, `RC_CORE`, `IR_GPIO_CIR`, décodeurs, keymap
  `rc-jancar`, comme le stock) ;
- options en plus chez nous, sans effet sur l'unité : pilotes Ethernet PCI, SCSI CD-ROM (`BLK_DEV_SR`), UDF, `HWMON`.
  Parmi les options qui diffèrent, `BLK_DEV_BSG`, `BOUNCE` et `DEBUG_BUGVERBOSE` apparaissent dans les en-têtes ;
  `BOUNCE` ne change qu'une macro.

### CRC des modules stock (08/12/2026)

Les 6 modules de `/vendor/lib/modules` (V1.1.21R7 et V1.1.80R6) demandent 621 symboles avec leur CRC. Comparés au
`Module.symvers` d'un build local d'**avant** l'audit (`SLUB_DEBUG`, `DEBUG_PREEMPT`, `BLK_DEV_BSG` actifs) :
226 CRC différents : les modules auraient été refusés (`disagrees about version of symbol`). Les 48 symboles
absents du noyau sont tous exportés par `wmt_drv.ko` lui-même (`mtk_wcn_*`, `wifi_reset_*` : dépendances entre
modules), aucun ne manque au noyau.

Build CI `r36-380d7f0a9` (`BLK_DEV_BSG` coupé) : encore 212 CRC différents, dont `module_layout`. Méthode pour
trouver la cause : le `vmlinux` stock V1.1.80R6 a ses informations de débogage ; `gdb` (`ptype`) y lit chaque
structure, union et enum que `genksyms` développe pour nos exports (liste tirée des `.symtypes` d'une
compilation `KBUILD_SYMTYPES=1` de 25 fichiers), et on compare avec les mêmes types de nos objets. Sur 840 types,
5 diffèrent (les tailles de `struct module`, `task_struct`, `device`… étaient pourtant identiques : le CRC hache le
texte des déclarations, pas la taille) :

| Type | Écart | Correction |
|---|---|---|
| `struct bug_entry` (pointé par `struct module`, donc par presque tous les exports) | `file` et `line` en plus chez nous (`DEBUG_BUGVERBOSE`) | `DEBUG_BUGVERBOSE` coupé comme le stock |
| `struct super_block` | champ Autochips `s_storage_full` du stock | `STORAGE_FULL_WRITE_FORBIDDEN` (Kconfig ajouté, champ + `set_fs_full`, `set_fs_not_full`, `get_fs_full_flag` exportés comme le stock ; le refus d'écriture du stock n'est pas porté) |
| `struct mmc_card`, `struct mmc_host`, `struct mmc_host_ops` (fonctions `sdio_*` du module Wi-Fi) | champs Autochips du stock : `disk` ; `simulate_status`, `sw_wp_enable`, `scan_retry_times`, `mmc_func`, `cd_method` ; `init_card_status` | `MMC_ATC_STOCK_ABI` (nouvelle option, champs à la même place que le stock, rien ne les remplit encore) |

Après correction, les 291 symboles exportés par les fichiers compilés en local ont tous le CRC attendu par les
modules V1.1.21R7 (0 écart). Build CI `r37-7edec276a` : **1 écart sur 573**, `wmt_export_platform_bridge_register`
(`struct wmt_platform_bridge` du stock a un 2e rappel, `autok_cb`, et le noyau stock a
`mtk_wcn_cmb_stub_1vautok_for_dvfs()`) : ajoutés. Build CI `r39-721f73c60` : **0 écart sur 573**.

Le CRC ne couvre pas le device tree : `wmt_drv.ko` ne cherche que `mediatek,ac8227l-consys` (et des noms d'autres
puces), pas `mediatek,mt8127-consys` ; le nœud `consys` porte maintenant les deux noms. `wlan_drv_gen2.ko` cherche
`mediatek,wifi`, `gps_drv.ko` `mediatek,gps` : présents.

Référence : les modules V1.1.21R7 contre le noyau stock V1.1.80R6 donnent 3 écarts (`wake_up_process`,
`set_user_nice`, `sched_setscheduler`, `struct task_struct` changée entre les deux firmwares). La table visée est
donc celle des modules V1.1.21R7 eux-mêmes (`__versions`), pas le `vmlinux` V1.1.80R6.

## Code

Les pilotes Autochips viennent du noyau AC8257 4.9 ; le stock a le même code, donc les mêmes défauts. Les nœuds de
débogage `/proc/driver/*` sont créés en mode 0 (lecture seule) : seul root peut y écrire.

| Fichier | Constat | Correction |
|---|---|---|
| `sound/soc/codecs/tda7729.c` (`/proc` de débogage, 0660) | `sscanf("%s")` dans `char mode_str[15]` : débordement de pile avec un mot de plus de 14 caractères ; tampon copié sans `\0` final ; paramètres non initialisés | `%14s`, tampon terminé, paramètres à 0, `-EINVAL` si rien n'est lu |
| `drivers/misc/mediatek/emi_mpu/mt8127/emi_mpu.c` | `aee_kernel_exception()` appelée sans le nom du module : le format devenait le module et l'entier `dbg_s` le format (plantage probable à la première violation EMI MPU) ; seul avertissement de compilation C | nom du module `"EMI MPU"` ajouté |
| `mm/memblock.c` | `free_memblock_runtime()` dans le bloc `CONFIG_DEBUG_FS` : sans debugfs, `backcar` et `mtkfb` ne se lient plus | fonction sortie du bloc ; seuls les fichiers de test debugfs y restent |
| `drivers/misc/jancar/gpios/gpios.c` (`/proc/jancar/app_mute`, 0666 comme le stock) | 4 octets copiés même pour une écriture de 1 octet ; sans nœud DT, les broches valaient 0 et `app_mute` pilotait le GPIO 0 | copie de `count` octets, broches à `-EINVAL` tant que le DT ne les donne pas, `gpio_is_valid()` avant chaque accès |
| `drivers/misc/autochips/metazone/metazone_drv.c` (ioctl `/dev/metazone`) | `InSize` / `OutSize` de l'appelant passés tels quels à `kzalloc()` ; une ligne de journal à chaque ioctl | 1 Mio au plus (la taille de la réserve DT), sinon `-EINVAL` ; journal en `pr_debug` |
| `drivers/misc/autochips/wch/wch_drv.c` (`/proc/driver/wch_misc`) | `%10s` coupait `wch_disable` et `garbage_log` (11 caractères) : ces commandes ne marchaient jamais ; `garbage_log` testait 2 valeurs lues au lieu de 3 ; tampon sans `\0` | `%19s`, test à 3, tampon terminé |
| `drivers/misc/autochips/tvd/src/tvd_mod.c` (`/proc/driver/tvd_reg`) | tampon sans `\0` avant `sscanf()` | tampon terminé |

Vérifié sans changement :
- ioctl metazone : chaque commande contrôle la taille d'entrée et les index ; lectures et écritures de la zone réservée
  bornées à `MTZ_RES_MAX_SIZE` (le total ne déborde pas : les tailles sont limitées par `kzalloc()`).
- `free_memblock_runtime()` : les zones rendues (fin du framebuffer, `arm2_backcar_ui`, `arm2_backcar_frame`) sont
  en mémoire basse (`vmalloc=496M`) et sans `no-map`, comme dans le DT stock.
- `/dev/gpios_ioctl` : pilote seulement les broches `ac8227l_pin_N` du nœud DT ; droits fixés par l'init
  (`system 0660`).

À reprendre plus tard (code Autochips, comportement du stock gardé) :
- `/proc/driver/tvd_reg` et `wch_reg` écrivent à une adresse donnée par l'utilisateur sans borne (outil de débogage
  réservé à root).
- `MetaZone_ReadBinary()` lit la taille de l'élément avec `memcpy_toio()` vers une variable locale (marche sur ARM,
  mais c'est le sens inverse de l'API).

## Avertissements du build CI (run 47939842053)

20 lignes uniques : 9 `-Wmaybe-uninitialized` dans du code Linux générique (faux positifs connus de GCC 4.9),
1 dans `emi_mpu.c` (corrigé), 10 `EXIDX` du linker (disparus avec `ARM_UNWIND` coupé).
Après l'audit (CI `r32-c1e58b6dc`) : restent seulement les 9 `-Wmaybe-uninitialized` génériques.

## Audit du 12/12/2026 (r64 à r71)

Relu : tout ce qui a changé depuis l'audit du 08/12 (`9ed7cdf26`..`77f9eea16`, 64 commits, 117 fichiers hors
documentation), en priorité les entrées depuis l'espace utilisateur.

| Point relu | Constat | Suite |
|---|---|---|
| `ioctl` MetaZone (`metazone_ioctl.h`, `metazone_drv.c`) | `WIN32_IOCTL_DATA` dans l'ordre Win32 (`pInBuf, InSize, pOutBuf, OutSize, pBytesReturned`) comme le stock ; tailles bornées avant `copy_from_user` | corrigé en r66 (avant : toutes les requêtes Android refusées) |
| `/dev/gpios_ioctl` (`gpios.c`) | broche absente du DT : refus avant `gpio_request` (plus d'avertissement gpiolib) | r66 |
| `/proc/jancar_app_mute` | copie limitée à `count` (≤ 4) | déjà sûr |
| `/proc/gt9xx_disabletp`, `/proc/gt9xx_config` | 1 octet lu ; droits `0666` comme le stock | r66 |
| FocalTech (`/proc` `ftxxxx-debug`, sysfs `fts_upgrade_bin`) | longueur vérifiée avant `copy_from_user` (`PROC_WRITE_BUF_SIZE`) et avant le nom de fichier (`FILE_NAME_LENGTH - 32`) | code du fabricant, sûr ; la branche sans `proc_create` (vieux noyaux) n'est pas compilée |
| Gadget `iap2` (`f_iap2.c`, `/dev/iap2`) | lecture et écriture bornées à `IAP2_EP_BULK_BUF_SIZE`, copie de `min(actual, count)` | sûr |
| Tas ION réservé (`ion_mm_heap.c`) | `gen_pool` sur la réserve `no-map` du DT ; ignoré si la réserve manque | r68 échoué (`linux/of.h` manquant), r69 vert |
| `mtkfb` : alimentation `reg-lvds` | erreur non bloquante comme le stock (écran gardé si le régulateur manque) | r69 |
| `usb21` (2e port) | copies renommées par `-include h_rename.h` : 0 symbole en double au lien, `module_layout` inchangé | r67 ; `dual_role_init` inutilisé marqué `__maybe_unused` (r68) |
| DT USB (`ac8227l_dtbo.dts`) | port 0 : VBUS GPIO45, sans IDDIG ; port 1 : VBUS GPIO38 ; comme le DT de l'unité | vérifié |

Contrôles de chaque build : `module_layout` = `0xad738591` et 0 CRC changé contre le build précédent (r66, r67, r69,
r70) : les modules stock Wi-Fi / BT / GPS / FM restent acceptés.

Avertissements du build r70 : 10 lignes. 9 `-Wmaybe-uninitialized` dans du code Linux générique (`ipv6.h`,
`posix-cpu-timers.c`, `af_unix.c`, `soc-cache.c`, faux positifs connus de GCC 4.9) et 1 à nous
(`AUDIO_INFRA_BASE_VIRTUAL` inutilisé dans `btcvsd/inc/mt8127/AudDrv_BTCVSD.h`), corrigé (r71).

## Audit du 22/12/2026 (r89) et corrections

Relecture des entrées ouvertes aux applis (`copy_from_user`, `mmap`, ioctl, droits des fichiers) dans le code MediaTek,
Autochips et Jancar, et contrôle des failles publiées dans les parties génériques. Règle : **aucune structure visible des
modules ni aucun prototype exporté ne change** (621 symboles comparés, `module_layout` = `0xad738591`).

| Partie | Corrigé |
|---|---|
| Affichage (`dispsys`) | plus de `mmap` sur `mtk_disp` (aucun programme du stock V1.1.21R7 ne s'en sert) ; `ddp_cmdq` contrôle la taille, le scénario et les mutex reçus, et ses fichiers de lecture ne dépassent plus le tampon ; un verrou rendu deux fois après une fin tardive |
| Wi-Fi gen2 | longueurs des commandes privées et des clés (WAPI, Wi-Fi Direct) ; longueurs des éléments des trames reçues (balises, association, mesures, itinérance, TDLS, WMM, Wi-Fi Direct) ; réseaux protégés (802.11w, WPA3) : une trame refusée est jetée, la puce ne redémarre plus |
| Caméra ISP, thermique | nombre de tampons lu une seule fois et borné, longueurs d'écriture bornées |
| USB, côté autoradio | caméra UVC : CVE-2024-53104 ; son : CVE-2024-53197, CVE-2024-53150, CVE-2018-19824, CVE-2019-15117, CVE-2019-15118, CVE-2019-15927 ; clavier et souris : CVE-2024-50302, CVE-2020-0465 ; descripteurs : CVE-2025-39760, CVE-2018-20169 |
| Son | `a8ff48cb7083` : carte USB qui échoue avant d'être enregistrée |
| USB, autoradio branché à un PC ou à un téléphone | CVE-2021-39685, CVE-2022-25258, CVE-2022-25375 ; longueurs des trames NCM |
| Binder | CVE-2019-2215, CVE-2020-0030, CVE-2020-0423, CVE-2022-20421, CVE-2019-2213, CVE-2019-2025, CVE-2019-1999, CVE-2018-9465, CVE-2018-20510 |
| epoll, AF_UNIX | CVE-2020-0466, CVE-2021-1048, CVE-2021-0920, CVE-2024-26923 |
| Réseau | CVE-2024-36971, CVE-2019-11478 (CVE-2019-11477 sans objet : compteur sur 32 bits ici) |
| Minuteries, points d'arrêt | CVE-2025-38352, CVE-2018-1000199 |

**Essais** : le code générique de cet arbre a été démarré sous QEMU (`virt`, 4 cœurs ARMv7) avec lockdep, SLUB debug, kmemleak
et `DEBUG_LIST`, avant et après les corrections : sockets UNIX, epoll, binder, TCP, minuteries, et de faux appareils USB
(cartes son de classe 1 et 2, caméra, souris, descripteurs abîmés). Avant : panique dans binder, dans le son USB et dans la
caméra USB. Après : aucune erreur ; seule fuite restante, celle du binder officiel (un nœud quand un processus meurt pendant un appel). Pas couvert par ces essais : les pilotes MediaTek, le Wi-Fi, les points d'arrêt matériels, un vrai autoradio.

**Reste ouvert** : CVE-2021-39686 (demande de changer les prototypes LSM), CVE-2018-12896 (changerait une structure),
`DISP_IOCTL_MUTEX_CONTROL` (garde un mutex entre deux appels, utilisé par `atci_service`), contenu des commandes GCE non
filtré, table des tampons de la caméra partagée avec l'espace utilisateur.
