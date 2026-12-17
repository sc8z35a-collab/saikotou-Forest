#!/usr/bin/env python3
"""Rebuild the in-game research station's A1 drawing set and CAD model.
python tools/research_drawings.py Regular.ttf Bold.ttf (Japanese TrueType fonts)
"""
import sys, math
from pathlib import Path
import ezdxf
from reportlab.pdfgen.canvas import Canvas
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.lib.units import mm
from reportlab.lib.colors import HexColor as color
from research_plan import ROOMS, RUNS, LINKS, BASE, NETWORK, DEST, TYPES, validate, emit

emit()
for label,source in zip(('R','B'),sys.argv[1:3]):
    pdfmetrics.registerFont(TTFont(label,source))
path=DEST/'Research-Station.pdf'
c=Canvas(str(path),pagesize=(841*mm,594*mm),pageCompression=1)
c.setTitle('Saikotou Forest   |   地下宇宙船研究所　配置・断面・設備図')
c.setAuthor('Saikotou Forest')
ink='#142f42'; grey='#516d7b'; faint='#b8cbd0'; tint='#edf4f5'; accent='#00776f'; red='#bc5034'
zones={'S':'#e7edf2','N':'#e7edf2','A':'#deeeee','B':'#e3edf8','C':'#f4eddb','D':'#e6e6f5'}
def txt(x,y,s,h=4,fg=ink,style='R',align='L'):
    c.setFillColor(color(fg));c.setFont(style,h)
    {'L':c.drawString,'C':c.drawCentredString,'R':c.drawRightString}[align](x,y,str(s))
def rect(x,y,w,h,fill=None,pen=ink,t=.33):
    c.setLineWidth(t)
    if pen:c.setStrokeColor(color(pen))
    if fill:c.setFillColor(color(fill))
    c.rect(x,y,w,h,stroke=bool(pen),fill=bool(fill))
def line(x,y,u,v,pen=ink,t=.32):
    c.setLineWidth(t);c.setStrokeColor(color(pen));c.line(x,y,u,v)
def circle(x,y,r,pen=ink,fill=None):
    c.setLineWidth(.4);c.setStrokeColor(color(pen))
    if fill:c.setFillColor(color(fill))
    c.circle(x,y,r,stroke=1,fill=int(bool(fill)))
def dim(a,b,y,s=None,k=1,vertical=False):
    if vertical:
        c.saveState();c.translate(y,0);c.rotate(90)
        dim(a,b,0,s,k);c.restoreState();return
    line(a,y,b,y,grey,.23)
    for j in (a,b):
        line(j,y-3,j,y+3,grey,.25);line(j-1.32,y-1.32,j+1.32,y+1.32,ink,.43)
    txt((a+b)/2,y+1.8,s if s is not None else f'{(b-a)/k:,.2f}',3.75,grey,'B','C')
def sheet(no,title,scale,sub):
    c.scale(mm,mm)
    rect(12,12,817,570,None,ink,.6)
    rect(12,537,817,45,ink,None)
    txt(25,565,'SAIKOTOU FOREST     /     ISLAND RESEARCH DIVISION     •     01.04',4,'#87e2d9','B')
    txt(24,546,title,11,'#ffffff','B')
    txt(636,552,scale,6.2,'#ffffff','B')
    txt(815,550,no,12,'#ffffff','B','R')
    txt(25,523,sub,4.45,grey)
    line(12,42,829,42,ink,.49)
    txt(24,27,'孤島宇宙船研究所',6,ink,'B')
    txt(112,27,'地下 1 階　基準床 EL −42.000 m     /     地上乗り場 EL +13.000 m',4.35,grey)
    txt(470,27,'寸法 m　　原寸出力 A1　　ゲーム内設計図・施工用には使用不可',4.1,grey)
    txt(813,26,no+'    /    REV 1.4',5,accent,'B','R')
def done():c.showPage()
def tag(x,y,key,s,fg=accent):
    txt(x,y,key,4.4,fg,'B');txt(x+22,y,s,4.35,ink)
