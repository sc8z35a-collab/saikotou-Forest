#include "estate.hpp"
namespace isle::yard {
void Estate::glazing(vec2 a,vec2 b,float y,float high,float pitch){
    window(a,b,y+.021f,high-.043f,pitch,.043f,graf,true,false,{.324f,.396f,.41f});
    vec3 p=lift(a,y+.024f),q=lift(b,y+.024f);
    strip(p,q,.049f,.153f,finish(3,1),white);
    strip(lift(a,high-.04f),lift(b,high-.04f),.083f,.169f,finish(3,0),white);
}
void Estate::sill(vec2 a,vec2 b,float y,float h){
    vec3 u=lift(a,y),v=lift(b,y);
    int n=max(1,int(ceil(distance(a,b)/1.52f)));
    vec3 d=safe(v-u);
    for(int i=0;i<n;i++){
        vec3 l=mix(u,v,float(i)/n)+d*.008f,r=mix(u,v,(i+1.f)/n)-d*.008f;
        face(l,r,r+up*h,l+up*h,Clear,{.417f,.529f,.586f});
        line(l,l+up*h,.007f,Titanium,steel,5);
    }
    strip(u,v,.077f,.066f,Titanium,steel);
    line(u+up*h,v+up*h,.012f,Titanium,chrome,6);
    rail(a,b,y-.091f,y+h,.032f,false);
}
void Estate::foundation(){
    // Survey axes in metres from the NW corner of a 42 000 x 22 400 lot.
    // Split at the outlines of the pool and the recessed fire terrace.
    auto base=[&](float l,float r,float a,float b,int surface=limestone){
        box({(l+r)*.5f,.318f,(a+b)*.5f},{r-l,.862f,b-a},concrete,whitish);
        barrier({(l+r)*.5f,.282f,(a+b)*.5f},{r-l,.741f,b-a},false);
        floor(l,r,a,b,GF,.143f,surface,white);
    };
    base(0,42,0,.8f);
    base(0,29.6f,.8f,5.1f);
    base(0,25.8f,5.1f,5.8f);
    base(25.8f,29.6f,5.1f,9.1f,finish(5,0));
    base(0,2.2f,5.8f,15.8f);
    base(2.2f,11.4f,5.8f,10.1f,finish(5,3));
    base(2.2f,11.4f,10.1f,15.8f,finish(0,4));
    base(11.4f,16.2f,5.8f,15.8f,finish(5,6));
    base(16.2f,25.8f,5.8f,15.8f,finish(5,4));
    base(25.8f,29.6f,9.1f,15.8f,finish(6,7));
    base(29.6f,40.4f,.8f,6.3f,finish(4,2));
    base(29.6f,40.4f,6.3f,11.6f,finish(5,0));
    base(40.4f,42,.8f,11.6f);
    base(29.6f,42,11.6f,15.8f);
    base(0,42,15.8f,17.9f);
    base(0,4.6f,17.9f,22.4f);
    base(4.6f,10.6f,17.9f,18.f);
    base(4.6f,10.6f,21.6f,22.4f);
    base(10.6f,11.6f,17.9f,22.4f);
    base(11.6f,26.f,21.9f,22.4f,finish(4,8));
    base(26,42,17.9f,22.4f);
    floor(4.6f,10.6f,18,21.6f,.45f,.588f,finish(5,2),white);
    // A walkable strip at three edges permits an ordinary step back up.
    for(float z:{18.116f,21.481f})floor(4.6f,10.6f,z-.116f,z+.116f,.679f,.231f,limestone,white);
    floor(10.36f,10.6f,18,21.6f,.676f,.228f,limestone,white);
    for(float x:{8.2f,30.9f}){
        float w=x<12?6.f:5.4f;
        for(int i=0;i<4;i++){
            float z=22.4f+i*.371f;
            float height=.72f-.18f*i;
            floor(x-w*.5f,x+w*.5f,z,z+.371f,height,.1f,limestone,whitish);
            box({x,height*.5f-.039f,z+.157f},{w-.076f,height,.324f},finish(6,4),cream);
            box({x,height-.064f,z+.339f},{w-.079f,.021f,.024f},Warm,amber);
        }
    }
    // The poured floor plates stop at each stairwell and at the lift.
    auto slab=[&](float l,float r,float a,float b,int mat=finish(0,6)){
        vec3 mid((l+r)*.5f,.5f*(CL+UF)-.036f,(a+b)*.5f);
        box(mid,{r-l,UF-CL-.074f,b-a},pale,whitish);
        floor(l,r,a,b,UF,.074f,mat,white);
    };
    slab(1,25.8f,5.8f,6.09f);
    slab(1,11.51f,6.09f,10.14f);
    slab(16.16f,25.8f,6.09f,10.14f,finish(5,0));
    slab(1,25.8f,10.14f,15.8f);
    slab(25.8f,29.6f,5.1f,9.1f,finish(5,4));
    slab(29.6f,40.4f,.8f,1.06f);
    slab(29.6f,35.04f,1.06f,6.13f,finish(4,5));
    slab(37.39f,40.4f,1.06f,6.13f,finish(0,4));
    slab(29.6f,40.4f,6.13f,11.6f,finish(5,4));
    slab(1,27.2f,15.8f,17.2f,finish(0,1));
    slab(25.8f,27.2f,9.1f,15.8f,finish(0,1));
    slab(29.6f,42,11.6f,13.2f,finish(0,1));
    slab(40.4f,42,.8f,11.6f,finish(0,1));
    for(auto span:{vec3(1,27.2f,17.2f),vec3(29.6f,42,13.2f)}){
        sill({span.x+.039f,span.z-.076f},{span.y-.039f,span.z-.076f},UF);
        box({(span.x+span.y)*.5f,4.384f,span.z},{span.y-span.x,.514f,.069f},pale,whitish);
        box({(span.x+span.y)*.5f,4.381f,span.z+.036f},{span.y-span.x,.016f,.006f},Satin,ceramic);
    }
    sill({1.04f,15.81f},{1.04f,17.13f},UF);
    sill({27.156f,9.123f},{27.156f,17.13f},UF);
    sill({29.638f,11.609f},{29.638f,13.16f},UF);
    sill({41.94f,.856f},{41.94f,13.16f},UF);
    sill({40.4f,.856f},{41.94f,.856f},UF);
    sill({.12f,.102f},{.12f,19.936f},GF);
    sill({.12f,.102f},{41.893f,.102f},GF);
    sill({41.893f,.102f},{41.893f,20.67f},GF);
}
void Estate::stair(float l,float r,float back,float front,float y0,float y1){
    float w=(r-l)*.5f;
    float half=(y0+y1)*.5f;
    float turn=back+w*.91f;
    floor(l,r,back,turn,half,.183f,finish(5,0),white);
    stairZ(front,turn,l+w*.5f,w-.015f,y0,half,11,Walnut,pine);
    stairZ(turn,front,r-w*.5f,w-.015f,half,y1,11,Walnut,pine);
    stairGuard({l+w-.036f,y0+.069f,front},{l+w-.036f,half,turn},5,bronze);
    stairGuard({l+w+.035f,half,turn},{l+w+.035f,y1,front},5,bronze);
    stairGuard({l+.05f,y1,front},{l+w-.028f,y1,front},2,bronze);
    for(int i=0;i<2;i++){
        float x=i?r-.056f:l+.056f;
        vec3 a(x,(i?y1:y0)+.913f,front),b(x,half+.922f,turn);
        line(a,b,.032f,Walnut,walnut,10,true);
        for(int j=0;j<4;j++){
            vec3 c=mix(a,b,j/3.f);
            line(c,c+vec3(i?.072f:-.072f,0,0),.016f,Copper,bronze);
        }
        sconce({x,half+1.524f,back+.074f},Z,false,.435f);
    }
    barrier({l+w,(y0+half)*.5f+.16f,(turn+front)*.5f},{.053f,half-y0+.36f,front-turn-.133f},false);
}
void Estate::circulation(){
    stair(11.51f,14.302f,6.09f,10.14f,GF,UF);
    stair(35.04f,37.39f,1.06f,6.13f,GF,UF);
    for(auto range:{vec4(11.51f,14.302f,6.09f,10.14f),vec4(35.04f,37.39f,1.06f,6.13f)}){
        wallX(range.x-.053f,range.z,range.w,GF,UC,.106f,finish(1,3),white);
        wallX(range.y+.053f,range.z,range.w,GF,UC,.106f,finish(1,3),white);
    }
    box({15.218f,4.232f,7.163f},{1.631f,6.676f,2.103f},finish(1,8),white,true);
    buildHoist(room,0);
}
void makeEstate(Vessel& v){
    Estate e(v);
    e.foundation();e.envelope();e.circulation();e.terraces();e.roof();
    e.garden();e.exterior();
    e.partitions();
    e.interior(true);
    e.lowerWest();e.lowerEast();e.suites();e.upstairs();
}
} // namespace isle::yard
