#pragma once
#include "habitat.hpp"
namespace isle::yard {
struct Civil : Fitter {
    int k;
    const CraftSpec& c;
    float w,clear,y,e,h,door,front,back;
    vec3 paint,trim,metal,lining,seat,light;
    int outer=Gel;
    explicit Civil(Vessel& v,int i);
    struct Rib {
        float z,w,base,top,bevel;
        float center=0;
    };
    // Hull stations, width measured from centreline. Small radiator pods
    // use the same tool with independent offsets for the two sides.
    void loft(std::initializer_list<Rib> ribs,int mat,vec3 tone,float fillet=.6f,int div=3,
        bool start=true,bool end=true,bool openTray=false);
    void cut(vec3 p,vec3 u,vec3 v,vec3 n,float width,float height,float corner,
        int mat,vec3 color,float border=.026f,vec3 edge=ink,int count=3);
    void grille(vec3 p,vec3 normal,float width,float height,vec3 rim);
    void lens(vec3 p,vec3 n,float span,float height,bool tail=false);
    void nozzle(vec3 p,float radius,bool pair=false);
    void markings(vec3 p,vec3 dir,float width,float height,bool vent);
    void shell(float bottomCorner,float topCorner,int div,float bow,float tail);
    void keel();
    void nose(int style);
    void doors();
    void skids();
    void nacelles();
    void desert();
    void voyager();
    void stratos();
    void module();
    void aero();
    void nordic();
    void helios();
    void marina();
    void spar(float a,float b,float x,float base,float height,vec3 tone,int material=Enamel);
    void port(vec3 p,float r,float wide,float high,vec3 wood,bool front=false);
    void fairings();
    void fit();
    void console(vec3 p,float breadth,float depth,float height,int screens);
    void pilot(vec3 p,float scale,bool belts=true);
    void locker(vec3 p,vec3 size,vec3 normal,vec3 color,int n=1);
    void ribbed(float a,float b,float pitch);
    void desertInterior();
    void touringInterior();
    void gtInterior();
    void moduleInterior();
    void loungeInterior();
    void nordicInterior();
    void solarInterior();
    void marineInterior();
};
} // namespace isle::yard
