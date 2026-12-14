#include "host.hpp"
#include "audio.hpp"
#include <fstream>
#include <filesystem>

using namespace isle;
namespace fs=std::filesystem;
int main(int argc,char** argv)try{
    const fs::path saveFolder=fs::path(argc>1?argv[1]:".build")/("session-"+std::to_string(uint64_t(now()*1e6)));
    require(fs::create_directories(saveFolder),"test folder already exists");
    Storage disk=localDisk(saveFolder.string());
    Island island;island.build(disk);
    auto& relief=island.land;
    ivec2 lo{10000},hi{-10000};int area=0;
    for(int j=-1472;j<=1472;j++)for(int i=-576;i<=576;i++)if(relief.vertex(i,j)>0){
        lo=min(lo,ivec2(i,j));hi=max(hi,ivec2(i,j));++area;
    }
    logMessage("Land envelope %d x %d m, above-water samples %d",hi.x-lo.x,hi.y-lo.y,area);
    require(hi-lo==ivec2(1000,2800),"island size");
    require(island.blocked(wreck,.1f,1.69f,.25f),"solid wreck");
    for(int i=0;i<3;++i)
        require(island.blocked(wreck+crateOffset(i),.34f,1.7f,.25f),"solid cargo");
    require(!island.blocked(strand,relief.at(strand),1.7f,.24f),"free starting sand");
    require(island.camera(lift(wreck,1.f)+vec3(-2,0,4),lift(wreck,1.f)).z>wreck.y+.46f,"wreck camera");
    Simulation g;g.init(island,disk,false);
    auto frames=[&](float seconds){
        int n=std::max(1,int(ceil(seconds*60)));for(int i=0;i<n;i++)g.advance(seconds/n);
    };
    auto set=[&](vec2 p,float yaw=0,float dy=0){
        g.restart(false);g.overlay=0;
        g.save.position=relief.point(p,dy);
        g.camBase=g.player().y;
        g.save.yaw=yaw;g.save.heading=yaw;
        g.makeFrame();
    };
    auto motion=[&](vec2 dir,float seconds){g.moveAxis=dir;frames(seconds);g.moveAxis=vec2(0);frames(.52f);g.makeFrame();};
    require(g.intro==0&&!g.inventory&&!g.settled,"first launch prologue");
    for(int i=0;i<220;i++){
        g.advance(.1f);g.makeFrame();
        require(std::isfinite(length(g.frame.view.eye)),"nonfinite prologue view");
        require(g.frame.pack.open==0&&g.frame.pack.stick.x<0,"HUD during prologue");
    }
    require(g.ready()&&g.settled,"handoff to play");
    logMessage("Opening and first-frame HUD test passed");
    int numHomes=0,blocked=0;
    for(auto& h:island.houses){
        vec2 p=h.site.center;
        set(p+vec2(0,13.3));
        float y=g.player().y;
        float stop=h.site.villa?1.75f:.88f;
        g.moveAxis=vec2(0,-.62f);
        for(int i=0;i<14*60&&(g.player().z-p.y)>stop;i++)g.advance(1.f/60);
        g.moveAxis=vec2(0);frames(.54);
        vec3 end=g.player();
        logMessage("House %d entry z %.2f, climbed %.2f, inside %d",numHomes,end.z-p.y,end.y-y,g.beneathRoof());
        if(!g.beneathRoof()||(end.z-p.y)>stop+.1f)blocked++;
        if(h.site.villa){
            motion({0,-.58f},4.8f);
            end=g.player();
            logMessage("Upper landing y %.2f z %.2f",end.y-y,end.z-p.y);
            if(end.y-y<4.21f||end.z-p.y>-4.5f)blocked++;
            motion({0,.59f},8.1f);
            end=g.player();
            logMessage("Return y %.2f z %.2f",end.y-y,end.z-p.y);
            if(end.y-y>.63||end.z-p.y<5.32f)blocked++;
        }else{
            motion({.58f,0},3.4f);
            if(g.player().x-p.x<4.f){logMessage("Side room blocked %.2f",g.player().x-p.x);blocked++;}
        }
        numHomes++;
    }
    require(numHomes==6&&blocked==0,"walk-in route");
    set({14,1195},0,1.38f);
    auto indoors=g.player();motion({0,-.63f},6);
    require(length(g.player()-indoors)<5.9f,"player walked through cabin");
    vec3 pivot=indoors+up*1.4f;
    vec3 blockedCamera=island.camera(pivot,pivot+vec3(0,0,-12));
    require(length(pivot-blockedCamera)<6.01,"camera passed through back wall");
    set(strand);
    g.touch(0,7,.22,.81);g.touch(2,7,.22,.65);
    g.touch(0,2,.77,.43);g.touch(2,2,.80,.44);
    frames(.72f);
    require(length(plane(g.player())-strand)>2.f&&g.save.yaw>.1f,"independent touch controls");
    g.touch(3,0,0,0);
    require(g.stick.id<0&&g.look.id<0&&length(g.moveAxis)==0,"touch cancel");
    set(strand);
    g.touch(0,2,.73,.73);frames(.6f);g.touch(1,2,.73,.73);
    require(g.inventory,"hold for pack");
    g.tap({.12f,.11f});require(!g.inventory,"close pack");
    g.tap({.92f,.24f});frames(.09f);g.tap({.92f,.24f});frames(.147f);
    require(g.player().y>relief.at(strand)+.31f,"jump");
    frames(1);
    require(g.contact,"jump touchdown");
    set(strand);
    int nut=-1;
    for(auto& it:island.items)if(it.type==Nut&&length(plane(it.pos)-strand)<3.5f)nut=it.id;
    require(nut!=-1,"starting forage");
    auto& item=island.items[nut];
    vec3 point=g.frame.view.screen(item.pos+up*.09f);
    g.tap(vec2(point));
    require(g.save.stock[Fruit]==1,"touch pick");
    frames(1);g.save.vitals.drinking=.14f;g.save.vitals.eating=.32f;
    g.togglePack();g.tap(slotCenter(Fruit,g.aspect));
    require(g.save.vitals.eating>.5f&&g.save.vitals.drinking>.27f&&g.save.stock[Fruit]==0,"use fruit");
    g.pick(item);require(!g.save.stock[Fruit],"resource cooldown");
    g.save.stock[Wood]=4;g.save.stock[Rocks]=1;
    require(g.buildFire()&&g.nearestFire(3,true)>=0,"campfire");
    g.save.stock[Clams]=1;g.useSlot(Clams);
    require(g.save.stock[Clams]==0&&g.save.stock[Meal]==1,"campfire cooking");
    g.save.stock[Clams]=1;g.save.stock[Meal]=stockLimit(Meal);
    int wood=g.save.stock[Wood];
    g.useSlot(Clams);
    require(g.save.stock[Clams]==1&&g.save.stock[Wood]==wood,"full pack must not waste ingredients");
    g.save.stock[Meal]=1;
    g.useSlot(Lantern);require(g.save.lantern==1,"lamp switch");
    float fuel=g.save.camps.front().fuel;
    require(fuel>0&&g.store(),"autosave");
    Simulation next;next.init(island,disk,true);
    require(next.ready()&&next.save.lantern&&next.gone[nut]>0&&abs(next.save.camps[0].fuel-fuel)<.001f,"round-trip save");
    std::ofstream(saveFolder/"strand.sav",std::ios::trunc)<<"partial";
    require(!next.restore(),"corrupt save accepted");
    set(springs[0]);g.save.vitals.drinking=.1f;g.save.hasFlask=1;
    g.tap({.77,.62});require(g.save.vitals.drinking==1&&g.save.stock[Water]==4,"spring refill");
    set({-3,1276},isle::pi);
    g.save.position.y=-1.3f;frames(.36f);
    require(g.inWater,"sea swim");
    g.useSlot(Lantern);require(!g.save.lantern,"doused lantern");
    float stamina=g.save.vitals.stamina;frames(3);
    require(stamina>g.save.vitals.stamina,"swim exhaustion");
    set({7.6f,1192.5f},0,1.38f);
    float h=g.save.solar;
    g.restAtBed();frames(3.f);
    require(g.save.solar>h+5,"sleep");
    set(strand);g.save.vitals.health=.001f;g.save.vitals.drinking=.0f;
    frames(1);require(g.respawn>0,"dehydration death");
    frames(4);require(g.ready()&&g.save.vitals.health>.98f,"new life");
    Mixer audio;audio.update(g);audio.play(Take);
    float level=0;std::array<float,512> buf{};
    for(int i=0;i<512;i++){
        audio.mix(buf.data(),256);
        for(float sample:buf){require(std::isfinite(sample)&&abs(sample)<=1.f,"PCM bounds");level+=sample*sample;}
    }
    require(level>1.f,"sound is silent");
    logMessage("Stereo RMS %.4f. All gameplay checks passed.",sqrt(level/(512.f*512.f)));
    fs::remove(saveFolder/"strand.sav");fs::remove(saveFolder);
    return 0;
}catch(const std::exception& e){logMessage("Test failed: %s",e.what());return 1;}
