#!/usr/bin/env python3
"""
ramdisk_bootmenu.py - puts the boot menu in front of Android in a stock AC8227L ramdisk (gzip + cpio newc).

    tools/ac8227l/bootmenu/ramdisk_bootmenu.py <ramdisk.cpio.gz> <bootmenu> <out.cpio.gz>

/init becomes /init.stock and the bootmenu binary becomes /init (mode 0750, root). bootmenu puts /init.stock back
in place before it starts Android. Same change as tools/bootmenu/mkboot.py of the device tree (branch TWRP),
which works on a whole boot.img; here the CI packs the image itself with tools/ac8227l/mkbootimg.py.
"""
import gzip
import sys


def cpio_parse(data):
    ents, off = [], 0
    while True:
        if data[off:off + 6] != b'070701':
            sys.exit('cpio newc expected at %d' % off)
        f = [int(data[off + 6 + 8 * i:off + 14 + 8 * i], 16) for i in range(13)]
        nsz, fsz = f[11], f[6]
        name = data[off + 110:off + 110 + nsz - 1].decode()
        off = (off + 110 + nsz + 3) & ~3
        body = data[off:off + fsz]
        off = (off + fsz + 3) & ~3
        if name == 'TRAILER!!!':
            return ents
        ents.append([f, name, body])


def cpio_build(ents):
    out = bytearray()
    for i, (f, name, body) in enumerate(ents + [[[0] * 13, 'TRAILER!!!', b'']]):
        f = list(f)
        f[0] = i + 1 if name != 'TRAILER!!!' else 0   # ino
        f[6] = len(body)
        f[11] = len(name) + 1
        f[12] = 0
        if name == 'TRAILER!!!':
            f[4] = 1                                   # nlink
        out += b'070701' + b''.join(b'%08X' % v for v in f) + name.encode() + b'\0'
        out += b'\0' * ((4 - len(out) % 4) % 4)
        out += body
        out += b'\0' * ((4 - len(out) % 4) % 4)
    return bytes(out)


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    src, bm_path, out = sys.argv[1:]
    ents = cpio_parse(gzip.decompress(open(src, 'rb').read()))
    names = [e[1] for e in ents]
    if 'init.stock' in names:
        sys.exit('ramdisk already has the boot menu (init.stock present)')
    init = ents[names.index('init')]
    init[1] = 'init.stock'
    bm = open(bm_path, 'rb').read()
    f = list(init[0])
    f[1] = 0o100750
    f[2] = f[3] = 0
    ents.append([f, 'init', bm])
    open(out, 'wb').write(gzip.compress(cpio_build(ents), 9, mtime=0))
    print('%s: %d entries, bootmenu %d bytes' % (out, len(ents), len(bm)))


if __name__ == '__main__':
    main()
