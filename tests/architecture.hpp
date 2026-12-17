#pragma once
#include "host.hpp"
#include "simulation.hpp"
#include <filesystem>
#include <queue>

namespace isle::inspection {
struct Walk {
    const Island& map;
    const Vessel& house;
    vec3 origin;
    Simulation sim;
    int steps=0;
    static constexpr float dt=1.f/60.f;
    Walk(const Island& world,int id,const Storage& disk):map(world),house(world.fleet[id]),origin(lift(house.site.center,house.base)){
        sim.init(map,disk,false);sim.restart(false);sim.overlay=0;
        require(map.itemCount==7995,"save IDs shifted");
        size_t total=0;
        auto check=[&](const Batch& b){
            total+=b.indices.size()/3;
            for(auto p:b.vertices)require(std::isfinite(length(p.p)+length(p.uv))&&abs(length(p.n)-1.f)<.002f,"invalid geometry");
            for(auto j:b.indices)require(j<b.vertices.size(),"bad index");
        };
        check(house.geo.solid);check(house.glass);check(house.cabin);
        for(auto& b:house.storeys){check(b.interior);check(b.glass);}
        size_t fitted=0,copies=0;
        for(auto& b:house.pieces){
            check(b.mesh);check(b.glass);
            fitted+=(b.mesh.indices.size()+b.glass.indices.size())/3*b.poses.size();
            copies+=b.poses.size();
        }
        if(fitted)logMessage("Fittings: %zu unique models, %zu installations, %zu instanced triangles",house.pieces.size(),copies,fitted);
        for(auto& c:house.cabins){check(c.car);check(c.leaves[0]);check(c.leaves[1]);}
        logMessage("Site %d: %zu triangles, %zu beds, %zu taps, %zu floor plates, %zu walls, %zu rails, %zu lifts",
            id,total,house.bunks.size(),house.taps.size(),house.floors.size(),house.walls.size(),house.rails.size(),house.cabins.size());
    }
    void start(vec2 p){
        sim.save.position=map.land.point(plane(origin)+p);
        sim.camBase=sim.player().y;
    }
    vec3 local()const{return sim.player()-origin;}
    void tick(bool lifts=true){
        vec3 last=sim.player();
        sim.clock+=dt;if(lifts)sim.residenceStep(dt);
        sim.walkStep(dt);
        require(length(sim.player()-last)<.398f,"movement discontinuity");
        if(++steps%32==0)require(length(sim.follow().eye-sim.player())<4.8f,"invalid camera arm");
    }
    void settle(int n=40){
        sim.moveAxis=vec2(0);
        for(int i=0;i<n;i++)tick();
        sim.makeFrame();
    }
    void resume(){
        sim.makeFrame();require(sim.store(),"save failed");
        Simulation fresh;fresh.init(map,sim.disk);
        require(distance(fresh.player(),sim.player())<.0001f&&fresh.inWater==sim.inWater,"changed state after load");
        fresh.step(dt);require(distance(fresh.player(),sim.player())<.231f,"snapped after resume");
    }
    void diagnose(vec2 localTarget,float height){
        vec3 p=local();
        logMessage("Stopped at (%.3f %.3f %.3f), target (%.3f %.3f %.3f)",p.x,p.y,p.z,localTarget.x,height,localTarget.y);
        auto q=plane(sim.player())+.043f*safe2(localTarget-plane(p));
        float ground=map.ground(q,sim.player().y,jumpStep,nullptr,&sim.save.navigation);
        float y=ground+.024f;
        logMessage("Next surface %.3f",ground-origin.y);
        for(auto& w:house.walls)if(w.intersects(q,y,1.707f,.268f)){
            auto a=w.lo-origin,b=w.hi-origin;
            logMessage("Wall (%.3f %.3f %.3f) to (%.3f %.3f %.3f)",a.x,a.y,a.z,b.x,b.y,b.z);
        }
        for(auto& r:house.rails)if(r.blocks(q,y,1.707f,.268f)){
            auto a=r.start-plane(origin);
            logMessage("Rail %.3f %.3f to %.3f %.3f",a.x,a.y,a.x+r.edge.x,a.y+r.edge.y);
        }
    }
    void go(float x,float z,float height=-100.f){
        vec2 goal=vec2(x,z)+plane(origin);
        int n=290+int(94*distance(goal,plane(sim.player())));
        while(n-->0){
            vec2 dir=goal-plane(sim.player());
            if(length(dir)<.029f)break;
            sim.save.yaw=atan(dir.x,-dir.y);
            sim.moveAxis=vec2(0,-clamp(length(dir)*1.751f,.173f,.623f));
            tick();
        }
        if(n<=0||(height> -98&&abs(height-local().y)>.087f)){
            diagnose({x,z},height);
            throw std::runtime_error("walking route obstructed");
        }
    }
    void buttons(int id,int stop){
        auto& h=passenger[id];auto& state=sim.save.navigation.lifts[id];
        sim.save.yaw=0;sim.save.pitch=-.056f;settle(15);
        vec3 goal=lift(location(h),origin.y+state.y)+h.button(stop);
        vec3 p=sim.frame.view.screen(goal);
        if(!(p.x>.001f&&p.x<.999f&&p.y>.001f&&p.y<.999f&&p.z>0)){
            logMessage("Button off screen (%.3f %.3f %.3f)",p.x,p.y,p.z);
            throw std::runtime_error("button outside display");
        }
        sim.touch(0,7,p.x,p.y);sim.touch(1,7,p.x,p.y);
        require(state.target==stop,"wrong elevator button");
    }
    void ride(int id,int stop,bool automatic=false){
        auto& h=passenger[id];auto& l=sim.save.navigation.lifts[id];
        if(!automatic)buttons(id,stop);
        sim.moveAxis=vec2(0);
        for(int i=0;i<7200&&(l.phase||l.source!=stop);i++){
            tick();require(l.valid(h),"invalid lift");
            if(abs(l.y-local().y)>.021f){
                logMessage("At %.3f vs platform %.3f",local().y,l.y);
                throw std::runtime_error("unseated rider");
            }
            if(l.phase==2&&i==168)resume();
        }
        require(l.source==stop&&l.phase==0&&l.gap==1,"missed floor");
        require(abs(local().y-h.level(stop))<.025f,"lift levelling");
    }
};
} // namespace isle::inspection
