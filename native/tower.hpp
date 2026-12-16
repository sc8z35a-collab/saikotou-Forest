#pragma once
#include "estate.hpp"

namespace isle::yard {
// Hexagonia. Survey origin on the intersection of X3 and the centreline,
// X west to east, Z north to south. All vertical dimensions are from GL.
int balcony(int floor,int side,int k);
inline constexpr int homesOn[21]={0,0,2,3,4,3,4,4,4,3,3,3,3,3,2,2,2,2,1,1,0};
enum Unit {
    DoublePine,DoubleCocoa,DoubleAsh,Single,Daybed,TeaBed,
    SofaMist,SofaLeaf,SofaEarth,Loveseat,
    KitchenPale,KitchenSmoked,KitchenBar,Wetroom,WetVanity,BathDeep,
    Dresser,OpenShelf,Study,RoundTable,LongTable,SoftChair,Patio,Citrus,Fern,
    Runner,Showcase,Gallery,ScreenSet,Console,Lounge,SpaBench,Fitness,KitCount
};
struct Tower:Estate {
    using Estate::Estate;
    std::array<Vessel,KitCount> objects{};
    static constexpr float WEST=-11.2f,EAST=11.2f,NORTH=-8.5f,SOUTH=8.5f;
    static constexpr float SX=4.598f,SW=.991f,NW=-2.537f,LN=-1.453f,FT=1.571f;
    static constexpr float roofLevel=60.25f;
    static constexpr int ivory=finish(1,0),cedar=finish(0,4),stone=finish(5,1);
    static constexpr vec3 ivoryTone{1.09f,1.082f,1.036f};
    int f=0,units=0;
    float y=0,head=0,upper=0,column=0;
    static float level(int n){return passenger[1].level(n-1);}
    void compose();
    void plateAt();
    void core();
    void stairs(float x);
    void skin();
    void bay(vec3 center,vec3 n,int status);
    void pods(vec3 center,vec3 n,bool deep);
    void handrail(vec3 p,vec3 u,vec3 n,float len,float h=1.16f);
    void portico();
    void top();
    void roofPlant();
    void fit();
    void catalogue(Unit type,Estate& kit);
    void place(Unit type,float x,float z,float yaw=0,float rise=0);
    void drawLine(bool alongX,float at,float l,float r,float gap=100,float width=1.002f,int mat=ivory,float thick=.108f);
    void front(float at,float a,float b,float door=100,float span=1.002f,int mat=ivory){drawLine(true,at,a,b,door,span,mat);}
    void side(float at,float a,float b,float door=100,float span=1.002f,int mat=ivory){drawLine(false,at,a,b,door,span,mat);}
    void unitDoor(float x,float z,vec3 normal);
    void light(float x,float z,float w=.134f);
    void entry();
    void mezzanine();
    void apartments();
    void flank(float signX,float signZ,bool bed);
    void compact(float signX,float signZ,bool suite,bool inner=true);
    void northern();
    void grand(float signZ);
    void suite(float sx);
    void crown();
    void court();
};
} // namespace isle::yard
