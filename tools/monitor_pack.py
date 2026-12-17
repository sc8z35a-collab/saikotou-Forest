#!/usr/bin/env python3
"""Pack / validate layer size and checksums. Encoding lives in monitor-pack.sh."""
from pathlib import Path
from argparse import ArgumentParser
from hashlib import sha256
import struct
import zlib

root = Path(__file__).resolve().parents[1]
ledger = root/'materials/monitors.csv'
data = root/'assets/world/panels.bin'
parser = ArgumentParser()
parser.add_argument('--bake', type=Path)
parser.add_argument('--source', type=Path)
args = parser.parse_args()
w, h = 1280, 720
size = 0
while True:
    size += ((w+3)//4)*((h+3)//4)*8
    if w == h == 1:
        break
    w, h = max(w//2, 1), max(h//2, 1)

if args.bake:
    records = ['panel,source_bytes,source_sha256,encoded_bytes,encoded_sha256']
    body = bytearray(b'SCR1')
    for k in range(25):
        photo = (args.bake/f'{k}.jpg').read_bytes()
        raw = (args.bake/'data'/f'{k}.bin').read_bytes()
        if len(raw) != size:
            raise SystemExit(f'Unexpected image size {len(raw)}, expected {size}')
        layer = zlib.compress(raw, 9)
        body += struct.pack('<II', len(layer), zlib.crc32(raw))+layer
        records.append(f'{k},{len(photo)},{sha256(photo).hexdigest()},{len(layer)},{sha256(layer).hexdigest()}')
    data.write_bytes(body)
    ledger.write_text('\n'.join(records)+'\n')

body = data.read_bytes()
assert body[:4] == b'SCR1'
p = 4
orig = 0
rows = ledger.read_text().splitlines()[1:]
assert len(rows) == 25
for i, line in enumerate(rows):
    num, n, digest, b, code = line.split(',')
    orig += int(n)
    length, crc = struct.unpack_from('<II', body, p)
    p += 8
    layer = body[p:p+length]
    p += length
    assert int(b) == length and int(num) == i and sha256(layer).hexdigest() == code
    raw = zlib.decompress(layer)
    assert zlib.crc32(raw) == crc and len(raw) == size
assert p == len(body) and len(body)*5 <= orig
if args.source:
    from zipfile import ZipFile
    assert len(body)*5 <= args.source.stat().st_size
    with ZipFile(args.source) as z:
        names = [n for n in z.namelist() if n.lower().endswith(('.jpg', '.jpeg', '.png'))
                 and not n.startswith('__MACOSX/')]
        assert len(names) == 25
        for row, name in zip(rows, names):
            assert sha256(z.read(name)).hexdigest() == row.split(',')[2]
print(f'25 panels, {size*25} GPU bytes. {orig} -> {len(body)} ({100*len(body)/orig:.2f}%)')
