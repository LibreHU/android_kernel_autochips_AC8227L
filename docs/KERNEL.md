# Référence complète du noyau AC8227L (`main`)

Ce document décrit tout le noyau de travail, sous-système par sous-système : d'où vient chaque partie, ce que
LibreHU a changé et pourquoi, les options de configuration, les nœuds du device tree, les interfaces vues par
Android (`/dev`, `/proc`, `/sys`), la comparaison avec le noyau stock Jancar et l'état des essais sur l'unité.
Les autres documents gardent le détail d'un sujet ; celui-ci les relie et donne les faits de chaque partie.

| Pour | Voir |
|---|---|
| chaque commit, chaque build CI (rN) et son résultat | [HISTORY.md](HISTORY.md) |
| essais sur l'unité, build par build | [STATUS.md](STATUS.md) |
| ce qui manque encore par rapport au stock | [MISSING.md](MISSING.md) |
| compiler, images, méthode `recovery_test` | [BUILD.md](BUILD.md) |
| pilotes Autochips (ARM2, MetaZone, recul…) | [AUTOCHIPS.md](AUTOCHIPS.md) |
| firmware stock (boot.img, DT, montage) et LK | [STOCK.md](STOCK.md), [LK.md](LK.md) |

État au 12/12/2026 : dernier build essayé sur l'unité **r60** (`f77a75bed`) ; dernier build compilé **r64**
(`3110c2f9c`, `recovery_test_ac8227l.img` sha256 `124b96d2a5a216d46afbe1117c85208c8c9053a20b153695fe79694232dff8c9`,
`module_layout` `0xad738591`, 0 CRC changé par rapport à r60). « À essayer » veut dire compilé mais jamais démarré
sur l'unité.

---

## 1. Matériel visé

