#pragma once
#include "geometry.hpp"

namespace isle {
enum Form : int {
    Crown, Canopy, Banyan, Fir, Spruce, Coconut,
    Rock, Outcrop, Shale, Log, Thorn, Young, Fan, Rush, Weed, Tuft, Dry, Branch, LeafFall,
    Nut, Berries, Kindling, Flint, Fungus, Flask, Ration, WovenBed, Ferry, FireRing, Shellfish, PalmBundle,
    FormCount
};
inline constexpr int treeCount=6;
inline constexpr int regularCount=Branch;
inline constexpr int cellSize=32, cellsX=36,cellsZ=92;
inline constexpr float jumpStep=.39f;
// This curve is also used by the swept trunk test. Local y runs from the
// root collar to the crown. The top bends back toward the vertical.
inline constexpr float palmHeight=10.45f;
inline vec2 palmLean(float t){
    return {t*(2.93f-1.06f*t),.31f*sin(t*4.18f)};
}
struct Prop {
    Instance model;
    float radius;
    Form type;
    int id; // only harvestable items have a non-negative id
    vec3 pos()const{return vec3(model.origin);}
};
struct Cell {
    vector<Prop> props;
    vec3 center{0};
    float radius=0,low=1e6f,high=-1e6f;
};
struct Rect {
    vec3 lo,hi;
    bool camera=true;
    bool contains(vec2 p,float r=0)const{return p.x>=lo.x-r&&p.x<=hi.x+r&&p.y>=lo.z-r&&p.y<=hi.z+r;}
    bool intersects(vec2 p,float y,float h,float r)const{
        return y<hi.y-.004f && y+h>lo.y+.004f&&contains(p,r);
    }
};
struct Deck {
    vec2 center,size;
    float a=0,b=0;
    // Surface at the negative and positive z ends of this rectangle.
    float y(vec2 p)const{return mix(a,b,sat(.5f+(p.y-center.y)/size.y));}
    bool contains(vec2 p,float r=0)const{
        vec2 d=abs(p-center)-size*.5f;
        return d.x<=r&&d.y<=r;
    }
};
struct Building {
    Site site;
    float base=0;
    vector<Rect> walls;
    vector<Deck> floors;
    vector<Rect> roof;
    Model geo;
    void wall(vec3 center,vec3 size,bool cam=true){walls.push_back({center-size*.5f,center+size*.5f,cam});}
    void floor(vec2 center,vec2 size,float y){floors.push_back({center,size,y,y});}
    void stair(vec2 center,vec2 size,float back,float front){floors.push_back({center,size,back,front});}
    bool near(vec2 p)const{vec2 d=abs(site.center-p);return d.x<24&&d.y<24;}
    bool inside(vec3 p)const{
        for(const Rect& r:roof)if(r.intersects(plane(p),p.y,.2f,0))return true;
        return false;
    }
};
struct Item {
    vec3 pos;
    Form type;
    float yaw=0,scale=1;
    int id=-1;
};
struct PlantPatch {
    vector<Prop> props;
    int x=0,z=0;
};
struct Island {
    Relief land;
    vector<Cell> cells;
    std::array<Building,sites.size()> houses{};
    vector<Item> items;
    int itemCount=0;
    int initialItems=0;
    vector<uint8_t> occlusion;
    static ivec2 tile(vec2 p){return clamp(ivec2((p+vec2(Relief::cx,Relief::cz))/float(cellSize)),ivec2(0),ivec2(cellsX-1,cellsZ-1));}
    Cell& cell(vec2 p){ivec2 c=tile(p);return cells[c.y*cellsX+c.x];}
    template<class F> void around(vec2 p,float r,F f)const{
        ivec2 a=tile(p-r),b=tile(p+r);
        for(int z=a.y;z<=b.y;z++)for(int x=a.x;x<=b.x;x++)for(const auto& o:cells[z*cellsX+x].props)f(o);
    }
    void plant(Form t,vec3 p,float yaw,vec3 size,float shade,float radius=0,int id=-1){
        auto& c=cell(plane(p));c.low=min(c.low,p.y);c.high=max(c.high,p.y);
        c.props.push_back({Instance(p,yaw,size,shade),radius,t,id});
    }
    void item(Form t,vec3 p,float yaw=0,float scale=1){
        int n=itemCount++;
        items.push_back({p,t,yaw,scale,n});
        plant(t,p,yaw,vec3(scale),1,0,n);
    }
    bool inside(vec3 p)const{
        for(auto& h:houses)if(h.near(plane(p))&&h.inside(p))return true;
        return false;
    }
    float ground(vec2 p,float before,float step=jumpStep)const;
    bool blocked(vec2 p,float bottom,float h,float r,bool cam=false)const;
    vec3 camera(vec3 pivot,vec3 target,float r=.14f)const;
    void build(const Storage& files);
    void grow();
    void construct(Building& house);
    void detail(PlantPatch& patch,int x,int z)const;
    void bakeAO();
};
Model makeNatural(Form type,int lod);
Model makeGoods(Form type,int lod=0);
Model makeShip();
} // namespace isle
