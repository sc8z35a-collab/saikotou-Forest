#include "arcade.hpp"

namespace isle::yard {
namespace {
constexpr vec3 wine(.512f,.062f,.108f),tangerine(.988f,.448f,.068f),kelp(.162f,.307f,.218f);
constexpr vec3 dyes[]={plum,jade,ash,sage,clay,blue,porcelain,storm,latte};
constexpr vec3 green(.457f,.744f,.157f),red(.811f,.147f,.066f),mint(.284f,.845f,.699f);

// A 24.6 m island terminus railcar. The platforms share the station
// datum with the cabin floor. There are six open passenger doors.
void express(Estate& a){
    a.soft({0,2.842f,0},{24.59f,.362f,2.804f},.174f,Titanium,steel,false,3);
    a.box({0,2.598f,0},{24.38f,.184f,2.638f},Plaster,snow);
    a.box({0,.011f,0},{24.435f,.072f,2.718f},Rubber,steel);
    for(float s:signs){
        a.box({0,2.476f,s*.722f},{23.215f,.089f,.164f},Cool,lamp);
        a.box({0,2.397f,s*1.349f},{24.212f,.584f,.121f},Enamel,wine);
        a.box({0,2.731f,s*1.377f},{24.077f,.049f,.054f},Chrome,chrome);
        a.box({0,2.199f,s*1.412f},{24.121f,.049f,.016f},Titanium,bronze);
        a.line({-9.403f,2.098f,s*.657f},{9.403f,2.098f,s*.657f},.025f);
        for(int i=-19;i<=19;++i){
            float x=i*.455f;
            if(abs(x)<.761f||abs(abs(x)-7.2f)<.766f)continue;
            a.line({x,2.072f,s*.657f},{x,1.902f,s*.657f},.013f,Leather,walnut,5);
            a.ring({x,1.838f,s*.657f},Z,.074f,.014f,Gel,snow,11,4);
        }
        // Pairs of sliding doors are retracted into the end screens.
        for(float x:{-7.2f,0.f,7.2f})for(float t:signs){
            a.box({x+t*.772f,1.113f,s*1.336f},{.088f,2.178f,.171f},Chrome,steel,true);
            a.box({x+t*.812f,1.077f,s*1.426f},{.066f,2.091f,.023f},Gel,tangerine);
        }
        float last=-12.097f;
        for(float stop:{-7.93f,-.73f,6.47f,12.097f}){
            float w=stop-last,c=(stop+last)*.5f;
            a.box({c,.483f,s*1.333f},{w,.964f,.161f},Enamel,porcelain,true);
            a.box({c,.524f,s*1.419f},{w,.326f,.027f},Enamel,wine);
            a.box({c,.144f,s*1.419f},{w,.117f,.021f},Titanium,steel);
            a.plate({c,1.557f,s*1.321f},X*w,up*1.21f,Clear,glassBlue,Z*s);
            a.barrier({c,1.526f,s*1.321f},{w,1.241f,.096f});
            for(int i=0;i<=4;i++){
                float x=last+i*w*.25f;
                a.box({x,1.564f,s*1.336f},{i==2?.175f:.062f,1.189f,.154f},Satin,ink);
                if(i%2==0)a.line({x,2.471f,s*.657f},{x,2.099f,s*.657f},.018f);
            }
            float lo=max(last+.21f,-9.393f),hi=min(stop-.21f,9.393f);
            if(hi>lo){
                float m=(lo+hi)*.5f,d=hi-lo;
                a.box({m,.242f,s*1.02f},{d,.386f,.448f},Satin,storm,true);
                int n=max(2,int(round(d/.456f)));
                for(int j=0;j<n;j++){
                    float x=lo+d*(j+.5f)/n;
                    vec3 color=j==0||j==n-1?plum:blue;
                    a.cushion({x,.478f,s*.977f},{d/n-.009f,.142f,.497f},color,.042f);
                    a.cushion({x,.766f,s*1.169f},{d/n-.009f,.494f,.133f},color,.052f);
                }
                for(float x:{lo,hi}){
                    a.line({x,.061f,s*.706f},{x,2.091f,s*.706f},.022f);
                    a.line({x,.775f,s*.706f},{x,.775f,s*1.248f},.022f);
                }
            }
            last=stop+1.46f;
        }
        float x=s*12.037f;
        a.soft({x,.508f,0},{.491f,1.027f,2.801f},.146f,Enamel,wine,true,3);
        a.soft({x,2.429f,0},{.491f,.584f,2.834f},.139f,Enamel,wine,true,3);
        a.plate({x+s*.153f,1.583f,0},Z*2.631f,up*1.188f,Clear,solar,X*s);
        a.plate({x+s*.253f,2.411f,0},-Z*(s*1.843f),up*.386f,arcLabel+ShortLine,amber,X*s);
        for(float z:{-1.293f,0.f,1.293f}){
            a.box({x+s*.125f,1.56f,z},{.145f,1.26f,.095f},Satin,seal,true);
            if(z==0)continue;
            float zz=z*.817f;
            a.line({x,.711f,zz},{x+s*.275f,.711f,zz},.141f,Satin,graf,16,true);
            a.line({x,.711f,zz},{x+s*.293f,.711f,zz},.098f,Warm,amber,16,true);
            a.line({x+s*.209f,1.025f,zz},{x+s*.206f,1.616f,zz*.48f},.017f,Satin,ink);
        }
        a.box({s*11.56f,.547f,0},{.773f,1.094f,2.383f},Satin,storm,true);
        a.plate({s*11.417f,1.097f,.376f},Z*.728f,X*.378f,Screen,ice,up);
        a.box({s*9.693f,1.306f,0},{.106f,2.568f,2.513f},Titanium,steel,true);
        a.plate({s*9.633f,1.532f,0},Z*1.349f,up*.697f,Mirror,glassBlue);
        a.box({s*5.826f,3.182f,0},{3.711f,.361f,1.928f},Vent,steel);
    }
}
void goods(Estate& q,int kind){
    bool coats=kind==Coats,fruit=kind==Produce,bags=kind==DisplayBags;
    bool jewels=kind==Jewels,wineShop=kind==Liquor;
    float w=coats?2.314f:2.472f;
    int levels=coats?1:fruit?2:jewels?1:wineShop?4:3;
    q.soft({0,.207f,0},{w,.414f,.869f},.054f,finish(0,3),white,true);
    q.box({0,.163f,.438f},{w-.122f,.027f,.01f},Titanium,bronze);
    float yTop=coats?1.772f:jewels?1.13f:fruit?1.112f:(.479f+levels*.382f);
    for(float s:signs)for(float t:signs){
        vec3 p(s*(w*.5f-.036f),0,t*.383f);
        q.line(p+up*.406f,p+up*yTop,.019f,Chrome,bronze,7);
    }
    q.barrier({0,yTop*.55f,0},{w,yTop*.914f,.834f});
    if(coats){
        q.line({-1.137f,1.722f,0},{1.137f,1.722f,0},.026f,Chrome,bronze);
        for(int i=-6;i<=6;i++){
            float x=.168f*i;
            vec3 c=dyes[(i+6)%9];
            q.ring({x,1.689f,0},X,.055f,.008f,Titanium,bronze,10,4);
            q.soft({x,1.095f,0},{.122f,1.048f,.433f},.055f,Linen,c);
            for(float t:signs){
                q.strip({x,1.632f,0},{x,1.514f,.257f*t},.029f,.036f,Oak,walnut);
                q.strip({x,1.507f,.201f*t},{x,.917f,.304f*t},.133f,.102f,Linen,c*.891f,X);
            }
            q.box({x,1.537f,.123f},{.031f,.097f,.203f},Leather,cream);
        }
        return;
    }
    for(int i=0;i<levels;++i){
        float h=(jewels?.821f:fruit?.548f:.467f)+i*(fruit?.491f:.382f);
        q.box({0,h-.029f,0},{w,.055f,.814f},jewels?Leather:StoneTop,jewels?plum:ceramic);
        q.box({0,h-.027f,.417f},{w,.015f,.021f},Warm,amber);
        int n=fruit?9:kind==Perfume?10:jewels?5:wineShop?11:6;
        for(int j=0;j<n;++j){
            auto p=X*((w-.127f)*((j+.5f)/n-.5f))+up*h;
            auto c=dyes[(3*i+j)%9];
            if(fruit||kind==Bread){
                for(int k=-1;k<=1;k++){
                    vec3 t=p+Z*(k*.221f)+up*.101f;
                    vec3 tone=fruit?(i==0?j<4?red:green:tangerine):mix(ash,cognac,.25f+.17f*k);
                    q.sphere(t,fruit?vec3(.102f,.097f,.104f):vec3(.156f,.091f,.092f),Gel,tone,8,5);
                    if(fruit)q.line(t+up*.089f,t+vec3(.016f,.124f,.012f),.008f,Oak,kelp,4);
                    else for(int a=-1;a<=1;a++)q.strip(t+vec3(a*.064f,.082f,-.025f),t+vec3(a*.064f+.019f,.082f,.026f),.009f,.015f,Gel,pine);
                }
            }else if(bags){
                q.soft(p+up*.111f,{.297f,.207f,.224f},.047f,Leather,c);
                q.ring(p+up*.224f,Z,.072f,.011f,Leather,walnut,12,4);
                q.box(p+vec3(0,.124f,.115f),{.054f,.04f,.018f},Chrome,bronze);
            }else if(kind==ShoeShelf){
                for(float t:signs){
                    auto b=p+X*(.083f*t);
                    q.soft(b+up*.023f,{.141f,.041f,.349f},.018f,Rubber,storm);
                    q.sphere(b+up*.077f,{.066f,.06f,.173f},Leather,c,9,5);
                    q.soft(b+vec3(0,.139f,-.087f),{.129f,.115f,.149f},.023f,Leather,c);
                }
            }else if(jewels){
                q.line(p,p+up*.137f,.067f,Leather,ink,9,true);
                q.ring(p+up*.147f,Z,.061f,.008f,Chrome,bronze,16,5);
                q.sphere(p+up*.209f,vec3(.025f),Chrome,jade,6,3);
            }else if(kind==Crockery){
                for(int k=0;k<5;++k)q.line(p+up*(.034f*k),p+up*(.034f*k+.023f),.146f,Gel,k==3?jade:porcelain,12,true);
                q.line(p+up*.161f,p+up*.261f,.067f,Gel,porcelain,9,true);
                q.ring(p+vec3(.073f,.222f,0),Z,.031f,.008f,Gel,porcelain,10,4);
            }else if(wineShop){
                auto col=j%3?kelp:plum;
                q.line(p,p+up*.229f,.052f,Gel,col,8,true);
                q.line(p+up*.212f,p+up*.318f,.024f,Gel,col,8,true);
                q.line(p+up*.309f,p+up*.335f,.026f,Titanium,bronze,8,true);
                q.line(p+up*.055f,p+up*.172f,.054f,Plaster,cream,8);
            }else{
                q.soft(p+up*.079f,{.132f,.158f,.135f},.034f,Enamel,c);
                q.line(p+up*.149f,p+up*.221f,.047f,Chrome,bronze,9,true);
                q.plate(p+vec3(0,.072f,.069f),X*.092f,up*.052f,Enamel,cream);
                q.box(p+vec3(0,.117f,-.191f),{.161f,.237f,.172f},Satin,c);
            }
            q.plate(p+vec3(0,-.022f,.431f),X*.134f,up*.045f,Plaster,white,Z);
        }
    }
    if(jewels){
        q.box({0,.617f,0},{w-.19f,.414f,.711f},Linen,plum);
        q.plate({0,yTop,0},X*w,Z*.791f,Clear,glassBlue,up);
        for(float s:signs)q.plate({0,.947f,s*.387f},X*w,up*.366f,Clear,glassBlue,Z*s);
    }
}
} // namespace

void Arcade::commerce(int type,Estate& q){
    if((type>=Perfume&&type<=Bread)||type==Liquor||type==Crockery){goods(q,type);return;}
    switch(type){
    case RailTrain:express(q);break;
    case Turnstile:{
        q.soft({0,.464f,0},{.398f,.928f,1.693f},.109f,Titanium,steel,true,3);
        q.soft({0,.925f,0},{.418f,.111f,1.707f},.046f,Satin,ink);
        q.box({0,.981f,.434f},{.219f,.013f,.311f},Cool,mint);
        q.box({0,.803f,.851f},{.276f,.091f,.012f},Satin,seal);
        q.box({0,.806f,.859f},{.201f,.019f,.017f},Warm,amber);
        q.line({0,.406f,.843f},{0,.406f,.857f},.121f,Cool,mint,14,true);
        for(float s:signs)q.box({s*.203f,.548f,.218f},{.019f,.555f,.333f},Rubber,storm);
        break;
    }
    case CityClock:{
        q.line(-Z*.091f,Z*.092f,.604f,Chrome,bronze,48,true);
        for(float s:signs){
            auto face=Z*(s*.107f);
            q.line(face,face*1.011f,.557f,Plaster,cream,48,true);
            face*=1.05f;
            for(int j=0;j<60;j++){
                vec3 d=X*sin(j*tau/60)+up*cos(j*tau/60);
                q.line(face+d*(j%5?.499f:.426f),face+d*.528f,j%5?.0033f:.0091f,Satin,ink,5);
            }
            for(float a:{-1.01f,1.084f,2.927f})q.line(face,face+(X*(s*sin(a))+up*cos(a))*(a<0?.289f:.396f),a>2?.006f:.018f,Satin,a>2?red:seal);
            q.sphere(face,{.036f,.036f,.018f},Titanium,bronze,12,5);
        }
        break;
    }
    case Locker:{
        q.box({0,1.026f,0},{3.093f,2.051f,.621f},Titanium,steel,true);
        for(int j=0;j<7;++j)for(int k=0;k<4;++k){
            vec3 p((j-3)*.436f,.296f+k*.49f,.311f);
            q.box(p,{.427f,.481f,.047f},Enamel,j%3==0?glassBlue:cream);
            q.box(p+vec3(.14f,0,.031f),{.06f,.256f,.022f},Satin,ink);
            q.box(p+vec3(.14f,.067f,.043f),{.044f,.032f,.009f},Cool,mint);
            q.handle(p+vec3(.07f,.024f,.016f),up,Z,.112f);
        }
        break;
    }
    case Fountain:{
        q.soft({0,.42f,0},{1.643f,.84f,.762f},.082f,finish(5,1),white,true);
        q.faucet({0,.841f,0},.695f,.413f);
        q.box({0,1.174f,-.328f},{1.638f,.676f,.087f},finish(5,5),white);
        q.plate({0,1.332f,-.281f},X*1.216f,up*.25f,arcLabel+WaterSign,white,Z);break;
    }
    case Pedestal:{
        q.box({0,.45f,0},{1.281f,.90f,1.281f},finish(5,4),white,true);
        q.box({0,.91f,0},{1.303f,.029f,1.303f},Chrome,bronze);
        q.box({0,.846f,0},{1.296f,.018f,1.296f},Warm,amber);
        q.plate({0,.57f,.646f},X*.734f,up*.15f,arcLabel+Artwork,cream);break;
    }
    case Wing:{
        // Brushed metal leaf with a curved spine.
        for(int j=0;j<42;++j){
            float u=j/41.f;
            vec3 a(.413f*sin(4*u),1.691f*u,.142f*cos(4*u));
            vec3 b=a+vec3(.127f+.321f*u,.43f,.323f*sin(5.38f*u));
            q.strip(a,b,.114f,.024f,Titanium,mix(bronze,chrome,u));
            q.line(a,b,.016f,Chrome,bronze,6);
        }
        break;
    }
    case SalesGlass:case ColdCase:case HotBar:{
        bool hot=type==HotBar;
        q.soft({0,.336f,0},{2.967f,.672f,1.014f},.061f,hot?Walnut:Titanium,hot?cognac:steel,true);
        q.box({0,.681f,0},{3.07f,.059f,1.096f},StoneTop,porcelain);
        q.box({0,.351f,.511f},{2.735f,.459f,.024f},hot?finish(0,2):Vent,hot?white:steel);
        for(float s:signs){
            q.line({s*1.469f,.705f,-.498f},{s*1.469f,1.365f,-.498f},.031f);
            q.line({s*1.469f,.705f,.479f},{s*1.469f,1.365f,.479f},.021f);
            q.plate({s*1.477f,1.029f,0},Z*.984f,up*.641f,Clear,glassBlue,X*s);
        }
        q.plate({0,1.034f,.488f},X*2.96f,up*.659f,Clear,glassBlue,Z);
        q.plate({0,1.356f,0},X*2.964f,Z*.981f,Clear,glassBlue,up);
        q.line({-1.482f,1.356f,.483f},{1.482f,1.356f,.483f},.021f,hot?Warm:Cool,hot?amber:lamp);
        for(int i=-2;i<=2;i++){
            float x=i*.547f;
            q.box({x,.728f,0},{.51f,.041f,.765f},Chrome,steel);
            for(int j=0;j<6;++j){
                vec3 p(x+.116f*(j%2?1:-1),.785f,((j/2)-1)*.23f);
                if(type==SalesGlass)q.object(p,(i+j+4)%4,.588f);
                else if(hot)q.sphere(p,{.102f,.072f,.079f},Gel,(j+i)%2?clay:pine,8,4);
                else{
                    q.soft(p,{.191f,.071f,.196f},.016f,Satin,ink);
                    q.box(p+up*.05f,{.177f,.043f,.167f},Linen,snow);
                    q.box(p+up*.079f,{.133f,.037f,.049f},Gel,red);
                }
            }
        }
        q.barrier({0,1,0},{2.961f,.679f,.987f});break;
    }
    case TableFour:q.dinner({},0,1.537f,.927f,4,false,2.856f);break;
    case Banquette:
        q.settee({0,0,.814f},pi,1.927f,plum);
        q.settee({0,0,-.814f},0,1.927f,plum);
        q.soft({0,.73f,0},{1.632f,.085f,.756f},.031f,StoneTop,cream,true);
        q.line({0,0,0},{0,.7f,0},.077f,Chrome,steel);
        for(float s:signs)for(float t:signs)
            q.line({.432f*s,.774f,.204f*t},{.432f*s,.799f,.204f*t},.135f,Gel,porcelain,16,true);
        break;
    case ChefStation:
        q.counter(2.747f,.792f,.891f,steel,true,true);
        for(int j=-3;j<=3;++j){
            vec3 p(j*.309f,1.59f,-.242f);
            q.line(p,p-up*.196f,.011f,Titanium,bronze);
            q.line(p-up*.207f,p-up*.29f,.062f,Chrome,steel,8,true);
        }
        break;
    case Stool:
        q.line({},up*.04f,.229f,Satin,storm,16,true);
        q.line({},up*.748f,.049f,Chrome,chrome);
        q.ring(up*.301f,up,.186f,.014f,Chrome,bronze,16,5);
        q.line(up*.704f,up*.797f,.236f,Leather,cognac,20,true);
        q.barrier(up*.394f,{.425f,.789f,.425f});break;
    case TeaTable:
        q.line(up*.387f,up*.465f,.561f,StoneTop,ceramic,24,true);
        q.line({},up*.419f,.083f,Titanium,bronze);
        q.line({},up*.041f,.289f,Satin,graf,14,true);
        for(float s:signs)q.object({s*.228f,.467f,.118f},s>0?0:2,.641f);
        q.barrier(up*.234f,{1.061f,.466f,1.061f});break;
    case Reception:case Cashier:{
        float w=type==Reception?4.519f:1.939f;
        q.soft({0,.509f,0},{w,1.018f,.827f},.068f,finish(0,2),white,true,2);
        q.box({0,1.046f,0},{w+.063f,.061f,.931f},StoneTop,porcelain);
        q.box({0,.127f,.417f},{w-.16f,.022f,.024f},Warm,amber);
        q.plate({0,.642f,.421f},X*(w*.616f),up*.343f,arcLabel+(type==Reception?ReceptionSign:Boutique),cream,Z);
        for(int s=0;s<(type==Reception?2:1);++s){
            auto p=X*(-w*.244f+s*w*.488f)+up*1.079f;
            q.line(p,p+up*.286f,.022f,Chrome,chrome);
            q.monitor(p+up*.326f,.536f,.337f,-.114f);
            q.box(p+vec3(.445f,.071f,.127f),{.212f,.141f,.179f},Satin,graf);
            q.plate(p+vec3(.445f,.145f,.126f),X*.14f,Z*.08f,Screen,mint);
        }
        break;
    }
    case Brochures:{
        q.box({0,.787f,0},{1.079f,1.574f,.246f},Walnut,walnut,true);
        for(int j=0;j<4;j++){
            float h=.183f+j*.344f;
            q.box({0,h,.199f},{1.037f,.022f,.214f},Titanium,bronze);
            for(int i=0;i<4;i++)q.plate({(i-1.5f)*.246f,h+.154f,.198f},X*.227f,up*.314f-Z*.128f,artPanel,dyes[i+j]);
            q.plate({0,h+.049f,.298f},X*1.024f,up*.106f,Clear,glassBlue);
        }
        break;
    }
    case InfoKiosk:case MapCase:{
        float w=type==InfoKiosk?.808f:2.021f;
        q.soft({0,1.086f,0},{w,2.174f,.246f},.096f,Satin,ink,true,2);
        q.box({0,.047f,0},{w+.114f,.094f,.704f},Titanium,steel);
        q.plate({0,1.208f,.128f},X*(w-.091f),up*1.573f,Screen,ice,Z);
        q.plate({0,1.719f,.132f},X*(w-.143f),up*.254f,arcLabel+Way,white,Z);
        q.box({0,.356f,.128f},{w-.117f,.023f,.024f},Cool,mint);
        break;
    }
    case CommRack:{
        q.box({0,1.097f,0},{.927f,2.192f,.919f},Satin,ink,true);
        for(int j=0;j<11;j++){
            auto p=vec3(0,.196f+j*.184f,.475f);
            q.box(p,{.889f,.168f,.064f},Vent,storm);
            for(int i=-2;i<=2;++i)q.box(p+vec3(i*.034f-.267f,0,.035f),{.012f,.022f,.011f},Cool,(i+j)%3?ice:mint);
            q.handle(p+X*.353f+Z*.054f,up,Z,.126f);
        }
        break;
    }
    default:break;
    }
}
} // namespace isle::yard
