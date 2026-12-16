#!/usr/bin/env python3
"""Rasterize room names directly from the metric station plan for the mesh plates."""
from PIL import Image, ImageDraw, ImageFont
from research_plan import ROOT, ROOMS
from functools import lru_cache
import subprocess

@lru_cache(maxsize=None)
def font(size,heavy=True):
    query="Noto Sans CJK JP"+(":style=Bold" if heavy else "")
    f=subprocess.check_output(["fc-match","-f","%{file}",query],text=True)
    return ImageFont.truetype(f,size)

def build():
    atlas=Image.new("RGB",(2048,800),(40,46,52))
    bars={'N':'#c2c6c5','A':'#ffa455','B':'#57dbbd','C':'#74bcf0','D':'#ffd068','S':'#bfd6e5'}
    s=lambda c:tuple(bytes.fromhex(c[1:]))
    for index in range(80):
        panel=Image.new("RGB",(256,80),s('#25303a'))
        d=ImageDraw.Draw(panel)
        if index<len(ROOMS):
            cell=ROOMS[index]
            ink=bars[cell.ident[0]]
            d.rectangle((5,6,9,74),fill=ink)
            d.text((18,16),'B1   /   SECTOR   '+cell.ident[0],font=font(11,False),fill='#b0c2ce',anchor='lm')
            d.text((16,48),cell.ident,font=font(33),fill=ink,anchor='lm')
            n=min(25,151//len(cell.title))
            d.text((92,47),cell.title,font=font(n),fill='#f2f4f1',anchor='lm')
            d.line((93,65,232,65),fill='#98adbc')
        elif index in (70,71):
            d.rectangle((6,6,249,73),outline='#708592',width=2)
            d.rectangle((9,9,15,70),fill='#f1b14e')
            d.text((25,29),'G   航宙研究棟' if index==70 else 'B1   実験区画',font=font(25),fill='#fcfcfd',anchor='lm')
            d.text((27,57),'SF   /   SURFACE  +00 M' if index==70 else 'SF   /   FACILITY   −55 M',font=font(15,False),fill='#b9d2e4',anchor='lm')
        elif index==72:
            d.rectangle((3,2,253,78),fill='#9c7950',outline='#dac193',width=3)
            for j,c in enumerate(['#d8d6bf','#d4e7eb','#eff0ed','#dfc5b0','#f6f2d1','#cbdbcc','#daa47d']):
                x,y=8+j*34,9+(j*7)%9
                d.rectangle((x,y,x+31,y+47),fill=c)
                d.rectangle((x+3,y+4,x+23,y+7),fill='#444744')
                for k in range(7):
                    d.line((x+3,y+11+k*4,x+27-(5*k+j*3)%8,y+11+k*4),fill='#848a8c')
                d.ellipse((x+14,y-2,x+17,y+1),fill='#a33d21')
        elif index==76:
            d.rectangle((4,3,251,76),fill='#d9e1df')
            d.text((14,39),'CW  /  RW   01',font=font(30),fill='#14334a',anchor='lm')
            d.rectangle((224,9,246,71),fill='#109292')
        elif index==77:
            d.rectangle((4,4,251,75),fill='#efe6cc')
            d.text((12,25),'S F     0924    K',font=font(25),fill='#1d2022',anchor='lm')
            for j in range(56):
                x=12+j*4
                d.rectangle((x,43,x+(j*321%113)%3,67),fill='#131d24')
        atlas.paste(panel,((index%8)*256,(index//8)*80))
    atlas.save(ROOT/'assets/world/plates.webp',lossless=True,method=6)

if __name__=='__main__':build()
