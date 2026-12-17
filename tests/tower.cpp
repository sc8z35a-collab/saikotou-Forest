#include "architecture.hpp"
#include "tower.hpp"
#include "tower_grid.hpp"
using namespace isle;
namespace fs=std::filesystem;
using inspection::Walk;

static void checkVertical(Walk& t){
    auto go=[&](float x,float z,float y=-100.f){t.go(x,z,y);};
    t.start({0.f,13.65f});
    go(0,11.441f,.15f);go(0,5.125f,.15f);
    go(1.331f,4.69f);go(1.331f,.66f,.15f);go(1.331f,-1.32f,.15f);
    require(t.sim.beneathRoof(),"lobby shelter");
    t.ride(1,19);
    go(1.331f,1.f,60.25f);go(1.331f,3.487f,60.25f);
    go(4.87f,3.47f);go(4.865f,5.391f,60.25f);
    t.settle();t.resume();
    require(!t.sim.beneathRoof(),"open air deck");
    logMessage("20th stop opens to roof at %.3f m",t.local().y);
    go(8.43f,5.322f);go(10.537f,5.151f);go(10.536f,3.435f);
    go(5.273f,3.388f,57.15f);go(2.637f,3.423f);go(1.33f,3.435f);
    go(1.33f,.752f,57.15f);t.settle(280);
    go(1.33f,-1.291f,57.15f);
    logMessage("Private stair reaches penthouse");
    for(int floor:{18,14,8,5,2,1}){
        t.ride(1,floor-1);
        go(1.33f,.981f,yard::Tower::level(floor));
        go(1.331f,-1.295f);
    }
    go(1.327f,.895f);go(-.844f,.896f);go(-.841f,-1.291f);
    t.ride(2,19);
    go(-.842f,1.245f,60.25f);go(-.841f,3.458f);
    logMessage("Both passenger lifts and actual touch targets passed");
    auto stairs=[&](float x,bool down){
        using T=yard::Tower;
        float near=x-.506f,far=x+.505f;
        if(down)std::swap(near,far);
        for(int k=1;k<=19;++k){
            int f=down?21-k:k,dst=f+(down?-1:1);
            float y=T::level(f),h=T::level(dst),mid=.5f*(y+h);
            go(x,3.452f,y);
            go(x,2.069f);go(near,2.059f);
            go(near,-1.982f,mid);
            go(far,-1.983f,mid);
            go(far,2.059f,h);
            go(x,2.05f);go(x,3.406f,h);
            if(k==3||k==18)t.resume();
        }
    };
    stairs(-yard::Tower::SX,true);
    stairs(yard::Tower::SX,false);
    go(-.841f,3.438f);go(-.841f,-1.254f);
    t.ride(2,0);
    go(-.839f,1.124f,.15f);go(-.84f,3.63f);go(0,5.213f);go(0,13.463f);
    logMessage("Both stair cores passed: 700 risers, no warps. %d ticks",t.steps);
}
int main(int argc,char** argv)try{
    require(argc==2,"tower OUTPUT");
    auto path=fs::path(argv[1])/"tower";fs::create_directories(path);
    auto disk=localDisk(path.string());
    Island map;map.build(disk);
    inspection::Walk t(map,towerId,disk);
    auto& h=t.house;
    require(h.bunks.size()>=49&&h.taps.size()>=49&&h.cabins.size()==2&&h.storeys.size()==20,"residence schedule");
    inspection::survey(t,path);
    checkVertical(t);
    inspection::visits(t);
    return 0;
}catch(const std::exception& e){logMessage("Failed: %s",e.what());return 1;}
