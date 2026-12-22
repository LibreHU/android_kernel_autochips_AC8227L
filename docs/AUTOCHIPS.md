# Pilotes Autochips (ATC)

Pilotes `drivers/misc/autochips/` du stock AC8227L, portés depuis notre noyau AC8257 4.9
([android_kernel_autochips_ac8257_4.9](https://github.com/LibreHU/android_kernel_autochips_ac8257_4.9), branche
`stable-4.9.337`, commit `086ddcb8d`) le 07/12/2026. Même famille de code que le stock (mêmes fichiers, presque
toutes les fonctions du stock existent dans l'AC8257). **Compilés, pas essayés sur une unité.**

## Ce qui est compilé

`CONFIG_ATC_SOLUTION` (menu `drivers/misc/autochips/Kconfig`) ouvre 11 options, toutes à `y` dans
`ac8227l_defconfig` (les 12 options `ATC_*` du defconfig stock étaient jetées par `make` faute de Kconfig).

| Pilote | Rôle | Adaptation AC8227L / 3.18 |
|---|---|---|
| `libosal` | couche OS commune (files de messages, mémoire) | aucune |
| `boot_state` | état du démarrage pour l'espace utilisateur | aucune |
| `arm2_log` | journal de l'ARM2 en mémoire réservée | réserve stock `atc-arm2-log-mem` |
| `metazone` | réglages de l'unité (écran, USB, recul…) en eMMC | réserve stock `atc-metazone-mem` ; remplace le `MetaZone_Read` faible de `mt8127_stubs.c` |
| `dualarm` | lien avec le 2ᵉ cœur ARM2 (recul rapide), `/dev/dualarm` | domaine d'alimentation `vdi` gardé allumé (runtime PM, comme le stock) ; adresse ARM2 `0x90000000` |
| `backcar` | caméra de recul pendant le démarrage, `/dev/backcar` | réécrit pour coller au stock (version `01.01.01`), voir plus bas |
| `avin` | entrée vidéo V4L2 | `vb2_v4l2_buffer` et `queue_setup` à la mode 3.18 ; noms des réserves stock |
| `tvd` | décodeur TV (CVBS) | compatible stock `atc,tvd` en plus ; réserve `atc-tvd` ; en-têtes MediaTek |
| `wch` | write channel (capture vers la mémoire) | réserve `atc-wchvdi` |
| `di` | désentrelaceur | `memremap` remplacé par `ioremap_cache` (absent avant 4.3), `ion_import_dma_buf`, `sw_sync_timeline` de 3.18 |
| `nr` | réduction de bruit | réserve `atc-noisereduce` ; garde le `-w` de l'AC8257 (sans lui : avertissements de format `printk` et de style) |

Les pilotes cherchent d'abord le nom du DT stock, puis celui de l'AC8257 (`inc/atc_of.h`) :

| AC8257 | Stock AC8227L |
|---|---|
| `autochips,wch-vdi` | `atc-wchvdi` |
| `autochips,wch-di` | `atc-wchdi-disp` |
| `autochips,nr` | `atc-noisereduce` |
| `autochips,tvd` | `atc-tvd` |
| `autochips,mdp` | `atc-arm2-mdp-out` |
| `autochips,metazone` (réserve) | `atc-metazone-mem` |
| `autochips,arm2-log` | `atc-arm2-log-mem` |
| `autochips,arm2-backcar-ui` | `atc-arm2-backcar-ui` |
| — | `atc-arm2-backcar-frame` |
| `mediatek,ac8257-backcar` | `mediatek,ac8227l-backcar` |
| `autochips,isp` | aucun (pas d'ISP sur ce chemin) |

### `backcar`

Comme le stock V1.1.80R6 :
- broches lues dans le nœud `backcar` : `backcar_gpio` (signal de marche arrière, entrée), `backcar_mcu_notify_gpio`
  (entrée, puis sortie à la même valeur), `backcar_SW1_gpio` (sortie, mise à 1). Seule la première existe sur
  le JCAC10003 ;
- réserves `atc-arm2-backcar-ui` et `atc-arm2-backcar-frame` ;
- pas d'appel à l'ISP ni aux capteurs (`imgsensor_init`, `ISP_Init` de l'AC8257 retirés), pas de réservation de
  CPU ;
- quand l'appli de recul est prête : coupure des horloges CMDQ et libération des deux réserves. Notre arbre n'a pas
  CMDQ (`CONFIG_MTK_CMDQ` coupé) ; `free_memblock_runtime` est là depuis le 07/12/2026 (voir plus bas) et ne rend
  que les réserves lues dans le DT (16/12/2026).

Passage de main avec l'ARM2 (16/12/2026, même code que les noyaux AC8257 4.9 et 4.19) : l'ioctl « appli prête »
attend la réponse `MSG_ARM2_RESPONSE` dans une file statique, 10 s au plus (1 s depuis la mise en veille). Sans
réponse, les horloges et la mémoire de l'ARM2 restent en place et le message n'est pas renvoyé ; la mise en veille
est alors refusée (`-EBUSY`) au lieu de rester bloquée. Ce bloc dépend de `CONFIG_ATC_ARM2_ENABLE`, sans
Kconfig : `backcar.c` le définit lui-même (l. 52), **il est donc compilé** (`System.map` de r84 : `backcar_isr_handler`,
`arm2_resp_wq`, `arm2_resp_received` ; corrigé ici le 22/12/2026, la doc disait l'inverse). Les erreurs de
`copy_to_user` rendent `-EFAULT`.

Les ioctls ont les numéros du stock (`0x01`, `0x06`, `0x07`, `0x11` à `0x15`) ; `0x16` (état de l'ARM2) vient de
l'AC8257, en plus.

### `dualarm` et domaine `vdi`

Envoi d'un message à l'ARM2 (16/12/2026, comme les noyaux AC8257 4.9 et 4.19) : verrou pris avec
`spin_lock_irqsave` (il sert aussi depuis l'interruption) et attente du message précédent bornée à 50 ms ; avant,
une boucle sans fin si l'ARM2 ne lisait plus. Message perdu et journalisé dans ce cas.

Le stock met le nœud `dualarm` dans un domaine d'alimentation `vdi` (scpsys n° 5 : registre SPM `0x224`, état bit
14, SRAM bits 8 à 11, acquittement bit 12). Ajouté à `mtk-scpsys-mt8127.c` (`MT8127_POWER_DOMAIN_VDI`) ; le
pilote le prend à la sonde et à la reprise, le rend à la mise en veille. La fonction de démarrage de l'ARM2
(`u4ARM2Start`) n'est jamais appelée : c'est le LK qui lance l'ARM2 ; le stock ne l'a pas.

## Device tree

Nœuds `wch`, `tvd`, `nr`, `di`, `dualarm` : registres et interruptions du DT stock (ils étaient en commentaire).
`dualarm` reçoit `power-domains`, `backcar` sa broche.

**Vérifié le 07/12/2026** contre le DT lu sur une JCAC10003 stock en marche (DTB du boot + surcouche ODMDTBO
appliquée par le LK ; notre DTB + la même surcouche via `fdtoverlay`) : mémoire réservée et nœuds ATC identiques.
Écarts corrigés (`ef00c997f`) : usb0 VBUS sur GPIO45 sans broche IDDIG, usb1 VBUS sur GPIO38 activé, HDMI coupé,
carte SD sans UHS, nœud NFC nu, uart0 / uart3, interruption NFI, TVE (`reg`, horloges), nœud `gpio_ioctl`.

### Mémoire réservée : noms intouchables, carte propre au modèle

Le **preloader** stock lit la partition `BOOTIMG` (en-tête `ANDROID!`), cherche dans le DT les nœuds
`/reserved-memory/` `arm2`, `wch_rsv`, `wch_di_disp_rsv`, `noisereduce`, `metazone`, `framebuffer`,
`arm2_backcar_ui`, `arm2_log`, `tvdbuffer` et `arm2_mdp_out`, puis charge le micrologiciel de l'ARM2 (chaînes du
preloader : « Can not find %s node in DTS », « System halt for bad dts info! », « Load arm2 image fail »). **D'après ces
messages, si un de ces nœuds manque ou change de nom, l'unité s'arrête dans le preloader**, avant le LK. Ne jamais les renommer.

Le preloader tire donc la carte du DT de notre boot.img. Les micrologiciels ARM2 ont pourtant `0x92100000` et
`0x95000000` en dur : le plus sûr reste la carte du firmware stock du même modèle. Trois cartes connues :

| Nœud (`compatible`) | JCAC10003 V1.1.80R6 (18/11/2025), **dans `mt8127.dts`** | JCAC10S08 (noyau du 22/04/2020) | ancienne carte du dépôt (origine inconnue) |
|---|---|---|---|
| `arm2` (aucun) | `0x90000000`, 2 Mio | `0x90000000`, 4 Mio | `0x90000000` |
| `wch_rsv` (`atc-wchvdi`) | `0x90200000`, 4 Mio | `0x90400000` | `0x90200000` |
| `wch_di_disp_rsv` (`atc-wchdi-disp`) | `0x90600000`, 20 Mio | `0x90800000` | `0x90600000` |
| `noisereduce` (`atc-noisereduce`) | `0x91a00000`, 4 Mio | `0x91c00000` | `0x91a00000` |
| `metazone` (`atc-metazone-mem`) | `0x91e00000`, 1 Mio | `0x92000000` | `0x91e00000` |
| `framebuffer` (`atc-framebuffer`) | `0x92100000`, 36 Mio | `0x92100000`, 32 Mio | `0x91f00000`, 32 Mio |
| `arm2_backcar_ui` (`atc-arm2-backcar-ui`) | `0x94500000`, 4 Mio | `0x94100000` | `0x93f00000` |
| `arm2_log` (`atc-arm2-log-mem`) | `0x94900000`, 3 Mio | `0x94500000` | `0x94300000` |
| `tvdbuffer` (`atc-tvd`) | `0x94c00000`, 4 Mio | `0x94800000` | `0x94600000` |
| `arm2_mdp_out` (`atc-arm2-mdp-out`) | `0x95000000`, 4 Mio | `0x94c00000` | `0x94a00000` |
| `arm2_backcar_frame` (`atc-arm2-backcar-frame`) | `0x95400000`, 2 Mio | `0x95000000` | `0x94e00000` |

Affichage (09/12/2026, comme le stock) : `mtkfb` lit `atc-framebuffer` (base et taille du framebuffer) puis mappe
1:1 dans le M4U les tampons `atc-wchdi-disp`, `atc-arm2-backcar-ui`, `atc-arm2-backcar-frame` et
`atc-arm2-mdp-out` (`disphal_config_m4u_table`). Sans ce mappage, l'OVL lit le tampon de l'interface de recul
laissé par le LK / l'ARM2 et les fautes M4U finissent par un reset du watchdog ([STATUS.md](STATUS.md), essai r51).

Les deux micrologiciels ARM2 utilisent `0x92100000` (framebuffer) et `0x95000000`. L'ancienne carte du dépôt
laissait `0x95000000`–`0x95600000` hors réserve.

Broches de recul : JCAC10003 = GPIO 43 (actif bas) seule ; JCAC10S08 = GPIO 51 (actif bas), SW1 = GPIO 55,
notification MCU = GPIO 119. Le reste des deux DT est identique, à part les broches de `gpio_ioctl`.

**Avant un essai** : comparer la carte de l'unité à celle de `mt8127.dts` :

```bash
adb shell ls /proc/device-tree/reserved-memory
```

Si les adresses diffèrent (autre modèle, autre version du firmware), ne pas démarrer ce noyau : il faut d'abord un
DT pour ce modèle. Le preloader a aussi une table de 11 noms qui ajoute `arm2_backcar_frame` : garder ce nœud
aussi. Ni le preloader ni le LK ne lisent les `compatible` (`atc-*`) : seuls les pilotes du noyau s'en servent.

## Ce qui manque encore

Sur 363 noms de fonctions et variables ATC du `vmlinux` stock, 307 existent dans notre `vmlinux` (plus les 4 de
la metazone ci-dessous). Une partie des autres n'est qu'un autre nom ou une fonction mise en ligne
(`tvd_worker` = `tvd_worker_func`, `tvd_2d_setting` = `tvd_hal_2d_setting`…). Les vrais manques :
- `avin` : `backcar_tvd_init` / `_start` / `_stop` / `_deinit`, `backcar_nr_deinit`, `backcar_di_init` /
  `_deinit`, `backcar_state`, et les adresses des réserves gardées en variables (`arm2_bc_frame_pa`…) : chemin de
  recul géré par Linux, absent de l'AC8257 ; à reconstruire depuis le binaire stock ;
- `tvd` : réglages et détection de norme (`tvd_mode_detect`, `tvd_2d_setting`, `tvd_3d_setting`,
  `tvd_color_process`…), tâche `tvd_worker` : le stock a un `tvd_driver.c` que l'AC8257 a découpé autrement ;
- `wch` + `di` : le stock fait tourner le canal DI du `wch` en anneau de tampons comme le VDI ; l'interruption
  réveille une tâche (`wch_hw_get_buf_thread`) qui passe les trames au DI, et le DI les rend par
  `wch_hw_set_di_buf_status` (appelé par `avin`). L'AC8257 donne un seul tampon par déclenchement. Les deux
  conceptions pilotent le même bloc ; on garde celle de l'AC8257 tant qu'aucun essai sur carte n'est possible
  (désassemblage décodé).

**Fait** dans `drivers/misc/autochips/` (suite du 07/12/2026) : `MetaZone_ReadReserved`, `_WriteReserved` et
leurs variantes `_Offset` avec leurs ioctls ; `arm2_log` lit le journal ARM2 d'un bloc à chaque lecture
(validation et parcours de l'anneau du stock) au lieu de le diffuser.

Hors de `drivers/misc/autochips/`, **fait** (suite du 07/12/2026, comme le stock) :
- `free_memblock_runtime` (`CONFIG_MEMBLK_RELEASE_POLICY`, repris de l'AC8257) : `backcar` rend les réserves du
  recul ARM2 quand Android affiche la caméra ; `mtkfb` rend la fin inutilisée du framebuffer du LK ;
- `mtkfb` : messages de l'ARM2 à l'affichage (module 1 de `dualarm` : début, arrêt, sortie du recul,
  `bArm2BackCarExit`) ;
- eMMC / SD : notificateur `boot_state`, pas de scan de la carte SD pendant la mise en veille rapide ou l'arrêt ;
- Jancar `gpios` (`/dev/gpios_ioctl`, `/proc/jancar/app_mute`, LED de la broche 46 pilotée par la metazone),
  reconstruit depuis le binaire stock ;
- codec TDA7729 : contrôles mixeur `TDA7729*` ajoutés par le codec MT6323 (les HAL audio Autochips s'en
  servent) ; la puce elle-même n'est pas sur les JCAC10003 / JCAC10S08 (BD37534 piloté par l'espace utilisateur).

Hors de `drivers/misc/autochips/`, **reste** :
- `displayPathSwitchMode` de `mtkfb` (passage direct-link → decouple après la sortie de l'ARM2) et l'usage de
  `displayMode` dans le reste de `mtkfb` ;
- USB : retouches Autochips du hub (`get_bs_event`, drapeaux `i_am_in_suspend` / `i_am_in_resume`, relance des
  ports après reprise) et de `usb20` (`new_usb_set_vbus`, `atc_musb_*`) ;
- CarPlay : pilote `carplay` (source AC8257), fonction gadget `iap2` sur `android_usb` (`/dev/iAP2Dev`,
  `sys.usb.config=carplay` → `iap2,ncm`), crochets `musb` (détection de déconnexion, mise en veille), voie PCM
  `mt_soc_pcm_carplay_call` (pas de source : à reconstruire), `/sys/atc2ctl/carplaystatus` ;
- CMDQ MediaTek ;
- retouches `ATC_AOSP_ENHANCEMENT` du noyau générique (145 fichiers dans l'AC8257) ;
- TVE (`Autochips,tve`) : nœud présent, pas de pilote ;
- un DT par modèle (aujourd'hui un seul : JCAC10003 V1.1.80R6).
