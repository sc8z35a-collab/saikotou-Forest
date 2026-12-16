// Offline shadowing of static sets in the game. The Embree dependency
// belongs only to this utility. Android receives a single compressed field.
// Vertex exposure is complemented by a denser projection on the walkable
// surfaces. Beams, railings and furniture cast shadows in both layers.
#include "host.hpp"
#include "research.hpp"
#include <embree4/rtcore.h>
#include <fstream>

using namespace isle;
using namespace isle::lab;
namespace {
using S=Scene;
constexpr int vertexSamples=32,floorSamples=56;
struct Field {
    int w=0,h=0;
    vec4 rect{0};   // min x, min z, 1/width in m, 1/depth in m
    float y=0;
    vector<vec3> lights;
};
struct Rays {
    RTCScene scene;
    RTCDevice device;
    std::array<vec3,floorSamples> dirs;
    std::array<vec3,vertexSamples> vdirs;
    explicit Rays(RTCDevice dev):device(dev){
        scene=rtcNewScene(dev);
        auto populate=[](auto& dir){
            for(size_t j=0;j<dir.size();j++){
                float u=(j+.5f)/dir.size(),a=j*2.39996323f;
                dir[j]=vec3(cos(a)*sqrt(u),sqrt(1-u),sin(a)*sqrt(u));
            }
        };
        populate(dirs);populate(vdirs);
    }
    ~Rays(){rtcReleaseScene(scene);}
    Rays(const Rays&)=delete;
    void add(const Batch& b){
        if(b.indices.empty())return;
        auto geo=rtcNewGeometry(device,RTC_GEOMETRY_TYPE_TRIANGLE);
        rtcSetSharedGeometryBuffer(geo,RTC_BUFFER_TYPE_VERTEX,0,RTC_FORMAT_FLOAT3,b.vertices.data(),
                                   offsetof(Vertex,p),sizeof(Vertex),b.vertices.size());
        rtcSetSharedGeometryBuffer(geo,RTC_BUFFER_TYPE_INDEX,0,RTC_FORMAT_UINT3,b.indices.data(),0,
                                   12,b.indices.size()/3);
        rtcCommitGeometry(geo);rtcAttachGeometry(scene,geo);rtcReleaseGeometry(geo);
    }
    float ray(vec3 p,vec3 dir,float t)const{
        RTCRay q{};
        q.org_x=p.x;q.org_y=p.y;q.org_z=p.z;
        q.dir_x=dir.x;q.dir_y=dir.y;q.dir_z=dir.z;
        q.tnear=.001f;q.tfar=t;q.mask=0xffffffff;
        rtcOccluded1(scene,&q);
        return q.tfar<0.f?0.f:1.f;
    }
    uint8_t vertex(const Vertex& v,bool sheltered)const{
        vec3 n=v.n;
        vec3 x=safe(cross(abs(n.y)>.87f?vec3(0,0,1):up,n)),z=cross(x,n);
        vec3 p=v.p+n*.022f;
        float sum=0;
        for(size_t j=0;j<vdirs.size();j++){
            vec3 q=vdirs[j];
            vec3 dir=q.x*x+q.y*n+q.z*z;
            float t=j%4==0?1.89f:j%4==1?.13f:.53f;
            sum+=ray(p,dir,t);
        }
        float value=sum/float(vdirs.size());
        if(!sheltered)value=mix(.23f,1.f,value);
        return uint8_t(4*int(.5f+63.5f*min(.992f,value)));
    }
    float floor(vec3 p,float scale,bool bay,const vector<vec3>& lights,uint32_t seed)const{
        float a=0,l=0,w=0;
        float phi=fract(seed*.618034f)*isle::tau;
        float c=cos(phi),s=sin(phi);
        for(size_t j=0;j<dirs.size();j++){
            vec3 q=dirs[j];
            vec3 dir(c*q.x-s*q.z,q.y,s*q.x+c*q.z);
            float reach=(j%5==0?.51f:j%5==1?1.37f:j%5==2?3.382f:2.227f)*scale;
            a+=ray(p,dir,reach);
        }
        a/=float(dirs.size());
        int sample=0;
        for(auto source:lights){
            vec3 to=source-p;
            float distance2=dot(to,to);
            float maxRange=bay?26.f:8.81f;
            if(distance2>maxRange*maxRange||to.y<.034f)continue;
            float falloff=1.f-ramp(.617f,1.f,sqrt(distance2)/maxRange);
            float weight=falloff*to.y/(distance2*sqrt(distance2)+.01f);
            for(int j=0;j<(bay?2:4);j++){
                int i=sample++;
                vec3 d=dirs[(i*11+seed)%dirs.size()];
                vec3 q=to+vec3(c*d.x-s*d.z,0,s*d.x+c*d.z)*vec3(bay?1.3f:.261f,0,1.091f);
                l+=weight*ray(p,q,.999f);
                w+=weight;
            }
        }
        float direct=w>0?l/w:1.f;
        return sat(.102f+.509f*a+.389f*direct);
    }
};
Field floorGrid(string name,const Kit& kit){
    Field f;
    auto begin=[&](float x,float z,float w,float d,int ppm,float height=0.f){
        f.rect={x,z,1.f/w,1.f/d};
        f.w=int(round(ppm*w));f.h=int(round(ppm*d));f.y=height;
    };
    if(kit.lighting>=5&&kit.lighting<=8){
        auto& room=rooms[int(kit.poses.front().size.w)-1];
        if(kit.lighting==8){
            begin(-68,0,136,56,8);
            for(int i=-5;i<=5;i++)for(int j=-1;j<=1;j++)
                f.lights.emplace_back(i*11.367f,10.567f,28+j*18.263f);
            for(int i=-5;i<=5;i++)for(int k:{-1,1})for(int s:{-1,1})
                f.lights.emplace_back(10.f*i+s*2.762f,-drop+6.85f,28+18.98f*k);
        }else{
            float h=fit[room.kind].height,d=fit[room.kind].depth;
            begin(-12,0,24,d,13);
            int rows=int((d-1)/4.54f);
            bool shop=h>7||room.kind==Workshop||room.kind==lab::Water||room.kind==Gas||room.kind==Grid;
            for(int i=-2;i<=2;i++)for(int j=0;j<rows;j++)
                f.lights.emplace_back(4.312f*i,h-(shop?1.142f:.486f),(j+.5f)*d/rows);
        }
    }else if(name=="lobby"){
        begin(-6,-4,12,12,15,55);
        for(int j:{-1,1})f.lights.emplace_back(j*3.451f,59.441f,5.341f);
    }else if(name=="car"){
        begin(-2,-2.2f,4,4.4f,24);
        for(int j:{-1,1})f.lights.emplace_back(j*1.439f,2.94f,0);
    }else if(name=="joint8"||name=="joint12"||
             (name.substr(0,4)=="link"&&name.back()=='0')){
        bool wide=kit.lighting==Rail||name=="joint12";
        begin(wide?-6:-4,-4,wide?12:8,8,17);
        bool vault=kit.lighting!=CleanWing&&kit.lighting!=Berths;
        for(float s:{-1.f,1.f})for(float t:{-1.f,1.f})
            f.lights.emplace_back(s*(vault?(wide?5.12f:3.12f):1.774f),vault?3.81f:2.89f,t*2);
    }
    return f;
}
void append(Bytes& v,const void* data,size_t size){
    if(!size)return;
    const auto p=static_cast<const uint8_t*>(data);
    v.insert(v.end(),p,p+size);
}
}
int main(int argc,char** argv)try{
    require(argc==2,"bake-research OUTPUT");
    RTCDevice device=rtcNewDevice("threads=2");
    require(bool(device),"Embree 4 unavailable");
    Research station;station.build();
    Bytes raw;
    vector<string> names(station.kits.size());
    for(auto& [name,index]:station.names)names[index]=name;
    for(size_t k=0;k<station.kits.size();k++){
        auto& kit=station.kits[k];
        auto& name=names[k];
        auto& a=kit.geo.solid;auto& b=kit.cabin;
        unsigned count=unsigned(a.vertices.size()+b.vertices.size());
        Field f=floorGrid(name,kit);
        uint32_t dims[]={uint32_t(k),count,unsigned(f.w),unsigned(f.h)};
        append(raw,dims,sizeof(dims));append(raw,&f.rect,sizeof(vec4));
        Rays rays(device);rays.add(a);rays.add(b);rtcCommitScene(rays.scene);
        double start=now();
        for(auto* mesh:{&a,&b}){
            Bytes vertices(mesh->vertices.size());
            #pragma omp parallel for schedule(dynamic,128)
            for(int i=0;i<int(vertices.size());i++)
                vertices[i]=rays.vertex(mesh->vertices[i],kit.lighting<10);
            append(raw,vertices.data(),vertices.size());
        }
        int n=f.w*f.h;
        vector<float> ao(n);
        bool bay=kit.lighting==8;
        #pragma omp parallel for schedule(dynamic,64)
        for(int i=0;i<n;i++){
            float x=f.rect.x+(i%f.w+.5f)/(f.rect.z*f.w);
            float z=f.rect.y+(i/f.w+.5f)/(f.rect.w*f.h);
            float y=bay&&abs(x)<56&&z>7&&z<49?-drop:f.y;
            auto q=vec3(x,y+.037f,z);
            ao[i]=rays.floor(q,bay?2.33f:1.f,bay,f.lights,uint32_t(i)+1777);
        }
        Bytes texture(n);
        for(int i=0;i<n;i++){
            // Small bilateral kernel retains tight contact shadows.
            float sum=0,weight=0;
            for(int z=-2;z<=2;z++)for(int x=-2;x<=2;x++){
                int id=clamp(i/f.w+z,0,f.h-1)*f.w+clamp(i%f.w+x,0,f.w-1);
                float w=exp(-.41f*(x*x+z*z)-13.f*square(ao[i]-ao[id]));
                sum+=ao[id]*w;weight+=w;
            }
            texture[i]=uint8_t(round(127*sat(sum/weight))*2);
        }
        append(raw,texture.data(),texture.size());
        if(n||count>4900)logMessage("%s %u vertices, %dx%d shadows, %.2fs",name.c_str(),count,f.w,f.h,now()-start);
    }
    rtcReleaseDevice(device);
    uLongf size=compressBound(raw.size());
    Bytes zipped(size);
    require(compress2(zipped.data(),&size,raw.data(),raw.size(),9)==Z_OK,"compression");
    uint32_t header[]={0x4c414201u,uint32_t(names.size()),uint32_t(raw.size())};
    std::ofstream out(argv[1],std::ios::binary);
    out.write(reinterpret_cast<char*>(header),sizeof(header));out.write(reinterpret_cast<char*>(zipped.data()),size);
    require(bool(out),"write field");
    logMessage("research lighting %zu -> %lu bytes",raw.size(),size+sizeof(header));
    return 0;
}catch(const std::exception& e){logMessage("Failed: %s",e.what());return 1;}
