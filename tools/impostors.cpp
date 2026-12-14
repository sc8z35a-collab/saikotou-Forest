// Rasterise the same trees used at arm's length as distant canopy impostors.
// Usage from repository root: compile with native/nature.cpp and libwebp.
#include "world.hpp"
#include <fstream>
#include <iterator>
extern "C" uint8_t* WebPDecodeRGBA(const uint8_t*,size_t,int*,int*);
extern "C" size_t WebPEncodeRGBA(const uint8_t*,int,int,int,float,uint8_t**);
extern "C" void WebPFree(void*);
using namespace isle;
namespace {
constexpr int res=1024;
vector<uint8_t*> mats;
vector<float> depth;
vector<vec4> img;
void load(const char* type,int count){
    for(int i=0;i<count;i++){
        char path[200];snprintf(path,sizeof(path),"assets/%s/%02d.webp",type,i);
        std::ifstream in(path,std::ios::binary);Bytes b((std::istreambuf_iterator<char>(in)),{});
        int w,h;
        mats.push_back(WebPDecodeRGBA(b.data(),b.size(),&w,&h));
        require(w==512&&h==512,path);
    }
}
void draw(const Batch& batch,bool alpha,int tree) {
    auto screen=[&](Vertex v){vec3 p=yawed(v.p,.49f);return vec3(.5f+p.x/20.f,.975f-p.y/23.f,p.z/res)*float(res);};
    for(size_t k=0;k<batch.indices.size();k+=3){
        auto& a=batch.vertices[batch.indices[k]];
        auto& b=batch.vertices[batch.indices[k+1]];
        auto& c=batch.vertices[batch.indices[k+2]];
        vec3 p=screen(a),q=screen(b),r=screen(c);
        ivec2 lo=max(ivec2(0),ivec2(min(p,min(q,r)))-1);
        ivec2 hi=min(ivec2(res-1),ivec2(max(p,max(q,r)))+1);
        mat2 basis(vec2(q-p),vec2(r-p));
        if(abs(determinant(basis))<.0001f)continue;
        auto inv=inverse(basis);
        for(int y=lo.y;y<=hi.y;y++)for(int x=lo.x;x<=hi.x;x++){
            vec2 bc=inv*(vec2(x,y)-vec2(p));float w=1-bc.x-bc.y;
            if(w<0||bc.x<0||bc.y<0)continue;
            int at=x+res*y;
            float z=p.z*w+q.z*bc.x+r.z*bc.y;
            if(z<depth[at])continue;
            vec3 tex=a.uv*w+b.uv*bc.x+c.uv*bc.y;
            ivec2 uv=ivec2(fract(vec2(tex))*512.f);
            const uint8_t white[]={255,255,255,255};
            int index=int(tex.z+.5f);
            const uint8_t* data=index==SolidColor?white:
                mats.at(index+(alpha?SurfaceCount:0))+(uv.y*512+uv.x)*4;
            if(data[3]<116)continue;
            vec3 base=vec3(data[0],data[1],data[2])/255.f;
            vec3 tint=(vec3(a.tint)*w+vec3(b.tint)*bc.x+vec3(c.tint)*bc.y)/160.f;
            vec3 n=safe(a.n*w+b.n*bc.x+c.n*bc.y);
            float light=.69f+.15f*n.y+.22f*ramp(.82f,.2f,float(y)/res);
            if(alpha)light+=.14f*max(0.f,dot(n,safe(vec3(.7f,.4f,.6f))));
            depth[at]=z;
            img[at]=vec4(base*tint*light,1);
        }
    }
}
}
int main(){
    load("surf",SurfaceCount);load("flora",16);
    for(int i=0;i<treeCount;i++){
        Model m=makeNatural(Form(i),0);
        depth.assign(res*res,-1000.f);
        img.assign(res*res,vec4(0));
        draw(m.solid,false,i);draw(m.leaf,true,i);
        vector<u8vec4> out;
        for(int y=0;y<res;y+=2)for(int x=0;x<res;x+=2){
            int p=y*res+x;
            vec4 c=img[p]+img[p+1]+img[p+res]+img[p+res+1];
            out.emplace_back(u8vec4(clamp(vec3(c)/max(1.f,c.a)*255.f,vec3(0),vec3(255)),min(c.a*85.f,255.f)));
        }
        uint8_t* data;
        auto n=WebPEncodeRGBA(reinterpret_cast<const uint8_t*>(out.data()),512,512,2048,89,&data);
        std::ofstream dest("assets/flora/"+std::to_string(16+i)+".webp",std::ios::binary);
        dest.write((char*)data,n);WebPFree(data);
        printf("Tree %d  %zu triangles, %zu bytes\n",i,(m.solid.indices.size()+m.leaf.indices.size())/3,n);
    }
    for(auto p:mats)WebPFree(p);
}
