#pragma once
#include "simulation.hpp"
namespace isle::photo {
inline void residential(Simulation& sim,const string& name){
    auto& map=sim.world();
    auto& f=sim.frame;
    for(int k=0;k<11;k++){
        string tag=k<8?"pv"+std::to_string(k+1):"mh"+std::to_string(k-7);
        if(name.compare(0,tag.size(),tag)!=0)continue;
        auto pose=name.substr(tag.size());
        auto& ship=map.fleet[firstCivil+k];
        vec3 origin=lift(ship.site.center,ship.base);
        auto shoot=[&](vec3 eye,vec3 aim,float angle,float hour=9.51f,float rain=.078f){
            f.hour=hour;f.storm=rain;f.actor=nullptr;
            f.player=origin+eye;
            f.view.set(origin+eye,origin+aim,angle,sim.aspect);
            f.inside=ship.inside(f.player);
        };
        if(k>=8){
            if(k==8){
                if(pose=="interior")shoot({-1.77f,2.049f,7.232f},{.336f,1.75f,3.183f},65);
                else if(pose=="room")shoot({-1.244f,4.388f,6.886f},{.497f,4.031f,4.631f},65);
                else if(pose=="stair")shoot({.339f,1.933f,4.087f},{.876f,2.496f,1.014f},62);
                else if(pose=="facade")shoot({4.352f,3.759f,17.262f},{0,2.913f,6.347f},39,15.02f);
                else shoot({11.301f,4.296f,16.947f},{.081f,2.631f,4.865f},32,15.13f);
            }else if(k==9){
                if(pose=="interior")shoot({.677f,2.131f,4.762f},{5.681f,1.511f,1.767f},62);
                else if(pose=="room")shoot({5.64f,4.943f,2.971f},{2.019f,4.337f,5.416f},61);
                else if(pose=="stair")shoot({6.951f,2.178f,4.803f},{7.094f,2.657f,1.131f},68);
                else if(pose=="terrace")shoot({10.489f,4.967f,6.935f},{6.688f,4.563f,.331f},61);
                else shoot({15.69f,4.967f,16.914f},{5.036f,3.142f,3.571f},32,14.814f);
            }else{
                if(pose=="interior")shoot({-4.558f,2.072f,.787f},{2.242f,1.596f,-.413f},66);
                else if(pose=="room")shoot({10.381f,5.722f,-.082f},{7.719f,5.166f,1.971f},61);
                else if(pose=="stair")shoot({3.073f,2.327f,2.75f},{4.598f,3.065f,-.293f},67);
                else if(pose=="atrium")shoot({1.561f,5.921f,-2.627f},{.581f,5.361f,2.441f},64);
                else if(pose=="roof")shoot({13.366f,21.681f,16.332f},{1.632f,3.996f,.643f},41,14.51f);
                else shoot({13.621f,6.042f,20.883f},{2.224f,3.341f,0},36,15.34f);
            }
            return;
        }
        const auto& c=civil[k];
        float l=c.length,level=c.floor+c.head*.5f,y=c.floor;
        float lookHeight=k==2?.972f:1.504f;
        const float seat[]={3.461f,3.439f,4.64f,3.361f,3.709f,2.834f,4.411f,4.124f};
        const float fore[]={.612f,.666f,2.259f,.34f,.857f,.34f,1.068f,1.794f};
        const float end[]={8.58f,7.309f,5.82f,6.418f,6.256f,5.14f,7.092f,8.22f};
        if(pose=="pilot")shoot({k==0?-.585f:.055f,y+lookHeight,seat[k]},{0,y+lookHeight*.608f,fore[k]},66);
        else if(pose=="aft"||pose=="night")shoot({k==0?.401f:-.023f,y+lookHeight,seat[k]-.572f},{.076f,y+lookHeight*.72f,end[k]},67,pose=="night"?21.46f:10.1f);
        else if(pose=="forward")shoot({0,y+lookHeight,end[k]-.422f},{0,y+lookHeight*.752f,seat[k]-.628f},66);
        else if(pose=="hall")shoot({.236f,y+lookHeight,c.entry+.673f},{0,y+lookHeight*.67f,end[k]},72);
        else if(pose=="hatch")shoot({c.beam*.5f+3.467f,level+.141f,c.entry-.716f},{0,y+.812f,c.entry},48);
        else if(pose=="side")shoot({l*1.04f,1.86f,l*.403f},{0,level,l*.45f},32,15.517f);
        else if(pose=="back")shoot({-l*.91f,level+l*.296f,l*1.288f},{0,level,l*.53f},36,8.473f);
        else if(pose=="front")shoot({.591f,level+.41f,-l*.574f},{0,level,l*.192f},42);
        else if(pose=="high")shoot({l*.687f,level+l*.63f,-l*.311f},{0,level,l*.383f},41,15.082f);
        else if(pose=="dusk")shoot({l*.896f,level+.374f,-l*.302f},{0,level,l*.447f},36,18.09f);
        else shoot({l*.832f,level+l*.298f,-l*.359f},{0,level,l*.426f},k==0?39:34,14.876f);
        return;
    }
}
} // namespace isle::photo
