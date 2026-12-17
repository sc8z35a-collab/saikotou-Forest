#pragma once
// Contact occlusion for the occupied parts of each high-rise slab.
// 12.5 cm samples at build time, integrated into a 25 cm R8 layer. Two
// scales of penumbra model small feet and the indirect shadow of cabinets.
#include "marine.hpp"
#include <fstream>

namespace isle::harukas {
inline void writeContact(const Vessel& v,const string& path){
    constexpr int nx=mapW*2,nz=mapD*2;
    constexpr float step=pitchMetres*.5f;
    Bytes result(contactBytes,255);
    auto o=lift(v.site.center,v.base);
    using Field=vector<float>;
    Field values(nx*nz),a(nx*nz),b(nx*nz);
    auto blur=[](const Field& input,Field& target,int radius,int pitch,int count,int lines,int stride){
        // Sliding box kernel with black outside the texture domain.
        for(int u=0;u<lines;++u){
            int start=u*stride;
            float sum=0;
            for(int j=-radius;j<count;++j){
                if(j+radius<count)sum+=input[start+(j+radius)*pitch];
                if(j>radius)sum-=input[start+(j-radius-1)*pitch];
                if(j>=0)target[start+j*pitch]=sum/(radius*2+1);
            }
        }
    };
    auto filter=[&](const Field& field,int radius){
        blur(field,a,radius,1,nx,nz,nx);
        blur(a,b,radius,nx,nz,nx,1);
    };
    for(int k=0;k<levels;k++){
        std::fill(values.begin(),values.end(),0.f);
        float datum=o.y+benchmark[k];
        auto project=[&](vec2 lo,vec2 hi,float low,float high){
            if(high<datum+.037f||low>datum+1.628f)return;
            lo-=plane(o)+gridStart;hi-=plane(o)+gridStart;
            float foot=max(.0f,low-datum);
            float t=(.559f+.441f*ramp(.0f,1.33f,high-datum))*exp(-foot*1.826f);
            if(t<.027f)return;
            ivec2 mn=max(ivec2(floor(lo/step)),ivec2(0)),mx=min(ivec2(ceil(hi/step)),ivec2(nx-1,nz-1));
            for(int z=mn.y;z<=mx.y;++z)for(int x=mn.x;x<=mx.x;++x){
                auto offset=max(vec2(0),abs((vec2(x,z)+.5f)*step-(lo+hi)*.5f)-(hi-lo)*.5f);
                float influence=t*sat(1-length(offset)/(.8f*step));
                values[z*nx+x]=max(values[z*nx+x],influence);
            }
        };
        for(auto& r:v.walls)project(plane(r.lo),plane(r.hi),r.lo.y,r.hi.y);
        for(auto& bar:v.rails){
            if(bar.y1<datum+.037f||bar.y0>datum+1.1f)continue;
            int count=1+int(length(bar.edge)/.392f);
            for(int i=0;i<count;++i){
                vec2 a=bar.start+bar.edge*(float(i)/count),z=a+bar.edge/float(count);
                project(min(a,z)-.5f*bar.width,max(a,z)+.5f*bar.width,bar.y0,bar.y1);
            }
        }
        filter(values,1);
        Field close=b;
        filter(close,3);
        Field broad=b;
        filter(broad,6);
        filter(b,4);
        for(int z=0;z<mapD;++z)for(int x=0;x<mapW;++x){
            int j=(z*nx+x)*2;
            auto average=[j](const Field& plane){
                return .25f*(plane[j]+plane[j+1]+plane[j+nx]+plane[j+nx+1]);
            };
            float distanceShadow=average(b);
            float shadow=.209f*average(close)+.253f*average(broad)+.318f*distanceShadow;
            float occlusion=1.f-sat(shadow);
            result[(k*mapD+z)*mapW+x]=uint8_t(round(occlusion*63.f))*4;
        }
    }
    uLongf len=compressBound(result.size());Bytes encoded(len);
    require(compress2(encoded.data(),&len,result.data(),result.size(),9)==Z_OK,"contact maps");
    std::ofstream stream(path,std::ios::binary);
    stream.write(reinterpret_cast<const char*>(encoded.data()),len);
    require(bool(stream),"write "+path);
    fprintf(stderr,"%s %lu bytes\n",path.c_str(),len);
}
} // namespace isle::harukas
