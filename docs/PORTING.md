# Ce qu'on reprend du dépôt AC8257

Le dépôt [android_kernel_autochips_ac8257_4.9](https://github.com/LibreHU/android_kernel_autochips_ac8257_4.9) a les
sources GPL Autochips de la même génération de pilotes que le stock AC8227L (même arborescence
`drivers/misc/autochips/`). C'est la principale source pour aller vite au premier démarrage.

| Élément AC8257 | Usage ici | Adaptation |
|---|---|---|
| `drivers/misc/autochips/` (dualarm, metazone, backcar, avin, tvd, di, nr, wch, arm2_log, boot_state, libosal) | pilotes du stock AC8227L (liste DWARF) | **fait le 07/12/2026** ([AUTOCHIPS.md](AUTOCHIPS.md)) : API 4.9 → 3.18 (V4L2, `memremap`, ION, sync), noms du DT stock (`atc-*`) avant ceux de l'AC8257, domaine `vdi`, carte mémoire du DT stock |
| `drivers/misc/jancar/jancar_gpios.c` (`/dev/gpios_ioctl`) | même périphérique côté Android (`ivi-services`, LibreHU-service) | broches du nœud `gpio_ioctl` stock (`ac8227l_pin_N`) |
| `tools/ac8257/bootmenu/` (`/init` sans libc, écran, tactile, TWRP / fastboot / Android) | boot menu AC8227L | portage ARM32 (`svc #0`, numéro dans `r7`), écran 1024 × 600, tactile GT9xx, Android 8.1 sans system-as-root : chaîner vers l'`init` stock du ramdisk |
| `tools/ac8257/repack_boot.py`, `bootmenu_image.py` | images CI | en-tête v0, page 2048, adresses du boot.img stock ([STOCK.md](STOCK.md)) |
| CI : `boot`, `boot_bootmenu`, `recovery_test` | mêmes images | ramdisk stock (permis dans ce dépôt) |
| `drivers/misc/librehu/` (console pstore précoce, panique minutée, retour en recovery) | mise au point du premier démarrage | ramoops : zone mémoire libre du DT stock à choisir |

## Ordre prévu
1. CI verte jusqu'à `zImage-dtb`.
2. Device tree AC8227L : DT stock (base + ODMDTBO) avec les compatibles des pilotes de cet arbre ; eMMC en
   `soc/11230000.mmc` (fstab de l'ODMDTBO).
3. Images CI : boot (noyau + ramdisk stock) et recovery de test ; console pstore pour lire le premier démarrage.
4. Panneau `CPT_1024_LVDS` (fait), pilotes Autochips (compilés le 07/12/2026 ; reste les parties stock absentes de
   l'AC8257, [AUTOCHIPS.md](AUTOCHIPS.md)).
5. Boot menu ARM32.
6. GPU Mali-450, caméra `tp9950_yuv`, codec TDA7729, connectivité.
