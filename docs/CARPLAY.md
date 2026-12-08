# CarPlay (AC8227L)

État au 08/12/2026 : **parties 1 et 2 sur 3 faites** (bascule de rôle, crochets MUSB, fonctions gadget iAP2 et NCM,
rôle USB forcé, classe `dual_role_usb`), compilées, pas essayées sur l'autoradio. Reste le PCM des appels.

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

## Fait (partie 2)

| Élément | Fichier | Notes |
|---|---|---|
| Fonction gadget `iap2` | `drivers/usb/gadget/function/f_iap2.c` | code AC8257 porté en 3.18 (configfs 3.18) ; `/dev/iAP2Dev`, uevents `carplay=ready` / `carplay=disconnect` (classe `carplay_gadget_iap2`), `set_alt` met `g_carplay_setalt` ; corrigé : `open` rendait `+ENODEV`, `poll` sans contrôle, mutex non rendu dans l'attribut configfs, `misc_register` deux fois ; messages par transfert passés en `pr_debug` |
| Fonction gadget `ncm` (réseau USB de la vidéo / audio CarPlay) | `drivers/usb/gadget/function/f_ncm.c` | f_ncm 3.18 d'origine + uevent CarPlay du stock : `carplay=interface<N>` (classe `carplay_gadget_ncm`) au bind ; `ncm_unbind` ne libère plus une requête absente |
| Colle `android.c` | `drivers/usb/gadget/android.c` | `ncm_function_*`, `ncm_ethaddr`, `iap2_function_*` reconstruits depuis le binaire stock (même ordre : `ffs`, `ncm`, `iap2`, …) ; `f_ncm.c` et `f_iap2.c` compilés dans `android.c` comme le stock ; `ncm_ethaddr` : le stock écrivait des `int` après `ethaddr[5]` (`%hhx` ici) ; chemins d'erreur qui rendent l'instance |
| Rôle USB forcé | `usb20/mt8127/usb20.c`, `usb20_host.c`, `musb_core.h` | `.set_mode` était commenté : `b_peripheral` / `a_host` ne faisaient rien. Comme le stock : `mt_usb_set_mode` retient le rôle (`forced_mode`) et relance `musb_id_pin_work`, qui l'utilise au lieu de sonder la broche ID |
| `/sys/class/dual_role_usb/otg` | `usb20/musb_core.c` | reconstruit depuis le stock (`dual_role_init`, `otg_dual_role_*`) ; état tiré de la ligne de commande (`otg=host`, sinon périphérique : le chargeur Jancar passe `otg=dev`) ; écrire `data_role` bascule le contrôleur ; utilisé par les applis tierces (SpeedPlay) |

`sys.usb.config=carplay` du vendor stock (`init.ac8227l.usb.rc`) marche donc tel quel : `mode` → `b_peripheral`,
fonctions `iap2,ncm`. Ne pas activer `CONFIG_USB_CONFIGFS_NCM` en plus (deux « ncm » enregistrés).

## Reste à faire

3. PCM des appels CarPlay (`sound/soc/mediatek/ac8227l/mt_soc_pcm_carplay_call.c` du stock, 21 fonctions, pas dans
   l'AC8257) et `ATC_CARPLAY_DBUFFER_SUPPORT`.

Hors CarPlay, vus en chemin : attributs MUSB `protocol` (`usb20` / `usb11`), `dump`, `dvr` et le mode « DVR » du
stock (`usb0=dvre` sur la ligne de commande → `musb_disable_disconnect_flag` : l'hôte ne coupe pas une caméra USB
qui décroche) ; l'AC8257 a ce mode dans `musb_host.c`.
