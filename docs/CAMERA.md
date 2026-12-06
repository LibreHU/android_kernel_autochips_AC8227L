# Caméra de recul : décodeur TP9950 / TP9951

Les unités Jancar AC8227L (PCB JAC10003 et autres) reçoivent la caméra de recul analogique (AHD / CVI / TVI / CVBS)
par un décodeur Techpoint **TP9951** (ou **TP9950** sur des cartes plus anciennes), relié au SoC en MIPI CSI-2
(2 voies) et en I2C. Le pilote `tp9950_yuv` est reconstruit depuis le noyau stock V1.1.80R6 : rien n'est encore
essayé sur une unité.

## Matériel (stock)

| Élément | Valeur |
|---|---|
| Bus I2C | `i2c0`, adresse 7 bits `0x45` (écriture `0x8A`) ; nœud stock `kd_camera_hw1@45` (`mediatek,camera_sub`) |
| Identifiant | registres `0xFE` / `0xFF` : `0x2850` = TP9950, `0x2860` = TP9951 |
| Position | caméra « sub » (`pinSetIdx` 1) |
| Alimentation | VCAMIO 1,8 V, VCAMD 1,2 V, VCAMA 1,2 V, VCAMAF 3,3 V (régulateurs partagés `kd_camera_hw1`) |
| Reset | broche reset de la caméra 1 (`cam1_rst0/1`) : impulsion haut 50 ms puis bas 50 ms, comme le stock |
| Sortie | UYVY, MIPI 2 voies, horloge pixel annoncée 648 MHz |

Notre `kd_sensorlist.c` n'a qu'un client I2C (celui de `mediatek,camera_main` sur `i2c0`) et change l'adresse à
chaque transfert : le nœud `camera_sub@45` du stock n'est donc pas nécessaire.

## Fichiers

| Fichier | Rôle |
|---|---|
| `drivers/misc/mediatek/imgsensor/src/mt8127/tp9950_yuv/tp9950_yuv_sensor.c` | pilote (noms de fonctions du stock) |
| `drivers/misc/mediatek/imgsensor/src/mt8127/tp9950_yuv/tp9950_regs.h` | tables de registres (générées) |
| `drivers/misc/mediatek/imgsensor/src/mt8127/kd_sensorlist.h` | entrée `tp9950_yuv` (seule entrée de la liste stock) |
| `drivers/misc/mediatek/imgsensor/src/mt8127/kd_sensorlist.c` | ioctl `KDIMGSENSORIOC_X_GET_SIGNAL_STATUS` |
| `drivers/misc/mediatek/imgsensor/src/mt8127/camera_hw/kd_camera_hw.c` | allumage / extinction |
| `drivers/misc/mediatek/imgsensor/inc/kd_imgsensor_define.h` | structures alignées sur le stock (voir ABI) |
| `drivers/misc/mediatek/imgsensor/inc/kd_imgsensor.h` | ID, nom du pilote, ioctl |
| `arch/arm/configs/ac8227l_defconfig` | `CONFIG_MTK_IMGSENSOR=y`, `CONFIG_CUSTOM_KERNEL_IMGSENSOR="tp9950_yuv"` |

## Fonctionnement (comme le stock)

1. `Open` : lit l'ID 3 fois (échec au premier mauvais ID), attend 20 ms.
2. TP9951 : séquence 720p, puis détection du format (ou format fixé, voir paramètre), puis séquence du format et
   remise à zéro de la sortie MIPI. TP9950 : séquence 720p30, 100 ms, détection, séquence du format (formats 2 à
   7 seulement, comme le stock), verrouillage, impulsion `0x23`.
3. Détection (registre `0x03` bits 2:0) : 720p25 / 720p50 → format 2, 720p30 → 3, 1080p25 → 4, 1080p30 → 5,
   SD (`0x04` = `0x93` NTSC 720×238, `0x94` PAL 720×288) → 0 / 1, 720p60 → aucun ; pas de signal : 3 essais à
   100 ms puis 720p30.
4. `GetSignalStatus` : registre `0x01`, `2` = signal verrouillé, `1` = non.

## Interfaces pour Android

