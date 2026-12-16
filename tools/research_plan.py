#!/usr/bin/env python3
"""Reference coordinates for the rendered station and its metric drawings.

Right handed island, Z south, X east. In the plan, N00 is the north limit,
X=0 the axis of the main gallery. Dimensions are in metres, frame dimensions
include their walls. The plan is fictional, for a game.
"""
from dataclasses import dataclass
from pathlib import Path
import csv, sys

ROOT = Path(__file__).resolve().parents[1]
DEST = ROOT/'docs/plans'
RUNS = [(-118,8), (0,8), (118,12)]
LINKS = [55,215,375,535,695]
BASE = (16,-42,402)
LIFT = (0,738)
HEIGHT = 55
PIT = 10.8
WIDTH, LENGTH = 350,750
# major, style and inside height. Modules have a 4 m or larger central aisle.
TYPES = {
    'Control':('運用管制',24,5.4),'Radar':('通信計測',20,5.4),
    'Capsule':('帰還カプセル',28,7.6),'Garden':('環境試験',24,5.4),
    'Hull':('構体試験',28,7.6),'Quarters':('宿泊',18,3.7),
    'Commons':('生活',18,3.7),'Computing':('演算',20,5.4),
    'Workshop':('精密工作',24,5.4),'Logistics':('物流',28,7.6),
    'Water':('給排水',24,5.4),'Grid':('受配電',24,5.4),
    'Care':('診療',20,3.7),'Clean':('クリーン実験',20,3.7),
    'Optics':('光学',20,5.4),'Gas':('ガス供給',24,5.4),
    'Assembly':('機体組立',56,13.2),'Orbital':('軌道機組立',56,13.2)
}
@dataclass(frozen=True)
class Room:
    ident: str
    title: str
    kind: str
    rail: int
    side: int
    z: int
    @property
    def tall(self): return self.kind in ('Assembly','Orbital')
    @property
    def width(self): return 136 if self.tall else 24
    @property
    def entrance(self):
        x,w=RUNS[self.rail]
        return x + self.side*w//2
    @property
    def depth(self):return TYPES[self.kind][1]
    @property
    def height(self):return TYPES[self.kind][2]
    @property
    def box(self):
        a=self.entrance
        b=a+self.side*self.depth
        return min(a,b),self.z-self.width/2,max(a,b),self.z+self.width/2
    @property
    def center(self):
        return self.entrance+self.side*self.depth/2,self.z

ROOMS=[]
def bank(prefix,track,side,z,items):
    for off,kind,title in items:
        num=sum(r.ident.startswith(prefix) for r in ROOMS)+1
        ROOMS.append(Room(f'{prefix}{num:02}',title,kind,track,side,z+off))

bank('N',1,-1,31,[(0,'Grid','北受電室')])
bank('N',1, 1,31,[(0,'Water','北循環水室')])
bank('S',1,-1,719,[(0,'Care','南医務室')])
bank('S',1, 1,719,[(0,'Control','中央運用室')])
# Six banks in each of the four sectors. The two large bays open directly
# onto the centre gallery. A separate door is provided for every other room.
SCHEDULE = [
    [
        'Optics:望遠鏡調整 / Radar:深宇宙通信 / Computing:信号処理 / Control:軌道解析',
        'Orbital:軌道機組立坑',
        'Gas:北ガス管理 / Water:水再生 / Grid:蓄電変換',
        'Workshop:鏡面加工 / Clean:光学洗浄',
        'Logistics:治具庫 / Workshop:電装整備',
        'Hull:外板疲労試験 / Capsule:結合モジュール / Logistics:北資材庫',
    ],[
        'Garden:水耕栽培 / Garden:閉鎖水槽 / Clean:試料検査 / Care:検診室',
        'Capsule:耐環境試験 / Radar:通信統合 / Optics:分光計測 / Computing:画像解析',
        'Quarters:北宿舎 / Commons:食堂 / Quarters:当直宿舎',
        'Clean:前処理 / Garden:発芽試験',
        'Water:冷却水循環 / Gas:希ガス保管',
        'Logistics:保冷庫 / Workshop:センサー調整 / Grid:東配電室',
    ],[
        'Control:試験監理 / Radar:追跡アンテナ / Hull:取付構造試験 / Workshop:複合材成形',
        'Computing:姿勢計算 / Capsule:操縦区画試験 / Hull:外殻曲げ試験 / Optics:光通信',
        'Care:救護区画 / Quarters:西宿舎 / Commons:休養室',
        'Grid:予備電源 / Computing:記録保管',
        'Gas:供給監視 / Water:純水製造',
        'Workshop:機械整備 / Logistics:輸送容器庫 / Hull:振動計測',
    ],[
        'Assembly:有人機組立坑',
        'Optics:航法光学 / Garden:船内菜園 / Capsule:帰還カプセル / Radar:無線試験',
        'Quarters:南宿舎 / Commons:談話室 / Quarters:調査員宿舎',
        'Clean:清浄検査 / Care:滞在観察',
        'Grid:南電力変換 / Water:給水ポンプ',
        'Logistics:可搬機材庫 / Gas:南ガス管理 / Workshop:台車整備',
    ]
]
for zone,start,group in zip('ABCD',LINKS,SCHEDULE):
    for (rail,side),names in zip(((1,-1),(1,1),(0,-1),(0,1),(2,-1),(2,1)),group):
        specs=[s.split(':') for s in names.split(' / ')]
        offsets={1:[80],2:[40,112],3:[24,80,136],4:[24,64,96,136]}[len(specs)]
        bank(zone,rail,side,start,[(n,k,t) for n,(k,t) in zip(offsets,specs)])
