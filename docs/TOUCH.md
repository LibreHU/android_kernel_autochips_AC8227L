# Tactile AC8227L

État du 08/12/2026, fait comme le noyau LibreHU AC8257 4.9 (`stable-4.9.337`). Compilé, pas essayé sur une unité.

## GT928 et extinction de l’écran (essai du 19/12/2026)

Sur Jancar avec le GT928 enregistré, `mtk_tpd.sleep_on_blank=0` par défaut. Le tactile reste
actif pendant `FB_BLANK_POWERDOWN`. Au rallumage, une seule paire suspend/reprise réinitialise
le Goodix. Le succès de `gtp_send_cfg()` quand l’envoi est désactivé évite déjà les cinq resets.
Le thread teste maintenant `tpd_halt` sous le verrou I²C avant de masquer l’IRQ
([ordre proposé en PR 15](https://github.com/LibreHU/android_kernel_autochips_AC8227L/pull/15)).
Le calcul des coordonnées et le Device Tree restent identiques.

Le pilote LVDS garde la commande d’alimentation et VGP1 sans les réactiver une seconde fois.
En MIPI, les commandes de veille et d’initialisation sont conservées, VGP1 et VMCH restent alimentés.
La préparation de la veille système ou l’arrêt exécute la coupure différée après suspension du tactile.
En cas de pilote différent ou d’échec de l’inscription aux notifications PM, la coupure reste immédiate.
Le maintien peut augmenter la consommation écran éteint. Il ne garantit pas le réveil du système au toucher.

### Validation sur unité à faire

- Lire `/sys/module/mtk_tpd/parameters/sleep_on_blank` (N par défaut). Sur une console root,
  écrire `1` pour retrouver le comportement antérieur au prochain cycle, `0` pour réactiver le maintien.
- Comparer `getevent -lt` et le compteur tactile de `/proc/interrupts` écran allumé, éteint et rallumé.
  Enchaîner les cycles avec un doigt posé, puis tester une vraie veille et la reprise au contact.
- Vérifier le retour de l’image, du rétroéclairage et du tactile, les erreurs I²C et la consommation.
  En recovery, `mtkfb_blank()` ignore la commande de dalle. Tester aussi sous Android avec ce noyau.
  Les images TWRP embarquant un autre noyau ne prennent pas ce correctif.

## Pilotes

`mtk_tpd` essaie les pilotes dans l'ordre de l'édition de liens ; le premier qui trouve sa puce gagne.

| Pilote | Puces | D'où |
|---|---|---|
| `GT928` (`TOUCHSCREEN_MTK_GT928`) | Goodix GT9xx, dont le **GT911** de l'unité JCAC10003 du propriétaire (`cap_touch@5d` sur `i2c1`) | version Jancar du noyau AC8257 : calibration `gt9xx_props` |
| `focaltech_touch` (`TOUCHSCREEN_MTK_FOCALTECH_TS`) | FocalTech FT5xxx / FT8201… | noyau AC8257 (même liste de fichiers que le noyau stock AC8227L) |

`GT1151` n'est plus compilé d'office (le noyau stock ne l'a pas). Le pilote reconnaît aussi le nom de nœud stock
`mediatek,ac8227l-touch`.

Pilotes du noyau stock V1.1.21R7 encore absents (pas de sources ; panneaux d'autres unités) : Hynitron
`hyn_driver_release_mtk` (CST226SE, CST3240, CST3xx, CST66xx, CST7xx, CST8xxT, CST92xx) et `hyn_cst3xx` /
`cst3xes` (dans le dossier GT928 du stock), Jadard JD9366T (`jdchipset`), Synaptics DSX. Le pilote Hynitron
CST3xx du noyau AC8257 (`hynitron_cstxxx.c`, rétroporté de Linux 6.x) demande les fonctions `touchscreen_*` de
Linux 4.x, absentes de la 3.18.

## Correctifs repris du noyau Jancar AC8257 (16/12/2026)

Sources Jancar AC8257 4.9 reçues en décembre 2026, mêmes correctifs que les noyaux LibreHU 4.9 et 4.19. Compilés,
pas essayés sur une unité.

- `mtk_tpd` : pas d'appel à pinctrl avec un état absent (`tpd_gpio_as_int`, `tpd_gpio_output`), notificateur
  d'écran sans données ignoré, emplacements vides sautés au retrait d'un pilote, file `touch_resume` de secours
  (`system_wq`), pas de pointeur `tpd` libéré laissé en place, liste des pilotes pleine signalée, même pilote
  jamais ajouté deux fois.
- `focaltech_touch` : touche relâchée sur la bonne structure (`data->key_down`), `i2c_set_clientdata`, retrait
  propre (fil arrêté, IRQ libérée). Le fil d'événements se réveille aussi sur `kthread_stop()` : la version
  Jancar attendait seulement `tpd_flag` et le retrait restait bloqué. Les états pinctrl
  `state_focal_power_output0/1` sont facultatifs : aucun DT AC8227L ne les a ; sans eux la broche d'alimentation
  n'est pas pilotée (la carte alimente la dalle) et la détection continue.
- `GT928` : écriture de `/proc/gt9xx_config` bornée (`%14s`, copie limitée à la longueur écrite), outil Goodix
  (`goodix_tool`) avec tampon de lecture `vzalloc` et en-tête vérifié avant usage.
- Codes `KEY_JERRY_POWER` à `KEY_JERRY_MENU` (`0x290` à `0x295`) et `KEY_JERRY_WAKEUP` (`0x2a0`) dans
  `include/uapi/linux/input.h`. Libres jusqu'à Linux 4.19 ; à partir de 4.20 ce sont les `KEY_MACRO*`.

## Démarrage contact coupé

Comme sur l'AC8257 : si aucun pilote ne trouve sa puce au démarrage (puce pas encore alimentée), `mtk_tpd` réessaie
1 s après chaque allumage de l'écran, 20 fois au plus, et sur demande :

```bash
adb shell "echo 1 > /sys/module/mtk_tpd/parameters/retry_probe"
```

Android voit alors arriver le périphérique d'entrée `mtk-tpd` à chaud.

## Calibration (`gt9xx_props`)

Le noyau stock et ce noyau appliquent `x' = (A·x + B·y + C) / Div`, `y' = (D·x + E·y + F) / Div` sur les
coordonnées lues sur la puce. Écriture : `A B C D E F Div` dans `/sys/devices/soc/soc:touch@/gt9xx_props` (chemin
du DT stock ; `gt9xx_props` est un attribut du périphérique `mtk-tpd`).

Les valeurs viennent de `/jancar/config/pointercal.xml` (et `pointercal-<largeur>x<hauteur>.xml`) : un nœud
`<node touch="…">` par panneau, items `A` à `F` et `Div`. Exemples de la partition `jancar` de l'unité JCAC10003 :
`A=-1 C=1024 E=1 Div=1` = axe X inversé sur un écran de 1024 points. Sous le firmware stock, c'est `ivi-services`
qui les écrit ; sous LibreHU, le service `librehu_touchcal` de la ROM (AC8257) ou LibreHU-service.

Interfaces du noyau stock lues par les applis Jancar et pas encore refaites : `/proc/gt9xx_config` (configuration
de la puce ; le début identifie le panneau), `/proc/gt9xx_disabletp` (couper le tactile),
`/sys/hynitron_debug/hynfwupdate` et `hyntpfwver` (Hynitron).
