#!/usr/bin/env python3
"""
Packs an Android boot image (header v0) the way the stock AC8227L boot.img and recovery.img are built
(JCAC10003-OC2-V1.1.21R7 and V1.1.80R6): page 2048, kernel at 0x80008000, ramdisk at 0x84000000, second at
0x80f00000, tags at 0x86900000, os_version 12.0.0 / 2021-10 (as stock). The command line is
"buildvariant=userdebug" in V1.1.21R7 and "buildvariant=user" in V1.1.80R6 (--cmdline, default: user).

    tools/ac8227l/mkbootimg.py <kernel (zImage-dtb)> <ramdisk.cpio.gz> <out.img>
                               [--cmdline <args>] [--cmdline-append <args>] [--size <partition bytes>]

The id field is the SHA-1 of the sections, as AOSP mkbootimg computes it. Given the stock kernel and ramdisk,
the output is byte for byte the stock image. --size pads the image with zeros to the partition size (16 MiB
for boot and recovery in the stock scatter) and fails if it does not fit.
"""
import argparse
import hashlib
import struct
import sys

PAGE = 2048
KERNEL_ADDR, RAMDISK_ADDR, SECOND_ADDR, TAGS_ADDR = 0x80008000, 0x84000000, 0x80F00000, 0x86900000
CMDLINE = "buildvariant=user"
OS_VERSION = 0x1800015A  # 12.0.0, patch 2021-10, copied from the stock header


def pad(data):
    return data + b"\0" * ((PAGE - len(data) % PAGE) % PAGE)


def main():
    ap = argparse.ArgumentParser(usage=__doc__)
    ap.add_argument("kernel")
    ap.add_argument("ramdisk")
    ap.add_argument("out")
    ap.add_argument("--cmdline", default=CMDLINE)
    ap.add_argument("--cmdline-append", default="")
    ap.add_argument("--size", type=int)
    a = ap.parse_args()
    kernel = open(a.kernel, "rb").read()
    ramdisk = open(a.ramdisk, "rb").read()
    cmdline = (a.cmdline + " " + a.cmdline_append).strip().encode()
    if len(cmdline) > 511:
        sys.exit("command line too long")
    sha = hashlib.sha1()
    for blob in (kernel, ramdisk, b""):
        sha.update(blob)
        sha.update(struct.pack("<I", len(blob)))
    hdr = struct.pack("<8s10I", b"ANDROID!", len(kernel), KERNEL_ADDR, len(ramdisk), RAMDISK_ADDR,
                      0, SECOND_ADDR, TAGS_ADDR, PAGE, 0, OS_VERSION)
    hdr += b"\0" * 16                       # name
    hdr += cmdline.ljust(512, b"\0")        # cmdline
    hdr += sha.digest().ljust(32, b"\0")    # id
    hdr += b"\0" * 1024                     # extra_cmdline
    img = pad(hdr) + pad(kernel) + pad(ramdisk)
    if a.size:
        if len(img) > a.size:
            sys.exit("image is %d bytes, partition %d" % (len(img), a.size))
        img = img.ljust(a.size, b"\0")
    open(a.out, "wb").write(img)
    print("%s: %d bytes (kernel %d, ramdisk %d)" % (a.out, len(img), len(kernel), len(ramdisk)))


if __name__ == "__main__":
    main()
