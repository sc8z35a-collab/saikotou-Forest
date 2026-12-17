// Precompute the near-field reflections using the same world as the Android game.
// The panorama is sampled in world space. The sky, sun and exposure are live.
#include "host.hpp"
#include "vehicle.hpp"
#include "simulation.hpp"
using namespace isle;
int main(int argc,char** argv) try {
    bool residential=argc==3&&string(argv[2])=="precincts";
    bool craft=residential||(argc==3&&string(argv[2])=="fleet");
    require(argc==2||craft,"probes OUTPUT.ppm [fleet]");
    const int n=residential?336:448,w=residential?672:1024,h=w/2;
    Session ctx(n,n);
    Storage fs=localDisk("");
    // Bootstrap without an older panorama of the new buildings. This also
    // avoids reflecting a stale image of the building in its neighbour.
    if(!craft)fs.image=[load=fs.image](const string& path){
        if(path=="cars/light.webp")return Image{2048,2048,Bytes(2048*2048*4,79)};
        return load(path);
    };
    if(residential)fs.image=[load=fs.image](const string& path){
        if(path=="world/precincts.webp")return Image{2016,1680,Bytes(2016*1680*4,79)};
        return load(path);
    };
    Island map;map.build(fs);
    Renderer renderer;renderer.create(fs,map);renderer.resize(n,n);
    std::ofstream out(argv[1],std::ios::binary);
    int nx=residential?3:craft?1:2,ny=residential?5:4;
    out<<"P6\n"<<w*nx<<" "<<h*ny<<"\n255\n";
    Bytes buf(nx*ny*w*h*3);
    for(int k=residential?firstCivil:0;k<(residential?fleetSize:craft?4:int(cars.size()));k++){
        if(craft&&map.fleet[k].site.variant!=k)continue;
        auto position=parking[k%cars.size()];
        Frame f;
        f.hour=10.35f;f.time=23;f.storm=.07f;
        vec3 p=map.land.point(position.center,1.13f);
        if(craft){
            auto& v=map.fleet[k];
            f.hiddenVessel=k;
            p=lift(v.site.center,v.base)+(k?up*1.941f:vec3(0,4.631f,19.f));
        }
        if(residential){
            p=map.fleet[k].center();
            if(k==14)p+=vec3(2,1,1);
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
            int axis=a.x>a.y?(a.x>a.z?0:2):(a.y>a.z?1:2);
            int i=axis*2+(dir[axis]>0);
            vec3 q=views[i].screen(p+dir*5.f);
            int u=clamp(int(q.x*n),0,n-1),v=clamp(int((1-q.y)*n),0,n-1);
            int idx=residential?k-firstCivil:k;
            size_t offset=((idx/nx*h+y)*nx*w+idx%nx*w+x)*3;
            require(offset+3<=buf.size(),"probe atlas bounds");
            std::memcpy(buf.data()+offset,&sides[i][(v*n+u)*4],3);
        }
    }
    out.write(reinterpret_cast<const char*>(buf.data()),buf.size());
    require(bool(out),"Cannot write panoramas");
    renderer.destroy();
    return 0;
}catch(const std::exception& e){logMessage("%s",e.what());return 1;}
