#include "host.hpp"
#include "simulation.hpp"
#include <filesystem>
#include "photography.hpp"
#include "research_views.hpp"
#include "residential_views.hpp"
#include "marina_views.hpp"
#include "home_views.hpp"
#include "arcade_views.hpp"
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
        if(name=="veranda")place({8.4f,1216.8f},.28f,.113f,0);
        if(name=="palms")place({21.7f,1253.2f},-.59f,.283f,0);
        if(name=="landfall")place({23.7f,1253.9f},-.48f,.231f,0);
        if(name=="grove")place({18.62f,1247.45f},-2.02f,.217f,0);
        if(name=="shade")place({30.49f,1246.43f},.537f,.265f,0);
        if(name=="wharf")place({18.17f,1232.f},2.87f,.201f,0);
        if(name=="islander")place({8.61f,1212.21f},.284f,.176f,0);
        if(name=="glade")place({9.55f,1213.9f},.257f,.214f,0);
        if(name=="oldhouse")place({5.55f,1215.5f},.435f,.075f,0);
        if(name=="crown")place({17.4f,1244},-.81f,.831f,0);
        if(name=="shore")place({34.9f,1249.2f},.48f,.27f,0);
        if(name=="reef")place({15.87f,1235},-2.64f,.19f,0);
        if(name=="bank")place({216.82f,949.66f},-.82f,.14f,0);
        if(name=="salt")place({-235,-288},.39,.177,0);
        if(name=="loft")place({-221,-301.8f},-1.21,-.05,4.46);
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
        if(name=="window"){place({14,1196.9f},3.10f,-.072f,1.38f);sim.storm=.98f;}
        if(name=="downpour"){place({221,883.8f},2.91,-.14,4.46);sim.storm=.98;}
        if(name=="swim"||name=="wade"){
            place(name=="swim"?vec2(23.f,1274.f):vec2(23.f,1257.f),3.06f,-.28f,.0f);
            sim.moveAxis={0,-.75f};sim.advance(.84f);sim.advance(.77f);
        }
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
        if(name=="palmtree")sim.frame.view.set({1.4f,2.03f,1257.6f},{10,6.25f,1247},54,sim.aspect);
        if(name=="reference")sim.frame.view.set({9.15f,7.01f,1213.75f},{14,9.37f,1199},51,sim.aspect);
        if(name=="lodging")sim.frame.view.set({8.17f,6.97f,1212.54f},{13.97f,8.99f,1200.3f},57,sim.aspect);
        if(name=="postcard")sim.frame.view.set({24.5f,2.46f,1255.3f},{17.5f,6.92f,1241.95f},52.4f,sim.aspect);
        if(name=="bark")sim.frame.view.set({13.21f,3.68f,1242.f},{14.6f,4.7f,1241.f},53,sim.aspect);
        if(name=="fronds")sim.frame.view.set({13.5f,5.46f,1245.3f},{16,10.93f,1240.5f},67,sim.aspect);
        auto landmark=[&](vec2 anchor,float level,vec3 eye,vec3 focus,float angle,float hour){
            auto& frame=sim.frame;
            auto p=lift(anchor,level);frame.actor=nullptr;
            frame.view.set(p+eye,p+focus,angle,sim.aspect);
            frame.player=p+eye;frame.hour=hour;frame.storm=.113f;
        };
        if(name=="keep")landmark(headland,keepFloor,{-15,15,-22},{0,4,0},51,15.4f);
        if(name=="keepsun")landmark(headland,keepFloor,{13,15,-25},{0,4,0},46,8.1f);
        if(name=="keepface")landmark(headland,keepFloor,{2,9,-32},{0,5,0},38,13.42f);
        if(name=="stairs")landmark(headland,keepFloor,{1,-.81f,-21.2f},{0,5.24f,-1.f},55,14.06f);
        if(name=="wing")landmark(headland,keepFloor,{-13.86f,1.77f,4.319f},{-10,2.12f,-2},56,9.04f);
        if(name=="turret")landmark(headland,keepFloor,{.14f,1.66f,-1.68f},{2.1f,1.43f,0},69,14.4f);
        if(name=="summit")landmark(headland,keepFloor,{.356f,15.34f,1.61f},{22,5,32},49,16.34f);
        if(name=="viaduct")landmark(ravine,bridgeTop,{-37,1,-7},{0,-7,2},56,9.31f);
        if(name=="bridge")landmark(ravine,bridgeTop,{47,9,0},{0,-8,2},52,14.2f);
        if(name=="valley")landmark(ravine,bridgeTop,{-29,-12,1},{0,-9,0},59,10.6f);
        if(name=="channel")landmark(ravine,bridgeTop,{25,-19,7},{0,-12,0},58,15.1f);
        if(name=="deck")landmark(ravine,bridgeTop,{.843f,1.64f,-36},{-.25f,-1,0},60,8.21f);
        if(name=="highbridge")landmark(ravine,bridgeTop,{-26,16,21},{0,-10,0},53,16.01f);
        const std::array<string,cars.size()> models={"blue","purple","silver","prism","mist","jade","garnet","ivory"};
        for(int i=0;i<int(cars.size());++i){
            string prefix=models[i];
            if(name.compare(0,prefix.size(),prefix)!=0)continue;
            string viewpoint=name.substr(prefix.size());
            auto& car=sim.frame.vehicles[i];
            auto view=[&](vec3 eye,vec3 aim,float fov){
                sim.frame.view.set(car.point(eye),car.point(aim),fov,sim.aspect);
            };
            sim.frame.actor=nullptr;
            sim.frame.player=car.center();
            if(viewpoint=="driver"||viewpoint=="dark"||viewpoint=="dash"||viewpoint=="drive"){
                sim.save.seat=i;
                sim.save.position=map.land.point(parking[i].center);
                sim.save.yaw=sim.save.heading=parking[i].yaw;
                sim.save.pitch=viewpoint=="dash"?-.557f:-.191f;
                sim.camBase=sim.player().y;
                sim.drive.cockpit=viewpoint!="drive";
                sim.inCover=true;
                sim.save.solar=viewpoint=="dark"?22.27f:10.42f;
                sim.drive.pods=viewpoint=="dark"?1.f:0.f;
                sim.makeFrame();
            }
            else if(viewpoint=="cabin")view({-.014f,1.072f,.52f},{-.074f,.78f,-.32f},66);
            else if(viewpoint=="near")view({4.81f,1.265f,-5.67f},{.038f,.65f,-.099f},20.25f);
            else if(viewpoint=="cluster")view(cars[i].eye,cars[i].eye+vec3(-.15f,-.306f,-.554f),57);
            else if(viewpoint=="under")view({0,-3.51f,0},{.01f,0,0},72);
            else if(viewpoint=="rear")view({3.49f,1.27f,4.68f},{0,.65f,.23f},27);
            else if(viewpoint=="side")view({-6.88f,.96f,0.f},{0,.689f,0},23.4);
            else if(viewpoint=="lens")view({2.19f,.839f,-3.678f},{.28f,.64f,-1.871f},30);
            else if(viewpoint=="roof")view({-1.25f,6.62f,-2.21f},{0,.5f,0},38);
            else if(viewpoint=="glass")view({-1.41f,1.243f,.167f},{-.11f,.85f,-.344f},52);
            else if(viewpoint=="head")view({0,.74f,-5.87f},{0,.671f,-.544f},24);
            else if(viewpoint=="tail")view({0,.824f,6.38f},{0,.655f,.417f},24);
            else if(viewpoint=="wheel")view({2.1f,.489f,-1.964f},{.827f,.36f,-1.34f},40);
            else view({3.65f,1.345f,-4.855f},{.086f,.671f,-.12f},26.8f);
            if(viewpoint=="rain"){sim.frame.storm=.88f;sim.frame.hour=17.54f;car.lights=true;}
        }
        auto afloat=[&](vec3 eye,vec3 aim,float fov=58.f,float hour=10.81f){
            landmark(mooring,0,eye,aim,fov,hour);
            sim.frame.inside=map.fleet[0].inside(sim.frame.view.eye);
        };
        if(name=="yacht")afloat({-39,7.98f,51},{0,4.86f,20},33,14.14f);
        if(name=="liner")afloat({34,7.91f,50},{0,5.09f,21},36,9.896f);
        if(name=="abeam")afloat({-46,4.43f,22},{0,5.84f,22},33,13.31f);
        if(name=="quay")afloat({-.44f,2.61f,-19},{0,4.184f,7},44);
        if(name=="aft")afloat({22,8.98f,-17},{0,4.39f,19},35,11.37f);
        if(name=="port")afloat({-29,24,-13},{0,3.3f,18},40,14.36f);
        if(name=="dawn")afloat({-28,13,58},{0,4.71f,20},30,17.581f);
        if(name=="pier")afloat({1.304f,2.31f,-4.12f},{-.25f,3.1f,3.08f},64);
        if(name=="engine")afloat({.061f,2.51f,3.04f},{0,2.063f,6.14f},74);
        if(name=="lower")afloat({-.726f,2.521f,9.37f},{-.65f,2.113f,14.35f},70);
        if(name=="suite")afloat({-1.826f,2.56f,31.52f},{.31f,1.927f,34.52f},63);
        if(name=="salon")afloat({1.698f,5.23f,10.439f},{-.964f,4.849f,14.683f},61);
        if(name=="salonday")afloat({.063f,5.19f,9.576f},{-.614f,4.931f,15.231f},69,15.435f);
        if(name=="salonnight")afloat({1.478f,5.256f,10.861f},{-.751f,4.876f,14.56f},65,20.835f);
        if(name=="galley")afloat({.046f,5.218f,15.736f},{-1.799f,4.967f,19.167f},63);
        if(name=="dining")afloat({-2.18f,5.326f,22.377f},{1.396f,4.957f,24.302f},63);
        if(name=="owner")afloat({-1.792f,5.214f,27.331f},{.47f,4.785f,30.433f},63);
        if(name=="lounge")afloat({.085f,8.128f,14.643f},{-1.312f,7.664f,17.973f},60);
        if(name=="helm")afloat({-.06f,8.208f,23.123f},{-.366f,7.806f,25.53f},62);
        if(name=="wheelhouse")afloat({-1.836f,8.235f,22.604f},{.011f,7.663f,25.809f},57);
        if(name=="sundeck")afloat({-.041f,11.113f,24.739f},{.165f,10.701f,15.132f},55);
        if(name=="pool")afloat({3.245f,11.081f,13.159f},{-1.271f,9.876f,9.357f},55);
        if(name=="bows")afloat({0,5.539f,40.523f},{0,6.651f,27.386f},56);
        if(name=="stairsup")afloat({1.36f,5.3f,14.92f},{1.36f,6.458f,18.26f},64);
        if(name=="well")afloat({.016f,11.018f,22.476f},{1.319f,8.221f,19.489f},63);
        const string craftNames[]={"pearl","alloy","azure"};
        for(int n=0;n<3;++n){
            string prefix=craftNames[n];
            if(name.compare(0,prefix.size(),prefix)!=0)continue;
            auto& ship=map.fleet[n+1];
            string pose=name.substr(prefix.size());
            float s=n==1?-1.f:1.f;
            auto scene=[&](vec3 eye,vec3 aim,float fov,float hour=10.355f){
                landmark(ship.site.center,ship.base,eye,aim,fov,hour);
                sim.frame.inside=ship.inside(sim.frame.view.eye);
            };
            if(pose=="landed")scene({7.21f*s,4.498f,9.047f},{.08f,1.72f,.249f},40.5f,n==1?15.763f:8.81f);
            else if(pose=="three")scene({6.254f*s,3.416f,8.546f},{.093f,1.573f,.66f},42.8f,n==1?15.019f:9.42f);
            else if(pose=="low")scene({7.904f*s,1.698f,8.796f},{0,1.659f,.522f},38.6f,n==1?16.024f:8.97f);
            else if(pose=="seats")scene({1.294f*s,1.991f,-.469f},{-.401f*s,1.639f,1.966f},68);
            else if(pose=="bench")scene({.561f,2.116f,.21f},{-.495f,1.684f,-2.824f},63);
            else if(pose=="entry")scene({5.863f*s,1.58f,-.291f},{0,1.648f,-.174f},45);
            else if(pose=="side")scene({12.83f*s,2.537f,1.492f},{0,1.775f,-.091f},30);
            else if(pose=="back")scene({9.77f*s,3.383f,-10.334f},{0,1.747f,.091f},32);
            else if(pose=="front")scene({.224f,2.139f,11.325f},{0,1.65f,1.314f},33);
            else if(pose=="lit")scene({8.938f*s,2.56f,11.57f},{0,1.568f,.469f},34,n==1?15.62f:8.27f);
            else if(pose=="dark")scene({8.758f*s,2.577f,10.518f},{0,1.569f,.428f},34,18.83f);
            else if(pose=="visor")scene({-.132f,2.594f,6.75f},{0,1.867f,1.608f},51);
            else if(pose=="pilot")scene({.043f,2.319f,-.989f},{0,1.734f,1.936f},66);
            else if(pose=="jump")scene({n==1?.221f:-.917f,2.103f,1.98f},{-.14f,1.678f,4.511f},73);
            else if(pose=="board")scene({2.433f*s,2.013f,-.167f},{0,1.764f,-.389f},74);
            else if(pose=="inside")scene({-.096f,2.231f,.834f},{.026f,1.83f,-2.706f},68);
            else if(pose=="cabin")scene({.276f*s,2.287f,-.927f},{-.096f,1.902f,-3.513f},66);
            else if(pose=="night")scene({.03f,2.193f,.801f},{0,1.86f,-2.482f},67,21.347f);
            else scene({8.946f*s,5.491f,11.497f},{.161f,1.664f,.112f},33,n==1?14.31f:10.34f);
        }
        photo::closeUp(map,sim.frame,name,sim.aspect);
        photo::station(sim,name);
        photo::residential(sim,name);
        photo::marina(sim,name);
        photo::homeViews(sim,name);
        photo::arcadeViews(sim,name);
        if(name.rfind("ringo",0)==0||name.rfind("mikan",0)==0||name.rfind("mike",0)==0||name.rfind("micro",0)==0){
            int hero=name.rfind("mikan",0)==0?ringo::Citrus:name.rfind("mike",0)==0?ringo::Michael:
                name.rfind("micro",0)==0?ringo::Scout:ringo::Apple;
            string shotName="ringo"+name.substr(hero==ringo::Michael?4:5);
            auto& f=sim.frame;
            ringo::State bot;bot.feet=map.land.point({18.62f,1247.45f});
            bot.yaw=2.99f;
            if(shotName=="ringosalute")bot.gesture=1.52f;
            if(shotName=="ringowalk"){bot.cycle=3.29f;bot.pace=1.186f;}
            for(auto& pose:f.people)pose.visible=false;
            ringo::articulate(f.people[hero],bot,map,1.67f,.01f,hero);
            f.actor=nullptr;f.storm=.035f;f.hour=shotName=="ringodusk"?18.57f:14.79f;
            auto shot=[&](vec3 eye,vec3 point,float angle){
                float scale=ringo::stature[hero];
                if(hero==ringo::Scout&&point.y>1.2f){eye.y-=.12f;point.y-=.12f;}
                f.view.set(bot.feet+yawed(eye*scale,bot.yaw),bot.feet+yawed(point*scale,bot.yaw),angle,sim.aspect);
            };
            if(shotName=="ringoface")shot({.104f,1.571f,-.664f},{0,1.488f,0},38.f);
            else if(shotName=="ringochest")shot({.05f,1.32f,-.78f},{0,1.221f,0},38.f);
            else if(shotName=="ringoback")shot({-.43f,1.43f,2.74f},{0,.867f,0},38.f);
            else if(shotName=="ringosalute")shot({-.21f,1.162f,-1.746f},{0,1.275f,0},32.f);
            else if(shotName=="ringowalk")shot({-1.83f,1.25f,-1.85f},{0,.869f,0},42.f);
            else shot({.596f,1.157f,-2.827f},{0,.866f,0},37.5f);
        }
        double t=now();
        r.render(sim.frame);glFinish();
        logMessage("%s: %.3fs, %d draws, %d tris",name.c_str(),now()-t,r.stats.draws,r.stats.triangles);
        context.save(string(argv[3])+"/"+name+".ppm");
    }
    r.destroy();
    return 0;
}catch(const std::exception& e){logMessage("%s",e.what());return 1;}
