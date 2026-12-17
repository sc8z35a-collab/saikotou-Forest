// Offline diffuse transfer on the actual closed surfaces. R stores skylight,
// G the contribution from warm fixtures, B that from cool fixtures. Tinted
// glazing admits sky. The GPU looks up this field at the normal-offset point.
#include "marine.hpp"
#include "bake-apron.hpp"
#include <fstream>
#include <cstdio>
#include <numeric>
namespace isle {void logMessage(const char*,...){} }
using namespace isle;
namespace {
struct Irradiance {
    Vessel::Grid grid;
    ivec3 size;
    int count;
    explicit Irradiance(Vessel::Grid g):grid(g),size(grid.size),count(grid.count()){}
    vector<uint8_t> solid=vector<uint8_t>(count);
    vector<vec3> beams=vector<vec3>(count),transfer=vector<vec3>(count);
    float weight=0,area=0;
    int at(int x,int y,int z)const{return (z*size.y+y)*size.x+x;}
    void voxelize(const Batch& mesh){
        for(size_t f=0;f<mesh.indices.size();f+=3){
            auto node=[&](int k){return (mesh.vertices[mesh.indices[f+k]].p-grid.origin)/grid.step;};
            vec3 a=node(0),u=node(1)-a,v=node(2)-a;
            int mat=int(mesh.vertices[mesh.indices[f]].uv.z);
            int patch=mat==yard::Warm?3:mat==yard::Cool?4:mat==yard::Screen||mat==yard::Flight||mat==yard::Dial?2:1;
            int n=int(ceil(max(length(u),length(v))*1.71f))+1;
            for(int i=0;i<=n;++i)for(int j=0;i+j<=n;++j){
                ivec3 p=floor(a+(float(i)*u+float(j)*v)/float(n));
                if(any(lessThan(p,ivec3(0)))||any(greaterThanEqual(p,size)))continue;
                uint8_t& cell=solid[at(p.x,p.y,p.z)];
                cell=max(cell,uint8_t(patch));
            }
        }
    }
    void scan(ivec3 dir){
        float stride=length(vec3(dir)),upness=dir.y/stride;
        float w=.57f+.414f*upness;
        float occ=exp(-grid.step*stride/(upness<0?.84f:1.87f+upness*3.48f));
        float light=exp(-grid.step*stride/2.73f);
        int offset=at(dir.x,dir.y,dir.z);
        auto walk=[](int start,int d,int dim){return d>0?dim-1-start:start;};
        for(int k=0;k<size.z;k++)for(int j=0;j<size.y;j++){
            int z=walk(k,dir.z,size.z),y=walk(j,dir.y,size.y);
            bool edge=y+dir.y<0||y+dir.y>=size.y||z+dir.z<0||z+dir.z>=size.z;
            int row=at(0,y,z);
            for(int l=0;l<size.x;++l){
                int x=walk(l,dir.x,size.x),i=row+x;
                vec3 hit(0);
                if(!edge&&x+dir.x>=0&&x+dir.x<size.x)
                    hit=beams[i+offset]*vec3(occ,light,light);
                int material=solid[i];
                beams[i]=!material?hit:vec3(1,material==3?1:0,material==4?1.f:material==2?.32f:0.f);
                transfer[i]+=hit*vec3(w,1,1);
            }
        }
        weight+=w;
        area+=1.f;
    }
    void write(const string& path){
        for(int z=-2;z<=2;z++)for(int y=-2;y<=2;y++)for(int x=-2;x<=2;x++)
            if(std::gcd(std::gcd(abs(x),abs(y)),abs(z))==1)scan({x,y,z});
        // Short, edge-aware diffusion suppresses point samples of small
        // ceiling strips. Do not propagate irradiance through partitions.
        for(int pass=0;pass<5;pass++){
            for(int z=0;z<size.z;z++)for(int y=0;y<size.y;y++)for(int x=0;x<size.x;x++){
                int i=at(x,y,z);
                vec3 t=transfer[i];float factor=1;
                if(x&&y&&z&&x<size.x-1&&y<size.y-1&&z<size.z-1){
                    for(int delta:{1,-1,size.x,-size.x,size.x*size.y,-size.x*size.y}){
                        float k=solid[i+delta]?.04f:.426f;
                        t+=transfer[i+delta]*k;factor+=k;
                    }
                }
                t/=factor;
                if(pass>0)t.r=transfer[i].r;
                beams[i]=t;
            }
            beams.swap(transfer);
        }
        Bytes data(3*count);
        for(int z=0;z<size.z;z++)for(int y=0;y<size.y;y++)for(int x=0;x<size.x;x++){
            int i=at(x,y,z);
            float dist=min(min(x,size.x-1-x),min(z,size.z-1-z));
            float fade=ramp(0,6,dist);
            auto v=transfer[i];
            float sky=sat(1.f-fade*v.r/weight);
            data[i*3]=uint8_t(round(sky*127.f))*2;
            data[i*3+1]=uint8_t(round(sat(fade*sqrt(v.g/area)*2.2f)*85.f))*3;
            data[i*3+2]=uint8_t(round(sat(fade*sqrt(v.b/area)*2.2f)*85.f))*3;
        }
        uLongf len=compressBound(data.size());Bytes result(len);
        require(compress2(result.data(),&len,data.data(),data.size(),9)==Z_OK,"compression");
        std::ofstream file(path,std::ios::binary);
        file.write((char*)result.data(),len);
        require(bool(file),"cannot write "+path);
        fprintf(stderr,"%s %lu bytes\n",path.c_str(),len);
    }
};
}
int main(int argc,char** argv)try{
    Storage fs;
    fs.read=[](const string& name){
        std::ifstream f("assets/"+name,std::ios::binary);
        require(bool(f),name);
        return Bytes(std::istreambuf_iterator<char>(f),{});
    };
    Island island;island.land.load(fs);island.buildFleet();
    island.buildAnnexes();
    int first=argc>=2?std::stoi(argv[1]):0,last=argc>=3?std::stoi(argv[2]):fleetSize-1;
    require(first>=0&&last<fleetSize&&last>=first,"Expected inclusive vessel indices");
    for(int id=first;id<=last;id++){
        auto& vessel=island.fleet[id];
        Irradiance field(vessel.grid());
        field.voxelize(vessel.geo.solid);field.voxelize(vessel.cabin);
        for(auto& level:vessel.storeys)field.voxelize(level.interior);
        Batch tmp;
        for(auto& item:vessel.pieces)for(auto& inst:item.poses){
            tmp.clear();
            mat3 heading(lateral(inst.origin.w)*inst.size.x,up*inst.size.y,-forward(inst.origin.w)*inst.size.z);
            tmp.append(item.mesh,vec3(inst.origin),heading);
            field.voxelize(tmp);
        }
        field.write("assets/"+Vessel::lightFile(id));
        if(id==arcId)harukas::writeContact(vessel,"assets/world/arc-contact.bin");
    }
    return 0;
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
