#include "habitat.hpp"

namespace isle::yard {
void Yard::gangway(float edge,float side,float door,float top,float width,vec3 trim){
    const float end=fingerOffset-fingerHalf+.151f;
    float span=end-edge;
    vec3 p(.5f*(edge+end)*side,top,door);
    box(p-up*.084f,{span,.131f,width},Titanium,steel);
    box(p-up*.013f,{span-.026f,.026f,width-.073f},Perforated,storm);
    ship.floor(plane(origin+p),{span+.012f,width},origin.y+top);
    for(int j=0;j<9;j++){
        float x=mix(edge+.069f,end-.069f,j/8.f)*side;
        box({x,top+.003f,door},{.031f,.006f,width-.146f},Satin,j%4?steel:bronze);
    }
    for(float s:signs){
        vec3 a(side*(edge+.057f),top,door+s*(width*.5f-.01f));
        vec3 b(side*(end-.083f),top,a.z);
        strip(a,b,.132f,.053f,Titanium,trim);
        for(auto q:{a,b}){
            line(q-up*.104f-Z*.067f,q-up*.104f+Z*.067f,.047f,Chrome,chrome,9,true);
            line(q,q+up*.812f,.025f,Titanium,steel);
            line(q,q+up*.103f,.04f,Satin,storm,9,true);
            box(q+up*.08f,{.086f,.026f,.081f},Marker,amber);
        }
        line(a+up*.812f,b+up*.812f,.027f,Chrome,chrome,9,true);
        for(float j:{.34f,.56f}){
            vec3 mid=(a+b)*.5f+up*(j-.066f);
            line(a+up*j,mid,.009f,Titanium,steel,5);
            line(b+up*j,mid,.009f,Titanium,steel,5);
        }
        barrier((a+b)*.5f+up*.42f,{span-.137f,.831f,.057f},false);
    }
}
void Yard::floats(float w,float begin,float end,float deck,vec3 trim){
    // A welded belly and two sealed, tapered hulls sit below the old
    // pressure vessel. All sections, including the stern, cross the surface.
    float water=deck-pontoon;
    float z=(begin+end)*.5f,len=end-begin;
    soft({0,deck-.373f,z},{1.431f*w,.456f,len*.792f},.115f,Hull,blue,false,2);
    barrier({0,deck-.897f,z},{w*1.634f,1.766f,len*.826f});
    for(float s:signs){
        float x=s*w*.697f;
        float rad=min(.384f,w*.216f);
        const vec2 section[]={{-.62f,-.39f},{.62f,-.39f},{.96f,-.11f},{1,.08f},
                       {.974f,.135f},{.908f,.177f},{.793f,.604f},{-.793f,.604f},{-1,.06f}};
        const vec3 ribs[]={{0,.16f,.21f},{.038f,.585f,.115f},{.127f,.958f,.032f},{.236f,1,0},
                           {.785f,1,0},{.91f,.94f,.043f},{.977f,.561f,.15f},{1,.18f,.21f}};
        auto at=[&](int r,int i){
            auto a=ribs[r];
            auto b=section[i%9];
            return vec3(x+rad*b.x*a.y,water+b.y+a.z,mix(begin,end,a.x));
        };
        for(int r=0;r<7;++r)for(int i=0;i<9;++i)
            face(at(r,i),at(r+1,i),at(r+1,i+1),at(r,i+1),
                i==3?Titanium:i==4?Copper:i<3?Hull:Gel,
                i==3?steel:i==4?bronze:i<3?ink:trim);
        for(int r:{0,7})for(int j=1;j<8;++j)face(at(r,0),at(r,j),at(r,j+1),at(r,0),Carbon,storm);
        for(float q:{.218f,.445f,.627f,.797f}){
            vec3 collar(x,water+.29f,mix(begin,end,q));
            strip(collar+up*.242f,collar-X*(x*.43f)+up*.41f,.186f,.122f,Titanium,steel);
            box(collar,{rad*2.04f,.536f,.098f},Rubber,ink);
            line(collar+X*(s*rad),collar+X*(s*rad*1.09f),.046f,Chrome,chrome,7,true);
        }
    }
}
} // namespace isle::yard
