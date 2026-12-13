# Branche `ac8257-parity` : rapprocher le noyau AC8227L du noyau AC8257 (UJC201)

Demande du 12/12/2026 : « Avoir les mêmes drivers, features et optimisations que le kernel ac8257 / ujc 201 (drivers,
tweaks, lto, kernel plus grand si besoin avec le redimensionnement de la partition boot, inclure les modules réseau
dans le kernel, ksu etc). Pour cette partie là, fais une seconde branche. » Branche tirée de `main` (`bdd84964a`, r72).
Prerelease de la CI : `latest-ac8257-parity` (même workflow que `main`, mêmes images).

## Fait

| Sujet | Détail |
|---|---|
| KernelSU-Next | Pilote du noyau AC8257 4.9 (`drivers/kernelsu`, API 5, v3.4.2-legacy), crochets manuels, adapté au 3.18 et à l'ARM 32 bits : `drivers/kernelsu/README.ac8227l`. `CONFIG_KSU=y`, `CONFIG_KSU_MANUAL_HOOK=y`. |
| Crochets LSM | Pas d'empilement LSM en 3.18 : `security/security.c` appelle `ksu_lsm_task_fix_setuid` / `ksu_lsm_inode_rename` après SELinux. |
| Modules | Plus aucun `=m` : `BRIDGE_NETFILTER`, `NETFILTER_XT_MATCH_PHYSDEV`, `USB_GSPCA`, `HW_RANDOM`, `CRYPTO_ANSI_CPRNG` intégrés. |
| Réseau (comme l'AC8257) | TCP BIC / CUBIC / HTCP / Westwood (CUBIC par défaut), `VETH`, diag TCP / UDP, VTI IPv4 / IPv6, tunnel IPv6, clés USB réseau (CDC EEM / MBIM, DM9601, MCS7830, QMI, SMSC75xx / 95xx, SR9700 / 9800, Huawei NCM, Sierra). |
| Crypto, FS | GCM, CMAC, XTS, CTS, GHASH, DRBG HMAC, LZ4 ; overlayfs (modules KernelSU), HFS, HFS+, NTFS (lecture). |
| Ajouts faciles (13/12/2026) | Demande « fait tout les trucs faciles » après la comparaison AC8257 / AC8227L. Pilotes déjà présents dans l'arbre 3.18, intégrés : Ethernet USB Realtek RTL8152 / 8153, RTL8150, Pegasus, iPhone (`ipheth`), CDC ACM, CDC WDM, modems `qcserial` et `sierra`, `DUMMY`, manettes PlayStation (`hid-sony` + vibration) ; gouverneur `conservative` ; ordonnanceur d'E/S `deadline` par défaut (comme l'AC8257) ; JIT BPF (ARM 32 bits). |
| Boost tactile | `drivers/misc/librehu/ac8227l_input_boost.c` (`AC8227L_INPUT_BOOST`) : à chaque nouveau contact, plancher CPU à `freq_khz` (1 040 000, `DVFS_F2` de `mt_cpufreq.c`) pendant `duration_ms` (100), par un notifier de politique cpufreq (`policy->min`, jamais au-dessus de `policy->max`). Le boost perfmgr de MediaTek n'a pas de partie MT8127. Réglages : `/sys/module/ac8227l_input_boost/parameters/`, `freq_khz=0` le coupe. |
| Batterie pleine sur secteur | `drivers/power/librehu_battery.c` (`LIBREHU_FAKE_BATTERY`), porté de l'AC8257 vers l'API 3.18 : batterie 100 %, pleine, et secteur branché, chacun seulement si aucun pilote n'a déjà ce nom. Aucune batterie dans la config de l'AC8227L : sans ça, LineageOS afficherait 0-1 % (vu sur l'AC8257). `librehu_battery.enable=0` sur la ligne de commande le coupe. |
| Lecteur CD audio | `drivers/cdrom/cdrom.c` : tampon de sense propre à `cdrom_read_cdda_bpc()`, comme l'AC8257 (le `blk_execute_rq()` du 3.18 remet aussi `rq->sense` à NULL : panique sur un `READ CD` refusé). Taille en constante locale : l'en-tête `scsi/scsi_cmnd.h` changeait les CRC des exports cdrom. |

Contrôle (build local du 13/12, GCC 4.9 AOSP, avec les ajouts faciles) : **0 CRC changé** par rapport à `main` (r72)
et à `ac8257-parity` r73, `module_layout` `0xad738591` ; `zImage-dtb` 6 423 586 octets.

Contrôle précédent (build local du 12/12) : **0 CRC changé** par rapport à `main` (r72), `module_layout`
`0xad738591` : les modules stock du vendor (Wi-Fi, BT, GPS, FM) se chargent toujours. `zImage-dtb` 6 368 986 octets
(r72 : 6 121 202), partition BOOTIMG de 16 Mio : pas besoin de l'agrandir.

## Pas fait, et pourquoi

| Sujet | Raison |
|---|---|
| LTO | Il faut clang (ThinLTO) ; ce 3.18 MediaTek se compile avec GCC 4.9, la LTO de GCC n'existe pas pour le noyau 3.18. |
| Wi-Fi / BT / GPS / FM intégrés (comme `lto32` de l'AC8257) | Les sources des pilotes de connectivité MT8127 (`wmt_drv`, `wlan_drv_gen2`…) ne sont pas dans ce dépôt (seul l'adaptateur `connadp`) ; les modules stock du vendor restent utilisés. |
| `NET_NS`, ACL POSIX, chiffrement ext4, `KEYS` | Changent des structures du noyau, donc les CRC : les modules stock ne se chargeraient plus. |
| Gestionnaire KernelSU | L'APK KernelSU Next v3.4.2 n'a du code natif que pour arm64-v8a, x86_64 et riscv64 : il ne s'installe pas sur cette unité 32 bits. Il faut un gestionnaire et un `ksud` compilés pour armeabi-v7a (à faire). |
| Boot plus grand | Inutile : 6,4 Mo de noyau dans 16 Mio. |
| Tactile Hynitron (CST3xx) | Le pilote de l'AC8257 (`hynitron_cstxxx.c`, rétroporté de Linux 6.x) demande les fonctions `touchscreen_*` de Linux 4.x, absentes du 3.18, et son nœud de DT sur un AC8227L n'est pas connu (le stock a `hyn_cst3xx` dans le cadre `mtk_tpd`, sans sources) ; pas d'unité de test avec cette dalle (voir `docs/TOUCH.md`). |
| exFAT, LAN78xx, CH9200, schedutil, ChaCha20-Poly1305 | Absents du 3.18 (pilotes externes ou Linux 4.x). |
| Overclock CPU / GPU, politique thermique, boost USB | Autres pilotes (MT8127, Mali-450) : à étudier à part. |

## À essayer sur l'unité

Image `recovery_test_ac8227l.img` de `latest-ac8257-parity` sur RECOVERY (comme pour `main`), puis :
`dmesg | grep -i kernelsu`, `lsmod` (modules stock chargés), `ls /sys/module/kernelsu`.

Ajouts du 13/12 : `dmesg | grep librehu_battery` (« battery registered »), `cat /sys/class/power_supply/battery/capacity`
(100), `cat /sys/block/mmcblk0/queue/scheduler` (`[deadline]`), `cat /sys/module/ac8227l_input_boost/parameters/freq_khz`,
`cat /sys/devices/system/cpu/cpu0/cpufreq/scaling_min_freq` pendant un toucher (1040000), clé Ethernet USB Realtek.
