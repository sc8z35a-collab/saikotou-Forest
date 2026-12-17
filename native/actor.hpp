#pragma once
#include "world.hpp"

namespace isle {
struct Pose {
    vec3 feet{0};
    float yaw=0;
    float torsoTurn=0,headTurn=0,headTilt=0;
    float clock=0,cycle=0,speed=0,prone=0,air=0,swim=0,crouch=0,reach=0,sip=0,sick=0;
    float stepY[2]={};
    bool lantern=false;
};
class Actor {
    struct Limb {Batch thigh,shin,foot,upper,lower,hand;};
    Limb side[2];
    Batch torso,pelvis,head,tail,light;
    void makeHead();
    void makeBody();
    void makeLimb(int index);
public:
    void create();
    vec3 draw(const Pose& pose,Model& out)const;
};
} // namespace isle
