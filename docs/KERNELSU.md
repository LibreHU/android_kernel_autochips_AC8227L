# KernelSU dans le noyau AC8227L (32 bits)

KernelSU donne l'accès root **appli par appli** : une appli n'a rien tant que l'utilisateur ne l'a pas autorisée dans
l'appli de gestion. Ajouté le 24/12/2026 dans `drivers/kernelsu/`.

**État : testé dans un simulateur (QEMU, ARM 32 bits), pas encore sur un autoradio.**

## Ce qu'il faut pour que ça marche

| Élément | Où |
|---|---|
| Ce noyau, avec `CONFIG_KSU=y` | `arch/arm/configs/ac8227l_defconfig` |
| L'appli KernelSU Next **32 bits** | [LibreHU-KernelSU-Next-App](https://github.com/LibreHU/LibreHU-KernelSU-Next-App), paquet `org.librehu.ksunext` |

L'appli officielle KernelSU Next n'existe qu'en 64 bits : elle ne s'installe pas sur cet autoradio.

## Origine du code

- Base : [rsuntk/KernelSU](https://github.com/rsuntk/KernelSU) `078583b` (24/11/2026), qui garde les vieux noyaux et l'ARM 32 bits.
- Repris de [KernelSU Next](https://github.com/KernelSU-Next/KernelSU-Next), branche `legacy` `aff55cb1` : protocole
  version 7, liste des autorisations et ses changements, type de crochets, numéro de version.
- Auteurs : tiann et contributeurs de [KernelSU](https://github.com/tiann/KernelSU), rifsxd, rsuntk, backslashxx.
  Licence GPL-2.0 (`drivers/kernelsu/LICENSE`).

## Choix faits ici

| Sujet | Choix |
|---|---|
| Crochets | écrits à la main, sous `#ifdef CONFIG_KSU` : `fs/exec.c`, `fs/open.c`, `fs/stat.c`, `kernel/reboot.c`, `security/security.c`. Pas de kprobes ni de table d'appels système modifiée |
| Appli de gestion acceptée | **une seule** : `org.librehu.ksunext`, signée par la clé des applis LibreHU (signature APK v2 seule). La clé de test publique et les clés des autres forks sont retirées |
| Règles SELinux | la politique est copiée, modifiée à part, puis échangée sous `policy_rwlock` (`ksu_policydb_write()` et `ksu_policydb_swap()` dans `security/selinux/ss/services.c`). Le code d'origine allouait de la mémoire machine arrêtée |
| Qui peut donner le root | l'appli de gestion, et un programme qui est déjà root (`manager_or_root`), comme KernelSU Next : la ROM LibreHU s'en sert pour donner le root à ses propres applis au démarrage (`librehu_ksugrant`, [arbre de la ROM](https://github.com/LibreHU/android_device_alps_8227l_demo)). Une appli ordinaire reste refusée |
| Démarrage de `ksud` | `init` peut le lancer depuis `/data` (monté `nosuid`) dans le contexte `ksu` : `is_ksu_transition()`, appelée par `check_nnp_nosuid()` dans `security/selinux/hooks.c`. Sans ça, les modules ne démarrent jamais, même en SELinux permissif. Même correction que les noyaux AC8257 |
| Root retiré | effet immédiat, même pour une appli déjà ouverte (`CONFIG_KSU_ENABLE_FULL_UID_CHECKS`) |
| Coupé | `KSU_SELINUX_HIDE`, `KSU_FEATURE_ADBROOT`, `KSU_HOSTSREDIRECT`, `KSU_SHELL_HAS_SU_ALWAYS`, `KSU_DEBUG` |

`CONFIG_OVERLAY_FS` est absent, comme au stock : un module qui remplace des fichiers de `/system` a besoin d'un
« métamodule » à montage simple (magic mount). Les modules à scripts marchent sans.

## Essais

Simulateur : QEMU `virt`, Cortex-A7, 4 cœurs, contrôles du noyau allumés (`PROVE_LOCKING`, `DEBUG_ATOMIC_SLEEP`), politique
SELinux d'un Android 8.1.

| Essai | Résultat |
|---|---|
| Pilote, avec l'appli **publiée** (33769, `9a4d039b`) et sa vraie signature : appli reconnue, fausse appli refusée, root donné puis repris, règles SELinux, 4 programmes en parallèle | 40 contrôles sur 40, aucune alarme du noyau |
| Vrai programme de la ROM (`librehu_ksugrant`) et `ksud` lancé par `init` depuis un `/data` `nosuid` : applis LibreHU et ViPER4Android autorisées, refus de l'utilisateur gardé, autres applis refusées, choix enregistrés, `su` avant l'arrivée de `ksud`, appli désinstallée | 16 contrôles sur 16 ; 10 échouaient sur la version du 24/12/2026 (r95) |
| Même essai avec le code d'origine des règles SELinux | alarme « sleeping function called from invalid context » : la correction est utile |
| Même essai avec le raccourci d'origine de `su` | une appli déjà ouverte garde le root : la correction est utile |
| Vrai `ksud` 32 bits : démarrage, règles, module installé / lancé / retiré, shell root d'une appli autorisée | 22 contrôles sur 22 |
| Noyau complet de l'autoradio, GCC 4.9 | se construit et se lie, `zImage-dtb` 6 857 930 octets |

Pas couvert : le matériel AC8227L lui-même (le simulateur ne l'imite pas) et l'écran de l'appli.

## Revenir en arrière

Réécrire l'image de démarrage précédente. Pour un noyau sans KernelSU : `# CONFIG_KSU is not set` dans le defconfig ;
tout le code ajouté hors de `drivers/kernelsu/` disparaît alors à la compilation.
