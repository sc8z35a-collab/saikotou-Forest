#pragma once
#include "world.hpp"

namespace isle {
// The footprint, supports, sleeping mat and roof share the same local frame.
struct Shelter {
    vec3 center{0};
    float yaw=0;
    int built=0;
    vec3 at(vec3 p)const{return center+yawed(p,yaw);}
    vec3 local(vec3 p)const{return yawed(p-center,-yaw);}
    vec3 bed()const{return at({-.84f,.265f,-.14f});}
    static float roof(float z){return 2.58f+.16f*z;}
    float deck(vec2 p)const{
        if(!built||abs(p.y-center.z)>4.1f||abs(p.x-center.x)>4.1f)return -1000.f;
        vec3 v=local(lift(p));
        if(abs(v.x)<1.86f&&abs(v.z)<1.70f)return center.y;
        if(abs(v.x)<1.17f&&v.z>=1.62f&&v.z<=3.2f)return center.y-.74f*sat((v.z-1.62f)/1.56f);
        return -1000.f;
    }
    bool covers(vec3 p)const{
        if(!built||abs(p.z-center.z)>3.f||abs(p.x-center.x)>3.f)return false;
        vec3 d=local(p);
        return abs(d.x)<2.03f&&abs(d.z)<1.78f&&d.y>-.57f&&d.y<roof(d.z);
    }
    bool blocks(vec3 p,float h,float r)const{
        if(!built||abs(p.z-center.z)>4.f||abs(p.x-center.x)>4.f)return false;
        vec3 v=local(p);
        if(abs(v.x)>2.31f+r||abs(v.z)>2.12f+r||v.y>3.38f||v.y+h<-.57f)return false;
        bool posts=abs(abs(v.x)-1.94f)<r+.095f&&abs(abs(v.z)-1.61f)<r+.097f;
        bool back=abs(v.x)<2.f+r&&abs(v.z+1.63f)<.13f+r;
        return posts||back||(v.y+h>roof(v.z)-.13f&&v.y<roof(v.z)+.18f);
    }
};
Model makeShelter();
}
