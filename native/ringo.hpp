#pragma once
#include "world.hpp"

namespace isle {
struct Simulation;
namespace ringo {
enum Character { Apple, Citrus, Scout, Michael, Count };
inline constexpr float stature[]={1.f,1.147f,.434f,1.088f};
inline constexpr float span[]={.238f,.269f,.116f,.268f};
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
    int actor=Apple;
    bool plan(const Simulation& sim);
    void start(Simulation& sim,int who=Apple);
    void tick(Simulation& sim,float dt);
};
Batch body(bool distant,int who=Apple);
Batch explorer(bool distant);
void articulate(Pose& pose,const State& state,const Island& island,float time,float wind,int who=Apple);
} // namespace ringo
} // namespace isle
