#include "arcade.hpp"

namespace isle::yard {
namespace {
constexpr vec3 machinery(.129f,.328f,.358f),pipeBlue(.189f,.398f,.554f),
    rust(.671f,.182f,.089f),signal(1.027f,.61f,.112f),spruce(.332f,.522f,.445f);
constexpr float quarter=pi*.5f;
void wheel(Estate& q,vec3 p,float r){
    q.line(p-X*.103f,p+X*.103f,r,Rubber,seal,19,true);
    q.line(p-X*.113f,p+X*.113f,r*.67f,Titanium,steel,18,true);
    for(float s:signs){
        vec3 h=p+X*(s*.117f);
        q.line(h,h+X*.023f*s,r*.213f,Titanium,bronze,11,true);
        for(int i=0;i<6;i++){
            auto k=(Z*cos(tau*i/6.f)+up*sin(tau*i/6.f))*r;
            q.line(h+k*.235f,h+k*.526f,.017f,Satin,graf,5);
        }
    }
}
void shipping(Estate& q,bool fork,bool van,bool saloon){
    vec3 color=fork?signal:van?white:saloon?plum:jade;
    float s=van?1.141f:fork?.781f:saloon?1.083f:1.f;
    q.soft({0,.581f,0},{1.843f*s,.617f,4.273f*s},.146f,Enamel,color,true,3);
    for(float t:signs)for(float r:signs){
        wheel(q,{t*.872f*s,.324f,1.428f*r*s},.327f);
        q.soft({t*.584f*s,.674f,r*2.129f*s},{.346f*s,.152f,.065f},.026f,Gel,r>0?rust:cream);
    }
    for(float t:signs){
        q.box({0,.378f,t*2.123f*s},{1.673f*s,.151f,.139f},Rubber,storm);
        q.box({0,.496f,t*2.178f*s},{.529f,.161f,.027f},Gel,snow);
    }
    if(fork){
        for(float t:signs){
            q.box({t*.38f,1.295f,-1.712f},{.137f,2.552f,.173f},Satin,ink,true);
            q.box({t*.327f,.189f,-2.317f},{.127f,.109f,1.36f},Titanium,steel,true);
            q.line({t*.38f,.386f,-1.6f},{t*.38f,2.026f,-1.6f},.061f);
            for(float z:{-.839f,.714f})q.box({t*.621f,1.61f,z},{.051f,1.598f,.07f},Satin,ink);
        }
        q.box({0,2.434f,0},{1.436f,.107f,1.96f},Perforated,ink);
        q.chair({0,.816f,.315f},pi,graf);
        q.ring({0,1.463f,-.594f},safe(vec3(0,1,.362f)),.177f,.022f,Rubber,ink,13,5);
        q.line({0,.647f,-.676f},{0,1.462f,-.595f},.043f);
        q.box({0,1.053f,1.118f},{1.368f,.427f,.746f},Vent,signal);
        return;
    }
    if(van){
        q.soft({0,1.482f,.858f},{2.039f,1.827f,3.139f},.092f,Enamel,white,true,2);
        q.box({0,1.456f,2.44f},{1.928f,1.613f,.031f},Perforated,steel);
        for(float t:signs){
            q.box({t*.119f,1.413f,2.48f},{.071f,1.476f,.051f},Chrome,chrome);
            q.plate({t*1.023f,1.729f,.873f},-Z*(t*2.62f),up*.511f,arcLabel+Loading,glassBlue,X*t);
        }
    }
    float z0=van?-2.284f:-1.481f,z1=van?-.657f:1.647f;
    float top=van?2.19f:1.432f;
    float lo=van?z0+.262f:z0+.672f,hi=van?z1:z1-.551f;
    q.soft({0,top,(lo+hi)*.5f},{1.673f,.123f,hi-lo},.059f,Enamel,color,true,2);
    for(float s:signs){
        vec3 a(.837f*s,.858f,z0),b(.782f*s,top,lo),c(.782f*s,top,hi),d(.837f*s,.856f,z1);
        q.face(a,b,c,d,Clear,solar,s*X);
        q.strip(a,b,.087f,.079f,Titanium,color);q.strip(c,d,.153f,.125f,Titanium,color);
        q.line(mix(a,d,.54f),mix(b,c,.54f),.044f,Satin,ink);
        q.box({s*.935f,.734f,(z0+z1)*.5f},{.029f,.032f,.214f},Chrome,chrome);
        q.soft({s*.939f,.983f,z0+.271f},{.256f,.118f,.225f},.047f,Enamel,color);
        q.soft({s*.426f,.966f,lo+.658f},{.599f,.407f,.162f},.046f,Leather,graf);
    }
    for(float s:signs){
        vec3 v(0,.86f,s>0?z1:z0),p(0,top,s>0?hi:lo);
        q.face(v-X*.84f,v+X*.84f,p+X*.784f,p-X*.784f,Clear,solar,s*Z);
    }
    q.ring({.416f,1.087f,lo+.191f},safe(vec3(0,.467f,1)),.154f,.019f,Rubber,ink,16,5);
    q.box({0,.693f,-2.156f*s},{.821f,.233f,.079f},Vent,storm);
}
void cooler(Estate& q,vec3 p,float radius){
    q.line(p-Z*.045f,p+Z*.051f,radius,Satin,seal,26,true);
    q.ring(p+Z*.083f,Z,radius,.035f,Chrome,steel,25,4);
    for(int j=0;j<8;j++){
        float a=tau*j/8;
        auto u=(X*sin(a)+up*cos(a))*radius,v=cross(Z,u);
        q.face(p+u*.134f+Z*.099f,p+u*.223f-v*.28f+Z*.072f,p+u*.831f-v*.321f+Z*.068f,p+u*.921f+v*.045f+Z*.105f,Satin,steel);
        q.line(p+Z*.128f,p+u+Z*.128f,.009f,Satin,graf,4);
    }
    for(int j=1;j<6;++j)q.ring(p+Z*.147f,Z,radius*j/6,.007f,Titanium,graf,20,3);
    q.line(p,p+Z*.168f,radius*.196f,Satin,storm,12,true);
}
}
void Arcade::mechanical(int type,Estate& q){
    auto flange=[&](vec3 p,vec3 d,float r){
        vec3 u=safe(cross(d,X),Z),v=safe(cross(d,u));
        q.line(p-d*.041f,p+d*.041f,r*1.44f,Titanium,steel,14,true);
        for(int j=0;j<6;j++){
            vec3 b=p+(u*cos(j*tau/6)+v*sin(j*tau/6))*(r*1.212f);
            q.line(b-d*.059f,b+d*.061f,.013f,Chrome,bronze,6,true);
        }
    };
    auto gauge=[&](vec3 p){
        q.line(p,p+Z*.055f,.102f,Chrome,steel,14,true);
        q.plate(p+Z*.056f,X*.183f,up*.183f,Dial,lamp);
    };
    if(type==GeneratorSet||type==Chiller){
        bool gen=type==GeneratorSet;
        q.box({0,.126f,0},{5.227f,.252f,2.033f},Titanium,storm,true);
        q.box({-.836f,1.072f,0},{3.183f,1.653f,1.538f},Vent,gen?machinery:silk,true);
        q.box({1.693f,1.194f,0},{1.688f,1.966f,1.894f},Enamel,gen?spruce:snow,true);
        for(int j=0;j<2;j++)cooler(q,{-1.626f+1.467f*j,1.092f,.817f},.608f);
        for(float s:signs){
            q.line({-2.423f,2.084f,.489f*s},{1.126f,2.084f,.489f*s},.108f,Titanium,chrome,12,true);
            for(int j=0;j<7;j++){
                float x=-2.23f+j*.467f;
                q.line({x,1.463f,.489f*s},{x,2.084f,.489f*s},.076f,Satin,gen?machinery:pipeBlue);
                flange({x,2.084f,s*.489f},X,.108f);
            }
        }
        q.box({1.686f,1.432f,.974f},{1.176f,.842f,.115f},Satin,ink);
        q.plate({1.54f,1.449f,1.039f},X*.616f,up*.424f,Screen,ice);
        gauge({2.036f,1.583f,1.046f});
        for(int j=0;j<8;j++)
            q.box({1.26f+.114f*j,1.139f,1.046f},{.059f,.031f,.029f},Marker,j%3==0?amber:ice);
        if(gen){
            q.line({1.844f,2.197f,0},{1.844f,3.021f,0},.283f,Titanium,steel,16);
            q.line({1.844f,3.021f,0},{2.489f,3.021f,0},.279f,Slats,storm,16);
            flange({1.844f,2.476f,0},up,.283f);
        }
    }else if(type==GlassVat||type==IceBin){
        float r=type==GlassVat?1.763f:1.271f;
        vec3 tone=type==GlassVat?machinery:pipeBlue;
        q.line(up*.363f,up*3.774f,r,Titanium,tone,32,true);
        q.sphere(up*3.717f,{r,.399f,r},Titanium,chrome,26,8);
        q.line({},up*.384f,r*1.032f,Concrete,steel,24,true);
        q.barrier(up*1.99f,{r*1.832f,3.987f,r*1.832f});
        for(float h:{.386f,.961f,2.03f,3.15f,3.734f})q.ring(up*h,up,r,.057f,Chrome,steel,30,5);
        q.line({-.41f,.284f,r},{-.41f,3.628f,r},.084f,Satin,rust,11,true);
        for(float h:{.47f,2.76f,3.47f})flange({-.41f,h,r},up,.084f);
        for(float d:{-.293f,.293f})q.line({r,0,d},{r,4.13f,d},.034f);
        for(int i=0;i<14;i++)q.line({r,.224f+.293f*i,-.293f},{r,.224f+.293f*i,.293f},.026f);
        q.line(up*4.f,up*4.343f,.117f,Satin,tone,14,true);
        q.box({.282f,1.57f,r+.054f},{.727f,.668f,.236f},Satin,storm);
        gauge({.148f,1.713f,r+.193f});
        q.plate({.319f,1.416f,r+.184f},X*.549f,up*.209f,Flight,ice);
    }
    else if(type==BluePump||type==RedPump){
        auto tint=type==BluePump?pipeBlue:rust;
        q.box({0,.129f,0},{2.41f,.256f,1.122f},Titanium,graf,true);
        q.line({-1.034f,.718f,0},{.701f,.718f,0},.423f,Satin,tint,18,true);
        for(int i=0;i<16;++i){
            vec3 p(0,.718f+.427f*sin(i*tau/16),.427f*cos(i*tau/16));
            q.box(p-X*.473f,{.917f,.068f,.068f},Enamel,tint);
        }
        q.line({.58f,.721f,0},{1.166f,.721f,0},.536f,Titanium,tint,20,true);
        q.line({.807f,.974f,0},{.807f,1.851f,0},.152f,Enamel,tint,14,true);
        flange({.812f,1.514f,0},up,.152f);
        q.ring({.807f,1.341f,.238f},Z,.181f,.026f,Copper,bronze,19,5);
        for(int i=0;i<3;i++)q.line({.807f,1.341f,.238f},{.807f+.19f*cos(i*tau/3),1.341f+.19f*sin(i*tau/3),.238f},.013f);
        q.barrier({0,.748f,0},{2.127f,1.064f,.941f});
        gauge({.785f,1.087f,.542f});
    }else if(type==Panel||type==Transformer||type==Battery||type==Switch){
        bool grid=type==Transformer;
        q.box({0,1.217f,0},{1.476f,2.436f,1.168f},Satin,grid?machinery:type==Battery?solar:silk,true);
        for(float s:signs){
            q.box({s*.356f,1.164f,.607f},{.687f,2.263f,.041f},grid?Vent:Enamel,grid?sage:type==Battery?storm:steel);
            for(float h:{.216f,2.217f})q.box({s*.356f,h,.633f},{.591f,.164f,.014f},Vent,storm);
            q.handle({s*.078f,1.043f,.652f},up,Z,.193f);
            if(grid){
                for(int i=0;i<6;++i)q.line({s*.373f,2.39f+i*.058f,0},{s*.373f,2.422f+i*.058f,0},.125f,Enamel,cognac,12,true);
            }else if(type==Battery){
                for(int i=0;i<7;++i)q.box({s*.389f,.394f+i*.229f,.643f},{.371f,.145f,.014f},Vent,graf);
            }else{
                q.box({s*.356f,1.749f,.641f},{.422f,.38f,.03f},Satin,ink);
                gauge({s*.356f,1.756f,.659f});
                for(int i=-2;i<=2;i++)q.box({s*.366f+i*.094f,1.396f,.655f},{.044f,.042f,.035f},Cool,i==0?amber:ice);
            }
        }
    }else if(type==PipeStack){
        for(int i=0;i<4;i++){
            vec3 p(0,(i-1.5f)*.269f,0);
            vec3 c=i==0?rust:i==2?pipeBlue:chrome;
            q.line(p-X*3.f,p+X*3.f,.101f,Titanium,c,11,true);
            for(float s:signs)flange(p+X*(s*2.129f),X,.101f);
        }
        for(float s:signs)q.box({s*2.714f,0,-.151f},{.082f,1.28f,.107f},Titanium,steel);
    }else if(type==Pallet){
        for(float s:{-.459f,0.f,.459f})q.box({s,.047f,0},{.117f,.093f,1.09f},Oak,walnut);
        for(int j=-2;j<=2;j++)q.box({0,.106f,.219f*j},{1.171f,.034f,.192f},Oak,ash);
        for(float s:signs)for(float h:signs)for(int j=0;j<3;j++){
            vec3 p(.283f*s,.347f+.452f*j,.26f*h);
            q.box(p,{.558f,.441f,.503f},Linen,pine);
            q.box(p,{.071f,.447f,.515f},Linen,latte);
            q.plate(p+vec3(-.093f,-.081f,.252f),X*.153f,up*.111f,Perforated,white,Z);
        }
        q.barrier({0,.741f,0},{1.141f,1.483f,1.057f});
    }else if(type==Loader||type==VanCart||type==CompactCar||type==Saloon){
        shipping(q,type==Loader,type==VanCart,type==Saloon);
    }else if(type==ParkingRack){
        for(float s:signs)for(float d:signs){
            vec3 p(1.235f*s,0,2.52f*d);
            q.box(p+up*1.573f,{.149f,3.147f,.169f},Titanium,steel,true);
            for(int j=0;j<4;j++)q.box(p+up*(.193f+j*.212f),{.158f,.096f,.177f},Gel,signal);
        }
        q.box({0,1.893f,0},{2.518f,.166f,5.479f},Perforated,steel);
        q.box({0,.064f,-2.04f},{2.077f,.127f,.184f},Rubber,ink);
    }else if(type==Mobile){
        q.line({},up*5.698f,.097f,Titanium,chrome,10,true);
        q.barrier(up*2.755f,{.209f,5.51f,.209f});
        for(int k=0;k<4;k++){
            auto d=ray(k*quarter,0,.596f);
            q.line(up*4.38f,up*4.38f+d,.048f,Titanium,steel);
            q.soft(up*4.586f+d,{k%2?.271f:.113f,1.346f,k%2?.113f:.271f},.04f,Enamel,silk);
        }
        q.sphere(up*5.74f,vec3(.079f),Marker,clay,8,5);
    }else if(type==AxialFan){
        q.box(up*1.28f,{2.636f,2.56f,1.137f},Enamel,steel,true);
        cooler(q,{0,1.29f,.619f},1.11f);
    }
}
} // namespace isle::yard
