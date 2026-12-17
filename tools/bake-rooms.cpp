// Offline diffuse visibility for the structures, furniture and their immediate
// surroundings. Directional sweeps propagate the distance to nearby occluders.
#include "interior.hpp"
#include <cstdio>
#include <fstream>
#include <numeric>
using namespace isle;
namespace {
constexpr int W=Interior::width,H=Interior::height,D=Interior::depth,N=Interior::volume;
struct Volume {
    Bytes occupied=Bytes(N);
    vector<float> visibility=vector<float>(N);
    vector<float> distance=vector<float>(N);
    float total=0;
    static int index(int x,int y,int z){return (z*H+y)*W+x;}
    void insert(const Building& h){
        vec3 start=Interior::start(h);
        auto& b=h.geo.solid;
        for(unsigned t=0;t<b.indices.size();t+=3){
            auto at=[&](int v){return (b.vertices[b.indices[t+v]].p-start)/Interior::step;};
            vec3 a=at(0),u=at(1)-a,v=at(2)-a;
            int n=int(ceil(max(length(u),length(v))*1.8f))+1;
            for(int j=0;j<=n;j++)for(int i=0;i+j<=n;i++){
                ivec3 p=floor(a+(u*float(i)+v*float(j))/float(n));
                if(unsigned(p.x)<W&&unsigned(p.y)<H&&unsigned(p.z)<D)
                    occupied[index(p.x,p.y,p.z)]=1;
            }
        }
    }
    void sweep(int x,int y,int z){
        float stride=length(vec3(x,y,z));
        float elev=y/stride;
        float w=(.54f+.46f*elev)/stride;
        float retention=exp(-Interior::step*stride/(elev<0?1.22f:2.6f+elev*3.4f));
        int offset=index(x,y,z);
        int startX=max(0,-x),endX=W-max(0,x);
        for(int k=0;k<D;k++){
            int iz=z<=0?k:D-1-k;
            for(int j=0;j<H;j++){
                int iy=y<=0?j:H-1-j;
                int first=index(0,iy,iz);
                if(unsigned(iy+y)>=H||unsigned(iz+z)>=D){
                    for(int ix=0;ix<W;ix++)distance[first+ix]=float(occupied[first+ix]);
                    continue;
                }
                for(int ix=0;ix<startX;ix++)distance[first+ix]=float(occupied[first+ix]);
                for(int ix=endX;ix<W;ix++)distance[first+ix]=float(occupied[first+ix]);
                for(int i=startX;i<endX;i++){
                    int ix=x<=0?i:startX+endX-i-1,cell=first+ix;
                    float oc=distance[cell+offset]*retention;
                    distance[cell]=occupied[cell]?1.f:oc;
                    visibility[cell]+=oc*w;
                }
            }
        }
        total+=w;
    }
    void write(int id){
        for(int z=-2;z<=2;z++)for(int y=-1;y<=2;y++)for(int x=-2;x<=2;x++){
            if(std::gcd(std::gcd(abs(x),abs(y)),abs(z))!=1)continue;
            sweep(x,y,z);
        }
        Bytes pixels(N);
        for(int z=0;z<D;z++)for(int y=0;y<H;y++)for(int x=0;x<W;x++){
            int i=index(x,y,z);
            float oc=visibility[i];
            float weight=1;
            if(x&&y&&z&&x<W-1&&y<H-1&&z<D-1){
                for(int offset:{1,-1,W,-W,W*H,-W*H}){
                    float k=occupied[i+offset]?.048f:.27f;
                    oc+=visibility[i+offset]*k;
                    weight+=k;
                }
            }
            float edge=min(min(x,W-x-1),min(z,D-z-1));
            float a=sat(1.f-oc/(total*weight)*ramp(.0f,6.f,edge));
            pixels[i]=uint8_t(round(a*127.f))*2;
        }
        Bytes packed(compressBound(N));
        uLongf len=packed.size();
        require(compress2(packed.data(),&len,pixels.data(),N,9)==Z_OK,"Deflate failure");
        auto path="assets/"+Interior::asset(id);
        std::ofstream file(path,std::ios::binary);
        file.write(reinterpret_cast<char*>(packed.data()),len);
        require(bool(file),path);
        printf("%s (%lu bytes)\n",path.c_str(),len);
        fflush(stdout);
    }
};
}
int main(){
    Island map;map.cells.resize(cellsX*cellsZ);
    for(size_t i=0;i<sites.size();i++){
        auto& h=map.houses[i];h.site=sites[i];
        map.construct(h);
        Volume v;v.insert(h);v.write(i);
    }
}