def plan(z0,z1,major=False):
    if major:
        def xy(x,z):return 45+z,293+x
        k=1
    else:
        def xy(x,z):return 401+2*x,453-2*(z-z0)
        k=2
    def box(x,a,u,b,fill,pen=ink,w=.29):
        if a>z1 or b<z0:return
        p,q=xy(x,max(a,z0));r,t=xy(u,min(z1,b))
        rect(min(p,r),min(q,t),abs(p-r),abs(t-q),fill,pen,w)
    box(-175,z0,175,z1,'#fafcfc',ink,.49)
    for x in range(-150,175,25):line(*xy(x,z0),*xy(x,z1),faint,.108)
    for z in range(z0,z1+1,10):line(*xy(-175,z),*xy(175,z),faint,.094)
    for j,(x,w) in enumerate(RUNS):
        a,b=((11,739),(11,735.6),(0,750))[j]
        box(x-w/2,a,x+w/2,b,'#c4d9dd',grey)
    for z in LINKS:
        box(-175,z-4,175,z+4,'#c4d9dd',grey)
        if z0<=z<=z1:
            a,b=xy(0,z);line(*xy(-175,z),*xy(175,z),accent,.26)
            if not major:txt(41,b-1.2,'Z '+str(z),3.6,accent,'B','R')
    for x,w in RUNS:line(*xy(x,z0),*xy(x,z1),accent,.21)
    for r in ROOMS:
        x,a,u,b=r.box
        if a<z0 or b>z1:continue
        box(x,a,u,b,zones[r.ident[0]],ink,.44)
        if r.tall:box(x+7,a+12,u-7,b-12,'#fcdfd2',red)
        d,e=xy(*r.center)
        if major:
            txt(d,e-1.61,r.ident,4.13,ink,'B','C')
        else:
            txt(d,e+6.5,r.ident,5.26,ink,'B','C')
            txt(d,e-.4,r.title,3.61,ink,'B','C')
            txt(d,e-6.4,f'{r.width} × {r.depth} m',3.17,grey,'R','C')
            txt(d,e-11.6,f'CH {r.height:.2f}',3.02,grey,'R','C')
            if r.tall:txt(d,e-34,'下部作業床  EL −52.800',4.15,red,'B','C')
        q,j=xy(r.entrance,r.z)
        line(*xy(r.entrance,r.z-1.5),*xy(r.entrance,r.z+1.5),accent,1.3)
        if not major:line(q,j,q+5*r.side,j,accent,.52)
    if major:
        circle(*xy(0,738),3.2,red,red)
        for i,z in enumerate(LINKS[:-1]):
            txt(125+z,482,'0'+str(i+1)+'   /   '+ 'ABCD'[i]+' 区',5,ink,'B','C')
        for a,b in zip([0]+LINKS,LINKS+[750]):dim(45+a,45+b,495,str(b-a))
        dim(45,795,507,'750.00');dim(118,468,812,'350.00',vertical=True)
        tag(45,94,'N ←','北端 Z 0　　　東は図面上方　　中心通路 X 0')
        tag(321,94,'EV','昇降機中心  X 0  /  Z 738　　行程 55.00',red)
        tag(579,94,'B1','70 室　　区画面積合計 52,576 ㎡')
        txt(45,71,'図面構成',5.2,ink,'B')
        txt(108,71,'A-11 ～ 14　区画別平面　　A-21　組立坑と階段　　V-01　昇降路　　M-01　設備断面　　M-02　幹線経路　　S-01 ～ 04　室別寸法表',4.55)
        line(775,301,775,340,red,.45);txt(775,346,'EV',4.3,red,'B','C')
    else:
        for x,name in [(-118,'西通路  8 m'),(0,'中央通路  8 m'),(118,'搬送通路  12 m')]:
            txt(401+x*2,464,name,4,accent,'B','C')
        lim=[-175,-118,0,118,175]
        for a,b in zip(lim,lim[1:]):dim(401+a*2,401+b*2,476,k=2)
        dim(51,751,498,'350.00')
        dim(133,453,770,'160.00',vertical=True)
        txt(792,454,'N ↑',5,ink,'B')
        txt(51,103,'通路中心　X −118 ／ 0 ／ +118 m　　　横断通路幅 8.00 m　　　CH は基準床からの天井高',4.84)
        txt(51,83,'一般室　間口 24 m　　入口壁厚 0.304 m　　側壁厚 0.285 m　　背面壁厚 0.311 m　　床厚 0.305 m',4.62,grey)
        txt(51,64,'緑の短線は入口の位置を示す。機体組立坑の掘下げ範囲は橙色。座標原点は島内の X 16 ／ Y −42 ／ Z 402 m。',4.44,grey)
