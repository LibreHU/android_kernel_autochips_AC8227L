# Ce qui manque au noyau `main` (comparé au noyau stock)

Référence : noyau stock Jancar **V1.1.80R6** (AC8227L, PCB JAC10003, ALPS 3.18.79), lu dans les informations de débogage (DWARF) de son `vmlinux`. Comparé à `main` au commit `a17b44f` (06/12/2026). Analyse du firmware stock : [STOCK.md](STOCK.md) ; plan de portage : [PORTING.md](PORTING.md).

## Mise à jour du 16/12/2026 (r77 `6d4b3f28d`, correctifs du noyau Jancar AC8257)

Repris du noyau Jancar AC8257 (sources reçues en décembre 2026) : correctifs `mtk_tpd`, FocalTech V2.0, GT928 /
`goodix_tool`, `dualarm`, `backcar` (passage de main ARM2), tueur de mémoire (`librehu.service`, `jancar.services`),
codes `KEY_JERRY_*` ([TOUCH.md](TOUCH.md), [AUTOCHIPS.md](AUTOCHIPS.md)). Reste, par ordre d'importance pour
l'usage :

| Manque | Effet probable | État |
|---|---|---|
| Veille Jancar : `enter_suspend_status_to_MCU`, `resume_set_gpio_default`, `set_gpio_default_suspend` (`mt_sleep.c`) ; `spm_vcc5v_enable`, `spm_vdi_enable` (`mt_spm.c`) | broches et alimentations pas mises dans l'état attendu en veille, MCU pas prévenu par sa broche ; consommation, réveil | absent ; le code AC8257 du zip donne la méthode, les valeurs AC8227L sont à lire dans le binaire stock |
| Essai du bloc ARM2 de `backcar` (`CONFIG_ATC_ARM2_ENABLE`, défini dans `backcar.c`) | passage de main de la caméra de recul rapide : code compilé depuis r77 ; si l'ARM2 ne répond jamais, la mise en veille est refusée (`-EBUSY` après 1 s) | à essayer : recul, puis veille |
| Côté Android du recul analogique (`backcar_tvd_*`, `tvd_mode_detect`, `wch_hw_*`, `vVdpHalIsr`) et CMDQ | recul analogique une fois l'ARM2 rendu | absent (long) |
| Sortie vidéo arrière CVBS (`tve_*`, `dpi1_drv.c`, `rear_disp.c`) | pas d'écran arrière | absent (long) |
| UVC Jancar (photos, H.264) | caméras USB / DVR Jancar | absent |
| Tactiles d'autres dalles : Hynitron (`hyn_driver_release_mtk`, `hyn_cst3xx`), Jadard JD9366T, Synaptics DSX ; FocalTech stock V3.4 (nous : V2.0) | dalles d'autres unités sans tactile | absent, pas de sources (le CST3xx de l'AC8257 demande des fonctions de Linux 4.x) |
| Protection d'écriture de l'eMMC (`sw_wp_en`) | notre noyau laisse tout écrire | absent |
| Caméra MTK (ISP, capteurs : 33 fichiers incomplets) | appareils photo MTK ; le recul TP9950 / TP9951 a son pilote | partiel |
| Enregistrement d'écran MetaZone (`0x101DF`, taille et timings) | lu par `cpt_1024_lvds` et `nt35532_fhd_dsi_vdo_truly` comme le stock | code présent, **jamais essayé** : la JCAC10003 V1.1.21R7 n'en a pas ; vu sur une carte JAC_8229C2 (720 × 1280, MIPI) le 16/12/2026 |
| Modules stock de la V1.1.80R6 (`/vendor`) | CRC vérifiés seulement avec ceux de la V1.1.21R7 (r39 : 0 écart) | à vérifier (modules lus dans une sauvegarde V1.1.80R6) |

## Mise à jour du 12/12/2026 (r60 `f77a75bed`, r63 `412ced84d`, r67 à r70)

Nouvelle comparaison : symboles du `vmlinux` stock V1.1.80R6 (`.symtab`) contre le `System.map` de notre build r59,
fichier source de chaque fonction manquante retrouvé par les informations de débogage du stock. 2 335 fonctions et
6 068 objets du stock n'ont pas de symbole chez nous (beaucoup sont des pilotes d'autres dalles tactiles, du débogage
ou des fonctions mises en ligne autrement). Ce qui touche l'unité JCAC10003, du plus simple au plus long :

