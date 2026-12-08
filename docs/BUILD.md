# Compiler le noyau AC8227L

## CI
[`.github/workflows/build.yml`](../.github/workflows/build.yml), à chaque push sur `main` (sauf `*.md` et `docs/`),
ou à la main (`workflow_dispatch`).

1. Paquets hôte : `bc bison flex libssl-dev cpio device-tree-compiler`.
2. Chaîne : **AOSP GCC 4.9 `arm-linux-androideabi`** (miroir LineageOS, commit `0e7d16580dd5`), celle qu'ALPS O1
   utilise pour les noyaux 32 bits. Le stock est compilé avec Linaro GCC 6.3.1 (2017.05), que le serveur Linaro ne
   sert plus (`releases.linaro.org` renvoie vers une page de contact).
3. `make O=out ARCH=arm SUBARCH=arm TARGET_ARCH=arm CROSS_COMPILE=arm-linux-androideabi- ac8227l_defconfig`, puis
   la compilation avec `-k` (toutes les erreurs en une passe). En cas d'échec : `errors.txt` (lignes d'erreur triées)
   dans l'artefact `build-log-<sha>`, avec `build.log` et `.config`.
4. Sorties : `zImage-dtb` (ou `zImage`), `config`, `System.map`, `build.log`, `BUILD_INFO.txt`, en artefact et dans la
   pré-release `latest-main`.

`HOSTCC="gcc -fcommon"` : `scripts/dtc` de la 3.18 définit `yylloc` deux fois, ce que GCC ≥ 10 refuse à l'édition de
liens. `TARGET_ARCH=arm` est lu par certains Makefile MediaTek.

## En local
```bash
mkdir -p out
make O=out ARCH=arm SUBARCH=arm TARGET_ARCH=arm CROSS_COMPILE=arm-linux-androideabi- ac8227l_defconfig
make O=out ARCH=arm SUBARCH=arm TARGET_ARCH=arm CROSS_COMPILE=arm-linux-androideabi- HOSTCC="gcc -fcommon" -j"$(nproc)"
```

`drvgen` : aucun fichier DWS n'est fourni, la liste générée est vide (sans effet). `scripts/multiple_dtbo.py` (image
`odmdtbo.img`) tourne sous Python 2 et 3.

## Images de démarrage
`tools/ac8227l/mkbootimg.py` emballe le noyau comme le boot.img stock (en-tête v0, page 2048, noyau `0x80008000`,
ramdisk `0x84000000`, tags `0x86900000` ; `--cmdline` : `buildvariant=userdebug` en V1.1.21R7, `buildvariant=user`
en V1.1.80R6, valeur par défaut). Avec le noyau et le ramdisk stock, il redonne le boot.img et le recovery.img stock
à l'octet près (vérifié sur V1.1.80R6 et sur la sauvegarde V1.1.21R7 de l'unité JCAC10003), sauf leur signature
finale de 256 octets.

- **En-tête MediaTek du noyau** : comme le stock, le script place l'en-tête `KERNEL` de 512 octets (magic
  `0x58881688`, taille, nom, puis `0xff`) devant un `zImage-dtb` nu (`--no-mtk-header` pour s'en passer ; le LK
  stock démarre les deux). Le ramdisk n'en a pas, comme le stock.
- **Ramdisk** : celui du stock V1.1.21R7, octet pour octet (boot et recovery).
- **Signature** : les images stock finissent par 256 octets juste après la dernière page. Elle signe le contenu
  stock : la recopier sur une image modifiée ne sert à rien, et on n'a pas la clé pour en faire une. Nos images n'en
  ont pas (voir [LK.md](LK.md), « Démarrage vérifié »).

La CI ajoute `clk_ignore_unused` à la ligne de commande (`--cmdline-append`) : pour les premiers essais, le noyau
ne coupe pas les horloges qu'aucun pilote ne prend (celles de l'écran allumé par le LK, par exemple).

| Image (16 Mio, taille des partitions du scatter stock) | Contenu | Partition |
|---|---|---|
| `boot_ac8227l.img` | ce noyau + ramdisk Android stock V1.1.21R7 | `boot` |
| `recovery_test_ac8227l.img` | la même image | `recovery` : un plantage finit par un démarrage normal sur le noyau stock |
| `recovery_ac8227l.img` | ce noyau + ramdisk de recovery stock V1.1.21R7 | `recovery` |

Ramdisks : `tools/ac8227l/stock/`, publiés avec l'accord du propriétaire du projet. La CI prend ceux de
**V1.1.21R7** (unité JCAC10003 du propriétaire, `buildvariant=userdebug`) : le ramdisk V1.1.80R6 importe
`/vendor/etc/init/init.jancar.rc`, absent du vendor V1.1.21R7 ([STOCK.md](STOCK.md)). Boot menu : à venir.

`Module.symvers` est publié avec chaque build : il sert à vérifier que les modules stock de `/vendor/lib/modules`
(Wi-Fi, Bluetooth, GPS, FM, compilés avec `MODVERSIONS`) acceptent notre noyau (CRC des symboles, [AUDIT.md](AUDIT.md)).
Non testé ; voir les points à vérifier dans [STATUS.md](STATUS.md).
