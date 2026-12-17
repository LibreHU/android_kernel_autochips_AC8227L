# Firmware stock AC8227L (`JCAC10003-OC2-V1.1.80R6` et `V1.1.21R7`)

Ce qu'on a lu dans le paquet de mise à jour Jancar (ACUPG) : boot.img, recovery.img, ODMDTBO, lk, data.7z, vmlinux
stock. Les fichiers eux-mêmes ne sont pas dans ce dépôt.

## Noyau
- `Linux version 3.18.79+ (jac0416@jacxp) (gcc version 6.3.1 20170404 (Linaro GCC 6.3-2017.05))`.
- Config : `IKCONFIG` du noyau stock (base de `ac8227l_defconfig`).
- Les informations de débogage du `vmlinux` stock donnent la liste des fichiers compilés, dont :
  - `drivers/misc/autochips/` : `arm2_log`, `avin`, `backcar`, `boot_state`, `di/{di,pmx,vdp}`, `dualarm`,
    `libosal`, `nr/AC8227L`, `tvd`, `wch` (même organisation que le dépôt AC8257 4.9) ;
  - `drivers/misc/jancar/` : `gpios`, `ir_tv`, `mfi_encrypt` ;
  - `drivers/misc/mediatek/*/ac8227l` : mêmes dossiers de plateforme que les `mt8127` de cet arbre (dramc, emi_bwl,
    freqhopping, jpeg, leds, m4u, pmic_wrap, power, pwm, thermal, uart, usb20, usb21, vibrator, video, videocodec),
    plus `tve`, `metazone`, `lcm/CPT_1024_LVDS` ;
  - `sound/soc/mediatek/ac8227l/`, codecs `tda7729` et `mt6392-codec` ;
  - `drivers/clk/mediatek/clk-ac8227l.c`, `drivers/clocksource/arch_timer_ac8227l.c` ;
  - tactile : GT928 (`TOUCHSCREEN_MTK_GT928`), focaltech, hyn, jadard, synaptics_dsx.
- Connectivité en modules hors arbre `3.18.79+ SMP preempt mod_unload modversions ARMv7` : `wmt_drv.ko`,
  `wmt_chrdev_wifi.ko`, `wlan_drv_gen2.ko`, `bt_drv.ko`, `gps_drv.ko`, `fmradio_drv.ko`.

## ProjectConfig (extraits)
`MTK_PLATFORM = AC8227L`, `MTK_COMBO_CHIP = CONSYS_8127`, `MTK_BT_CHIP = MTK_CONSYS_AC8227L`,
`MTK_GPS_CHIP = MTK_GPS_AC8227L`, `MTK_FM_CHIP = MT6627_FM`, `CUSTOM_KERNEL_IMGSENSOR = tp9950_yuv`,
`MTK_TEE_SUPPORT = yes`, options `ATC_*` (démarrage rapide QB, CarPlay, protection en écriture…).

## boot.img
| Champ | Valeur |
|---|---|
| En-tête | Android v0, page 2048 |
| Noyau | 6 196 098 octets, chargé en `0x80008000` (zImage + DTB ajouté) |
| Ramdisk | 1 029 812 octets (gzip, cpio), chargé en `0x84000000` |
| Second | vide, adresse `0x80f00000` |
| Tags | `0x86900000` |
| Ligne de commande | `buildvariant=user` |
| `os_version` | 12.0.0, correctif 2021-10 : **faux** ; `build.prop` dit SDK 27 (Android 8.1) avec `ro.build.version.release=12` |

### Ramdisk
- Racine complète Android 8.1 (pas de system-as-root), `init` statique (1 Mio), `sbin/charger`.
- `init.rc` importe `/init.environ.rc`, `/init.usb.rc`, `/vendor/etc/init/hw/init.${ro.hardware}.rc`,
  `/init.usb.configfs.rc`, `/init.${ro.zygote}.rc` (`zygote32`), `/vendor/etc/init/init.jancar.rc`.
- `fstab.enableswap` : zram de 1 Gio. Aucun autre fstab dans le ramdisk.

### Montage de system et vendor
Montage précoce par le **fstab du device tree**. Le DT du boot.img a un nœud `firmware/android/fstab` vide ; c'est
la surcouche **ODMDTBO** (fragment 8) qui le remplit :

