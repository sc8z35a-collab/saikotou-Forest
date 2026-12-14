#!/usr/bin/env python3
"""Rebuild the metre-spaced island surface and the path / soil fields."""
import zlib
from pathlib import Path
import numpy as np
from scipy import ndimage as ndi
from scipy.interpolate import splprep, splev

OUT=Path(__file__).resolve().parents[1]/'assets'/'world'
OUT.mkdir(parents=True,exist_ok=True)
W,H=1153,2945
X,Z=np.meshgrid(np.arange(W,dtype='f')-576,np.arange(H,dtype='f')-1472)
RNG=np.random.default_rng(702608)
def noise(d):
    shape=(round(H/d)+2,round(W/d)+2)
    return ndi.zoom(RNG.standard_normal(shape).astype('f'),(H/shape[0],W/shape[1]),order=3)
def sat(t):
    return np.clip(t,0,1)
def ss(a,b,x):
    t=sat((x-a)/(b-a))
    return t*t*(3-2*t)
def signed(points):
    # Draw only the boundary and fill it. All coordinates refer to the mean tide.
    a=np.array(points,dtype='f')
    p,_=splprep(a.T,per=1,s=0)
    x,z=splev(np.linspace(0,1,45000),p)
    m=np.zeros((H,W),bool)
    m[np.round(z+1472).astype('i'),np.round(x+576).astype('i')]=1
    m=ndi.binary_fill_holes(ndi.maximum_filter(m,3))
    return (ndi.distance_transform_edt(m)-ndi.distance_transform_edt(~m)).astype('f')
shore=signed([(-168,1395),(-245,1340),(-293,1210),(-264,1083),(-385,961),(-394,895),
              (-322,870),(-311,810),(-402,706),(-493,623),(-469,510),(-437,405),(-353,324),
              (-420,201),(-361,45),(-339,-113),(-426,-262),(-487,-462),(-389,-592),
              (-402,-712),(-310,-844),(-302,-964),(-336,-1066),(-185,-1242),(-142,-1355),
              (8,-1398),(198,-1286),(231,-1150),(356,-1044),(334,-890),(434,-776),(445,-647),
              (384,-584),(406,-477),(482,-393),(389,-215),(402,-117),(495,-23),(460,104),
              (395,166),(437,293),(360,409),(384,550),(269,668),(322,798),(292,900),
              (422,1023),(350,1108),(331,1250),(203,1318),(134,1288),(102,1259),(42,1251),
              (-10,1258),(-82,1301),(-168,1395)])
# A coastal shelf, longer sandy coves and more fragmented, steep promontories.
beach=ss(-1.05,.5,noise(128))+0.0
beach=np.maximum(beach,ss(235.,100.,np.hypot(X-30,Z-1220)))
beach*=1.-.85*ss(-770.,-1180.,Z)
fray=noise(28)*9.0+noise(13)*3.9+noise(5)*1.7+noise(2.1)*.52
shore+=fray*(1.-.82*beach)*ss(105,15,np.abs(shore))
# Re-map the zero contour to the stated end-to-end spans, including headlands.
def bounds(d):
    iz,ix=np.where(d>0)
    return ix.min()-576,ix.max()-576,iz.min()-1472,iz.max()-1472
a,b,c,d=bounds(shore)
shore=ndi.map_coordinates(shore,[1472+c+(Z+1400)*(d-c)/2800,576+a+(X+500)*(b-a)/1000],order=1,mode='nearest')
shore=ndi.gaussian_filter(shore,1.)
shore=np.minimum(shore,np.minimum(500.35-abs(X),1400.35-abs(Z)))
for axis,v in [(0,1400),(0,-1400),(1,500),(1,-500)]:
    line=shore[v+1472] if axis==0 else shore[:,v+576]
    if max(line)<=0:line[line.argmax()]=.18
print('Shoreline',bounds(shore),flush=True)
ridge=np.zeros_like(X)
wx=X+noise(111)*23+noise(40)*6
wz=Z+noise(145)*30+noise(50)*7
for x,z,y,w,l in [(-139,1100,47,140,190),(172,1010,36,132,211),(-118,715,96,180,229),
    (125,484,89,159,240),(-121,219,119,179,170),(144,15,85,139,190),
    (4,-247,129,181,237),(-108,-474,111,189,191),(117,-642,99,163,178),
    (-65,-949,137,162,211),(137,-1091,65,130,208),(50,-1251,46,168,125)]:
    h=y*np.exp(-.6*(((wx-x)/w)**2+((wz-z)/l)**2))
    ridge=np.hypot(ridge,h)
