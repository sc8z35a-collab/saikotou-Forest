#include "arcade.hpp"
namespace isle::yard {
void Arcade::placeKit(int type,float x,float z,float yaw,float offset,vec3 scale){
    if(type<KitCount){Tower::place(Unit(type),x,z,yaw,offset);return;}
    auto& model=room.pieces.at(type);
    auto& temp=fittings.at(type-KitCount);
    if(model.poses.empty()){
        temp.site={{0,0},true,arcId};
        Estate object(temp);
        makeKit(type,object);
        model.mesh=std::move(temp.geo.solid);model.glass=std::move(temp.glass);
        for(auto* batch:{&model.mesh,&model.glass})for(auto& v:batch->vertices)model.bounds=max(model.bounds,length(v.p));
        model.bounds+=.077f;
        model.outdoor=type==RoofTree||type==Planter||type==Mobile||type==AxialFan;
        require(!model.mesh.indices.empty(),"unbuilt arcade model "+std::to_string(type));
    }
    mat3 axes(lateral(yaw),up,-forward(yaw));
    mat3 rot(axes[0]*scale.x,axes[1]*scale.y,axes[2]*scale.z);
    vec3 p=origin+vec3(x,y+offset,z);
    model.poses.emplace_back(p,yaw,scale,.933f+.112f*fract(8.34f*x+.253f*y+.232f*z));
    for(auto q:temp.bunks)room.bunks.push_back(p+rot*q);
    for(auto q:temp.taps)room.taps.push_back(p+rot*q);
    for(auto& r:temp.walls){
        vec3 a=r.hi-r.lo;
        room.wall(p+rot*((r.lo+r.hi)*.5f),a.x*abs(rot[0])+a.y*abs(rot[1])+a.z*abs(rot[2]),r.camera);
    }
    for(auto& r:temp.rails)room.rails.push_back({plane(p+rot*lift(r.start)),plane(rot*lift(r.edge)),
                p.y+scale.y*r.y0,p.y+scale.y*r.y1,r.width,r.camera});
}
void Arcade::makeKit(int type,Estate& q){
    if(type==Planter){
        q.soft({0,.276f,0},{2.547f,.552f,1.016f},.088f,finish(1,1),white,true);
        q.box({0,.567f,0},{2.361f,.028f,.815f},Satin,graf);
        for(int i=0;i<7;++i)q.plant({i*.321f-.963f,.427f,.167f*cos(i*2.71f)},.659f+.323f*sin(i*1.95f));
        q.box({0,.446f,.517f},{2.29f,.027f,.013f},Warm,amber);
        return;
    }
    if(type<HotelKing){commerce(type,q);return;}
    if(type>=GeneratorSet){mechanical(type,q);return;}
    if(type>=Pedicure){furnishings(type,q);return;}
    switch(type){
    case HotelKing:case HotelTwin:{
        bool twin=type==HotelTwin;
        const float edge=twin?1.598f:1.276f;
        for(int i=0;i<(twin?2:1);i++){
            float x=twin?-.708f+i*1.416f:0;
            q.berth({x,0,0},twin?1.157f:1.922f,2.097f,walnut,snow);
            q.cushion({x,.866f,.835f},{twin?.863f:1.417f,.227f,.344f},cream,.069f);
            q.cushion({x,.834f,.482f},{.568f,.199f,.197f},twin?sage:clay,.06f);
            q.box({x,.841f,-.574f},{twin?1.157f:1.912f,.021f,.424f},Linen,twin?jade:plum);
            for(int j=0;j<8;j++)
                q.box({x,.854f,-.681f+j*.028f},{twin?1.151f:1.909f,.007f,.003f},Linen,bronze);
        }
        q.box({0,1.064f,1.194f},{(edge+.29f)*2,2.121f,.115f},finish(0,4),white,true);
        q.box({0,1.935f,1.127f},{(edge+.251f)*2,.029f,.047f},Warm,amber);
        for(float s:signs){
            auto p=X*(edge*s)+Z*.79f;
            q.box(p+up*.237f,{.465f,.474f,.47f},Walnut,walnut,true);
            q.box(p+up*.5f,{.499f,.063f,.479f},StoneTop,snow);
            q.box(p+vec3(0,.318f,-.246f),{.16f,.023f,.022f},Titanium,bronze);
            q.sconce(p+vec3(0,1.231f,.321f),-Z,false,.241f);
            q.object(p+up*.529f,s>0?1:3,.68f);
        }
        break;
    }
    case HotelSpa:{
        // Both rows put the basin opposite the actual entrance, keeping a
        // 1.20 m path past the toilet. Reflect only the local depth for the
        // north wing so the shower stays on the corridor side in both rows.
        q.bath({.213f,0,-.611f},2.045f,1.213f,2.536f,true,true);
        q.box({-1.196f,1.299f,.526f},{.069f,2.597f,1.377f},finish(5,5),white,true);
        q.box({-.926f,.406f,.547f},{.453f,.812f,1.174f},Walnut,walnut,true);
        q.box({-.909f,.843f,.547f},{.534f,.069f,1.214f},StoneTop,ceramic);
        q.install({-.893f,.88f,.578f},-isle::pi*.5f,[&](Fitter& fit){fit.faucet({},.587f,.408f);});
        q.plate({-1.151f,1.565f,.558f},-Z*1.041f,up*.921f,Mirror,steel,X);
        q.line({-1.127f,2.07f,.039f},{-1.127f,2.07f,1.097f},.031f,Warm,amber);
        q.plate({.162f,1.074f,-.776f},Z*.887f,up*2.149f,Clear,glassBlue,X);
        q.barrier({.162f,1.074f,-.776f},{.035f,2.149f,.887f});
        q.box({0,.012f,.651f},{2.486f,.022f,1.309f},Tile,ceramic);
        break;
    }
    case HotelCoffee:{
        q.box({0,.433f,0},{1.319f,.866f,.588f},finish(0,3),white,true);
        q.box({0,.886f,0},{1.384f,.039f,.635f},StoneTop,ceramic);
        q.box({-.316f,.418f,.298f},{.584f,.725f,.022f},Satin,storm);
        q.handle({-.113f,.53f,.302f},up,Z);
        q.soft({.283f,1.112f,-.112f},{.281f,.401f,.286f},.039f,Satin,ink);
        q.box({.283f,1.219f,.093f},{.239f,.084f,.209f},Titanium,steel);
        q.line({.284f,1.179f,.123f},{.284f,1.112f,.123f},.022f);
        for(float x:{-.405f,-.207f,.281f}){
            q.line({x,.903f,.118f},{x,.996f,.118f},.039f,Gel,porcelain,16,true);
            q.ring({x+.049f,.954f,.118f},Z,.024f,.004f,Gel,snow,13,4);
        }
        break;
    }
    case Sideboard:q.screenWall({0,0,0},0,2.127f,2.553f);break;
    case Desk:q.workstation({},0,1.769f);break;
    case Armoire:q.closet({},0,1.786f,2.518f,finish(0,4));break;
    case BellCart:{
        q.soft({0,.246f,0},{1.217f,.119f,.628f},.04f,Leather,plum,true);
        for(float x:{-.517f,.517f})for(float z:{-.224f,.224f}){
            q.line({x,.253f,z},{x,1.51f,z},.026f,Chrome,bronze);
            q.ring({x,.106f,z},X,.072f,.026f,Rubber,graf,16,6);
            q.line({x,1.51f,z},{0,1.859f,z},.026f,Chrome,bronze);
        }
        for(int i=0;i<3;i++)q.soft({-.36f+i*.36f,.673f,0},{.296f,.72f,.521f},.051f,Leather,i==0?walnut:i==1?sage:storm);
        break;
    }
    case IceBox:{
        q.box({0,.917f,0},{.989f,1.834f,.709f},Satin,steel,true);
        q.box({0,1.334f,.358f},{.693f,.546f,.036f},Rubber,ink);
        q.box({0,1.064f,.408f},{.691f,.026f,.14f},Titanium,chrome);
        q.monitor({0,1.611f,.41f},.343f,.116f,0,Screen);
        q.box({0,.393f,.366f},{.837f,.513f,.03f},Vent,storm);break;
    }
    default:break;
    }
}
void Arcade::guestLevel(){
    using namespace harukas;
    float l=hotel+.233f;
    for(int i=0;i<10;i++){
        float w=i==0||i==9?9.359f:6.7895f;
        for(float sign:signs){
            Zone q={l,l+w,sign<0?back+.07f:-4.077f,sign<0?-17.348f:terrace-.088f};
            suiteRoom(q,i,sign,(i+f+(sign>0?2:0))%5);
        }
        l+=w;
    }
    for(float s:signs){
        float z=s<0?-15.96f:-5.562f;
        for(int i=0;i<19;i++)lights(-25.617f+i*3.881f,z,1.449f,.084f);
        box({9.f,y+.006f,z},{71.59f,.013f,1.76f},Carpet,f<53?vec3(.313f,.356f,.37f):plum);
        for(float side:signs)
            box({9.f,y+.013f,z+side*.808f},{71.5f,.004f,.024f},Linen,bronze);
    }
}
void Arcade::suiteRoom(Zone q,int row,float side,int category){
    ++rooms;
    float hall=side<0?q.s:q.n;
    float window=side<0?q.n:q.s;
    float facing=side>0?0:isle::pi;
    bool club=f>=53;
    bool twin=category==1||category==4;
    bool large=row==0||row==9;
    float w=q.w(),door=q.l+(large?4.598f:3.862f);
    if(row>0)partition({q.l,q.n},{q.l,q.s},finish(1,0),.185f);
    opening({q.l,hall},{q.r,hall},door-q.l,1.452f,club?finish(0,2):finish(0,4));
    float end=hall+side*2.79f;
    partition({q.l+2.686f,hall},{q.l+2.686f,hall+side*1.372f},finish(1,0));
    partition({q.l,end},{q.l+2.686f,end},finish(5,2));
    placeKit(HotelSpa,q.l+1.341f,hall+side*1.396f,0,0,{1,1,side});
    placeKit(Armoire,q.r-1.144f,hall+side*.524f,facing);
    placeKit(HotelCoffee,q.r-.458f,hall+side*1.713f,-pi*.5f);
    float mid=q.l+(large?4.594f:3.116f);
    float dist=side>0?2.075f:2.307f;
    placeKit(twin?HotelTwin:HotelKing,mid,window-side*dist,facing);
    placeKit(SoftChair,q.l+.696f,window-side*1.05f,pi*.5f);
    placeKit(Desk,q.r-.517f,window-side*2.135f,-pi*.5f);
    if(large)placeKit(Loveseat,q.l+1.211f,window-side*1.995f,pi*.5f);
    if(club&&large){
        box({q.r-1.641f,head-.107f,window-side*1.59f},{2.613f,.148f,1.113f},Walnut,walnut);
    }
    float doorSign=door+.933f;
    vec3 sideN=-Z*side;
    box({doorSign,y+1.493f,hall-side*.094f},{.173f,.288f,.047f},Titanium,bronze);
    plate({doorSign,y+1.493f,hall-side*.12f},X*(-side*.14f),up*.163f,130+row+(side>0?10:0),white,sideN);
    vec3 wall={q.l+1.51f,y+1.316f,hall-side*.124f};
    plate(wall,X*(-side*1.197f),up*.77f,artPanel,category<2?glassBlue:clay,sideN);
    lights(mid,hall+side*3.391f,min(2.644f,w*.37f));
    lights(q.l+1.12f,hall+side*1.72f,.867f);
    box({mid,y+.006f,window-side*(dist+.62f)},{3.158f,.012f,2.486f},Carpet,category<2?sage:latte);
    for(float edge:{q.l+.369f,q.r-.389f}){
        box({edge,(y+head)*.5f,window-side*.167f},{.537f,head-y,.198f},Linen,flax);
        for(int i=0;i<6;i++)
            box({edge+(i-2.5f)*.091f,(y+head)*.5f,window-side*.294f},{.047f,head-y,.089f},Linen,cream);
    }
    box({q.center().x,head-.071f,window-side*.213f},{w-.332f,.136f,.339f},Satin,cream);
}
} // namespace isle::yard
