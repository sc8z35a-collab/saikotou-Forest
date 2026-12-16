#!/usr/bin/env python3
"""Pack the nineteen research finish boards. Original ZIP is only needed for baking.
ImageMagick prepares independent mip chains. Android's etc1tool writes blocks
that can be sampled directly as ETC2 RGB8 on every ES 3 device.
"""
import argparse
import csv
from hashlib import sha256
import io
import os
from pathlib import Path
from struct import Struct
import subprocess
import tempfile
from zipfile import ZipFile
import zlib

ROOT = Path(__file__).resolve().parents[1]
FILE = ROOT/'assets/world/labtiles.bin'
LEDGER = ROOT/'materials/research.csv'
HEADER = Struct('<4sIII')
LAYER = Struct('<III')
MAGIC = b'LFT1'
COUNT = 19*9
FIELDS = ('sheet', 'input_bytes', 'input_sha256', 'bytes', 'sha256', 'fine_tiles')
# Tile order on each board, top-left is zero. Prefer dials, service panels,
# continuous flooring and close-up parts over the small insets and fasteners.
PRIORITY = (
    '318546072', '254618703', '457316802', '761204853', '612048375',
    '365871420', '832176540', '503672148', '405127386', '460123785',
    '327508641', '357281064', '604731852', '037184562', '410632857',
    '261374085', '574310682', '172846350', '543672108',
)
INSET = (12, 13, 10, 13, 12, 26, 10, 13, 35, 11, 13, 34, 12, 12, 12, 11, 12, 12, 27)


def check(ok, msg):
    if not ok:
        raise SystemExit(msg)


def sheets(z):
    a = [e for e in z.infolist() if e.filename.lower().endswith(('.jpg', '.jpeg'))
         and not e.filename.startswith('__MACOSX/')]
    check(len(a)*9 == COUNT == len(INSET)*9 == len(PRIORITY)*9, f'Expected {COUNT//9} JPEG boards')
    return (z.read(e) for e in a)


def levels(size):
    while size:
        yield size
        size //= 2


