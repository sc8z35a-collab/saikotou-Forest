#pragma once
#include "geometry.hpp"
#include "navigation.hpp"
#include "research_lift.hpp"

namespace isle {
enum Form : int {
    Crown, Canopy, Banyan, Fir, Spruce, Coconut,
    Rock, Outcrop, Shale, Log, Thorn, Young, Fan, Rush, Weed, Tuft, Dry, Branch, LeafFall,
    Nut, Berries, Kindling, Flint, Fungus, Flask, Ration, WovenBed, Ferry, FireRing, Shellfish, PalmBundle,
    BrackenFan, WoodCone, Acorns, DriftRoot,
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
    bool across=false;
    // Longitudinal stairs or transverse side-entry ramps.
    float y(vec2 p)const{return mix(a,b,sat(.5f+(across?(p.x-center.x)/size.x:(p.y-center.y)/size.y)));}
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
    vec2 extent{24};
    bool near(vec2 p)const{vec2 d=abs(site.center-p);return d.x<extent.x&&d.y<extent.y;}
    bool inside(vec3 p)const{
        for(const Rect& r:roof)if(r.intersects(plane(p),p.y,.2f,0))return true;
        return false;
    }
};
struct FittedSpace : Building {
    Batch cabin,glass;
    vector<vec3> bunks;
};
struct Vessel : FittedSpace {
    struct Rail {
        vec2 start,edge;
        float y0,y1,width;
        bool camera;
        bool blocks(vec2 p,float y,float height,float radius)const{
            if(y>=y1-.004f||y+height<=y0+.004f)return false;
            vec2 q=p-start;
            q-=edge*sat(dot(q,edge)/max(dot(edge,edge),1e-8f));
            return dot(q,q)<square(width*.5f+radius);
        }
    };
    Batch gates;
    struct Cabin {
        int serial;
        Batch car,leaves[2];
    };
    vector<Cabin> cabins;
    struct Storey {
        float level;
        Batch interior,glass;
    };
    vector<Storey> storeys;
    // A fitted model is retained once, then drawn at full scale at the
    // physical centre of each installation. Collision is never streamed out.
    struct Piece {
        Batch mesh,glass;
        vector<Instance> poses;
        float bounds=0;
        bool outdoor=false;
    };
    vector<Piece> pieces;
    vector<Rail> rails;
    vector<vec3> taps;
    // A local spatial index keeps collision work proportional to what
    // surrounds the feet, independently of the building's storey count.
    struct CellList {vector<int> surfaces,walls,rails;};
    vector<CellList> sectors;
    void indexGeometry();
    const CellList* chunk(vec2 p,float y)const;
    float support(vec2 p,float top,float best)const;
    bool obstacle(vec2 p,float bottom,float height,float radius,bool cam)const;
    vec3 center()const{
        vec3 p=lift(site.center,base);
        if(site.variant==quayId)return p+vec3(-4,1.1f,-16.5f);
        if(site.variant==dragonId)return p+up*3.18f;
        if(site.variant==estateId)return lift(estateCenter,base+4.6f);
        if(site.variant==towerId)return lift(towerCenter,base+35.f);
        if(site.variant==arcId)return lift(harukas::centre,base+136.f);
        if(site.variant==0)return p+vec3(0,5.4f,6.3f);
        if(site.variant<firstCivil)return p+up*1.62f;
        return lift(precincts[site.variant-firstCivil],base+(site.villa?3.5f:1.62f));
    }
    float radius()const{
        if(site.variant==quayId)return 66.f;
        if(site.variant==dragonId)return 15.6f;
        if(site.variant==estateId)return 27.5f;
        if(site.variant==towerId)return 47.f;
        if(site.variant==arcId)return 184.f;
        return site.variant==0?40.6f:site.variant==14?16.f:site.villa?10.76f:8.5f;}
    bool underRing(vec3 p)const{
        vec2 q=plane(p)-site.center;
        if(p.y<base-.1f||p.y>base+7.69f)return false;
        if(p.y<base+3.91f){
            vec2 r=(q-vec2(.6f,-.3f))/vec2(6.1f,3.7f);
            return dot(r,r)<1.f;
        }
        vec2 e=(q-vec2(2.1f,-.1f))/vec2(9.5f,5.5f);
        vec2 hole=(q+vec2(.2f,.2f))/vec2(3.9f,2.15f);
        return dot(e,e)<1&&dot(hole,hole)>1;
    }
    bool inside(vec3 p)const{return site.variant==14?underRing(p):Building::inside(p);}
    // Baked diffuse sky, warm and cool light per air sample.
    struct Grid {
        ivec3 size;
        float step;
        vec3 origin;
        int count()const{return size.x*size.y*size.z;}
        vec3 meters()const{return vec3(size)*step;}
    };
    Grid grid()const{
        vec3 p=lift(site.center,base);
        if(site.variant==quayId)return {{112,12,108},1.f,p-vec3(56,2,54)};
        if(site.variant==dragonId)return {{84,68,176},.16f,p-vec3(6.72f,1.92f,14.08f)};
        if(site.variant==estateId)return {{224,64,124},.212f,center()-vec3(23.744f,6.784f,13.144f)};
        if(site.variant==arcId)return {{104,252,76},1.36f,p-vec3(74.8f,34.f,51.68f)};
        if(site.variant==towerId)return {{92,244,76},.32f,center()-vec3(14.72f,39.04f,12.16f)};
        if(site.variant==14)return {{160,62,104},.1575f,center()-vec3(12.6f,4.18f,8.19f)};
        if(site.variant==13)return {{120,64,84},.134f,center()-vec3(8.04f,4.13f,5.628f)};
        if(site.variant==12)return {{76,68,112},.108f,center()-vec3(3.64f,4.01f,6.048f)};
        if(site.variant>=firstCivil){
            auto& c=civil[site.variant-firstCivil];
            ivec3 n(4*int(ceil((c.beam+2.74f)/.36f)),4*int(ceil((c.height+1.08f)/.36f)),4*int(ceil((c.length+1.62f)/.36f)));
            return {n,.09f,p-vec3(n.x*.045f,.52f,(n.z*.09f-c.length)*.5f)};
        }
        if(site.variant==0)return {{80,80,248},.20f,p-vec3(8.f,2.2f,2.8f)};
        return {{88,56,144},.099f,p-vec3(4.356f,.88f,7.128f)};
    }
    static string lightFile(int id){return "world/cabin"+std::to_string(id)+".bin";}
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
struct Research;
struct Island {
    std::shared_ptr<Research> station;
    Relief land;
    vector<Cell> cells;
    std::array<Building,sites.size()> houses{};
    std::array<Building,2> ruins{};
    std::array<Vessel,fleetSize> fleet{};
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
    bool inside(vec3 p,const Navigation* nav=nullptr)const{
        if(lab::enclosed(plane(p),p.y)||lab::inCanopy(p))return true;
        for(auto& h:houses)if(h.near(plane(p))&&h.inside(p))return true;
        for(auto& v:fleet){
            vec3 local=displacement(nav,v.site.variant).local(p);
            if(v.near(plane(local))&&v.inside(local))return true;
        }
        return false;
    }
    float ground(vec2 p,float before,float step=jumpStep,const lab::LiftState* lift=nullptr,const Navigation* nav=nullptr)const;
    bool blocked(vec2 p,float bottom,float h,float r,bool cam=false,const lab::LiftState* lift=nullptr,const Navigation* nav=nullptr)const;
    vec3 camera(vec3 pivot,vec3 target,float r=.14f,const lab::LiftState* lift=nullptr,const Navigation* nav=nullptr)const;
    void build(const Storage& files);
    void grow();
    void coastline();
    void buildRuins();
    void prepareBerths();
    void buildResearch();
    void buildFleet();
    void buildAnnexes();
    void preparePrecincts();
    float surfaceWater(vec2 p)const{
        if(harukas::foundation(p))return -200.f;
        return inPool(p)?fleet[estateId].base+.867f:land.water(p);
    }
    float lowHeadroom(vec2 p,float y)const;
    void understory();
    void gradeTrack();
    void grade(const vector<vec2>& path,float bayHeight=0);
    void construct(Building& house);
    void detail(PlantPatch& patch,int x,int z)const;
    void bakeAO();
};
vector<vec2> forestTrack();
vector<vec2> headlandTrack();
vector<vec2> viaductTrack();
vector<vec2> approachRoad(int id);
Model makeNatural(Form type,int lod);
Model makeGoods(Form type,int lod=0);
Model makeShip();
Model makeUnderstory(Form type,int lod);
float towerTread(vec2 delta,float before,float step);
bool towerBarrier(vec2 delta,float y,float h,float r,bool camera);
} // namespace isle
