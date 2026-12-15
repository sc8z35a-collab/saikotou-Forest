#include "simulation.hpp"

namespace isle {
Model makeShelter(){
    Model model;
    auto& b=model.solid;
    Random rng(363319U);
    vec3 cane(.86f,.78f,.61f),leaf(.68f,.76f,.48f);
    auto mast=[&](vec3 start,vec3 end,float radius,int surf=Bamboo){
        b.rod(start,end,radius,radius*.82f,surf,cane,8,true,1.73f);
    };
    auto lash=[&](vec3 q){
        for(int i=0;i<4;i++){
            auto p=q+up*(.029f*(i-1.5f));
            b.rod(p-up*.017f,p+up*.017f,.107f,.105f,Cord,vec3(.95f,.83f,.61f),10,true,.37f);
        }
    };
    for(float x:{-1.94f,1.94f}){
        for(float z:{-1.61f,1.61f}){
            vec3 end(x,Shelter::roof(z),z);
            mast({x,-.96f,z},end+up*.22f,.105f,Bark);
            lash(end-up*.13f);
            mast({x,end.y-.58f,z},{x,end.y-.068f,z*.62f},.063f);
        }
        mast({x,1.87f,-2.01f},{x,2.65f,1.88f},.079f);
    }
    for(float z:{-1.61f,1.61f})
        mast({-2.15f,Shelter::roof(z)-.076f,z},{2.15f,Shelter::roof(z)-.076f,z},.073f,Bark);
    for(int i=-6;i<=6;i++){
        float x=i*.343f;
        mast({x,Shelter::roof(-2.f),-2.f},{x,Shelter::roof(2.f),2.f},.039f);
    }
    for(int i=-19;i<=19;i++){
        float x=.099f*i;
        mast({x,-.51f,-1.64f},{x,rng(1.26f,2.19f),-1.64f},.057f,i%4==0?Bark:Bamboo);
    }
    for(float y:{.46f,1.17f})mast({-2.f,y,-1.58f},{2.f,y,-1.58f},.064f,Bark);
    vec3 roofA(-2.18f,Shelter::roof(-1.94f),-1.94f);
    vec3 width(4.36f,0,0),slope(0,.16f*3.88f,3.88f);
    b.quad(roofA,roofA+width,roofA+width+slope,roofA+slope,LeafBed,vec3(.80f,.79f,.66f),
           {2.45,2.18},{0,0},safe(vec3(0,1,-.16)));
    // Each frond has five articulated sections, draped over the eaves.
    for(int row=0;row<3;row++)for(int j=-8;j<=8;j++){
        float x=j*.257f+rng(-.057f,.057f);
        float len=rng(1.73f,2.18f),side=rng(-.19f,.19f);
        vec3 p{x,.0f,2.03f-row*1.19f};
        p.y=Shelter::roof(p.z)+.29f-row*.069f+rng(-.028f,.032f);
        vec3 previous=p;
        for(int k=1;k<=5;k++){
            float t=k*.20f;
            vec3 q=p+vec3(side*t,-.16f*len*t-.184f*t*t,-len*t);
            q.y-=.44f*ramp(-1.89f,-2.55f,q.z);
            model.leaf.card(previous,q,{.823f,.045f,.025f},up,8,leaf*rng(.78,1.32),.25f*t,{t-.20f,t},.18f*t);
            if(k<5)mast(previous,q,.014f,Cord);
            previous=q;
        }
    }
    for(int i=0;i<16;i++){
        float x=i*.228f-1.71f;
        b.box({x,-.085f,0},{.224,.161,3.38},Floor,cane*rng(.75,1.19),2.2f);
    }
    for(float z:{-1.33f,1.33f})mast({-1.95,-.18,z},{1.95,-.18,z},.144f,Bark);
    // A short slatted ramp intersects the sand wherever the shore rises to
    // meet the platform. Its upper face matches Shelter::deck().
    for(int j=0;j<9;j++){
        const float t=(j+.5f)/9.f;
        vec3 center(0,-.035f-.74f*t,1.62f+1.56f*t);
        b.boxAxes(center,{2.3f,0,0},{0,.066f,0},{0,-.0781f,.166f},Pier,cane*rng(.73,1.05),1.56f);
    }
    for(float x:{-.92f,.92f})mast({x,-.14f,1.56f},{x,-.91f,3.19f},.095f,Bark);
    b.box({-.84,.079,-.14},{1.33,.16,2.42},Weave,cane,1.2f);
    b.box({-.84,.187,-.14},{1.39,.079,2.49},Canvas,{.88,.91,.78},1.1f);
    b.rod({-1.46,.293f,-1.04},{-.22,.293f,-1.04},.18,.16,Canvas,cane,14,true,.9f);
    b.box({-.84,.245,.66},{1.42,.094,.74},Bag,vec3(.81f),1.2f);
    return model;
}
int Simulation::currentShelter()const{
    for(size_t i=0;i<save.huts.size();i++)if(save.huts[i].covers(player()+up*.4f))return int(i);
    return -1;
}
bool Simulation::manageShelter(){
    int current=currentShelter();
    if(current>=0){
        save.huts[current]={};
        save.stock[Wood]=min(stockLimit(Wood),save.stock[Wood]+3);
        save.fronds=min(stockLimit(Thatch),save.fronds+2);
        inCover=beneathRoof();grabbing=1;event(Take);store();return true;
    }
    if(save.stock[Wood]<4||save.fronds<3||!contact||inWater||inCover)return false;
    auto slot=std::find_if(save.huts.begin(),save.huts.end(),[](auto& x){return x.built==0;});
    if(slot==save.huts.end())return false;
    Shelter proposed{player()+forward(save.yaw)*3.52f,save.yaw,1};
    for(auto& c:save.camps)if(c.built&&length(c.place-proposed.center)<3.97f)return false;
    for(auto& b:save.huts)if(b.built&&length(b.center-proposed.center)<6.42f)return false;
    if(!fitShelter(proposed,true)||abs(proposed.center.y-.025f-player().y)>.94f)return false;
    *slot=proposed;save.stock[Wood]-=4;save.fronds-=3;grabbing=1;event(Take);store();
    return true;
}
bool Simulation::fitShelter(Shelter& proposed,bool respectCars)const{
    float lo=1.e5f,hi=-1.e5f;
    for(int i=-4;i<=4;i++)for(int j=-3;j<=3;j++){
        vec2 p=plane(proposed.at({.53f*i,0,.62f*j}));
        float y=world().land.at(p);
        if(world().land.water(p)>y-.28f||world().blocked(p,y+.015f,3.2f,.419f)||
            (respectCars&&carBlocks(p,y,3.2f,.419f))||
            world().inside(lift(p,y+.69f)))return false;
        lo=min(lo,y);hi=max(hi,y);
    }
    if(hi-lo>.73f)return false;
    proposed.center.y=hi+.025f;
    return true;
}
} // namespace isle
