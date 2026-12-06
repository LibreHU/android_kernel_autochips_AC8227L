# MCU des unités AC8227L

Analyse des micrologiciels MCU du paquet stock (`data.7z`, dossier `mcu/`). Profil importable pour LibreHU-service
et tableau complet des commandes : `docs/mcu-profiles.md` du dépôt LibreHU-service, section « Jancar AC8227L »
(fichier `docs/mcu-profiles/jancar-jc-8227l.json`).

| Fichier | Puce | Version | Protocole |
|---|---|---|---|
| `JCCM10`, `JCCM20` | 8051 | `JCCM10-0-2023.06.01_09:44` | JAC_V1, jeu de commandes « JC » réduit |
| `JCMM30` | Cortex-M (MM32 probable), application en `0x08001000` | `JCMM30-0-2024.06.09_23:12` | idem |
| `JCST_8229E2_8T7` | HK32C030C8T7, application en `0x08002400` | 16/11/2024 | identique à la MCU de l'AC8257 (96 % du code, même répartiteur) |

- Port `/dev/ttyS1`, 115200 bauds (`ivi-config.ini`, `[Platform]`). Le stock met la MCU à jour depuis
  `/vendor/data/mcu` (dates dans `[McuUpdateDate]`).
- Trame : `EE FA LEN CMD D.. CS`, LEN = données + 1, CS = somme des octets précédents.
- Côté noyau : rien de spécial, un port série 8250 / MediaTek UART suffit. Le dialogue se fait en espace utilisateur.