| Manque | Effet probable | Source chez nous | À faire |
|---|---|---|---|
| `MTK_BTCVSD` (`AudDrv_BTCVSD.c`, DT `mediatek,audio_bt_cvsd`) | son des appels Bluetooth (SCO / CVSD) | présente | **fait**, build r63 (`fbaddb01e`, `aa69de5cb`, `412ced84d`), à tester : `/dev/ebc` |
| Ligne de commande `cpu_config=` (`jancar_setup_cpu_config`, le LK stock passe `cpu_config=off`) | aucun sur l'unité | absente | **rien à faire** : `cpu_config=on` fait seulement croire à 8 CPU (`register_cpu_fake`, `cpus` lu « 0-7 ») ; le LK stock passe `off` |
| `/proc` `gt9xx_disableTP` (GT9xx) | les applis Jancar ne peuvent pas couper le tactile | `GT928/gt9xx_driver.c` | **fait**, build r63 (`ededd3883`), à tester : `/proc/gt9xx_disabletp` |
| PCM ALSA `MultiMedia2_PLayback` (DL2) et `Carplay_Voice_Call_Playback` ; `Ext_Speaker_Amp_Change_Ex`, `Apply_Speaker_Gain` (machine `mediatek,ac8227l-soc-machine`) | 13 PCM sur 15 : le HAL audio stock ne trouve pas DL2 ni la voix CarPlay | `mt8127/mt_soc_pcm_dl2.c`, `mt8127/mt_soc_pcm_carplay_call.c` | DL2 **fait**, build r63 (`2a6efc4bc`) ; voix CarPlay **faite**, build r70 (`77f9eea16`, DL2 + gain matériel 1, contrôle « Audio Carplay Voice Call Volume ») ; à tester : `cat /proc/asound/pcm` (15 PCM attendus) |
| 2e port USB : nœud stock `mediatek,ac8227l-usb11` (dossier `usb21`, pilote hôte `h_musb_*`) ; mode DVR (`usb0=dvre`, attribut `dvr`) | le 2e câble USB ne marche pas ; pas de mode DVR | `drivers/misc/mediatek/usb21/` (copies renommées `h_*` des fichiers usb20, générées par `tools/usb21/mk_usb21.py`) | 2e port **fait**, build r67 (`3ce8ff20c`, hôte seul comme le stock, PHY à `+0x900`, VBUS GPIO38), à tester : clé USB sur le 2e câble ; mode DVR **à faire** (long : `hub.c` modifié par Jancar, voir [KERNEL.md](KERNEL.md)) |
| Sortie vidéo CVBS / écran arrière (`tve_*`, `cvbs`, `dpi1_drv.c`, `rear_disp.c`) | pas de sortie vidéo arrière | absent | porter (long) |
| Côté Android de la caméra de recul analogique (`backcar_tvd_*`, `tvd_mode_detect`, `wch_hw_*`, `vVdpHalIsr`) | recul analogique après la main de l'ARM2 | absent | porter (long) |
| UVC Jancar : photos (`uvc_*still*`) et H.264 (`h264_decode_seq_parameter_set`) | caméras USB / DVR Jancar | absent | porter |
| Tas ION réservé MTK (`ion_reserved_heap_*`) ; `mtkfb_lvds_supply_*`, `lcm_get_index` ; `pwm_led_display_ctrl` | mémoire réservée vidéo ; alimentation LVDS et choix de dalle ; LED | `ion_mm_heap.c`, `ion_drv.c`, `mtkfb.c`, `disp_hal.c` | tas ION **fait**, r69 (`52d1a9315` + `5063dff4e` : tas 5 « ion_reserved_mm_heap » sur `atc-wchdi-disp`, 0x90600000, 20 Mio) ; LVDS **fait**, r69 (`reg-lvds` = `vio28` 2,8 V, probe / arrêt) ; `lcm_index=` **fait**, r69 (sert seulement avec plusieurs pilotes de dalle) ; `pwm_led_display_ctrl` : **rien à faire** (thread de démo des LED PWM, jamais lancé sur l'unité) |

Déjà corrigé ces jours-ci : modules stock acceptés (r57), UART du MCU (r58), pilote vidéo `/dev/Vcodec` (r59),
`jancar_board_id` / `jancar_aux` (r60), faux clavier « MCE IR Keyboard/Mouse » retiré et chemin de la partition MetaZone corrigé (r63 ; clavier : Android croyait à un
clavier physique et cachait le clavier virtuel, même correctif que l'AC8257).

## Résumé

| | Fichiers | Fonctions |
|---|---:|---:|
| Fichiers C / assembleur compilés dans le stock | 2272 | 47500 |
| Présents chez nous, toutes les fonctions | 2021 | |
| Présents chez nous, sans fonction à comparer (assembleur, tables) | 64 | |
| **Présents mais incomplets** | **74** | **220** manquantes |
| **Absents** | **113** | **2160** |

### Par domaine

| Domaine | Fichiers absents | Fonctions | Fichiers incomplets | Fonctions manquantes |
|---|---:|---:|---:|---:|
| Autochips (ARM2, metazone, recul, AV-in, TVD, DI, NR, WCH) : **portés le 07/12/2026**, voir [AUTOCHIPS.md](AUTOCHIPS.md) | 27 | 464 | 0 | 0 |
| Affichage (LCM, mtkfb, DDP, TVE, SMI, ION) | 10 | 189 | 7 | 18 |
| Plateforme (broches, horloges, énergie, mémoire) | 7 | 59 | 11 | 26 |
| Stockage (eMMC, SD) | 1 | 5 | 4 | 11 |
| USB (usb20, usb21, hub, stockage, UVC, CarPlay) | 12 | 250 | 11 | 32 |
| Tactile | 38 | 1019 | 1 | 9 |
| GPU Mali-450 : **porté le 09/12/2026** (colle `platform/mt8127`, voir plus bas) | 5 | 35 | 0 | 0 |
| JPEG | 3 | 45 | 0 | 0 |
| Caméra (ISP, capteurs, objectifs) | 1 | 2 | 33 | 102 |
| Son | 4 | 56 | 3 | 11 |
| Jancar | 4 | 36 | 0 | 0 |
| Connectivité | 1 | 0 | 1 | 1 |
| Noyau générique (sched, fs) | 0 | 0 | 3 | 10 |

## Affichage et démarrage : ce que fait le stock

Désassemblé le 06/12/2026 : `vmlinux` stock (code + DWARF), `lk.img` et ODMDTBO du paquet ACUPG V1.1.80R6.

### Comment l'écran s'allume
1. Le **LK** allume l'écran (logo) avec les réglages de la metazone, puis ajoute à la ligne de commande du noyau
   `lcm=1-cpt_1024_lvds` (`1` = écran déjà allumé), `display_bit=N`, `fps=`, `vram=`.
2. Le LK applique la surcouche **ODMDTBO** au device tree du noyau (par les libellés `__symbols__`).
3. Le noyau stock garde l'écran du LK : `mtkfb` choisit le pilote `cpt_1024_lvds`, ne refait pas l'init, et prend
   les deux alimentations : `reg-lvds` (LDO `vio28`, 2,8 V, dans `mtkfb_probe`) et `reg-lcm` (LDO `vgp1`, 3,3 V,
   dans `lcm_probe`).
4. Le LK ne passe pas `atag,videolfb` : `mtkfb` prend le framebuffer dans le nœud `reserved-memory`
   `atc-framebuffer` (`0x92100000`, 36 Mio sur JCAC10003), l'utilise par `__va()` (zone dans la mémoire du noyau)
   et mappe 1:1 dans le M4U ce framebuffer et les 4 tampons ARM2 (`atc-wchdi-disp`, `atc-arm2-backcar-ui`,
   `atc-arm2-backcar-frame`, `atc-arm2-mdp-out`) : l'OVL peut encore lire le tampon de l'interface de recul laissé
   par le LK / l'ARM2.

### Pilote d'écran stock `cpt_1024_lvds` (reconstruit)
Même base que notre `cpt_clap070wp03xg_lvds` (même découpage en deux fichiers, même `lcm_power_gpio`, même
`reg-lcm` à 3,3 V).

| Réglage (`LCM_PARAMS`) | Défaut stock | Clé metazone (lue si `0x101DF` = `0x51525354`) |
|---|---|---|
| `width` × `height` | 1024 × 600 | `0x101DD` × `0x101DE` |
| `dpi.PLL_CLOCK` | 52 | `0x101EA` |
| `dpi.hsync_pulse_width` / `back_porch` / `front_porch` | 120 / 120 / 80 | `0x101E9` / `0x101E8` / `0x101E7` |
| `dpi.vsync_pulse_width` / `back_porch` / `front_porch` | 10 / 10 / 15 | `0x101E6` / `0x101E5` / `0x101E4` |
| `dpi.clk_pol`, `de_pol`, `vsync_pol`, `hsync_pol` | 1 | `0x101E0`, bits 0 à 3 (bit à 1 = polarité 0) |
| `dpi.lvds_ve_je_mode` (VESA / JEIDA) | 0 | `0x101E1` |
| `dpi.format` | RGB666 si `display_bit=6` (ligne de commande du LK), sinon RGB888 | — |
| `dpi.lvds_tx_en`, `ssc_disable` | 1, 1 | — |
| `dpi.io_driving_current` | 4 | — |
| délai d'alimentation à la reprise | 0 | `0x101A4` |

- GPIO : `lcm_power_gpio` du nœud `mediatek,lcm` (GPIO 30, ajouté par l'ODMDTBO) ; `ac8227l_pin_47` et
  `ac8227l_pin_23` du nœud `mediatek,ac8227l-gpio-ioctl` (gardés pour la reprise).
- `lcm_init` est vide : l'écran est allumé par le LK.
- Veille : GPIO d'alimentation à 0, 20 ms, coupe `vgp1`. Reprise : rallume `vgp1` et le GPIO ; si le délai
  metazone est > 2, un fil coupe le bit 14 du registre PMIC `0x506`, attend ce délai et le remet.

### Pilote d'écran MIPI stock `nt35532_fhd_dsi_vdo_truly` (reconstruit le 16/12/2026)
Le noyau stock (21R7 et 80R6) contient un 2e pilote, placé **avant** `cpt_1024_lvds` dans `lcm_driver_list` : le LK
passe `lcm_index=0` sur les cartes à dalle MIPI (JAC_8229C2 : 720 × 1280 portrait montée en paysage, même dalle que
l'UJC201) et `lcm_index=1` sur les JCAC10003 LVDS. Avec seulement `cpt_1024_lvds`, notre noyau envoyait des réglages
LVDS à une dalle MIPI : écran inutilisable (vu le 16/12/2026). Le nom vient d'un pilote MediaTek, mais le code ne
dépend pas de la puce : tout est lu en MetaZone.

| Réglage (`LCM_PARAMS`) | Défaut stock | Clé metazone (lue si `0x101DF` = `0x51525354`) |
|---|---|---|
| `type`, `dsi.mode` | DSI, `SYNC_PULSE_VDO_MODE` | — |
| `width` × `height` (= `vertical_active_line`, `horizontal_active_pixel`) | 1024 × 600 | `0x101DD` × `0x101DE` |
| `dsi.LANE_NUM` | 4 | `0x101DA` |
| `dsi.PLL_CLOCK` | 170 | `0x101DC` |
| `dsi.horizontal_sync_active` / `backporch` / `frontporch` | 40 / 160 / 120 | `0x101E9` / `0x101E8` / `0x101E7` |
| `dsi.vertical_sync_active` / `backporch` / `frontporch` | 2 / 23 / 10 | `0x101E6` / `0x101E5` / `0x101E4` |
| `dsi.data_format`, `PS`, `packet_size` | RGB, MSB d'abord, RGB888 ; 24 bits ; 256 | — |
| `dsi.CLK_HS_POST`, `ssc_disable`, `cont_clock` | 36, 1, 1 | — |
| délai d'alimentation à la reprise | 0 | `0x101A4` |
| table d'init MIPI | aucune | longueur `0x101DB` (≤ 1000), binaires `0x100A5`… de 100 octets |

- Table : `<n> <cmd> <n − 1 octets>` par commande, `03 FF FF <ms>` pour une attente, `00` à la fin ; envoyée par
  `dsi_set_cmdq_V2` à chaque reprise (le LK l'envoie au démarrage, `lcm_init` est vide).
- Veille : `28` (écran éteint), `10` (sommeil), 120 ms, coupe `vgp1` puis VMCH (registre PMIC `0x506` bit 14).
  Reprise : `vgp1`, `lcm_power_gpio` à 1, reset à 0 ; si le délai metazone est > 2, coupure complète (VMCH, GPIO
  d'alimentation, `ac8227l_pin_23` 5 V) pendant ce délai ; 20 ms, reset à 1, 30 ms, table d'init.
- Différences avec le stock : bornes vérifiées en lisant la table (le stock peut écrire hors de `init_setting[]`) ;
  sans `lcm_index=`, LibreHU prend `cpt_1024_lvds` (le stock prend le pilote 0, MIPI).
- Source : DWARF du `vmlinux` stock 21R7 (`NT35532_FHD_DSI_VDO_TRULY.c`, lignes 64 à 405), mêmes chaînes en 80R6.
  Décalages de `LCM_PARAMS` vérifiés sur l'objet compilé. **Essayé le 16/12/2026 sur une carte JAC_8229C2** (r78, avec le
  ramdisk V1.1.80R6 de l'unité) : démarre, écran OK ([STATUS.md](STATUS.md#essais-sur-la-carte-jac_8229c2-écran-mipi-720--1280)).

### Réglages d'image Jancar (PQ) : structure plus courte que le stock
- `DISP_PQ_PARAM` du stock (DWARF du `vmlinux` V1.1.21R7) : 0x30 octets = `u4SHPGain`, `u4SatGain`, `u4Contrast`,
  `u4Brightness`, `u4HueAdj[4]`, `u4SatAdj[4]` ; le nôtre (`dispsys/ddp_drv.h`) : 0x28 octets, sans contraste ni
  luminosité. La taille fait partie du numéro d'ioctl : `DISP_IOCTL_SET_PQPARAM` / `SET_PQ_CAM_PARAM` /
  `SET_PQ_GAL_PARAM` valent `0x4030xxxx` côté stock et `0x4028xxxx` chez nous.
- `/vendor/bin/pq` (service `pq` de `init.ac8227l.rc`) envoie au démarrage `0x49c07835` (TDSHP, accepté),
  `0x40307839` et `0x4030783b` (refusés) ; les réglages d'image Jancar passent par `libPQjni.so` / `libjni_pq.so`.
- Effet vu sur une JAC_8229C2 : noirs plus profonds qu'avec le noyau stock. À faire si l'on veut le rendu stock et
  des réglages d'image actifs : porter la structure 0x30 et l'usage stock de `u4Contrast` / `u4Brightness` dans le
  moteur COLOR (fonctions à relire dans le `vmlinux` stock).
- `DDP_GAMMA_SUPPORT` : actif dans le stock (`g_gamma_lut`, `bls_gamma_tuning`), commenté chez nous ; table par défaut
  linéaire dans les deux, donc sans effet tant qu'aucune table n'est chargée.

### Ce qui manque à notre noyau pour garder l'écran et démarrer
| # | Écart | Effet probable | Correction |
|---|---|---|---|
| 1 | `CUSTOM_KERNEL_LCM="cpt_clap070wp03xg_lvds"`, `LCM_WIDTH` × `LCM_HEIGHT` = 1280 × 800 | avec un seul pilote compilé, `disp_hal.c` le prend quel que soit `lcm=` : réglages 1280 × 800 sur l'écran 1024 × 600 allumé par le LK | **fait** (06/12/2026) : pilote `drivers/misc/mediatek/lcm/cpt_1024_lvds/`, config `cpt_1024_lvds`, 1024 × 600 |
| 2 | DT sans `firmware/android/fstab` (libellé `fstab`) ni `odm` (libellé `odm`) ; les 23 autres libellés visés par l'ODMDTBO existent | le LK ne peut pas appliquer l'ODMDTBO (`ufdt_apply_overlay() failed!`) : pas de fstab, donc Android ne monte ni `/system` ni `/vendor` ; pas de `lcm_power_gpio`, tactile, BD37534… | **fait** (06/12/2026) : 2 nœuds vides dans `ac8227l_dtbo.dts`, comme dans le DT stock |
| 3 | pas de pilote metazone (`MetaZone_Read`) | réglages par défaut (1024 × 600) au lieu de ceux de l'unité ; faux si l'écran ou le mode VESA / JEIDA diffère | **fait** (07/12/2026) : pilote `metazone` porté du dépôt AC8257 ; le `MetaZone_Read` faible de `mt8127_stubs.c` ne sert plus |
| 4 | `mtkfb` ne prend pas `reg-lvds` (`vio28`) | pas grave pour l'instant : `vio28` est `regulator-always-on` dans notre DT | ajouter `mtkfb_get_lvds_supply` / `_enable` / `_disable` (2,8 V) plus tard |
| 5 | horloges d'affichage | une horloge DISP qu'aucun pilote ne prend est coupée à la fin du démarrage (`clk_disable_unused`) | **fait** (06/12/2026) : `clk_ignore_unused` dans la ligne de commande des images de la CI ; à retirer quand chaque horloge aura son pilote |
| 6 | options `ATC_*` de `ac8227l_defconfig` (`ATC_METAZONE`, `ATC_BACKCAR`, `ATC_CONTROL_LVDS_SUPP`…) | sans effet : aucune n'existe dans notre arbre | **fait** (07/12/2026) : `drivers/misc/autochips/Kconfig` ; restent sans effet `ATC_AOSP_ENHANCEMENT` et `ATC_CONTROL_LVDS_SUPP` |
| 7 | `DPI_ConfigLVDS` / `DPI_LVDS_Enable` : `LVDSTX_ANA_CTL2` = `0x00c10fb3` (MT8127) ; pas de mode JEIDA | le stock écrit `0x00c10fbf` ; en JEIDA (`lvds_ve_je_mode` = 1), il écrit `0x492492` dans `LVDS_R_SEL`, `G_SEL`, `B_SEL` | **fait** (06/12/2026) : comme le stock |
| 8 | `mtkfb` attend `atag,videolfb` (absent) | probe -12, pas de `/dev/graphics/fb0`, écran noir (essai r49) | **fait** (09/12/2026, `095b1bc80`) : nœud `atc-framebuffer` et `__va()` comme le stock |
| 9 | tampons ARM2 pas mappés dans le M4U | fautes M4U `DISP_OVL_0` en boucle puis reset watchdog (essai r51) | **fait** (09/12/2026, `27431b1f6`) : `disphal_config_m4u_table` comme le stock, à essayer |

Inconnu : ce que fait le LK quand l'ODMDTBO ne s'applique pas (il démarre peut-être sans). Les autres écarts de
config avec le stock sont listés dans [STATUS.md](STATUS.md) (GPU, codec vidéo, USB 1.1…).

## Méthode et limites

- Liste des fichiers compilés du stock et des fonctions définies dans chacun : unités de compilation du DWARF (`llvm-dwarfdump`), fonctions dont le fichier de déclaration est ce fichier même (les fonctions des en-têtes inclus ne comptent pas).
- Notre fichier : même chemin, ou `ac8227l` remplacé par `mt8127` (le stock nomme ses dossiers `ac8227l`).
- Une fonction « manque » si son nom n'apparaît pas dans notre fichier (commentaires et chaînes retirés). On compare des **noms**, pas le code : une fonction présente peut être différente du stock, et une fonction renommée compte comme manquante.
- Noms sans doute produits par une macro (`SYSCALL_DEFINE`, `DEVICE_ATTR`, `module_platform_driver`…) : 756 noms dans 144 fichiers, comptés à part (section « À vérifier »), pas dans les totaux.
- Colonne **AC8257** : même fichier dans notre noyau AC8257 4.9 (`LibreHU/android_kernel_autochips_ac8257_4.9`, `stable-4.9.337`, dossiers `ac8257`) = source possible pour le porter. Le nombre entre parenthèses = fonctions du stock AC8227L absentes de ce fichier AC8257.
- Outils et données brutes (TSV) : dépôt privé du projet.

## Fichiers absents (113)

### Autochips (ARM2, metazone, recul, AV-in, TVD, DI, NR, WCH)

Portés le 07/12/2026 depuis l'AC8257 (tableau gardé comme référence au commit `a17b44f`) : 307 des 363 noms ATC du
`vmlinux` stock existent maintenant ; ce qui reste est dans [AUTOCHIPS.md](AUTOCHIPS.md).

| Fichier stock | Fonctions | AC8257 4.9 |
|---|---:|---|
| `drivers/misc/mediatek/metazone/metazone_drv.c` | 44 | `drivers/misc/autochips/metazone/metazone_drv.c` (4) |
| `drivers/misc/autochips/libosal/osal_mod.c` | 5 | `drivers/misc/autochips/libosal/osal_mod.c` (0) |
| `drivers/misc/autochips/libosal/osai/os_linux_msg_q.c` | 12 | `drivers/misc/autochips/libosal/osai/os_linux_msg_q.c` (0) |
| `drivers/misc/autochips/avin/src/avin_mod.c` | 26 | `drivers/misc/autochips/avin/src/avin_mod.c` (2) |
| `drivers/misc/autochips/avin/src/avin_hal.c` | 13 | `drivers/misc/autochips/avin/src/avin_hal.c` (8) |
| `drivers/misc/autochips/tvd/src/tvd_mod.c` | 9 | `drivers/misc/autochips/tvd/src/tvd_mod.c` (0) |
| `drivers/misc/autochips/tvd/src/tvd_if.c` | 12 | `drivers/misc/autochips/tvd/src/tvd_if.c` (1) |
| `drivers/misc/autochips/tvd/src/tvd_driver.c` | 34 | `drivers/misc/autochips/tvd/src/tvd_hal.c` (3) |
| `drivers/misc/autochips/dualarm/dual_hal.c` | 16 | `drivers/misc/autochips/dualarm/dual_hal.c` (0) |
| `drivers/misc/autochips/dualarm/dualarm.c` | 12 | `drivers/misc/autochips/dualarm/dualarm.c` (0) |
| `drivers/misc/autochips/arm2_log/atc_arm2_log.c` | 5 | `drivers/misc/autochips/arm2_log/atc_arm2_log.c` (2) |
| `drivers/misc/autochips/wch/wch_drv.c` | 18 | `drivers/misc/autochips/wch/wch_drv.c` (0) |
| `drivers/misc/autochips/wch/wch_if.c` | 35 | `drivers/misc/autochips/wch/wch_if.c` (4) |
| `drivers/misc/autochips/wch/hal/wch_hal.c` | 19 | `drivers/misc/autochips/wch/hal/wch_hal.c` (0) |
| `drivers/misc/autochips/nr/AC8227L/src/nr_drv.c` | 7 | `drivers/misc/autochips/nr/src/nr_drv.c` (0) |
| `drivers/misc/autochips/nr/AC8227L/src/nr_if.c` | 29 | `drivers/misc/autochips/nr/src/nr_if.c` (0) |
| `drivers/misc/autochips/nr/AC8227L/src/nr_hal.c` | 19 | `drivers/misc/autochips/nr/src/nr_hal.c` (0) |
| `drivers/misc/autochips/di/pmx/pmx_for_bringup.c` | 2 | `drivers/misc/autochips/di/pmx/pmx_for_bringup.c` (0) |
| `drivers/misc/autochips/di/pmx/pmx_hal.c` | 40 | `drivers/misc/autochips/di/pmx/pmx_hal.c` (3) |
| `drivers/misc/autochips/di/vdp/vdp_api.c` | 33 | `drivers/misc/autochips/di/vdp/vdp_api.c` (2) |
| `drivers/misc/autochips/di/vdp/vdp_hal.c` | 23 | `drivers/misc/autochips/di/vdp/vdp_hal.c` (1) |
| `drivers/misc/autochips/di/di/di_drv.c` | 7 | `drivers/misc/autochips/di/di/di_drv.c` (0) |
| `drivers/misc/autochips/di/di/di_hal.c` | 13 | `drivers/misc/autochips/di/di/di_hal.c` (1) |
| `drivers/misc/autochips/di/di/di_if.c` | 5 | `drivers/misc/autochips/di/di/di_if.c` (0) |
| `drivers/misc/autochips/di/di/di_vfy.c` | 3 | `drivers/misc/autochips/di/di/di_vfy.c` (2) |
| `drivers/misc/autochips/backcar/backcar.c` | 13 | `drivers/misc/autochips/backcar/backcar.c` (0) |
| `drivers/misc/autochips/boot_state/boot_state.c` | 10 | `drivers/misc/autochips/boot_state/boot_state.c` (0) |

### Affichage (LCM, mtkfb, DDP, TVE, SMI, ION)

| Fichier stock | Fonctions | AC8257 4.9 |
|---|---:|---|
| `drivers/misc/mediatek/lcm/NT35532_FHD_DSI_VDO_TRULY/NT35532_FHD_DSI_VDO_TRULY.c` | 9 | non |
| `drivers/misc/mediatek/lcm/CPT_1024_LVDS/cpt_1024_lvds.c` | 10 | non |
| `drivers/misc/mediatek/lcm/CPT_1024_LVDS/lcm_drv_cpt_1024_lvds.c` | 6 | non |
| `drivers/misc/mediatek/tve/tve_dev.c` | 45 | non |
| `drivers/misc/mediatek/tve/tve_drv.c` | 8 | non |
| `drivers/misc/mediatek/tve/tve_ctrl.c` | 83 | non |
| `drivers/misc/mediatek/tve/tve_hal.c` | 4 | non |
| `drivers/misc/mediatek/tve/tve_test.c` | 2 | non |
| `drivers/misc/mediatek/video/ac8227l/dispsys/rear_disp.c` | 10 | non |
| `drivers/staging/android/ion/mtk/ion_reserved_heap.c` | 12 | `drivers/staging/android/ion/mtk/ion_reserved_heap.c` (1) |

### Plateforme (broches, horloges, énergie, mémoire)

| Fichier stock | Fonctions | AC8257 4.9 |
|---|---:|---|
| `arch/arm/crypto/aesbs-core.S` | assembleur | non |
| `arch/arm/crypto/sha256-core.S` | assembleur | non |
| `drivers/misc/mediatek/met_drv/met_api.c` | 35 | `drivers/misc/mediatek/met_drv/met_api.c` (0) |
| `drivers/misc/mediatek/debug_latch/lastpc/ac8227l/lastpc_plt.c` | 4 | non |
| `drivers/misc/mediatek/rdi/rdi-main.c` | 5 | `drivers/misc/mediatek/rdi/rdi-main.c` (0) |
| `drivers/clk/mediatek/clkdbg_ac8227l.c` | 14 | `drivers/clk/mediatek/clkdbg_ac8257.c` (1) |
| `drivers/clk/mediatek/clkchk_ac8227l.c` | 1 | non |

### Stockage (eMMC, SD)

| Fichier stock | Fonctions | AC8257 4.9 |
|---|---:|---|
| `drivers/mmc/host/mediatek/ac8227l/mt_dbg.c` | 5 | non |

### USB (usb20, usb21, hub, stockage, UVC, CarPlay)

| Fichier stock | Fonctions | AC8257 4.9 |
|---|---:|---|
| `drivers/misc/mediatek/usb20/ac8227l/carplay.c` | 22 | `drivers/misc/mediatek/usb20/ac8257/carplay.c` : mêmes noms de fonctions ; **porté le 08/12/2026** (`usb20/mt8127/carplay.c`, [CARPLAY.md](CARPLAY.md)) |
| `drivers/misc/mediatek/usb20/musb_debugfs.c` | 9 | `drivers/misc/mediatek/usb20/musb_debugfs.c` (2) |
| `drivers/misc/mediatek/usb21/ac8227l/usb20.c` | 35 | non |
| `drivers/misc/mediatek/usb21/ac8227l/usb20_phy.c` | 13 | non |
| `drivers/misc/mediatek/usb21/ac8227l/usb20_host.c` | 15 | non |
| `drivers/misc/mediatek/usb21/ac8227l/usb20_otg_if.c` | 34 | non |
| `drivers/misc/mediatek/usb21/musb_core.c` | 52 | non |
| `drivers/misc/mediatek/usb21/musb_virthub.c` | 5 | non |
| `drivers/misc/mediatek/usb21/musb_host.c` | 35 | non |
| `drivers/misc/mediatek/usb21/musbhsdma.c` | 16 | non |
| `drivers/misc/mediatek/usb21/musb_debugfs.c` | 9 | non |
| `drivers/media/usb/uvc/nalu.c` | 5 | non |

### Tactile

| Fichier stock | Fonctions | AC8257 4.9 |
|---|---:|---|
| `drivers/input/touchscreen/mediatek/GT928/hyn_cst3xx.c` | 54 | non |
| `drivers/input/touchscreen/mediatek/GT928/hyn_update_firmware.c` | 20 | non |
| `drivers/input/touchscreen/mediatek/GT928/cst3xes.c` | 10 | non |
| `drivers/input/touchscreen/mediatek/jdchipset/jadard_module.c` | 11 | non |
| `drivers/input/touchscreen/mediatek/jdchipset/jadard_ic_JD9366T.c` | 117 | non |
| `drivers/input/touchscreen/mediatek/jdchipset/jadard_common.c` | 24 | non |
| `drivers/input/touchscreen/mediatek/jdchipset/jadard_platform.c` | 20 | non |
| `drivers/input/touchscreen/mediatek/jdchipset/jadard_debug.c` | 42 | non |
| `drivers/input/touchscreen/mediatek/jdchipset/jadard_sorting.c` | 47 | non |
| `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_core.c` | 36 | `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_core.c` (12) |
| `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_ex_fun.c` | 40 | `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_ex_fun.c` (17) |
| `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_ex_mode.c` | 10 | `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_ex_mode.c` (1) |
| `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_gesture.c` | 14 | `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_gesture.c` (0) |
| `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_esdcheck.c` | 14 | `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_esdcheck.c` (0) |
| `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_point_report_check.c` | 6 | `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_point_report_check.c` (2) |
| `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_proximity.c` | 0 | `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_proximity.c` (0) |
| `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_flash.c` | 39 | `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_flash.c` (8) |
| `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_flash/focaltech_upgrade_ft8201ab.c` | 6 | non |
| `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_i2c.c` | 6 | `drivers/input/touchscreen/mediatek/focaltech_touch/focaltech_i2c.c` (6) |
| `drivers/input/touchscreen/mediatek/synaptics_dsx/synaptics_dsx_rmi_dev.c` | 20 | non |
| `drivers/input/touchscreen/mediatek/synaptics_dsx/synaptics_dsx_test_reporting.c` | 160 | non |
| `drivers/input/touchscreen/mediatek/synaptics_dsx/synaptics_dsx_i2c.c` | 61 | non |
| `drivers/input/touchscreen/mediatek/synaptics_dsx/synaptics_dsx_fw_update.c` | 87 | non |
| `drivers/input/touchscreen/mediatek/hyn_driver_release_mtk/hyn_core.c` | 18 | non |
| `drivers/input/touchscreen/mediatek/hyn_driver_release_mtk/hyn_lib/hyn_i2c.c` | 3 | non |
| `drivers/input/touchscreen/mediatek/hyn_driver_release_mtk/hyn_lib/hyn_spi.c` | 0 | non |
| `drivers/input/touchscreen/mediatek/hyn_driver_release_mtk/hyn_lib/hyn_ts_ext.c` | 13 | non |
| `drivers/input/touchscreen/mediatek/hyn_driver_release_mtk/hyn_lib/hyn_fs_node.c` | 10 | non |
| `drivers/input/touchscreen/mediatek/hyn_driver_release_mtk/hyn_lib/hyn_tool.c` | 4 | non |
| `drivers/input/touchscreen/mediatek/hyn_driver_release_mtk/hyn_lib/hyn_gesture.c` | 5 | non |
| `drivers/input/touchscreen/mediatek/hyn_driver_release_mtk/hyn_lib/hyn_prox.c` | 3 | non |
| `drivers/input/touchscreen/mediatek/hyn_driver_release_mtk/hyn_chips/hyn_cst66xx.c` | 21 | non |
| `drivers/input/touchscreen/mediatek/hyn_driver_release_mtk/hyn_chips/hyn_cst3240.c` | 16 | non |
| `drivers/input/touchscreen/mediatek/hyn_driver_release_mtk/hyn_chips/hyn_cst92xx.c` | 20 | non |
| `drivers/input/touchscreen/mediatek/hyn_driver_release_mtk/hyn_chips/hyn_cst3xx.c` | 15 | non |
| `drivers/input/touchscreen/mediatek/hyn_driver_release_mtk/hyn_chips/hyn_cst7xx.c` | 16 | non |
| `drivers/input/touchscreen/mediatek/hyn_driver_release_mtk/hyn_chips/hyn_cst8xxT.c` | 16 | non |
| `drivers/input/touchscreen/mediatek/hyn_driver_release_mtk/hyn_chips/hyn_cst226se.c` | 15 | non |

### GPU Mali-450

Porté le 09/12/2026 : colle `platform/mt8127/` reprise du noyau 3.18 GPL de la BQ Aquaris M10 (même chemin
`mali_r8p0-00dev0`), comparée au `platform/ac8227l` stock désassemblé (mêmes fonctions, chaînes et `mali_gpu_data`) ;
écarts du stock reportés (compatibles `ac8227l-mfg` / `ac8227l-scpsys`, GPU allumé à la fin de `mali_pmm_init`,
suspend / reprise du domaine MFG chaînés, attente de `mtk_mfg_is_ready()` dans `mali_probe`, `late_initcall`).
GED avec un `mt_gpufreq.h` bouchon (1 niveau : le stock n'a pas de pilote gpufreq). `mtk_mali_kernel.c` était
déjà dans l'arbre. Le tableau ci-dessous date d'avant le portage.

| Fichier stock | Fonctions | AC8257 4.9 |
|---|---:|---|
| `drivers/misc/mediatek/gpu/gpu_mali/mali_utgard/mali/mali_r8p0-00dev0/__malidrv_build_info.c` | 0 | non |
| `drivers/misc/mediatek/gpu/gpu_mali/mali_utgard/mali/mali_r8p0-00dev0/platform/ac8227l/platform.c` | 11 | non |
| `drivers/misc/mediatek/gpu/gpu_mali/mali_utgard/mali/mali_r8p0-00dev0/platform/ac8227l/platform_pmm.c` | 15 | non |
| `drivers/misc/mediatek/gpu/gpu_mali/mali_utgard/mediatek/mtk_mali_kernel.c` | 1 | non |
| `drivers/misc/mediatek/gpu/gpu_mali/mali_utgard/mali/mali_r8p0-00dev0/platform/ac8227l/arm_core_scaling.c` | 8 | non |

### JPEG

| Fichier stock | Fonctions | AC8257 4.9 |
|---|---:|---|
| `drivers/misc/mediatek/jpeg/v1/jpeg_drv_6589_enc.c` | 25 | non |
| `drivers/misc/mediatek/jpeg/v1/jpeg_drv_6589_dec.c` | 0 | non |
| `drivers/misc/mediatek/jpeg/v1/jpeg_drv.c` | 20 | non |

### Caméra (ISP, capteurs, objectifs)

| Fichier stock | Fonctions | AC8257 4.9 |
|---|---:|---|
| `drivers/misc/mediatek/imgsensor/src/ac8227l/tp9950_yuv/TP9951_yuv_sensor.c` | 2 | non |

### Son

| Fichier stock | Fonctions | AC8257 4.9 |
|---|---:|---|
| `sound/soc/codecs/tda7729.c` | 16 | `sound/soc/codecs/tda7729.c` (1) |
| `sound/soc/mediatek/ac8227l/mt_soc_pcm_dl2.c` | 19 | non |
| `sound/soc/mediatek/ac8227l/mt_soc_pcm_4wired_i2s0_awb.c` | 0 | non |
| `sound/soc/mediatek/ac8227l/mt_soc_pcm_carplay_call.c` | 21 | non |

### Jancar

| Fichier stock | Fonctions | AC8257 4.9 |
|---|---:|---|
| `drivers/misc/jancar/gpios/gpios.c` | 7 | non |
| `drivers/misc/jancar/ir_tv/irtv.c` | 13 | non |
| `drivers/misc/jancar/mfi_encrypt/mfi_encrypt.c` | 14 | non |
| `drivers/media/rc/keymaps/rc-jancar.c` | 2 | `drivers/media/rc/keymaps/rc-jancar.c` (0) |

Reconstruits depuis le binaire stock (infos de débogage, désassemblage) :
- `gpios` (07/12/2026) : `/dev/gpios_ioctl`, `/proc/jancar/app_mute`, LED ;
- `ir_tv` (08/12/2026) : `/dev/ir_tv`, trames NEC sans porteuse sur `ac8227l_pin_35`, ioctls `0x40046a40` /
  `0x40046a41` appelés par `libJanCarIVI.so` (ivi-services) ;
- `rc-jancar` (08/12/2026) : NEC, code N vers touche N (1 à `KEY_MAX`), pour le nœud `gpio-ir-receiver` de l'ODMDTBO.

`mfi_encrypt` (puce I2C `jancar,mfi_encrypt` à 0x62 de l'ODMDTBO) n'est pas la puce d'authentification Apple :
c'est un contrôle anti-copie Jancar. La lecture de `/proc/mfi_encrypt` envoie 8 octets aléatoires à la puce,
relit 10 octets et compare avec un calcul qui utilise une clé de 16 octets écrite dans le noyau stock ; elle
répond `1` ou `0`. Aucune appli, bibliothèque ni binaire de `/system` et `/vendor` d'une unité JCAC10003
(V1.1.21R7) ne lit ce fichier. Reconstruit le 08/12/2026 (`drivers/misc/jancar/mfi_encrypt/`, clé publiée avec
l'accord de l'utilisateur) ; calcul comparé à l'assembleur stock sur 10 000 réponses (0 différence), pas essayé
sur une puce.

### Connectivité

| Fichier stock | Fonctions | AC8257 4.9 |
|---|---:|---|
| `net/wireless/regdb.c` | 0 | non |

## Fichiers incomplets (74)

Colonne « dans AC8257 » : fonctions manquantes chez nous qu'on trouve dans le fichier AC8257 correspondant.

### Affichage (LCM, mtkfb, DDP, TVE, SMI, ION)

| Notre fichier | Présentes | Fonctions manquantes | Dans AC8257 |
|---|---:|---|---|
| `drivers/misc/mediatek/video/mt8127/dispsys/ddp_path.c` | 64 / 65 | `disp_path_config_OVL_RDMA` | aucune |
| `drivers/misc/mediatek/video/mt8127/dispsys/dpi1_drv.c` | 67 / 69 | `DPI1_BackgroudSetting`, `DPI1_GET_TOPCKGEN_IO` | pas de fichier |
| `drivers/misc/mediatek/video/mt8127/dispsys/ddp_cmdq.c` | 65 / 67 | `cmdq_all_clock`, `cmdq_disable_all_clock` | pas de fichier |
| `drivers/misc/mediatek/video/mt8127/videox/mtkfb.c` | 62 / 68 | `disp_dualarm_isr_handler`, `displayPathSwitchMode`, `mtkfb_fb_reserve_mem_free`, `mtkfb_get_lvds_supply`, `mtkfb_lvds_supply_disable`, `mtkfb_update_rdma1_handler` | `disp_dualarm_isr_handler`, `mtkfb_fb_reserve_mem_free` |
| `drivers/misc/mediatek/video/mt8127/videox/disp_hal.c` | 55 / 56 | `disphal_config_m4u_table` | pas de fichier |
| `drivers/misc/mediatek/smi/variant/smi_variant_config_8127.c` | 0 / 5 | `ac8227l_hdmi4k_setting`, `ac8227l_hdmi_setting`, `ac8227l_init_setting`, `ac8227l_vp_setting`, `ac8227l_vr_setting` | pas de fichier |
| `drivers/staging/android/ion/mtk/ion_drv.c` | 27 / 28 | `reserve_memory_display_fn` | aucune |

### Plateforme (broches, horloges, énergie, mémoire)

| Notre fichier | Présentes | Fonctions manquantes | Dans AC8257 |
|---|---:|---|---|
| `arch/arm/mm/mmu.c` | 42 / 44 | `early_fixmap_init`, `early_fixmap_shutdown` | `early_fixmap_init`, `early_fixmap_shutdown` |
| `drivers/pinctrl/mediatek/pinctrl-mt8127.c` | 5 / 9 | `ac8227l_ies_smt_set`, `ac8227l_pinctrl_probe`, `ac8227l_spec_set_gpio_mode`, `init_gpio_mipi_smt` | aucune |
| `drivers/amba/bus.c` | 32 / 33 | `id_show` | aucune |
| `drivers/misc/mediatek/base/power/mt8127/mt_spm.c` | 12 / 16 | `pllgp2_init`, `spm_vcc5v_enable`, `spm_vdi_enable`, `tvdpll_init` | pas de fichier |
| `drivers/misc/mediatek/base/power/mt8127/mt_cpufreq.c` | 43 / 45 | `is_cpufreq_disabled_by_ptpod`, `mt_cpufreq_cur_vproc` | pas de fichier |
| `drivers/misc/mediatek/base/power/mt8127/mt_sleep.c` | 10 / 13 | `enter_suspend_status_to_MCU`, `resume_set_gpio_default`, `set_gpio_default_suspend` | pas de fichier |
| `drivers/misc/mediatek/base/power/mt8127/mt_ptp.c` | 49 / 51 | `_mt_ptp_aee_init`, `create_procfs` | pas de fichier |
| `drivers/misc/mediatek/auxadc/mt_auxadc.c` | 100 / 105 | `get_jancar_board_id`, `show_jancar_aux`, `show_jancar_board_id`, `store_jancar_aux`, `store_jancar_board_id` | **fait le 12/12/2026** : `jancar_board_id` (canaux 14 / 15, table stock de 129 cartes), `jancar_aux`, plus `jancar_board_adc` (valeurs brutes) |
| `drivers/misc/mediatek/pwm/mt_pwm.c` | 44 / 45 | `pwm_led_display_ctrl` | pas de fichier |
| `drivers/misc/mediatek/mem/mtk_meminfo.c` | 7 / 8 | `vmap_reserved_mem` | `vmap_reserved_mem` |
| `drivers/misc/mediatek/emi_bwl/mt8127/emi_bwl.c` | 9 / 10 | `emi_bwl_probe` | pas de fichier |

### Stockage (eMMC, SD)

| Notre fichier | Présentes | Fonctions manquantes | Dans AC8257 |
|---|---:|---|---|
| `drivers/mmc/core/core.c` | 95 / 96 | `is_enter_qb` | aucune |
| `drivers/mmc/core/host.c` | 18 / 19 | `sd_get_bus_width` | aucune |
| `drivers/mmc/core/debugfs.c` | 14 / 17 | `mmc_sw_wp_fops_open`, `mmc_sw_wp_state_get`, `mmc_sw_wp_state_set` | `mmc_sw_wp_state_get`, `mmc_sw_wp_state_set` |
| `drivers/mmc/host/mediatek/mt8127/mt8127-sd.c` | 62 / 68 | `emmc_get_write_protect_region`, `get_wp_partname`, `is_in_wp_area`, `msdc_dump_register`, `msdc_get_cd`, `msdc_tune_write` | pas de fichier |

### USB (usb20, usb21, hub, stockage, UVC, CarPlay)

| Notre fichier | Présentes | Fonctions manquantes | Dans AC8257 |
|---|---:|---|---|
| `drivers/misc/mediatek/usb20/mt8127/usb20.c` | 32 / 35 | `ac8227_usb_resume`, `ac8227_usb_suspend`, `mt_usb_set_mode` | `mt_usb_set_mode` |
| `drivers/misc/mediatek/usb20/mt8127/usb20_phy.c` | 11 / 13 | `usb_phy_recover_for_host`, `usb_phy_reset` | `usb_phy_reset` |
| `drivers/misc/mediatek/usb20/mt8127/usb20_host.c` | 15 / 16 | `new_usb_set_vbus` | aucune |
| `drivers/misc/mediatek/usb20/musb_core.c` | 58 / 59 | `dual_role_init` | aucune |
| `drivers/usb/core/hub.c` | 122 / 127 | `cancel_poll_device_description`, `get_bs_event`, `is_mass_storage`, `is_uvc`, `poll_disc_event` | `cancel_poll_device_description`, `get_bs_event`, `is_mass_storage`, `is_uvc`, `poll_disc_event` |
| `drivers/usb/storage/transport.c` | 21 / 22 | `is_dongle` | `is_dongle` |
| `drivers/media/usb/uvc/uvc_queue.c` | 26 / 32 | `uvc_alloc_still_buffer`, `uvc_dequeue_still_buffer`, `uvc_free_still_buffers`, `uvc_query_still_buffer`, `uvc_still_buffer_finish`, `uvc_still_buffer_prepare` | aucune |
| `drivers/media/usb/uvc/uvc_v4l2.c` | 17 / 19 | `uvc_v4l2_set_still_format`, `uvc_v4l2_try_still_format` | aucune |
| `drivers/media/usb/uvc/uvc_video.c` | 39 / 47 | `get_still_offset`, `uvc_commit_still`, `uvc_get_still_ctrl`, `uvc_probe_still`, `uvc_set_still_ctrl`, `uvc_still_image_enable`, `uvc_still_image_get_frame`, `uvc_trigger_still` | aucune |
| `drivers/media/usb/uvc/uvc_ctrl.c` | 31 / 32 | `uvc_xu_ctrll_ReadChip` | aucune |
| `drivers/media/usb/uvc/uvc_status.c` | 10 / 12 | `uvc_status_resume`, `uvc_status_suspend` | aucune |

### Tactile

| Notre fichier | Présentes | Fonctions manquantes | Dans AC8257 |
|---|---:|---|---|
| `drivers/input/touchscreen/mediatek/GT928/gt9xx_driver.c` | 35 / 44 | `gt9xx_disableTP_read_proc`, `gt9xx_disableTP_write_proc`, `gt9xx_props_show`, `gt9xx_props_store`, `gtp_have_touch_key_handle`, `gtp_init_ext_watchdog`, `tpd_disable_tp`, `tpd_soft_reset_SWD`, `tpd_soft_reset_handle` | `gt9xx_props_show`, `gt9xx_props_store` |

### Caméra (ISP, capteurs, objectifs)

| Notre fichier | Présentes | Fonctions manquantes | Dans AC8257 |
|---|---:|---|---|
| `drivers/misc/mediatek/cameraisp/src/mt8127/camera_isp.c` | 75 / 77 | `CAMIO_DumpRegOpen`, `ISP_DumpRegOpen` | aucune |
| `drivers/misc/mediatek/imgsensor/src/mt8127/tp9950_yuv/tp9950_yuv_sensor.c` | 21 / 26 | `TP9950_Clk_Enable`, `TP9950_Format_Detect`, `TP9950_read_cmos_sensor`, `TP9950_write_cmos_sensor`, `TVI_Check` | pas de fichier |
| `drivers/misc/mediatek/lens/main/common/fm50af/FM50AF.c` | 6 / 9 | `FM50AF_Ioctl_Main`, `FM50AF_Release_Main`, `FM50AF_SetI2Cclient_Main` | aucune |
| `drivers/misc/mediatek/lens/main/common/bu6424af/BU6424AF.c` | 6 / 9 | `BU6424AF_Ioctl_Main`, `BU6424AF_Release_Main`, `BU6424AF_SetI2Cclient_Main` | aucune |
| `drivers/misc/mediatek/lens/main/common/bu6429af/BU6429AF.c` | 6 / 9 | `BU6429AF_Ioctl_Main`, `BU6429AF_Release_Main`, `BU6429AF_SetI2Cclient_Main` | aucune |
| `drivers/misc/mediatek/lens/main/common/dw9714af/DW9714AF.c` | 6 / 9 | `DW9714AF_Ioctl_Main`, `DW9714AF_Release_Main`, `DW9714AF_SetI2Cclient_Main` | aucune |
| `drivers/misc/mediatek/lens/main/common/dw9814af/DW9814AF.c` | 6 / 9 | `DW9814AF_Ioctl_Main`, `DW9814AF_Release_Main`, `DW9814AF_SetI2Cclient_Main` | aucune |
| `drivers/misc/mediatek/lens/main/common/dw9718af/DW9718AF.c` | 9 / 12 | `DW9718AF_Ioctl_Main`, `DW9718AF_Release_Main`, `DW9718AF_SetI2Cclient_Main` | aucune |
| `drivers/misc/mediatek/lens/main/common/dw9718saf/DW9718SAF.c` | 9 / 12 | `DW9718SAF_Ioctl_Main`, `DW9718SAF_Release_Main`, `DW9718SAF_SetI2Cclient_Main` | aucune |
| `drivers/misc/mediatek/lens/main/common/dw9719taf/DW9719TAF.c` | 9 / 12 | `DW9719TAF_Ioctl_Main`, `DW9719TAF_Release_Main`, `DW9719TAF_SetI2Cclient_Main` | aucune |
| `drivers/misc/mediatek/lens/main/common/lc898212af/LC898212AF.c` | 9 / 12 | `LC898212AF_Ioctl_Main`, `LC898212AF_Release_Main`, `LC898212AF_SetI2Cclient_Main` | aucune |
| `drivers/misc/mediatek/lens/main/common/lc898212xdaf/LC898212XDAF.c` | 13 / 16 | `LC898212XDAF_Ioctl_Main`, `LC898212XDAF_Release_Main`, `LC898212XDAF_SetI2Cclient_Main` | aucune |
| `drivers/misc/mediatek/lens/main/common/lc898212xdaf_tvc700/LC898212XDAF_TVC700.c` | 20 / 23 | `LC898212XD_TVC700_Ioctl_Main`, `LC898212XD_TVC700_Release_Main`, `LC898212XD_TVC700_SetI2Cclient_Main` | aucune |
| `drivers/misc/mediatek/lens/main/common/lc898214af/LC898214AF.c` | 7 / 10 | `LC898214AF_Ioctl_Main`, `LC898214AF_Release_Main`, `LC898214AF_SetI2Cclient_Main` | aucune |
| `drivers/misc/mediatek/lens/main/common/lc898217af/LC898217AF.c` | 7 / 10 | `LC898217AF_Ioctl_Main`, `LC898217AF_Release_Main`, `LC898217AF_SetI2Cclient_Main` | aucune |
| `drivers/misc/mediatek/lens/main/common/lc898122af/LC898122AF.c` | 14 / 17 | `LC898122AF_Ioctl_Main`, `LC898122AF_Release_Main`, `LC898122AF_SetI2Cclient_Main` | aucune |
| `drivers/misc/mediatek/lens/main/common/ad5820af/AD5820AF.c` | 6 / 9 | `AD5820AF_Ioctl_Main`, `AD5820AF_Release_Main`, `AD5820AF_SetI2Cclient_Main` | aucune |
| `drivers/misc/mediatek/lens/main/common/wv511aaf/WV511AAF.c` | 6 / 9 | `WV511AAF_Ioctl_Main`, `WV511AAF_Release_Main`, `WV511AAF_SetI2Cclient_Main` | aucune |
| `drivers/misc/mediatek/lens/main/common/ak7371af/AK7371AF.c` | 7 / 11 | `AK7371AF_Ioctl_Main`, `AK7371AF_PowerDown_Main`, `AK7371AF_Release_Main`, `AK7371AF_SetI2Cclient_Main` | aucune |
| `drivers/misc/mediatek/lens/main/common/bu63169af/BU63169AF.c` | 12 / 15 | `BU63165AF_SetI2Cclient_Main`, `BU63169AF_Ioctl_Main`, `BU63169AF_Release_Main` | aucune |
| `drivers/misc/mediatek/lens/main2/common/lc898212xdaf_f/LC898212XDAF_F.c` | 12 / 15 | `LC898212XDAF_F_Ioctl_Main2`, `LC898212XDAF_F_Release_Main2`, `LC898212XDAF_F_SetI2Cclient_Main2` | aucune |
| `drivers/misc/mediatek/lens/main2/common/ak7371af/AK7371AF.c` | 7 / 11 | `AK7371AF_Ioctl_Main2`, `AK7371AF_PowerDown_Main2`, `AK7371AF_Release_Main2`, `AK7371AF_SetI2Cclient_Main2` | aucune |
| `drivers/misc/mediatek/lens/sub/common/fm50af/FM50AF.c` | 6 / 9 | `FM50AF_Ioctl_Sub`, `FM50AF_Release_Sub`, `FM50AF_SetI2Cclient_Sub` | aucune |
| `drivers/misc/mediatek/lens/sub/common/bu6424af/BU6424AF.c` | 6 / 9 | `BU6424AF_Ioctl_Sub`, `BU6424AF_Release_Sub`, `BU6424AF_SetI2Cclient_Sub` | aucune |
| `drivers/misc/mediatek/lens/sub/common/bu6429af/BU6429AF.c` | 7 / 10 | `BU6429AF_Ioctl_Sub`, `BU6429AF_Release_Sub`, `BU6429AF_SetI2Cclient_Sub` | aucune |
| `drivers/misc/mediatek/lens/sub/common/dw9714af/DW9714AF.c` | 6 / 9 | `DW9714AF_Ioctl_Sub`, `DW9714AF_Release_Sub`, `DW9714AF_SetI2Cclient_Sub` | aucune |
| `drivers/misc/mediatek/lens/sub/common/dw9814af/DW9814AF.c` | 6 / 9 | `DW9814AF_Ioctl_Sub`, `DW9814AF_Release_Sub`, `DW9814AF_SetI2Cclient_Sub` | aucune |
| `drivers/misc/mediatek/lens/sub/common/dw9718af/DW9718AF.c` | 9 / 12 | `DW9718AF_Ioctl_Sub`, `DW9718AF_Release_Sub`, `DW9718AF_SetI2Cclient_Sub` | aucune |
| `drivers/misc/mediatek/lens/sub/common/lc898212af/LC898212AF.c` | 9 / 12 | `LC898212AF_Ioctl_Sub`, `LC898212AF_Release_Sub`, `LC898212AF_SetI2Cclient_Sub` | aucune |
| `drivers/misc/mediatek/lens/sub/common/lc898214af/LC898214AF.c` | 7 / 10 | `LC898214AF_Ioctl_Sub`, `LC898214AF_Release_Sub`, `LC898214AF_SetI2Cclient_Sub` | aucune |
| `drivers/misc/mediatek/lens/sub/common/ad5820af/AD5820AF.c` | 6 / 9 | `AD5820AF_Ioctl_Sub`, `AD5820AF_Release_Sub`, `AD5820AF_SetI2Cclient_Sub` | aucune |
| `drivers/misc/mediatek/lens/sub/common/wv511aaf/WV511AAF.c` | 6 / 9 | `WV511AAF_Ioctl_Sub`, `WV511AAF_Release_Sub`, `WV511AAF_SetI2Cclient_Sub` | aucune |
| `drivers/misc/mediatek/lens/sub/common/ak7371af/AK7371AF.c` | 7 / 10 | `AK7371AF_Ioctl_Sub`, `AK7371AF_Release_Sub`, `AK7371AF_SetI2Cclient_Sub` | aucune |

### Son

| Notre fichier | Présentes | Fonctions manquantes | Dans AC8257 |
|---|---:|---|---|
| `sound/soc/mediatek/mt8127/mt_soc_afe_control.c` | 132 / 138 | `Disable4pin_I2S0_I2S3`, `Enable4pin_I2S0_I2S3`, `afe_allocate_dl2_buffer`, `afe_dl2_spinlock_lock`, `afe_dl2_spinlock_unlock`, `checkDllinkMEMIfStatus` | pas de fichier |
| `sound/soc/mediatek/mt8127/mt_soc_codec_63xx.c` | 182 / 183 | `Ext_Speaker_Amp_Change_Ex` | pas de fichier |
| `sound/soc/mediatek/mt8127/mt_soc_machine.c` | 6 / 10 | `ac8227l_dev_probe`, `ac8227l_dev_remove`, `ac8227l_machine_driver_exit`, `ac8227l_machine_driver_init` | pas de fichier |

### Connectivité

| Notre fichier | Présentes | Fonctions manquantes | Dans AC8257 |
|---|---:|---|---|
| `drivers/misc/mediatek/connectivity/common/wmt_build_in_adapter.c` | 11 / 12 | `mtk_wcn_cmb_stub_1vautok_for_dvfs` | aucune |

### Noyau générique (sched, fs)

| Notre fichier | Présentes | Fonctions manquantes | Dans AC8257 |
|---|---:|---|---|
| `kernel/sched/core.c` | 284 / 286 | `isPriorityApp`, `readPriorityApps` | aucune |
| `fs/super.c` | 44 / 47 | `get_fs_full_flag`, `set_fs_full`, `set_fs_not_full` | `get_fs_full_flag`, `set_fs_full`, `set_fs_not_full` |
| `fs/ext4/super.c` | 154 / 159 | `atc_auto_recovery`, `atc_auto_recovery_reboot`, `build_recovery_cmd`, `write_auto_recovery_to_misc`, `write_recovery_data_cmd` | `atc_auto_recovery`, `build_recovery_cmd` |

Les pilotes d'objectifs (`lens/`) du stock ajoutent `_Main`, `_Sub` ou `_Main2` aux noms (`FM50AF_Ioctl_Main` au lieu de `FM50AF_Ioctl`) : sans doute un simple renommage. Inutile sur un autoradio (pas d'autofocus).

Le pilote `tp9950_yuv` est le nôtre ([CAMERA.md](CAMERA.md)) : ses fonctions internes portent d'autres noms.

## À vérifier : noms sans doute produits par une macro

Absents du texte de notre fichier, mais une partie du nom apparaît dans un appel de macro. Le plus souvent la fonction existe (générée par la macro). Quelques-uns manquent vraiment (exemple : `mtkfb_lvds_supply_enable`).

<details><summary>Liste (756 noms, 144 fichiers)</summary>

| Notre fichier | Noms |
|---|---|
| `arch/arm/mm/mmu.c` | `fixmap_pmd`, `pte_offset_early_fixmap`, `pte_offset_late_fixmap`, `set_memory_nx`, `set_memory_ro`, `set_memory_rw`, `set_memory_x` |
| `kernel/params.c` | `param_get_byte`, `param_get_long`, `param_get_short`, `param_get_uint`, `param_get_ullong`, `param_get_ulong`, `param_get_ushort`, `param_set_byte`, `param_set_int`, `param_set_long`, `param_set_short`, `param_set_uint`, `param_set_ullong`, `param_set_ulong`, `param_set_ushort` |
| `kernel/smp.c` | `cpu_lat_proc_open`, `timestamp_enable_proc_open` |
| `kernel/module.c` | `free_modinfo_srcversion`, `free_modinfo_version`, `modinfo_srcversion_exists`, `modinfo_version_exists`, `setup_modinfo_srcversion`, `setup_modinfo_version`, `show_modinfo_srcversion`, `show_modinfo_version` |
| `mm/page_alloc.c` | `__free_pages_memblock_later`, `init_per_zone_wmark_later`, `setup_per_zone_inactive_ratio_later` |
| `mm/backing-dev.c` | `max_ratio_show`, `min_ratio_show`, `read_ahead_kb_show` |
| `mm/interval_tree.c` | `__anon_vma_interval_tree_augment_copy`, `__anon_vma_interval_tree_augment_propagate`, `__anon_vma_interval_tree_augment_rotate`, `__anon_vma_interval_tree_compute_subtree_last`, `__anon_vma_interval_tree_subtree_search`, `vma_interval_tree_augment_copy`, `vma_interval_tree_augment_propagate`, `vma_interval_tree_augment_rotate`, `vma_interval_tree_compute_subtree_last`, `vma_interval_tree_insert`, `vma_interval_tree_iter_first`, `vma_interval_tree_iter_next`, `vma_interval_tree_remove`, `vma_interval_tree_subtree_search` |
| `mm/memory.c` | `fault_around_bytes_fops_open` |
| `mm/mmap.c` | `vma_gap_callbacks_copy`, `vma_gap_callbacks_rotate` |
| `mm/memblock.c` | `atc_memblock_debug_show`, `atc_release_reserved`, `check_pages_ranger`, `free_memblock_prepare`, `free_memblock_runtime`, `memblock_debug_atc_func`, `update_memory_perf_data` |
| `fs/debugfs/file.c` | `fops_atomic_t_open`, `fops_atomic_t_ro_open`, `fops_atomic_t_wo_open`, `fops_size_t_open`, `fops_u16_open`, `fops_u16_ro_open`, `fops_u16_wo_open`, `fops_u32_open`, `fops_u32_ro_open`, `fops_u32_wo_open`, `fops_u64_open`, `fops_u64_ro_open`, `fops_u64_wo_open`, `fops_u8_open`, `fops_u8_ro_open`, `fops_u8_wo_open`, `fops_x16_open`, `fops_x16_ro_open`, `fops_x16_wo_open`, `fops_x32_open`, `fops_x32_ro_open`, `fops_x32_wo_open`, `fops_x64_open`, `fops_x8_open`, `fops_x8_ro_open`, `fops_x8_wo_open` |
| `drivers/pinctrl/mediatek/pinctrl-mt8127.c` | `ac8227l_spec_ies_get`, `ac8227l_spec_pull_get`, `ac8227l_spec_pull_set`, `ac8227l_spec_smt_get` |
| `drivers/amba/bus.c` | `irq0_show`, `irq1_show`, `resource_show` |
| `drivers/soc/mediatek/mtk-scpsys-mt8127.c` | `scpsys_drv_exit`, `scpsys_drv_init` |
| `drivers/soc/mediatek/mtk-scpsys-bringup.c` | `scpsys_bring_up_exit`, `scpsys_bring_up_init` |
| `drivers/regulator/mt6323-regulator.c` | `mt6323_regulator_driver_init` |
| `drivers/tty/serial/8250/8250_early.c` | `uart8250_setup_earlycon`, `uart_setup_earlycon` |
| `drivers/tty/serial/8250/8250_dw.c` | `dw8250_platform_driver_exit`, `dw8250_platform_driver_init` |
| `drivers/tty/serial/8250/8250_mtk.c` | `mtk8250_platform_driver_exit`, `mtk8250_platform_driver_init` |
| `drivers/tty/serial/of_serial.c` | `of_platform_serial_driver_exit`, `of_platform_serial_driver_init` |
| `drivers/base/cpu.c` | `jancar_setup_cpu_config`, `register_cpu_fake` |
| `drivers/base/topology.c` | `show_core_id`, `show_physical_package_id` |
| `drivers/block/loop.c` | `loop_attr_do_show_autoclear`, `loop_attr_do_show_backing_file`, `loop_attr_do_show_offset`, `loop_attr_do_show_partscan`, `loop_attr_do_show_sizelimit` |
| `drivers/block/zram/zram_drv.c` | `zram_attr_compr_data_size_show`, `zram_attr_failed_reads_show`, `zram_attr_failed_writes_show`, `zram_attr_invalid_io_show`, `zram_attr_notify_free_show`, `zram_attr_num_reads_show`, `zram_attr_num_writes_show`, `zram_attr_zero_pages_show` |
| `drivers/misc/mediatek/base/power/mt8127/mt_ptp.c` | `ptp_cur_volt_proc_open`, `ptp_cur_volt_proc_show`, `ptp_debug_proc_open`, `ptp_debug_proc_show`, `ptp_debug_proc_write`, `ptp_dump_proc_open`, `ptp_dump_proc_show`, `ptp_log_en_proc_open`, `ptp_log_en_proc_show`, `ptp_log_en_proc_write`, `ptp_offset_proc_open`, `ptp_offset_proc_show`, `ptp_offset_proc_write`, `ptp_status_proc_open`, `ptp_status_proc_show` |
| `drivers/misc/mediatek/base/power/hps/v1/mt_hotplug_strategy_procfs.c` | `hps_down_threshold_proc_open`, `hps_down_times_proc_open`, `hps_early_suspend_enabled_proc_open`, `hps_enabled_proc_open`, `hps_init_state_proc_open`, `hps_input_boost_cpu_num_proc_open`, `hps_input_boost_enabled_proc_open`, `hps_log_mask_proc_open`, `hps_num_base_perf_serv_proc_open`, `hps_num_limit_low_battery_proc_open`, `hps_num_limit_power_serv_proc_open`, `hps_num_limit_thermal_proc_open`, `hps_num_limit_ultra_power_saving_proc_open`, `hps_rush_boost_enabled_proc_open`, `hps_rush_boost_threshold_proc_open`, `hps_rush_boost_times_proc_open`, `hps_state_proc_open`, `hps_suspend_enabled_proc_open`, `hps_tlp_times_proc_open`, `hps_up_threshold_proc_open`, `hps_up_times_proc_open` |
| `drivers/misc/mediatek/mtprof/prof_main.c` | `mt_fork_exit_log_open`, `mt_pid_open`, `mt_sched_debug_open`, `mt_signal_log_open` |
| `drivers/misc/mediatek/mtprof/sched_monitor.c` | `mt_sched_monitor_BURST_IRQ_open`, `mt_sched_monitor_BURST_IRQ_show`, `mt_sched_monitor_BURST_IRQ_write`, `mt_sched_monitor_HRTIMER_DUR_open`, `mt_sched_monitor_HRTIMER_DUR_show`, `mt_sched_monitor_HRTIMER_DUR_write`, `mt_sched_monitor_ISR_DUR_open`, `mt_sched_monitor_ISR_DUR_show`, `mt_sched_monitor_ISR_DUR_write`, `mt_sched_monitor_PREEMPT_DUR_open`, `mt_sched_monitor_PREEMPT_DUR_show`, `mt_sched_monitor_PREEMPT_DUR_write`, `mt_sched_monitor_SOFTIRQ_DUR_open`, `mt_sched_monitor_SOFTIRQ_DUR_show`, `mt_sched_monitor_SOFTIRQ_DUR_write`, `mt_sched_monitor_STIMER_DUR_open`, `mt_sched_monitor_STIMER_DUR_show`, `mt_sched_monitor_STIMER_DUR_write`, `mt_sched_monitor_TASKLET_DUR_open`, `mt_sched_monitor_TASKLET_DUR_show`, `mt_sched_monitor_TASKLET_DUR_write`, `mt_sched_monitor_open` |
| `drivers/misc/mediatek/mtprof/mt_printk_ctrl.c` | `mt_printk_ctrl_open` |
| `drivers/misc/mediatek/usb20/mt8127/usb20.c` | `atc_musb_int_init`, `platform_musb_resume`, `platform_musb_suspend` |
| `drivers/misc/mediatek/usb20/mt8127/usb20_host.c` | `atc_musb_device_init`, `atc_musb_host_init`, `musb_dump_phy_reg` |
| `drivers/misc/mediatek/usb20/musb_core.c` | `musb_alloc_fifo`, `musb_carplay_dis_detected`, `musb_dump_show`, `musb_dvr_show`, `musb_dvr_store`, `musb_protocol_show`, `musb_protocol_store`, `musb_release_fifo`, `musb_reset_mac`, `musb_resume`, `musb_set_disc_flag`, `musb_suspend`, `musb_tx_driving`, `otg_dual_role_get_prop`, `otg_dual_role_prop_is_writeable`, `otg_dual_role_set_prop`, `usb_disable_disconnect`, `usb_enable_disconnect` ; **faits le 08/12/2026** : `musb_carplay_dis_detected` (partie 1), `otg_dual_role_*` (partie 2, [CARPLAY.md](CARPLAY.md)) |
| `drivers/misc/mediatek/usb20/musb_host.c` | `musb_get_buf`, `musb_host_setup`, `musb_hw_reset`, `musb_set_isoc_ep_reqpkt` |
| `drivers/misc/mediatek/video/mt8127/dispsys/ddp_path.c` | `disp_path_config_OVL_RDMA_path` |
| `drivers/misc/mediatek/video/mt8127/videox/mtkfb.c` | `mtkfb_lvds_supply_enable`, `mtkfb_queue_rdma1_config_ex` |
| `drivers/misc/mediatek/video/mt8127/videox/disp_hal.c` | `get_lcm_params_type`, `lcm_get_index` |
| `drivers/misc/mediatek/aee/aed/aed-main.c` | `current_ke_android_main_open`, `current_ke_android_radio_open`, `current_ke_android_system_open`, `current_ke_console_open`, `current_ke_mini_rdump_open`, `current_ke_mmprofile_open`, `current_ke_userspace_info_open` |
| `drivers/mfd/mt6397-core.c` | `mt6397_driver_init` |
| `drivers/scsi/scsi_sysfs.c` | `sdev_show_evt_capacity_change_reported`, `sdev_show_evt_inquiry_change_reported`, `sdev_show_evt_lun_change_reported`, `sdev_show_evt_media_change`, `sdev_show_evt_mode_parameter_change_reported`, `sdev_show_evt_soft_threshold_reached`, `sdev_show_model`, `sdev_show_rev`, `sdev_show_scsi_level`, `sdev_show_type`, `sdev_show_vendor`, `sdev_store_evt_capacity_change_reported`, `sdev_store_evt_inquiry_change_reported`, `sdev_store_evt_lun_change_reported`, `sdev_store_evt_media_change`, `sdev_store_evt_mode_parameter_change_reported`, `sdev_store_evt_soft_threshold_reached`, `show_can_queue`, `show_cmd_per_lun`, `show_iostat_iodone_cnt`, `show_iostat_ioerr_cnt`, `show_iostat_iorequest_cnt`, `show_proc_name`, `show_prot_capabilities`, `show_prot_guard_type`, `show_sg_prot_tablesize`, `show_sg_tablesize`, `show_unchecked_isa_dma`, `show_unique_id`, `show_use_blk_mq`, `show_vpd_pg80`, `show_vpd_pg83` |
| `drivers/mtd/nand/plat_nand.c` | `plat_nand_driver_exit`, `plat_nand_driver_init` |
| `drivers/spi/spi-mt65xx.c` | `mtk_spi_driver_exit`, `mtk_spi_driver_init` |
| `drivers/net/usb/asix_devices.c` | `asix_driver_exit`, `asix_driver_init` |
| `drivers/net/usb/ax88179_178a.c` | `ax88179_178a_driver_exit`, `ax88179_178a_driver_init` |
| `drivers/net/usb/cdc_ether.c` | `cdc_driver_exit`, `cdc_driver_init` |
| `drivers/net/usb/net1080.c` | `net1080_driver_exit`, `net1080_driver_init` |
| `drivers/net/usb/rndis_host.c` | `rndis_driver_exit`, `rndis_driver_init` |
| `drivers/net/usb/cdc_subset.c` | `cdc_subset_driver_exit`, `cdc_subset_driver_init` |
| `drivers/net/usb/zaurus.c` | `zaurus_driver_exit`, `zaurus_driver_init` |
| `drivers/net/usb/cdc_ncm.c` | `cdc_ncm_driver_exit`, `cdc_ncm_driver_init`, `cdc_ncm_show_bmNtbFormatsSupported`, `cdc_ncm_show_dwNtbInMaxSize`, `cdc_ncm_show_dwNtbOutMaxSize`, `cdc_ncm_show_wNdpInAlignment`, `cdc_ncm_show_wNdpInDivisor`, `cdc_ncm_show_wNdpInPayloadRemainder`, `cdc_ncm_show_wNdpOutAlignment`, `cdc_ncm_show_wNdpOutDivisor`, `cdc_ncm_show_wNdpOutPayloadRemainder`, `cdc_ncm_show_wNtbOutMaxDatagrams` |
| `drivers/usb/core/hub.c` | `is_dongle`, `reset_usb_controller` |
| `drivers/usb/core/sysfs.c` | `bAlternateSetting_show`, `bDeviceClass_show`, `bDeviceProtocol_show`, `bDeviceSubClass_show`, `bInterfaceClass_show`, `bInterfaceNumber_show`, `bInterfaceProtocol_show`, `bInterfaceSubClass_show`, `bMaxPacketSize0_show`, `bNumConfigurations_show`, `bNumEndpoints_show`, `bNumInterfaces_show`, `bcdDevice_show`, `bmAttributes_show`, `iad_bFirstInterface_show`, `iad_bFunctionClass_show`, `iad_bFunctionProtocol_show`, `iad_bFunctionSubClass_show`, `iad_bInterfaceCount_show`, `idProduct_show`, `idVendor_show`, `manufacturer_show`, `product_show`, `serial_show` |
| `drivers/usb/core/endpoint.c` | `bEndpointAddress_show`, `bInterval_show`, `bLength_show`, `bmAttributes_show` |
| `drivers/usb/storage/usb.c` | `usb_storage_driver_exit`, `usb_storage_driver_init` |
| `drivers/usb/storage/alauda.c` | `alauda_driver_exit`, `alauda_driver_init` |
| `drivers/usb/storage/cypress_atacb.c` | `cypress_driver_exit`, `cypress_driver_init` |
| `drivers/usb/storage/datafab.c` | `datafab_driver_exit`, `datafab_driver_init` |
| `drivers/usb/storage/freecom.c` | `freecom_driver_exit`, `freecom_driver_init` |
| `drivers/usb/storage/isd200.c` | `isd200_driver_exit`, `isd200_driver_init` |
| `drivers/usb/storage/jumpshot.c` | `jumpshot_driver_exit`, `jumpshot_driver_init` |
| `drivers/usb/storage/karma.c` | `karma_driver_exit`, `karma_driver_init` |
| `drivers/usb/storage/onetouch.c` | `onetouch_driver_exit`, `onetouch_driver_init` |
| `drivers/usb/storage/sddr09.c` | `sddr09_driver_exit`, `sddr09_driver_init` |
| `drivers/usb/storage/sddr55.c` | `sddr55_driver_exit`, `sddr55_driver_init` |
| `drivers/usb/storage/shuttle_usbat.c` | `usbat_driver_exit`, `usbat_driver_init` |
| `drivers/usb/serial/option.c` | `usb_serial_module_exit`, `usb_serial_module_init` |
| `drivers/usb/misc/trancevibrator.c` | `tv_driver_exit`, `tv_driver_init` |
| `drivers/usb/gadget/configfs.c` | `gadget_config_name_attr_show`, `gadget_config_name_attr_store`, `gadget_config_name_configuration_show`, `gadget_config_name_configuration_store`, `gadget_config_name_strings_drop`, `gadget_config_name_strings_make`, `gadget_dev_desc_bDeviceClass_show`, `gadget_dev_desc_bDeviceClass_store`, `gadget_dev_desc_bDeviceProtocol_show`, `gadget_dev_desc_bDeviceProtocol_store`, `gadget_dev_desc_bDeviceSubClass_show`, `gadget_dev_desc_bDeviceSubClass_store`, `gadget_dev_desc_bMaxPacketSize0_show`, `gadget_dev_desc_bMaxPacketSize0_store`, `gadget_dev_desc_bcdDevice_show`, `gadget_dev_desc_bcdUSB_show`, `gadget_dev_desc_idProduct_show`, `gadget_dev_desc_idProduct_store`, `gadget_dev_desc_idVendor_show`, `gadget_dev_desc_idVendor_store`, `gadget_strings_attr_show`, `gadget_strings_attr_store`, `gadget_strings_manufacturer_show`, `gadget_strings_manufacturer_store`, `gadget_strings_product_show`, `gadget_strings_product_store`, `gadget_strings_serialnumber_show`, `gadget_strings_serialnumber_store`, `gadget_strings_strings_drop`, `gadget_strings_strings_make` |
| `drivers/usb/gadget/udc/udc-core.c` | `a_alt_hnp_support_show`, `a_hnp_support_show`, `b_hnp_enable_show`, `current_speed_show`, `is_a_peripheral_show`, `is_otg_show`, `maximum_speed_show` |
| `drivers/usb/gadget/function/f_acm.c` | `acmmod_exit`, `acmmod_init` |
| `drivers/usb/gadget/function/f_serial.c` | `gsermod_exit`, `gsermod_init` |
| `drivers/usb/gadget/function/f_fs.c` | `ffsmod_exit`, `ffsmod_init` |
| `drivers/usb/gadget/function/f_audio_source.c` | `audio_sourcemod_exit`, `audio_sourcemod_init` |
| `drivers/usb/gadget/android.c` | `bDeviceClass_show`, `bDeviceClass_store`, `bDeviceProtocol_show`, `bDeviceProtocol_store`, `bDeviceSubClass_show`, `bDeviceSubClass_store`, `bcdDevice_show`, `bcdDevice_store`, `iManufacturer_show`, `iManufacturer_store`, `iProduct_show`, `iProduct_store`, `iSerial_show`, `iSerial_store`, `iap2_function_bind_config`, `iap2_function_cleanup`, `iap2_function_init`, `iap2_function_unbind_config`, `idProduct_show`, `idProduct_store`, `idVendor_show`, `idVendor_store`, `midi_function_unbind_config`, `ncm_ethaddr_show`, `ncm_ethaddr_store`, `ncm_function_bind_config`, `ncm_function_cleanup`, `ncm_function_init`, `ncm_function_unbind_config` ; **faits le 08/12/2026** : `iap2_function_*`, `ncm_function_*`, `ncm_ethaddr_*` ([CARPLAY.md](CARPLAY.md)) |
| `drivers/input/input.c` | `input_dev_show_cap_abs`, `input_dev_show_cap_ev`, `input_dev_show_cap_ff`, `input_dev_show_cap_key`, `input_dev_show_cap_led`, `input_dev_show_cap_msc`, `input_dev_show_cap_rel`, `input_dev_show_cap_snd`, `input_dev_show_cap_sw`, `input_dev_show_id_bustype`, `input_dev_show_id_product`, `input_dev_show_id_vendor`, `input_dev_show_id_version`, `input_dev_show_name`, `input_dev_show_phys`, `input_dev_show_uniq` |
| `drivers/i2c/busses/i2c-mt65xx.c` | `mtk_i2c_driver_exit`, `mtk_i2c_driver_init` |
| `drivers/media/i2c/ir-kbd-i2c.c` | `ir_kbd_driver_exit`, `ir_kbd_driver_init` |
| `drivers/media/rc/gpio-ir-recv.c` | `gpio_ir_recv_driver_exit`, `gpio_ir_recv_driver_init` |
| `drivers/media/usb/uvc/uvc_queue.c` | `uvc_queue_buffer_resume`, `uvc_queue_finish_still_buffer`, `uvc_queue_still_buffer`, `uvc_still_buffer_queue`, `uvc_still_queue_allocated`, `uvc_still_queue_cancel`, `uvc_still_queue_enable`, `uvc_still_queue_init`, `uvc_still_queue_mmap`, `uvc_still_queue_setup` |
| `drivers/media/usb/uvc/uvc_ctrl.c` | `uvc_ctrl_resume_device` |
| `drivers/watchdog/mediatek/wdt/common/mtk_wdt.c` | `mtk_wdt_driver_exit`, `mtk_wdt_driver_init` |
| `drivers/cpufreq/cpufreq.c` | `show_cpuinfo_max_freq`, `show_cpuinfo_min_freq`, `show_cpuinfo_transition_latency`, `show_scaling_max_freq`, `show_scaling_min_freq`, `store_scaling_max_freq`, `store_scaling_min_freq` |
| `drivers/cpufreq/cpufreq_ondemand.c` | `show_ignore_nice_load_gov_pol`, `show_ignore_nice_load_gov_sys`, `show_io_is_busy_gov_pol`, `show_io_is_busy_gov_sys`, `show_powersave_bias_gov_pol`, `show_powersave_bias_gov_sys`, `show_sampling_down_factor_gov_pol`, `show_sampling_down_factor_gov_sys`, `show_sampling_rate_gov_pol`, `show_sampling_rate_gov_sys`, `show_sampling_rate_min_gov_pol`, `show_sampling_rate_min_gov_sys`, `show_up_threshold_gov_pol`, `show_up_threshold_gov_sys`, `store_ignore_nice_load_gov_pol`, `store_ignore_nice_load_gov_sys`, `store_io_is_busy_gov_pol`, `store_io_is_busy_gov_sys`, `store_powersave_bias_gov_pol`, `store_powersave_bias_gov_sys`, `store_sampling_down_factor_gov_pol`, `store_sampling_down_factor_gov_sys`, `store_sampling_rate_gov_pol`, `store_sampling_rate_gov_sys`, `store_up_threshold_gov_pol`, `store_up_threshold_gov_sys` |
| `drivers/cpufreq/cpufreq_interactive.c` | `show_above_hispeed_delay_gov_pol`, `show_above_hispeed_delay_gov_sys`, `show_boost_gov_pol`, `show_boost_gov_sys`, `show_boostpulse_duration_gov_pol`, `show_boostpulse_duration_gov_sys`, `show_go_hispeed_load_gov_pol`, `show_go_hispeed_load_gov_sys`, `show_hispeed_freq_gov_pol`, `show_hispeed_freq_gov_sys`, `show_io_is_busy_gov_pol`, `show_io_is_busy_gov_sys`, `show_min_sample_time_gov_pol`, `show_min_sample_time_gov_sys`, `show_target_loads_gov_pol`, `show_target_loads_gov_sys`, `show_timer_rate_gov_pol`, `show_timer_rate_gov_sys`, `show_timer_slack_gov_pol`, `show_timer_slack_gov_sys`, `store_above_hispeed_delay_gov_pol`, `store_above_hispeed_delay_gov_sys`, `store_boost_gov_pol`, `store_boost_gov_sys`, `store_boostpulse_duration_gov_pol`, `store_boostpulse_duration_gov_sys`, `store_go_hispeed_load_gov_pol`, `store_go_hispeed_load_gov_sys`, `store_hispeed_freq_gov_pol`, `store_hispeed_freq_gov_sys`, `store_io_is_busy_gov_pol`, `store_io_is_busy_gov_sys`, `store_min_sample_time_gov_pol`, `store_min_sample_time_gov_sys`, `store_target_loads_gov_pol`, `store_target_loads_gov_sys`, `store_timer_rate_gov_pol`, `store_timer_rate_gov_sys`, `store_timer_slack_gov_pol`, `store_timer_slack_gov_sys` |
| `drivers/mmc/core/core.c` | `mmc_bs_event` |
| `drivers/mmc/core/mmc.c` | `mmc_cid_show`, `mmc_csd_show`, `mmc_date_show`, `mmc_enhanced_area_offset_show`, `mmc_enhanced_area_size_show`, `mmc_erase_size_show`, `mmc_fwrev_show`, `mmc_hwrev_show`, `mmc_life_time_show`, `mmc_manfid_show`, `mmc_name_show`, `mmc_oemid_show`, `mmc_pre_eol_info_show`, `mmc_preferred_erase_size_show`, `mmc_prv_show`, `mmc_raw_rpmb_size_mult_show`, `mmc_rel_sectors_show`, `mmc_rev_show`, `mmc_serial_show`, `mmc_wp_grp_size_show` |
| `drivers/mmc/core/sd.c` | `mmc_cid_show`, `mmc_csd_show`, `mmc_date_show`, `mmc_erase_size_show`, `mmc_fwrev_show`, `mmc_hwrev_show`, `mmc_manfid_show`, `mmc_name_show`, `mmc_oemid_show`, `mmc_preferred_erase_size_show`, `mmc_scr_show`, `mmc_serial_show` |
| `drivers/mmc/core/sdio_bus.c` | `class_show`, `device_show`, `vendor_show` |
| `drivers/mmc/core/debugfs.c` | `mmc_clock_fops_open`, `mmc_dbg_card_status_fops_open` |
| `drivers/mmc/host/mediatek/mt8127/mt8127-sd.c` | `msdc_init_card_status`, `mt_msdc_driver_exit`, `mt_msdc_driver_init` |
| `drivers/leds/led-class.c` | `max_brightness_store`, `min_brightness_show`, `min_brightness_store` |
| `drivers/hid/hidraw.c` | `hidraw_find_max_report`, `hidraw_get_report_id` |
| `drivers/hid/hid-generic.c` | `hid_generic_exit`, `hid_generic_init` |
| `drivers/hid/hid-a4tech.c` | `a4_driver_exit`, `a4_driver_init` |
| `drivers/hid/hid-apple.c` | `apple_driver_exit`, `apple_driver_init` |
| `drivers/hid/hid-belkin.c` | `belkin_driver_exit`, `belkin_driver_init` |
| `drivers/hid/hid-cherry.c` | `ch_driver_exit`, `ch_driver_init` |
| `drivers/hid/hid-chicony.c` | `ch_driver_exit`, `ch_driver_init` |
| `drivers/hid/hid-cypress.c` | `cp_driver_exit`, `cp_driver_init` |
| `drivers/hid/hid-dr.c` | `dr_driver_exit`, `dr_driver_init` |
| `drivers/hid/hid-ezkey.c` | `ez_driver_exit`, `ez_driver_init` |
| `drivers/hid/hid-gyration.c` | `gyration_driver_exit`, `gyration_driver_init` |
| `drivers/hid/hid-kensington.c` | `ks_driver_exit`, `ks_driver_init` |
| `drivers/hid/hid-kye.c` | `kye_driver_exit`, `kye_driver_init` |
| `drivers/hid/hid-lg.c` | `lg_driver_exit`, `lg_driver_init` |
| `drivers/hid/hid-magicmouse.c` | `magicmouse_driver_exit`, `magicmouse_driver_init` |
| `drivers/hid/hid-microsoft.c` | `ms_driver_exit`, `ms_driver_init` |
| `drivers/hid/hid-monterey.c` | `mr_driver_exit`, `mr_driver_init` |
| `drivers/hid/hid-pl.c` | `pl_driver_exit`, `pl_driver_init` |
| `drivers/hid/hid-petalynx.c` | `pl_driver_exit`, `pl_driver_init` |
| `drivers/hid/hid-samsung.c` | `samsung_driver_exit`, `samsung_driver_init` |
| `drivers/hid/hid-sjoy.c` | `sjoy_driver_exit`, `sjoy_driver_init` |
| `drivers/hid/hid-sunplus.c` | `sp_driver_exit`, `sp_driver_init` |
| `drivers/hid/hid-gaff.c` | `ga_driver_exit`, `ga_driver_init` |
| `drivers/hid/hid-tmff.c` | `tm_driver_exit`, `tm_driver_init` |
| `drivers/hid/hid-topseed.c` | `ts_driver_exit`, `ts_driver_init` |
| `drivers/hid/hid-twinhan.c` | `twinhan_driver_exit`, `twinhan_driver_init` |
| `drivers/hid/hid-zpff.c` | `zp_driver_exit`, `zp_driver_init` |
| `drivers/staging/android/ion/ion.c` | `debug_shrink_fops_open` |
| `drivers/staging/android/binder.c` | `binder_proc_open`, `binder_state_open`, `binder_stats_open`, `binder_transaction_log_open`, `binder_transactions_open` |
| `drivers/clk/mediatek/clk-bringup.c` | `bring_up_exit`, `bring_up_init` |
| `sound/usb/card.c` | `usb_audio_driver_exit`, `usb_audio_driver_init` |
| `sound/soc/generic/simple-card.c` | `asoc_simple_card_exit`, `asoc_simple_card_init` |
| `sound/soc/mediatek/mt8127/mt_soc_pcm_capture.c` | `mtk_afe_capture_driver_exit`, `mtk_afe_capture_driver_init` |
| `sound/soc/mediatek/mt8127/mt_soc_pcm_dl1.c` | `mtk_afe_driver_exit`, `mtk_afe_driver_init` |
| `sound/soc/mediatek/mt8127/mt_soc_pcm_dummy.c` | `mtk_afedummy_driver_exit`, `mtk_afedummy_driver_init` |
| `sound/soc/mediatek/mt8127/mt_soc_pcm_routing.c` | `mtk_afe_routing_driver_exit`, `mtk_afe_routing_driver_init` |
| `sound/soc/mediatek/mt8127/mt_soc_pcm_hdmi.c` | `mtk_hdmi_driver_exit`, `mtk_hdmi_driver_init` |
| `sound/soc/mediatek/mt8127/mt_soc_pcm_dl1_i2s0.c` | `mtk_i2s0_driver_exit`, `mtk_i2s0_driver_init` |
| `sound/soc/mediatek/mt8127/mt_soc_pcm_dl1_i2s0Dl1.c` | `mtk_I2S0dl1_driver_exit`, `mtk_I2S0dl1_driver_init` |
| `sound/soc/mediatek/mt8127/mt_soc_pcm_i2s0_awb.c` | `mtk_i2s0_awb_capture_driver_exit`, `mtk_i2s0_awb_capture_driver_init` |
| `sound/soc/mediatek/mt8127/mt_soc_pcm_uldlloopback.c` | `mtk_afe_uldllopback_driver_exit`, `mtk_afe_uldllopback_driver_init` |
| `sound/soc/mediatek/mt8127/mt_soc_pcm_fm_i2s.c` | `mtk_fm_i2s_driver_exit`, `mtk_fm_i2s_driver_init` |
| `sound/soc/mediatek/mt8127/mt_soc_pcm_fm_i2s_awb.c` | `mtk_fm_i2s_awb_capture_driver_exit`, `mtk_fm_i2s_awb_capture_driver_init` |
| `sound/soc/mediatek/mt8127/mt_soc_pcm_dl1_awb.c` | `mtk_dl1_awb_capture_driver_exit`, `mtk_dl1_awb_capture_driver_init` |
| `sound/soc/mediatek/mt8127/mt_soc_pcm_dl1_bt.c` | `mtk_dl1bt_driver_exit`, `mtk_dl1bt_driver_init` |
| `sound/soc/mediatek/mt8127/mt_soc_pcm_bt_dai.c` | `mtk_bt_dai_capture_driver_exit`, `mtk_bt_dai_capture_driver_init` |
| `sound/soc/mediatek/mt8127/mt_soc_dai_stub.c` | `mtk_dai_stub_driver_exit`, `mtk_dai_stub_driver_init` |
| `sound/soc/mediatek/mt8127/mt_soc_dai_routing.c` | `mtk_routing_driver_exit`, `mtk_routing_driver_init` |
| `sound/soc/mediatek/mt8127/mt_soc_codec_dummy.c` | `mtk_codec_dummy_driver_exit`, `mtk_codec_dummy_driver_init` |
| `sound/soc/mediatek/mt8127/mt_soc_codec_63xx.c` | `mtk_codec_6323_driver_exit`, `mtk_codec_6323_driver_init` |
| `net/core/net-sysfs.c` | `addr_assign_type_show`, `addr_len_show`, `bql_set_limit`, `bql_set_limit_max`, `bql_set_limit_min`, `bql_show_limit`, `bql_show_limit_max`, `bql_show_limit_min`, `collisions_show`, `dev_id_show`, `dev_port_show`, `flags_show`, `format_addr_assign_type`, `format_addr_len`, `format_dev_id`, `format_dev_port`, `format_flags`, `format_group`, `format_ifindex`, `format_iflink`, `format_link_mode`, `format_mtu`, `format_tx_queue_len`, `format_type`, `ifindex_show`, `iflink_show`, `link_mode_show`, `mtu_show`, `multicast_show`, `rx_bytes_show`, `rx_compressed_show`, `rx_crc_errors_show`, `rx_dropped_show`, `rx_errors_show`, `rx_fifo_errors_show`, `rx_frame_errors_show`, `rx_length_errors_show`, `rx_missed_errors_show`, `rx_over_errors_show`, `rx_packets_show`, `tx_aborted_errors_show`, `tx_bytes_show`, `tx_carrier_errors_show`, `tx_compressed_show`, `tx_dropped_show`, `tx_errors_show`, `tx_fifo_errors_show`, `tx_heartbeat_errors_show`, `tx_packets_show`, `tx_queue_len_show`, `tx_window_errors_show`, `type_show` |
| `net/ipv4/sysfs_net_ipv4.c` | `tcp_rmem_def_show`, `tcp_rmem_def_store`, `tcp_rmem_max_show`, `tcp_rmem_max_store`, `tcp_rmem_min_show`, `tcp_rmem_min_store`, `tcp_wmem_def_show`, `tcp_wmem_def_store`, `tcp_wmem_max_show`, `tcp_wmem_max_store`, `tcp_wmem_min_show`, `tcp_wmem_min_store` |
| `net/bridge/br_sysfs_if.c` | `show_bpdu_guard`, `show_hairpin_mode`, `show_learning`, `show_multicast_fast_leave`, `show_root_block`, `show_unicast_flood`, `store_bpdu_guard`, `store_hairpin_mode`, `store_learning`, `store_multicast_fast_leave`, `store_root_block`, `store_unicast_flood` |
| `net/wireless/sysfs.c` | `address_mask_show`, `index_show`, `macaddress_show` |

</details>
