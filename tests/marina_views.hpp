#pragma once
#include "simulation.hpp"
namespace isle::photo {
inline void marina(Simulation& sim,const string& name){
    Frame& f=sim.frame;
    auto take=[&](vec2 origin,vec3 eye,vec3 aim,float angle,float sun=14.5f){
        f.actor=nullptr;f.storm=.021f;f.hour=sun;
        f.view.set(lift(origin)+eye,lift(origin)+aim,angle,sim.aspect);
        for(auto& person:f.people)person.visible=false;
        f.player=f.view.eye;
    };
    if(name=="quay")take(quayCenter,{-4.787f,3.555f,-10.243f},{.172f,2.24f,-19.941f},34.f,14.73f);
    if(name=="quaybench")take(quayCenter,{-1.439f,2.525f,-18.16f},{1.4f,2.278f,-20.26f},60.f,11.42f);
    if(name=="quaydeck")take(quayCenter,{1.998f,2.362f,-29.308f},{-.16f,2.59f,-17.72f},39.f,9.914f);
    if(name=="marina")take(quayCenter,{-11.793f,41.36f,54.142f},{0,1.16f,-7.13f},46.f,15.f);
    if(name=="hatch")take(quayCenter,{7.976f,2.395f,.597f},{1.5f,1.739f,9.73f},38.f);
    if(name=="romance")take(dragonPier,{22.393f,4.538f,19.626f},{0,4.49f,.778f},26.f,9.583f);
    if(name=="dragon")take(dragonPier,{25.341f,4.173f,3.14f},{0,4.42f,-1.676f},30.f,9.943f);
    if(name=="dragonhead")take(dragonPier,{6.424f,8.137f,12.256f},{0,7.27f,7.224f},44.f,9.15f);
    if(name=="dragoncabin")take(dragonPier,{.357f,-.008f,.416f},{-.201f,-.36f,3.046f},67.f);
    if(name=="dragondeck")take(dragonPier,{8.937f,12.7f,-7.166f},{0,1.124f,.61f},48.f,9.3f);
    if(name=="dragonaft")take(dragonPier,{-1.195f,2.453f,2.146f},{.26f,1.217f,-4.967f},58.f,12.119f);
    if(name=="dragonhelm")take(dragonPier,{.186f,2.435f,.694f},{1.18f,2.019f,3.627f},49.f);
    if(name=="dragonflight"){
        f.navigation.center={157.f,1263.f};
        f.navigation.altitude=73.f;f.navigation.yaw=1.293f;
        vec3 at=lift(f.navigation.center,f.navigation.altitude);
        take(f.navigation.center,{1.271f,83.991f,27.932f},{0,76.77f,.516f},34.f,14.61f);
        f.player=at+yawed({1.49f,pontoon,2.817f},f.navigation.yaw);
    }
}
} // namespace isle::photo
