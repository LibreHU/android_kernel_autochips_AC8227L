# MCU des unités AC8227L

Analyse des micrologiciels MCU du paquet stock (`data.7z`, dossier `mcu/`). Profil importable pour LibreHU-service
et tableau complet des commandes : `docs/mcu-profiles.md` du dépôt LibreHU-service, section « Jancar AC8227L »
(fichier `docs/mcu-profiles/jancar-jc-8227l.json`).

| Fichier | Puce | Version | Protocole |
|---|---|---|---|
| `JCCM10`, `JCCM20` | 8051 | `JCCM10-0-2023.06.01_09:44` | JAC_V1, jeu de commandes « JC » réduit |
| `JCMM30` | Cortex-M (MM32 probable), application en `0x08001000` | `JCMM30-0-2024.06.09_23:12` | idem |
| `JCST_8229E2_8T7` | HK32C030C8T7, application en `0x08002400` | 16/11/2024 | identique à la MCU de l'AC8257 (96 % du code, même répartiteur) |

- Port réel **`/dev/ttyMT1`** (uart1), 115200 bauds : ouvert par `com.jancar.services` sous le noyau stock (`lsof`,
  JCAC10003, 12/12/2026). `ivi-config.ini` (`[Platform]`) dit `MCU_SERIAL_PATH=/dev/ttyS1` : sur l'AC8227L,
  `/dev/ttyS0-3` sont des ports 8250 sans matériel ; le service ouvre `ttyMT1`. Le boîtier CAN est sur
  **`/dev/ttyMT2`** (`com.can.activity`). Le stock met la MCU à jour depuis `/vendor/data/mcu` (dates dans
  `[McuUpdateDate]`).
- Trame : `EE FA LEN CMD D.. CS`, LEN = données + 1, CS = somme des octets précédents.
- Côté noyau : pilote `mtk_uart` (`mediatek,ac8227l-uart`), **sans DMA et sans contrôle de flux matériel** sur
  tous les ports, comme le stock (`mtk_uart_default_settings`). Avec les valeurs MT8127 (uart0 / uart1 en DMA VFIFO),
  `ttyMT1` ne recevait rien : corrigé dans `35a5b82c0`. Le dialogue se fait en espace utilisateur.
