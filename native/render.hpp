#pragma once
#include "world.hpp"
#include "graphics.hpp"
#include <map>
namespace isle {
struct Lighting{
    vec3 sun,light,sky,fog;
    float day=1,dusk=0,storm=0,density=.0024f;
    void set(float hour,float clouds);
};
struct Frame{
    View view;
    float time=0,hour=9,storm=.07f,fade=0,wet=0,cold=0,distress=0,cinema=0;
    bool inside=false,aerial=false;
    vec3 player{0,-100,0};
    vec4 fire{0,-100,0,0},lamp{0,-100,0,0};
    const Model* actor=nullptr;
    const Model* effects=nullptr;
    const vector<float>* collected=nullptr;
    float elapsed=0;
    vec4 trace[12]{};
    vec4 ripples[6]{};
    // The nearby building and up to six player-built lean-tos.
    struct ShelterMask {vec4 center;vec4 axes;};
    ShelterMask shelterMask[7]{};
    int shelterCount=0;
    struct Pack {
        float open=0;
        float status[5]={};
        int stock[10]={};
        int foodIcon=1,mealIcon=2;
        bool canLight=false,nearHeat=false,withBottle=false;
        vec2 stick{-1,-1},axis{0};
    } pack;
};
struct Renderer{
    static constexpr int levels=3;
    const Island *island=nullptr;
    const Island& world()const{return *island;}
    int width=0,height=0,quality=2;
    float scale=1.f;
    Counters stats;
    Lighting light;
    mat4 shadowVP{1};
    vec3 shadowCenter{0};
    Target scene,shade;
    Texture mats,normals,foliage,skies,heights,soil,ao,noise,foam,kit;
    Texture visibility[sites.size()];
    vec3 roomStart{0};
    GpuBatch patch,ocean,pond;
    GpuModel hero,effects,ship;
    GpuModel objects[levels][FormCount];
    GpuModel homes[sites.size()];
    vector<Instance> draws[levels][FormCount];
    std::map<std::pair<int,int>,PlantPatch> plants;
    vector<Instance> ground[4];
    vector<vec2> altitude[4];
    Program solid,leaves,shadow,shadowCut,terrain,sky,sea,finish,pack,rain,haze;
    GLuint empty=0;
    int serial=0;
    void create(const Storage& files,const Island& map,int q=2);
    void resize(int w,int h,float resolution=1.f);
    void destroy();
    void render(const Frame& frame);
    void send(Program& p,const Frame& frame,bool depth=false);
    void collect(const Frame& frame,bool shadowPass);
    void gatherGround(const Frame& frame);
    void atmosphere(const Frame& frame);
    void drawWorld(const Frame& frame,bool depth,bool alpha);
    void flat(){glBindVertexArray(empty);glDrawArrays(GL_TRIANGLES,0,3);stats.draws++;}
};
} // namespace isle
