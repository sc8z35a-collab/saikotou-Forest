#include "arcade.hpp"

namespace isle::yard {
using namespace harukas;
namespace {
constexpr float quarter=pi*.5f;
constexpr vec3 terrazzo(.681f,.643f,.58f),plinth(.314f,.272f,.217f);
constexpr vec3 warning(1.023f,.665f,.086f);
constexpr int queueItems[12]={Perfume,Coats,ShoeShelf,DisplayBags,Jewels,Crockery,Liquor,Bread,Produce,ColdCase,HotBar,SalesGlass};
constexpr int shopName[12]={Parfums,OceanSilk,Ladies,Travel,Atelier,HarbourGifts,PublicLounge,Rice,Market,Market,Rice,Cafe};
void edgeBand(Arcade& a,Zone z,vec3 tone){
    for(float x:{z.l,z.r})a.box({x,a.y+.013f,z.center().y},{.067f,.017f,z.d()},Titanium,tone);
    for(float t:{z.n,z.s})a.box({z.center().x,a.y+.013f,t},{z.w(),.017f,.067f},Titanium,tone);
}
void shop(Arcade& a,float x,float z,int k,bool mirror=false){
    // 8.5 x 6.8 m freestanding concession. Service spine facing the wall.
    float s=mirror?-1:1,angle=mirror?pi:0;
    int type=queueItems[k],side=queueItems[k>=6?6+(k-5)%6:(k+1)%6];
    a.box({x,a.y+.005f,z},{8.489f,.013f,6.795f},k<6?finish(0,4):finish(5,1),white);
    edgeBand(a,rectangle({x,z},8.49f,6.787f),bronze);
    vec3 fascia(x,a.y+2.651f,z-2.953f*s);
    a.box({x,a.y+1.433f,z-2.947f*s},{8.37f,2.863f,.207f},k%3?finish(0,k==6?4:2):finish(5,3),white,true);
    for(float sign:signs){
        auto p=fascia+X*(sign*4.017f);
        a.box(p+vec3(0,-1.247f,0),{.121f,2.736f,.398f},Titanium,bronze);
        a.box(p+vec3(0,-.991f,.207f*s),{.034f,1.782f,.036f},Warm,amber);
        a.placeKit(type,x+sign*2.396f,z-2.218f*s,angle);
        a.placeKit(sign>0?side:type,x+sign*2.234f,z+.308f*s,angle);
    }
    a.placeKit(Cashier,x+2.687f*s,z+2.427f*s,angle);
    a.placeKit(k%2?Brochures:InfoKiosk,x-3.77f*s,z+2.303f*s,angle);
    a.stripSign(fascia+Z*(.163f*s),X*s,3.392f,.477f,shopName[k]);
    a.box(fascia+Z*(s*2.69f)+up*.294f,{8.46f,.123f,5.73f},Slats,k%2?walnut:cream);
    for(float t:{-.8f,1.997f}){
        a.box({x,a.y+2.869f,z+t},{7.681f,.052f,.115f},Warm,mix(lamp,amber,.61f));
        for(float sign:signs){
            vec3 b(x+sign*3.451f,a.y+2.998f,z+t);
            if(a.head>b.y)a.line(b,{b.x,a.head,b.z},.016f,Titanium,steel,6);
        }
    }
}
void toilets(Arcade& a,float x,float z,int sign){
    a.partition({x-4.12f,z-3.02f},{x+4.12f,z-3.02f},finish(1,0));
    for(float s:signs)a.partition({x+4.12f*s,z-3.02f},{x+4.12f*s,z+3.02f},finish(1,0));
    a.opening({x-4.12f,z+3.02f},{x+4.12f,z+3.02f},4.12f,2.175f,finish(5,1));
    a.stripSign({x,a.y+2.623f,z+3.116f},X,2.277f,.376f,sign);
    for(float s:{-2.67f,0.f,2.67f}){
        a.placeKit(Wetroom,x+s,z-1.457f);
    }
    for(float s:signs)a.placeKit(WetVanity,x+s*2.619f,z+2.213f,pi);
}
void lobbyTable(Arcade& a,float x,float z,int key){
    a.placeKit(Reception,x,z);
    a.placeKit(Brochures,x-3.29f,z);
    a.placeKit(InfoKiosk,x+3.29f,z);
    for(float s:signs)a.placeKit(SoftChair,x+1.15f*s,z-1.068f);
    a.signStand(x,z-.24f,3.11f,key);
}
}
void Arcade::concourse(){
    // The eastern arrival hall takes the width of the three platforms.
    // Cars are stationary scenery, with the track below the platform line.
    bool street=f==1;
    if(street){
        for(int i=0;i<3;++i){
            float z=-31.716f+i*8.123f;
            placeKit(RailTrain,31.731f,z);
            for(float s:signs){
                float safe=z+s*1.901f;
                box({31.332f,y+.012f,safe},{26.050f,.023f,.317f},Perforated,warning);
                box({31.332f,y+.009f,safe-s*.261f},{26.041f,.016f,.091f},Gel,snow);
                // Point bars beneath the long light strips mark the stopping line.
                for(int j=0;j<9;++j)
                    box({19.29f+3.f*j,y+.026f,safe},{.142f,.021f,.274f},Rubber,graf);
                lights(29.993f,z+2.048f*s,28.167f,.231f,true);
                box({31.292f,y+3.79f,z+s*.77f},{28.201f,.397f,.177f},Titanium,steel);
            }
            box({17.804f,y+.279f,z},{.296f,.559f,2.207f},Rubber,graf,true);
            for(int j=-3;j<=3;j++)
                box({17.804f,y+.565f,z+j*.278f},{.301f,.045f,.127f},Gel,warning);
            vec3 name(18.776f,y+3.294f,z+1.942f);
            stripSign(name,Z,2.342f,.547f,i==1?Platform:ShortLine);
            plate(name+vec3(-.052f,0,1.406f),Z*.497f,up*.518f,130+i,amber,-X);
            for(float x:{22.861f,33.77f,41.352f})if(i!=2||x<40)placeKit(ViewingBench,x,z+3.559f,pi);
        }
        for(int j=0;j<10;j++)placeKit(Turnstile,14.081f,-32.48f+j*1.976f,quarter);
        for(int j=0;j<5;j++)placeKit(InfoKiosk,11.12f,-33.602f+j*1.594f,quarter);
        stripSign({13.628f,y+3.171f,-24.904f},Z,5.149f,.831f,Platform);
        for(float z:{-16.24f,-23.f,-33.f}){
            box({13.853f,y+3.879f,z},{.287f,.379f,2.673f},Titanium,chrome);
        }
        for(int i=0;i<7;++i)placeKit(Locker,-23.844f+i*3.248f,-35.214f);
        for(int i=0;i<3;++i)placeKit(Fountain,-21.7f+i*5.81f,-28.531f);
        partition({22.921f,20.336f},{29.588f,20.336f},finish(5,1),.171f,true);
        partition({22.921f,20.336f},{22.921f,34.383f},finish(1,0));
        opening({22.921f,34.383f},{29.588f,34.383f},3.38f,1.85f,finish(1,1));
        partition({29.588f,20.336f},{29.588f,34.383f},finish(1,0),.153f,true);
        stripSign({26.252f,y+2.657f,34.486f},X,2.915f,.469f,Security);
        for(int i=0;i<5;i++)placeKit(CommRack,23.645f,22.015f+i*1.027f,-quarter);
        for(int j=0;j<3;j++){
            placeKit(Desk,26.719f,22.719f+j*2.438f);
            placeKit(Panel,29.106f,22.731f+j*1.672f,quarter);
        }
        placeKit(OfficePair,26.404f,31.56f);
        for(int i=0;i<4;i++)placeKit(ViewingBench,42.061f,20.467f+i*3.951f,quarter);
        for(float x:{-40.697f,-22.677f,-11.084f,8.445f,17.519f})
            shop(*this,x,25.262f,x<-37?1:x<-20?0:x<0?4:x<10?5:3);
        for(float x:{-40.696f,-21.681f,-11.286f,9.241f,17.834f}){
            placeKit(Planter,x,33.353f);
            placeKit(ViewingBench,x,32.046f,pi);
        }
        lobbyTable(*this,6.814f,12.456f,Building);
        placeKit(BellCart,11.29f,12.57f);
        placeKit(MapCase,-7.65f,12.894f);
        for(float z:{-5.327f,7.773f})shop(*this,34.851f,z,z<0?0:5,z>0);
        for(float x:{-37.7f,-25.272f})placeKit(Planter,x,-18.823f);
        placeKit(MapCase,-14.483f,-2.104f);
        placeKit(InfoKiosk,-11.884f,-1.75f);
        for(float z:{-20.331f,-1.575f})placeKit(ViewingBench,-42.489f,z,-quarter);
        for(float x:{-32.f,0.f,35.f}){
            box({x,y+.009f,33.172f},{5.217f,.017f,3.446f},Carpet,storm);
            signStand(x,32.22f,3.766f,Way);
        }
    }else{
        for(float x:{-40.03f,-27.052f,-15.66f,-4.434f,7.011f,18.21f,29.853f,40.681f})
            shop(*this,x,-30.991f,6+int(abs(x*5.14f))%6);
        for(float x:{-39.866f,-24.812f,-13.627f,-2.278f,9.359f,20.072f,30.12f,40.679f})
            shop(*this,x,25.679f,6+int(abs(x*3.227f))%6,true);
        for(float x:{-40.f,-24.71f,-13.605f,-2.556f,8.8f,20.f,31.1f,41.f}){
            placeKit(x<0?Produce:ColdCase,x,32.68f,pi);
            placeKit(x<0?Bread:Liquor,x-1.106f,18.328f);
        }
        for(float x:{-40.433f,-29.316f})shop(*this,x,-15.11f,8);
        for(float x:{19.17f,30.323f,40.572f})shop(*this,x,-18.456f,9);
        for(float x:{-21.748f,-14.031f,6.f,13.57f,26.73f,36.33f}){
            for(float z:{-.666f,5.801f})placeKit(x<0?Produce:x>14?HotBar:Bread,x,z);
        }
        signStand(5.537f,10.831f,3.647f,Market);
        placeKit(Fountain,-27.96f,2.412f);
    }
    for(float s:signs){
        auto p=vec3(2.616f+s*7.62f,y+3.059f,17.03f);
        placeKit(CityClock,p.x,p.z,0,3.059f);
        line(p+up*.603f,{p.x,head,p.z},.024f,Titanium,bronze);
    }
    for(float z:{9.997f,15.823f})box({-1.169f,y+.011f,z},{43.763f,.015f,.067f},StoneTop,plinth);
}

void Arcade::emporium(){
    bool food=f==-2;
    int id=food?6:0;
    auto outlet=[&](float x,float z,unsigned k,bool turn=false){
        shop(*this,x,z,id+(k+(food?3:f))%6,turn);
    };
    for(int i=0;i<6;++i)outlet(-22.039f+i*10.366f,-30.343f,i);
    toilets(*this,40.111f,-30.811f,f%2==0?Ladies:Gents);
    outlet(-39.84f,-17.263f,3);
    outlet(-29.683f,-18.862f,4);
    outlet(19.886f,-18.568f,2);
    outlet(35.643f,-19.556f,3);
    for(int i=0;i<2;i++)outlet(-20.78f+i*10.114f,-.521f,i+3);
    outlet(7.254f,-.535f,5);
    for(float x:{-40.217f,-24.641f,-13.112f,-2.793f,7.38f,18.34f,29.318f,40.42f}){
        int k=int(abs(4.71f*x)+f+4);
        outlet(x,30.745f,k,true);
        if(x>-35)outlet(x,21.746f,k+2);
    }
    for(float x:{-41.739f,-29.437f,-19.301f,-10.407f,3.362f,11.572f,26.316f,35.651f,42.16f}){
        if(x>23.f||x<-36.f){
            for(float z:{.883f,6.072f})placeKit(queueItems[id+(int(abs(x+z))+f+2)%6],x,z);
        }else if(x<-27.f||x>0){
            placeKit(f%2?ViewingBench:Planter,x,3.816f);
            placeKit(f%2?Planter:ViewingBench,x,5.682f,pi);
        }
    }
    for(float x:{-10.284f,3.985f,14.374f})placeKit(Planter,x,11.451f);
    placeKit(Fountain,6.345f,-13.097f);
    placeKit(MapCase,12.659f,-8.977f);
    placeKit(InfoKiosk,-11.093f,-9.198f);
    placeKit(CityClock,3.157f,-6.36f,0,2.749f,vec3(.731f));
    line({3.157f,head,-6.36f},{3.157f,y+3.171f,-6.36f},.025f);
    signStand(-18.061f,8.268f,2.491f,food?Rice:LeftWing);
    signStand(33.358f,10.681f,2.491f,food?Market:RightWing);
    signStand(6.031f,16.671f,3.725f,food?Market:Boutique);
    signStand(-3.173f,9.298f,2.741f,Escalators);
    for(float x:{-27.766f,-6.17f,15.157f,38.358f}){
        for(float z:{-25.18f,16.849f}){
            box({x,y+.012f,z},{7.486f,.019f,.686f},StoneTop,terrazzo);
            box({x,y+.023f,z},{7.51f,.012f,.056f},Titanium,bronze);
        }
    }
}
void Arcade::diningHall(){
    auto bar=[&](float x,float z,int k){
        for(int i=-1;i<=1;i++){
            float a=x+i*2.961f;
            placeKit(i?k==Cafe?HotelCoffee:ChefStation:int(Showcase),a,z-2.31f);
            placeKit(i==0?Cashier:k==Cafe?SalesGlass:HotBar,a,z);
            if(i!=0)for(float s:signs)placeKit(Stool,a+s*.628f,z+1.144f);
        }
        box({x,y+1.367f,z-2.792f},{9.648f,2.734f,.178f},finish(0,2),white,true);
        box({x,y+2.751f,z-1.394f},{9.646f,.145f,3.38f},Slats,walnut);
        stripSign({x,y+2.372f,z+.262f},X,3.072f,.519f,k);
        box({x,y+2.612f,z-.331f},{8.881f,.091f,.156f},Warm,amber);
    };
    float start=f<15?-31.175f:-20.667f;
    for(float x:{-18.133f,5.591f,30.538f}){
        bar(x,start,f==57?ClubSign:int(x+35+f)%2?Cafe:Rice);
        for(float t:{-1.f,0.f,1.f})placeKit(f==57?Banquette:TableFour,x+t*4.177f,start+4.402f);
    }
    placeKit(Fountain,12.786f,-10.407f);
    if(f==57){
        signStand(6.64f,-6.79f,3.152f,ClubSign);
        for(int i=0;i<14;i++){
            float x=-23.35f+4.916f*i;
            placeKit(i%3==1?Planter:Banquette,x,1.538f);
            if(i%2==1)placeKit(TableFour,x,-3.099f);
        }
        for(float x:{-11.f,6.44f,19.543f}){
            placeKit(Citrus,x,-9.21f);
            placeKit(Loveseat,x+1.479f,-9.21f);
        }
        return;
    }
    for(int i=0;i<5;++i){
        float x=-22.739f+14.382f*i;
        bar(x,23.256f,(i+f)%3?Restaurant:Cafe);
        for(float dx:{-3.86f,0.f,3.86f})for(float z:{27.738f,32.682f})
            placeKit(z>30?Banquette:TableFour,x+dx,z,z<30?0:pi);
        placeKit(Planter,x+6.193f,30.079f,quarter);
    }
    if(f==20){
        for(float x:{-12.39f,14.533f}){
            placeKit(Planter,x,6.225f,quarter);
            placeKit(TeaTable,x,8.55f);
        }
        for(float x:{-19.372f,-10.29f,2.665f,11.942f,22.593f,33.699f}){
            if(x<0||x>12)placeKit(Planter,x,-4.057f);
        }
    }else{
        bar(-39.322f,-19.671f,KitchenSign);
        for(float x:{-40.918f,-31.807f,-16.267f,-9.671f,6.433f,13.263f,27.673f,34.516f,41.286f}){
            for(float z:{-1.f,3.165f})placeKit(f==14?Banquette:TableFour,x,z);
            if(x>22||x<-7)placeKit(Planter,x,6.697f);
        }
        for(float x:{-40.265f,-11.f,2.367f,14.66f,23.632f,33.669f})
            if(x>-35)placeKit(Planter,x,-16.144f);
        for(float z:{15.795f,20.796f,25.517f,30.496f})placeKit(Banquette,-39.761f,z);
    }
    signStand(5.472f,14.677f,3.993f,Restaurant);
}
} // namespace isle::yard
