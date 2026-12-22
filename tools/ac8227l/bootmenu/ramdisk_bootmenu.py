#!/usr/bin/env python3
"""
ramdisk_bootmenu.py - puts the boot menu in front of Android in a stock AC8227L ramdisk (gzip + cpio newc).

    tools/ac8227l/bootmenu/ramdisk_bootmenu.py <21r7.cpio.gz> <80r6.cpio.gz> <bootmenu> <out.cpio.gz>

Store the common files once. PID 1 restores the selected stock root before exec.
"""
from pathlib import Path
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


ALTERNATES = ('init', 'sbin/charger', 'init.rc', 'ueventd.rc')


def read_stock(path, rc):
    entries = cpio_parse(gzip.decompress(Path(path).read_bytes()))
    files = {name: (f, body) for f, name, body in entries}
    if len(files) != len(entries) or 'init.stock' in files or any(
            name.endswith('.80r6') for name in files):
        sys.exit('duplicate or reserved path in %s' % path)
    if b'import ' + rc not in files['init.rc'][1].splitlines():
        sys.exit('wrong Jancar import in %s' % path)
    return files


def signature(entry):
    f, body = entry
    return f[1:5], f[7:11], body  # mode, uid/gid, nlink, device numbers and content


def main():
    if len(sys.argv) != 5:
        sys.exit(__doc__)
    a, b, bm_path, out = sys.argv[1:]
    base = read_stock(a, b'/init.jancar.rc')
    other = read_stock(b, b'/vendor/etc/init/init.jancar.rc')
    if base.keys() - other.keys() != {'init.jancar.rc'} or other.keys() - base.keys():
        sys.exit('unexpected stock ramdisk layout')
    changed = {n for n in other if signature(base[n]) != signature(other[n])}
    if changed != set(ALTERNATES):
        sys.exit('unexpected stock differences: %s' % sorted(changed))

    ents = [[f, 'init.stock' if n == 'init' else n, body] for n, (f, body) in base.items()]
    for name in ALTERNATES:
        f, body = other[name]
        ents.append([f, name + '.80r6', body])
    bm = Path(bm_path).read_bytes()
    f = list(base['init'][0])
    f[1] = 0o100750
    f[2] = f[3] = 0
    ents.append([f, 'init', bm])
    Path(out).write_bytes(gzip.compress(cpio_build(ents), 9, mtime=0))
    print('%s: %d entries, bootmenu %d bytes' % (out, len(ents), len(bm)))


if __name__ == '__main__':
    main()
