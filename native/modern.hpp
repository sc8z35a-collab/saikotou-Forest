#pragma once
#include "habitat.hpp"
namespace isle::yard {
struct Villa:Fitter {
    explicit Villa(Vessel& v):Fitter(v){}
    void facets();
    void facetsInside();
    void facetedStair();
    void overlook();
    void overlookInside();
    void switchStair();
    void solarium();
    void solariumInside();
    void ribbonStair();
    void stairGuard(vec3 a,vec3 b,int n,vec3 tone=steel);
    void wallX(float x,float a,float b,float y0,float y1,float w=.106f,int mat=Plaster,vec3 tone=ceramic);
    void wallZ(float z,float a,float b,float y0,float y1,float w=.106f,int mat=Plaster,vec3 tone=ceramic);
    void rug(vec3 p,float width,float depth,vec3 tone);
    void screenWall(vec3 center,float yaw,float width,float height);
    void bookshelf(vec3 center,float yaw,float width,float height,int divisions);
    void workstation(vec3 center,float yaw,float width);
    void picture(vec3 center,vec3 n,float width,float height,int id);
    void pavement(vec3 p,vec2 w);
    void threshold(vec3 p,vec3 n,float width,float height);
};
} // namespace isle::yard
