// Link the same arm64 objects that went into the APK, omitting JNI and
// using the filesystem in place of AssetManager. No GPU is emulated here.
#include "host.hpp"
#include "simulation.hpp"
using namespace isle;
int main() try {
    Storage fs;
    fs.read=readAsset;
    auto map=std::make_unique<Island>();
    map->build(fs);
    auto sim=std::make_unique<Simulation>();
    sim->init(*map,fs,false);
    sim->aspect=2772.f/1280.f;
    for(int i=0;i<1520;i++){
        sim->advance(1.f/60.f);
        if(i%8==0)sim->makeFrame();
    }
    require(sim->ready(),"Intro did not release controls");
    auto p=sim->player();
    require(std::isfinite(p.y)&&distance(plane(p),strand)<1.f,"Bad landing");
    sim->togglePack();
    sim->advance(.4f);
    sim->makeFrame();
    require(sim->inventory&&sim->frame.pack.open>.85f,"Backpack not ready");
    logMessage("ARM64 landed (%.2f, %.2f, %.2f), backpack open",p.x,p.y,p.z);
    return 0;
} catch(const std::exception& e) {
    logMessage("ARM64 startup failed: %s",e.what());
    return 1;
}
