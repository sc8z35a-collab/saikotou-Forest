#pragma once
#include "marine.hpp"

namespace isle::yard {
struct MotorYacht : Yard {
    using Yard::Yard;
    // The open stair well is shared by all three flights. Plate boundaries,
    // handrails and steps all use these dimensions.
    static constexpr float left=.508f,right=2.234f,start=16.688f,finish=21.25f;
    static constexpr float length=43.84f;
    static float beam(float z);
    void moor();
    void hull();
    void salonShell(float deck,float w,float a,float b,bool helm);
    void flybridge();
    void stair(float x,float a,float b,float y,float half,bool outside);
    void rail(vec3 a,vec3 b,bool collision=true,float h=.986f,bool screen=false);
    void access();
    void bulkhead(float y,float z,float w,float doorX,float gap);
    void sofa(vec3 p,float l,vec3 back,vec3 finish);
    void table(vec3 p,float w,float d,float height,int tile,vec3 color);
    void cabinets(vec3 p,float length,float height,vec3 face,vec3 color,bool marble=true);
    void engineRoom();
    void staterooms();
    void lounge();
    void navigation();
    void terrace();
};
} // namespace isle::yard
