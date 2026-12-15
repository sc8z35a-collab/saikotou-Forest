#pragma once
#include "geometry.hpp"

namespace isle {
struct CarSpec {
    float front,rear,track,radius,width,halfLength,halfWidth,topSpeed;
    vec3 eye;
    vec2 hub(int wheel) const {
        return {track*(wheel&1?1.f:-1.f),wheel>=2?rear:front};
    }
};
struct Parking { vec2 center; float yaw; };
constexpr std::array<CarSpec,4> cars{{
    {-1.355f,1.251f,.764f,.337f,.232f,2.235f,.895f,11.3f,{-.366f,1.074f,.145f}},
    {-1.378f,1.348f,.813f,.336f,.254f,2.212f,.962f,12.3f,{-.366f,1.079f,.115f}},
    {-1.455f,1.417f,.828f,.373f,.273f,2.335f,1.007f,13.5f,{-.394f,1.047f,.22f}},
    {-1.423f,1.424f,.879f,.394f,.293f,2.398f,1.084f,14.22f,{-.384f,1.063f,.19f}}
}};
constexpr std::array<Parking,cars.size()> parking{{
    {{20.65f,1207.45f},1.94f},{{221.2f,892.1f},2.27f},
    {{-159.f,1290.f},1.013f},{{228.f,1031.f},-1.092f}
}};
// Car bodies use local +Y up, +X to the right, front towards -Z.
// Only the parked coordinates and heading are serialized.
struct CarPose {
    mat4 model{1};
    vec4 travel{0};
    float steering=0,spin=0,pods=1,kmh=0;
    bool cockpit=false,running=false,lights=false,braking=false,reversing=false;
    vec3 center()const{return vec3(model[3]);}
    vec3 point(vec3 p)const{return vec3(model*vec4(p,1));}
};
struct Automobile { Batch coach,windows,wheel,lamps,driver,helm;
    vec3 pivot{0}; };
Automobile makeCar(int id,bool distant);
CarPose carPose(const Relief& land,int id,Parking location);
}
