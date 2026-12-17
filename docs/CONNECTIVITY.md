# AC8227L built-in connectivity (experimental)

The 21R7 and 80R6 vendors ship different symbol CRCs for WMT and Gen2 WLAN.
A single kernel cannot satisfy both module sets. The default configuration links
the six drivers into the kernel instead. No firmware, HAL or ROM is replaced.

## Startup

- Register only the WMT detector during kernel init. Android's wmt_loader sets
  the chip ID and issues COMBO_IOCTL_DO_MODULE_INIT after firmware is available.
- Initialize WMT once, then Bluetooth, FM, GPS, the Wi-Fi control device and
  WLAN Gen2. GPS registers STP once. A failed client is logged independently.
- Android init may still insmod the six old modules. The module loader returns
  EEXIST for their exact internal names. This is expected, not proof of radio
  operation. No vendor files need to be removed.
- The AC8227L glue uses the MT8127 power domain, bus clock, two DT register
  windows, separate BT/WLAN VCN33 controls and the MT6627 FM backend.
  EMI remap is at infra + 0x310, OSC_EN at +0x800 bit 17 and WLAN PDMA
  at 0x11000180. Chip ID timeout must not touch unmapped RGU/SPM registers.

## Test on each board separately

Keep a known working backup. From r80, `boot_bootmenu_ac8227l.img` contains both
stock profiles. Check dmesg for `bootmenu: ramdisk (VENDOR) 21R7` or `80R6` before
testing the radios. Record any `(lcm_index)` fallback. Both recovery images and
the CI boot images up to r79 are **21R7 only**.
The previous r78 screen test does not validate these drivers.

1. Cold boot. Check dmesg for CONSYS, chip ID 0x8127, EMI, WMT and the four
   "AC8227L: ... init 0" results. Check for firmware errors after ueventd retries.
2. Scan, associate and transfer data on Wi-Fi. Test hotspot and reconnection.
3. Pair a phone and stream audio. Test Wi-Fi and Bluetooth concurrently.
   Car-side HFP/A2DP profiles still depend on Android.
4. Check a GNSS fix outdoors and FM tune, seek, audio and RDS where available.
5. Cycle each radio and repeat after sleep/resume. Check for resets or hangs.

To revert at build time disable CONFIG_MTK_COMBO_DRV_BUILD_IN and use a
kernel with matching vendor module CRCs. Do not ignore CRC mismatches.

## Source lineage

- MediaTek GPLv2 drivers from [Alcatel O1](https://github.com/LgPWNd/Alcatel_mt6739_5059R_and_5041C_universal_kernel-4.4.95-/tree/d242602d34922b2faef7050ff32bff688075bb66/kernel-4.4.95/drivers/misc/mediatek/1-modules/connectivity).
  Selected common, BT MT66xx, GPS, FM MT6627, WLAN adaptor and Gen2 AHB
  sources, with the MT6735 PDMA implementation adapted for MT8127.
- [MediaTek MT8163 platform](https://github.com/amazon-oss/android_kernel_amazon_mt66xx-common/blob/0c704c7bed38fe9b2778f6c114c56674b55fb9ad/module/common_main/platform/mt8163.c)
  as a starting point for the MT8127 platform operations.
