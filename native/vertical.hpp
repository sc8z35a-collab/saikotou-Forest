#pragma once
#include "core.hpp"
#include "harukas.hpp"

namespace isle {
// Residential shafts open towards +Z. Heights are measured from the local
// ground datum of the building. The car and both leaves translate in metres.
struct Hoist {
    int site;
    vec2 at;
    float x,z,gap;
    int stops;
    int bank=-1;
    int display(int i)const{return bank>=0?harukas::buttonCode(harukas::banks[bank].floor(i)):130+i;}
    float level(int i)const{
        if(bank>=0)return harukas::fl(harukas::banks[bank].floor(i));
        if(site==estateId)return i?4.65f:.9f;
        return i==0?.15f:4.45f+3.1f*(i-1);
    }
    vec3 button(int i)const{
        if(bank>=0){
            int cols=harukas::buttonColumns(stops);
            int rows=(stops+cols-1)/cols;
            float spacing=cols<=4?.238f:.187f;
            return {((i%cols)-(cols-1)*.5f)*spacing,1.303f+((i/cols)-(rows-1)*.5f)*.194f,-z+.139f};
        }
        if(stops==2)return {i?.162f:-.162f,1.26f,-z+.131f};
        return {((i%4)-1.5f)*.256f,.842f+(i/4)*.242f,-z+.136f};
    }
    int nearest(float y)const{
        if(bank>=0){
            int lo=0,hi=stops-1;
            while(lo<hi){
                int m=(lo+hi)/2;
                if(y<(level(m)+level(m+1))*.5f)hi=m;else lo=m+1;
            }
            return lo;
        }
        if(stops==2)return y>2.775f;
        return y<2.3f?0:clamp(int(round((y-4.45f)/3.1f))+1,1,stops-1);
    }
    bool inCar(vec2 d)const{return abs(d.x)<=x+.027f&&abs(d.y)<=z+.073f;}
};
inline constexpr auto passenger=[](){
    std::array<Hoist,harukas::lastLift> result{{
    {estateId,{15.23f,9.173f},.767f,.768f,.536f,2},
    {towerId,{1.331f,-1.33f},.912f,1.174f,.55f,20},
    {towerId,{-.841f,-1.33f},.954f,1.174f,.556f,20}
    }};
    for(int g=0;g<int(std::size(harukas::banks));++g){
        auto& line=harukas::banks[g];
        for(int n=0;n<line.cars;++n)result[harukas::slot(g,n)]={arcId,harukas::shaft(g,n),
                harukas::liftX,harukas::liftZ,harukas::liftDoor,line.stops(),g};
    }
    return result;
}();
inline constexpr int liftCount=int(passenger.size());
struct Ride {
    float y=0,gap=1,clock=0,dwell=0;
    int source=0,target=0,phase=0,armed=1;
    explicit constexpr Ride(float initial=0):y(initial){}
    float open(int level)const{return phase!=2&&level==source?gap:0;}
    bool valid(const Hoist& h)const{
        return std::isfinite(y+gap+clock+dwell)&&y>=h.level(0)-.001f&&y<=h.level(h.stops-1)+.001f&&
            gap>=0&&gap<=1&&clock>=0&&clock<121.f&&dwell>=0&&dwell<120.f&&
            source>=0&&source<h.stops&&target>=0&&target<h.stops&&phase>=0&&phase<=3&&
            (armed==0||armed==1)&&(phase==2?gap==0:abs(y-h.level(source))<.01f);
    }
    bool blocks(const Hoist& lift,vec2 d,float bottom,float h,float r)const{
        if(abs(d.x)>lift.x+.073f+r||abs(d.y)>lift.z+.169f+r)return false;
        if(bottom>lift.level(lift.stops-1)+2.75f||bottom+h<lift.level(0))return false;
        if(abs(d.x)>lift.x-r&&d.y<lift.z+.065f+r)return true;
        if(d.y< -lift.z+.064f+r)return true;
        if(d.y>lift.z-.078f-r){
            if(abs(d.x)+r>lift.gap*gap||abs(bottom-y)>.76f||bottom+h>y+2.322f)return true;
        }else if(bottom<y-.067f||bottom+h>y+2.389f)return true;
        return false;
    }
};
inline constexpr vec2 estateOrigin=estateCenter-vec2(21,11.2f);
inline constexpr vec2 basin=estateOrigin+vec2(18.8f,19.9f);
inline constexpr vec2 poolHalf(7.2f,2.f);
inline bool inPool(vec2 p){return all(lessThan(abs(p-basin),poolHalf));}
inline constexpr vec2 lot(int id){return id==arcId?harukas::centre:id==estateId?estateOrigin:towerCenter;}
inline constexpr vec2 location(const Hoist& h){return lot(h.site)+h.at;}
} // namespace isle
