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
    auto block=[&](vec3 eye,vec3 aim,float fov,float h=14.6f){take(towerId,eye,aim,fov,h);};
    if(scene=="towerentry")block({-7.75f,3.165f,24.528f},{2.842f,6.72f,4.441f},43.f,15.509f);
    if(scene=="towerfront")block({-9.613f,26.811f,45.126f},{1.237f,30.115f,0},82.083f,13.23f);
    if(scene=="towerpine")block({-18.823f,27.882f,42.632f},{0,28.312f,1.011f},82.44f,16.075f);
    if(scene=="towerloft")block({3.276f,6.002f,6.43f},{-1.731f,3.473f,5.316f},67.58f,17.592f);
    if(scene=="towertop")block({13.676f,75.858f,15.984f},{0,61.548f,0},51.648f,14.05f);
    if(scene=="tower")block({39.149f,45.216f,64.932f},{0,32.286f,0},55.361f,10.51f);
    if(scene=="towerportrait")block({-11.193f,30.372f,44.612f},{0,31.671f,0},85.604f,13.02f);
    if(scene=="towerwest")block({-24.864f,28.946f,49.136f},{0,25.031f,0},48.793f,15.12f);
    if(scene=="towerpod")block({15.39f,36.19f,20.347f},{1.294f,32.794f,8.705f},39.73f,12.03f);
    if(scene=="towerhall")block({-.635f,1.781f,7.409f},{.394f,2.535f,1.916f},73.f,18.69f);
    if(scene=="towerlobby")block({7.206f,3.832f,20.533f},{-.841f,2.679f,8.539f},37.9f,14.84f);
    if(scene=="towerroof")block({9.782f,62.036f,8.681f},{-3.272f,61.235f,6.639f},55.f,17.13f);
    if(scene=="towerr")block({-6.071f,80.789f,9.307f},{0,61.671f,-.186f},66.f,9.76f);
    if(scene=="towerroom")block({.524f,58.697f,4.74f},{-7.466f,58.227f,6.813f},54.2f);
    if(scene=="towersky")block({-8.226f,55.427f,8.753f},{-8.118f,54.934f,14.63f},59.f,17.94f);
    if(scene=="towerunit")block({4.975f,9.125f,4.914f},{9.237f,8.781f,6.342f},64.567f);
    if(scene=="towerstudio")block({-6.874f,40.13f,.999f},{-9.57f,39.68f,-1.014f},64.3f);
    if(scene=="towerstairs")block({-4.58f,34.316f,2.337f},{-4.566f,34.443f,-1.176f},58.f);
    if(scene=="towerlift")block({1.298f,1.743f,-.275f},{1.317f,1.437f,-2.253f},62.7f);
    if(scene=="towernight")block({-25.626f,25.634f,45.421f},{-.821f,27.365f,0},66.7f,19.583f);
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
