#pragma once
#include "photography.hpp"

// A reproducible trailer for the desktop test runner. Each edit is a
// separate shot. Gangway and hatch shots have exactly one starting point,
// outside. No save coordinates are changed while walking or driving.
namespace isle {
struct Tour {
    enum Shot { Port, Gangway, Salon, Bridge, Spa, Landing, Hatch, Pilot, Cabin,
                Fruit, Mushroom, Keep, Channel, Body, Drive, Sunset };
    struct Cut { Shot shot; int seconds,index; };
    static constexpr Cut cuts[]={
        {Port,4,0},{Gangway,6,0},{Salon,3,0},{Bridge,3,0},{Spa,2,0},
        {Landing,2,0},{Hatch,5,0},{Pilot,2,0},{Cabin,3,0},
        {Mushroom,2,0},{Keep,3,0},{Body,2,2},{Drive,2,2},
        {Landing,2,2},{Hatch,5,2},{Pilot,2,2},{Cabin,3,2},
        {Fruit,2,0},{Body,2,0},{Drive,2,0},{Body,2,1},{Drive,2,1},
        {Landing,2,1},{Hatch,5,1},{Pilot,2,1},{Cabin,3,1},
        {Channel,3,0},{Body,2,3},{Drive,2,3},{Sunset,4,0}
    };
    static constexpr int seconds(){
        int total=0;
        for(auto edit:cuts)total+=edit.seconds;
        return total;
    }
    int last=-1;
    Cut cut{Port,4,0};
    float t=0,progress=0,sign=1;
    vec3 previous{0};
    static constexpr float door[]={-.137f,.044f,-.219f};

