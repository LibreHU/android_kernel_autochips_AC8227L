# Firmware stock AC8227L (`JCAC10003-OC2-V1.1.80R6`, 18/11/2025)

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

## LK
Voir [LK.md](LK.md) : en-tête `KERNEL` facultatif, ODMDTBO obligatoire sans erreur, démarrage vérifié, compteur
MetaZone `0x101A2` qui envoie en recovery après 5 démarrages, mise à jour par clé USB.