def bytes_at(side):
    return ((side+3)//4)**2 * 8


def compress(board, data, tmp):
    (tmp/'board.jpg').write_bytes(data)
    edge = INSET[board]
    cmd = ['magick', 'board.jpg', '-crop', '3x3@', '+repage', '-shave', f'{edge}x{edge}',
           '-colorspace', 'RGB', '-filter', 'Lanczos', '-strip', '-depth', '8', '+adjoin',
           '-define', 'png:compression-level=1']
    for side in levels(512):
        # Tiny levels still need one 4 x 4 encoded block.
        cmd += [
            '-resize', f'{side}x{side}!', '-colorspace', 'sRGB']
        if side < 4:
            cmd += ['-virtual-pixel', 'edge', '-gravity', 'NorthWest',
                    '-set', 'option:distort:viewport', '4x4+0+0',
                    '-filter', 'point', '-distort', 'SRT', '0', '+repage']
        cmd += ['-write', f'PNG24:m{side}-%d.png', '-colorspace', 'RGB']
        if side < 4:
            cmd += ['-crop', f'{side}x{side}+0+0', '+repage', '-filter', 'Lanczos']
    subprocess.run(cmd+['null:'], cwd=tmp, check=True, env=dict(os.environ, MAGICK_THREAD_LIMIT='1'))
    choices = []
    for tile in range(9):
        blocks = {}
        for side in levels(512):
            subprocess.run(['etc1tool', f'm{side}-{tile}.png', '--encodeNoHeader', '-o', 'blocks'],
                           cwd=tmp, check=True, stdout=subprocess.DEVNULL)
            blocks[side] = (tmp/'blocks').read_bytes()
            check(len(blocks[side]) == bytes_at(side), 'Unexpected ETC block size')
        pair = {}
        for size in (256, 512):
            raw = b''.join(blocks[k] for k in levels(size))
            body = zlib.compress(raw, 9)
            pair[size] = LAYER.pack(size, len(body), zlib.crc32(raw))+body
        choices.append(pair)
    return choices


def bake(path):
    records, packed, count = [], [], 0
    with ZipFile(path) as z, tempfile.TemporaryDirectory() as scratch:
        for i, data in enumerate(sheets(z)):
            choices = compress(i, data, Path(scratch))
            fine = []
            size = sum(len(p[256]) for p in choices) + (HEADER.size if i == 0 else 0)
            for key in PRIORITY[i]:
                j = int(key)
                extra = len(choices[j][512])-len(choices[j][256])
                if (size+extra)*5 <= len(data):
                    fine.append(j)
                    size += extra
            count += len(fine)
            block = b''.join(p[512 if j in fine else 256] for j, p in enumerate(choices))
            packed.append(block)
            records.append([i, len(data), sha256(data).hexdigest(), size, sha256(block).hexdigest(),
                            ' '.join(map(str, sorted(fine)))])
            print('board', i, len(data), size, fine, flush=True)
    packet = HEADER.pack(MAGIC, COUNT, count, COUNT-count)+b''.join(packed)
    check(len(packet)*5 <= path.stat().st_size, 'Exceeded archive budget')
    FILE.write_bytes(packet)
    with LEDGER.open('w', newline='') as f:
        writer = csv.writer(f, lineterminator='\n')
        writer.writerow(FIELDS)
        writer.writerows(records)


def verify(path):
    packet = FILE.read_bytes()
    with LEDGER.open() as f:
        rows = list(csv.DictReader(f))
    check(len(rows)*9 == COUNT, 'Ledger has wrong board count')
    if path:
        with ZipFile(path) as z:
            for data, r in zip(sheets(z), rows):
                check(sha256(data).hexdigest() == r['input_sha256'] and len(data) == int(r['input_bytes']),
                      'Original board mismatch')
        check(len(packet)*5 <= path.stat().st_size, 'Over 20% of original ZIP')
    inp = io.BytesIO(packet)
    magic, num, hi, lo = HEADER.unpack(inp.read(HEADER.size))
    check(magic == MAGIC and num == COUNT and lo+hi == num and min(hi, lo) > 0, 'Invalid header')
    high = 0
    resident = 0
    for i, r in enumerate(rows):
        start = inp.tell()
        fine = []
        for j in range(9):
            res, length, crc = LAYER.unpack(inp.read(LAYER.size))
            check(res in (256, 512), 'Unsupported layer resolution')
            raw = zlib.decompress(inp.read(length))
            check(zlib.crc32(raw) == crc and len(raw) == sum(map(bytes_at, levels(res))), 'Bad ETC2 mip chain')
            resident += len(raw)
            if res == 512:
                fine.append(j)
                high += 1
        size = inp.tell()-start+(HEADER.size if i == 0 else 0)
        check(int(r['sheet']) == i and int(r['bytes']) == size and size*5 <= int(r['input_bytes']) and
              sha256(packet[start:inp.tell()]).hexdigest() == r['sha256'] and
              fine == list(map(int, r['fine_tiles'].split())), f'Board {i} failed integrity / size check')
    check(high == hi and inp.tell() == len(packet), 'Wrong tile count or packet length')
    orig = sum(int(r['input_bytes']) for r in rows)
    print(f'{COUNT//9} boards, {hi} x 512, {lo} x 256, {resident} GPU bytes, {orig} -> {len(packet)} '
          f'({100*len(packet)/orig:.2f}%). All {COUNT} mip chains verified.')


def main(description=__doc__):
    parser = argparse.ArgumentParser(description=description)
    parser.add_argument('mode', choices=['bake', 'verify'])
    parser.add_argument('--source', type=Path)
    args = parser.parse_args()
    if args.mode == 'bake':
        check(args.source, 'Pass --source with the original textures ZIP')
        bake(args.source)
    verify(args.source)


if __name__ == '__main__':
    main()
