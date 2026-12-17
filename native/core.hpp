#pragma once
#include "sites.hpp"
#include "surfaces.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/constants.hpp>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <functional>
#include <algorithm>
#include <memory>
#include <limits>
#include <stdexcept>
#include <zlib.h>
#include <GLES3/gl3.h>

namespace isle {
using std::vector;
using std::string;
using Bytes=vector<uint8_t>;
constexpr float pi=3.14159265359f, tau=2*pi;
constexpr vec3 up(0,1,0);
inline float sat(float a){return clamp(a,0.f,1.f);}
inline float ease(float a){a=sat(a);return a*a*(3.f-2.f*a);}
inline float ramp(float a,float b,float v){return ease((v-a)/(b-a));}
inline float approach(float a,float b,float speed,float dt){return mix(a,b,1.f-std::exp(-dt*speed));}
inline float square(float a){return a*a;}
inline float angleDiff(float a,float b){return std::remainder(b-a,tau);}
inline vec2 plane(vec3 a){return {a.x,a.z};}
inline vec3 lift(vec2 a,float y=0){return {a.x,y,a.y};}
inline vec3 safe(vec3 v,vec3 fallback=up){float n=dot(v,v);return n>1.e-10f?v*inversesqrt(n):fallback;}
inline vec2 safe2(vec2 v){float n=dot(v,v);return n>1.e-10f?v*inversesqrt(n):vec2(0,0);}
inline vec2 rotate2(vec2 p,float a){return {cos(a)*p.x-sin(a)*p.y,sin(a)*p.x+cos(a)*p.y};}
inline vec3 yawed(vec3 p,float a){return lift(rotate2(plane(p),a),p.y);}
inline vec3 forward(float a){return {sin(a),0,-cos(a)};}
inline vec3 lateral(float a){return {cos(a),0,sin(a)};}
inline vec3 ray(float a,float dy,float d){return {cos(a)*d,dy,sin(a)*d};}
inline uint32_t mixbits(uint32_t x){
    x^=x>>16;x*=0x7feb352dU;x^=x>>15;x*=0x846ca68bU;return x^(x>>16);
}
struct Random {
    uint32_t seed;
    explicit Random(uint32_t s):seed(s){}
    uint32_t bits(){seed+=0x9e3779b9U;return mixbits(seed);}
    float operator()(float a=0,float b=1){return a+(b-a)*float(bits()>>8)*(1.f/16777216.f);}
    int index(int n){return int(bits()%uint32_t(n));}
    vec3 jitter(float k){return {(*this)(-k,k),(*this)(-k,k),(*this)(-k,k)};}
};
void logMessage(const char *pattern,...);
inline void require(bool ok,const string& msg){if(!ok)throw std::runtime_error(msg);}
struct Image {int w=0,h=0;Bytes rgba;};
struct Storage {
    std::function<Bytes(const string&)> read;
    std::function<Image(const string&)> image;
    string saveDir;
    string text(const string& path)const{auto b=read(path);return string(b.begin(),b.end());}
};

struct Relief {
    static constexpr int width=1153,height=2945,sw=577,sh=1473;
    static constexpr int cx=576,cz=1472;
    vector<uint16_t> elevation;
    vector<u8vec4> soilMap;
    std::array<float,springs.size()> levels{};
    void load(const Storage& disk){
        const Bytes z=disk.read("world/relief.bin");
        elevation.resize(width*height);
        soilMap.resize(sw*sh);
        const size_t a=sizeof(uint16_t)*elevation.size(), b=sizeof(u8vec4)*soilMap.size();
        Bytes raw(a+b+sizeof(levels));
        uLongf n=raw.size();
        require(uncompress(raw.data(),&n,z.data(),z.size())==Z_OK && n==raw.size(),"Island height data failed checksum");
        std::memcpy(elevation.data(),raw.data(),a);
        std::memcpy(soilMap.data(),raw.data()+a,b);
        std::memcpy(levels.data(),raw.data()+a+b,sizeof(levels));
    }
    float vertex(int x,int z)const {
        return .005f*float(elevation[clamp(z+cz,0,height-1)*width+clamp(x+cx,0,width-1)])-64.f;
    }
    float at(vec2 p)const{
        int x=int(floor(p.x)),z=int(floor(p.y));
        float u=p.x-x,v=p.y-z;
        if(u+v<=1.f)return vertex(x,z)*(1-u-v)+vertex(x+1,z)*u+vertex(x,z+1)*v;
        return vertex(x+1,z+1)*(u+v-1)+vertex(x+1,z)*(1-v)+vertex(x,z+1)*(1-u);
    }
    vec3 point(vec2 p,float offset=0)const{return lift(p,at(p)+offset);}
    vec3 normal(vec2 p)const{
        return safe(vec3(at(p-vec2(1,0))-at(p+vec2(1,0)),2,at(p-vec2(0,1))-at(p+vec2(0,1))));
    }
    vec4 soil(vec2 p)const{
        vec2 t=clamp((p+vec2(cx,cz))*.5f,vec2(0),vec2(sw-1.01f,sh-1.01f));
        int j=int(t.y)*sw+int(t.x);
        vec2 f=fract(t);
        return mix(mix(vec4(soilMap[j]),vec4(soilMap[j+1]),f.x),
                   mix(vec4(soilMap[j+sw]),vec4(soilMap[j+sw+1]),f.x),f.y)*(1.f/255.f);
    }
    int spring(vec2 p)const{
        for(size_t i=0;i<springs.size();i++){
            vec2 d=(p-springs[i])*vec2(.72f,1.f);
            if(dot(d,d)<29.f)return int(i);
        }
        return -1;
    }
    float water(vec2 p)const{int i=spring(p);return i<0?0.f:levels[i];}
    float depth(vec2 p)const{return water(p)-at(p);}
};
struct View {
    vec3 eye{0,0,0}, aim{0,0,-1}, front{0,0,-1}, right{1,0,0}, top{0,1,0};
    float fov=60,aspect=2,nearZ=.055f,farZ=1480.f,roll=0;
    mat4 vp{1},invVP{1},v{1};
    void set(vec3 from,vec3 to,float deg,float a,float tilt=0,float farClip=1480.f){
        eye=from;aim=to;fov=deg;aspect=a;roll=tilt;farZ=farClip;
        // At altitude the closest geometry is hundreds of metres away.
        // Keep distant crowns and water in distinct 24-bit depth intervals.
        nearZ=from.y>340.f?6.f:.055f;
        front=safe(aim-eye);
        right=safe(cross(front,up),vec3(1,0,0));
        top=cross(right,front);
        top=top*cos(roll)+right*sin(roll);
        right=cross(front,top);
        v=lookAt(eye,aim,top);
        vp=perspective(radians(fov),aspect,nearZ,farZ)*v;
        invVP=inverse(vp);
    }
    vec3 screen(vec3 p)const{
        vec4 clip=vp*vec4(p,1);
        return vec3(vec2(clip)/max(.0001f,clip.w)*vec2(.5f,-.5f)+.5f,clip.w);
    }
    vec3 direction(vec2 screen)const{
        vec2 uv=(screen-.5f)*2.f*tan(radians(fov)*.5f);
        return safe(front+right*(uv.x*aspect)-top*uv.y);
    }
};
struct Frustum{
    vec4 eq[6];
    explicit Frustum(mat4 m){
        mat4 a=transpose(m);
        for(int i=0;i<6;i++){
            eq[i]=a[3]+a[i/2]*(i%2?-1.f:1.f);
            eq[i]/=max(length(vec3(eq[i])),.00001f);
        }
    }
    bool visible(vec3 center,float r)const{
        for(const auto& p:eq)if(dot(p,vec4(center,1))<-r)return false;
        return true;
    }
    bool box(vec3 center,vec3 halfSize)const{
        for(const auto& p:eq)
            if(dot(p,vec4(center,1))+dot(abs(vec3(p)),halfSize)<0)return false;
        return true;
    }
};
} // namespace isle