| Point | Bloc | Type | Options |
|---|---|---|---|
| `/system` | `/dev/block/platform/soc/11230000.mmc/by-name/ANDROID` | ext4 | `ro`, `wait` |
| `/vendor` | `/dev/block/platform/soc/11230000.mmc/by-name/VENDOR` | ext4 | `ro`, `wait` |

Conséquences pour notre noyau : l'eMMC doit apparaître comme `soc/11230000.mmc` ; **pas de `verify`** dans les
options, donc pas de dm-verity sur system / vendor.

## Device tree
Le DT stock renomme chaque bloc MT8127 en `mediatek,ac8227l-*` et ajoute : `atc,metazone`, `atc,metazone-mem`,
`mediatek,ac8227l-backcar`, `atc,tvd`, `Autochips,de-interlance`, `Autochips,noisereduce`, `Autochips,tve`,
`Autochips,writechannel`, `autochips,dualarm-dev`, `autochips,tda7729`, `autochips,xyaudio37xx`, sorties LVDS / TVE,
mémoire réservée (ARM2 en `0x90000000`, write channel `0x90200000`, réduction de bruit `0x91A00000`, metazone
`0x91E00000`… : carte complète et différences entre modèles dans [AUTOCHIPS.md](AUTOCHIPS.md) ; le preloader lit
ces nœuds par leur nom). Nœud `gpio_ioctl` (`mediatek,ac8227l-gpio-ioctl`, entrées `ac8227l_pin_N`), recul sur le GPIO 43 actif
bas. Surcouche ODMDTBO : processeur audio BD37534 sur `i2c0` en `0x40`, tactile, puce anti-copie Jancar `mfi_encrypt` (0x62, pas la puce Apple), touches, fstab.

## V1.1.21R7 (unité JCAC10003 du propriétaire du projet, 07/05/2024)

Sauvegarde eMMC complète de l'unité et dump à chaud du 07/12/2026. Les ramdisks de `boot` et `recovery` sont dans
`tools/ac8227l/stock/` (les images de test de la CI les utilisent depuis le 08/12/2026) ; le reste n'est pas dans
ce dépôt.

| Point | V1.1.21R7 | V1.1.80R6 |
|---|---|---|
| Build | 07/05/2024, `userdebug`, `test-keys` | 18/11/2025, `user`, `release-keys` |
| Ligne de commande du boot.img | `buildvariant=userdebug` | `buildvariant=user` |
| Config du noyau (`IKCONFIG`), DTB du zImage, ODMDTBO, ARM2 | identiques | identiques |
| `init.jancar.rc` | **dans le ramdisk** (`import /init.jancar.rc`) ; absent de `/vendor/etc/init` | `/vendor/etc/init/init.jancar.rc` |
| `ueventd.rc` du ramdisk | `/dev/input/*` en 0660 | `/dev/input/*` en 0664 |
| LK | même code ; `loglevel=4`, console série gardée | `loglevel=0`, `printk.disable_uart=1` |
| SELinux | permissif : le LK ajoute toujours `androidboot.selinux=permissive`, qu'`init` applique sur une ROM `userdebug` ([LK.md](LK.md)) | enforcing (ROM `user`) |

### Une image BOOTIMG pour les deux firmwares (r80)

Les deux archives de `tools/ac8227l/stock/` contiennent 31 et 30 entrées. **26 sont communes**
(contenu, type, droits, propriétaire, groupe et périphérique, hors numéros d’inode et dates).
Quatre fichiers ont le même chemin mais diffèrent. Le cinquième est propre au 21R7.

| Chemin | 21R7 | 80R6 |
|---|---|---|
| `/init` | 1 067 596 octets | 1 063 420 octets |
| `/sbin/charger` | 570 976 octets | 570 892 octets |
| `/init.rc` | importe `/init.jancar.rc` | importe `/vendor/etc/init/init.jancar.rc` |
| `/ueventd.rc` | entrées en 0660 | entrées en 0664 |
| `/init.jancar.rc` | 4 974 octets | absent du ramdisk |

Le vendor 21R7 ne fournit pas le script Jancar attendu par le ramdisk 80R6. Dans l’autre sens,
l’essai réussi sur la carte MIPI concernait **r78 avec son propre ramdisk 80R6**. Il ne valide
ni les anciennes images 21R7 de la CI ni la nouvelle sélection automatique.

