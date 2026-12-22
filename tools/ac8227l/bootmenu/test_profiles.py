#!/usr/bin/env python3
"""Exercise the ARM profile code on the packed ramdisk, using qemu-arm."""
import gzip
import os
from pathlib import Path
import stat
import subprocess
import sys
import tempfile

from ramdisk_bootmenu import cpio_parse, signature

STOCK = Path(__file__).resolve().parent.parent / 'stock'


def read(path):
    entries = cpio_parse(gzip.decompress(Path(path).read_bytes()))
    files = {name: signature((f, body)) for f, name, body in entries}
    assert len(entries) == len(files)
    return files


def run(runner, packed, expected, cmdline, prop=None, rc=None, missing=None):
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        for name, (attrs, _, data) in packed.items():
            dest = root / name
            assert not name.startswith('/') and '..' not in dest.parts
            if stat.S_ISDIR(attrs[0]):
                dest.mkdir()
            elif stat.S_ISLNK(attrs[0]):
                dest.symlink_to(data.decode())
            else:
                assert stat.S_ISREG(attrs[0])
                dest.write_bytes(data)
                dest.chmod(stat.S_IMODE(attrs[0]))
        if prop is not None:
            (root / 'vendor/build.prop').write_bytes(prop)
        if rc is not None:
            (root / 'vendor/etc/init').mkdir(parents=True)
            (root / 'vendor/etc/init/init.jancar.rc').write_bytes(rc)
        if missing:
            (root / missing).unlink()
        status = subprocess.run(['qemu-arm', runner, cmdline], cwd=tmp).returncode
        if expected is None:
            assert status == 1 and (root / 'init').read_bytes() == packed['init'][2]
            return
        assert status == 0, (status, cmdline)
        actual = {str(p.relative_to(root)) for p in root.rglob('*')
                  if not p.is_relative_to(root / 'vendor') or p == root / 'vendor'}
        assert actual == expected.keys(), actual ^ expected.keys()
        for name, (attrs, dev, data) in expected.items():
            p = root / name
            if p.is_symlink():
                assert os.readlink(p).encode() == data
            elif p.is_file():
                assert p.stat().st_mode == attrs[0] and p.read_bytes() == data, name
            else:
                assert p.is_dir() and stat.S_ISDIR(attrs[0])
            src = name + '.80r6' if name + '.80r6' in packed and packed.get(name) != expected[name] else name
            if name == 'init' and packed['init.stock'] == expected[name]:
                src = 'init.stock'
            assert packed[src] == (attrs, dev, data), name


def main():
    runner = Path(sys.argv[1]).resolve()
    packed = read(sys.argv[2])
    a, b = [read(STOCK / ('boot_ramdisk_v1.1.%s.cpio.gz' % v)) for v in ('21r7', '80r6')]
    if len(sys.argv) == 5:
        va, vb = map(Path, sys.argv[3:])
        pa, pb = [(v / 'build.prop').read_bytes() for v in (va, vb)]
        assert not (va / 'etc/init/init.jancar.rc').exists()
        rc = (vb / 'etc/init/init.jancar.rc').read_bytes()
    else:
        prop = b'ro.board.platform=ac8227l\nro.vendor.build.date.utc='
        pa, pb, rc = prop + b'1715039846\n', prop + b'1763423794\n', b'# vendor\n'
    lvds, mipi = 'x lcm_index=1 y', 'lcm_index=0'
    for case in [(a, mipi, pa), (b, lvds, pb, rc), (a, lvds), (b, mipi),
                 (None, 'lcm_index=10'), (None, ''), (None, lvds + ' ' + mipi),
                 (None, lvds, pb), (None, mipi, pa, rc), (None, lvds, b'unknown'),
                 (None, mipi, pb, rc, 'sbin/charger.80r6'), (None, lvds, pa, None, 'init.stock')]:
        run(runner, packed, *case)
    print('Both stock trees restored and verified. Invalid profiles and missing files rejected.')


if __name__ == '__main__':
    main()
