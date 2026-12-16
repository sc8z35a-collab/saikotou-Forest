#include "host.hpp"
#include "simulation.hpp"
#include <filesystem>
using namespace isle;
namespace fs=std::filesystem;
int main(int argc,char** argv)try{
    auto dir=fs::path(argc>1?argv[1]:".build")/("wander-"+std::to_string(uint64_t(now()*1e6)));
    require(fs::create_directories(dir),"save directory");
    Storage disk=localDisk(dir.string());
    Island map;map.build(disk);
    Simulation game;game.init(map,disk,false);game.restart(false);
    auto& a=game.save.apple;
    ringo::Pose pose;
    ringo::State stand;
    stand.feet=map.land.point(strand);
    ringo::articulate(pose,stand,map,0,0);
    for(bool far:{false,true}){
        Batch mesh=ringo::body(far);
        vec3 lo(1.e6f),hi(-1.e6f);
        std::array<bool,ringo::JointCount> parts{};
        for(auto k:mesh.indices)require(k<mesh.vertices.size(),"triangle index");
        for(auto v:mesh.vertices){
            require(v.tint.a<int(parts.size()),"joint id");
            parts[v.tint.a]=true;
            auto p=vec3(pose.joint[v.tint.a]*vec4(v.p,1))-stand.feet;
            require(std::isfinite(length(p))&&abs(length(v.n)-1)<.002f,"joint mesh finite");
            lo=min(lo,p);hi=max(hi,p);
        }
        for(bool assigned:parts)require(assigned,"missing limb");
        logMessage("%s robot: %zu triangles, %.3f m tall (%.3f to %.3f), %.3f m across",
            far?"far":"near",mesh.indices.size()/3,hi.y-lo.y,lo.y,hi.y,hi.x-lo.x);
        require(abs(hi.y-1.70f)<.023f&&abs(lo.y)<.021f&&hi.x-lo.x<.705f,"human scale");
    }
    vec2 lo=plane(a.feet),hi=lo;
    int stops=0;
    float lengthWalked=0,stuck=0,longWait=0;
    game.save.position=map.land.point({-33,1086});
    double start=now();
    for(int j=0;j<36000;j++){
        vec3 from=a.feet;
        int mark=a.destination;
        game.clock+=1.f/30;
        game.patrol.tick(game,1.f/30);
        if(mark!=a.destination)++stops;
        float stride=distance(from,a.feet);
        stuck=stride<.0001f?stuck+1.f/30:0;
        longWait=max(longWait,stuck);
        require(stride<.068f&&a.valid(),"motion discontinuity");
        lengthWalked+=stride;
        lo=min(lo,plane(a.feet));hi=max(hi,plane(a.feet));
        require(abs(map.land.at(plane(a.feet))-a.feet.y)<.001f,"walking on ground");
        require(!map.blocked(plane(a.feet),a.feet.y+.016f,1.68f,.31f),"walking through solid");
        if(j%120==0){
            ringo::articulate(pose,a,map,game.clock,1);
            for(auto& m:pose.joint)require(abs(determinant(m)-1.f)<.001f,"bone transform");
        }
        if(j==1313){
            require(game.store(),"save");
            Simulation restored;restored.init(map,disk,true);
            require(restored.save.apple.feet==a.feet&&restored.save.apple.cycle==a.cycle&&
                    restored.save.apple.destination==a.destination,"wanderer persistence");
        }
    }
    logMessage("1200 s, %.2f m, %d stops, max stationary %.1f s, area %.1f..%.1f x %.1f..%.1f, cpu %.2f s",
        lengthWalked,stops,longWait,lo.x,hi.x,lo.y,hi.y,now()-start);
    require(stops>=34&&stops<76&&lengthWalked>860&&longWait<10&&hi.x-lo.x>174,"tour missed");
    game.restart(false);
    game.save.position=a.feet+forward(a.yaw)*2.f;
    game.patrol.tick(game,.01f);
    require(a.gesture>2.8f,"greeting");
    for(int i=0;i<320;i++)game.patrol.tick(game,.01f);
    require(a.gesture==0&&a.cooldown>20.f,"no repetitive salute");
    logMessage("Gesture and restore passed");
    return 0;
}catch(const std::exception& e){logMessage("Walker error: %s",e.what());return 1;}
