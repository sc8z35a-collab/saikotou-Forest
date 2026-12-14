#include "host.hpp"
#include "simulation.hpp"
#include <filesystem>
using namespace isle;
int main(int argc,char** argv) try {
    require(argc>=5,"capture WIDTH HEIGHT OUTPUT scene [...scene]");
    int w=std::stoi(argv[1]),h=std::stoi(argv[2]);
    std::filesystem::create_directories(argv[3]);
    Session context(w,h);
    auto fs=localDisk("");
    Island map;map.build(fs);
    Renderer r;r.create(fs,map,2);r.resize(w,h);
    Simulation sim;sim.init(map,fs,false);
    for(int i=4;i<argc;i++){
        string name=argv[i];
        sim.restart(false);sim.overlay=0;sim.aspect=float(w)/h;
        auto place=[&](vec2 p,float yaw,float pitch,float off){
            sim.save.position=map.land.point(p,off);
            sim.save.heading=sim.save.yaw=yaw;
            sim.save.pitch=pitch;sim.camBase=sim.player().y;
            sim.inCover=sim.beneathRoof();
            sim.camFov=sim.inCover?64.f:57.f;
        };
        sim.clock=36.f;
        if(name.size()>1&&name[0]=='t'&&isdigit(name[1])){
            sim.intro=std::stof(name.substr(1));sim.clock=sim.intro;
        }
        if(name=="wake"){sim.save.yaw=2.29f;sim.save.pitch=-.14f;}
        if(name=="dune")place({16,1223},-.064f,-.046f,0);
        if(name=="edge")place({22,1255},1.76f,-.163f,0);
        if(name=="cabin")place({21,1209},-.41f,-.063f,0);
        if(name=="inside")place({13,1198},.26,-.14,1.38);
        if(name=="steps")place({14,1207.8},0,.035,0);
        if(name=="villa")place({220.6,894.1},.32,.115,0);
        if(name=="arches")place({225,884},.11,-.04,.3);
        if(name=="shutters")place({223,883},-1.48,-.045,4.46);
        if(name=="upstairs")place({223,884.23},-1.48,-.045,4.46);
        if(name=="spring")place({61,1174},.59,-.23,0);
        if(name=="forest")place({28,1206},1.90,-.06,0);
        if(name=="north"){place({55,-1135},.19,-.13,0);sim.storm=.83;}
        if(name=="dusk"){place({42,1250},1.92,-.08,0);sim.save.solar=17.537;}
        if(name=="night"||name=="camp"){
            place({28,1245},-.38,-.24,0);sim.save.solar=name=="night"?23.5:18.12;
            sim.save.lantern=1;sim.save.stock[Wood]=5;sim.save.stock[Rocks]=1;
            require(sim.buildFire(),"Fire test");sim.grabbing=0;
        }
        if(name=="rain"){place({10,1214},.18,-.061,0);sim.storm=.922;}
        if(name=="shelter"||name=="hutrains"||name=="shelterkit"){
            place(strand,0,-.09f,0);
            sim.save.stock[Wood]=7;sim.save.fronds=4;
            if(name=="shelterkit"){
                sim.inventory=true;sim.bagOpen=1;
            }else{
                require(sim.manageShelter(),"shelter placement");sim.grabbing=0;
                if(name=="hutrains"){
                    place(strand+vec2(.21f,-3.56f),2.94f,-.19f,.16f);
                    sim.storm=.85f;sim.save.lantern=1;
                }else place(strand+vec2(2.77f,.48f),-.619f,-.05f,.0f);
            }
        }
        if(name=="bag"||name=="provisions"){
            sim.inventory=true;sim.bagOpen=1;
            int n=0;for(auto& a:sim.save.stock)a=++n;
            if(name=="provisions"){sim.save.gathered=1;sim.save.meals=1;}
            sim.save.hasFlask=1;sim.save.vitals.drinking=.32;sim.save.vitals.temperature=.56;
        }
        sim.makeFrame();
        double t=now();
        r.render(sim.frame);glFinish();
        logMessage("%s: %.3fs, %d draws, %d tris",name.c_str(),now()-t,r.stats.draws,r.stats.triangles);
        context.save(string(argv[3])+"/"+name+".ppm");
    }
    r.destroy();
    return 0;
}catch(const std::exception& e){logMessage("%s",e.what());return 1;}
