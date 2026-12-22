# LK stock AC8227L (V1.1.80R6 et V1.1.21R7), et différences de l'AC8257

Ce que fait le bootloader LK du stock, lu par analyse statique. Les fichiers eux-mêmes, leur désassemblage et la
partition `secro` ne sont pas dans ce dépôt. Sauf mention « essai » ou « vérifié », ce sont des déductions du code.
Adresses : V1.1.80R6, sauf mention 21R7.

## Format
| Champ | Valeur |
|---|---|
| En-tête | MediaTek 0x200 octets (magic `0x58881688`, nom `lk`) |
| Taille utile | 355 304 octets |
| Adresse de chargement | `0x81E00000` |
| Code | Thumb-2, position-indépendant |

## Chargement du boot.img
- Le LK accepte le noyau **avec ou sans** l'en-tête MediaTek `KERNEL` de 512 octets (le stock en a un ; nos images
  CI l'ont aussi depuis le 08/12/2026, comme le stock). Même chose dans le LK V1.1.21R7 de l'unité JCAC10003.
- Le DTB est celui **ajouté au zImage** (`zImage-dtb`).
- La surcouche **ODMDTBO** est appliquée par-dessus. Si la partition ne se charge pas, le démarrage continue. Si
  l'application échoue (un label de `__symbols__` absent du DTB, par exemple), le LK s'arrête sur un `ASSERT`
  (`mt_boot.c`) : **écran figé, pas de noyau lancé**. Le DTB de `main` contient les 25 labels utilisés par l'ODMDTBO
  stock, dont `fstab` et `odm` (commit `f2dc55d`).

## Ligne de commande ajoutée par le LK
- Toujours : `androidboot.selinux=permissive` et `androidboot.veritymode=disabled` (ajout sans condition).
- Écran : `lcm=…`, `fps=`, `vram=`, `display_bit=`, `lcm_index=`, `bus_width=`.
- Divers : `androidboot.verifiedbootstate=`, `androidboot.serialno=`, `boot_reason=`, `usb0` / `usb1` / `otg`,
  `printk.disable_uart`, `bootprof.*`.

