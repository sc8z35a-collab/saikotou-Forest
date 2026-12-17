#!/usr/bin/env python3
"""Verify the shipped sheets, and optionally compare them with the nine original archives."""
import argparse
import csv
from hashlib import sha256
from pathlib import Path
from zipfile import ZipFile
from compress import sheets


def check(condition, message):
    if not condition:
        raise SystemExit(message)


def verify_sources(paths, rows):
    size = 0
    for group, path in enumerate(paths, start=1):
        size += path.stat().st_size
        with ZipFile(path) as archive:
            originals = sheets(archive, group)
            expected = [row for row in rows if row['atlas'].startswith(f'{group}-')]
            check(len(originals) == len(expected), f'{path.name} has the wrong number of sheets')
            for entry, row in zip(originals, expected):
                data = archive.read(entry)
                check(len(data) == int(row['original_bytes']) and
                      sha256(data).hexdigest() == row['sha256_original'],
                      f"Source does not match sheet {row['atlas']}")
    return size


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--originals', nargs=9, type=Path, metavar='ZIP',
                        help='provide packs 1, 2, 3, 4, 5, the additional pack, pack 6 and the two masonry packs in that order')
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[1]/'materials'
    with (root/'sizes.csv').open(encoding='utf-8', newline='') as csvfile:
        rows = list(csv.DictReader(csvfile))
    expected = [f'{n}-{i:02}' for n, count in enumerate((8, 8, 7, 8, 8, 7, 10, 4, 3), 1) for i in range(count)]
    check([r['atlas'] for r in rows] == expected, 'Wrong atlas indices in sizes.csv')
    check(len({x['sha256_original'] for x in rows}) == len(expected) - 1, 'Expected one repeated original image')
    check(sorted(f.stem for f in root.glob('*.webp')) == expected, 'Missing or unexpected WebP sheets')
    for row in rows:
        path = root/(row['atlas']+'.webp')
        data = path.read_bytes()
        check(data[:4] == b'RIFF' and data[8:12] == b'WEBP', f'Invalid WebP header in {path.name}')
        check(len(data) == int(row['webp_bytes']) and sha256(data).hexdigest() == row['sha256_webp'],
              f'File differs from ledger: {path.name}')
        check(len(data)*5 <= int(row['original_bytes']), f'Over 20% budget: {path.name}')
    for group in ('1', '2', '3', '4', '5', '6', '7', '8', '9', ''):
        subset = [r for r in rows if r['atlas'].startswith(group)]
        a = sum(int(r['original_bytes']) for r in subset)
        b = sum(int(r['webp_bytes']) for r in subset)
        print(group or 'Total', a, b, f'{100*b/a:.2f}%')
    if args.originals:
        size = verify_sources(args.originals, rows)
        compressed = sum(int(row['webp_bytes']) for row in rows)
        print(f'All {len(rows)} source images verified. ZIP total {size}, WebP {compressed} '
              f'({100*compressed/size:.2f}%)')


if __name__ == '__main__':
    main()