sheet('A-01','地下宇宙船研究所　　全体配置図','1 : 1,000','長手 750 m　　短手 350 m　　各横断通路の中心から次の中心まで 160 m　　橙色は組立坑と昇降機')
plan(0,750,True);done()
for i,zone in enumerate('ABCD'):
    sheet(f'A-1{i+1}',f'地下 1 階　　{zone} 区　平面図','1 : 500',f'北側接続 Z {LINKS[i]}　　南側接続 Z {LINKS[i+1]}　　室と廊下は同一空間で連続する。通路中心線と入口はゲーム内の座標から作図。')
    plan(LINKS[i],LINKS[i+1]);done()
sheet('A-21','組立坑　　上部回廊・掘下げと昇降階段','1 : 200','A05 軌道機組立坑　・　D01 有人機組立坑　　室の入口を下方にそろえた共通詳細　　下部床は B1 より 10.800 m 下')
rect(74,212,680,280,tint,ink,.85);rect(134,247,560,210,'#f7e5dc',red,.64)
for i in range(-6,7):
    for y in [233.46,470.54]:rect(411.7+50*i,y-2.66,4.635,5.32,grey)
for s in [-1,1]:
    y=212+5*(12 if s<0 else 44)
    for j in range(3):
        x=414+s*(56-9.6*j)*5
        rect(min(x,x-s*37.2),y-10,37.2,20,'#ffffff',ink)
        for i in range(24):line(x-s*i*1.55,y-10,x-s*i*1.55,y+10,ink,.21)
        if j!=2:rect(min(x-s*37.2,x-s*48),y-10,10.8,20,tint)
    txt(414+s*198,y+16,'24 × 3 段　幅 4.000',4.1,ink,'B','C')
for a,b in [(74,134),(134,694),(694,754)]:dim(a,b,500,k=5)
dim(74,754,511,'136.00');dim(212,492,780,'56.00',vertical=True)
dim(247,457,767,'42.00',vertical=True)
txt(414,358,'下部作業床　　112.00 × 42.00 m',8,ink,'B','C')
txt(414,343,'EL −52.800　　上部回廊 EL −42.000　　屋根下面 EL −28.800',5,red,'B','C')
for i,(x,z) in enumerate([(74,137),(134,83),(694,83),(754,137)]):
    if i in (0,2):line(x,z,x+60,z,ink,1)
    else:line(x,z,x,z+54 if i==1 else z,ink,1)
line(134,83,694,83,ink,1);line(694,83,694,137,ink,1);line(694,137,754,137,ink,1)
line(74,137,74,203,ink,.58);line(754,137,754,203,ink,.58);line(74,203,754,203,ink,1)
for j in range(3):
    x=134+48*j;y=137-18*j
    for i in range(24):
        line(x,y,x,y-.75,red,.45);line(x,y-.75,x+1.55,y-.75,red,.45)
        x+=1.55;y-=.75
    if j<2:line(x,y,x+10.8,y,red,.45)