del wx,wz
large=noise(90)
crags=noise(39)
details=noise(15)*1.6+noise(6)*.49+noise(2.3)*.13
rough=ss(.1,1,ridge/136)+.45
ramp=ss(8,350,shore)
inland=(ridge*(1.+.145*large-.075*abs(crags))+rough*(crags*4+details))*ramp
bluff=(1-beach)*ss(0,31,shore)*(18+4*noise(52)+details)
land=np.maximum(0.,shore)
base=land*(.066+.014*ss(-.45,.5,crags))*(1-ss(38,325,land)*.73)
alt=base+np.maximum(0.,inland)+bluff+np.minimum(0.,shore)*(.17+.21*(1-beach))
alt+=np.minimum(1.,abs(shore)*.14)*(details*(.16+.26*(1-beach))+.04*noise(2.))
alt=np.where(shore>0,np.maximum(alt,.012),np.minimum(alt,-.012))
del ridge,rough,large,ramp,land,base,inland,bluff
# Short talus relaxation. Redistribute excess slope along both horizontal axes.
for _ in range(8):
    change=np.zeros_like(alt)
    for axis in [0,1]:
        delta=np.roll(alt,1,axis)-alt
        flux=.17*np.sign(delta)*np.maximum(0,np.abs(delta)-.75)
        change+=flux-np.roll(flux,-1,axis)
    alt+=change*ss(6.,47.,shore)
# Buildings use the same terrain coordinates as native/sites.hpp.
sites=[(14,1195,17,15), (226,876,23,20),(-261,586,17,15),
       (-227,-309,22,20),(225,-775,17,15), (30,-1208,17,15)]
cleared=np.zeros_like(alt)
for i,(x,z,sx,sz) in enumerate(sites):
    D=np.maximum(abs(X-x)-sx,abs(Z-z)-sz)
    flat=ss(28,0,D)
    alt+=(alt[1472+z,576+x]-alt)*flat
    cleared=np.maximum(cleared,ss(3,-4,D))
    print('Site',i,x,z,round(float(alt[1472+z,576+x]),2))
# Spring basins with gently sloping banks and independently level water surfaces.
springs=[(66,1168),(211,946),(-264,649),(-184,344),(254,119),(-182,-249),(190,-688),(-147,-885),(-11,-1184)]
springlevels=[]
for x,z in springs:
    D=np.hypot((X-x)*.72,Z-z)+details*.27
    level=float(alt[z+1472,x+576])-.1
    alt+=(level-.84+1.31*ss(0.,6.7,D)-alt)*ss(19.,5.0,D)
    springlevels.append(level)
    cleared=np.maximum(cleared,ss(8,4,D))
# Lost paths contain no signs or markers. They are part of the soil, not a HUD.
pathmask=np.ones_like(X,dtype=bool)
for trail in [
 [(26,1240),(21,1226),(14,1212),(14,1200)],
 [(14,1208),(37,1205),(56,1186),(73,1172),(145,1084),(179,1050),(190,985),(225,920),(226,880)],
 [(6,1207),(-49,1180),(-124,1141),(-176,1049),(-196,944),(-248,785),(-254,634),(-261,587)],
 [(-259,578),(-277,467),(-220,390),(-201,233),(-151,140),(-96,-35),(-159,-177),(-189,-239),(-227,-309)],
 [(-224,-320),(-135,-458),(-137,-588),(-83,-712),(-133,-912),(-59,-1102),(30,-1208)],
 [(226,878),(172,788),(131,658),(198,542),(261,400),(248,271),(268,118),(269,3),(292,-146),
  (221,-309),(252,-522),(209,-652),(225,-777),(170,-935),(42,-1132),(30,-1208)],
 [(-241,582),(-114,598),(52,621),(120,651)], [(-221,-301),(-90,-321),(6,-260),(130,-263),(242,-332)]]:
    p,_=splprep(np.array(trail).T,s=1)
    x,z=splev(np.linspace(0,1,5000),p)
    pathmask[np.round(z+1472).astype('i'),np.round(x+576).astype('i')]=0
paths=ndi.distance_transform_edt(pathmask).astype('f')
paths=ss(2.8,.5,paths+details*.19)*(.88+.12*ss(.7,-.6,crags))
paths=np.maximum(paths,cleared*.64)
alt-=paths*.065
canopy=ss(1.65,4.0,alt+details*.14)*ss(1.3,.35,np.hypot(*np.gradient(alt)))*(1-cleared)*(1-ss(.12,.78,paths))
canopy*=.49+.51*ss(-1.2,.16,noise(25)+noise(8)*.31)
# A light well between the surf and the first hut.
canopy*=1.-.90*ss(11,3,abs(X-19))*ss(1200,1211,Z)
quick=ndi.gaussian_filter(alt,5)
occ=np.maximum(quick-alt,0)*.16+np.maximum(ndi.gaussian_filter(alt,22)-alt,0)*.031
ao=np.clip(1-occ,.38,1.)
print('Island range',float(alt.min()),float(alt.max()),'metres, area',int(np.count_nonzero(alt>0)),'m2')
print('South cove',[(x,int(np.where(alt[:,x+576]>0)[0][-1])-1472) for x in [-70,-10,14,25,34,49,100]])
packed=np.clip(np.rint((alt+64.)*200),0,65535).astype('<u2')
soil=np.stack([beach,paths,canopy,ao],axis=-1)
soil=(np.clip(soil[::2,::2],0,1)*255+.5).astype('u1')
payload=packed.tobytes()+soil.tobytes()+np.array(springlevels,dtype='<f4').tobytes()
(OUT/'relief.bin').write_bytes(zlib.compress(payload,9))