`androidboot.selinux=permissive` n'est lu par `init` que sur une ROM `userdebug` / `eng`
(`ALLOW_PERMISSIVE_SELINUX`) ; une ROM `user` reste en enforcing.
Source : AOSP oreo-mr1-release, [`init/Android.mk`](https://android.googlesource.com/platform/system/core/+/refs/heads/oreo-mr1-release/init/Android.mk)
(`ALLOW_PERMISSIVE_SELINUX=1` seulement pour `userdebug eng`) et
[`init/init.cpp`](https://android.googlesource.com/platform/system/core/+/refs/heads/oreo-mr1-release/init/init.cpp)
(`selinux_is_enforcing()`).

La ligne complète est limitée à 1 024 octets : au-delà, le LK s'arrête sur une erreur et le noyau n'est pas lancé. Une
ligne normale fait environ 650 octets.

## Logo de démarrage (AC8227L)
Le LK ne montre pas le logo lui-même. C'est l'ARM2, un petit processeur à part, qui allume l'affichage.

| Étape | Qui | Quoi |
|---|---|---|
| 1 | preloader | lit l'adresse de la mémoire de l'ARM2 dans le DTB de `boot`, charge l'ARM2 et le lance, à chaque démarrage |
| 2 | LK | charge la partition `LOGO` dans le framebuffer, puis lève un drapeau pour l'ARM2 |
| 3 | ARM2 | regarde d'abord la marche arrière (GPIO43, filtrage 600 ms), puis attend le drapeau, allume les couches d'affichage et le rétroéclairage, et répond au LK |
| 4 | LK | **ne lit pas cette réponse** lors d'un démarrage normal (seulement avant une mise à jour USB / SD) et lance le noyau |
| 5 | noyau LibreHU | `mtkfb_probe` remet le framebuffer à zéro vers 2,9 s : le logo disparaît, même sans animation de démarrage |

Conséquences pour un écran **allumé mais noir** au démarrage :

- Si l'ARM2 répond après l'étape 5, le logo n'est jamais visible, et rien ne le signale.
- Si GPIO43 est lu à 0 (marche arrière), l'ARM2 affiche l'entrée caméra au lieu du logo. Sans caméra, c'est noir.
- Le rétroéclairage reste allumé par le MCU pendant un `reboot` : « écran allumé » ne dit pas où ça bloque.

La cause exacte sur une unité n'est pas prouvée. À relever après un démarrage sans logo, puis après un démarrage avec :

```bash
adb shell cat /proc/arm2_log
```
```bash
adb shell cat /proc/cmdline
```

`/proc/last_arm2_log` ne sert à rien ici : le preloader efface ce journal à chaque démarrage. L'option `--logo-wait` de
`lkpatch.py` (plus bas) fait attendre le LK à l'étape 4 et écrit ce qu'il a vu dans `/proc/cmdline`.

## Démarrage vérifié
| État | Effet |
|---|---|
| vert (0) | démarrage normal |
| orange (1) | bootloader déverrouillé : avertissement 5 s, puis démarrage |
| jaune (2) | clé utilisateur : avertissement, puis démarrage |
| rouge (3) | vérification échouée : **pas de démarrage** |

- La vérification de `boot` / `recovery` dépend d'une politique lue dans la partition `secro` (valeurs par défaut si
  `secro` est invalide).
- Sur une unité **verrouillée** dont la politique demande la vérification, un boot.img non signé serait refusé
  (rouge). Sur une unité **déverrouillée** : orange, ça démarre.
- LK V1.1.21R7 (sauvegarde de l'unité JCAC10003, 08/12/2026) : `boot` n'est vérifié que si la politique choisie
  demande la vérification de `boot` (même chose pour `recovery`, réglage à part) ; la politique vient de `secro`
  selon l'état de verrouillage lu dans `seccfg`, sinon d'une politique par défaut. La partition `seccfg` de cette
  unité est vide (que des zéros) et `secro` porte la configuration de test MediaTek (`TEST_DEVICE_ID`) : on ne peut
  pas en déduire la politique sans essai.
- La signature stock = 256 octets bruts juste après la dernière page. Le LK sait aussi sauter une signature au
  format AOSP (bloc DER qui commence par `0x30`) à cet endroit pour calculer la taille de l'image.
- **`fastboot boot` n'existe pas** (corrigé le 08/12/2026, essai sur une JCAC10003 : l'unité repart en démarrage
  normal). `fastboot_init` (`0x81e25500`) n'enregistre que : `getvar:`, `signature`, `flash:`, `erase:`, `continue`,
  `reboot`, `reboot-bootloader`, `download:`, `oem p2u`, `oem reboot-recovery`, `oem unlock`, `oem lock`, `oem key`,
  `oem lks`, `flashing unlock`, `flashing lock`, `flashing get_unlock_ability`. Il n'y a donc aucun chemin
  `fastboot boot` à vérifier : la commande est absente, pas seulement non vérifiée. Accès à fastboot sur l'unité :
  pas par `reboot bootloader` (voir « Choix du mode de démarrage »).
- Unité JCAC10003 : `androidboot.verifiedbootstate=green` (ligne de commande relevée le 07/12/2026). Ça ne dit pas
  si la vérification est active : les images stock sont signées, donc vertes dans les deux cas.
- Premier essai le plus sûr : TWRP (ou une image de test) dans **recovery** seulement, `boot` stock intact. Si le LK
  refuse l'image, Android démarre toujours normalement.
- À vérifier sur une unité stock avant le premier essai :

```bash
adb shell getprop ro.boot.verifiedbootstate
```
```bash
adb shell getprop ro.boot.flash.locked
```
```bash
adb shell cat /proc/cmdline
```

## Choix du mode de démarrage
- Menu texte « Select Boot Mode » (Recovery / Fastboot / Normal) avec Volume + / Volume − (touches `kpd`).
- **`reboot bootloader` ne mène pas à fastboot** (corrigé le 08/12/2026, LK 80R6 et 21R7) : à la place du test du
  drapeau RTC de MediaTek, `boot_mode_select` (21R7 : `0x81e03340`) affiche seulement « close Check RTC to know if
  system want to reboot to Fastboot » et continue : l'unité redémarre normalement. Restent le menu « Select Boot Mode »
  (touches Volume du clavier `kpd`, absentes en façade sur la JCAC10003 a priori) et le mode META / usine demandé par
  le preloader (arguments `0x504C504C`, outil USB MediaTek).
- **Fastboot par le preloader** (trouvé le 08/12/2026) : le LK 21R7 accepte aussi le mode 99 (FASTBOOT) venu du
  preloader (`0x81e21118` : modes 1, 2, 4, 5, 6, 7, 99). Le preloader JCAC10003 (20210324) répond à `FASTBOOT` par
  `TOOBTSAF` sur son port USB VCOM (0e8d:2000) et passe ce mode. Script : `tools/mtk_fastboot.py` de l'arbre device
  8227L (branche `main`). Fastboot du LK : USB 0bb4:0c01.
- Mode usine (`FACTORY`) refusé.
- **Ordre des demandes de recovery** (21R7, `0x81e03340`, lu le 08/12/2026), quand le preloader ne passe pas de mode :
  (1) drapeau recovery de la RTC (`0x81e06bf0` : `RTC_PDN1` lu par le PMIC wrap, bits 4-5 = 1, posé par
  `reboot recovery`), (2) compteur MetaZone `0x101A2` (`0x81e23ecc`), (3) commande `boot-recovery` de `MISC`
  (`0x81e21174`). Aucun test de la cause du redémarrage précédent (panique, chien de garde). Le LK ne fait que lire le
  drapeau RTC ; seul `fastboot oem reboot-recovery` saurait le poser (`0x81e25ba0` → `0x81e06c38`), mais il est
  coupé (« Not support this function (need RTC porting) ») : la commande répond OKAY et redémarre normalement.
  Pour tester un noyau depuis `RECOVERY` : [BUILD.md](BUILD.md), « Tester un noyau ».
- **Compteur de démarrages vers le recovery** : à chaque démarrage, le LK lit l'index MetaZone `0x101A2`
  (`INTO_RECOVERY_COUNT_INDEX`), l'augmente de 1 et l'écrit. **Au-delà de 4, il démarre le recovery.** Sous le
  stock, Android remet ce compteur à 0 une fois démarré (ivi-settings). Conséquence pour une ROM LibreHU / LineageOS :
  **elle doit remettre `0x101A2` à 0 après chaque démarrage réussi**, sinon l'unité part en recovery au 6e démarrage
  et y reste. À confirmer sur une unité (lire `0x101A2` sous le stock, avant et après démarrage).

## Fastboot
Commandes reconnues : `oem unlock` / `oem lock`, `flashing unlock` / `flashing lock` / `flashing get_unlock_ability`,
`oem p2u`, `oem reboot-recovery`, `oem key`, `oem lks`, `oem dump_emmc`, `oem test_mmc`, `oem get_ext_csd`,
`oem dump_regs`.

`flashing unlock` demande `unlock_allowed` (lu dans la partition `frp`, réglé par « Déverrouillage OEM » dans les
options développeur) puis une confirmation par Volume +. **Déverrouiller efface les données.**

La confirmation (`sub_81e2c15c`) lit la **matrice du clavier du SoC** (`keypad@10011000`, registres KPD à
`0x10011004`) : Vol+ = position 0 = `0x73` (115), Vol− = position 1 = `0x72` (114), les deux seules entrées de
`mediatek,kpd-hw-init-map` sur la JCAC10003. Vol+ = oui, Vol− = retour à fastboot ; boucle sans délai d'attente.
La façade des JCAC10003 n'a rien sur cette matrice (molette et touches passent par le MCU) : le déverrouillage ne
peut pas être confirmé à la main. Sous Android, le même clavier est le périphérique d'entrée `mtk-kpd` (`getevent`
permet de vérifier si une touche physique y est câblée). `fastboot flash` passe en plus par une permission par
partition (`download for partition '%s' is not allowed`).