ROOMS.sort(key=lambda r:(r.z,r.entrance))
# Trunks are centred on the corridor axes. Their plan offsets are perpendicular
# to the corridor. Turnouts are grouped above each door lintel.
NETWORK=[
    ('CW','給水',.16,-.90,3.52,'#177bb6'),
    ('RW','還水',.20,-.45,3.52,'#15978a'),
    ('IG','不活性ガス',.10,0,3.52,'#c98917'),
    ('PW','電力管',.14,.45,3.52,'#cf572e'),
    ('FO','光ファイバー',.08,.9,3.52,'#9655bb')
]
def validate():
    assert len(ROOMS)==70 and len(set(r.ident for r in ROOMS))==70
    for i,r in enumerate(ROOMS):
        x0,z0,x1,z1=r.box
        assert -175<=x0<x1<=175 and 0<=z0<z1<=750
        assert not any(z0<a+4 and z1>a-4 for a in LINKS),r
        assert not any(x0<a+w/2 and x1>a-w/2 for a,w in RUNS),r
        for q in ROOMS[:i]:
            xx,zz,xe,ze=q.box
            assert xx>=x1 or xe<=x0 or zz>=z1 or ze<=z0,(r,q)
    assert sum(r.tall for r in ROOMS)==2
    assert set(r.kind for r in ROOMS)==set(TYPES)
    assert all(350>r.width>0 for r in ROOMS)

def emit():
    validate()
    header=['// Generated by tools/research_plan.py. Metric coordinates.','#pragma once',
        '#include "core.hpp"','namespace isle::lab {',
        'inline constexpr vec3 datum('+','.join(map(str,BASE))+');',
        'inline constexpr vec2 elevator('+','.join(map(str,LIFT))+');',
        'inline constexpr vec2 reach(350,750);',
        'inline constexpr float travel=55.f,drop=10.8f;',
        'inline constexpr vec3 lobby=datum+vec3(elevator.x,travel,elevator.y);',
        'inline constexpr vec2 well(lobby.x,lobby.z);',
        'struct Corridor {float x,width;};',
        'inline constexpr Corridor runs[]={{-118,8},{0,8},{118,12}};',
        'inline constexpr float links[]={55,215,375,535,695};',
        'enum Type : int {'+', '.join(TYPES)+', Types};',
        'struct Spec {float depth,height;};','inline constexpr Spec fit[]={']
    for t,(description,d,h) in TYPES.items():
        header.append('    {%d,%.1ff}, // %s'%(d,h,t))
    header+=['};','struct Room { const char *id; Type kind; int rail, side, z;',
        '    bool bay()const{return kind==Assembly||kind==Orbital;}',
        '    float breadth()const{return bay()?136.f:24.f;}',
        '    float x()const{return runs[rail].x+side*runs[rail].width*.5f;}',
        '    vec3 station()const{return datum+vec3(x(),0,z);}',
        '    float yaw()const{return -side*pi*.5f;}','};','inline constexpr Room rooms[]={']
    for r in ROOMS:
        header.append('    {"%s",%s,%d,%d,%d},'%(r.ident,r.kind,r.rail,r.side,r.z))
    header+=['};','struct Service {float radius,offset,y; vec3 color;};','inline constexpr Service lines[]={']
    for code,title,d,u,y,hexcode in NETWORK:
        rgb=','.join('%.3ff'%(int(hexcode[i:i+2],16)/255) for i in (1,3,5))
        header.append('    {%.3ff,%.2ff,%.2ff,{%s}}, // %s'%(d/2,u,y,rgb,code))
    header+=['};','} // namespace isle::lab','']
    (ROOT/'native/research_plan.hpp').write_text('\n'.join(header))
    DEST.mkdir(exist_ok=True,parents=True)
    with open(DEST/'rooms.csv','w',encoding='utf-8-sig',newline='') as out:
        writer=csv.writer(out,lineterminator='\n')
        writer.writerow(['室番号','室名','型','面する通路','向き','入口X_m','入口Z_m','間口_m','奥行_m','天井_m','区画面積_m2','下部床EL_m'])
        for r in ROOMS:
            writer.writerow([r.ident,r.title,r.kind,['西','中央','搬送'][r.rail], '東' if r.side>0 else '西',
                r.entrance,r.z,r.width,r.depth,r.height,r.width*r.depth,BASE[1]-(PIT if r.tall else 0)])
    print(f'{len(ROOMS)} rooms, {sum(r.width*r.depth for r in ROOMS):,} square metres of rooms')
if __name__=='__main__':emit()
