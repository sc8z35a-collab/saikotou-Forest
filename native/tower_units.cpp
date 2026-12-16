#include "tower.hpp"
namespace isle::yard {
void Tower::drawLine(bool alongX,float at,float l,float r,float gap,float width,int mat,float thick){
    if(r<l)std::swap(l,r);
    if(r-l<.01f)return;
    Batch* save=out;out=&room.geo.solid;
    auto pos=[&](float u,float v){return alongX?vec3(u,y+v,at):vec3(at,y+v,u);};
    auto size=[&](float w,float h,float t){return alongX?vec3(w,h,t):vec3(t,h,w);};
    auto wall=[&](float a,float b,float ht){
        if(b-a<.001f)return;
        float h=head-y;
        float x=(a+b)*.5f;
        box(pos(x,(h+ht)*.5f),size(b-a,h-ht,thick),mat,white,true);
        if(ht==0&&b-a>.212f)box(pos(x,.046f),size(b-a,.092f,thick+.018f),Walnut,latte);
    };
    if(gap<l||gap>r){wall(l,r,0);out=save;return;}
    float bound=min(width*.5f,min(gap-l,r-gap));
    require(bound>.349f,"narrow apartment threshold");
    wall(l,gap-bound,0);wall(gap+bound,r,0);wall(gap-bound,gap+bound,2.152f);
    for(float s:signs){
        float t=gap+s*(bound+.021f);
        box(pos(t,1.07f),size(.055f,2.158f,thick+.019f),Walnut,walnut);
    }
    box(pos(gap,2.161f),size(2.f*bound+.084f,.064f,thick+.02f),Walnut,walnut);
    out=save;
}
void Tower::unitDoor(float x,float z,vec3 n){
    vec3 mid(x,y,z);
    vec3 u=cross(up,n);
    int k=++units;
    // Recessed bronze floor / apartment numerals, card reader and lintel light.
    vec3 plateCenter=mid+u*.714f+n*.088f+up*1.491f;
    out->boxAxes(origin+plateCenter,u*.32f,up*.18f,n*.062f,finish(3,1),white);
    plate(plateCenter+n*.034f-u*.064f,u*.173f,up*.147f,129+f,white,n);
    plate(plateCenter+n*.034f+u*.082f,u*.124f,up*.138f,129+k,white,n);
    out->boxAxes(origin+plateCenter-up*.346f,u*.084f,up*.149f,n*.048f,Satin,ink);
    out->boxAxes(origin+plateCenter-up*.314f+n*.027f,u*.047f,up*.013f,n*.006f,Marker,ice);
    out->boxAxes(origin+mid+up*2.21f+n*.077f,u*.867f,up*.025f,n*.026f,Warm,amber);
}
void Tower::light(float x,float z,float w){
    box({x,head-.023f,z},{w+.062f,.044f,w+.062f},finish(2,2),white);
    box({x,head-.048f,z},{w,.021f,w},Warm,amber);
}
void Tower::fit(){
    int previous=units;
    units=0;
    if(f==1)entry();
    else if(f==2)mezzanine();
    else if(f<=17)apartments();
    else if(f<=19)crown();
    else roofPlant();
    require(units==homesOn[f],"incorrect number of homes");
    units+=previous;
}
} // namespace isle::yard
