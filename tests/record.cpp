// The movie uses the live game's camera, renderer and environmental sound mixer.
// Output is RGB(A) scanlines in OpenGL order with a companion 48 kHz PCM track.
#include "host.hpp"
#include "audio.hpp"
#include "strand_walk.hpp"
#include "tour.hpp"
#include <cstdio>
using namespace isle;
int main(int argc,char** argv)try{
    bool walk=argc==7&&string(argv[6])=="walk";
    bool tour=argc==7&&string(argv[6])=="tour";
    require(argc==6||walk||tour,"record WIDTH HEIGHT FPS FRAMES AUDIO [walk|tour]");
    int w=std::stoi(argv[1]),h=std::stoi(argv[2]),fps=std::stoi(argv[3]),n=std::stoi(argv[4]);
    require(w>=2&&h>=2&&fps>0&&fps<=120&&48000%fps==0&&n>0,"bad video format");
    std::ofstream audio(argv[5],std::ios::binary);
    Session context(w,h);
    Storage disk=localDisk("");
    Island island;island.build(disk);
    Renderer r;r.create(disk,island,2);r.resize(w,h);
    Mixer mix;mix.format(48000);
    Simulation game;game.init(island,disk,false);
    game.aspect=float(w)/h;game.sound=[&](Sound s){mix.play(s);};
    Bytes raw(size_t(w)*h*4);
    vector<float> signal(2*48000/fps);
    StrandWalk route;Tour reel;
    if(walk)route.start(game,fps);
    double start=now();
    for(int i=0;i<n;i++){
        if(walk)route.input(game,float(i)/fps);
        if(tour)reel.begin(game,float(i)/fps,float(fps));
        game.makeFrame();
        if(tour)reel.compose(game,float(i)/fps);
        mix.update(game);
        r.render(game.frame);
        glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,raw.data());
        glCheck("recording");
        require(std::fwrite(raw.data(),1,raw.size(),stdout)==raw.size(),"encoder pipe");
        for(int k=0;k<48000/fps;k+=192)
            mix.mix(signal.data()+2*k,min(192,48000/fps-k));
        audio.write(reinterpret_cast<const char*>(signal.data()),signal.size()*sizeof(float));
        require(audio.good(),"audio track");
        if(i%fps==0)logMessage("Frame %d of %d, %.1f seconds elapsed, position %.2f %.2f",
                i,n,now()-start,game.player().x,game.player().z);
        if(!tour||reel.play())game.advance(1.f/fps);
        else game.clock+=1.f/fps;
    }
    if(walk&&n>=fps*24)route.finish(game);
    r.destroy();
    return 0;
}catch(const std::exception& e){logMessage("%s",e.what());return 1;}
