#pragma once
#include "simulation.hpp"
#include <atomic>

namespace isle {
// Single producer (simulation thread), single consumer (audio callback).
// Synthesised sounds do not require device permissions or network access.
class Mixer{
    struct Env { float surf=0,woods=0,rain=0,fire=0,breath=0,distress=0,local=0,night=0,wind=0,motor=0,rev=0,road=0,plant=0,hoist=0,door=0; } env;
    std::atomic<float> surf{0},woods{0},rain{0},fire{0},breath{0},distress{0},local{0},night{0},wind{0},motor{0},rev{0},road{0},plant{0},hoist{0},door{0};
    std::atomic<int> seat{-1};
    int lastSeat=-1;
    std::array<Sound,32> commands{};
    std::atomic<unsigned> in{0},out{0};
    struct Voice { Sound sound=StepDirt;float age=9,pitch=1,panning=0,phase=0; };
    std::array<Voice,12> voices{};
    uint32_t random=3911635;
    unsigned next=0;
    float sr=48000,dt=1.f/48000.f;
    double timeline=0;
    float cricketPhase=0,master=0,motorPhase=0,hoistPhase=0,fanPhase=0;
    // Short diffuse reflections of footsteps and the doors inside the gallery.
    static constexpr int delay=4096;
    float decay[delay]={};
    int sample=0;
    float filtered[2][6]={},spark=0,crackle=0;
    float birdAt=2.4f,birdTime=4,birdPitch=1,birdPan=0;
    int call=0;
    float noise(){
        random^=random<<13;random^=random>>17;random^=random<<5;
        return float(random>>8)*1.1920929e-7f-1.f;
    }
    static float low(float& s,float n,float k){return s+=k*(n-s);}
    void dispatch(Sound s);
public:
    void format(float rate){sr=rate;dt=1.f/sr;}
    void update(const Simulation& s);
    void play(Sound s);
    void mix(float* samples,int count);
};
} // namespace isle
