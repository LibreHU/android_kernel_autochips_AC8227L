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

## Images de démarrage (à venir)
Comme sur l'AC8257 : `boot` (noyau + ramdisk stock), `boot` avec boot menu, image de recovery de test. Paramètres
d'en-tête du boot.img stock (v0, page 2048, noyau `0x80008000`, ramdisk `0x84000000`, tags `0x86900000`) dans
[STOCK.md](STOCK.md).
