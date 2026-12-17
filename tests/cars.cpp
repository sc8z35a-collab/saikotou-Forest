#include "host.hpp"
#include "audio.hpp"
#include <filesystem>

using namespace isle;
namespace fs=std::filesystem;
namespace {
void touch(Simulation& sim,vec2 p){
    require(p.x>.001f&&p.y>.001f&&p.x<.999f&&p.y<.999f,"car target outside display");
    sim.touch(0,7,p.x,p.y);sim.touch(1,7,p.x,p.y);
}
// Test-only pure-pursuit driver. The Android game receives no directions.
void road(Simulation& s,int id){
    auto path=id>=4?approachRoad(id):id==2?headlandTrack():id==3?viaductTrack():forestTrack();
    if(id==1)std::reverse(path.begin(),path.end());
    auto& spots=s.save.motors;
    if(id==1)path.resize(path.size()-25);
    int n=int(path.size()),i=0;
    float t=0,dist=0,fast=0,peak=0;
    for(int j=0;j<n;j++){
        Parking p{path[j],0};
        auto direction=path[min(n-1,j+3)]-path[max(0,j-3)];
        p.yaw=atan(direction.x,-direction.y);
        require(s.canPark(id,p),"blocked trail at "+std::to_string(p.center.x)+", "+std::to_string(p.center.y));
    }
    int stall=0;
    while(i<n-5&&t<150){
        auto& spot=spots[id];
        vec2 pos=spot.center;
        while(i<n-1&&length(pos-path[i])>=length(pos-path[i+1]))i++;
        vec2 rear=pos-plane(forward(spot.yaw))*cars[id].rear;
        vec2 target=path[min(n-1,i+10)];
        vec2 dir=target-rear;
        float angle=angleDiff(spot.yaw,atan(dir.x,-dir.y));
        float wish=atan(2*(cars[id].rear-cars[id].front)*sin(angle)/max(.1f,length(dir)));
        float steering=clamp(wish/mix(.62f,.31f,ramp(3,cars[id].topSpeed,abs(s.drive.speed))),-.9f,.9f);
        float throttle=min(.54f,sqrt(1-steering*steering));
        s.moveAxis={steering,-throttle};
        s.advance(1.f/30.f);t+=1.f/30.f;
        dist+=length(spot.center-pos);fast=max(fast,s.drive.speed);
        peak=max(peak,distance(spot.center,path[i]));
        if(abs(s.drive.speed)<.01f)stall++;else stall=0;
        if(stall>15){
            logMessage("Stalled at %.2f %.2f heading %.2f looking for %.1f %.1f, station %d",pos.x,pos.y,spot.yaw,target.x,target.y,i);
            break;
        }
    }
    logMessage("Vehicle %d reached station %d of %d after %.2fm at up to %.2fm/s (offset %.2fm)",id,i,n,dist,fast,peak);
    require(i>=n-5&&dist>37.f&&fast>5.5f,"vehicle stranded on trail");
    require(s.driving()&&!s.inWater&&s.save.vitals.health>.92f,"trail crash");
}
void inspect(const Batch& b){
    require(b.indices.size()%3==0,"incomplete triangle");
    for(auto i:b.indices)require(i<b.vertices.size(),"invalid vehicle index");
    for(auto& v:b.vertices){
        require(std::isfinite(length(v.p))&&std::isfinite(length(v.uv))&&
            abs(length(v.n)-1)<.001f,"bad vehicle vertex");
        require(abs(v.p.x)<1.25f&&abs(v.p.y)<1.45f&&abs(v.p.z)<2.51f,"unexpected body bounds");
    }
}
}
int main(int argc,char** argv)try{
    const fs::path path=fs::path(argc>1?argv[1]:".build")/("garage-"+std::to_string(uint64_t(now()*1e6)));
    require(fs::create_directories(path),"test folder");
    Storage disk=localDisk(path.string());
    Island island;island.build(disk);
    for(int id=0;id<int(cars.size());id++){
        size_t last=190000;
        for(bool lod:{false,true}){
            auto m=makeCar(id,lod);
            for(Batch* part:{&m.coach,&m.windows,&m.wheel,&m.driver,&m.helm,&m.lamps})inspect(*part);
            size_t count=(m.coach.indices.size()+m.windows.indices.size()+m.wheel.indices.size()*4+
                          m.driver.indices.size()+m.helm.indices.size()+m.lamps.indices.size())/3;
            require(count<last&&count>3000,"vehicle LOD");
            require(!m.windows.indices.empty()&&!m.wheel.indices.empty(),"glass and wheels");
            require(m.lamps.indices.empty()==(id!=0),"retractable lights belong to coupe");
            logMessage("Vehicle %d, LOD %d, %zu triangles",id,int(lod),count);last=count;
        }
        Simulation sim;
        sim.init(island,disk,false);sim.restart(false);sim.overlay=0;
        auto start=parking[id];
        auto& land=island.land;
        require(sim.canPark(id,start),"initial parking obstructed");
        require(!sim.canPark(id,parking[id^1]),"cars overlap");
        require(!sim.canPark(id,Parking{{2,1501},0}),"vehicle in the ocean");
        require(!sim.canPark(id,Parking{sites[0].center,0}),"parked through floor");
        sim.save.position=land.point(start.center-plane(lateral(start.yaw))*2.34f);
        sim.camBase=sim.player().y;sim.save.heading=sim.save.yaw=start.yaw+isle::pi*.5f;
        sim.save.pitch=-.144f;
        sim.makeFrame();
        auto carPoint=sim.frame.vehicles[id].point({-.71f,.698f,-.24f});
        auto tap=vec2(sim.frame.view.screen(carPoint));
        touch(sim,tap);require(sim.save.seat==id,"touch to board");
        sim.advance(.84f);sim.makeFrame();
        require(sim.frame.actor==nullptr&&sim.frame.vehicles[id].running,"seated, no duplicate actor");
        require(!sim.inventory&&sim.frame.pack.open==0&&sim.inCover,"no instruction overlay");
        if(id==0)require(sim.frame.vehicles[id].pods<.01f,"close lamp pods in daylight");
        sim.save.solar=22.1f;sim.advance(.78f);sim.makeFrame();
        require(sim.frame.vehicles[id].lights&&sim.frame.vehicles[id].pods>.98f,"night driving lights");
        require(sim.frame.headlamp.w>1.f,"no light throw");
        for(bool cabin:{true,false}){
            sim.touch(0,3,.678f,.39f);sim.advance(.59f);sim.touch(1,3,.678f,.39f);
            sim.makeFrame();
            require(sim.save.seat==id&&sim.drive.cockpit==cabin,"held camera control must not exit");
            auto& pose=sim.frame.vehicles[id];
            require(pose.cockpit==cabin,"driver camera toggle");
            if(cabin)require(distance(sim.frame.view.eye,pose.point(cars[id].eye))<.004f,"driver offset");
        }
        for(bool cabin:{true,false}){
            sim.touch(0,3,.692f,.38f);
            sim.touch(5,3,.692f,.38f);
            require(sim.save.seat==id&&sim.drive.cockpit==cabin,"Android long press between frames");
        }
        float hunger=sim.save.vitals.eating;
        sim.touch(0,1,.214f,.753f);sim.touch(2,1,.25f,.52f);
        sim.advance(.82f);sim.makeFrame();
        require(sim.drive.speed>2&&distance(plane(sim.player()),start.center)>1.f,"accelerate");
        require(abs(angleDiff(start.yaw,sim.save.heading))>.023f,"steering");
        require(sim.drive.spin!=0&&sim.save.vitals.eating<hunger,"moving tyres and real survival clock");
        sim.touch(0,2,.791f,.443f);sim.touch(2,2,.692f,.516f);sim.touch(1,2,.692f,.516f);
        require(abs(angleDiff(sim.save.yaw,sim.save.heading))>.21f,"free orbit");
        sim.touch(1,1,.25f,.52f);sim.advance(1.12f);sim.makeFrame();
        require(abs(sim.drive.speed)<.03f,"coast to rest");
        sim.touch(0,1,.253f,.55f);sim.touch(2,1,.253f,.767f);
        sim.advance(.37f);sim.makeFrame();
        require(sim.drive.speed<0&&sim.frame.vehicles[id].reversing,"reverse");
        require(sim.store(),"save vehicle");
        Simulation loaded;loaded.init(island,disk);
        require(loaded.save.seat==id&&loaded.drive.speed==0&&
            distance(loaded.player(),sim.player())<.015f,"resume stopped in seat");
        touch(loaded,{.5f,.59f});loaded.advance(.5f);loaded.makeFrame();
        require(!loaded.driving()&&!loaded.inCover&&loaded.frame.actor,"exit vehicle");
        require(!loaded.carBlocks(plane(loaded.player()),loaded.player().y,1.7f,.28f),"driver exit obstructed");
        auto park=loaded.save.motors[id];
        require(loaded.carBlocks(park.center,land.at(park.center),1.7f,.28f),"pass through parked body");
        require(loaded.store(),"save parking");
        Simulation after;after.init(island,disk);
        require(!after.driving()&&after.save.motors[id].center==park.center,"parked car moved on resume");
        sim.restart(false);sim.save.seat=id;sim.inCover=true;
        sim.save.position=land.point(start.center);sim.save.yaw=sim.save.heading=start.yaw;
        road(sim,id);
        logMessage("Vehicle %d: board / drive / steer / reverse / save / dismount passed",id);
    }
    // Construct a 1.0 save whose player stands inside a new parking spot.
    const auto& land=island.land;
    Expedition legacy;
    legacy.position=island.land.point(parking[0].center);legacy.stock[Water]=3;
    constexpr uint32_t size=offsetof(Expedition,motors);
    auto writeV5=[&](){
        Bytes data(size+island.itemCount*sizeof(float),0);
        std::memcpy(data.data(),&legacy,size);
        float clock=720.f;
        std::memcpy(data.data()+size+575*sizeof(float),&clock,sizeof(float));
        uint32_t header[]={0x54534f46U,5,size,uint32_t(island.itemCount),uint32_t(crc32(0,data.data(),data.size()))};
        std::ofstream stream(path/"strand.sav",std::ios::binary);
        stream.write((char*)header,sizeof(header));stream.write((char*)data.data(),data.size());
    };
    writeV5();
    Simulation upgrade;upgrade.init(island,disk);
    require(upgrade.ready()&&upgrade.save.stock[Water]==3&&upgrade.player()==legacy.position,"upgrade inventory");
    require(!upgrade.carBlocks(plane(legacy.position),legacy.position.y,1.69f,.271f),"upgrade parked on survivor");
    require(upgrade.canPark(0,upgrade.save.motors[0]),"upgrade invalid parking");
    legacy.position=lift(ravine,18.45f);
    legacy.huts[0]={legacy.position,.94f,1};
    legacy.camps[0]={lift(ravine+vec2(5,0),18.5f),257.f,1};
    writeV5();
    Simulation migrated;migrated.init(island,disk);
    auto& hut=migrated.save.huts[0];
    auto& fire=migrated.save.camps[0];
    require(migrated.ready()&&migrated.gone.at(575)==720.f,"legacy regrowth clock");
    require(hut.built&&migrated.currentShelter()==0&&distance(migrated.player(),hut.center)<.001f,"occupied hut moved without player");
    require(land.depth(plane(hut.center))<-.27f&&distance(plane(hut.center),ravine)<76.f&&migrated.fitShelter(hut,true),"hut stranded in inlet");
    require(fire.built&&fire.fuel==257.f&&land.depth(plane(fire.place))<-.26f&&
        abs(land.at(plane(fire.place))+.028f-fire.place.y)<.002f,"legacy campfire drift");
    legacy.huts[0]={};legacy.camps[0]={};
    writeV5();
    Simulation recovered;recovered.init(island,disk);
    require(recovered.ready()&&!recovered.inWater&&land.depth(plane(recovered.player()))<-.21f&&
        distance(plane(recovered.player()),ravine)<76.f,"legacy player on lost ground");
    require(!island.blocked(plane(recovered.player()),recovered.player().y+.024f,1.7f,.27f),"legacy player in new obstruction");
    logMessage("v5 parking, gorge, hut, campfire and regrowth migration passed");
    // Save v6 and v7 were written before the garage doubled. Author
    // fixtures in the historical layout, independently of the new struct.
    auto compact=[&](uint32_t version,int seat,vec3 p,lab::LiftState car=lab::LiftState{}){
        const uint32_t size=version==7?464:432;
        Bytes data(size+island.itemCount*sizeof(float),0);
        Expedition old;
        old.stock[Water]=3;old.stock[Fruit]=2;old.position=p;old.solar=21.416f;
        old.motors[2].center+=vec2(.42f,-.17f);
        std::memcpy(data.data(),&old,428);
        std::memcpy(data.data()+428,&seat,4);
        if(version==7)std::memcpy(data.data()+432,&car,32);
        float respawn=167.1875f;
        std::memcpy(data.data()+size+575*sizeof(float),&respawn,sizeof(float));
        uint32_t header[]={0x54534f46U,version,size,uint32_t(island.itemCount),uint32_t(crc32(0,data.data(),data.size()))};
        std::ofstream stream(path/"strand.sav",std::ios::binary);
        stream.write((char*)header,sizeof(header));stream.write((char*)data.data(),data.size());
        require(bool(stream),"write legacy save");
    };
    for(int v:{6,7}){
        compact(v,2,land.point(parking[2].center));
        Simulation riding;riding.init(island,disk);
        require(riding.ready()&&riding.save.seat==2&&riding.save.stock[Water]==3&&
            riding.save.stock[Fruit]==2&&riding.gone.at(575)==167.1875f,"v6/7 lengths or item slots");
        require(riding.save.motors[2].center==parking[2].center+vec2(.42f,-.17f)&&
            riding.player()==land.point(riding.save.motors[2].center),"resume at old wheel");
        for(int i=4;i<8;++i)require(riding.save.motors[i].center==parking[i].center&&
            riding.canPark(i,riding.save.motors[i]),"legacy read consumed new parking slot");
        compact(v,-1,land.point(parking[6].center));
        Simulation walking;walking.init(island,disk);
        require(walking.ready()&&!walking.driving()&&walking.save.stock[Water]==3&&
            !walking.carBlocks(plane(walking.player()),walking.player().y,1.74f,.301f),"new parking on old player");
        compact(v,5,land.point(parking[5].center));
        require(!walking.restore(),"nonexistent v6/v7 driver accepted");
    }
    lab::LiftState cabin;
    cabin.position=27.5f;cabin.phase=9.5f;cabin.stage=2;cabin.aperture=0;cabin.velocity=-lab::LiftState::rate;
    compact(7,-1,lift(lab::well,cabin.floor()),cabin);
    Simulation liftRide;liftRide.init(island,disk);
    require(liftRide.ready()&&liftRide.save.lift.phase==9.5f&&liftRide.save.lift.stage==2&&
            liftRide.player().y==cabin.floor()&&!liftRide.inWater,"v7 moving lift restored incorrectly");
    for(int n=0;n<720;++n){
        liftRide.advance(1.f/60.f);
        require(abs(liftRide.player().y-liftRide.save.lift.floor())<.019f,"legacy rider left the lift");
    }
    require(liftRide.save.lift.bottom()&&liftRide.save.lift.aperture>.99f&&
            abs(liftRide.player().y+42)<.019f,"legacy rider stranded");
    require(liftRide.store()&&liftRide.restore()&&liftRide.save.lift.bottom(),"resave v7 into current layout");
    logMessage("v6/v7 seated and walking saves, 8 parking records, invalid seats, lift at -14.5 to -42 passed");
    fs::remove(path/"strand.sav");fs::remove(path);
    logMessage("Vehicle regression suite passed");
    return 0;
}catch(const std::exception& e){logMessage("Failed: %s",e.what());return 1;}
