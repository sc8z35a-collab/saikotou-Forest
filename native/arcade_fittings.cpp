#include "arcade.hpp"

namespace isle::yard {
namespace {
constexpr vec3 teal(.086f,.371f,.399f),cool(.746f,.851f,.866f);
constexpr vec3 cobalt(.13f,.238f,.416f),saffron(.889f,.504f,.173f);
constexpr vec3 cotton[]={plum,blue,flax,pine,sage,glassBlue,bronze,teal};
void mobileBase(Estate& q,vec3 p,float width,float depth){
    q.soft(p+up*.171f,{width,.112f,depth},.048f,Titanium,steel,true);
    for(float s:signs)for(float t:signs){
        auto c=p+vec3(s*(width*.5f-.092f),.074f,t*(depth*.5f-.092f));
        q.ring(c,X,.052f,.017f,Rubber,graf,10,5);
        q.line(c,c+up*.087f,.015f);
    }
}
void deskBank(Estate& q,bool full){
    int n=full?3:1;
    float w=1.462f*n;
    q.box({0,.722f,0},{w,.062f,1.451f},full?Oak:Gel,full?pine:snow);
    q.barrier({0,.361f,0},{w,.722f,1.445f});
    q.box({0,.911f,0},{w-.047f,.438f,.032f},Linen,full?glassBlue:teal);
    for(float s:signs){
        q.box({s*(w*.5f-.093f),.347f,0},{.039f,.694f,1.317f},Titanium,steel);
        q.box({s*(w*.5f-.093f),.591f,0},{.062f,.037f,1.384f},Satin,graf);
        for(int i=0;i<n;++i){
            float x=(i-(n-1)*.5f)*1.462f;
            vec3 p(x,.753f,s*.208f),axis=X*s;
            q.box(p+up*.006f,{.252f,.012f,.192f},Satin,storm);
            q.line(p,p+up*.296f,.024f,Satin,ink,6);
            q.box(p+up*.302f,{.607f,.362f,.037f},Satin,seal);
            q.plate(p+up*.302f+Z*(s*.019f),axis*.581f,up*.339f,Screen,(i==0&&s>0)?amber:ice,Z*s);
            q.box({x,.769f,.506f*s},{.417f,.027f,.16f},Vent,ink);
            q.sphere({x+.306f*s,.769f,.507f*s},{.045f,.027f,.065f},Satin,graf,7,4);
            q.box({x+.549f*s,.32f,.331f*s},{.298f,.64f,.597f},Satin,snow);
            for(int j=0;j<3;j++)q.box({x+.549f*s,.19f+.17f*j,.64f*s},{.122f,.017f,.026f},Satin,graf);
            q.box({x-.464f*s,.788f,.459f*s},{.224f,.072f,.341f},Linen,porcelain);
            q.box({x-.483f*s,.829f,.479f*s},{.207f,.017f,.297f},Linen,cotton[i+(s>0?2:0)]);
            // Five spoke swivel chair with a perforated shell.
            auto at=vec3(x-.044f,0,1.049f*s);
            q.line(at+up*.061f,at+up*.46f,.036f,Chrome,steel,6);
            for(int k=0;k<5;k++)q.line(at+up*.131f,at+ray(tau*.2f*k,.046f,.29f),.024f,Satin,graf,4);
            q.soft(at+up*.468f,{.499f,.106f,.472f},.046f,Linen,full?storm:plum);
            q.box(at+vec3(0,.764f,.224f*s),{.461f,.515f,.073f},Perforated,graf);
            q.barrier(at+up*.479f,{.463f,.957f,.468f});
        }
    }
}
void sculpture(Estate& q,int type){
    if(type==Crystal){
        for(int j=0;j<17;++j){
            float phase=j*2.4f;
            vec3 p=ray(phase,0,.345f*sqrt(j/16.f));
            float h=1.995f-.082f*j;
            vec3 v=p*1.76f+up*h;
            q.out->rod(p,v,.103f,.057f,Titanium,mix(ice,teal,j/17.f),6,true);
            q.out->rod(v,v+safe(v-p)*.261f,.057f,.001f,Chrome,chrome,6,true);
        }
    }else if(type==Globe){
        vec3 p(0,.953f,0);
        q.line({},up*.064f,.483f,Walnut,walnut,18,true);
        q.line({},up*.291f,.054f,Titanium,bronze);
        q.sphere(p,vec3(.572f),Enamel,cobalt,26,15);
        q.ring(p,safe(vec3(.26f,0,1)),.714f,.039f,Copper,bronze,42,6);
        for(int i=0;i<6;i++){
            q.ring(p,ray(pi*i/6,0,1),.582f,.009f,Titanium,bronze,31,4);
        }
        for(int i=-3;i<=3;++i){
            q.ring(p+up*(i*.145f),up,sqrt(.581f*.581f-square(i*.145f)),.009f,Titanium,bronze,31,4);
        }
        q.ring(p,safe(vec3(.18f,.851f,-.463f)),.793f,.011f,Warm,amber,31,4);
    }else if(type==Shuttle){
        q.line({},up*.026f,.31f,StoneTop,ink,18,true);
        q.line({},up*.63f,.021f,Chrome,steel);
        auto p=up*.656f;
        q.sphere(p,{.286f,.226f,.98f},Titanium,porcelain,22,9);
        q.sphere(p+vec3(0,.125f,.381f),{.231f,.151f,.414f},Enamel,solar,16,8);
        for(float s:signs){
            vec3 root=p+X*(s*.182f),tip=p+vec3(s*.896f,.071f,-.703f);
            q.face(root+Z*.649f,tip,tip-Z*.134f,root-Z*.678f,Chrome,chrome,up);
            q.strip(root+Z*.649f,tip,.057f,.067f,Titanium,bronze);
            auto a=p+vec3(s*.527f,0,-.319f);
            q.line(a-Z*.451f,a+Z*.374f,.109f,Satin,storm,14,true);
            q.line(a-Z*.462f,a-Z*.447f,.083f,Cool,ice,14,true);
            q.line(a+Z*.36f,a+Z*.429f,.121f,Titanium,bronze,14,true);
        }
    }else{
        for(int i=0;i<4;++i){
            vec3 p(0,.388f+.399f*i,0);
            q.ring(p,safe(ray(i*1.38f,.42f,1)),.422f+.039f*i,.111f,StoneTop,i%2?cream:jade,26,7);
        }
        q.line(up*.12f,up*.021f,.421f,Titanium,bronze,24,true);
    }
}
void sapling(Estate& q,bool fan){
    float h=fan?1.98f:2.603f;
    q.out->rod({},up*.655f,.482f,.631f,StoneTop,ceramic,19,true);
    q.ring(up*.649f,up,.608f,.041f,Titanium,bronze,22,5);
    q.line(up*.653f,up*.687f,.548f,Satin,graf,18,true);
    q.barrier(up*.481f,{1.046f,.961f,1.046f});
    q.out->rod(up*.657f,up*h,.117f,.062f,Walnut,cognac,9,true);
    for(int i=0;i<(fan?19:14);i++){
        float angle=i*2.39996f;
        vec3 axis=ray(angle,0,1),right=cross(axis,up);
        if(fan){
            auto arc=[&](float t){return up*h+axis*((1.294f-i*.034f)*t)+up*(t*(1.689f+.011f*i)-t*t*(2.292f-i*.085f));};
            for(int j=0;j<12;++j){
                float t=j/12.f;
                auto p=arc(t),r=arc(t+.0834f);
                q.line(p,r,.014f-.009f*t,Satin,sage,4);
                for(float s:signs){
                    vec3 f=right*(s*(.061f+.176f*sin(t*pi)))-up*(.078f+.052f*t)+axis*.121f;
                    q.face(p,r,r+f*.919f,p+f,Slats,mix(teal,sage,t),up);
                }
            }
        }else{
            float t=i/14.f;
            vec3 a=up*(1.247f+1.312f*t),b=a+axis*(1.035f-.47f*t)+up*.729f;
            q.out->rod(a,b,.055f,.016f,Walnut,walnut,6);
            for(int j=0;j<7;j++){
                float v=j/7.f;
                vec3 p=mix(a,b,v)+ray(j*2.38f,.13f,.263f);
                vec3 tint=mix(vec3(.124f,.278f,.146f),vec3(.551f,.681f,.288f),.26f*t+.61f*v);
                q.sphere(p,{.312f,.257f,.361f},Linen,tint,6,4);
                for(int k=0;k<3;++k){
                    auto d=ray(k*2.09f,.221f,.453f);
                    q.face(p-right*.071f,p+right*.071f,p+d+right*.093f,p+d-right*.082f,Gel,tint,up);
                }
            }
        }
    }
}
} // namespace
void Arcade::furnishings(int type,Estate& q){
    switch(type){
    case Pedicure:
        q.seats({},.87f,plum,bronze,false);
        q.soft({0,.196f,.812f},{.604f,.395f,.489f},.124f,Gel,porcelain,true,2);
        q.sphere({0,.347f,.812f},{.228f,.069f,.152f},Pool,glassBlue);
        break;
    case Massage:
    case Gurney:{
        bool medical=type==Gurney;
        mobileBase(q,{},.738f,1.53f);
        q.box({0,.411f,0},{.308f,.534f,.497f},Titanium,steel,true);
        q.soft({0,.702f,0},{.819f,.214f,2.082f},.061f,Leather,medical?cool:flax,true);
        q.cushion({0,.861f,-.652f},{.633f,.144f,.425f},porcelain,.069f);
        q.box({0,.812f,.461f},{.818f,.048f,.517f},Linen,medical?teal:plum);
        if(medical){
            for(float s:signs){
                for(float r:signs)q.line({s*.416f,.568f,r*.657f},{s*.416f,.988f,r*.657f},.019f);
                q.line({s*.416f,.988f,-.657f},{s*.416f,.988f,.657f},.019f);
            }
            q.line({-.328f,.263f,-.971f},{-.328f,1.937f,-.971f},.014f);
            q.line({-.36f,1.937f,-.971f},{-.127f,1.937f,-.971f},.013f);
            q.soft({-.194f,1.779f,-.971f},{.144f,.262f,.09f},.038f,Gel,cream);
        }else{
            for(int j=0;j<3;j++)q.line({-.198f,.904f,.358f+j*.129f},{.198f,.904f,.358f+j*.129f},.062f,Linen,j%2?latte:cream,11,true);
        }
        break;
    }
    case Machine:
        mobileBase(q,{},.643f,.656f);
        q.soft({0,.685f,0},{.601f,1.081f,.581f},.083f,Gel,snow,true);
        q.box({0,.716f,.294f},{.504f,.368f,.032f},Vent,steel);
        q.line(up*1.187f,up*1.562f,.036f,Titanium,steel);
        q.monitor({0,1.589f,.077f},.579f,.439f,-.024f,Flight,jade);
        for(int j=-1;j<=1;++j)q.line({j*.146f,1.094f,.283f},{j*.146f,1.094f,.316f},.041f,Satin,j==1?clay:teal,10,true);
        break;
    case MedicalBench:
        q.settee({},0,2.348f,cool);
        for(float s:signs)q.box({s*.387f,.643f,0},{.049f,.046f,.643f},Gel,teal);
        break;
    case Pharmacy:{
        q.box({0,1.181f,-.144f},{2.709f,2.362f,.217f},Plaster,porcelain,true);
        q.box({0,.399f,.045f},{2.703f,.798f,.567f},Gel,cool,true);
        for(int i=0;i<4;i++){
            float h=.834f+.361f*i;
            q.box({0,h-.022f,.128f},{2.716f,.041f,.404f},Titanium,chrome);
            for(int j=0;j<13;j++){
                auto p=vec3((j-6)*.191f,h,.192f);
                float dh=.112f+.046f*((i+j)%4);
                q.box(p+up*(dh*.5f),{.172f,dh,.217f},Gel,white);
                q.box(p+vec3(0,dh*.717f,.109f),{.172f,.041f,.009f},Satin,cotton[(i+j*2)%8]);
            }
        }
        q.box({0,2.302f,.073f},{2.712f,.143f,.519f},Satin,teal);
        break;
    }
    case OfficeIsland:case OfficePair:deskBank(q,type==OfficeIsland);break;
    case MeetingTable:case Conference:{
        int n=type==MeetingTable?3:7;
        float w=n*.839f+.263f;
        q.soft({0,.724f,0},{w,.084f,1.452f},.037f,Walnut,walnut);
        q.barrier({0,.371f,0},{w,.741f,1.416f});
        for(float s:signs){
            q.box({s*(w*.5f-.421f),.346f,0},{.06f,.692f,1.172f},Satin,storm);
            for(int i=0;i<n;++i){
                float x=(i-(n-1)*.5f)*.839f;
                q.chair({x,0,s*.963f},s>0?pi:0,ink,false);
                q.box({x,.782f,s*.415f},{.326f,.026f,.257f},Linen,i%2?cream:plum);
                q.line({x-.207f,.777f,s*.316f},{x-.207f,.777f,s*.463f},.006f,Satin,seal,5);
            }
        }
        for(int i=0;i<n;i+=2)q.box({(i-(n-1)*.5f)*.839f,.773f,0},{.517f,.021f,.149f},Vent,steel);
        break;
    }
    case CopyRoom:{
        q.soft({0,.584f,0},{.999f,1.169f,.78f},.04f,Enamel,silk,true);
        q.soft({0,1.216f,.018f},{1.078f,.132f,.874f},.05f,Satin,graf);
        q.box({0,1.312f,0},{.622f,.077f,.457f},Linen,snow);
        q.monitor({.326f,1.149f,.459f},.263f,.16f,-.294f);
        for(int j=0;j<4;j++){
            q.box({0,.241f+j*.173f,.397f},{.885f,.165f,.037f},Gel,snow);
            q.box({0,.271f+j*.173f,.419f},{.289f,.024f,.013f},Satin,storm);
        }
        q.box({-.046f,.971f,.389f},{.741f,.171f,.03f},Vent,graf);
        break;
    }
    case Stack:
        q.bookshelf({},0,2.389f,2.254f,5);
        q.bookshelf({0,0,-.392f},pi,2.389f,2.254f,5);break;
    case Podium:
        q.box({0,.55f,0},{.818f,1.104f,.554f},Walnut,walnut,true);
        q.soft({0,1.114f,0},{.963f,.081f,.677f},.033f,Walnut,walnut);
        q.line({.278f,1.151f,.232f},{.278f,1.422f,.232f},.012f,Satin,ink);
        q.line({.278f,1.422f,.232f},{.147f,1.459f,0},.013f,Satin,ink);
        q.sphere({.144f,1.462f,0},vec3(.025f),Satin,seal,8,5);
        q.plate({0,.799f,.281f},X*.774f,up*.14f,arcLabel+Building,cream);break;
    case Suspension:{
        q.ring({},up,1.219f,.045f,Copper,bronze,34,6);
        for(int i=0;i<24;i++){
            auto p=ray(i*tau/24.f,0,1.218f);
            vec3 r=p-up*(.526f+.564f*fract(.38f*i));
            q.line(p,r,.007f,Chrome,bronze,4);
            q.line(r,r-up*.189f,.044f,Warm,amber,8,true);
            if(i%6==0)q.line(p,up*.904f,.014f,Chrome,bronze,5);
        }
        break;
    }
    case Tripod:
        for(int j=0;j<3;++j)q.line(up*1.366f,ray(j*tau/3,.017f,.423f),.031f,Titanium,bronze);
        q.box({0,1.38f,0},{.818f,.178f,.527f},Satin,storm,true);
        q.plate({0,1.572f,0},X*.792f,Z*-.453f+up*.299f,Screen,ice);
        break;
    case Crystal:case Shuttle:case Globe:case Marble:sculpture(q,type);break;
    case PalmTub:case RoofTree:sapling(q,type==PalmTub);break;
    case Binoculars:{
        q.line({},up*.069f,.318f,Satin,storm,19,true);
        q.line(up*.051f,up*1.262f,.083f,Titanium,steel,13,true);
        q.line(up*.599f,up*.924f,.096f,Chrome,bronze,13);
        q.sphere(up*1.26f,vec3(.152f),Chrome,chrome,14,8);
        q.soft(up*1.418f,{.441f,.237f,.434f},.073f,Titanium,steel);
        for(float s:signs){
            vec3 b(.128f*s,1.476f,0);
            q.line(b-Z*.381f,b+Z*.342f,.069f,Satin,ink,15,true);
            q.line(b-Z*.387f,b-Z*.213f,.093f,Titanium,chrome,15,true);
            q.line(b-Z*.397f,b-Z*.387f,.076f,Mirror,cobalt,16,true);
            q.line(b+Z*.329f,b+Z*.361f,.073f,Rubber,seal,13,true);
            q.line(b+Z*.359f,b+Z*.365f,.052f,Mirror,teal,13,true);
        }
        q.barrier(up*.756f,{.487f,1.512f,.621f});break;
    }
    case ViewingBench:{
        for(float s:signs)q.box({s*.896f,.213f,0},{.094f,.423f,.543f},Titanium,steel);
        for(int j=0;j<7;j++)q.box({0,.459f,(j-3)*.092f},{2.271f,.079f,.079f},Oak,walnut);
        q.barrier({0,.254f,0},{2.236f,.504f,.583f});
        break;
    }
    default:break;
    }
}
} // namespace isle::yard
