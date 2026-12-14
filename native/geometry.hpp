#pragma once
#include "core.hpp"

namespace isle {
// Local-space mesh with per-vertex occlusion, material index and wind weight.
struct Vertex {
    vec3 p,n;
    vec3 uv;
    u8vec4 tint;
};
struct Batch {
    vector<Vertex> vertices;
    vector<uint32_t> indices;
    void clear(){vertices.clear();indices.clear();}
    uint32_t put(vec3 p,vec3 n,vec2 uv,float s,vec3 tone=vec3(1),float flex=0){
        vertices.push_back({p,n,{uv,s},u8vec4(clamp(tone*160.f,vec3(0),vec3(255)),sat(flex)*255.f)});
        return uint32_t(vertices.size()-1);
    }
    void tri(uint32_t a,uint32_t b,uint32_t c){indices.insert(indices.end(),{a,b,c});}
    void face(uint32_t a,uint32_t b,uint32_t c,uint32_t d){indices.insert(indices.end(),{a,b,c,c,d,a});}
    void quad(vec3 a,vec3 b,vec3 c,vec3 d,int s,vec3 tone=vec3(1),vec2 repeat=vec2(1),vec2 off=vec2(0),vec3 normal=vec3(0)){
        vec3 n=safe(normal,safe(cross(b-a,d-a)));
        uint32_t v=put(a,n,off+vec2(0,repeat.y),s,tone);
        put(b,n,off+repeat,s,tone);
        put(c,n,off+vec2(repeat.x,0),s,tone);
        put(d,n,off,s,tone);
        face(v,v+1,v+2,v+3);
    }
    // Oriented block. x, y and z are the full side vectors.
    void boxAxes(vec3 o,vec3 x,vec3 y,vec3 z,int s,vec3 shade=vec3(1),float scale=1.7f,vec2 phase=vec2(0)){
        vec3 l(length(x),length(y),length(z));
        l/=max(.0001f,scale);
        if(dot(cross(x,y),z)<0)z=-z;
        vec3 a=o-(x+y+z)*.5f;
        vec3 b=a+x,c=b+y,d=a+y;
        quad(a+z,b+z,c+z,d+z,s,shade,{l.x,l.y},phase);
        quad(b,a,d,c,s,shade,{l.x,l.y},phase);
        quad(a,a+z,d+z,d,s,shade,{l.z,l.y},phase);
        quad(b+z,b,c,c+z,s,shade,{l.z,l.y},phase);
        quad(d+z,c+z,c,d,s,shade,{l.x,l.z},phase);
        quad(a,b,b+z,a+z,s,shade*.85f,{l.x,l.z},phase);
    }
    void box(vec3 o,vec3 size,int s,vec3 tone=vec3(1),float scale=1.7f,float yaw=0,vec2 phase=vec2(0)){
        boxAxes(o,lateral(yaw)*size.x,up*size.y,-forward(yaw)*size.z,s,tone,scale,phase);
    }
    void beam(vec3 a,vec3 b,float w,float d,int s,vec3 tone=vec3(1),float scale=1.7f,vec3 ref=up){
        vec3 x=b-a;
        if(dot(x,x)<1e-9f)return;
        if(abs(dot(normalize(x),ref))>.99f)ref=vec3(0,0,1);
        vec3 z=safe(cross(x,ref),vec3(1,0,0)),y=safe(cross(z,x));
        boxAxes((a+b)*.5f,x,y*w,z*d,s,tone,scale,vec2(fract(2.11f*a.x),fract(a.z*1.214f)));
    }
    void rod(vec3 a,vec3 b,float r1,float r2,int s,vec3 tone=vec3(1),int sides=7,bool caps=false,float tex=.9f,float v=0){
        vec3 d=b-a;
        float len=length(d);if(len<.00001f)return;
        d/=len;
        vec3 x=safe(cross(d,abs(d.z)<.975?vec3(0,0,1):up)),z=cross(x,d);
        uint32_t start=uint32_t(vertices.size());
        for(int i=0;i<=sides;++i){
            float t=float(i)/sides;
            vec3 n=x*cos(t*tau)+z*sin(t*tau);
            vec3 norm=safe(n+d*((r1-r2)/len));
            float u=t*max(.12f,(r1+r2)*pi/tex);
            uint32_t k=put(a+n*r1,norm,{u,v+len/tex},s,tone*.89f);
            put(b+n*r2,norm,{u,v},s,tone);
            if(i)face(k-2,k-1,k+1,k);
        }
        if(caps)for(int e=0;e<2;e++){
            vec3 o=e?b:a,normal=e?d:-d;
            uint32_t m=put(o,normal,vec2(.5),s,tone);
            for(int i=0;i<=sides;i++){
                vec3 p=vertices[start+i*2+e].p;
                uint32_t j=put(p,normal,vec2(.5)+vec2(dot(p-o,x),dot(p-o,z))/tex,s,tone);
                if(i)tri(m,j-e,j-1+e);
            }
        }
    }
    void ellipsoid(vec3 o,vec3 radius,int s,vec3 tone=vec3(1),int segments=10,int rings=6,float yaw=0,float tiltx=0,float zrot=0){
        mat3 rot=mat3(rotate(rotate(rotate(mat4(1),-yaw,up),tiltx,vec3(1,0,0)),zrot,vec3(0,0,1)));
        for(int j=0;j<=rings;j++)for(int i=0;i<=segments;i++){
            float v=float(j)/rings,u=float(i)/segments;
            vec3 n=ray(u*tau,-cos(v*pi),sin(v*pi));
            uint32_t k=put(o+rot*(n*radius),rot*safe(n/max(radius,vec3(.001))),{u,1-v},s,tone*(.82f+.18f*v));
            if(i&&j)face(k-segments-2,k-1,k,k-segments-1);
        }
    }
    void card(vec3 foot,vec3 tip,vec3 side,vec3 n,int tile,vec3 tone=vec3(1),float bend=1,vec2 range=vec2(0,1),float lower=0){
        side*=.5f;
        uint32_t k=put(foot-side,n,{0,1-range.x},tile,tone*.79f,lower);
        put(foot+side,n,{1,1-range.x},tile,tone*.79f,lower);
        put(tip+side,n,{1,1-range.y},tile,tone,bend);
        put(tip-side,n,{0,1-range.y},tile,tone,bend);
        face(k,k+1,k+2,k+3);
    }
    void append(const Batch& other,vec3 off=vec3(0),mat3 m=mat3(1),vec3 tint=vec3(1)){
        uint32_t n=uint32_t(vertices.size());
        mat3 nm=transpose(inverse(m));
        for(auto v:other.vertices){
            v.p=m*v.p+off;v.n=safe(nm*v.n);
            v.tint=u8vec4(min(vec3(v.tint)*tint,vec3(255)),v.tint.a);
            vertices.push_back(v);
        }
        for(auto i:other.indices)indices.push_back(n+i);
    }
};
struct Model { Batch solid,leaf; };
struct Instance {
    vec4 origin;
    vec4 size;
    Instance(vec3 p=vec3(0),float a=0,vec3 sc=vec3(1),float shade=1):origin(p,a),size(sc,shade){}
};
} // namespace isle
