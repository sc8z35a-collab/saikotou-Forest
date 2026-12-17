#pragma once
#include "simulation.hpp"
namespace isle::photo {
inline void arcadeViews(Simulation& sim,const string& scene){
    if(scene.rfind("arc",0)!=0)return;
    using namespace harukas;
    auto& frame=sim.frame;
    auto& site=sim.world().fleet[arcId];
    vec3 origin=lift(centre,site.base);
    auto take=[&](vec3 p,vec3 q,float field,float sun=14.32f){
        frame.actor=nullptr;frame.player=origin+p;frame.hour=sun;frame.storm=.024f;
        frame.inside=site.inside(frame.player);
        for(auto& pose:frame.people)pose.visible=false;
        frame.view.set(frame.player,origin+q,field,sim.aspect);
    };
    if(scene=="arctall")take({141,35,231},{0,117,-4},62.27f,8.28f);
    if(scene=="arcsky")take({172,237,236},{0,149,-6},62.f,9.188f);
    if(scene=="arcsunset")take({-126,148,236},{9,141,3},64.f,17.8f);
    if(scene=="arccrown")take({81,295,96},{4,266,-12},46.f,11.39f);
    if(scene=="arcbase")take({-66,12,94},{0,46,24},73.f,13.5f);
    if(scene=="arctruss")take({-114,89,101},{-26,85,15},44.f,16.31f);
    if(scene=="arcentry")take({-14,2.16f,52},{-1,5.1f,35},63.f);
    if(scene=="arcmall")take({10,7.467f,19},{-3.29f,7.63f,1},61.f);
    if(scene=="arcshop")take({-7,2.38f,29},{-16,1.35f,27.9f},57.f);
    if(scene=="arctrain")take({14.98f,1.633f,-19.21f},{23.27f,1.416f,-22.597f},59.f);
    if(scene=="arcrail")take({26.172f,1.586f,-23.544f},{36.42f,1.25f,-23.411f},64.f);
    if(scene=="arcgate")take({7.02f,1.744f,-20.158f},{16.452f,1.719f,-23.711f},62.f);
    if(scene=="arcfood")take({4.997f,-4.017f,16.62f},{-13.694f,-4.16f,21.269f},52.f);
    if(scene=="arcperfume")take({-24.089f,1.416f,28.258f},{-20.684f,1.444f,23.611f},57.f);
    if(scene=="arcdine")take({3.41f,63.63f,32.285f},{16,63.21f,21.23f},64.f);
    if(scene=="arclift")take({-20.32f,1.35f,stairAxis+.913f},{-20.32f,1.32f,stairAxis-1},63.f);
    if(scene=="arcstair")take({stairLeft,1.687f,-7.45f},{stairLeft+.84f,1.67f,-13.f},69.f);
    if(scene=="arcbelts")take({3.44f,2.178f,13.31f},{-3.6f,1.639f,5},64.f);
    if(scene=="arcroom")take({-14.52f,232.014f,-17.98f},{-15.261f,231.73f,-23.634f},56.f);
    if(scene=="arcnight")take({-17.536f,231.87f,-21.13f},{-15.131f,231.721f,-23.544f},64.f,22.41f);
    if(scene=="arclightwell")take({-6.427f,231.891f,-15.809f},{12,231.34f,-10.711f},59.6f);
    if(scene=="arcsuite")take({41.211f,267.967f,-3.498f},{40.783f,267.862f,1.56f},61.f);
    if(scene=="arclobby")take({12.15f,106.44f,24.56f},{4.08f,105.88f,11.83f},66.f);
    if(scene=="arcoffice")take({-14.176f,149.25f,19.38f},{13.033f,148.61f,31.021f},55.f);
    if(scene=="arcplant")take({4.33f,-26.33f,12.61f},{-25,-26.07f,19.118f},63.f);
    if(scene=="arcview")take({31.03f,294.96f,1.414f},{6.1f,294.81f,-7.56f},63.f);
    if(scene=="arctop")take({22.187f,294.941f,2.336f},{29.7f,281.8f,22.04f},65.f);
    if(scene=="arcpark")take({1.256f,284.19f,-4.31f},{16.847f,284.31f,-13.306f},62.f);
}
} // namespace isle::photo
