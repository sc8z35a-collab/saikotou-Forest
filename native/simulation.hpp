#pragma once
#include "actor.hpp"
#include "render.hpp"
#include "shelter.hpp"
namespace isle {
enum Slot {Water, Fruit, Meal, Clams, Wood, Rocks, Heat, Lantern, Thatch, Hut, SlotCount};
enum Sound {StepSand,StepDirt,StepPlank,StepWater,Take,Drink,Chew,Match,Satchel,Landing,Exhale,Chime,DoorLatch,EngineStart,TyreBump,StepMetal};
struct Camp {
    vec3 place{0};
    float fuel=0;
    int built=0;
};
struct Condition {
    float drinking=1,eating=.89f,temperature=.88f,health=1,stamina=1,soaked=0;
};
struct Expedition {
    vec3 position{0};
    float yaw=-.183f,pitch=-.142f,heading=-.183f,elapsed=0,solar=9.36f;
    Condition vitals;
    int stock[6]={};
    int hasFlask=0;
    int lantern=0;
    std::array<Camp,8> camps{};
    // LIFO order within the two food pockets. Two bits per gathered food,
    // one bit per meal. The layout of version 3 up to this point is unchanged.
    uint32_t gathered=0,meals=0;
    int fronds=0;
    std::array<Shelter,6> huts{};
    // Version 6. A resumed vehicle always starts safely at zero speed.
    std::array<Parking,cars.size()> motors=parking;
    int seat=-1;
    lab::LiftState lift;
    std::array<ringo::State,ringo::Count> people{};
    Navigation navigation;
};
struct Finger{
    int id=-1;
    vec2 start{0},p{0};
    float since=0,travel=0;
    bool consumed=false;
};
struct Simulation {
    const Island* island=nullptr;
    const Island& world()const{return *island;}
    Storage disk;
    Expedition save;
    std::array<ringo::Walk,ringo::Count> patrols;
    Actor actor;
    Model person,details;
    Model fireProto,shelterProto;
    Frame frame;
    vector<float> gone;
    std::function<void(Sound)> sound=[](Sound){};
    static constexpr float duration=21.4f;
    float intro=0,clock=0,aspect=2,saveInterval=0;
    bool settled=false,inWater=false,inCover=false,inventory=false;
    bool contact=true,justJumped=false;
    float vertical=0,walk=0,speed=0,liftY=0;
    vec3 velocity{0};
    float gait=0,stepClock=0,swimming=0,wetLens=0,storm=0;
    float grabbing=0,drinking=0,respawn=0,rest=0,overlay=0,bagOpen=0;
    float lastTap=-5,camLength=2.31f,camBase=0,camFov=57;
    float lean=0,airborne=0;
    vec2 lastPoint{0};
    int shoulder=1;
    int ringIndex=0,previousStep=-1,rippleIndex=0;
    Finger stick,look;
    vec2 moveAxis{0};
    int soundIndex=0;
    struct Drive {
        bool cockpit=false;
        float speed=0,steer=0,spin=0,brake=0,orbit=0,lean=0,squat=0,pods=1,impact=0;
    } drive;
    struct Flight {
        bool pilot=false,air=false,home=false;
        vec3 rider{0};
        float thrust=0,rudder=0,heave=0,height=0,orbit=0,tilt=-.234f;
    } flight;
    bool boardDragon(vec2 screen);
    void helmTap(vec2 screen);
    void navigate(float dt);
    View sailing()const;
    bool driving()const{return save.seat>=0;}
    bool carBlocks(vec2 p,float y,float h,float radius,int skip=-1)const;
    bool canPark(int id,Parking site)const;
    bool touchCar(vec2 p);
    bool leaveCar();
    void driveStep(float dt);
    View chase()const;
    void showVehicles();
    void migrateParking(int first=0);
    void adaptToTerrain();
    bool fitShelter(Shelter& proposed,bool respectCars)const;
    void init(const Island& map,const Storage& fs,bool useSave=true);
    void restart(bool initial=true);
    void clearTouches();
    void hold(Finger& finger);
    void touch(int action,int id,float x,float y);
    void tap(vec2 p);
    void togglePack();
    void useSlot(int index);
    void useWorld(vec2 p);
    void pick(const Item& resource);
    bool useFire(int i);
    bool buildFire();
    bool manageShelter();
    int currentShelter()const;
    int nearestFire(float maxDistance,bool lit=false)const;
    void replenish();
    void restAtBed();
    void advance(float dt);
    void step(float dt);
    void climate(float dt);
    void liftStep(float dt);
    void residenceStep(float dt);
    bool callLift(vec2 p);
    void walkStep(float dt);
    void makeFrame();
    void dynamicProps();
    View follow()const;
    View prologue()const;
    void touchdown();
    void jump();
    bool store()const;
    bool restore();
    vec3 player()const{return save.position;}
    bool ready()const{return intro>=duration&&respawn<=0&&rest<=0;}
    bool beneathRoof()const{return world().inside(player()+up*.4f,&save.navigation)||currentShelter()>=0;}
    void event(Sound s){sound(s);}
};
inline int stockLimit(int slot){
    constexpr int limits[]={4,8,6,8,12,8,1,1,6,1};return slot>=0&&slot<SlotCount?limits[slot]:1;
}
inline vec2 slotCenter(int slot,float aspect){
    float pitch=min(.182f,(aspect-.22f)/5.72f);
    int x=slot>=Thatch?4:slot%4,y=slot>=Thatch?slot-Thatch:slot/4;
    return {.5f+(float(x)-2.f)*pitch/aspect,.54f+(y-.5f)*pitch};
}
} // namespace isle