## Mise à jour par clé USB depuis le LK
Le LK a son propre programme de mise à jour (`[UPG]`), sans Android ni PC :

- Déclenchement : index MetaZone `0x101F2` = 1 (demande d'Android), ou une condition matérielle au démarrage (GPIO
  `0x1F` et écran tactile appuyé : « touch pannel is active for upg »). La façon exacte de le déclencher à la main
  n'est pas encore confirmée.
- Fichiers cherchés sur les clés USB (`udisk0` à `udisk4`) : `jac.upd` ou `jac.o2m.upd`, plus
  `AC8227L_Android_scatter.txt`.
- Écrit les partitions marquées `is_upgradable` dans le scatter (images creuses acceptées), et aussi le preloader, la
  GPT et `metazone.bin` (mise à jour complète ou partielle).
- **Aucune vérification de signature trouvée** dans ce chemin (pas d'appel aux fonctions de vérification, pas de
  hachage). C'est une piste pour réparer une unité sans PC, mais elle écrit le preloader et la GPT : une erreur de
  fichier peut rendre l'unité irrécupérable sans SP Flash Tool. Ne pas tester sans plan de secours.

## LK patché (`tools/lkpatch` de l'arbre device)

[`tools/lkpatch`](https://github.com/LibreHU/android_device_alps_8227l_demo/tree/main/tools/lkpatch) (et la page
[lk-patch.html](https://librehu.github.io/lk-patch.html) du site, même résultat dans le navigateur) patche le LK stock
de l'unité, trouvé dans sa propre sauvegarde. Il démarre sur une JCAC10003 V1.1.80R6 (JAC_8229C2) avec les options par
défaut ; le reste est vérifié sur les fichiers et dans un émulateur seulement.

- Drapeau RTC recovery (bit 4 de `RTC_PDN1`) : lu puis effacé, donc à usage unique.
- Commande de `MISC` (`boot-recovery`, `bootonce-bootloader`) : les 32 octets de la commande sont effacés et le
  secteur 0 réécrit avant de choisir le mode ; le statut et les arguments du recovery restent. `bootonce-bootloader`
  choisit fastboot (mode `0x63`).
- Compteur MetaZone `0x101A2` : plus lu ni incrémenté (`--keep-counter` le garde).
- Drapeau RTC fastboot (bit 13, posé par `reboot bootloader` du noyau et par `fastboot reboot-bootloader`) : lu à la
  fin du choix du mode, effacé, et choisit fastboot. Le LK stock le pose sans jamais le lire.
- `flashing unlock` / `flashing lock` : sans attente des touches Volume, sans effacement de `userdata`.
- Écran « Orange State » de 5 s : sauté (`--keep-orange` le garde) ; l'état `orange` reste transmis au noyau.
- `--logo-wait` (essai, pas actif par défaut) : attend la réponse de l'ARM2, 2 s au plus, puis ajoute
  `librehu.logo=<réponse>,<attente en ms>,<GPIO43>,<couches allumées>,<adresse de la couche 0>` à la ligne de commande.
  `29a` = affichage allumé ; `1415f` = l'ARM2 n'a pas répondu ; GPIO43 à `0` = marche arrière.

Rien n'est à un offset fixe : chaque endroit est trouvé par la forme du code et refusé s'il manque ou s'il est trouvé
deux fois. Vérifié sur les LK V1.1.21R7, V1.1.80R6 et JCAC10S08 de 2020 (nouveau code exécuté dans un émulateur avec les
vraies fonctions du LK).

## LK de l'AC8257 (UJC201) : ce qui change

| Sujet | AC8227L (JCAC10003) | AC8257 (UJC201) |
|---|---|---|
| Adresse de chargement | `0x81E00000` | `0x48000000` |
| Partitions | `LK` seule, 384 Kio, pas de certificat | `lk` et `lk2` identiques, 2 Mio, suivies de deux certificats |
| Logo | allumé par l'ARM2 | dessiné par le LK lui-même |
| `reboot bootloader` | ignoré par le stock | ouvre fastboot, une fois |
| `reboot recovery` | drapeau jamais effacé (boucle) | drapeau effacé après lecture |
| Compteur MetaZone `0x101A2`, au-delà de 4 | recovery forcé | cherche `jac.upd` sur SD puis USB, et l'installe s'il le trouve ; sinon démarrage normal |
| Verrou | verrouillé d'origine | déverrouillé d'origine (`seccfg`), pas d'écran « Orange State » |

- **Sous LineageOS, le compteur `0x101A2` n'est jamais remis à zéro.** Un démarrage sur six passe donc par cette
  recherche. Une clé USB ou une carte SD qui contient `jac.upd` réinstallerait le système de Jancar sans rien demander.
- `lkpatch.py` sait couper ce compteur et rendre `flashing unlock` / `lock` utilisables sans touche ni effacement. Pas
  encore essayé sur une unité.
- Le second certificat contient l'empreinte du LK d'origine, donc un LK modifié ne lui correspond plus. C'est le
  **preloader** qui décide s'il vérifie le LK : jamais, seulement sur une unité verrouillée, ou toujours
  ([wiki de kaeru](https://github.com/R0rt1z2/kaeru/wiki/Can-I-use-kaeru-on-my-device%3F)).
  Le preloader d'une UJC201 a été lu (22/12/2026) et sa fonction de décision exécutée dans un émulateur : secure boot
  désactivé à la compilation, il ne vérifie **jamais** le LK, unité verrouillée ou non. Un autre preloader peut être
  réglé autrement. Le journal de démarrage montre alors une ligne `cert verify, part = lk` ; il se lit dans
  `/proc/pl_lk` (root).
- **`lk2` n'est pas un secours automatique.** Ce preloader charge `lk2` seulement si la table de partitions désigne `lk2`
  et pas `lk`. Si le LK ne se charge pas, il s'arrête : il n'essaie pas `lk2`.