    void begin(Simulation& g,float time,float fps){
        int ordinal=0;
        t=time;
        for(auto part:cuts){
            if(t<part.seconds){cut=part;break;}
            ordinal++;
            t-=part.seconds;
        }
        require(ordinal<int(std::size(cuts)),"tour duration");
        const int id=cut.index;
        auto& ship=g.world().fleet[id+1];
        sign=id==1?-1.f:1.f;
        progress=(t+.5f/fps)/cut.seconds;
        if(ordinal!=last){
            if(last>=0){
                auto done=cuts[last];
                if(done.shot==Hatch||done.shot==Gangway)
                    require(g.inCover&&g.beneathRoof()&&!g.inWater,"missed a cabin");
                if(done.shot==Drive)
                    require(g.drive.speed>1.5f&&distance(plane(g.player()),parking[done.index].center)>1.9f,
                            "stalled during a driving shot");
            }
            logMessage("Shot %d at %.2f",ordinal+1,time);
            last=ordinal;
            g.restart(false);g.overlay=0;
            g.clock=32.f+time;g.save.elapsed=36;
            g.save.solar=11.16f;
            if(cut.shot==Hatch){
                vec2 start=ship.site.center+vec2(sign*5.581f,door[id]);
                g.save.position=g.world().land.point(start);
                g.save.heading=g.save.yaw=-sign*pi*.5f;
                g.save.solar=id==1?15.021f:9.42f;
            }else if(cut.shot==Gangway){
                g.save.position=lift(mooring+vec2(0,-4.119f),.869f);
                g.save.heading=g.save.yaw=pi;
                g.save.solar=12.32f;
            }else if(cut.shot==Drive){
                g.save.seat=id;
                g.save.position=g.world().land.point(parking[id].center);
                g.save.yaw=g.save.heading=parking[id].yaw;
                g.drive.cockpit=true;g.inCover=true;
                g.save.pitch=-.275f;
                g.save.solar=10.42f;g.drive.pods=0.f;
                g.event(EngineStart);
            }
            g.camBase=g.player().y;
            previous=g.player();
        }
        if(cut.shot==Hatch){
            float across=sign*(g.player().x-ship.site.center.x);
            g.save.yaw=-sign*pi*.5f*(1-ramp(1.82f,-.015f,across));
            g.save.pitch=-.097f-.034f*progress;
            vec2 toward(-sign,0);
            g.moveAxis=vec2(dot(toward,plane(lateral(g.save.yaw))),
                           -dot(toward,plane(forward(g.save.yaw))))*clamp(across*1.23f,0.f,.569f);
        }
        if(cut.shot==Gangway){
            g.moveAxis=vec2(0,-.613f);
            g.save.pitch=mix(.143f,-.104f,ramp(.047f,.633f,progress));
        }
        if(cut.shot==Gangway||cut.shot==Hatch)
            require(!g.inWater&&distance(previous,g.player())<.25f+1.8f/fps,"discontinuous walk");
        if(cut.shot==Drive)g.moveAxis={.023f*sin(progress*pi),-.73f*ramp(.021f,.184f,progress)};
        previous=g.player();
    }
    void compose(Simulation& g,float time){
        auto& f=g.frame;
        int id=cut.index;
        auto& craft=g.world().fleet[id+1];
        float w=progress-.5f;
        auto camera=[&](vec3 origin,vec3 eye,vec3 aim,float fov,float hour){
            f.view.set(origin+eye,origin+aim,fov,g.aspect);
            f.actor=nullptr;f.player=f.view.eye;
            f.hour=hour;f.storm=.101f;
            f.inside=g.world().inside(f.view.eye);
        };
        auto sea=[&](vec3 eye,vec3 aim,float fov,float hour){
            camera(lift(mooring,0),eye,aim,fov,hour);
        };
        auto aboard=[&](vec3 eye,vec3 aim,float fov,float hour){
            camera(lift(craft.site.center,craft.base),eye,aim,fov,hour);
        };
        switch(cut.shot){
        case Port:
            sea({-29.f+8.f*w,23.f-10.f*w,-13.f-7.7f*w},{0,3.3f+w,18},40,14.36f);break;
        case Salon:
            sea({.699f+1.21f*w,5.234f,10.417f+1.54f*w},{-.591f,4.894f,15.14f},66,15.435f);break;
        case Bridge:
            sea({-.213f+1.09f*w,8.211f,23.393f+.89f*w},{-.216f,7.715f,25.595f},62,10.81f);break;
        case Spa:
            sea({3.093f-.473f*w,11.338f,13.118f+.693f*w},{-1.271f,9.876f,9.357f},55,10.81f);break;
        case Landing:
            aboard({(6.254f+w*2.02f)*sign,3.416f-.51f*w,8.546f-1.46f*w},
                {.093f,1.573f,.66f},42.8f,id==1?15.019f:9.42f);break;
        case Pilot:
            aboard({.043f-.786f*w,2.289f-.056f*w,-.971f+.455f*w},{0,1.774f,1.936f},66,10.4f);break;
        case Cabin:
            aboard({-.048f+.312f*w,2.215f,.325f-1.201f*w},{.026f,1.811f,-2.671f},68,10.4f);break;
        case Keep:
            camera(lift(headland,keepFloor),{-14.f+4.52f*w,15.f-2.7f*w,-22.f-3.548f*w},
                {0,4,0},51,15.4f);break;
        case Channel:
            camera(lift(ravine,bridgeTop),{-29.f+3.12f*w,-11.11f+2.9f*w,1+6.18f*w},
                {0,-9,0},58,10.6f);break;
        case Body:{
            auto& car=f.vehicles[id];
            float angle=.654f+w*.348f;
            vec3 eye(6.07f*sin(angle),1.348f-.342f*w,-6.07f*cos(angle));
            camera(car.center(),mat3(car.model)*eye,
                   mat3(car.model)*vec3(.086f,.674f,-.12f),26.8f,9.36f);
            break;}
        case Fruit:
            require(photo::closeUp(g.world(),f,"fruit1",g.aspect,-.34f*w),"fruit");break;
        case Mushroom:
            require(photo::closeUp(g.world(),f,"mushroom1",g.aspect,.463f*w),"fungus");break;
        case Sunset:
            sea({-28+7.62f*w,12.88f-4.146f*w,58+4.472f*w},{0,4.71f,20},30,17.581f);break;
        case Gangway: case Hatch: case Drive: break; // live follow or driver view
        }
        // Keep the game's natural ambience at the lens. Editorial shots
        // with no in-world movement never advance simulation or save.
        if(!play()){
            g.save.position=f.player;g.inCover=f.inside;g.storm=f.storm;
        }
        f.fade=max(1-ramp(0,.525f,time),ramp(seconds()-.926f,float(seconds()),time));
    }
    bool play()const{return cut.shot==Hatch||cut.shot==Gangway||cut.shot==Drive;}
};
static_assert(Tour::seconds()==84);
} // namespace isle