dim(83,137,771,'10.800',vertical=True);dim(137,203,771,'13.200',vertical=True)
txt(414,163,'長手断面   A — A　　　各階段は 72 段　　蹴上げ 0.150 ／ 踏面 0.310 ／ 中間踊場 2.160',5,ink,'B','C')
txt(74,59,'対角 2 か所に階段を配置。1 連あたり 7.440 m。上部通路は長手端部 12.000 m、奥行方向 7.000 m。',4.7,grey);done()
sheet('V-01','地上入口と地下乗り場　　昇降路','1 : 150   /   1 : 25','中心位置　X 0.000 ／ Z 738.000　　島内 X 16.000 ／ Z 1140.000　　南側から乗車、北側へ下車。')
k=1000/150;lo=91;hi=lo+55*k
rect(152-3.16*k,lo-2.124*k,6.32*k,63.505*k,tint,ink,.67)
for s in [-1,1]:
    x=152+2.294*s*k;line(x,lo-12.6,x,hi+26,grey,.91)
    for i in range(17):
        y=lo+(-1.89+.772+i*3.582)*k
        line(x,y,x+4.1*s,y,ink,1)
    circle(152+s*7,lo+60.453*k,5.2,ink,'#e6b061')
    for y in [lo,hi]:line(152+s*21,y,152+s*85,y,ink,.86)
for y,desc in [(lo,'B1   −42.000'),(hi,'GL   +13.000')]:
    rect(138.1,y,27.8,3.31*k,'#84cfc4',ink,.5);txt(33,y+2,desc,4.4,ink,'B')
dim(lo,hi,255,'55.000 m',vertical=True)
for j in range(5):
    line(133+j*.68,lo,133+j*.68,hi+19,NETWORK[j][-1],.52)
txt(95,512,'昇降路断面　1 : 150',5.4,ink,'B')
cx=481;cy=362
rect(cx-126.36,cy-109.34,252.72,218.68,tint,ink,.68)
rect(cx-80,cy-88,160,176,'#ffffff',accent,1.09)
for s in [-1,1]:
    line(cx-48,cy+s*88,cx+48,cy+s*88,'#ffffff',1.41)
    line(cx-40,cy+s*88,cx+40,cy+s*88,accent,.23)
    for d in [-1,1]:
        rect(cx+s*91.76-3.78,cy+d*66.44-1.92,7.56,3.84,ink)
        circle(cx+s*59.76,cy+d*59.96,5,grey,'#fbe9c8')
for key,title,d,u,y,col in NETWORK:circle(cx-101.6,cy-40*u,d*20,col,col)
dim(cx-80,cx+80,489,'4.000');dim(cy-88,cy+88,cx+139,'4.400',vertical=True)
txt(cx,365,'貫通かご　　1 : 25',6,ink,'B','C');txt(cx,350,'4.000 × 4.400　　天井下 3.130',4.3,grey,'R','C')
txt(cx,458,'北　地下側出口',4.1,accent,'B','C');txt(cx,262,'南　地上側入口',4.1,accent,'B','C')
for i,(key,label) in enumerate([('01','ガイド 4 本　軸 X ±2.294 ／ Z ±1.661'),('02','支持金物　上下間隔 3.582 × 16 区間'),('03','緩衝器 4 基　軸 X ±1.494 ／ Z ±1.499'),('04','乗り場の上枠下端　各床 +3.088'),('05','主巻上機　B1 +60.453'),('06','西側立上り 5 系統　X −2.540'),('07','ピット底版　6.319 × 5.578 × 0.490')]):
    tag(333,207-i*19,key,label)
for i,label in enumerate(['凡例','緑の実線　かご内法','黄の円　下部緩衝器','濃い矩形　案内レール','五色の円　立管断面','上下のかごは停止位置を重ねて表示']):
    txt(646,466-16*i,label,4.58,ink,'B' if i==0 else 'R')
done()
sheet('M-01','一般通路　　設備断面・枝管詳細','1 : 20','幹線 5 系統　　中央通路 8.00 m　　曲面天井頂部 6.72 m　　搬送通路のみ幅 12.00 m、頂部 7.94 m')
x=262;y=99
line(x-200,y,x+200,y,ink,1.8)
for s in [-1,1]:
    line(x+s*200,y,x+s*200,y+151,ink,1.6)
    line(x+s*55.35,y+168.5,x+s*55.35,y+330,grey,.63)
    line(x+s*158,y+150,x+s*169,y+150,accent,2.61)
    rect(x+s*183-4,y+44,8,54,'#d6e7e7')
