// Bake diffuse light transport on large planar faces of the actual game
// meshes. The direct pass tests finite area lights through the model. The
// second pass gathers that radiance over a cosine-weighted hemisphere.
// Embree and OpenMP are only used offline.
#include "host.hpp"
#include "research.hpp"
#include <embree4/rtcore.h>
#include <fstream>
#include <utility>
using namespace isle;
using namespace isle::lab;
using namespace isle::yard;
namespace {
using S=Scene;
struct Source {
    vec3 p,axis,u,v;
    float strength,temperature;
};
struct Chart {
    uint32_t stream,tri,first;
    int x,y,w,h;
    vec3 point,u,v,n,albedo;
    vec3 position(int i,int j)const{
        return point+u*((i+.5f)/w)+v*((j+.5f)/h)+n*.012f;
    }
    int offset(int i,int j,int stride)const{return x+i+(y+j)*stride;}
};
struct LightTransport {
    RTCDevice device;
    RTCScene scene;
    vector<Source> lamps;
    vector<Chart> faces;
    vector<int> lookup[2];
    const Batch* meshes[2];
    const Kit& kit;
    const string name;
    int area,width=0,height=0;
    bool bay;
    int lightSamples=16,cosineSamples=48;
    vec2 ambient;
    explicit LightTransport(RTCDevice dev,const Kit& piece,string tag):
        device(dev),scene(rtcNewScene(dev)),kit(piece),name(std::move(tag)),
        area(kit.lighting),bay(area==8),ambient(.112f,-.011f){
        meshes[0]=&kit.geo.solid;meshes[1]=&kit.cabin;
    }
    LightTransport(const LightTransport&)=delete;
    ~LightTransport(){rtcReleaseScene(scene);}
    void source(vec3 p,vec3 n,vec3 u,vec3 v,float energy,float tone){
        lamps.push_back({p,n,u,v,energy,tone});
    }
    void illuminate(){
        auto lamp=[&](vec3 p,float w,float d,float lum,float t){
            source(p,-up,X*(w*.5f),Z*(d*.5f),lum,t);
        };
        if(area==9){
            if(name=="car"){
                for(float s:signs)lamp({s*1.439f,2.991f,0},.215f,3.94f,3.81f,-.41f);
                ambient={.176f,-.019f};
            }
            return;
        }
        if(area>=10)return;
        if(area>=5){
            auto& r=rooms[int(kit.poses.front().size.w)-1];
            Type t=r.kind;
            float h=fit[t].height,d=fit[t].depth;
            if(bay){
                ambient={.063f,-.004f};
                for(int i=-5;i<=5;i++)for(int k=-1;k<=1;k++)
                    lamp({i*11.367f,10.614f,28+k*18.263f},2.54f,1.622f,55.f,-.09f);
                for(int i=-5;i<=5;i++)for(float k:signs)for(float s:signs){
                    vec3 p(10.f*i+s*2.762f,-drop+6.98f,28+19.173f*k);
                    source(p,safe(-up*.541f-Z*k),X*.442f,up*.253f,16.24f,-.54f);
                }
                for(int i=-1;i<=1;i++)for(float s:signs)for(int j=0;j<3;j++)
                    lamp({4.143f+37.f*i+1.427f*s,7.054f,12.228f+15.271f*j},1.35f,.881f,19.5f,.81f);
                return;
            }
            bool shop=h>7||t==Workshop||t==lab::Water||t==Gas||t==Grid;
            int rows=int((d-1)/4.54f);
            for(int i=-2;i<=2;i++)for(int j=0;j<rows;j++){
                vec3 p(4.312f*i,h-(shop?1.113f:.432f),(j+.5f)*d/rows);
                float amount=area==6?4.936f:area==7?7.033f:shop?10.463f:6.052f;
                if(t==Control&&i==0)amount*=.664f;
                if((t==Computing||t==Optics)&&i%2)amount*=.239f;
                float tone=area==6?.918f:area==7?-.471f:shop?.242f:-.229f;
                lamp(p,.481f,2.397f,amount,tone);
            }
            // Lamps in the gallery illuminate the OUTSIDE of the frontage.
            // The corridor is a separate mesh, cut for these openings.
            for(int j=-3;j<=3;j++){
                lamp({j*4.f+2.f,3.673f,-.981f},2.384f,.29f,6.174f,-.438f);
                lamp({j*4.f+2.f,3.673f,-6.981f},2.384f,.29f,5.32f,-.12f);
            }
            source({0,2.539f,.133f},-up,X*1.204f,Z*.051f,.769f,-.587f);
            if(t==Control){
                source({0,1.114f,10.61f},up,X*2.204f,Z*2.204f,1.973f,-1.f);
                for(int j=-2;j<=2;j++)
                    source({j*2.567f,2.7f,d-.41f},-Z,X*1.223f,up*1.036f,.834f,-1.f);
            }
            if(t==Garden)for(int i=0;i<4;i++)
                lamp({9.924f,2.563f,d*(.344f+i*.169f)},.87f,2.371f,1.482f,i%2?.448f:-.616f);
            if(area==7)ambient={.213f,-.067f};
            if(area==6)ambient={.172f,.058f};
            return;
        }
        const bool wall=name.size()>4&&name.substr(0,4)=="link"&&name.back()=='1';
        const bool closed=area==CleanWing||area==Berths;
        bool wide=area==Rail||name=="joint12";
        float x=closed?1.774f:wide?5.12f:3.12f,y=closed?2.903f:3.793f;
        float temp=area==Berths?.879f:area==CleanWing?-.333f:area==Rail?.18f:-.417f;
        float lum=closed?4.451f:wide?8.91f:6.734f;
        for(float s:signs)for(int j=-2;j<=1;j++){
            float z=2.f+j*4.f;
            if(wall)lamp({z,y,(wide?-6.f:-4.f)+s*x},closed?1.48f:2.286f,.33f,lum,temp);
            else lamp({s*x,y,z},closed?.576f:.283f,closed?1.475f:2.316f,lum,temp);
        }
        if(name=="carrier"||name.substr(0,5)=="joint")lamp({0,4.413f,0},1.f,1.071f,5.317f,.243f);
        if(name.size()>4&&name.substr(0,4)=="link"&&name.back()=='2')for(float s:signs){
            source({s*2.5f,2.334f,.564f},Z,X*.211f,up*.161f,.493f,1.f);
            source({s*2.5f,2.334f,-.564f},-Z,X*.211f,up*.161f,.493f,1.f);
        }
    }
    void build(int stream,uint32_t base){
        auto& b=*meshes[stream];
        if(b.indices.empty())return;
        auto g=rtcNewGeometry(device,RTC_GEOMETRY_TYPE_TRIANGLE);
        rtcSetSharedGeometryBuffer(g,RTC_BUFFER_TYPE_VERTEX,0,RTC_FORMAT_FLOAT3,b.vertices.data(),
                                   offsetof(Vertex,p),sizeof(Vertex),b.vertices.size());
        rtcSetSharedGeometryBuffer(g,RTC_BUFFER_TYPE_INDEX,0,RTC_FORMAT_UINT3,b.indices.data(),0,
                                   12,b.indices.size()/3);
        rtcCommitGeometry(g);rtcAttachGeometryByID(scene,g,stream);rtcReleaseGeometry(g);
        lookup[stream].assign(b.indices.size()/3,-1);
        vector<unsigned char> degree(b.vertices.size(),0);
        for(uint32_t v:b.indices)if(degree[v]<3)degree[v]++;
        auto& ix=b.indices;
        bool wall=name.size()>4&&name.substr(0,4)=="link"&&name.back()=='1';
        for(uint32_t j=0;j+5<ix.size();j+=3){
            auto k=ix[j];
            if(ix[j+1]!=k+1||ix[j+2]!=k+2||ix[j+3]!=k+2||ix[j+4]!=k+3||ix[j+5]!=k)continue;
            if(degree[k]!=2||degree[k+1]!=1||degree[k+2]!=2||degree[k+3]!=1)continue;
            const Vertex* p=&b.vertices[k];
            vec3 u=p[1].p-p[0].p,v=p[3].p-p[0].p;
            float w=length(u),h=length(v);
            const int mat=int(p->uv.z+.5f)%100;
            vec3 n=p[0].n,c=p->p+(u+v)*.5f;
            if(w<.157f||h<.157f||w*h<(bay?.849f:.274f))continue;
            if(length(p[2].p-p->p-u-v)>.017f||dot(n,p[2].n)<.999f)continue;
            if(mat==68||mat==Warm||mat==Cool||mat==Screen||mat==Dial||mat==Marker||mat==Graphic||
               mat==Flight||mat==MonitorBank||mat==Backlight||mat==Globe||mat==ElevatorDisplay)continue;
            // Discard unseen back faces of the excavation and slab.
            if(area>=5&&area<=8){
                const auto& room=rooms[int(kit.poses.front().size.w)-1];
                float d=fit[room.kind].depth,h=fit[room.kind].height;
                if(dot(n,up)<-.95f&&c.y<(bay?-drop-.01f:-.01f))continue;
                if(dot(n,up)>.95f&&c.y>h+.02f)continue;
                if(c.z>d-.04f&&n.z>.84f)continue;
                if(abs(c.x)>(bay?67.891f:11.971f)&&n.x*c.x>1.f)continue;
            }
            if(wall&&c.z>.19f&&n.z>0)continue;
            if(area<5&&c.y<-.145f)continue;
            if(area==9&&name=="car"&&((c.y>3.21f&&n.y>0)||(c.y<-.081f&&n.y<0)))continue;
            float ppm=bay?4.33f:area>=5&&area<9?8.25f:12.f;
            if((n.y>.976f&&abs(c.y)<.052f)||w*h>241.f)ppm*=.783f;
            int nx=clamp(int(ceil(w*ppm)),2,990),ny=clamp(int(ceil(h*ppm)),2,990);
            vec3 tone=vec3(p->tint)*.00625f;
            faces.push_back({uint32_t(stream),j/3,base+k,0,0,nx,ny,p->p,u,v,n,clamp(tone*tone,.055f,.718f)});
            j+=3;
        }
    }
    void pack(){
        // Each patch has its own inward half-texel border, and the filtering
        // footprint is clamped to its four end texel centres.
        std::stable_sort(faces.begin(),faces.end(),[](auto& a,auto& b){return a.h>b.h;});
        int total=0,largest=0;
        for(auto& f:faces){total+=f.w*f.h;largest=max(largest,f.w);}
        if(faces.empty())return;
        width=max(largest,min(2048,max(64,int(ceil(sqrt(total*1.23f)/64)*64))));
        int x=0,y=0,h=0;
        for(int i=0;i<int(faces.size());++i){
            auto& a=faces[i];
            if(x+a.w>width){y+=h;x=h=0;}
            a.x=x;a.y=y;h=max(h,a.h);x+=a.w;
            auto& table=lookup[a.stream];
            table[a.tri]=table[a.tri+1]=i;
        }
        height=y+h;
        require(width<=2048&&height<=2048,"Excessive transport map");
    }
    float visibility(vec3 p,vec3 d)const{
        RTCRay q{};
        q.org_x=p.x;q.org_y=p.y;q.org_z=p.z;
        q.dir_x=d.x;q.dir_y=d.y;q.dir_z=d.z;
        q.tnear=.00011f;q.tfar=.997f;q.mask=0xffffffffu;
        rtcOccluded1(scene,&q);
        return q.tfar>=0.f?1.f:0.f;
    }
    vec2 direct(vec3 p,vec3 n,uint32_t seed)const{
        vec2 sum(0);
        Random rng(mixbits(seed));
        for(auto& l:lamps){
            vec3 d=l.p-p;
            float dd=dot(d,d);
            float limit=bay?37.f:16.f;
            if(dd>limit*limit)continue;
            float cosA=dot(d,n),cosB=-dot(d,l.axis);
            if(cosA<.002f||cosB<.001f)continue;
            float den=dd+.543f;
            float est=l.strength*cosA*cosB/(den*den);
            if(est<.001f)continue;
            int count=est>.09f?lightSamples:est>.016f?max(1,lightSamples/2):1;
            float x=rng(),y=rng(),energy=0;
            for(int j=0;j<count;j++){
                vec3 dir=d+l.u*(2.f*fract(x+float(j)/count)-1.f)+l.v*(2.f*fract(y+.618034f*j)-1.f);
                float r2=dot(dir,dir)+.764f;
                float f=max(0.f,dot(dir,n))*max(0.f,-dot(l.axis,dir))/(r2*r2);
                if(f>0)energy+=f*visibility(p,dir);
            }
            sum+=(l.strength*energy/count)*vec2(1,l.temperature);
        }
        return sum;
    }
    vec2 incident(vec3 p,vec3 dir,const vector<vec2>& image)const{
        RTCRayHit rh{};
        auto& r=rh.ray;auto& t=rh.hit;
        r.org_x=p.x;r.org_y=p.y;r.org_z=p.z;
        r.dir_x=dir.x;r.dir_y=dir.y;r.dir_z=dir.z;
        r.mask=0xffffffffu;r.tnear=.002f;r.tfar=bay?32.f:13.f;
        t.geomID=RTC_INVALID_GEOMETRY_ID;
        rtcIntersect1(scene,&rh);
        if(t.geomID==RTC_INVALID_GEOMETRY_ID)return ambient*1.513f;
        int which=lookup[t.geomID][t.primID];
        if(which<0){
            auto& b=*meshes[t.geomID];
            auto& v=b.vertices[b.indices[3*t.primID]];
            int m=int(v.uv.z+.5f)%100;
            if(m==68||m==Screen||m==Dial||m==Globe||m==MonitorBank||m==Flight)return {.67f,-.622f};
            // The key lights are already importance sampled in the first pass.
            if(m==Cool||m==Warm||m==Marker)return ambient;
            vec3 tone=vec3(v.tint)*.00625f;
            return vec2(.139f*dot(tone,tone)*.3333f,.078f*(tone.r-tone.b));
        }
        const Chart& f=faces[which];
        if(dot(f.n,dir)>=0.f)return ambient*.29f;
        bool first=t.primID==f.tri;
        float s=first?t.u+t.v:1.f-t.u-t.v,q=first?t.v:1.f-t.v;
        int ix=clamp(int(s*f.w),0,f.w-1),iy=clamp(int(q*f.h),0,f.h-1);
        vec2 light=image[f.offset(ix,iy,width)]+ambient;
        float rho=dot(f.albedo,vec3(.263f,.649f,.088f));
        float kelvin=clamp((f.albedo.r-f.albedo.b)*1.654f,-.711f,.711f);
        return rho*vec2(light.x,light.y+light.x*kelvin);
    }
    vec2 bounce(vec3 p,vec3 n,uint32_t seed,const vector<vec2>& image)const{
        vec3 x=safe(cross(abs(n.y)<.97f?up:Z,n)),z=cross(x,n);
        vec2 sum(0);
        Random rng(mixbits(seed+3589));
        float phase=rng()*isle::tau;
        for(int j=0;j<cosineSamples;j++){
            float s=(j+.5f)/cosineSamples,a=j*2.39996323f+phase;
            vec3 dir=(x*cos(a)+z*sin(a))*sqrt(s)+n*sqrt(1.f-s);
            sum+=incident(p,dir,image);
        }
        return sum*(.914f/cosineSamples);
    }
    Bytes solve(){
        vector<vec2> d(width*height),b(width*height);
        struct Row{uint32_t face;int j;};
        vector<Row> rows;
        for(uint32_t i=0;i<faces.size();i++)
            for(int j=0;j<faces[i].h;j++)rows.push_back({i,j});
        rtcCommitScene(scene);
        #pragma omp parallel for schedule(dynamic,32)
        for(int k=0;k<int(rows.size());k++){
            const auto& f=faces[rows[k].face];
            int j=rows[k].j;
            for(int i=0;i<f.w;i++){
                int id=f.offset(i,j,width);
                d[id]=direct(f.position(i,j),f.n,id+457);
            }
        }
        #pragma omp parallel for schedule(dynamic,32)
        for(int k=0;k<int(rows.size());k++){
            const auto& f=faces[rows[k].face];
            int j=rows[k].j;
            for(int i=0;i<f.w;i++){
                int id=f.offset(i,j,width);
                b[id]=bounce(f.position(i,j),f.n,id+26,d);
            }
        }
        // Smooth the indirect pass more broadly than the direct pass. Never
        // filter across a chart seam, even on a 2-pixel instrument housing.
        Bytes pixels(2*width*height);
        #pragma omp parallel for schedule(dynamic,32)
        for(int k=0;k<int(rows.size());k++){
            const auto& f=faces[rows[k].face];
            int j=rows[k].j;
            for(int i=0;i<f.w;i++){
                int id=f.offset(i,j,width);
                vec2 a(0),iLight(0);
                float total=0,totalB=0;
                for(int y=-2;y<=2;y++)for(int x=-2;x<=2;x++){
                    int pos=f.offset(clamp(i+x,0,f.w-1),clamp(j+y,0,f.h-1),width);
                    float r2=x*x+y*y,di=d[pos].x-d[id].x;
                    float wx=exp(-.61f*r2-6.41f*di*di);
                    float wy=exp(-.212f*r2);
                    a+=wx*d[pos];iLight+=wy*b[pos];
                    total+=wx;totalB+=wy;
                }
                vec2 L=a/total+iLight/totalB+ambient;
                float tone=L.y/max(.13f,L.x);
                pixels[2*id]=uint8_t(round(sqrt(sat(L.x*.5f))*251));
                pixels[2*id+1]=uint8_t(4*round(sat(.5f+.5f*tone)*63.f));
            }
        }
        return pixels;
    }
    void write(std::ofstream& out,uint32_t verts){
        illuminate();
        double start=now();
        if(!lamps.empty()){
            build(0,0);build(1,uint32_t(meshes[0]->vertices.size()));
            pack();
        }
        Bytes zipped;
        vector<LightPatch> rects;
        if(!faces.empty()){
            auto data=solve();
            uLongf size=compressBound(data.size());
            zipped.resize(size);
            require(compress2(zipped.data(),&size,data.data(),data.size(),9)==Z_OK,"compress transport");
            zipped.resize(size);
            for(auto& f:faces){
                auto point=[](int p,int size){return uint16_t(round((p+.5)*65535/size));};
                rects.push_back({f.first,point(f.x,width),point(f.y,height),
                                 point(f.x+f.w-1,width),point(f.y+f.h-1,height)});
            }
            logMessage("  %-12s %u patches, %dx%d, %lu bytes, %.2fs",name.c_str(),uint32_t(faces.size()),
                       width,height,(unsigned long)zipped.size(),now()-start);
        }
        uint32_t h[]={verts,uint32_t(width),uint32_t(height),uint32_t(rects.size()),uint32_t(zipped.size())};
        out.write(reinterpret_cast<char*>(h),sizeof(h));
        if(!rects.empty()){
            out.write(reinterpret_cast<char*>(rects.data()),rects.size()*sizeof(LightPatch));
            out.write(reinterpret_cast<char*>(zipped.data()),zipped.size());
        }
        require(bool(out),"Failed to write transfer data");
    }
};
}
int main(int argc,char** argv)try{
    require(argc==2,"bake-transfer OUTPUT");
    auto device=rtcNewDevice("threads=2");
    require(bool(device),"Embree unavailable");
    Research station;station.build();
    vector<string> names(station.kits.size());
    for(auto& [name,id]:station.names)names[id]=name;
    std::ofstream out(argv[1],std::ios::binary);
    uint32_t h[]={0x3149524c,uint32_t(names.size())};
    out.write(reinterpret_cast<char*>(h),sizeof(h));
    int total=0,texels=0;
    for(size_t i=0;i<station.kits.size();++i){
        auto& k=station.kits[i];
        LightTransport surface(device,k,names[i]);
        surface.write(out,uint32_t(k.geo.solid.vertices.size()+k.cabin.vertices.size()));
        total+=int(surface.faces.size());texels+=surface.width*surface.height;
    }
    logMessage("Diffuse transfer: %d patches in %d texels, %lu bytes",total,texels,(unsigned long)out.tellp());
    rtcReleaseDevice(device);return 0;
}catch(const std::exception& e){logMessage("Transport failed: %s",e.what());return 1;}
