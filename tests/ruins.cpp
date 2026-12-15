#include "host.hpp"
#include "simulation.hpp"
using namespace isle;

int main()try{
    Island map;map.build(localDisk(""));
    Simulation sim;sim.init(map,localDisk(""),false);
    auto reset=[&](vec2 p){
        sim.restart(false);sim.overlay=0;
        sim.save.position=map.land.point(p);
        sim.camBase=sim.player().y;
    };
    auto walk=[&](vec2 p,float precision=.056f){
        float before=distance(plane(sim.player()),p);
        int frames=int(250+110*before);
        while(frames-->0){
            auto d=p-plane(sim.player());
            float gap=length(d);
            if(gap<precision)return;
            sim.save.yaw=atan(d.x,-d.y);
            sim.moveAxis=vec2(0,-clamp(gap*1.6f,.315f,.62f));
            sim.walkStep(1.f/60.f);
        }
        logMessage("At %.2f %.2f %.2f, goal %.2f %.2f",sim.player().x,sim.player().y,sim.player().z,p.x,p.y);
        throw std::runtime_error("Obstructed landmark");
    };
    for(auto& ruin:map.ruins){
        require(!ruin.walls.empty()&&!ruin.floors.empty(),"missing collision");
        for(auto batch:{&ruin.geo.solid,&ruin.geo.leaf}){
            require(batch->indices.size()>100&&!batch->vertices.empty(),"incomplete ruin");
            for(auto i:batch->indices)require(i<batch->vertices.size(),"index overflow");
            for(auto& v:batch->vertices)require(std::isfinite(length(v.p))&&
                std::isfinite(length(v.uv))&&abs(length(v.n)-1.f)<.003f,"ruin geometry");
        }
        logMessage("Ruin at %.0f %.0f has %zu triangles, %zu walls",ruin.site.center.x,ruin.site.center.y,
            (ruin.geo.solid.indices.size()+ruin.geo.leaf.indices.size())/3,ruin.walls.size());
    }
    for(Form type:{BrackenFan,Acorns,WoodCone,DriftRoot,Fungus,Berries}){
        int count=0;
        for(auto& cell:map.cells)for(auto& p:cell.props)if(p.type==type)++count;
        auto m=makeUnderstory(type,0),far=makeUnderstory(type,1);
        require(count>0&&m.solid.indices.size()>far.solid.indices.size(),"object LOD");
        for(auto& v:m.solid.vertices)require(std::isfinite(length(v.p))&&std::isfinite(length(v.uv))&&
            abs(length(v.n)-1.f)<.003f,"forest detail geometry");
        logMessage("Form %d: %d instances, %zu / %zu triangles",int(type),count,m.solid.indices.size()/3,far.solid.indices.size()/3);
    }
    reset(headland-vec2(0,20));
    walk(headland-vec2(0,8));
    require(abs(sim.player().y-keepFloor)<.11f,"keep stair");
    for(float s:{-1.f,1.f}){
        walk(headland+vec2(s*10.642f,-7));
        walk(headland+vec2(s*10.642f,2));
        require(abs(sim.player().y-keepFloor-.068f)<.012f,"gallery");
        walk(headland+vec2(s*10.642f,-7));
    }
    walk(headland-vec2(0,7));walk(headland-vec2(0,1.65f));
    auto spiral=[&](int i){
        vec2 p=headland+plane(forward(isle::tau*i/64.f))*1.63f;
        walk(p,.062f);
    };
    for(int i=1;i<=194;i++)spiral(i);
    require(abs(sim.player().y-keepFloor-13.65f)<.09f,"tower ascent");
    walk(headland+vec2(1.632f,-1.38f));
    for(int i=195;i>=0;--i)spiral(i);
    walk(headland-vec2(0,7));walk(headland-vec2(0,19.25f));
    require(abs(sim.player().y-keepFloor+2.714f)<.29f,"tower descent");
    require(sim.save.vitals.health>.997f,"fall damage on staircase");
    logMessage("Both wings and 78 spiral steps up and down passed");
    for(float sign:{-1.f,1.f}){
        float end=sign<0?18.f:27.f;
        reset(ravine+vec2(0,51.f*sign));
        walk(ravine+vec2(0,sign*(end+.78f)));
        require(abs(sim.player().y-bridgeTop)<.046f,"deck elevation");
        walk(ravine+vec2(0,sign*51.f));
    }
    require(map.land.depth(ravine)>1.5f,"dry ravine");
    require(map.ground(ravine,bridgeTop)<0,"invisible collision across collapsed bridge");
    reset(ravine+vec2(-8.f,0));sim.save.position.y=-1.24f;sim.inWater=true;sim.contact=false;
    walk(ravine+vec2(10.f,0));
    require(sim.inWater,"could not swim beneath the broken span");
    logMessage("North and south approaches, collapsed span and swim underneath passed");
    return 0;
}catch(const std::exception& e){logMessage("Failed: %s",e.what());return 1;}