c.setLineWidth(1.5);c.setStrokeColor(color(ink));c.arc(x-214,y+151-185,x+214,y+151+185,0,180)
rect(x-59.925,y+166.3,119.85,4.7,grey)
for i,(key,title,d,u,h,col) in enumerate(NETWORK):
    circle(x+50*u,y+h*50,d*25,col,col)
    line(x+50*u,y+h*50+6,x+50*u,y+204,col,d*50)
    circle(x+50*u,y+204,d*25,col,col)
    line(x+50*u,y+155.15,x+50*u,y+176,col,d*27.8)
    txt(x+50*u,y+146,key,4.32,col,'B','C')
    j=421-i*22;rect(540,j-1.6,11,5.7,col,None)
    for a,s in [(557,key),(582,title),(658,f'{d*1000:.0f}'),(711,f'{u:+.3f}'),(764,f'{d*556:.1f}')]:
        txt(a,j,s,4.71,ink,'B' if a==557 else 'R')
dim(62,462,76,'8.000');dim(y,y+336,493,'6.720',vertical=True)
for a,s in [(540,'記号'),(582,'用途'),(658,'幹管径 mm'),(711,'偏心 m'),(764,'枝管径 mm')]:txt(a,447,s,4.2,grey,'B')
line(537,439,808,439)
for i,(a,s) in enumerate([('01','縦幹線　床上 +3.520　　横断ヘッダー +4.080'),('02','交差部立上り 0.560　　全 15 交点'),('03','分岐部下がり 0.417　　各室貫通部 +3.103'),('04','支持横材 2.397 × 0.094　　吊材中心間 2.214'),('05','5 系統の芯間 0.450　　両外端の芯間 1.800'),('06','照明ライン　中央通路肩部 +3.004')]):
    tag(540,286-i*24,a,s)
txt(541,105,'配管径はゲーム形状の外径。流量・圧力・耐力の設計値ではありません。',4.1,grey)
done()
sheet('M-02','配管・電力・通信　　幹線経路','1 : 1,000','各系統を色分けし、幹線を廊下中心に重ねて表示。配管の間隔は判読のため拡大。枝管の位置は各室出入口による。')
rect(45,118,750,350,'#fafcfc')
for r in ROOMS:
    a,b,d,e=r.box
    rect(45+b,293+a,e-b,d-a,tint,faint,.28)
    line(45+r.z,293+RUNS[r.rail][0],45+r.z,293+r.entrance,ink,.46)
    circle(45+r.z,293+r.entrance,1,ink,ink)
for j,(key,title,d,u,h,col) in enumerate(NETWORK):
    for i,(x,w) in enumerate(RUNS):
        line(45+(0 if i==2 else 11),293+x+u*4,45+[739,733.2,750][i],293+x+u*4,col,.73)
    for z in LINKS:line(45+z+u*4,118,45+z+u*4,468,col,.75)
    rect(48+149*j,76,14,4,col,None);txt(68+149*j,75,key+'　'+title,5,ink,'B')
for z in LINKS:txt(45+z,480,'Z '+str(z),4.41,ink,'B','C')
dim(45,795,501,'750.00');dim(118,468,809,'350.00',vertical=True);done()
for j,zone in enumerate('ABCD'):
    bank=['NA','B','C','DS'][j]
    rows=sorted((r for r in ROOMS if r.ident[0] in bank),key=lambda r:r.ident)
    zone='・'.join(bank)
    sheet(f'S-0{j+1}',zone+' 区　　室別寸法表','SCHEDULE',f'入口位置は扉芯。間口は通路に沿う方向、奥行は通路に直交する方向。面積は区画外形の積。　　{len(rows)} 室')
    xx=[36,87,207,312,368,416,473,530,587,640,697,765]
    rect(25,481,790,23,ink,None)
    for x,t in zip(xx,['番号','室名','用途','通路','方位','入口 X','入口 Z','間口','奥行','CH','面積 ㎡','床 EL']):
        txt(x,489,t,4.51,'#ffffff','B')
    for i,r in enumerate(rows):
        y=481-20*(i+1)
        if i%2==0:rect(25,y,790,20,tint,None)
        fields=[r.ident,r.title,TYPES[r.kind][0],['西','中央','搬送'][r.rail],'東' if r.side>0 else '西',f'{r.entrance:+.1f}',r.z,r.width,r.depth,r.height,f'{r.width*r.depth:,}',-52.8 if r.tall else -42]
        for n,(x,t) in enumerate(zip(xx,fields)):txt(x,y+7,t,4.62,ink if n else accent,'B' if n<=1 else 'R')
        line(25,y,815,y,faint,.19)
    txt(36,59,'区画面積合計',4.78,ink,'B');txt(122,59,f'{sum(r.width*r.depth for r in rows):,} ㎡',5.1,accent,'B')
    done()
