# Stock AC8227L files used by the CI

Ramdisks of two Jancar firmwares, cut out of their `boot.img` and `recovery.img` byte for byte (gzip + cpio, as
stock). Published here with the project owner's permission, only so that the CI can pack test images
(`.github/workflows/build.yml`, `tools/ac8227l/mkbootimg.py`).

The CI uses **V1.1.21R7**: the firmware of the project owner's JCAC10003 unit (07/05/2024, `userdebug`, boot
command line `buildvariant=userdebug`), taken from a full eMMC backup of that unit. Its root imports
`/init.jancar.rc` from the ramdisk; the V1.1.80R6 root imports `/vendor/etc/init/init.jancar.rc`, which the
V1.1.21R7 vendor partition does not have.

| File | From | SHA-256 |
|---|---|---|
| `boot_ramdisk_v1.1.21r7.cpio.gz` | V1.1.21R7 `boot.img` (Android 8.1 root: init, init.rc, init.jancar.rc, ueventd.rc…) | `ea9b8d6b503a1dd3eb829eb551b13d6e9580f5b5cfac968164317f5a4f2368a4` |
| `recovery_ramdisk_v1.1.21r7.cpio.gz` | V1.1.21R7 `recovery.img` (stock recovery) | `a1ca0bb71ffbe5d6e59c8e265756c6b4a066799c829a58fb25f8a99122c29cca` |
| `boot_ramdisk_v1.1.80r6.cpio.gz` | `JCAC10003-OC2-V1.1.80R6` (18/11/2025, `user`) `boot.img` | `f19fdb737f7e16b24a0106f86c8a9870f4c945f08419406dc1632f0190355f77` |
| `recovery_ramdisk_v1.1.80r6.cpio.gz` | V1.1.80R6 `recovery.img` | `013efdce35dfa73bdd7974141294d0d0b02880d2b908e43402c24b605e82c8cd` |

`mkbootimg.py` with the stock kernel, one of these ramdisks and the matching command line (`--cmdline`) gives the
stock image byte for byte, except the 256-byte signature that ends both stock images (MediaTek verified boot of the
LK: a locked LK refuses an image without it, an unlocked one boots it in "orange" state).
