# CarPlay (AC8227L)

État au 08/12/2026 : **partie 1 sur 3 faite** (bascule de rôle et crochets MUSB), compilée, pas essayée.

## Comment fait le stock (JCAC10003)

1. L'iPhone se branche sur le port OTG (`/mt_usb/musb-hdrc.0.auto/`, en hôte). Le pilote USB `carplay`
   (`05ac:12a8`) le voit et envoie l'uevent `carplay=connect` (classe `carplay`).
2. L'appli CarPlay écrit `carplay` dans `/sys/carplay/carplayenablestatus`, puis `role` dans `/sys/carplay/role` :
   le noyau lit les capacités de l'iPhone (requête Apple `0x53`) et lui demande de passer en hôte (`0x51`).
3. `sys.usb.config=carplay` (`init.ac8227l.usb.rc` du vendor) : `write /sys/atc2ctl/mode b_peripheral`, puis
   fonctions gadget `iap2,ncm` (idProduct `2019`), `/dev/iAP2Dev` en 0666.
4. Fin de session : bus suspendu sans SOF → `musb_carplay_dis_detected` envoie `carplay=disconnect` ;
   `sys.usb.config=nocarplay` remet `a_host`.

Bibliothèques stock qui utilisent ces nœuds : `libusbdservice.so` (`/sys/carplay/*`), `CarplayService.apk`,
`libiapsession.so`, `libcarplay_plugin_impl.so` (iAP2).

## Fait (partie 1)

| Élément | Fichier | Notes |
|---|---|---|
| Pilote `carplay` (bascule de rôle, `/sys/carplay`, uevents) | `drivers/misc/mediatek/usb20/mt8127/carplay.c` | code AC8257 (mêmes fonctions que le stock) ; chemin OTG du stock ; `sysfs_streq` ; fuites de `kobject_get_path` corrigées |
| Crochets MUSB | `drivers/misc/mediatek/usb20/musb_core.c` | suspension du bus en session CarPlay → contrôle du compteur SOF ; minuterie `b_wait_acon` ; suspend / resume ; `mode` accepte `a_host` / `b_peripheral` (noms du stock) en plus de `host` / `peripheral` |
| Attributs MUSB + `/sys/atc2ctl` | idem | MediaTek les avait coupés (`#undef CONFIG_SYSFS`) ; remis avec `ATC_CARPLAY_FEATURE`, aussi sous `/sys/atc2ctl` comme le stock ; `srp` : `kstrtol` écrivait un `long` dans un `unsigned short` (corrigé) |
| Option | `CONFIG_ATC_CARPLAY_FEATURE=y` | même nom que le stock |

Différences volontaires avec le stock : pas de pilotage VBUS ni d'affinité d'IRQ (le stock n'en fait pas, l'AC8257
si) ; la détection SOF ne remplace la minuterie HNP que pendant une session CarPlay.

## Reste à faire

2. Fonctions gadget `iap2` (`f_iap2.c` de l'AC8257, `/dev/iAP2Dev`, met `g_carplay_setalt`) et `ncm` dans
   `drivers/usb/gadget/android.c` (le stock y a `iap2_function_*`, `ncm_function_*`, `ncm_ethaddr`).
   Attributs MUSB du stock encore absents : `protocol`, `dump`, `dvr`.
3. PCM des appels CarPlay (`sound/soc/mediatek/ac8227l/mt_soc_pcm_carplay_call.c` du stock, 21 fonctions, pas dans
   l'AC8257) et `ATC_CARPLAY_DBUFFER_SUPPORT`.
