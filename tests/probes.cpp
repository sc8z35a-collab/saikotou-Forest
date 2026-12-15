// Precompute the near-field reflections using the same world as the Android game.
// The panorama is sampled in world space. The sky, sun and exposure are live.
#include "host.hpp"
#include "vehicle.hpp"
#include "simulation.hpp"
using namespace isle;
int main(int argc,char** argv) try {
    bool craft=argc==3&&string(argv[2])=="fleet";
    require(argc==2||craft,"probes OUTPUT.ppm [fleet]");
    constexpr int n=448,w=1024,h=512;
    Session ctx(n,n);
    Storage fs=localDisk("");
    Island map;map.build(fs);
    Renderer renderer;renderer.create(fs,map);renderer.resize(n,n);
    std::ofstream out(argv[1],std::ios::binary);
    out<<"P6\n"<<w<<" "<<parking.size()*h<<"\n255\n";
    for(int k=0;k<4;k++){
        auto position=parking[k];
        Frame f;
        f.hour=10.35f;f.time=23;f.storm=.07f;
        vec3 p=map.land.point(position.center,1.13f);
        if(craft){
            auto& v=map.fleet[k];
            f.hiddenVessel=k;
            p=lift(v.site.center,v.base)+(k?up*1.941f:vec3(0,4.631f,19.f));
        }
        std::array<View,6> views;
        std::array<Bytes,6> sides;
        for(int i=0;i<6;++i){
            vec3 dir(0);dir[i/2]=i%2?1.f:-1.f;
            f.view.set(p,p+dir,90,1);
            if(i/2==1){
                f.view.right=vec3(1,0,0);
                f.view.top=cross(f.view.right,dir);
                f.view.v=lookAt(p,p+dir,f.view.top);
                f.view.vp=perspective(isle::pi*.5f,1.f,.055f,1480.f)*f.view.v;
                f.view.invVP=inverse(f.view.vp);
            }
            views[i]=f.view;renderer.render(f);
            sides[i].resize(n*n*4);
            glReadPixels(0,0,n,n,GL_RGBA,GL_UNSIGNED_BYTE,sides[i].data());
            glCheck("reflection capture");
        }
        for(int y=0;y<h;++y)for(int x=0;x<w;++x){
            float e=isle::pi*(.5f-(y+.5f)/h);
            vec3 dir=ray(isle::tau*((x+.5f)/w-.5f),sin(e),cos(e));
            vec3 a=abs(dir);
            int k=a.x>a.y?(a.x>a.z?0:2):(a.y>a.z?1:2);
            int i=k*2+(dir[k]>0);
            vec3 q=views[i].screen(p+dir*5.f);
            int u=clamp(int(q.x*n),0,n-1),v=clamp(int((1-q.y)*n),0,n-1);
            out.write(reinterpret_cast<const char*>(&sides[i][(v*n+u)*4]),3);
        }
    }
    require(bool(out),"Cannot write panoramas");
    renderer.destroy();
    return 0;
}catch(const std::exception& e){logMessage("%s",e.what());return 1;}
