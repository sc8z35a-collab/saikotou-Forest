#pragma once
#include "modern.hpp"

namespace isle::yard {
struct Estate:Villa {
    using Villa::Villa;
    static constexpr float GF=.9f,UF=4.65f,CL=4.1f,UC=7.65f,PV=8.204f;
    static constexpr vec3 basalt{.225f,.238f,.238f},whitish{1.049f,1.034f,1.013f};
    static constexpr int pale=finish(1,0),concrete=finish(1,2),limestone=finish(5,1);
    void foundation();
    void terraces();
    void shutters();
    void circulation();
    void envelope();
    void partitions();
    void roof();
    void garden();
    void exterior();
    void lowerWest();
    void lowerEast();
    void suites();
    void upstairs();
    void sauna(vec3 p);
    void floorLamp(vec3 p);
    void loungers(float x,float z,float tilt);
    void planter(float x,float z,float w,float d,float s,int count);
    void sofa(vec3 p,float a,float w,vec3 c);
    void closet(vec3 p,float a,float w,float h,int finishId=finish(0,2));
    void bathTub(vec3 p,float w,float d,bool jets);
    void gasFire(vec3 p,float a,float w,float height);
    void kitchen(vec3 p,float a,float length,vec3 color,bool hob=true,bool upper=false);
    void stair(float left,float right,float back,float front,float y0,float y1);
    void baffle(float l,float r,float z,float y,float h,float depth=.16f);
    void fin(float x,float z0,float z1,float y,float h,float depth=.16f);
    void leaf(float x,float z,float w,float h,float base,bool cross=false,int mat=finish(0,7));
    void gapZ(float z,float left,float right,float a,float b,float y,float h,int mat=pale);
    void gapX(float x,float front,float back,float a,float b,float y,float h,int mat=pale);
    void glazing(vec2 a,vec2 b,float y,float top,float pitch=1.39f);
    void lights(float l,float r,float a,float b,float ceiling,int nx,int nz);
    void sill(vec2 a,vec2 b,float y,float h=1.1f);
};
} // namespace isle::yard
