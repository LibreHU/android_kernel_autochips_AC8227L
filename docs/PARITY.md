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

Contrôle (build local du 12/12, GCC 4.9 AOSP) : **0 CRC changé** par rapport à `main` (r72), `module_layout`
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

## À essayer sur l'unité

Image `recovery_test_ac8227l.img` de `latest-ac8257-parity` sur RECOVERY (comme pour `main`), puis :
`dmesg | grep -i kernelsu`, `lsmod` (modules stock chargés), `ls /sys/module/kernelsu`.
