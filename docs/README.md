# Noyau AC8227L LibreHU (branche `main`, MediaTek ALPS 3.18.79)

Documentation du noyau de travail des autoradios à **Autochips AC8227L** (dérivé du MediaTek MT8127 : 4 × Cortex-A7,
ARMv7 32 bits, GPU Mali-450 MP4). Le stock tourne sous Android 8.1 avec un noyau ALPS **3.18.79** à device tree.

**État : mise au point.** Essayé seulement en `recovery_test` (`BOOTIMG` stock intact) sur une JCAC10003 : depuis le
09/12/2026, Android démarre (adb) ; écran, tactile, luminosité (r56), MCU, Wi-Fi, Bluetooth (r58) fonctionnent,
le reste est en cours ([STATUS.md](STATUS.md), [KERNEL.md](KERNEL.md)). Ne pas flasher dans `BOOTIMG`.

| Document | Contenu |
|---|---|
| [KERNEL.md](KERNEL.md) | **référence complète** : matériel, démarrage, arbre, CI, configuration, device tree, chaque sous-système (source, interface, stock, état), interfaces créées, méthode d'essai, problèmes connus |
| [HISTORY.md](HISTORY.md) | chaque commit (message complet, fichiers) et chaque build CI rN avec son résultat et l'essai sur l'unité |
| [BUILD.md](BUILD.md) | compiler (CI, en local), chaîne de compilation, sorties |
| [STATUS.md](STATUS.md) | ce qui compile, ce qui est désactivé ou remplacé par des stubs, prochaines étapes |
| [TREE.md](TREE.md) | comment l'arbre est assemblé (obraxys + plateforme MT8127 d'Iscle), corrections déjà faites |
| [STOCK.md](STOCK.md) | analyse du firmware stock V1.1.80R6 : boot.img, ramdisk, montage, device tree, config, modules |
| [LK.md](LK.md) | bootloader LK stock : chargement du boot.img, ODMDTBO, démarrage vérifié, compteur vers le recovery, mise à jour USB |
| [CAMERA.md](CAMERA.md) | caméra de recul : décodeur TP9950 / TP9951, pilote `tp9950_yuv`, vérification, interfaces |
| [MCU.md](MCU.md) | MCU des unités AC8227L (JCCM10 / JCCM20 / JCMM30, JCST_8229E2) : protocole, commandes |
| [AUTOCHIPS.md](AUTOCHIPS.md) | pilotes Autochips (ARM2, metazone, recul, AV-in, TVD, WCH, DI, NR) : portage depuis l'AC8257, noms du DT, mémoire réservée par modèle, ce qui manque |
| [PORTING.md](PORTING.md) | ce qu'on reprend du dépôt AC8257 (pilotes Autochips, Jancar, boot menu, CI) et dans quel ordre |
| [CARPLAY.md](CARPLAY.md) | CarPlay : fonctionnement du stock ; faits : bascule de rôle, crochets MUSB, iAP2, NCM, rôle forcé, `dual_role_usb` ; reste : PCM des appels |
| [TOUCH.md](TOUCH.md) | tactile : pilotes (GT928 Jancar, FocalTech), nouvelle tentative à l'allumage, calibration `gt9xx_props` et `pointercal.xml` |
| [AUDIT.md](AUDIT.md) | audit du 08/12/2026 : config contre Android O-MR1 et le stock, vermagic des modules, bugs corrigés dans les pilotes |
| [KERNELSU.md](KERNELSU.md) | root appli par appli (KernelSU 32 bits) : origine du code, choix, essais, retour en arrière |
| [MISSING.md](MISSING.md) | tableau complet de ce qui manque par rapport au noyau stock : fichiers absents, fonctions manquantes, source AC8257 |
| [../README.md](../README.md) | présentation, origines, branches |
| [../LIBREHU.md](../LIBREHU.md) | notes LibreHU (assemblage, référence stock) |

## Branches
| Branche | Rôle |
|---|---|
| `main` | **branche de travail**, seule compilée par la CI : ALPS 3.18.79 + plateforme MT8127 |
| `mt8127-3.10.96` | ancienne base (noyau Amazon MT8127 3.10.96, sans device tree) et sa CI, gardée pour mémoire |

On travaille sur `main`. Une branche seulement pour un essai en parallèle ou une autre version du noyau.

## Règles
- Rien n'est écrit sous dm-verity ; vbmeta n'est jamais désactivé automatiquement (le stock AC8227L n'a pas de
  dm-verity sur system / vendor, voir [STOCK.md](STOCK.md)).
- SP Flash Tool : jamais « Format All » ni « Firmware Upgrade ».
- Ne pas publier ses propres partitions `nvram`, `nvdata`, `proinfo`, `persist`, `metazone`, `secro`, ni de journaux.
