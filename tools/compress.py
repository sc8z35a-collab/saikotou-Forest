#!/usr/bin/env python3
"""Compress complete source atlases without ever putting the original files in Git."""
import argparse
import csv
import hashlib
from pathlib import Path
from subprocess import run
import tempfile
import zipfile

def pack_id(path):
    # Keep indices 1..6 stable for legacy sheets and saved project files.
    if path.stem.startswith('追加テクスチャ'):
        return 6
    if path.stem.startswith(('城の廃墟専用タイル','keeptex')):
        return 8
    if path.stem.startswith(('懸け橋の廃墟','bridge')):
        return 9
    number=int(path.stem[-1])
    return number if number<6 else number+1

def sheets(archive, group):
    """Keep the extra panels in their supplied order. Earlier sets use filenames."""
    files=[f for f in archive.infolist() if not f.is_dir() and
           Path(f.filename).suffix.lower() in {'.jpg','.png','.jpeg','.webp'} and
           not f.filename.startswith('__MACOSX/')]
    if group==9:
        # Exclude reference views. Only three sheets in this pack are tiles.
        if len(files)!=8:
            raise ValueError('Unexpected bridge pack')
        files=files[2:5]
    if group<6 or group==7:
        files.sort(key=lambda f:f.filename)
    if not files:
        raise ValueError('No material images in group '+str(group))
    return files

def convert(src, dest, max_bytes):
    for side in (3072, 2048, 1536, 1200, 1024, 800, 512):
        for q in (91, 86, 80, 73, 65, 55, 40):
            run(['magick',str(src),'-auto-orient','-strip','-resize',f'{side}x{side}>',
                '-define','webp:method=5','-quality',str(q),str(dest)],check=True)
            if dest.stat().st_size <= max_bytes:
                return q
    raise ValueError('Unable to meet byte budget')

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('archives',nargs='+',type=Path)
    p.add_argument('--dest',default='materials',type=Path)
    a=p.parse_args()
    a.dest.mkdir(exist_ok=True,parents=True)
    with tempfile.TemporaryDirectory() as tmp:
        rows=[]
        for src in sorted(a.archives):
            n=pack_id(src)
            with zipfile.ZipFile(src) as z:
                files=sheets(z,n)
                total=sum(f.file_size for f in files)
                ratio=.197 * min(1.,src.stat().st_size/total)
                for i,f in enumerate(files):
                    name=f'{n}-{i:02}'
                    path=Path(tmp)/('atlas'+Path(f.filename).suffix.lower())
                    data=z.read(f)
                    path.write_bytes(data)
                    dest=a.dest/(name+'.webp')
                    q=convert(path,dest,int(f.file_size*ratio))
                    rows.append([name,hashlib.sha256(data).hexdigest(),len(data),dest.stat().st_size,q,
                                 hashlib.sha256(dest.read_bytes()).hexdigest()])
                    print(name, len(data),dest.stat().st_size,q,flush=True)
        with (a.dest/'sizes.csv').open('w',newline='') as out:
            c=csv.writer(out,lineterminator='\n')
            c.writerow(['atlas','sha256_original','original_bytes','webp_bytes','quality','sha256_webp'])
            c.writerows(sorted(rows))
if __name__=='__main__':main()
