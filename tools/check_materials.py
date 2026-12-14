#!/usr/bin/env python3
from pathlib import Path
import csv
root=Path(__file__).resolve().parents[1]/'materials'
with (root/'sizes.csv').open() as csvfile:
    rows=list(csv.DictReader(csvfile))
assert len(rows)==39
assert len(set(x['sha256_original'] for x in rows))==38
for r in rows:
    f=root/(r['atlas']+'.webp')
    assert f.read_bytes()[8:12]==b'WEBP'
    assert f.stat().st_size==int(r['webp_bytes'])
    assert f.stat().st_size*5<=int(r['original_bytes'])
for i in ['1','2','3','4','5','']:
    subset=[r for r in rows if r['atlas'].startswith(i)]
    a=sum(int(r['original_bytes']) for r in subset)
    b=sum(int(r['webp_bytes']) for r in subset)
    print(i or 'Total',a,b,f'{100*b/a:.2f}%')
