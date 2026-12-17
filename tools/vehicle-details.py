#!/usr/bin/env python3
"""Pack the supplied close-ups into a mip-safe detail atlas. No full photos ship."""
from pathlib import Path
import argparse
import subprocess
import tempfile
import zipfile

# Rectangles measured at half resolution. Relative order within each ZIP is significant.
# body (0 blue / 1 lavender), source frame, crop l,t,r,b, tile x,y,w,h
pieces = [
    (1, 5, (362,310,594,385), (0,0,432,132)),        # fluted glass
    (1, 5, (284,315,348,383), (444,0,108,132)),
    (0, 0, (903,214,1047,308), (564,0,190,132)),
    (0, 0, (937,582,1022,630), (768,0,158,98)),
    (1, 6, (422,443,570,481), (0,144,352,108)),
    (0, 1, (398,360,552,403), (364,144,338,108)),
    (0, 0, (877,390,1128,416), (716,144,300,50)),
    (1, 2, (547,397,816,480), (0,264,384,122)),
    (1, 2, (903,549,1082,726), (396,264,162,168)),
    (1, 2, (1008,447,1098,490), (568,264,128,64)),
    (1, 5, (537,530,580,571), (708,264,90,90)),
    (1, 2, (647,534,710,598), (813,264,88,88)),
    (0, 0, (514,296,579,321), (713,375,125,55)),
    (1, 6, (470,406,582,421), (0,404,203,35)),
    (0, 1, (828,422,961,434), (211,404,171,32)),
    (0, 2, (123,213,1249,554), (0,450,1010,274)),   # underbody
    (1, 7, (157,214,1238,556), (0,738,1010,274)),
]

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('blue',type=Path)
    parser.add_argument('purple',type=Path)
    args=parser.parse_args()
    dest=Path(__file__).resolve().parents[1]/'assets'/'cars'
    dest.mkdir(parents=True,exist_ok=True)
    with tempfile.TemporaryDirectory() as temp:
        command=['magick','-size','1024x1024','xc:#171b1d']
        for car,src in enumerate((args.blue,args.purple)):
            with zipfile.ZipFile(src) as z:
                frames=[x for x in z.namelist() if x.lower().endswith('.jpeg')]
                assert len(frames)==(8,11)[car]
                for index,(body,key,rect,tile) in enumerate(pieces):
                    if body!=car:
                        continue
                    path=Path(temp)/f'{index}.jpeg'
                    path.write_bytes(z.read(frames[key]))
                    x1,y1,x2,y2=rect
                    x,y,w,h=tile
                    command+=['(',str(path),'-crop',f'{2*(x2-x1)}x{2*(y2-y1)}+{2*x1}+{2*y1}',
                              '+repage','-resize',f'{w}x{h}!',')','-geometry',f'+{x}+{y}','-composite']
        subprocess.run(command+['-strip','-quality','93',str(dest/'detail.webp')],check=True)

if __name__=='__main__':
    main()