Depuis r80, PID 1 monte temporairement la partition GPT `VENDOR` en ext4 en lecture seule
(`noload`, sans rejeu du journal, `nosuid,nodev,noexec`). Les deux UUID sont identiques.
Le menu vérifie `ro.board.platform=ac8227l`, puis `ro.vendor.build.date.utc` dans `build.prop`
et la présence de `etc/init/init.jancar.rc` sur cette partition.

| Profil | Date UTC du vendor | Script sur VENDOR | Repli si lecture impossible |
|---|---|---|---|
| 21R7 | `1715039846` | absent | `lcm_index=1` (LVDS, JAC_829C1) |
| 80R6 | `1763423794` | présent | `lcm_index=0` (MIPI, JAC_8229C2) |

La dalle ne renseigne le firmware que pour ces deux associations connues. Un vendor lisible
inconnu ou incohérent bloque Android. Si la lecture échoue et que le LK ne donne aucun indice
exploitable, Android reste également bloqué. Le menu reste disponible si l’écran fonctionne.
Après démontage, le menu rétablit les fichiers du profil dans le ramdisk en mémoire avant
d’exécuter `/init`. Le journal indique par exemple `bootmenu: ramdisk (VENDOR) 80R6`.
La sélection ne modifie aucune partition. Le fonctionnement de MISC pour les choix du menu
reste inchangé. Voir [BUILD.md](BUILD.md) pour la ligne de commande et les limites des tests.

Ligne de commande de l'unité (`/proc/cmdline`, numéro de série retiré) :

```
console=tty0 console=ttyMT0,921600n1 console=ttyS0,921600n1 root=/dev/ram androidboot.hardware=ac8227l
lcm_index=1 bus_width=0 display_bit=0 androidboot.verifiedbootstate=green buildvariant=userdebug
androidboot.selinux=permissive androidboot.veritymode=disabled cpu_config=off usbo=high usb1=high otg=dev
usb0=dvre usb1=dvre printk.disable_uart=0 loglevel=4 bootprof.pl_t=… bootprof.lk_t=… boot_reason=4
androidboot.serialno=… androidboot.bootreason=wdt_by_pass_pwk mrdump_ddrsv=no
```

| Clé (réglages Jancar passés par le LK) | Lue par (noyau stock) | Chez nous |
|---|---|---|
| `otg=dev` / `otg=host` | `dual_role_init` (`usb20/musb_core.c`) | fait (CarPlay partie 2) |
| `usb0=` / `usb1=` `dvre`, `dvrd`, `dvrn` (caméra USB : l'hôte ne coupe pas la caméra) | `musb_disable_disconnect_flag` (usb20), `h_musb_*` (usb11) | **pas porté** ([CARPLAY.md](CARPLAY.md)) |
| `usbo=` / `usb1=` `high`, `full`, `null` (vitesse des ports) | usb20 / usb11 (le noyau stock contient `usbo=full`, `usb1=full`) | **pas porté** : nos ports restent en haute vitesse, la valeur de l'unité |
| `cpu_config=off` | `jancar_setup_cpu_config` (`drivers/base/cpu.c`) | pas porté ([MISSING.md](MISSING.md)) ; `off` = pas de faux cœurs |
| `lcm_index=1`, `bus_width=0`, `display_bit=0` | affichage (le noyau stock contient `lcm_index=`) | `lcm_index=` lu depuis r69 ; deux pilotes depuis le 16/12/2026 (`0` = `nt35532_fhd_dsi_vdo_truly` MIPI, `1` = `cpt_1024_lvds`), comme le stock |

Le stock tape `usb1=` deux fois (vitesse puis mode DVR) : le noyau garde la dernière valeur lue par chaque pilote.

Partitions `boot` / `recovery` de la sauvegarde : l'image stock (identique à ce que rend `mkbootimg.py` avec
`--cmdline buildvariant=userdebug`), sa signature de 256 octets, puis des restes d'une image plus ancienne (la
partition n'est pas effacée à la mise à jour). `seccfg` est vide (jamais écrit) ; `secro` est rempli
(`AND_AC_REGION`, chiffré). L'état de verrouillage du LK reste donc à vérifier sur l'unité ([LK.md](LK.md)).

## LK
Voir [LK.md](LK.md) : en-tête `KERNEL` facultatif, ODMDTBO obligatoire sans erreur, démarrage vérifié, compteur
MetaZone `0x101A2` qui envoie en recovery après 5 démarrages, mise à jour par clé USB.
