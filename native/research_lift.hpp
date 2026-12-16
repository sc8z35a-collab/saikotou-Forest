#pragma once
#include "research_plan.hpp"

namespace isle::lab {
// Height above B1, with independent doors at opposite ends. The five floats
// and three ints are part of the save format (version 7).
struct LiftState {
    float position=travel,aperture=1,phase=0,dwell=0,velocity=0;
    int stage=0,direction=-1,armed=1;
    static constexpr float cabinX=2.f,cabinZ=2.2f,gap=1.2f;
    static constexpr float cycle=19.f,accel=3.f,rate=travel/(cycle-accel);
    bool top()const{return position>travel-.001f;}
    bool bottom()const{return position<.001f;}
    float floor()const{return datum.y+position;}
    float open(bool south)const{return (south?top():bottom())?aperture:0.f;}
    bool valid()const;
    bool collide(vec2 offset,float foot,float height,float radius)const;
};
inline bool inPlan(vec2 p){
    vec2 q=p-plane(datum);
    return abs(q.x)<=reach.x*.5f+2.f&&q.y>=-2.f&&q.y<=reach.y+2.f;
}
inline bool inHoist(vec2 p,float margin=0){
    vec2 d=abs(p-well);
    return d.x<2.91f+margin&&d.y<2.48f+margin;
}
inline bool cabinDeck(vec2 p){auto d=abs(p-well);return d.x<=2.086f&&d.y<=2.474f;}
inline bool enclosed(vec2 p,float y){
    return (y<datum.y+22.f&&inPlan(p))||(y<lobby.y+3.65f&&inHoist(p));
}
inline bool below(vec3 p){return p.y<lobby.y-.16f&&enclosed(plane(p),p.y);}
inline bool inCanopy(vec3 p){
    vec3 q=p-lobby;
    return abs(q.x)<6.f&&q.z>=-4.f&&q.z<8.f&&q.y<4.67f&&q.y>=-.45f;
}
} // namespace isle::lab
