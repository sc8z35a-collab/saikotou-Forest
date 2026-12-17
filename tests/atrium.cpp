#include "architecture.hpp"
#include "arcade.hpp"
#include "arcade_paths.hpp"

using namespace isle;
using namespace isle::harukas;
using inspection::Walk;
namespace fs=std::filesystem;
namespace {
void start(Walk& t,vec2 p,float height){
    auto& s=t.sim;
    s.save.position=t.origin+lift(p,height);s.camBase=s.player().y;
    s.save.yaw=0;s.save.pitch=-.116f;s.save.heading=0;
    s.contact=true;s.inWater=false;s.inCover=true;
    s.moveAxis={};s.speed=0;s.vertical=0;s.velocity={};
}
void transit(Walk& t){
    logMessage("Checking all 56 lift routes");
    auto& sim=t.sim;
    int doors=0;
    for(int k=firstLift;k<lastLift;k++){
        auto& h=passenger[k];
        auto& car=sim.save.navigation.lifts[k];
        for(int j=0;j<h.stops;++j){
            float fl=h.level(j);
            auto p=location(h)+vec2(0,h.z+.811f);
            float target=t.origin.y+fl;
            if(t.map.blocked(p,target+.024f,1.707f,.269f,false,nullptr,&sim.save.navigation)||
                    abs(t.map.ground(p,target,jumpStep,nullptr,&sim.save.navigation)-target)>.019f){
                logMessage("Bad landing: serial %d, floor %d, %.2f %.2f",k,banks[h.bank].floor(j),p.x-centre.x,p.y-centre.y);
                start(t,p-centre,fl);t.diagnose(p-centre,fl);
                throw std::runtime_error("landing in wall or void");
            }
            if(j&&h.level(j)<=h.level(j-1))throw std::runtime_error("lift schedule reversed");
            ++doors;
        }
        int first=car.source;
        start(t,h.at+vec2(0,h.z+.817f),car.y);
        t.go(h.at.x,h.at.y+.483f,h.level(first));
        t.ride(k,h.stops-1);
        t.go(h.at.x,h.at.y+h.z+.836f,h.level(h.stops-1));
        t.go(h.at.x,h.at.y+.302f,h.level(h.stops-1));
        t.ride(k,0);
        t.go(h.at.x,h.at.y+h.z+.802f,h.level(0));
        require(!sim.inWater,"ocean in basement");
        if(k==slot(4)||k==slot(8))t.resume();
    }
    logMessage("Reached first and last served floors on all 56 cars; inspected %d landing entrances",doors);
}
void stairs(Walk& t,float x,bool rise){
    logMessage("Testing stair axis %.3f direction %d",x,int(rise));
    float z=stairAxis,a=z+2.945f,b=z-2.945f;
    start(t,{x,a},rise?fl(-5):fl(60));
    for(int i=0;i<levels-1;i++){
        int stage=rise?i:levels-2-i;
        float low=benchmark[stage],high=benchmark[stage+1];
        int returnCount=int(ceil((high-low)/5.966f));
        if((high-low)/returnCount<3.22f)returnCount--;
        returnCount=max(1,returnCount);
        float u=rise?1.f:-1.f;
        for(int j=0;j<returnCount;j++){
            float h0=mix(rise?low:high,rise?high:low,float(j)/returnCount);
            float h1=mix(rise?low:high,rise?high:low,float(j+1)/returnCount);
            t.go(x+1.04f*u,a,h0);
            t.go(x+1.04f*u,b,(h0+h1)*.5f);
            t.go(x-1.04f*u,b,(h0+h1)*.5f);
            t.go(x-1.04f*u,a,h1);
        }
        require(t.sim.contact&&!t.sim.inWater,"stair fall or wetting");
        if(stage==index(17)||stage==index(55))t.resume();
    }
    logMessage("Stair complete, %.2f m at %d steps",t.local().y,t.steps);
}
void escalators(Walk& t){
    for(int k=0;k<rises;++k){
        int f=stepLevel(k);
        for(float d:{-1.f,1.f}){
            float begin=fl(d>0?f:next(f)),goal=fl(d>0?next(f):f);
            vec2 p=stepCentre(k)+vec2(d*.814f,d*(run*.5f+.107f));
            start(t,p,begin);
            float highest=abs(goal-begin);
            int timeout=1810;
            while(abs(t.local().y-goal)>.013f&&--timeout>0){
                t.tick();
                require(!t.sim.inWater,"escalator flooding");
                require(abs(t.local().y-goal)<highest+.016f,"escalator reversed");
                highest=abs(t.local().y-goal);
            }
            if(timeout==0){
                logMessage("Belt at %d / %.1f stalled on floor %d",k,d,f);
                t.diagnose(stepCentre(k),goal);throw std::runtime_error("escalator incomplete");
            }
            t.go(p.x,stepCentre(k).y-d*(run*.5f+.933f),goal);
        }
    }
    logMessage("All 94 escalator belts carried the standing actor between physical landings");
}
}
int main(int argc,char** argv)try{
    auto dir=fs::path(argc>1?argv[1]:".build")/("sky-"+std::to_string(uint64_t(now()*1e6)));
    fs::create_directories(dir);
    Storage disk=localDisk(dir.string());
    Island map;map.build(disk);
    Walk t(map,arcId,disk);
    require(t.house.cabins.size()==56&&t.house.storeys.size()==65,"building program");
    require(t.house.bunks.size()>=340&&t.house.taps.size()>=340,"rooms");
    logMessage("Grid: %.3f, %.3f, %.3f",t.origin.x,t.origin.y,t.origin.z);
    string mode=argc>2?argv[2]:"all";
    if(mode=="all"||mode=="paths")inspection::arc::Audit(t).tour();
    if(mode=="all"||mode=="lifts")transit(t);
    if(mode=="all"||mode=="stairs"){
        stairs(t,stairLeft,true);
        stairs(t,stairRight,false);
    }
    if(mode=="all"||mode=="belts")escalators(t);
    fs::remove(dir/"strand.sav");fs::remove(dir);
    logMessage("Arcade simulation: %s tests complete (%d ticks)",mode.c_str(),t.steps);
    return 0;
}catch(const std::exception& e){logMessage("Failed: %s",e.what());return 1;}
