#pragma once
#include "world.hpp"

namespace isle {
struct Simulation;
namespace ringo {
// Each joint carries rigid armour in its own coordinates. The apple stem
// and blade of the leaf are separate joints, pivoting on the petiole.
enum Joint { Hip, Chest, Head, Leaf, RightLeg, LeftLeg, RightShin, LeftShin,
    RightFoot, LeftFoot, RightArm, LeftArm, RightSleeve, LeftSleeve,
    RightHand, LeftHand, RightVane, LeftVane, JointCount };
struct Pose {
    std::array<mat4,JointCount> joint{};
    vec3 center{0};
    bool visible=false;
};
struct State {
    vec3 feet{0};
    float yaw=0,cycle=0,pace=0,rest=0,gesture=0,cooldown=0,turn=0;
    int destination=0;
    uint32_t seed=0x5a79c01u;
    bool valid()const;
};
struct Walk {
    vector<vec2> path;
    float pause=0,obstructed=0;
    bool plan(const Simulation& sim);
    void start(Simulation& sim);
    void tick(Simulation& sim,float dt);
};
Batch body(bool distant);
void articulate(Pose& pose,const State& state,const Island& island,float time,float wind);
} // namespace ringo
} // namespace isle
