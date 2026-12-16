#pragma once
#include "simulation.hpp"
namespace isle::photo {
inline void homeViews(Simulation& sim,const string& scene){
    Frame& f=sim.frame;
    auto take=[&](int id,vec3 eye,vec3 aim,float fov,float hour=14.6f){
        auto& h=sim.world().fleet[id];
        vec3 origin=lift(h.site.center,h.base);
        f.actor=nullptr;f.player=origin+eye;f.hour=hour;f.storm=.03f;
        f.inside=h.inside(f.player);
        for(auto& pose:f.people)pose.visible=false;
        f.view.set(origin+eye,origin+aim,fov,sim.aspect);
    };
    auto mansion=[&](vec3 eye,vec3 aim,float fov,float h=14.6f){take(estateId,eye,aim,fov,h);};
    if(scene=="estate")mansion({-4.413f,9.34f,45.21f},{18.2f,4.224f,11.436f},32.f,9.26f);
    if(scene=="estatesouth")mansion({10.245f,6.758f,45.29f},{20.13f,4.336f,12.18f},36.8f,13.267f);
    if(scene=="estatepool")mansion({10.781f,1.874f,22.263f},{23.674f,2.658f,14.373f},50.f,10.16f);
    if(scene=="estateabove")mansion({30.718f,34.345f,33.051f},{21.315f,3.121f,11.143f},45.f,16.14f);
    if(scene=="estatetree")mansion({32.385f,2.617f,16.629f},{26.316f,4.742f,11.254f},58.f,13.793f);
    if(scene=="estateplunge")mansion({15.226f,1.156f,20.476f},{25.527f,1.19f,17.17f},45.f,16.16f);
    if(scene=="estatekitchen")mansion({10.617f,2.433f,15.112f},{5.01f,1.992f,12.148f},59.f,13.973f);
    if(scene=="estatesalon")mansion({17.415f,2.463f,15.014f},{22.979f,2.102f,12.647f},52.f,9.03f);
    if(scene=="estatehall")mansion({13.888f,2.518f,14.311f},{13.374f,2.81f,7.541f},65.f);
    if(scene=="estatecinema")mansion({20.522f,2.735f,9.793f},{18.684f,2.13f,7.569f},75.f,19.821f);
    if(scene=="estategym")mansion({37.726f,2.526f,5.904f},{38.823f,2.037f,3.924f},61.f);
    if(scene=="estatesauna")mansion({31.924f,2.36f,3.271f},{31.129f,1.975f,1.84f},72.f,16.675f);
    if(scene=="estatebed")mansion({35.254f,6.243f,11.173f},{38.76f,5.632f,8.913f},57.f,10.4f);
    if(scene=="estateupper")mansion({17.469f,6.123f,10.338f},{23.297f,5.966f,13.527f},52.f,11.23f);
    if(scene=="estatelift")mansion({15.28f,2.236f,9.418f},{15.2f,2.123f,8.449f},68.f);
    if(scene=="estatenight")mansion({8.727f,4.486f,32.37f},{20.309f,3.647f,11.556f},45.f,19.36f);
}
} // namespace isle::photo
