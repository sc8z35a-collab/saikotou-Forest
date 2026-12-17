#pragma once
#include "core.hpp"
#include "vertical.hpp"

namespace isle {
// World-space geometry is authored once at the pier. Motion is the same
// rigid transform for triangles, occupancy, taps, vessel lights and riders.
struct Displacement {
    vec3 delta{0};
    float yaw=0;
    vec3 global(vec3 p)const{return yaw==0?p+delta:yawed(p,yaw)+delta;}
    vec3 local(vec3 p)const{return yaw==0?p-delta:yawed(p-delta,-yaw);}
    vec2 local(vec2 p)const{return yaw==0?p-plane(delta):rotate2(p-plane(delta),-yaw);}
};
struct Navigation {
    std::array<float,firstModern> heave{};
    std::array<Ride,liftCount> lifts=[](){
        std::array<Ride,liftCount> c;
        for(int i=0;i<liftCount;++i){
            auto& h=passenger[i];
            int initial=h.nearest(0.f);
            c[i]=Ride(h.level(initial));
            c[i].source=c[i].target=initial;
        }
        return c;
    }();
    vec2 center=dragonPier;
    float yaw=0,altitude=0,swell=0;
    Displacement offset(int id)const{
        if(id==dragonId)return {lift(center-rotate2(dragonPier,yaw),altitude+swell),yaw};
        if(id>0&&id<firstModern)return {vec3(0,heave[id],0),0};
        return {};
    }
    bool dryDeck(vec3 p)const{
        if(abs(p.x-center.x)>10.f||abs(p.z-center.y)>10.f)return false;
        vec3 q=offset(dragonId).local(p)-lift(dragonPier);
        return q.y> -1.788f&&q.y<pontoon+.011f&&abs(q.x)<2.277f&&q.z> -6.94f&&q.z<5.623f;
    }
    bool valid()const{
        if(!std::isfinite(length(center))||abs(center.x)>1120||abs(center.y)>1900||
           !std::isfinite(yaw)||abs(yaw)>pi+.001f||!(altitude>=0&&altitude<=364)||
           !(abs(swell)<.6f))return false;
        for(int i=0;i<liftCount;i++)if(!lifts[i].valid(passenger[i]))return false;
        for(float a:heave)if(!(abs(a)<.068f))return false;
        return true;
    }
};
inline Displacement displacement(const Navigation* nav,int id){
    return nav?nav->offset(id):Displacement{};
}
inline constexpr vec3 helm(1.56f,pontoon+1.12f,3.49f);
} // namespace isle
