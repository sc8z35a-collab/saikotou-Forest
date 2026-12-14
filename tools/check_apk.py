#!/usr/bin/env python3
"""Inspect deployment content and the APK/ELF alignment for 16 KB Android devices."""
import argparse
from pathlib import Path
import struct
from zipfile import ZipFile, ZIP_STORED

root = Path(__file__).resolve().parents[1]
abis = {'arm64-v8a': 183, 'x86_64': 62}
page = 16384


def check(condition, what):
    if not condition:
        raise ValueError(what)


def elf(data, arch):
    check(data[:6] == b'\x7fELF\x02\x01', 'Expected little-endian ELF64')
    kind, cpu = struct.unpack_from('<HH', data, 16)
    check((kind, cpu) == (3, abis[arch]), 'Unexpected shared library for '+arch)
    offset = struct.unpack_from('<Q', data, 32)[0]
    stride, count = struct.unpack_from('<HH', data, 54)
    loads = 0
    for j in range(count):
        kind, flags, pos, address, _, length, _, align = struct.unpack_from(
            '<II6Q', data, offset + j * stride)
        if kind == 1:  # PT_LOAD
            check((flags & 3) != 3, 'Writable executable segment')
            check(align >= page and (pos-address) % page == 0, 'Unaligned segment')
            check(pos+length <= len(data), 'Truncated ELF')
            loads += 1
    check(loads > 1, 'Missing loadable segments')
    print(arch, loads, 'loadable segments aligned to 16 KB')


def inspect(path):
    expected = {p.relative_to(root).as_posix(): p for p in (root/'assets').rglob('*') if p.is_file()}
    libs = {f'lib/{arch}/libsaikotou.so': arch for arch in abis}
    required = {'AndroidManifest.xml', 'classes.dex', 'resources.arsc'}
    with ZipFile(path) as apk, path.open('rb') as stream:
        entries = apk.namelist()
        check(len(set(entries)) == len(entries), 'Duplicate records')
        check(set(entries) >= required | libs.keys() | expected.keys(), 'Missing APK files')
        for info in apk.infolist():
            name = info.filename
            if name.startswith(('res/', 'META-INF/')) or name in required:
                continue
            if name in expected:
                check(name.endswith(('.vert', '.frag', '.glsl', '.txt', '.bin', '.webp')), name)
                check(expected[name].read_bytes() == apk.read(name), 'Different asset '+name)
                continue
            check(name in libs, 'Unexpected APK entry '+name)
            check(info.compress_type == ZIP_STORED, 'Compressed native library')
            stream.seek(info.header_offset+26)
            n, extra = struct.unpack('<HH', stream.read(4))
            check((info.header_offset+30+n+extra) % page == 0, 'Unaligned APK entry')
            elf(apk.read(name), libs[name])
        check(apk.testzip() is None, 'APK checksum mismatch')
        print(len(expected), 'assets verified against the source tree')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('apk', type=Path)
    inspect(parser.parse_args().apk)
