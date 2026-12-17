#pragma once
#include "modern.hpp"
namespace isle::yard::court {
constexpr float low=.90f,high=4.20f,soffit=3.80f,crown=8.45f;
constexpr vec2 datum{2.172f,-.2f};
constexpr float ri=1.85f,ro=2.90f,half=.869f;
constexpr int count=18;
struct Ellipse {
    vec2 center,radii;
    vec2 at(float a)const{return center+radii*vec2(cos(a),sin(a));}
    vec3 point(float a,float y)const{return lift(at(a),y);}
    vec3 normal(float a)const{return safe(lift(vec2(cos(a),sin(a))/radii));}
    vec2 span(float z)const{
        float t=(z-center.y)/radii.y;
        return center.x+vec2(-1,1)*(radii.x*sqrt(max(0.f,1.f-t*t)));
    }
};
constexpr Ellipse first{{0,0},{8.2f,5.2f}},living{{.6f,-.3f},{6.1f,3.7f}},
    upper{{2.2f,0},{10.8f,6.6f}},suite{{2.1f,-.1f},{9.5f,5.5f}},
    well{{-.2f,-.2f},{3.9f,2.15f}},roof{{2.2f,0},{11.1f,6.75f}};
inline vec3 tread(float a,float radius,float y){return lift(datum,y)+ray(a,0,radius);}
inline vec3 stair(float u,float radius=(ri+ro)*.5f){
    return tread(mix(half,-half,u),radius,mix(low,high,u));
}
inline float head(float a){return 7.18f+.176f*cos(a-.257f)+.079f*sin(2*a+.365f);}
inline vec3 canopy(float a,float t,bool top){
    vec2 pt=mix(well.at(a),roof.at(a),t);
    float dip=.5f+.5f*cos(a-.385f);
    float wave=(.414f+.565f*dip)*(.485f+.515f*cos((t-.364f)*pi*1.387f));
    float y=top?min(crown-.101f,head(a)+.183f+wave):head(a)-.028f+.127f*(1.f-t);
    return lift(pt,y);
}
} // namespace isle::yard::court
