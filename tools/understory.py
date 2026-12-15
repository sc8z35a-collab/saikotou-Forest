#!/usr/bin/env python3
"""Build small, tileable material swatches for the forest floor meshes."""
from pathlib import Path
from subprocess import run
from zipfile import ZipFile
import argparse
from surfaces import SOURCES

# The acorns are modelled from scratch using existing timber and cup textures.
# Only surface samples are taken from the remaining object references.
samples={
    'UmberCap':(0,590,584,298,177),
    'FernGreen':(1,903,713,40,24),
    'ConeScale':(2,779,1281,86,43),
    'Scarlet':(4,1044,1025,101,79),
    'LeafVein':(4,1238,849,113,85),
    'DriftBark':(5,285,909,343,173)
}
def main():
    args=argparse.ArgumentParser(description=__doc__)
    args.add_argument('archive',type=Path)
    path=args.parse_args().archive
    out=Path(__file__).resolve().parents[1]/'assets'/'surf'
    with ZipFile(path) as archive:
        files=[f for f in archive.namelist() if f.lower().endswith('.png')]
        if len(files)!=6:
            raise ValueError('Expected six object sheets')
        for key,(frame,x,y,w,h) in samples.items():
            destination=out/f'{list(SOURCES).index(key):02}.webp'
            run(['magick','-','-crop',f'{w}x{h}+{x}+{y}','+repage',
                 '-alpha','off','-resize','256x256!','(', '+clone','-flop',')','+append',
                 '(','+clone','-flip',')','-append','-strip','-quality','90',str(destination)],
                 input=archive.read(files[frame]),check=True)
if __name__=='__main__':
    main()
