#pragma once
#include "vehicle.hpp"
#include "concept_atlas.hpp"

namespace isle::coach {
// Material codes are local to the automotive shader. Windows are drawn last.
enum Finish { Lacquer, Trim, Alloy, Tire, Bright, Glass, Print, Amber, Stop, Head, Mirror,
              Leather, PaintLine, Marker, Reverse, Tread, SideGlass,
              Prismatic, Porcelain, Lumen, RedLumen, Gauge, LED, Weft, Carbon, Smoked, Dial, Indigo };
constexpr vec3 coal(.055f,.061f,.068f),rubber(.096f,.101f,.113f),chrome(.76f,.79f,.83f);
constexpr vec3 across(1,0,0),aft(0,0,1);
constexpr float signs[]={-1.f,1.f};
constexpr vec4 atlas[]={
    {0,0,432,132},{444,0,108,132},{564,0,190,132},{768,0,158,98},
    {0,144,352,108},{364,144,338,108},{716,144,300,50},
    {0,264,384,122},{396,264,162,168},{568,264,128,64},{708,264,90,90},
    {813,264,88,88},{713,375,125,55},{0,404,203,35},{211,404,171,32},
    {0,450,1010,274},{0,738,1010,274}
};
inline vec2 panel(int index,vec2 uv){
    if(index<0)return uv;
    vec4 r=index>=100?conceptAtlas[index-100]:atlas[index];
    return (vec2(r)+1.5f+uv*(vec2(r.z,r.w)-3.f))/1024.f;
}
// Continuous normals across each curved patch, with explicit creases at its borders.
template<class F>
void surface(Batch& b,int nx,int ny,int finish,vec3 tint,vec3 outward,F sample,int print=-1){
    auto base=uint32_t(b.vertices.size());
    for(int j=0;j<=ny;++j)for(int i=0;i<=nx;++i){
        vec2 t(float(i)/nx,float(j)/ny);
        b.put(sample(t.x,t.y),outward,panel(print,{t.x,1-t.y}),finish,tint);
    }
    uint32_t step=nx+1;
    auto at=[&](uint32_t k){return b.vertices[k].p;};
    for(int j=0;j<=ny;++j)for(int i=0;i<=nx;++i){
        uint32_t k=base+j*step+i;
        vec3 dx=at(k+(i<nx))-at(k-(i>0));
        vec3 dy=at(k+(j<ny?step:0))-at(k-(j>0?step:0));
        vec3 normal=safe(cross(dx,dy),outward);
        b.vertices[k].n=normal*(dot(normal,outward)<0?-1.f:1.f);
        if(i&&j)b.face(k-step-1,k-step,k,k-1);
    }
}
template<class F>
void line(Batch& b,F point,int count,float radius,int mat=Trim,vec3 tint=coal,int sides=5){
    vec3 prev=point(0.f);
    for(int i=1;i<=count;++i){
        vec3 p=point(float(i)/count);
        b.rod(prev,p,radius,radius,mat,tint,sides);
        prev=p;
    }
}
inline float profile(float t,std::initializer_list<vec2> keys){
    auto a=keys.begin();
    if(t<=a->x)return a->y;
    for(auto b=a+1;b!=keys.end();a=b++){
        if(t<=b->x)return mix(a->y,b->y,(t-a->x)/(b->x-a->x));
    }
    return a->y;
}
// Rounded rectangles for recessed lights, mirrors, vents, handles and embossed trim.
template<class F>
void insert(Batch& b,F sample,vec2 dim,float radius,int mat,vec3 color,vec3 outward,int print=-1,bool flip=false){
    auto put=[&](vec2 t){
        vec3 p=sample(t);
        vec3 n=safe(cross(sample(t+vec2(.01,0))-p,sample(t+vec2(0,.01))-p),outward);
        if(dot(n,outward)<0)n=-n;
        vec2 uv=t/dim+vec2(.5f);
        if(flip)uv.x=1-uv.x;
        return b.put(p,n,panel(print,{uv.x,1-uv.y}),mat,color);
    };
    float r=min(radius,min(dim.x,dim.y)*.49f);
    int nx=dim.x>=.35f?22:6,ny=dim.y>=.12f?14:8;
    for(int j=0;j<=ny;j++){
        float y=dim.y*(j/float(ny)-.5f);
        float cut=max(0.f,abs(y)-dim.y*.5f+r);
        float half=dim.x*.5f-r+sqrt(max(0.f,r*r-cut*cut));
        for(int i=0;i<=nx;i++){
            auto k=put(vec2(half*(2.f*i/nx-1),y));
            if(i&&j)b.face(k-nx-2,k-nx-1,k,k-1);
        }
    }
}
inline void badge(Batch& b,vec3 center,vec3 right,vec3 vertical,vec2 dim,float round,int finish,vec3 color,int print=-1){
    insert(b,[&](vec2 d){return center+right*d.x+vertical*d.y;},dim,round,finish,color,safe(cross(right,vertical)),print);
}

} // namespace isle::coach
