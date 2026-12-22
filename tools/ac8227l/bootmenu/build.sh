#!/bin/sh
# Compile bootmenu (ARM32 Cortex-A7, statique, sans libc). Regenerer l'interface : python3 gen_ui.py [secondes]
set -e
cd "$(dirname "$0")"
if [ ! -f ui_data.h ] || [ gen_ui.py -nt ui_data.h ]; then python3 gen_ui.py; fi
src=bootmenu.c; out=bootmenu
case "${1-}" in
  "") ;;
  --single) out=${2:?output path required}; set -- -DSINGLE_RAMDISK ;;
  --display-test) src=test_display.c; out=${2:?output path required}; set -- ;;
  *) src=test_profiles.c; out=$1; set -- ;;
esac
clang --target=armv7a-linux-gnueabi -mcpu=cortex-a7 -marm -mfloat-abi=soft -O2 -ffreestanding -fno-stack-protector \
      -nostdlib -static -fno-builtin -fuse-ld=lld -Wl,-e,_start -Wl,--gc-sections -s "$@" -o "$out" "$src"
echo "OK : $out ($(wc -c < "$out") octets)"
