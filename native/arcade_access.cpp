#include "arcade.hpp"
namespace isle::yard {
namespace {
using namespace harukas;
constexpr float southEdge=stairAxis+3.7f,northEdge=stairAxis-3.7f;
constexpr float fromZ=southEdge-1.534f,toZ=northEdge+1.534f;
}
void Arcade::stairPair(float x,float low,float high,int steps){
    float mid=.5f*(high+low);
    floor(x-2.12f,x+2.12f,northEdge,toZ,mid,.163f,StoneTop,silk);
    floor(x-2.12f,x+2.12f,fromZ,southEdge,high,.163f,StoneTop,silk);
    for(float dir:signs){
        float a=dir>0?fromZ:toZ,b=dir>0?toZ:fromZ;
        float start=dir>0?low:mid,end=dir>0?mid:high;
        float u=x+dir*1.043f;
        for(int k=0;k<steps;++k){
            float t=mix(a,b,float(k)/steps),v=mix(a,b,float(k+1)/steps);
            float h=mix(start,end,float(k+1)/steps);
            float depth=(end-start)/steps;
            floor(u-.981f,u+.981f,min(t,v),max(t,v),h,depth+.054f,StoneTop,ceramic);
            box({u,h+.002f,t-dir*.034f},{1.966f,.006f,.042f},Rubber,graf);
        }
        auto r=vec3(x+.072f*dir,start,a),s=vec3(x+.072f*dir,end,b);
        rail(plane(r),plane(s),start-.12f,end+1.021f,.081f);
        strip(r-up*.11f,s-up*.11f,.225f,.083f,Titanium,steel);
        strip(r+dir*1.9f*X-up*.11f,s+dir*1.9f*X-up*.11f,.225f,.083f,Titanium,steel);
        for(int j=0;j<=6;j++){
            auto p=mix(r,s,float(j)/6);
            line(p-up*.115f,p+up*1.029f,.022f,Titanium,steel,5);
        }
        for(float h:{.46f,1.032f})line(r+up*h,s+up*h,.023f,Titanium,chrome,6);
        line(r+X*(1.893f*dir)+up*.93f,s+X*(1.893f*dir)+up*.93f,.026f,Titanium,chrome,6);
        line(r+up*.055f,s+up*.055f,.015f,Warm,amber,5);
    }
    box({x,mid+1.592f,northEdge+.095f},{1.54f,.037f,.086f},Cool,lamp);
}
void Arcade::flight(float x){
    float dz=upper-y;
    for(float s:signs){
        box({x+2.059f*s,y+dz*.5f,stairAxis},{.12f,dz,7.408f},finish(1,0),white,true);
        box({x+1.511f*s,y+dz*.5f,southEdge},{1.222f,dz,.139f},finish(1,0),white,true);
        box({x+.914f*s,y+1.177f,southEdge},{.063f,2.354f,.218f},Titanium,steel,true);
    }
    box({x,y+dz*.5f,northEdge+.063f},{4.153f,dz,.128f},finish(1,2),white,true);
    box({x,y+(2.345f+dz)*.5f,southEdge},{1.843f,dz-2.345f,.167f},finish(1,0),white,true);
    stripSign({x,y+2.608f,southEdge+.137f},X,1.347f,.304f,Egress);
    plate({x-1.63f,y+1.57f,southEdge-.086f},-X*.412f,up*.404f,harukas::buttonCode(f),white,-Z);
    if(f==60){
        floor(x-2.12f,x+2.12f,northEdge,toZ, y,.17f,StoneTop,ceramic);
        railTop({x-.049f,northEdge+1.61f},{x-.049f,fromZ},y,1.14f);
        floor(x,x+2.12f,toZ,fromZ,y,.171f,StoneTop,ceramic);
        return;
    }
    if(f==-5)floor(x-2.12f,x+2.12f,fromZ,southEdge,y,.165f,StoneTop,silk);
    ++sweeps;
    int cycles=int(ceil(dz/5.966f));
    if(dz/cycles<3.22f)cycles--;
    cycles=max(1,cycles);
    int steps=max(11,int(ceil(.5f*dz/(cycles*.175f))));
    for(int i=0;i<cycles;++i){
        float bottom=y+dz*i/cycles;
        stairPair(x,bottom,y+dz*(i+1)/cycles,steps);
        if(i>0)box({x,bottom+1.998f,southEdge-.146f},{.93f,.047f,.111f},Cool,lamp);
    }
}
void Arcade::movingWalk(vec2 axis,float low,float high,bool ascending){
    using namespace harukas;
    float a=axis.y-run*.5f,b=axis.y+run*.5f;
    vec3 u(axis.x,low,b),v(axis.x,high,a);
    room.stair(plane(origin)+axis,{1.621f,run},origin.y+high,origin.y+low);
    // A continuous moving support plane under the individual tread castings.
    vec3 h=X*.713f;
    face(u-h-up*.101f,u+h-up*.101f,v+h-up*.101f,v-h-up*.101f,escalatorTread,
         ascending?vec3(1,.5,.5):vec3(.5,1,.5),up,{1,28});
    strip(u-up*.267f,v-up*.267f,.263f,1.493f,Titanium,steel);
    for(float side:signs){
        auto r=u+X*(side*.747f),s=v+X*(side*.747f);
        strip(r,s,.271f,.134f,Satin,seal);
        face(r,s,s+up*.94f,r+up*.94f,Clear,glassBlue,X*side);
        strip(r+up*.94f,s+up*.94f,.049f,.079f,Rubber,ink);
        strip(r+up*.874f,s+up*.874f,.024f,.054f,Cool,lamp);
        rail(plane(r),plane(s),low-.15f,high+.977f,.093f,false);
        for(auto point:{r,s}){
            float sign=point.z==r.z?1.f:-1.f;
            vec3 end=point+Z*(.274f*sign);
            strip(point+up*.926f,end+up*.926f,.055f,.083f,Rubber,ink);
            auto curve=[&](float t){return end+up*(.594f+.331f*cos(t*pi))+Z*(.331f*sign*sin(t*pi));};
            for(int i=0;i<9;i++)strip(curve(i/9.f),curve((i+1)/9.f),.051f,.082f,Rubber,ink);
            box(point+Z*.178f*sign+up*.241f,{.14f,.481f,.594f},Satin,steel);
            rail(plane(point),plane(end),point.y-.087f,point.y+.982f,.121f,false);
            bool entering=(point.z==r.z)==ascending;
            box(end+Z*.298f*sign+up*.276f,{.089f,.045f,.019f},Marker,entering?vec3(.169f,1.314f,.736f):vec3(1.36f,.177f,.047f));
        }
    }
    for(auto point:{u,v}){
        float dir=point.z==u.z?1.f:-1.f;
        box(point+Z*(dir*.38f),{1.331f,.019f,.757f},Perforated,steel);
        box(point+Z*(dir*.038f)+up*.007f,{1.29f,.021f,.053f},Gel,{1.13f,.729f,.097f});
    }
    ++escalators;
}
void Arcade::shaftAndStairs(){
    using namespace harukas;
    for(float x:{stairLeft,stairRight})flight(x);
    for(int i=0;i<rises;++i){
        int from=stepLevel(i);
        auto c=stepCentre(i);
        if(f==next(from)&&(f==14||f==60)){
            float z=c.y+.5f*run;
            railTop({c.x-1.627f,z},{c.x+1.627f,z},y,1.15f);
            for(float s:signs){
                float x=c.x+1.649f*s;
                railTop({x,c.y-.5f*run},{x,z},y,1.1f);
            }
        }
        if(f!=from)continue;
        for(float sign:signs)movingWalk(c+vec2(sign*.814f,0),y,upper,sign>0);
        if(f==-2||f==58){
            float z=c.y-.5f*run;
            railTop({c.x-1.627f,z},{c.x+1.627f,z},y,1.15f);
        }
        for(float sign:signs){
            float x=c.x+1.649f*sign;
            railTop({x,c.y-.5f*run},{x,c.y+.5f*run},y,1.1f);
        }
    }
    for(auto& bank:banks)if(bank.serves(f)){
        float w=(bank.cars-1)*pitch;
        vec3 p(bank.start.x+w*.5f,y+2.584f,bank.start.y+liftZ+.278f);
        if(bank.cars>=2)stripSign(p,X,2.12f,.333f,LiftDirectory);
        if(bank.cars>=4)for(float dir:signs){
            auto q=p+dir*X*(w*.457f);
            box(q,{.578f,.423f,.075f},Rubber,ink);
            plate(q+Z*.041f,X*.497f,up*.367f,buttonCode(f),white,Z);
        }
    }
}
} // namespace isle::yard
