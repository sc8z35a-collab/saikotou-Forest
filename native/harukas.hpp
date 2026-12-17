#pragma once
#include "annex.hpp"

namespace isle::harukas {
// Building grid in metres. East is +X, the southern concourse faces +Z.
// The finished ground floor is 0. Roof coping is at +300. No level zero.
inline constexpr int levels=65;
// Metric contact maps. The apron and both terraces share the same origin.
inline constexpr int mapW=512,mapD=384;
inline constexpr vec2 gridStart(-74.f,-42.f);
inline constexpr float pitchMetres=.25f;
inline constexpr int contactBytes=levels*mapW*mapD;
inline constexpr int index(int f){return f<0?f+5:f+4;}
inline constexpr int label(int i){return i<5?i-5:i-4;}
inline constexpr float benchmark[levels+1]={
    -28,-21.5f,-16.5f,-11,-5.5f,
    0,5.8f,11.2f,16.4f,21.6f,26.6f,31.6f,36.6f,41.6f,46.6f,51.6f,56.6f,62,67.4f,
    74,85.8f,95,99.6f,104.2f,111,115.8f,120.4f,125,129.6f,134.2f,138.4f,
    142.6f,147.3f,152,156.7f,161.4f,166.5f,171.6f,176.3f,181,185.7f,
    190.4f,204.4f,209,212.55f,216.1f,219.65f,223.2f,226.75f,230.3f,233.85f,
    237.4f,240.95f,244.5f,248.05f,251.6f,255.15f,258.7f,262.5f,266.3f,
    270.2f,278,282.4f,287.8f,293.2f,300
};
static_assert(benchmark[index(61)]==300&&benchmark[index(37)]==190.4f);
inline constexpr float fl(int f){return benchmark[index(f)];}
inline constexpr float clearHeight(int f){
    if(f<0)return f==-5?4.8f:f==-4?3.6f:f==-3?4.f:3.8f;
    if(f<=14)return f==1?4.1f:f==2?3.7f:f<=4?3.5f:f<=11?3.4f:f<14?3.7f:4.7f;
    if(f<=20)return f==15?9.6f:f==16?7.4f:f<=18?3.1f:f==19?5.2f:3.2f;
    if(f<37)return f==31||f==32?3.2f:2.9f;
    if(f<=55)return f==37?11.8f:f==38?3.4f:f<53?2.7f:f<55?2.9f:3.f;
    return f==56?6.2f:f==57?3.2f:f==60?5.2f:4.2f;
}
inline constexpr vec2 centre(330.f,-360.f);
inline constexpr float west=-45.8f,east=45.8f,north=-36.f,south=36.f;
inline constexpr float cantilever=-66.6f,middle=-31.4f,hotel=-27.7f,back=-25.f,terrace=3.55f;
inline constexpr float stairLeft=-24.84f,stairRight=43.02f,stairAxis=-10.72f;
inline bool foundation(vec2 p,float margin=0){
    vec2 q=abs(p-centre);
    return q.x<east+margin&&q.y<south+margin;
}
// M-01 banks. A line may run past a floor without having a door there.
// Ranges use contiguous internal storey indices across the B1/1F transition.
struct Bank {
    int cars,mpm,first,last;
    vec2 start;
    int count=0;
    std::array<int,23> picks{};
    constexpr int stops()const{return count?count:index(last)-index(first)+1;}
    constexpr int floor(int i)const{return count?picks[i]:label(index(first)+i);}
    constexpr bool passes(int f)const{return index(f)>=index(first)&&index(f)<=index(last);}
    constexpr bool serves(int f)const{
        if(!passes(f))return false;
        if(!count)return true;
        for(int i=0;i<count;i++)if(picks[i]==f)return true;
        return false;
    }
};
inline constexpr float pitch=2.52f;
inline constexpr Bank banks[]={
    {4,240,-1,19,{-25.4f,13.4f},6,{-1,1,2,16,17,19}},
    {1,240,-4,19,{-15.32f,13.4f},8,{-4,-3,-1,1,2,16,17,19}},
    {1,240,-4,19,{-12.8f,13.4f},9,{-4,-3,-1,1,2,15,16,17,19}},
    {2,240,-3,19,{32.2f,13.4f},6,{-3,-1,1,2,16,19}},
    {1,300,-5,60,{-20.32f,stairAxis}},
    {1,300,-5,57,{-17.8f,stairAxis}},
    {1,240,-4,37,{37.24f,13.4f}},
    {1,210,-4,57,{26.86f,stairAxis}},
    {2,360,16,60,{-15.28f,stairAxis},2,{16,60}},
    {1,60,58,60,{-10.24f,stairAxis}},
    {2,150,-4,19,{25.8f,13.4f}},
    {6,105,17,25,{-25.4f,1.2f},6,{17,18,22,23,24,25}},
    {6,180,17,30,{19.13f,1.2f},8,{17,18,25,26,27,28,29,30}},
    {6,210,17,36,{8.75f,13.4f},9,{17,18,25,31,32,33,34,35,36}},
    {5,240,19,57,{29.38f,stairAxis},22,{19,20,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57}},
    {1,45,19,20,{39.76f,13.4f}},
    {4,150,-2,17,{-38.71f,8.3f},18,{-2,-1,1,2,3,4,5,6,7,8,9,10,11,12,13,14,16,17}},
    {3,105,-2,14,{-38.71f,-5.72f}},
    {5,105,-3,14,{-1.7f,-21.85f}},
    {3,60,-2,9,{-16.7f,-21.85f}}
};
constexpr int carCount(){
    int count=0;
    for(auto& group:banks)count+=group.cars;
    return count;
}
static_assert(carCount()==56);
inline constexpr int firstLift=3,lastLift=firstLift+carCount();
inline constexpr int slot(int group,int n=0){
    int serial=firstLift+n;
    for(int i=0;i<group;i++)serial+=banks[i].cars;
    return serial;
}
inline constexpr int buttonColumns(int n){return n<=3?n:n<=8?3:n<=20?4:n<=40?7:9;}
inline constexpr int buttonCode(int f){return 150+index(f);}
inline constexpr float liftX=1.039f,liftZ=1.092f,liftDoor=.562f;
inline constexpr vec2 shaft(int g,int n){return {banks[g].start.x+n*pitch,banks[g].start.y};}
// The shopping arcades have three pairs of escalators per rise from
// B2 to 14F. Two short pairs finish the visitor circuit at 58F and 59F.
inline constexpr float run=10.72f,travelSpeed=.50f,stepPitch=.402f;
inline constexpr int rises=47;
inline constexpr int stepLevel(int k){return k>=45?58+k-45:label(index(-2)+k/3);}
inline constexpr vec2 stepCentre(int k){
    if(k>=45)return {-2.8f,-10.72f};
    return k%3==0?vec2(-3.2f,2.18f):k%3==1?vec2(19.1f,3.1f):vec2(-33.1f,22.65f);
}
inline constexpr int next(int f){return label(index(f)+1);}
inline constexpr float rise(int f){return fl(next(f))-fl(f);}
} // namespace isle::harukas