Unité de référence : **Jancar JCAC10003** (firmware stock V1.1.21R7 sur l'unité, V1.1.80R6 analysé). D'autres
modèles AC8227L existent (JCAC10S08…) avec une autre carte mémoire réservée : ce noyau suit la JCAC10003 seulement.

| Élément | Valeur | Source |
|---|---|---|
| SoC | Autochips **AC8227L** = MediaTek MT8127 renommé ; `Hardware : AC8227L` dans `/proc/cpuinfo` | cpuinfo de l'unité (r60) |
| CPU | 4 × ARM Cortex-A7 (part `0xc07`, r0p3), ARMv7 32 bits, NEON, VFPv4, LPAE, `idiva` / `idivt` ; 1,3 GHz max, gouverneur `interactive` | cpuinfo, cpufreq (r60) |
| Mémoire | 2 Gio (`MemTotal` 1 997 032 kB sous notre noyau) | meminfo (r60) |
| GPU | ARM Mali-450, **2 processeurs de pixels** (PP0, PP1) sur cette puce, pilote Utgard r8p0 | désassemblage stock, r56 |
| PMIC | **MT6350** (identifiant `0x1050` / `0x2050`), traité comme un MT6323 comme le fait le stock | r45 → `707b7c198` |
| Stockage | eMMC, contrôleur `11230000.mmc`, 25 partitions GPT (noms en majuscules : `ANDROID`, `VENDOR`, `METAZONE`, `MISC`…) | `/proc/partitions`, `/proc/mounts` |
| Écran | LVDS 1024 × 600 (`cpt_1024_lvds`) ou MIPI DSI réglé par la MetaZone (`nt35532_fhd_dsi_vdo_truly`, 720 × 1280 portrait sur JAC_8229C2), choisi par `lcm_index=` du LK | DT stock, unité |
| Tactile | Goodix GT911 (pilote GT928 de Jancar) | unité, r56 |
| Connectivité | combo interne `CONSYS_8127` : Wi-Fi, Bluetooth, GPS ; FM MT6627 ; pilotes en modules stock (`/vendor/lib/modules`) | stock |
| MCU | sur `/dev/ttyMT1`, 115200 bauds, protocole JAC_V1 ([MCU.md](MCU.md)) ; boîtier CAN sur `/dev/ttyMT2` | `lsof` du stock |
| Son | AFE MT8127 (mémoires DL1, DL2, VUL, AWB, I2S…) + codec analogique du PMIC ; processeur audio TDA7729 | DT stock |
| Caméra de recul | décodeur TP9950 / TP9951 (pilote `tp9950_yuv`) et chemin ARM2 (recul rapide avant Android) | [CAMERA.md](CAMERA.md) |
| Récepteur IR | `gpio-ir-receiver`, télécommande Jancar en NEC (keymap `rc-jancar`) | DT stock |

## 2. Démarrage

```
BootROM → preloader → LK (lk.img) → boot.img (BOOTIMG) ou recovery.img (RECOVERY) → noyau → /init (ramdisk stock)
                ↘ ARM2 (second cœur, recul rapide), chargé par le preloader d'après /reserved-memory
```

- **Preloader** : lit les nœuds `/reserved-memory/*` du DT du boot.img **par leur nom** pour charger l'ARM2. Un
  nœud absent ou renommé = l'unité s'arrête. Ne jamais renommer ces nœuds ([AUTOCHIPS.md](AUTOCHIPS.md)).
- **LK** ([LK.md](LK.md)) : choisit `RECOVERY` si (1) le drapeau RTC est mis (`RTC_PDN1` bits 4-5), (2) le compteur
  MetaZone `0x101A2` dépasse 4, (3) `MISC` commence par `boot-recovery`. Il applique la surcouche **ODMDTBO** stock
  au DTB ajouté au noyau (symboles `i2c0`, `lcm`, `mmc0`, `odm`, `fstab`… obligatoires) et passe la ligne de
  commande.
- **boot.img** : en-tête Android v0, page 2048, noyau `0x80008000`, ramdisk `0x84000000`, tags `0x86900000`,
  en-tête MediaTek `KERNEL` de 512 octets devant le `zImage-dtb` (`tools/ac8227l/mkbootimg.py`, identique au stock
  à l'octet près hors signature). Pas de signature : le LK de l'unité démarre nos images.
- **Ligne de commande** vue sous r60 (numéro de série retiré) :

```
console=tty0 console=ttyMT0,921600n1 console=ttyS0,921600n1 root=/dev/ram androidboot.hardware=ac8227l
lcm_index=1 bus_width=0 display_bit=0 androidboot.verifiedbootstate=orange buildvariant=userdebug
clk_ignore_unused ac8227l_bringup.enable=1 initcall_debug ignore_loglevel log_buf_len=2M
androidboot.selinux=permissive androidboot.veritymode=disabled cpu_config=off usbo=high usb1=high otg=dev
usb0=dvre usb1=dvre printk.disable_uart=0 loglevel=4 bootprof.pl_t=… bootprof.lk_t=… boot_reason=…
androidboot.serialno=<numéro> androidboot.bootreason=rtc mrdump_ddrsv=no
```

  `clk_ignore_unused` est ajouté par la CI à toutes les images ; `ac8227l_bringup.enable=1 initcall_debug
  ignore_loglevel log_buf_len=2M librehu_mute_uart_console` seulement à `recovery_test` (`BUILD_INFO.txt`).
  Clés Jancar : `cpu_config=` (voir §7.1, rien à faire), `usbo=` / `usb1=` vitesse, `usb0=` / `usb1=dvre` mode DVR
  (pas encore géré, [MISSING.md](MISSING.md)).

## 3. Arbre source

Assemblage détaillé : [TREE.md](TREE.md). Résumé :

| Partie | Origine |
|---|---|
| Cœur, cadre MediaTek ALPS O1 3.18.79 | obraxys/kernel_3.18.79 `c1cd3e25b` (MT6580, Cortex-A7 32 bits) |
| Plateforme MT8127 (378 fichiers) | Iscle/android_kernel_autochips_ac8227l |
| Pilotes Autochips `drivers/misc/autochips/` | dépôt LibreHU AC8257 4.9, remis en API 3.18 |
| Pilotes Jancar `drivers/misc/jancar/` | reconstruits depuis le `vmlinux` stock (infos de débogage + désassemblage) |
| Outils LibreHU `drivers/misc/librehu/` | portage ARM32 des outils de mise au point de l'AC8257 |
| Mali-450 r8p0 + colle `platform/mt8127` | noyau BQ Aquaris M10 3.18 (GPL), comparé au binaire stock |
| Remplaçants faibles `drivers/misc/mediatek/mt8127_stubs.c` | LibreHU (batterie, chargeur, GIC, décodeur) |
| Images et ramdisks stock `tools/ac8227l/` | LibreHU ; ramdisks V1.1.21R7 publiés avec l'accord du propriétaire |

Depuis la bascule (`246ea1132`), LibreHU a modifié ou ajouté **274 fichiers** (+55 621 / −458 lignes, hors
`docs/`). Répartition au 12/12/2026 : pilotes Autochips (116 fichiers), tactile (25), affichage et LCM (12), GPU (11), USB / CarPlay
(10), caméra (9), son (8 + 4 pour le TDA7729), Jancar (8), outils et CI (9), MMC (5), divers cœur (`mm/`, `fs/`,
`include/`, `scripts/`).

## 4. Compilation et CI

Détail : [BUILD.md](BUILD.md).

- **Chaîne** : AOSP GCC 4.9 `arm-linux-androideabi` (miroir LineageOS `0e7d16580dd5`). Le stock est compilé avec
  Linaro GCC 6.3.1 ; peu importe pour les modules stock tant que les CRC des symboles sont égaux (§4.2).
- **Commandes** : `make O=out ARCH=arm SUBARCH=arm TARGET_ARCH=arm CROSS_COMPILE=arm-linux-androideabi-
  ac8227l_defconfig`, puis la même ligne avec `HOSTCC="gcc -fcommon" -j"$(nproc)"`. La CI compile avec `-k`.
- **CI** (`.github/workflows/build.yml`) : à chaque push sur `main` sauf `*.md` / `docs/` et les commits
  `[skip ci]` ; `concurrency` par branche, un nouveau push attend la fin du build en cours (coupé pendant l'envoi, il
  laisserait des fichiers de deux noyaux dans la pré-version). Machine `ubuntu-24.04`. `ccache` gardé d'un build à l'autre.
  Le numéro de build **rN** est le `run_number` GitHub Actions. Durée ≈ 5 min, moins quand peu de fichiers ont changé.
- **Sorties** (artefact + pré-version `latest-main`) : `zImage`, `zImage-dtb`, `config`, `System.map`,
  `Module.symvers`, `build.log`, `BUILD_INFO.txt` (sha256 de chaque fichier, ligne `recovery_test cmdline append`),
  `boot_bootmenu_ac8227l.img` (seule image boot depuis le 13/12/2026), `recovery_ac8227l.img`,
  `recovery_test_ac8227l.img` (16 Mio chacune).
- **Échec** : `errors.txt` dans l'artefact `build-log-<sha>`.

### 4.1 Avertissements bloquants
`sound/soc/mediatek/mt8127/` compile avec `-Werror` (variable inutilisée = échec). Le reste de
`drivers/misc/mediatek/` n'a pas `-Werror` (`subdir-ccflags-y += -Werror` commenté par MediaTek).

### 4.2 Vérification de chaque build (avant de le proposer à l'essai)
Les modules stock de `/vendor/lib/modules` (`wmt_drv.ko`, `wmt_chrdev_wifi.ko`, `wlan_drv_gen2.ko`, `bt_drv.ko`,
`gps_drv.ko`, `fmradio_drv.ko`) sont compilés avec `MODVERSIONS` contre le noyau stock. Ils ne se chargent que si :
- `module_layout` vaut **`0xad738591`** dans `Module.symvers` (comme le stock) ;
- chaque symbole qu'ils importent a le même CRC (573 symboles comparés depuis r36 ; **0 écart depuis r39**, de
  nouveau 0 depuis r57) ;
- le vermagic est `3.18.79+ SMP preempt mod_unload modversions ARMv7`.
Contrôle à chaque build : comparer le `Module.symvers` du build avec celui du build précédent (0 CRC changé
attendu) et vérifier `module_layout`. Ce qui change les CRC : la structure d'un type atteint par un symbole exporté
(`BLK_DEV_BSG`, `DEBUG_BUGVERBOSE`, champs Autochips de `super_block`, `mmc_card`, `mmc_host`, `mmc_host_ops`).

## 5. Configuration (`arch/arm/configs/ac8227l_defconfig`)

Base : configuration du noyau stock (`IKCONFIG` de JCAC10003 V1.1.80R6) reprise par Iscle avec la plateforme
`mt8127`. Changements LibreHU, avec la raison :

| Option | Valeur | Pourquoi |
|---|---|---|
| `CUSTOM_KERNEL_LCM` / `LCM_WIDTH` / `LCM_HEIGHT` | `nt35532_fhd_dsi_vdo_truly cpt_1024_lvds`, 1024, 600 | les deux pilotes du stock, dans son ordre (`lcm_index=0` MIPI, `1` LVDS) |
| `CUSTOM_KERNEL_IMGSENSOR` | `tp9950_yuv` | décodeur de la caméra de recul |
| `MTK_GPU_SUPPORT` | y | Mali-450 (r50) |
| `MTK_IMGSENSOR` | y | caméra |
| `MTK_VIDEOCODEC_DRIVER` | y | `/dev/Vcodec` : encodeur / décodeurs matériels OMX (scrcpy) — r59 |
| `MTK_BTCVSD` | y | `/dev/ebc`, son des appels Bluetooth du HAL stock — r63 |
| `MTK_USBFSH` | n | `musbfsh_core.h` absent : 2e port USB à porter |
| `MTK_CONN_MD`, `MTK_CONN_LTE_IDC_SUPPORT` | n | pas de modem (le stock aussi) |
| `ATC_SOLUTION`, `ATC_LIB_OSAL`, `ATC_BOOT_STATE`, `ATC_ARM2_LOG`, `ATC_METAZONE`, `ATC_DUALARM`, `ATC_AVIN`, `ATC_BACKCAR`, `ATC_TVD`, `ATC_WCH`, `ATC_DI`, `ATC_NR` | y | pilotes Autochips du stock |
| `ATC_CARPLAY_FEATURE` | y | CarPlay (bascule de rôle USB, iAP2, NCM) |
| `JANCAR_SOLUTION`, `JANCAR_GPIOS`, `JANCAR_IR_TV`, `JANCAR_MFI_ENCRYPT` | y | pilotes Jancar reconstruits |
| `AC8227L_BRINGUP`, `AC8227L_BRINGUP_PANIC_SECS=150`, `AC8227L_EARLY_PSTORE_CONSOLE` | y | outils d'essai, inactifs sans `ac8227l_bringup.enable=1` |
| `MMC_ATC_STOCK_ABI` | y | champs Autochips de `mmc_card` / `mmc_host` / `mmc_host_ops` : mêmes CRC que le stock |
| `TOUCHSCREEN_MTK_FOCALTECH_TS` | y | autre dalle tactile possible |
| `SND_SOC_TDA7729` | y | processeur audio TDA7729 |
| `USB_NET_RNDIS_HOST` | y | partage de connexion USB d'un téléphone Android, comme le stock |
| `MEDIA_RC_SUPPORT`, `RC_CORE`, `RC_MAP`, `RC_DECODERS`, décodeurs NEC / RC5 / RC6 / JVC / Sony / Sanyo / Sharp / XMP, `RC_DEVICES`, `IR_GPIO_CIR`, `VIDEO_IR_I2C` | y | télécommande IR, comme le stock |
| `IR_MCE_KBD_DECODER` | **n** | crée « MCE IR Keyboard/Mouse (gpio-rc-recv) », clavier alphabétique pour Android : le clavier virtuel restait caché (logs r60). Même correctif que l'AC8257 |
| `LOCALVERSION_AUTO` | n | vermagic `3.18.79+` sans suffixe `-g<sha>` |
| `ARM_PATCH_PHYS_VIRT` | n | pas de `p2v8` dans le vermagic, comme le stock |
| `ARM_UNWIND` | n | pointeurs de cadre comme le stock |
| `SLUB_DEBUG`, `DEBUG_PREEMPT` | n | comme le stock |
| `DEVMEM`, `DEVKMEM`, `USELIB`, `INET_LRO` | n | exigé par `android-base.cfg` d'Android 8.1 |
| `VT`, `SERIO`, `INPUT_MOUSE`, `INPUT_MOUSEDEV`, `KEYBOARD_ATKBD` | n | comme le stock |
| `CORE_DUMP_DEFAULT_ELF_HEADERS` | n | comme le stock |
| `BLK_DEV_BSG` | **n** | change le type d'un champ atteint par `cdev_add`… : CRC différents, modules stock refusés |
| `DEBUG_BUGVERBOSE` | **n** | change le CRC de presque tous les symboles (`module_layout` d'abord). Remis par erreur le 08/12, recoupé en r57 |
| `ZSMALLOC` | y | zram |

Audit complet contre Android O-MR1 et le stock : [AUDIT.md](AUDIT.md).

## 6. Device tree

DTB ajouté au noyau : `arch/arm/boot/dts/ac8227l_dtbo.dts` (inclut `mt8127.dts`) ; le LK lui applique l'ODMDTBO
stock. Règles :
- **Compatibles stock d'abord** : quand le stock nomme un bloc `mediatek,ac8227l-*`, le nœud porte ce nom en
  premier (le pilote stock ou un module stock le cherche) puis le nom `mediatek,mt8127-*` : `consys`
  (`mediatek,ac8227l-consys`, seul nom que cherche `wmt_drv.ko`), UART (`mediatek,ac8227l-uart`), cpufreq
  (`mediatek,ac8227l-cpufreq`, nœud sous `/odm`), tactile (`mediatek,ac8227l-touch`), MFG / scpsys du Mali.
- **`/reserved-memory`** : carte du firmware JCAC10003 (V1.1.80R6 = V1.1.21R7). Noms jamais changés (preloader).
  Les 4 tampons d'affichage de l'ARM2 (`arm2_backcar_ui@94500000`…) sont mappés 1:1 dans le M4U par `mtkfb` (r52).
- **Nœuds `fstab` / `odm`** : cibles de l'ODMDTBO ; sans eux Android ne monte pas `/system`.
- Comparé au DT d'une unité stock en marche le 07/12/2026 ([AUTOCHIPS.md](AUTOCHIPS.md#device-tree)).

Nœuds ajoutés ou changés par LibreHU (principaux) : `atc-framebuffer` (base / taille du tampon d'écran lus par
`mtkfb`), `/odm/mtcpufreq`, `consys`, UART, nœuds Autochips (`autochips,dualarm-dev`, `autochips,metazone`,
`atc,tvd`, `Autochips,*`), `gpio_ioctl` Jancar (`ac8227l_pin_N`), `jancar,mfi_encrypt`, `gpio-ir-receiver`,
`btcvsd@18000000` (`mediatek,mt8127-audio_bt_cvsd`, `mediatek,audio_bt_cvsd`), `adau1701` (cible ODMDTBO d'une
autre version), **`mediatek,mt8127-soc-dl2-pcm@11220000`** (r63).

## 7. Sous-systèmes

Colonnes : **Source** (fichiers), **Interface** (ce qu'Android voit), **Stock** (comparaison), **État**
(« OK rN » = vérifié sur l'unité avec le build rN ; « à essayer »).

### 7.1 CPU, fréquence, température, ordonnanceur

| Élément | Détail |
|---|---|
| cpufreq | `drivers/misc/mediatek/base/power/mt8127/mt_cpufreq.c` ; compatible `mediatek,ac8227l-cpufreq` ajouté, nœud `/odm/mtcpufreq` (r48 : l'ODMDTBO renumérote les régulateurs MT6323, l'ancien nœud pointait vers un phandle disparu → `BUG` `mt_cpufreq.c:925`). `/proc/cpufreq/` (`cpufreq_debug`, `cpufreq_state`, `cpufreq_ptpod_freq_volt`…). **OK r48+** (1,3 GHz, `interactive`) |
| Thermique | `drivers/misc/mediatek/thermal/` : erreurs de lecture remontées, zone mal enregistrée nettoyée (PR #9, #10). `/proc/driver/thermal/`. Pas de zone batterie depuis r64 (`3110c2f9c`), comme le stock (aucun code `mtktsbattery` dans son `vmlinux`) : avant, `read_tbat_value()` écrivait « E_WF: read_tbat_value doesn't exist » toutes les 5 s |
| `rq_stats` | pas de lecture d'une politique cpufreq absente ni de division par zéro (PR #11) |
| `cpu_config=` | **rien à faire** : chez le stock, `cpu_config=on` fait seulement croire à 8 CPU (`register_cpu_fake`, `cpus` lu « 0-7 ») ; le LK de l'unité passe `cpu_config=off` |

### 7.2 PMIC, horloges, domaines d'alimentation

| Élément | Détail |
|---|---|
| PMIC | `drivers/mfd/mt6397-core.c` : MT6350 (`0x1050`, `0x2050`) traité comme MT6323 (`0x23`), enregistrement en `arch_initcall`, pas d'`irq_domain_remove(NULL)` (r45 → r47). `drivers/misc/mediatek/power/mt8127/pmic_mt6323.c` : IRQ gardée dans l'état privé (PR #3). **OK r47+** |
| Horloges | `drivers/clk/mediatek/` ; `clk_ignore_unused` sur la ligne de commande (horloges laissées par le LK pour l'écran) |
| Domaines | `drivers/soc/mediatek/mtk-scpsys-mt8127.c` : `conn`, `disp`, `isp`, `mfg`, `vdec`, **`vdi`** (domaine stock ajouté pour les pilotes Autochips) |
| SMI | garde si la variante manque, runtime PM équilibré (PR #4, #8) ; repères de mise au point r53-r55 |

### 7.3 Mémoire

| Élément | Détail |
|---|---|
| Réserves | `mm/memblock.c` : `free_memblock_runtime`, libération des réserves de recul après la main de l'ARM2, comme le stock |
| M4U | tampons ARM2 mappés 1:1 (`disphal_config_m4u_table`) pour que l'OVL puisse les lire (r51 : fautes M4U `DISP_OVL_0` → reset watchdog ; corrigé r52) |
| `mm/page_alloc.c` | seuils de journalisation des allocations (`dump_order_threshold`, `log_order_threshold`) |
| zram | `ZSMALLOC=y` |

### 7.4 Affichage et rétroéclairage

| Élément | Détail |
|---|---|
| LCM | `drivers/misc/mediatek/lcm/cpt_1024_lvds/` reconstruit du stock, 1024 × 600 LVDS, réglages VESA / JEIDA lus en MetaZone si présents, sinon défaut ; `drivers/misc/mediatek/lcm/nt35532_fhd_dsi_vdo_truly/` reconstruit du stock (16/12/2026), MIPI DSI, réglages et table d'init lus en MetaZone |
| `mtkfb` | `drivers/misc/mediatek/video/mt8127/videox/mtkfb.c` : base et taille du tampon lues dans le nœud `atc-framebuffer` (pas d'`atag,videolfb` du LK), `__va()` comme le stock (r49 → r50) ; tampons ARM2 dans le M4U (r52) ; messages d'affichage de l'ARM2 transmis (IRQ ARM2) |
| Rétroéclairage | `drivers/leds/` : plage Jancar lue en MetaZone (`0x101D7` = marque `0x51525354`, `0x101D8` = haut, `0x101D9` = bas) ; luminosité = `bas + v × (haut − bas) / 255` ; sans marque 0 à 202 comme le stock ; attributs `min_brightness` / `max_brightness` (pourcentages de `jac_settings.json`). **OK r56** |
| ioctl | `MTKFB_GET_CHANGED_MODE` = `0x80014fcc` (`_IOR('O', 204, 1 octet)`, r64, `5c91b4f39`) : lu plusieurs fois par seconde par `composer@2.1` stock ; le `mtkfb_ioctl` stock renvoie l'octet `changedMode`. Avant r64 : « Not support » à chaque appel (~4 600 fois en 7 min sous r60). Commandes stock 200 à 205 (`0x4fc8`-`0x4fcd`) = chemin de l'écran arrière (`rear_disp_open`, `rear_disp_close`, `displayPathSwitchMode`) : pas encore portées, `changedMode` reste 0 |
| État | **écran OK r51+, image normale r56+** |

### 7.5 GPU

| Élément | Détail |
|---|---|
| Pilote | `drivers/misc/mediatek/gpu/gpu_mali/mali_utgard/mali/mali_r8p0-00dev0/` + `platform/mt8127/` (`platform_pmm.c` : compatibles `mediatek,ac8227l-mfg` / `-scpsys` et `mediatek,mt8127-*`) ; GED `drivers/misc/mediatek/gpu/ged/` |
| Corrections | probe différé (`-EPROBE_DEFER`) tant que le pilote MFG n'est pas prêt, `late_initcall` comme le stock (r50 → r51) ; ressources limitées à **PP0 + PP1** comme le GPU stock à 2 cœurs (PP2 faisait l'assertion `mali_mmu_raw_reset()`, r56) ; parent de `mfg_sel` gardé allumé avant `clk_set_parent` (r54) |
| Interface | `/dev/mali`, `/sys/module/mali/parameters/*` |
| État | **OK r56** (SurfaceFlinger, interface Android). Écart restant : `/sys/module/ged/parameters/gx_top_app_pid` absent (avertissement `libPerfService`) |

### 7.6 Ports série

| Port | Usage | Détail |
|---|---|---|
| `ttyMT0` | console du LK (`console=ttyMT0,921600n1`) | coupée dans les images de test (`librehu_mute_uart_console`) : la console UART bloquait le CPU IRQ coupées (r52-r53) |
| `ttyMT1` | MCU (115200, JAC_V1) | **OK r58** |
| `ttyMT2` | boîtier CAN | idem |
| Pilote | `drivers/misc/mediatek/uart/` : compatibles `mediatek,ac8227l-uart` et `mediatek,mt8127-uart` (r48 → r49 : sans ça, « ttyMT driver does not set tty->port ») ; **aucun port en DMA VFIFO ni contrôle de flux matériel**, comme `mtk_uart_default_settings` du stock (r58 ; avant, `ttyMT1` ne recevait rien) ; `dump_uart_reg` lit le vrai tableau (PR #5) |

### 7.7 eMMC et partitions

| Élément | Détail |
|---|---|
| Hôte | `11230000.mmc` ; chemin Android `/dev/block/platform/soc/11230000.mmc/by-name/<NOM>` |
| ABI stock | `MMC_ATC_STOCK_ABI` : champs Autochips de `mmc_card`, `mmc_host`, `mmc_host_ops` (CRC) |
| Bloc | `drivers/mmc/card/block.c` : variables de réserve PMT sautées avec le schéma GPT (r8) ; veille rapide de la carte SD (`a44dcfd52`) |
| Non fait | protection d'écriture logicielle `sw_wp_en` du stock (`/sys/kernel/debug/mmc0/sw_wp_en`) : seul le champ existe ; notre noyau laisse tout écrire |

### 7.8 USB et CarPlay

| Élément | Détail |
|---|---|
| Port 1 (MUSB) | `drivers/misc/mediatek/usb20/` : hôte / périphérique, IDDIG sans état pinctrl géré (PR #13, `1e8738bec`) ; attributs `mode`, `vbus`, `portmode`, `cmode`… |
| CarPlay partie 1 | `usb20/mt8127/carplay.c` : bascule de rôle pour l'iPhone, `/sys/class/carplay/*` (`role`, `carplayconnectstatus`, `carplayenablestatus`), crochets de session MUSB, `/sys/atc2ctl` |
| CarPlay partie 2 | `drivers/usb/gadget/function/f_iap2.c` (`/dev/iAP2Dev`, classe `carplay_gadget_iap2`), `f_ncm.c` (classe `carplay_gadget_ncm`), `android.c` (fonctions `iap2`, `ncm`), rôle forcé (`a_host` / `b_peripheral`), `/sys/class/dual_role_usb/otg` |
| Non fait | 2e port USB (`mediatek,ac8227l-usb11`, pilote `usb21` / `h_musb_*`, `MTK_USBFSH`), mode DVR (`usb0=dvre`), PCM d'appel CarPlay ([CARPLAY.md](CARPLAY.md)) |
| État | port 1 utilisé par adb : **OK** ; CarPlay à essayer |

### 7.9 Tactile

| Élément | Détail |
|---|---|
| Pilotes | `drivers/input/touchscreen/mediatek/GT928/` (Goodix GT9xx de Jancar), `focaltech_touch/` ; `mtk_tpd.c` : compatible `mediatek,ac8227l-touch`, nouvelle tentative à l'allumage de l'écran |
| Calibration | attribut `gt9xx_props`, `tpd_refresh_rate` ; `pointercal.xml` côté Android ([TOUCH.md](TOUCH.md)) |
| `/proc/gt9xx_disabletp` | (r63) 0666 ; écrire `0` normal, `1` un appui à gauche de `abs_x_max` envoie la touche `0x2a0` (réveil) au lieu du toucher, `2` ou plus toucher ignoré ; lire donne la valeur ; veille → 1, réveil → 0 ; comme le stock |
| État | **OK r56** ; `gt9xx_disabletp` à essayer |

### 7.10 Télécommande IR

`gpio-ir-receiver` (`IR_GPIO_CIR`), décodeurs du stock, keymap `rc-jancar` (NEC) ; `drivers/misc/jancar/ir_tv/`
(`/dev/ir_tv`, sortie IR filaire, `GPIO_SET_TIME` global comme le stock). Depuis r63 : plus de décodeur clavier MCE
(faux clavier physique, §5). Après r60, `dumpsys input` doit montrer `gpio_ir_recv` et plus de « MCE IR
Keyboard/Mouse ».

### 7.11 Son

| Élément | Détail |
|---|---|
| Carte | `mt-snd-card` (`sound/soc/mediatek/mt8127/mt_soc_machine.c`) |
| PCM (liens DAI, dans l'ordre) | `MultiMedia1` (DL1, lecture), `MultiMedia2` (UL1, capture), `HDMI_OUT`, `ULDLOOPBACK`, `I2S0OUTPUT`, `I2S0DL1OUTPUT`, `DL1AWBCAPTURE`, `VOIP_CALL_BT_PLAYBACK`, `VOIP_CALL_BT_CAPTURE`, `I2S0_AWB_CAPTURE`, `PLATOFRM_CONTROL` (routage), `FM_I2S_RX_Playback`, `FM_I2S_RX_Capture`, **`MultiMedia_DL2`** (r63). Stock : 15 PCM ; manque encore `Carplay_Voice_Call_Playback` |
| DL2 (`mt_soc_pcm_dl2.c`, r63) | flux `MultiMedia2_PLayback` ; tampon 16 Kio en DRAM ; connexions I07 / I08 → O03 / O04 (DAC) et O00 / O01 (2e sortie I2S) ; préparation : format O03 / O04 (24 bits pour des échantillons 32 bits), 2e I2S (`AFE_I2S_CON3 = indice_débit << 8 \| 0xb`), sortie DAC I2S, compteur et débit de l'IRQ1 ; IRQ1 partagée avec DL1 (chaque flux ne coupe l'IRQ1 que si l'autre est arrêté ; le gestionnaire d'IRQ sert DL2 sur IRQ1 comme `mt_afe_irq_handler` du stock). DAI CPU `mt8127-soc-dl2dai-driver`, DAI codec `mt8127-soc-codec-tx-dai2`, nœud DT `mediatek,mt8127-soc-dl2-pcm`. Lien ajouté **en dernier** : les numéros des PCM existants ne bougent pas |
| BT CVSD (`drivers/misc/mediatek/btcvsd/`, r63) | `/dev/ebc` (périphérique misc), son SCO / CVSD des appels Bluetooth pour le HAL stock ; DT `btcvsd@18000000` (registres INFRA `0x10001000`, PKV `0x18000000`, SRAM `0x18080000`, IRQ SPI 186) ; corrigé pour MT8127 : sans `<mach/irqs.h>`, `struct time_buffer_info` ajoutée (r61), définitions de l'en-tête en `static` (conflit `infra_base` avec `i2c-mtk.c`, r62) |
| TDA7729 | `sound/soc/codecs/tda7729.c` (comportement stock AC8227L) |
| État | carte son chargée et utilisée par le HAL stock (r56+), sorties pas encore vérifiées une par une ; DL2 et `/dev/ebc` à essayer : `cat /proc/asound/pcm` (14 lignes attendues), `ls -l /dev/ebc` |

### 7.12 Vidéo et caméra

| Élément | Détail |
|---|---|
| Codec vidéo | `drivers/misc/mediatek/videocodec/` : `/dev/Vcodec` pour l'OMX MTK (encodeur H.264, décodeurs). Sans lui, scrcpy plantait (`IllegalStateException` dans `MediaCodec.dequeueOutputBuffer`). r59+ ; sous r60, l'encodeur tourne (`MtkOmxVencEncod` actif 3 min, un seul `EncHWLockEvent TimeOut` au premier verrou) |
| Caméra de recul | `drivers/misc/mediatek/imgsensor/src/mt8127/tp9950_yuv/` : `/proc/Backcar_Display_effect`, `/proc/camera_resolution`, paramètre `tp9950_cam_fmt` ([CAMERA.md](CAMERA.md)) ; à essayer |
| Chemin Autochips | `tvd`, `wch`, `di`, `nr`, `avin`, `backcar` (§7.15) ; côté Android du recul analogique : manque ([MISSING.md](MISSING.md)) |

### 7.13 Connectivité (Wi-Fi, Bluetooth, GPS, FM)

Modules stock de `/vendor/lib/modules`, chargés tels quels : `wmt_drv`, `wmt_chrdev_wifi`, `wlan_drv_gen2`,
`bt_drv`, `gps_drv`, `fmradio_drv` (`lsmod` r60). Conditions : §4.2 et nœud `consys` au nom stock. Le chargement
direct des micrologiciels (`WIFI_RAM_CODE_*`, `ROMv*_patch`) échoue puis passe par le chargeur de l'espace
utilisateur, comme prévu. **Wi-Fi et BT OK r58** ; GPS : `mnld` dialogue avec la puce (r60), position pas encore
vérifiée ; l'appli `gps_controlller` ne peut pas lire `/sys/class/gpsdrv/gps/state` (créé par le module stock
`gps_drv.ko`, droits à comparer avec le stock) ; FM pas encore vérifiée.

### 7.14 Jancar

| Pilote | Interface | Détail |
|---|---|---|
| `gpios` | `/dev/gpios_ioctl` (ioctl `0x6b01` / `0x6b00`), `/proc/jancar/app_mute`, LED | broches du nœud `gpio_ioctl` stock |
| `ir_tv` | `/dev/ir_tv` | sortie IR filaire |
| `mfi_encrypt` | `/proc/mfi_encrypt` | vérification de la puce anti-copie Jancar (pas la puce MFi d'Apple) |
| Identifiant de carte (`mt_auxadc.c`, r60) | `/sys/devices/virtual/mtk-adc-cali/mtk-adc-cali/jancar_board_id` (0444), `jancar_board_adc` (0444), `jancar_aux` (0664) | canaux AUXADC 14 et 15 comparés à une table de 129 cartes (`A0_____` … `G0_ADCU`), tolérance ±0x88, première trouvée ; « 00_NULL » si aucune, « NULL » si l'ADC échoue ; `jancar_aux` : écrire un canal 0..15, lire `"%d.%d\n"`. Sous r60, lu par `thermal_manager` au démarrage |

### 7.15 Autochips

Détail complet, origine, adaptations et parties manquantes : [AUTOCHIPS.md](AUTOCHIPS.md).

| Pilote | Interface |
|---|---|
| `dualarm` | `autochips,dualarm-dev` : lien avec l'ARM2 (recul rapide) |
| `metazone` | `/dev/mtz`, `autochips,metazone` : magasin de réglages Autochips (partition `METAZONE`) |
| `arm2_log` | `/proc/arm2_log`, `/proc/last_arm2_log` |
| `boot_state` | attribut `state`, paramètre `resume_end_ms` |
| `backcar` | `backcar-dev` |
| `avin` | `/proc/driver/dump_mem`, paramètres `log_debug`, `vss_aee_debug` |
| `tvd` | `Autochips,tv-decoder` / `atc,tvd`, `/proc/driver/tvd_reg` |
| `wch` | `/proc/driver/wch_misc`, `/proc/driver/wch_reg`, attributs `wch`, `wch_dump_buffer`, `wchloglevel` |
| `di` | `Autochips,de-interlance`, attributs `di4dump`, `di4file` |
| `nr` | `Autochips,noisereduce`, attributs `nr4bypass`, `nr4level`, `nr4en3d`… ; debugfs `nr-debug` |
| `libosal` | `osaldev` |

**MetaZone** : la partition se lit par **`/dev/block/platform/soc/11230000.mmc/by-name/METAZONE`** (chemin du
stock) depuis r63 (`fe5447a4a`). Avant (r60), le pilote venu de l'AC8257 ouvrait `/dev/block/platform/bootdevice/by-name/metazone`,
qui n'existe pas ici : toute lecture échouait (« [MTZ] open … file error », « DW read … no data ») et les réglages
lus en MetaZone (plage de rétroéclairage, écran, compteur `0x101A2`) prenaient la valeur par défaut. Index connus :
`0x101A2` compteur vers le recovery, `0x101D7`-`0x101D9` plage de rétroéclairage.

### 7.16 TEE

`drivers/misc/mediatek/trustzone/` : appels au moniteur sécurisé en **SMC calling convention** (`r0 = 0x32000008`,
comme `tz_service_call` du stock). Avant (essai 1) : `mtee_probe` → `KREE_InitTZ()` = `0xFFFF1234` → `BUG()` à
0,27 s. **OK r45+**.

### 7.17 Journaux et outils d'essai (`drivers/misc/librehu/`)

| Élément | Détail |
|---|---|
| `ac8227l_bringup.c` | inactif sans `ac8227l_bringup.enable=1`. Actif : efface les 3 demandes de recovery du LK (RTC, MetaZone `0x101A2`, `MISC`) pour qu'un plantage finisse sur un démarrage stock qui garde le journal ; panique minutée à `panic_secs` (150 s) ; redémarrages demandés par Android changés en panique (`intercept_reboot`). Modes `retry=1` / `retry_secs`, `oneshot=1` |
| Paramètres | `/sys/module/ac8227l_bringup/parameters/` : `panic_secs` (écrire N, 0 = désarmé), `time_left` (lecture), `intercept_reboot`, `enable`, `retry`, `retry_secs`, `oneshot` |
| `early_pstore_console.c` | copie le journal dans la zone console de pstore dès `setup_arch()` (après `paging_init()`) ; inactif sans `enable=1` |
| Lecture après coup | `/proc/last_kmsg` (RAM console MTK), `/sys/fs/pstore/console-ramoops*` du démarrage stock suivant |

Désarmer la panique minutée pendant un essai :

```bash
adb shell "su -c 'echo 0 > /sys/module/ac8227l_bringup/parameters/panic_secs'"
```
```bash
adb shell "su -c 'cat /sys/module/ac8227l_bringup/parameters/time_left'"
```

### 7.18 KernelSU (`drivers/kernelsu/`)

Root appli par appli, crochets écrits à la main, une seule appli de gestion acceptée. Détail, origine et essais :
[KERNELSU.md](KERNELSU.md). **Pas essayé sur une unité.**

## 8. Interfaces créées ou changées par LibreHU (récapitulatif)

| Chemin | Pilote | Depuis |
|---|---|---|
| `/dev/Vcodec` | videocodec | r59 |
| `/dev/ebc` | btcvsd | r63 (à essayer) |
| `/dev/mtz` | metazone | r27 |
| `/dev/gpios_ioctl`, `/proc/jancar/app_mute` | jancar gpios | r29 |
| `/dev/ir_tv` | jancar ir_tv | r32 |
| `/proc/mfi_encrypt` | jancar mfi_encrypt | r33 |
| `/dev/iAP2Dev`, `/sys/class/carplay/*`, `/sys/atc2ctl`, `/sys/class/dual_role_usb/otg` | CarPlay | r34-r35 |
| `/proc/gt9xx_disabletp` | GT9xx | r63 (à essayer) |
| ioctl `MTKFB_GET_CHANGED_MODE` de `/dev/graphics/fb0` | mtkfb | r64 (à essayer) |
| `/sys/devices/virtual/mtk-adc-cali/mtk-adc-cali/jancar_board_id`, `jancar_board_adc`, `jancar_aux` | auxadc | r60 |
| `/sys/class/leds/lcd-backlight/min_brightness`, `max_brightness` | leds | r42 |
| `/proc/arm2_log`, `/proc/last_arm2_log` | arm2_log | r27 |
| `/proc/driver/tvd_reg`, `/proc/driver/wch_misc`, `/proc/driver/wch_reg`, `/proc/driver/dump_mem` | Autochips | r27 |
| `/proc/Backcar_Display_effect`, `/proc/camera_resolution` | tp9950_yuv | r10 |
| `/sys/module/ac8227l_bringup/parameters/*` | bring-up | r43 |
| PCM `MultiMedia2_PLayback` | DL2 | r63 (à essayer) |

## 9. Essayer un build sur l'unité

1. Télécharger `recovery_test_ac8227l.img` de la pré-version `latest-main` ; vérifier son sha256 dans
   `BUILD_INFO.txt`.
2. Le flasher dans **`RECOVERY`** seulement ; `BOOTIMG` reste stock (SP Flash Tool : jamais « Format All » ni
   « Firmware Upgrade » ; jamais écrire `vbmeta`).
3. Démarrer en recovery, désarmer la panique minutée (§7.17), puis vérifier ce que le build change.
4. Récupérer `dmesg`, `logcat`, `dumpsys input`, `/proc/asound/pcm`… ; après un plantage, `/proc/last_kmsg` et
   `/sys/fs/pstore/` du démarrage stock suivant.

Contrôles utiles :

```bash
adb shell "su -c 'cat /proc/asound/pcm; ls -l /dev/ebc /dev/Vcodec /proc/gt9xx_disabletp'"
```
```bash
adb shell "su -c 'cat /sys/devices/virtual/mtk-adc-cali/mtk-adc-cali/jancar_board_id; dmesg | grep -i MTZ'"
```
```bash
adb shell dumpsys input | grep -i "keyboardtype\|Device [0-9]"
```

## 10. Problèmes connus (12/12/2026)

| Problème | État |
|---|---|
| Faux clavier physique (« MCE IR Keyboard/Mouse ») | corrigé (`fbaddb01e`, build r63), à vérifier |
| MetaZone illisible (mauvais chemin) | corrigé (`fe5447a4a`, build r63), à vérifier |
| Avertissement `libPerfService` : `/sys/module/ged/parameters/gx_top_app_pid`, `/proc/driver/thermal/ta_fg_pid` absents | sans effet visible ; à comparer au stock |
| `gps_controlller` : `/sys/class/gpsdrv/gps/state` refusé | module stock ; à comparer au stock |
| Horloge de l'unité en 2024 au démarrage (pas de réseau) | hors noyau |
| Pas de 2e port USB, de mode DVR, de sortie CVBS, de recul analogique côté Android, de PCM CarPlay | [MISSING.md](MISSING.md) |
