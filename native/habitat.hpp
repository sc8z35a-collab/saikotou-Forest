#pragma once
#include "marine.hpp"
namespace isle::yard {
inline constexpr int Photovoltaic=26,Enamel=27,Plaster=28,Sapele=29,Perforated=30,Concrete=31,Planking=32,Walnut=33;
// Direct architectural finish references. Each sheet is divided into
// nine isolated materials in reading order with its own mip pyramid.
inline constexpr int finish(int sheet,int tile){return 34+9*sheet+tile;}
inline constexpr int PierSign=115,Departures=116,PoolWater=117,Incandescent=118;
inline constexpr vec3 white(1.f);
inline constexpr vec3 pine(.879f,.721f,.511f),graf(.112f,.118f,.126f),latte(.766f,.636f,.482f),
    flax(.819f,.792f,.738f),coal(.043f,.05f,.058f),snow(.97f,.97f,.95f),cognac(.494f,.23f,.123f),
    ceramic(.876f,.862f,.813f),sage(.369f,.524f,.412f),plum(.302f,.149f,.184f),
    glassBlue(.273f,.459f,.541f),solar(.113f,.164f,.253f),clay(.773f,.361f,.178f);
struct Fitter : Yard {
    Vessel& room;
    explicit Fitter(Vessel& v):Yard(v),room(v){}
    void rail(vec2 a,vec2 b,float y0,float y1,float width,bool camera=true){
        room.rails.push_back({a+plane(origin),b-a,origin.y+y0,origin.y+y1,width,camera});
    }
    void panel(vec3 a,vec3 b,float base,float top,float thick,int mat,vec3 color,bool solid=true);
    void window(vec2 start,vec2 end,float lower,float upper,float pitch=1.27f,float trim=.042f,vec3 frame=ink,bool solid=true,bool flip=false,vec3 tint=glassBlue);
    void solarPanel(vec3 at,vec3 w,vec3 d,vec3 n,int nx,int nz);
    void planks(vec3 a,vec3 b,float depth,float width,float gap,vec3 color);
    void stairX(float first,float last,float z,float breadth,float y0,float y1,int count,int mat,vec3 color);
    void stairZ(float first,float last,float x,float breadth,float y0,float y1,int count,int mat,vec3 color);
    // Fit a standard object with a different heading. Preserve every physical
    // wall, sleep point and glass pane when installing a rotated assembly.
    template<class Object> void install(vec3 place,float radians,Object make){
        Vessel temp{};
        Fitter local(temp);
        make(local);
        mat3 rot(lateral(radians),up,-forward(radians));
        vec3 p=origin+place;
        out->append(temp.geo.solid,p,rot);
        out->append(temp.cabin,p,rot);
        room.glass.append(temp.glass,p,rot);
        for(auto q:temp.bunks)room.bunks.push_back(p+rot*q);
        for(auto q:temp.taps)room.taps.push_back(p+rot*q);
        for(auto& w:temp.walls){
            vec3 d=w.hi-w.lo,o=place+rot*((w.lo+w.hi)*.5f);
            if(abs(sin(radians*2.f))<.001f)
                barrier(o,abs(rot[0])*d.x+up*d.y+abs(rot[2])*d.z,w.camera);
            else{
                vec3 v=(d.x>d.z?rot[0]:rot[2])*(abs(d.x-d.z)*.5f);
                rail(plane(o-v),plane(o+v),o.y-.5f*d.y,o.y+.5f*d.y,min(d.x,d.z),w.camera);
            }
        }
    }
    void counter(float width,float depth,float height,vec3 grain,bool hob,bool upper);
    void faucet(vec3 top,float width,float depth);
    void bath(vec3 at,float width,float depth,float h,bool shower,bool toilet=true);
    void chair(vec3 at,float angle,vec3 fabric,bool arms=true);
    void settee(vec3 at,float angle,float width,vec3 fabric,float depth=.78f);
    void dinner(vec3 at,float angle,float width,float length,int places,bool pendant,float ceiling);
    void object(vec3 center,int type,float size=1.f);
    void sconce(vec3 p,vec3 outward,bool cool=false,float span=.247f);
    void handle(vec3 c,vec3 along,vec3 outward,float span=.18f);
    void shade(vec3 p,float height,float radius,bool warm=true);
};
void civilShip(Vessel& ship,int id);
void modernHome(Vessel& house,int id);
} // namespace isle::yard
