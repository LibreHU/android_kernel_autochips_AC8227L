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
- **Ramdisk** de BOOTIMG commun aux deux versions depuis r80. Les deux images de recovery restent en 21R7.
- **Signature** : les images stock finissent par 256 octets juste après la dernière page. Elle signe le contenu
  stock : la recopier sur une image modifiée ne sert à rien, et on n'a pas la clé pour en faire une. Nos images n'en
  ont pas (voir [LK.md](LK.md), « Démarrage vérifié »).

La CI ajoute `clk_ignore_unused` à la ligne de commande (`--cmdline-append`) : pour les premiers essais, le noyau
ne coupe pas les horloges qu'aucun pilote ne prend (celles de l'écran allumé par le LK, par exemple).

| Image (16 Mio, taille des partitions du scatter stock) | Contenu | Partition |
|---|---|---|
| `recovery_test_ac8227l.img` | ramdisk Android stock 21R7 uniquement, outils de mise au point actifs (ci-dessous) | `recovery` : un plantage finit par un démarrage normal sur le noyau stock |
| `recovery_ac8227l.img` | ce noyau + ramdisk de recovery stock V1.1.21R7 | `recovery` |
| `boot_bootmenu_ac8227l.img` | ce noyau + profils Android 21R7 et 80R6 avec le menu de démarrage en `/init` (TWRP / Android / Fastboot, Android au bout de 3 s) | `BOOTIMG` (`fastboot flash bootimg` : le LK ne connaît pas `boot`) |

Le noyau est toujours publié avec le menu de démarrage (décision du 13/12/2026) : plus d'image `boot_ac8227l.img`
sans menu. Retour : le `boot.img` stock.

La CI assemble les deux ramdisks Android de `tools/ac8227l/stock/` avec le
[menu de démarrage](../tools/ac8227l/bootmenu/README.md) en `/init`. Une seule ligne de commande
est possible dans l’en-tête. BOOTIMG conserve `buildvariant=user clk_ignore_unused` pour les deux
cartes. Le 21R7 stock indique `userdebug`, à vérifier sur l’unité. Les deux images de recovery
conservent `buildvariant=userdebug`.

Le menu rétablit la racine Android du firmware détecté ([comparaison et critères](STOCK.md)).
La CI compile le sélecteur ARM32 et vérifie sous QEMU les deux arborescences et les refus sur
données incohérentes. Les tests utilisent des répertoires temporaires. Le montage ext4 est également vérifié en machine virtuelle
([STATUS.md](STATUS.md)). Le démarrage et la connectivité restent à valider sur chaque carte. TWRP et Fastboot conservent
leurs commandes MISC respectives `boot-recovery` et `bootonce-bootloader` (LK modifié pour Fastboot).

`Module.symvers` est publié avec chaque build : il sert à vérifier que les modules stock de `/vendor/lib/modules`
(Wi-Fi, Bluetooth, GPS, FM, compilés avec `MODVERSIONS`) acceptent notre noyau (CRC des symboles, [AUDIT.md](AUDIT.md)).
Non testé ; voir les points à vérifier dans [STATUS.md](STATUS.md).

## Tester un noyau (méthode recovery_test)

Même méthode que le noyau AC8257 / UJC201 (`drivers/misc/librehu/bringup_reboot.c` de
`android_kernel_autochips_ac8257_4.9`) : le noyau à tester va dans `RECOVERY`, le noyau stock reste dans `BOOTIMG`.
Un plantage doit finir sur un démarrage normal stock, qui garde le journal du noyau testé.

### Pourquoi des outils dans le noyau
Le LK V1.1.21R7 démarre `RECOVERY` si, dans cet ordre ([LK.md](LK.md)) :
1. le drapeau recovery de la RTC est mis (`RTC_PDN1` bits 4-5 = 1, posé par `reboot recovery` dans `arch_reset`) :
   le LK le lit mais ne l'efface jamais ; `fastboot oem reboot-recovery` ne le pose pas (« Not support this function
   (need RTC porting) ») ;
2. le compteur MetaZone `0x101A2` dépasse 4 (+1 à chaque démarrage par le LK, remis à 0 par l'Android stock
   démarré) ;
3. `MISC` commence par `boot-recovery`.

