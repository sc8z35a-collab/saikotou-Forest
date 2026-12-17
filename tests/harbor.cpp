#include "host.hpp"
#include "simulation.hpp"
#include <filesystem>
using namespace isle;
namespace fs=std::filesystem;
int main(int argc,char** argv)try{
    require(argc==2,"harbor OUTPUT");
    auto path=fs::path(argv[1])/"harbor";fs::create_directories(path);
    Storage disk=localDisk(path.string());
    Island map;map.build(disk);
    require(map.itemCount==7995,"persistent IDs shifted");
    Simulation sim;sim.init(map,disk,false);sim.restart(false);sim.overlay=0;
    constexpr float dt=1.f/60.f;
    int total=0;
    auto& nav=sim.save.navigation;
    auto go=[&](vec2 aim,bool sea=false){
        int n=210+int(116*distance(plane(sim.player()),aim));
        while(n-->0){
            vec3 old=sim.player();vec2 dir=aim-plane(old);
            if(length(dir)<.034f)break;
            sim.save.yaw=atan(dir.x,-dir.y);
            sim.moveAxis=vec2(0,-clamp(length(dir)*1.64f,.171f,.63f));
            sim.clock+=dt;sim.navigate(dt);sim.walkStep(dt);total++;
            if(length(sim.player()-old)>.401f&&!sea)throw std::runtime_error("deck discontinuity");
            if(!sea&&sim.inWater)throw std::runtime_error("fell into water");
            if(total%123==0)require(distance(sim.follow().eye,sim.player())<4.7f,"camera jumped");
        }
        if(n<0){
            vec3 p=sim.player();
            logMessage("Stopped at %.3f %.3f %.3f aiming for %.3f %.3f",p.x,p.y,p.z,aim.x,aim.y);
            vec2 test=plane(p)+safe2(aim-plane(p))*.049f;
            float y=map.ground(test,p.y,jumpStep,nullptr,&nav);
            for(auto& h:map.fleet){
                auto disp=nav.offset(h.site.variant);
                vec2 q=disp.local(test);
                if(!h.near(q))continue;
                float b=y-disp.delta.y+.022f;
                for(auto& r:h.walls)if(r.intersects(q,b,1.707f,.268f))
                    logMessage("Hull %d contact (%.2f %.2f %.2f) (%.2f %.2f %.2f)",h.site.variant,r.lo.x,r.lo.y,r.lo.z,r.hi.x,r.hi.y,r.hi.z);
                for(auto& r:h.rails)if(r.blocks(q,b,1.707f,.268f))
                    logMessage("Hull %d rail (%.2f %.2f) (%.2f %.2f)",h.site.variant,r.start.x,r.start.y,r.edge.x,r.edge.y);
            }
            throw std::runtime_error("route obstructed");
        }
    };
    auto atRest=[&](){
        sim.moveAxis=vec2(0);
        for(int j=0;j<52;++j)sim.step(dt);
        sim.makeFrame();
    };
    auto saveCheck=[&](){
        require(sim.store(),"save failed");
        Simulation fresh;fresh.init(map,disk);
        require(distance(fresh.player(),sim.player())<.0001f&&fresh.inWater==sim.inWater&&
            fresh.inCover==sim.inCover&&fresh.save.navigation.center==nav.center&&
            fresh.save.navigation.yaw==nav.yaw&&fresh.save.navigation.altitude==nav.altitude,
            "pose after restore");
        auto pos=fresh.player();
        fresh.step(dt);
        require(distance(pos,fresh.player())<.276f,"resume jump");
    };
    for(int id:{quayId,dragonId}){
        auto& v=map.fleet[id];
        vec3 lo(3000),hi(-3000);
        int count=0;
        for(auto b:{&v.geo.solid,&v.glass,&v.cabin}){
            count+=b->indices.size()/3;
            for(auto& p:b->vertices){
                require(std::isfinite(length(p.p)+length(p.uv))&&abs(length(p.n)-1)<.002f,"invalid normals");
                lo=min(lo,p.p);hi=max(hi,p.p);
            }
            for(auto k:b->indices)require(k<b->vertices.size(),"bad mesh index");
        }
        auto d=hi-lo;
        logMessage("Hull %d: %d triangles length %.3f beam %.3f height %.3f",id,count,d.z,d.x,d.y);
    }
    sim.save.position=map.land.point({225,1309.44f});sim.camBase=sim.player().y;
    go({225,1318});go({225,1343.3f});
    require(sim.beneathRoof(),"no waiting shed");
    go(quayCenter);
    for(int i:{2,4,1,7,8,9,3,5,10,6,11}){
        auto b=berthAt(i);
        vec2 crossway(b.finger(),quayCenter.y);
        vec2 walkway(crossway.x,b.center.y+b.door);
        go(crossway);go(walkway);
        go({b.center.x+.16f*b.side,walkway.y});
        atRest();
        require(sim.beneathRoof(),"entry did not reach cabin");
        float y=sim.player().y;
        float localFloor=map.ground(plane(sim.player()),pontoon);
        require(abs(localFloor-pontoon)<.056f,"threshold too high");
        for(int j=0;j<95;j++)sim.step(dt);
        require(abs(sim.player().y-localFloor-nav.heave[i])<.006f,"deck heave and player disagree");
        require(abs(y-sim.player().y)>.00002f,"no heave");
        saveCheck();
        go(walkway);go(crossway);
        logMessage("Berth %d: entered, floated, saved, disembarked",i);
    }
    go(dragonPier+vec2(-2.24f,0));go(dragonPier+vec2(-2.014f,.966f));
    auto ship=[&](float x,float z){go(dragonPier+vec2(x,z));};
    ship(0,1.1f);ship(0,-4.664f);ship(1.627f,-4.664f);
    ship(1.627f,-.237f);ship(1.486f,.818f);ship(0,.881f);ship(0,3.514f);
    atRest();require(sim.inCover&&!sim.inWater&&abs(sim.player().y+1.54f-nav.swell)<.007f,"hold flooded");
    saveCheck();
    ship(0,.853f);ship(1.619f,.853f);ship(1.619f,-4.68f);
    ship(0,-4.68f);ship(0,1.05f);ship(1.528f,1.1f);ship(1.51f,2.649f);
    sim.save.yaw=isle::pi;sim.save.pitch=-.136f;atRest();
    auto command=[&](vec2 target){
        sim.touch(0,9,target.x,target.y);sim.touch(1,9,target.x,target.y);
    };
    auto startPilot=[&](){
        vec3 p=sim.frame.view.screen(nav.offset(dragonId).global(lift(dragonPier)+helm));
        require(p.z>0&&p.x>0&&p.x<1&&p.y>0&&p.y<1,"wheel off screen");
        command(vec2(p));require(sim.flight.pilot,"wheel did not respond");
    };
    startPilot();
    auto run=[&](int n,vec2 stick){
        sim.moveAxis=stick;
        while(n--){
            vec3 p=sim.player();
            sim.step(dt);total++;
            require(nav.valid()&&distance(p,sim.player())<1.034f,"flight discontinuity");
            vec3 local=nav.offset(dragonId).local(sim.player())-lift(dragonPier);
            require(length(local-sim.flight.rider)<.001f,"rider slid");
            if(n%41==0)require(std::isfinite(length(sim.sailing().eye)),"bad chase");
        }
    };
    run(281,{0,-1});
    require(nav.center.y>1403.f&&nav.altitude==0,"failed to sail");
    logMessage("Water %.2f %.2f, %.1f m/s",nav.center.x,nav.center.y,sim.flight.thrust);
    command({.81f,.17f});
    run(301,{.88f,-.36f});run(368,{0,-1});

    logMessage("Air %.2f %.2f, %.1f m/s, altitude %.1f",nav.center.x,nav.center.y,sim.flight.thrust,nav.altitude);
    require(nav.altitude>=41.f&&distance(nav.center,dragonPier)>89.f,"failed to fly");
    saveCheck();
    sim.touch(0,9,.681f,.493f);run(38,{0,0});sim.touch(1,9,.681f,.493f);
    require(sim.flight.home,"return not engaged");
    for(int j=0;j<4000&&sim.flight.home;j++)run(1,{0,0});
    require(!sim.flight.home&&distance(nav.center,dragonPier)<.013f&&nav.altitude<.017f&&abs(nav.yaw)<.011f,"did not remoor");
    run(125,{0,0});command({.7f,.46f});
    require(!sim.flight.pilot,"cannot leave wheel");
    ship(1.51f,.971f);ship(-1.911f,.919f);ship(-1.976f,0);
    go(quayCenter);go({225,1338.519f});
    go({216,1338.52f},true);
    require(sim.inWater,"swim test failed");
    go({224.81f,1338.52f},true);
    require(!sim.inWater&&abs(sim.player().y-pontoon)<.03f,"swim stair return");
    go({225,1329});go({225,1310});
    require(!sim.inWater&&sim.player().y>1.3f,"back to shore");
    logMessage("Continuous quay, 11 ships, dry hold, water, sky, physical return and swim stairs: %d steps",total);
    return 0;
}catch(const std::exception& e){logMessage("Failed: %s",e.what());return 1;}
