#pragma once
#include "habitat.hpp"

namespace isle::yard {
inline constexpr int Gilt=119,Sapphire=120,Opal=121,Emboss=122;
inline constexpr vec3 gold(1.247f,.941f,.489f),lightGold(1.385f,1.13f,.704f),
    antique(.876f,.557f,.204f),rose(.834f,.314f,.207f),violet(.217f,.128f,.519f),
    enamelBlue(.046f,.216f,.654f),smoked(.328f,.13f,.047f),sunwood(.879f,.601f,.309f);
struct Dragon:Fitter {
    using Fitter::Fitter;
    // A continuous elliptical sweep. Parameter w is the path radius in
    // metres, shape.x/y allow each chisel stroke to stand proud of the hull.
    void curl(const vector<vec4>& path,vec3 ref,int mat,vec3 tone,int steps=5,int sides=9,vec2 shape={1,1});
    void jewel(vec3 p,vec3 n,float r,vec3 tone,bool pearl=false);
    void relief(float s,float z,float y,float spin,float width,float height,float roll);
    void carve(float s);
    void hull();
    void furnishings();
    void wheel();
    void tail();
    void neck();
    void head();
    // Closed hull below .84 m with a port gate, sloped bow and swept
    // counter. Above deck the bulwark continues the hull normal.
    static float half(float z);
    static float sill(float z);
    static vec3 side(float s,float y,float z,float raised=0);
};
} // namespace isle::yard