Rien de cela ne dépend de la façon dont le démarrage précédent a fini. Avec le noyau de test dans `RECOVERY`, une
seule de ces demandes restée en place = boucle sur le noyau de test, et la seule sortie (poignée de main FASTBOOT
du preloader après coupure d'alimentation) perd la RAM, donc le journal.

### Outils (`drivers/misc/librehu/ac8227l_bringup.c`, `CONFIG_AC8227L_BRINGUP`)
Compilés dans tous les noyaux, actifs seulement avec `ac8227l_bringup.enable=1` sur la ligne de commande : la CI
l'ajoute à `recovery_test_ac8227l.img` seulement (avec `initcall_debug ignore_loglevel log_buf_len=2M`), jamais à
`boot_bootmenu_ac8227l.img`. Ligne de commande différente : `workflow_dispatch`, champ `test_cmdline`.
- Efface tôt les trois demandes : drapeau RTC à l'initcall tardif, compteur et `MISC` dès que la MetaZone et l'eMMC
  répondent (toutes les 2 s pendant 30 s). Seule une commande AOSP `boot-…` est effacée (`bootonce-bootloader` du LK
  modifié reste).
- Panique minutée après `CONFIG_AC8227L_BRINGUP_PANIC_SECS` (150 s) : un noyau bloqué (écran noir, pas d'adb)
  redémarre quand même. `CONFIG_PANIC_TIMEOUT=1` : reset à chaud par le chien de garde, la DRAM garde la console RAM
  MediaTek (`0x83F00000`) et pstore (`0x83F10000`).
- Redémarrages demandés par Android changés en panique (Android qui se relance en recovery après des plantages
  relancerait le noyau de test). L'extinction n'est pas touchée.
- `CONFIG_DEBUG_BUGVERBOSE=y` : fichier et ligne des `BUG()`.
- Console pstore précoce : voir plus bas.

Réglages en marche (root), `/sys/module/ac8227l_bringup/parameters/` : `panic_secs` (écrire N = panique dans N s,
0 = désarmée), `time_left`, `intercept_reboot` (0 = redémarrages normaux, pour `adb reboot bootloader`), et en
lecture `enable`, `retry`, `retry_secs`, `oneshot`.

Autres modes (ligne de commande, non testés) :
- `ac8227l_bringup.retry=1` : les demandes restent jusqu'à ce que le démarrage ait duré `retry_secs` (90 s) ; un
  démarrage qui se bloque avant relance le noyau de test, qui montre alors le journal du précédent. Boucle tant
  qu'aucun démarrage ne tient ; sortie : FASTBOOT, `misc-zero.img`, recovery stock, coupure d'alimentation (le
  drapeau RTC vit dans le domaine RTC).
- `ac8227l_bringup.oneshot=1` : noyau de test dans `BOOTIMG` ; écrit `boot-recovery` dans `MISC` et l'y laisse :
  le démarrage suivant prend `RECOVERY`, qui doit contenir un noyau qui démarre (une `recovery_test` d'un bon build,
  qui efface la demande).

### Marche à suivre
1. Sauvegardes : `BOOTIMG`, `RECOVERY`, `MISC`, `METAZONE`, `LK` (et `jancar`). Retour possible : poignée de main
   FASTBOOT du preloader (`tools/mtk_fastboot.py` de l'arbre device) puis `fastboot flash`.
2. `fastboot flash recovery recovery_test_ac8227l.img`.
3. Entrer en recovery depuis Android stock : `adb reboot recovery` (drapeau RTC), ou `misc-recovery.img`
   (`boot-recovery` en tête) écrit dans `MISC` puis `fastboot reboot`.
4. S'il démarre : `adb shell cat /proc/version` (`dokt@librehu`), `adb shell dmesg`, `adb logcat`. Couper la
   panique pour travailler : `echo 0 > /sys/module/ac8227l_bringup/parameters/panic_secs`.
   Prendre `dmesg` et `logcat` tout de suite : une avalanche de messages (fautes M4U, essai r51) peut écraser le
   début de `/proc/last_kmsg` avant le redémarrage.
5. S'il plante ou se bloque : l'unité repart sur le stock ; journal du noyau testé dans `/proc/last_kmsg` (ou
   `/sys/fs/pstore/console-ramoops*`), à prendre avant tout autre redémarrage.
6. Une image `recovery_test` d'avant ces outils ne les a pas : boucle possible, sortie par FASTBOOT +
   `misc-zero.img` (+ `METAZONE` sauvegardée si le compteur a dépassé 4).

### Console pstore précoce (`drivers/misc/librehu/early_pstore_console.c`, `CONFIG_AC8227L_EARLY_PSTORE_CONSOLE`)
Même interrupteur (`ac8227l_bringup.enable=1`, lu ici comme paramètre précoce). Copie le journal du noyau dans la
zone console de ramoops dès `setup_arch()`, juste après `paging_init()` : un noyau qui meurt avant la console RAM
MediaTek (`console_initcall`) et ramoops (`postcore_initcall`) laisse quand même son journal, lisible au démarrage
stock suivant dans `/sys/fs/pstore/console-ramoops*`. Zone `cprz` du ramoops MediaTek : `0x83F10000` + 175 blocs de
4 Kio = `0x83FBF000`, 64 Kio, format `persistent_ram` sans ECC ; même configuration pstore que le noyau stock. La
zone est dans `reserved-memory` sans `no-map` (DT) : elle est dans la projection linéaire après `paging_init()`.
Chaque écriture est nettoyée jusqu'à la DRAM (le reset du chien de garde garde la DRAM, pas les caches). Le contenu
laissé par le démarrage précédent est gardé ; la ligne `==== ac8227l early pstore console ====` marque le début du
démarrage testé. ramoops arrête cette console avant de reprendre la zone.
Reste sans journal en RAM : un plantage avant `paging_init()` (zone pas encore projetée) ; console série `ttyMT3`
921600 seulement.

