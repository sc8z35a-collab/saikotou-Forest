#pragma once
#include "world.hpp"
#include "graphics.hpp"
#include "ringo.hpp"
#include "vehicle.hpp"
#include <map>
namespace isle {
struct Lighting{
    vec3 sun,light,sky,fog;
    float day=1,dusk=0,storm=0,density=.0024f;
    void set(float hour,float clouds);
};
struct Frame{
    View view;
    lab::LiftState lift;
    Navigation navigation;
    float wake=0;
    float time=0,hour=9,storm=.07f,fade=0,wet=0,cold=0,distress=0,cinema=0;
    bool inside=false,aerial=false;
    bool showCars=false;
    int hiddenVessel=-1; // offline probes omit the subject itself
    vec4 headlamp{0},beam{0};
    std::array<CarPose,cars.size()> vehicles{};
    vec3 player{0,-100,0};
    vec4 fire{0,-100,0,0},lamp{0,-100,0,0};
    std::array<ringo::Pose,ringo::Count> people{};
    const Model* actor=nullptr;
    const Model* effects=nullptr;
    const vector<float>* collected=nullptr;
    float elapsed=0;
    vec4 trace[12]{};
    vec4 ripples[6]{};
    // Shelter the staggered decks, nearby buildings and six lean-tos.
    static constexpr int maxRoofs=18;
    struct ShelterMask {vec4 center;vec4 axes;};
    ShelterMask shelterMask[maxRoofs]{};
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
    vec3 roomStart{0},roomScale{1};
    vec2 roomAxis{1,0};
    GpuBatch boardingSteps,seaGates;
    int interiorVessel=-1;
    struct LiftBatches {
        GpuBatch car,leaves[2];
        void destroy(){car.destroy();for(auto& door:leaves)door.destroy();}
    } vertical[liftCount];
    struct FloorBatches {
        GpuBatch solid,glass,reduced;
        bool active=false;
        void destroy(){solid.destroy();glass.destroy();reduced.destroy();active=false;}
    };
    struct VesselBatches {
        GpuBatch outside,cabin,glass,distant;
        vector<FloorBatches> levels,pieces;
        Texture light;
        void destroy(){
            outside.destroy();cabin.destroy();glass.destroy();light.destroy();distant.destroy();
            for(auto& level:levels)level.destroy();
            for(auto& kit:pieces)kit.destroy();
            levels.clear();pieces.clear();
        }
    } vessels[fleetSize];
    std::function<Bytes(const string&)> readAsset;
    void bindCabinLight(int id);
    Program finishCoat;
    Texture maritimeProbe,residentialProbe;
    void drawLevels(const Vessel& v,VesselBatches& g,const Frame& f,bool glass,bool depth);
    void drawVessels(const Frame& frame,bool depth,bool glass);
    struct LabBatches {
        bool ready=false;
        GpuBatch solid,fine,pane;
        Texture field,flux;
        vector<Instance> base,details;
        void destroy(){solid.destroy();fine.destroy();pane.destroy();field.destroy();flux.destroy();ready=false;}
    };
    vector<LabBatches> facility;
    Program laboratory,labDepth,scatter;
    Target floorReflection,veilingLight;
    // Reciprocal screen size, elevation and pass (-1 mirror, +1 resolve).
    vec4 reflection{0};
    void reflectFloor(const Frame& frame);
    void gatherLamps();
    Texture plates,labFine,labBase,studyScreens;
    void loadMonitors(const Storage& files);
    std::array<GLint,172> labIndex{};
    Texture modernBase,modernFine,dockLetters,arcLetters,arcShade;
    std::array<GLint,84> modernIndex{};
    void loadFinishes(const Storage& files,const char* path,Texture& base,Texture& high,
                      GLint* lookup,unsigned layers);
    void drawResearch(const Frame& frame,bool depth,bool glass);
    void seaFeatures(const Frame& frame);
    GpuBatch patch,ocean,pond;
    GpuModel hero,effects,ship;
    GpuModel objects[levels][FormCount];
    GpuModel homes[sites.size()],ruins[2];
    struct CarBatches {
        GpuBatch coach,windows,wheel,lamps,driver,helm;
        bool ready=false;
        vec3 pivot{0};
        void destroy(){ready=false;coach.destroy();windows.destroy();wheel.destroy();lamps.destroy();driver.destroy();helm.destroy();}
    } motors[cars.size()][2];
    Program appleCoat,appleDepth;
    Texture traveller;
    GpuBatch walkers[ringo::Count][2];
    void drawWalkers(const Frame& frame,bool depth);
    Program enamel,carDepth;
    Texture detail,conceptDetails,probe;
    void drawCars(const Frame& frame,bool depth,bool glass);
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
