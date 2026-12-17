#pragma once
#include "world.hpp"

// All dimensions are metres. The same origin is used for visible surfaces,
// colliders, footsteps, windows, stairs, bunks and the light volume.
namespace isle::yard {
enum Finish {
    Gel=0, Clear=1, Chrome=2, Titanium=3, Satin=4, Oak=5, Teak=6,
    Leather=7, Carbon=8, Linen=9, Warm=10, Cool=11, Marker=12,
    Screen=13, Dial=14, Pool=15, Carpet=16, Hull=17, Vent=18, StoneTop=19,
    Mirror=20, Rubber=21, Copper=22, Tile=23, Slats=24, Flight=25
};
inline constexpr vec3 X(1,0,0),Z(0,0,1);
inline constexpr float signs[]={-1.f,1.f};
inline constexpr vec3 porcelain(.926f,.938f,.931f),cream(.966f,.901f,.763f),
    silk(.797f,.798f,.761f),steel(.615f,.662f,.689f),chrome(.861f,.894f,.914f),
    ink(.061f,.071f,.087f),seal(.022f,.026f,.034f),storm(.159f,.185f,.228f),
    blue(.05f,.121f,.198f),bronze(.786f,.596f,.343f),walnut(.512f,.299f,.174f),
    ash(.776f,.568f,.36f),jade(.136f,.54f,.544f),amber(1.44f,.976f,.522f),
    ice(.474f,1.132f,1.473f),lamp(1.285f,1.328f,1.353f);
struct Yard {
    FittedSpace& ship;
    const vec3 origin;
    Batch *out;
    explicit Yard(FittedSpace& site):ship(site),origin(lift(site.site.center,site.base)),out(&site.geo.solid){}
    void interior(bool cabin){out=cabin?&ship.cabin:&ship.geo.solid;}
    void barrier(vec3 p,vec3 size,bool camera=true){ship.wall(origin+p,size,camera);}
    void shelter(float l,float r,float a,float b,float lower,float upper){
        ship.roof.push_back({origin+vec3(l,lower,a),origin+vec3(r,upper,b)});
    }
    void box(vec3 p,vec3 size,int mat,vec3 tone,bool solid=false,float scale=1.f){
        out->box(origin+p,size,mat,tone,scale,0,{fract(.136f*p.x),fract(.171f*p.z)});
        if(solid)barrier(p,size);
    }
    void floor(float l,float r,float a,float b,float y,float thickness,int mat,vec3 tone){
        vec2 center((l+r)*.5f,(a+b)*.5f);
        box(lift(center,y-thickness*.5f),{r-l,thickness,b-a},mat,tone);
        ship.floor(plane(origin)+center,{r-l,b-a},origin.y+y);
    }
    void line(vec3 a,vec3 b,float radius,int mat=Chrome,vec3 tone=chrome,int n=8,bool caps=false){
        out->rod(origin+a,origin+b,radius,radius,mat,tone,n,caps);
    }
    void strip(vec3 a,vec3 b,float height,float depth,int mat,vec3 tone,vec3 ref=up){
        out->beam(origin+a,origin+b,height,depth,mat,tone,1.f,ref);
    }
    void sphere(vec3 c,vec3 size,int mat,vec3 tone,int n=16,int rings=9){
        out->ellipsoid(origin+c,size,mat,tone,n,rings);
    }
    void face(vec3 a,vec3 b,vec3 c,vec3 d,int mat,vec3 tone,vec3 normal=vec3(0),vec2 uv=vec2(1)){
        auto& batch=mat==Clear?ship.glass:*out;
        batch.quad(origin+a,origin+b,origin+c,origin+d,mat,tone,uv,vec2(0),normal);
    }
    void plate(vec3 c,vec3 w,vec3 h,int mat,vec3 tint,vec3 normal=vec3(0)){
        face(c-w*.5f-h*.5f,c+w*.5f-h*.5f,c+w*.5f+h*.5f,c-w*.5f+h*.5f,mat,tint,normal);
    }
    // Rounded rectangular casting with true curved corners, a flat centre,
    // and continuous normals through the arc. Use two arc spans on trim.
    void soft(vec3 p,vec3 size,float radius,int mat,vec3 color,bool solid=false,int steps=1,mat3 rot=mat3(1));
    void ring(vec3 center,vec3 normal,float radius,float tube,int mat,vec3 color,int slices=24,int sides=6);
    void cushion(vec3 p,vec3 size,vec3 color,float radius=.085f);
    void monitor(vec3 c,float w,float h,float tilt,int mat=Screen,vec3 accent=ice);
    void seats(vec3 p,float scale,vec3 color,vec3 accent,bool flight=true);
    void fixture(vec3 p,float w,float d,bool cool=false);
    void berth(vec3 p,float width,float length,vec3 tone,vec3 cover,bool across=false);
    void plant(vec3 p,float size);
    void gangway(float edge,float side,float door,float top,float width,vec3 trim);
    void floats(float halfWidth,float begin,float end,float deck,vec3 trim);
};
void makePier(Vessel& pier);
void makeDragon(Vessel& dragon);
void makeEstate(Vessel& house);
void makeTower(Vessel& house);
void makeHarukas(Vessel& building);
void buildHoist(Vessel& house,int serial);
Batch skyline(const Batch& original,int type);
void makeYacht(Vessel& yacht);
void makeLaunch(Vessel& launch,int kind);
} // namespace isle::yard
