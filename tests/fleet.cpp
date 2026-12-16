#include "host.hpp"
#include "simulation.hpp"
#include <filesystem>
using namespace isle;
namespace fs=std::filesystem;
int main(int argc,char** argv)try{
    require(argc==2,"fleet OUTPUT");
    auto path=fs::path(argv[1])/"on-board";
    fs::create_directories(path);
    auto disk=localDisk(path.string());
    Island map;map.build(disk);
    Simulation sim;sim.init(map,disk,false);
    int steps=0;
    for(int i=0;i<firstCivil;i++){
        auto& hull=map.fleet[i];
        vec3 origin=lift(hull.site.center,hull.base);
        auto triangles=[](auto& b){return b.indices.size()/3;};
        require(!hull.roof.empty()&&hull.walls.size()>10&&hull.floors.size()>4,"incomplete flight or marine deck");
        for(auto* batch:{&hull.geo.solid,&hull.cabin,&hull.glass}){
            require(!batch->vertices.empty()&&!batch->indices.empty(),"absent geometry");
            for(const auto& v:batch->vertices)require(std::isfinite(length(v.p))&&std::isfinite(length(v.uv))&&
                abs(length(v.n)-1.f)<.0015f,"invalid hull data");
            for(auto index:batch->indices)require(index<batch->vertices.size(),"vessel index overflow");
        }
        for(auto& v:hull.cabin.vertices){
            vec3 p=v.p-origin;
            if(i>0)require(abs(p.x)<2.094f&&abs(p.z)<.5f*launchLength[i-1]&&p.y>.363f&&p.y<3.492f,
                           "interior protrudes outside spacecraft "+std::to_string(i));
            else require(abs(p.x)<4.58f&&p.z>0&&p.z<43.84f&&p.y>.584f&&p.y<12.37f,"furniture outside yacht");
        }
        logMessage("Vessel %d: %zu exterior, %zu glazing, %zu cabin triangles; %zu decks, %zu barriers, %zu beds",
            i,triangles(hull.geo.solid),triangles(hull.glass),triangles(hull.cabin),hull.floors.size(),hull.walls.size(),hull.bunks.size());
        // Start on shore for the yacht, on the pontoon for each launch. Every subsequent position must
        // come from normal walking, including reversals and stair descents.
        float side=i==2?-1.f:1.f,door=i==1?-.137f:i==2?.044f:-.219f;
        sim.restart(false);sim.overlay=0;
        vec2 begin=hull.site.center+(i?vec2(side*5.721f,door):vec2(0,-34.f));
        sim.save.position=i?lift(begin,pontoon):map.land.point(begin);sim.camBase=sim.player().y;
        auto go=[&](float x,float z,float height=-1.f){
            vec2 destination=hull.site.center+vec2(x,z);
            int count=160+int(105*distance(plane(sim.player()),destination));
            while(count-->0){
                auto old=sim.player();
                auto dir=destination-plane(old);
                if(length(dir)<.057f)break;
                sim.save.yaw=atan(dir.x,-dir.y);
                sim.moveAxis=vec2(0,-clamp(length(dir)*1.75f,.269f,.59f));
                sim.walkStep(1.f/60.f);
                ++steps;
                require(length(sim.player()-old)<.396f,"discontinuous boarding");
                require(!sim.inWater&&sim.save.vitals.health>.995f,"fell from walkway");
                if(steps%36==0){
                    auto v=sim.follow();
                    require(length(v.eye-sim.player())<4.8f&&std::isfinite(length(v.eye)),"invalid vessel camera");
                }
            }
            vec3 p=sim.player()-origin;
            if(count<=0||(height>0&&abs(p.y-height)>.092f)){
                logMessage("Vessel %d blocked at (%.3f, %.3f, %.3f), goal (%.2f, %.2f, %.2f)",i,p.x,p.y,p.z,x,height,z);
                throw std::runtime_error("incomplete cabin walk");
            }
        };
        auto resume=[&](){
            require(sim.inCover&&sim.beneathRoof(),"no cabin shelter");
            sim.storm=.98f;sim.makeFrame();
            require(sim.frame.shelterCount>0&&sim.frame.shelterCount<=Frame::maxRoofs,"rain through roof");
            require(sim.store(),"save on board");
            Simulation other;other.init(map,disk);
            require(other.inCover&&!other.inWater&&other.ready()&&other.player()==sim.player()&&!other.driving(),
                    "resume left cabin or triggered swimming");
        };
        // Look toward a real bunk and tap its screen projection through
        // the normal touch path. The clock advances while the feet stay put.
        auto sleepAboard=[&](){
            vec3 start=sim.player(),target{};
            float nearest=99.f;
            for(auto bed:hull.bunks){
                float d=distance(start+up*.58f,bed);
                if(d<nearest){nearest=d;target=bed;}
            }
            require(nearest<2.28f,"berth out of reach");
            vec3 dir=target-start;
            sim.save.yaw=atan(dir.x,-dir.z);
            sim.save.pitch=-.293f;sim.moveAxis=vec2(0);
            sim.makeFrame();
            vec3 tap=sim.frame.view.screen(target);
            require(tap.z>0&&tap.x>.01f&&tap.x<.99f&&tap.y>.01f&&tap.y<.99f,"bed out of view");
            sim.touch(0,1,tap.x,tap.y);sim.touch(1,1,tap.x,tap.y);
            require(sim.rest>2.5f,"bed tap ignored");
            float before=sim.save.solar;
            for(int i=0;i<162;i++)sim.advance(1.f/60.f);
            require(sim.rest==0.f&&abs(sim.save.solar-before-5.5f)<.01f&&distance(start,sim.player())<.04f,
                "rest left berth");
            logMessage("Vessel %d bunk touch, rest and wake passed",i);
        };
        if(!i){
            go(0,-2.8f,.869f);go(0,.983f,aftDeck);go(0,7.883f,aftDeck);resume();
            go(-.67f,9.52f);go(-.67f,14.066f);go(-.39f,16.757f);go(-.39f,22.108f);
            go(-.67f,25.38f);go(-.67f,32.191f);go(0,32.74f,aftDeck);
            require(hull.bunks.size()>=5,"missing staterooms");sleepAboard();
            go(-.67f,31.831f);go(-.67f,27.149f);go(-.67f,16.685f);
            go(-.67f,16.216f);go(-.12f,16.216f);go(1.341f,16.216f);
            for(float h:{mainDeck,pilotDeck,sunDeck}){
                go(1.341f,21.862f,h);
                if(h==pilotDeck){
                    go(.04f,22.717f);go(.04f,24.768f,h);resume();go(.04f,22.717f);
                }
                if(h<sunDeck){
                    go(-.176f,21.855f);go(-.176f,15.368f,h);
                    if(h==mainDeck){
                        go(.16f,11.427f,h);resume();go(.16f,15.166f,h);
                    }
                    go(1.341f,15.377f,h);
                }
            }
            go(.044f,22.364f);go(.044f,25.272f,sunDeck);go(.044f,22.241f);
            for(float h:{pilotDeck,mainDeck}){
                go(1.341f,21.966f);go(1.341f,15.462f,h);
                if(h==pilotDeck){
                    go(-.176f,15.462f);go(-.176f,21.966f);
                }
            }
            go(.146f,15.311f);go(.136f,9.608f,mainDeck);
            go(.3f,7.064f);go(3.131f,6.972f,mainDeck);
            go(3.131f,1.687f,aftDeck);go(2.973f,.978f);go(0,.978f);
            go(0,-31.36f);go(0,-34.f);
        }else{
            float height=i==2?.719f:.674f;
            go(side*4.274f,door);go(side*1.47f,door,height);go(0,door,height);resume();
            if(i==2){
                go(.159f,-1.426f);go(.159f,-3.145f,height);go(.159f,-1.876f);
                go(0,door);go(.822f,.577f);go(.822f,1.304f,height);go(.822f,.577f);
            }else{
                go(.172f,-1.439f);go(.172f,i==1?-3.806f:-2.926f,height);
                if(i==3){require(hull.bunks.size()==1,"missing bunk");sleepAboard();}
                go(0,-.342f);go(0,1.199f);go(0,2.126f,height);go(0,.74f);
            }
            go(0,door);go(side*1.47f,door,height);go(side*5.642f,door);
            require(abs(sim.player().y-pontoon)<.035f,"missed landing");
        }
        require(!sim.beneathRoof(),"could not leave vessel");
        logMessage("Vessel %d continuous round trip, precipitation and save passed",i);
    }
    fs::remove(path/"strand.sav");fs::remove(path);
    logMessage("Walked four vessels in %d continuous simulation steps",steps);
    return 0;
}catch(const std::exception& e){logMessage("Failed: %s",e.what());return 1;}
