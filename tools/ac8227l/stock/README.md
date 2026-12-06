# Stock AC8227L files used by the CI

Ramdisks of the Jancar firmware `JCAC10003-OC2-V1.1.80R6` (18/11/2025), cut out of its `boot.img` and
`recovery.img` byte for byte (gzip + cpio, as stock). Published here with the project owner's permission, only so
that the CI can pack test images (`.github/workflows/build.yml`, `tools/ac8227l/mkbootimg.py`).

| File | From | SHA-256 |
|---|---|---|
| `boot_ramdisk_v1.1.80r6.cpio.gz` | `boot.img` (Android 8.1 root: init, init.rc, ueventd.rc…) | `f19fdb737f7e16b24a0106f86c8a9870f4c945f08419406dc1632f0190355f77` |
| `recovery_ramdisk_v1.1.80r6.cpio.gz` | `recovery.img` (stock recovery) | `013efdce35dfa73bdd7974141294d0d0b02880d2b908e43402c24b605e82c8cd` |

`mkbootimg.py` with the stock kernel and one of these ramdisks gives the stock image byte for byte, except the
256-byte signature that ends both stock images (MediaTek verified boot of the LK: a locked LK refuses an image
without it, an unlocked one boots it in "orange" state).
