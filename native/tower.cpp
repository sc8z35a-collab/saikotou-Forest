#include "tower.hpp"

namespace isle::yard {
void makeTower(Vessel& v){
    Tower t(v);
    t.compose();
}
void Tower::compose(){
    room.pieces.resize(KitCount);
    room.storeys.reserve(20);
    for(f=1;f<=20;f++){
        y=level(f);upper=f<20?level(f+1):66.2f;
        head=upper-(f==1?.7f:f==20?.34f:f>17?.35f:.55f);
        column=f<8?.85f:f<14?.8f:.75f;
        interior(false);
        plateAt();
        core();
        if(f<20){
            skin();
            if(f==1)portico();
            shelter(WEST,EAST,NORTH,SOUTH,y-.1f,upper-.1f);
        }else top();
        // Move room decor into a per-level batch. The fabric, the shaft
        // voids, fire partitions and exterior glazing remain permanent.
        Batch exteriorGlass=std::move(room.glass);
        room.glass=Batch{};
        interior(true);
        fit();
        room.storeys.push_back({y,std::move(room.cabin),std::move(room.glass)});
        room.cabin=Batch{};
        room.glass=std::move(exteriorGlass);
    }
    require(units==49,"apartment schedule changed");
    interior(false);
    buildHoist(room,1);
    buildHoist(room,2);
}
void Tower::plateAt(){
    // 22.40 x 17.00 structural plates, cut round the two dog-leg
    // stairs and two lift cars. Above the lobby the gallery overlooks
    // an actual double-height void. The crown duplex has a private flight.
    float slab=f==1?.29f:f==2?.70f:f>=19?.35f:.55f;
    auto plate=[&](float l,float r,float a,float b,int mat){
        if(r<=l||b<=a)return;
        vec3 m((l+r)*.5f,y-.5f*(slab+.052f),(a+b)*.5f);
        box(m,{r-l,slab-.052f,b-a},ivory,ivoryTone);
        floor(l,r,a,b,y,.052f,mat,white);
    };
    int living=f==1?stone:f==20?finish(6,1):finish(0,(f*7+2)%3==0?4:f%2?6:1);
    int south=f==20?finish(0,1):living;
    float l=SX-SW,r=SX+SW;
    plate(WEST,EAST,NORTH,-4.046f,living);
    plate(WEST,-3.242f,-4.046f,NW,living);
    plate(-3.242f,3.627f,-4.046f,NW,finish(5,0));
    plate(3.627f,EAST,-4.046f,NW,living);
    plate(WEST,-r,NW,FT,living);
    plate(r,EAST,NW,FT,living);
    plate(-l,-1.808f,NW,-.095f,stone);
    plate(.134f,.410f,NW,-.095f,stone);
    plate(2.249f,l,NW,-.095f,stone);
    plate(-l,l,-.095f,FT,finish(5,2));
    plate(WEST,-3.53f,FT,2.733f,living);
    plate(-3.53f,3.53f,FT,2.733f,finish(5,2));
    plate(3.53f,EAST,FT,2.733f,living);
    if(f==20){
        plate(WEST,5.943f,2.733f,4.081f,living);
        plate(10.034f,EAST,2.733f,4.081f,living);
    }else{
        plate(WEST,-3.21f,2.733f,4.081f,living);
        plate(-3.21f,3.53f,2.733f,4.081f,finish(5,2));
        plate(3.53f,EAST,2.733f,4.081f,living);
    }
    if(f==2){
        plate(WEST,-3.728f,4.081f,6.036f,living);
        plate(3.728f,EAST,4.081f,6.036f,living);
        plate(WEST,EAST,6.036f,SOUTH,living);
    }else plate(WEST,EAST,4.081f,SOUTH,south);
    // RC piers step back at the scheduled transfer levels.
    if(f<=19)for(int j=0;j<4;j++)for(int i=0;i<5;i++){
        bool edge=j==0||j==3||i==0||i==4;
        float x=i==0?WEST+.5f*column:i==4?EAST-.5f*column:5.4f*(i-2);
        float z=j==0?NORTH+.5f*column:j==3?SOUTH-.5f*column:5.4f*(j-1.5f);
        if(!edge&&i!=2){
            // L-shaped cores wrap the stair returns. Their inner faces
            // coincide with the well lining, not the centre of a tread.
            x=(i==1?-1:1)*(SX+SW+column*.5f);
            z=j==1?-2.697f+column*.5f:2.699f-column*.5f;
        }
        if((!edge&&i==2&&j==1)||(f==1&&i==2&&j==3))continue;
        float s=edge?column-.006f:column*.89f;
        box({x,(head+y)*.5f,z},{s,head-y,s},ivory,ivoryTone,true);
    }
}
void Tower::stairs(float x){
    if(f==20)return;
    float half=.5f*(y+upper);
    int n=f==1?13:9;
    float w=SW-.033f;
    floor(x-SW,x+SW,NW,LN,half,.144f,stone,white);
    for(int k=0;k<2;++k){
        float dir=k?1.f:-1.f,mid=x+dir*(SW*.5f+.013f);
        float a=k?LN:FT,b=k?FT:LN,low=k?half:y,high=k?upper:half;
        for(int i=0;i<n;i++){
            float t=mix(a,b,float(i)/n),u=mix(a,b,float(i+1)/n);
            float h=mix(low,high,float(i+1)/n);
            floor(mid-w*.5f,mid+w*.5f,min(t,u),max(t,u),h,(high-low)/n+.058f,finish(5,3),white);
            box({mid,h-.011f,t+dir*.021f},{w-.061f,.023f,.026f},Satin,storm);
            if(i%3==1)box({mid,h-.051f,t-dir*.006f},{w*.733f,.021f,.013f},Warm,amber);
        }
        float railX=mid+dir*(w*.5f-.087f);
        vec3 p(railX,low+1.026f,a),q(railX,high+.922f,b);
        line(p,q,.027f,Titanium,steel,7);
        for(int i=0;i<3;i++){
            vec3 m=mix(p,q,i*.489f+.011f);
            line(m,m+X*(dir*.108f),.014f,Satin,graf,6);
        }
        strip({mid,low-.112f,a},{mid,high-.152f,b},.127f,w,ivory,snow);
    }
    // A continuous central spine prevents clipping straight from one
    // flight to the other. The return remains open at both landings.
    box({x,(y+upper)*.5f,.051f},{.065f,upper-y,LN*-1.f+FT-.088f},finish(1,4),white,true);
    sconce({x,half+1.389f,NW+.086f},Z,false,.349f);
}
void Tower::core(){
    for(float s:signs){
        float x=SX*s;
        for(float d:signs)box({x+d*(SW+.052f),.5f*(y+upper),.077f},{.104f,upper-y,5.313f},ivory,white,true);
        for(float end:{NW-.056f,2.673f}){
            bool rear=end<0;
            if(!rear)drawLine(true,end,x-SW,x+SW,x,1.248f,finish(3,2));
            else box({x,.5f*(y+upper),end},{2.f*SW,upper-y,.112f},finish(1,5),white,true);
        }
        stairs(x);
        if(f==20){
            box({x,y+.477f,.025f},{.071f,1.017f,3.081f},ivory,white,true);
            box({x-SW*.5f,y+.495f,FT-.055f},{SW,1,.1f},ivory,white,true);
            line({x-SW,y+1.02f,FT},{x,y+1.02f,FT},.026f);
        }
        vec3 id(x+.809f,y+1.542f,2.751f);
        plate(id,X*.266f,up*.262f,129+f,white,Z);
        box({x,y+2.266f,2.751f},{.436f,.036f,.049f},Cool,ice);
    }
    box({-.014f,y+1.517f,-2.633f},{4.857f,3.034f,.073f},finish(3,1),white,true);
    // The vertical wet and dry service risers flank the emergency car.
    box({-2.199f,y+(upper-y)*.5f,-1.34f},{.51f,upper-y,2.495f},finish(3,0),white,true);
    for(int k=0;k<3;k++){
        float z=-2.071f+.718f*k;
        box({-2.473f,y+1.301f,z},{.042f,2.267f,.664f},finish(3,2),white);
        box({-2.501f,y+1.184f,z+.239f},{.026f,.256f,.036f},Chrome,steel);
    }
    if(f<20){
        // Uninterrupted passages around the central landing column.
        for(float s:signs)box({2.55f*s,head-.032f,1.172f},{.038f,.033f,2.027f},Warm,amber);
        box({0,head-.023f,.927f},{3.942f,.039f,.097f},Warm,amber);
        light(-3.02f,-1.319f);light(2.934f,-1.319f);
    }
}
} // namespace isle::yard
