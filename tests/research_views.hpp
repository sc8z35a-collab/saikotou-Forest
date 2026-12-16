#pragma once
#include "research.hpp"
#include "simulation.hpp"
namespace isle::photo {
inline void station(Simulation& sim,const string& name){
    using namespace lab;
    auto& frame=sim.frame;
    auto set=[&](vec3 a,vec3 b,float fov,bool inside=true){
        frame.actor=nullptr;frame.effects=nullptr;
        frame.player=vec3(0,-200,0);frame.inside=inside;
        frame.view.set(a,b,fov,sim.aspect);
        frame.hour=10.47f;frame.storm=.106f;
        if(inside){frame.lift.position=0;frame.lift.direction=1;}
    };
    auto hall=[&](vec3 p,vec3 q,float fov=65.f){set(datum+p,datum+q,fov);};
    if(name=="headhouse")set(lobby+vec3(6.486f,2.593f,20.11f),lobby+vec3(0,3.52f,3.2f),47,false);
    if(name=="entrylift")set(lobby+vec3(1.01f,1.71f,7.86f),lobby+vec3(0,1.64f,1.91f),61,false);
    if(name=="arrival")hall({.739f,1.671f,739.71f},{0,1.518f,731.31f},67);
    if(name=="depth"||name=="insidecar"||name=="balance"){
        vec3 c(0,27.767f,738);
        if(name=="balance")hall(c+vec3(-1.41f,1.91f,1.47f),c+vec3(2.39f,1.243f,-.59f),61);
        else if(name=="insidecar")hall(c+vec3(-1.52f,1.614f,1.813f),c+vec3(.713f,1.527f,-1.84f),72);
        else hall(c+vec3(.253f,2.796f,-.577f),c+vec3(.332f,2.73f,-2.27f),48);
        frame.lift.position=c.y;frame.lift.aperture=0;frame.lift.velocity=-3.4375f;
    }
    if(name=="liftmotor")hall({-1.92f,60.349f,739.652f},{1.246f,60.039f,738},65);
    if(name=="lower")hall({-.64f,1.83f,728.39f},{0,1.638f,738},64);
    if(name=="gallery")hall({-.92f,1.712f,728},{.765f,1.78f,717},65);
    if(name=="longhall")hall({-.86f,1.612f,638},{-.14f,1.941f,630},66);
    if(name=="gate")hall({.34f,1.679f,710.5f},{0,2.306f,700},72);
    if(name=="cleanhall")hall({.59f,1.69f,271.71f},{-.51f,1.49f,284},61);
    if(name=="bunkhall")hall({-119.07f,1.513f,630},{-117.71f,1.556f,620},58);
    if(name=="service")hall({-41.52f,1.62f,375.31f},{-28,1.872f,375},61);
    if(name=="junction")hall({-5.98f,1.72f,696.86f},{1.813f,2.064f,694.19f},65);
    if(name=="route")hall({120.68f,1.73f,93},{117.98f,1.432f,106},62);
    if(name=="freight")hall({114.16f,2.27f,100.49f},{118.01f,1.58f,108.62f},69);
    if(name=="handle")hall({.745f,1.587f,719.42f},{4,1.638f,720.46f},52);
    if(name=="tag")hall({2.656f,1.887f,721.87f},{3.774f,1.954f,721.267f},38);
    if(name=="walking"||name=="walkinglift"||name=="walkpit"){
        sim.save.position=datum+vec3(.61f,0,728.1f);
        if(name=="walkinglift"){
            sim.save.position=datum+vec3(0,20.74f,738);
            sim.save.lift.position=20.74f;sim.save.lift.aperture=0;
        }else sim.save.lift.position=0;
        sim.save.heading=sim.save.yaw=0;
        sim.save.pitch=-.109f;
        if(name=="walkpit"){
            for(auto& c:rooms)if(c.kind==Assembly){
                sim.save.position=c.station()+yawed({-4,0,4},c.yaw());
                sim.save.heading=sim.save.yaw= -pi*.5f;
            }
        }
        sim.inCover=true;sim.camBase=sim.player().y;sim.camFov=64;sim.makeFrame();
    }
    for(const auto& cell:rooms){
        auto view=[&](vec3 eye,vec3 look,float fov=61){
            auto a=[&](vec3 q){return cell.station()+yawed(q,cell.yaw());};
            set(a(eye),a(look),fov);
        };
        if(name==cell.id)view({-2.71f,2.017f,2.491f},{.782f,1.401f,10.82f});
        if(cell.kind==Control){
            if(name=="control")view({-1.671f,2.289f,4.309f},{.517f,1.264f,11.82f},55);
            if(name=="planets")view({2.627f,3.06f,7.228f},{-.34f,1.216f,10.886f},61);
            if(name=="instrument")view({-4.53f,1.814f,6.31f},{1.448f,1.309f,11.593f},52);
        }
        if(cell.kind==Capsule&&name=="pod")view({-4.648f,1.998f,5.127f},{-.192f,2.067f,12.524f},52);
        if(cell.kind==Radar&&name=="dish")view({-.486f,2.051f,3.366f},{-.418f,2.043f,10.876f},53);
        if(cell.kind==lab::Water&&name=="plantroom")view({1.613f,2.714f,3.47f},{-1.772f,1.844f,12.1f},64);
        if(cell.kind==Garden&&name=="aqua")view({-1.29f,1.71f,4.14f},{-2.118f,1.518f,13.428f},67);
        if(cell.kind==lab::Water&&name=="pipes")view({7.793f,2.391f,3.77f},{11.323f,2.087f,4.798f},61);
        if(cell.kind==Assembly){
            if(name=="assembly")view({-55.67f,1.731f,17.81f},{-4.647f,-3.241f,27.64f},48);
            if(name=="bay")view({-52.01f,1.862f,5.421f},{-12.91f,-4.417f,25.858f},50);
            if(name=="shipyard")view({-22.46f,1.793f,5.472f},{-4.613f,-3.082f,29.493f},53);
            if(name=="stairs")view({-57.816f,1.892f,11.809f},{-36.627f,-6.842f,13.358f},63);
            if(name=="crane")view({-39.661f,-8.963f,18.389f},{-.43f,-2.171f,29.943f},53);
        }
        if(cell.kind==Orbital&&name=="orbital")view({-43.346f,1.832f,5.753f},{-3.769f,-2.362f,29.837f},53);
    }
    for(int j=0;j<2;j++)if(name==(j?"buoytower":"buoy")||name==(j?"buoylamp":"buoyclose")){
        vec3 o=lift(buoys[j*3]);
        bool close=name=="buoylamp"||name=="buoyclose";
        auto p=close?vec3(-3.636f,3.366f,4.529f):j?vec3(-7.183f,4.453f,9.406f):vec3(-5.541f,3.86f,7.11f);
        set(o+p,o+up*(j?close?3.751f:3.304f:close?2.04f:1.933f),close?41.62f:43.41f,false);
        frame.hour=14.493f;
    }
    for(int j=0;j<4;j++){
        vec3 o=lift(turbines[j]);
        float h=rotorHeight[j],r=rotorRadius[j],top=h+r;
        auto sea=[&](vec3 eye,vec3 look,float a){
            set(o+yawed(eye,farmYaw[j]),o+yawed(look,farmYaw[j]),a,false);
            frame.hour=10.227f;
        };
        if(name=="wind"+std::to_string(j))sea({-top*.396f,top*.546f,top*1.502f},{0,top*.488f,0},46.12f);
        if(name=="farm"+std::to_string(j))sea({top*.786f,top*.725f,top*.866f},{0,top*.484f,0},50.31f);
        if(name=="rotor"+std::to_string(j))sea({-r*.928f,h+r*.32f,r*1.621f},{0,h-.337f*r,0},56.06f);
        if(name=="base"+std::to_string(j))sea({-11.315f,13.761f,19.442f},{0,3.823f,0},51);
    }
    if(name=="offshore")set({51.2f,14.57f,1264.675f},{33.395f,19.41f,1368},46,false);
}
} // namespace isle::photo