c.save()
# CAD has X east, Y north, Z elevation, with no page scaling.
dxf=ezdxf.new('R2010',setup=True);dxf.units=6
m=dxf.modelspace()
for name,col in [('SITE',8),('SPACE',7),('ID',3),('BAY',1),('WALK',5),('EV',6),('CUT',4),('LIGHT',2)]:
    dxf.layers.add(name,color=col)
def pt(x,z,y=0):return x+BASE[0],-(z+BASE[2]),y+BASE[1]
def path3(points,layer,closed=False):
    m.add_polyline3d([pt(*a) for a in points],close=closed,dxfattribs={'layer':layer})
def box3(x,z,u,w,layer,h=0):
    path3([(x,z,h),(x,w,h),(u,w,h),(u,z,h)],layer,True)
box3(-175,0,175,750,'SITE')
for i,(x,w) in enumerate(RUNS):box3(x-w/2,11 if i<2 else 0,x+w/2,[739,735.6,750][i],'WALK')
for a in LINKS:box3(-175,a-4,175,a+4,'WALK')
for y in [0,55]:box3(-2,735.8,2,740.2,'EV',y)
for s in [-1,1]:
    for t in [-1,1]:path3([(s*2.294,738+t*1.661,-1.89),(s*2.294,738+t*1.661,58.892)],'EV')
for r in ROOMS:
    a,b,u,v=r.box
    box3(a,b,u,v,'SPACE')
    px,pz=r.center
    path3([(r.entrance,r.z-1.5),(r.entrance,r.z+1.5)],'CUT')
    m.add_text(r.ident,height=2.0,dxfattribs={'layer':'ID'}).set_placement(pt(px-2.9,pz+1))
    if r.tall:
        for level in (0,-10.8):box3(a+7,b+12,u-7,v-12,'BAY',level)
        for s in (-1,1):
            t=12 if s<0 else 44
            for j in range(3):
                for i in range(24):
                    l=s*(56-9.6*j-.31*(i+.5))
                    x=r.entrance+t*r.side;z=r.z-l*r.side
                    path3([(x+k*2,z,-3.6*j-.15*(i+1)) for k in (-1,1)],'BAY')
for n,(code,_,diameter,offset,y,col) in enumerate(NETWORK):
    layer='MEP-'+code;dxf.layers.add(layer,color=n+1)
    for i,(x,_) in enumerate(RUNS):
        path3([(x+offset,11 if i!=2 else 0,y),(x+offset,[739,733.2,750][i],y)],layer)
        for z in LINKS:path3([(x+offset,z+offset,y),(x+offset,z+offset,y+.56)],layer)
    for z in LINKS:path3([(-175,z+offset,y+.56),(175,z+offset,y+.56)],layer)
    for r in ROOMS:
        x=RUNS[r.rail][0]+offset;z=r.z-offset*r.side
        path3([(x,z,y),(x,z,3.103),(r.entrance+.354*r.side,z,3.103)],layer)
    h=4.623-.678*offset;z=738-3.844+offset*.86
    path3([(offset,733.2,y),(offset,z,y),(offset,z,h),(-2.54,z,h),(-2.54,738+offset,h),(-2.54,738+offset,58.454),(-4.79,738+offset,58.454),(-4.79,738+offset,56.249)],layer)
for s in (-1,1):path3([(3.174*s,11,3.004),(3.174*s,733,3.004)],'LIGHT')
dxf.set_modelspace_vport(820,center=(16,-777))
dxf.saveas(DEST/'Research-Station.dxf')
print(path)