| Interface | Usage |
|---|---|
| ioctl `KDIMGSENSORIOC_X_GET_SIGNAL_STATUS` (`_IOR('i', 90, u32)` = `0x8004695a`) | état du signal (2 / 1) ; renvoie 7 si un pilote répond 0 |
| `/proc/camera_resolution` | `-1` fermé, `1` signal HD, `0` SD ou pas de signal |
| `/proc/Backcar_Display_effect` | écrire `bri N`, `con N`, `uvg N` (0 à 127) ou `hue N` (0 à 255) ; lire `bri_con_hue_uvg` |
| paramètre `tp9950_yuv_sensor.tp9950_cam_fmt` | réglage MetaZone `0x101e2` du stock : 255 = détection (défaut), 0 720p25, 1 1080p25, 2 720p30, 3 1080p30, 4 à 7 autres formats TP9951 |

Les deux fichiers `/proc` sont en mode 0666 comme dans le stock (l'appli caméra stock les écrit).

## ABI avec la HAL caméra stock

`ACDK_SENSOR_INFO_STRUCT` passe à 216 octets comme le stock (ajout des `SensorGrabStart*_PRV..CST5`,
`MIPIDataLowPwr2HSSettleDelayM0..M4`, `IMGSENSOR_DPCM_TYPE_*`, `SensorModuleID`, `SensorOrientation` sur 32 bits).
`SENSOR_FUNCTION_STRUCT` reçoit `SensorGetSignalStatus` juste après `SensorClose` (120 octets). Comparaison des
DWARF (noyau stock contre nos en-têtes compilés pour ARM) : `ACDK_SENSOR_INFO_STRUCT`, `ACDK_SENSOR_CONFIG_STRUCT`,
`ACDK_SENSOR_RESOLUTION_INFO_STRUCT`, `ACDK_SENSOR_FEATURECONTROL_STRUCT`, `ACDK_SENSOR_GETINFO_STRUCT`,
`ACDK_SENSOR_CONTROL_STRUCT` et `SENSOR_FUNCTION_STRUCT` identiques (noms, tailles, positions).

## Comment le pilote a été vérifié

- Tables de registres : chaque fonction d'initialisation du pilote stock a été exécutée dans un émulateur ARM
  (unicorn) sur le `vmlinux` stock ; chaque écriture I2C est relevée, puis convertie en tables C.
- Test différentiel : le pilote reconstruit, compilé sur PC avec des bouchons I2C, est comparé au pilote stock
  émulé avec les mêmes registres simulés (538 cas : ID, détection pour chaque valeur de `0x03` / `0x04`, `Open`
  pour les deux puces et chaque valeur MetaZone, toutes les fonctions d'init, `GetInfo` pour 5 scénarios, les
  112 `FeatureControl`, `Control`, `GetResolution`). Résultat : 0 différence (écritures, lectures, délais,
  variables globales, structures rendues).
- Compilé par la CI sans avertissement (build 10, commit `25dd8ac`, 06/12/2026). Pas encore essayé sur une unité.

## Différences voulues avec le stock

- MetaZone : pas de pilote MetaZone dans cet arbre, le réglage devient le paramètre `tp9950_cam_fmt`.
- Détection SD : le stock boucle sans fin si `0x04` n'est ni `0x93` ni `0x94` ; ici abandon après 50 lectures.
- `Backcar_Display_effect` : le stock copie toujours 25 octets de l'appelant ; ici seulement les octets écrits,
  et la commande est bornée à 7 caractères.
- `GET_SIGNAL_STATUS` : pointeur de fonction vérifié avant l'appel.
- `kd_camera_hw.c` : `cntVCAMAF` était compté sur `VCAMIO` (bogue de la base), corrigé.

## Reste à faire

- Essayer sur une unité : `dmesg | grep TP9950`, `cat /proc/camera_resolution` caméra branchée.
- Le flux vidéo passe par l'ISP / seninf MT8127 et la HAL caméra stock : rien de modifié ici, à vérifier sur
  l'unité.
- Polarité du reset : le stock finit avec la broche reset basse ; reproduit tel quel.
