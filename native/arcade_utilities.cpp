#include "arcade.hpp"

namespace isle::yard {
namespace {
using namespace harukas;
constexpr vec3 blueWater(.193f,.392f,.634f),redMain(.681f,.17f,.107f),gold(.941f,.623f,.14f);
constexpr float quarter=pi*.5f;
}
void Arcade::duct(vec3 low,vec3 high,float radius,int mat,vec3 c){
    vec3 d=high-low;
    float len=length(d);
    if(len<.006f)return;
    d/=len;
    strip(low,high,radius*1.442f,radius*2,mat,c);
    int n=max(1,int(round(len/3.121f)));
    for(int j=0;j<=n;++j){
        auto p=mix(low,high,float(j)/n);
        strip(p-d*.022f,p+d*.022f,radius*1.442f+.046f,radius*2+.046f,Titanium,steel);
    }
}
void Arcade::tube(vec3 a,vec3 b,float radius,vec3 c){
    if(distance(a,b)<.006f)return;
    line(a,b,radius,Titanium,c,8,true);
    int n=max(1,int(round(distance(a,b)/3.923f)));
    vec3 d=safe(b-a);
    for(int j=0;j<=n;j++){
        auto p=mix(a,b,float(j)/n);
        line(p-.058f*d,p+.058f*d,radius*1.238f,Titanium,chrome,8,true);
    }
}
void Arcade::technicians(){
    for(float x:{-6.884f,.821f,8.452f}){
        float k=x<0?-1.f:1.f;
        placeKit(Panel,x,-2.734f);
        placeKit(Switch,x+k*1.58f,-2.734f);
        placeKit(OfficePair,x,.531f);
    }
    signStand(0,3.044f,2.672f,PlantRoom);
}
void Arcade::fireExit(float x,float z){
    // Extinguisher and hose cabinet against a service wall.
    vec3 p(x,y+.831f,z);
    box(p,{1.243f,1.489f,.261f},Enamel,redMain,true);
    box(p+Z*.141f,{1.106f,1.275f,.035f},Satin,ink);
    line(p,p+Z*.227f,.407f,Titanium,redMain,23,true);
    for(int i=0;i<4;++i)ring(p+Z*.241f,Z,.147f+i*.067f,.026f,Rubber,silk,17,4);
    line(p+up*.543f+Z*.159f,p+up*.543f+Z*.197f,.061f,Marker,clay,9,true);
}
void Arcade::lowerService(){
    if(f==-5){
        // B5: four recovery vessels, thermal storage, grey water, plant
        // and distribution rooms, following the six bays of A-04.
        for(float x:{-10.119f,26.012f}){
            opening({x,-35.668f},{x,-15.02f},13.f,3.533f,concrete,3.f);
            opening({x,5.12f},{x,35.63f},10.f,4.11f,concrete,3.24f);
        }
        for(float l:{-45.458f,-10.119f,26.012f}){
            float r=l<-30?-10.119f:l<0?26.012f:45.41f;
            opening({l,4.741f},{r,4.741f},(r-l)*.57f,4.112f,concrete,3.61f);
        }
        for(int i=0;i<4;i++){
            float x=-40.634f+i*8.221f;
            placeKit(GlassVat,x,-29.52f);
            placeKit(i%2?RedPump:BluePump,x,-22.76f);
            tube({x+.807f,y+1.851f,-22.76f},{x+.807f,y+4.343f,-22.76f},.152f,blueWater);
            tube({x+.807f,y+4.343f,-22.76f},{x,y+4.343f,-29.52f},.152f,blueWater);
        }
        for(int j=0;j<3;j++)for(int i=0;i<5;i++)placeKit(IceBin,-5.361f+i*6.29f,-30.441f+j*6.481f);
        for(int j=0;j<5;j++)for(int i=0;i<3;i++)placeKit(i%2?Transformer:Switch,29.674f+j*3.089f,-31.228f+i*4.568f);
        for(int j=0;j<4;++j){
            float x=-40.271f+j*7.713f;
            placeKit(Chiller,x,10.472f);
            placeKit(GlassVat,x,26.883f);
            placeKit(BluePump,x,20.503f);
            tube({x,y+4.341f,26.883f},{x+.808f,y+4.341f,20.503f},.152f,blueWater);
            tube({x+.808f,y+4.341f,20.503f},{x+.808f,y+1.851f,20.503f},.152f,blueWater);
        }
        for(float z:{11.794f,23.332f,31.629f}){
            for(float x:{-4.683f,3.114f,11.283f,19.388f})placeKit(GeneratorSet,x,z);
            for(int i=0;i<6;++i)placeKit(i%2?Battery:Panel,28.989f+i*2.714f,z);
        }
        for(int j=0;j<5;j++)placeKit(PipeStack,-40.f+j*6.f,-15.681f,0,3.817f);
        technicians();
        signStand(-25.644f,-17.381f,4.219f,CarbonSign);
        signStand(4.612f,-15.582f,3.644f,CoolingSign);
        signStand(11.36f,17.26f,3.527f,Power);
    }else{
        bool garage=f==-4;
        for(float z:{-29.71f,26.73f}){
            float dir=z>0?1:-1;
            for(int j=0;j<27;j++){
                float x=-40.314f+j*3.098f;
                if(j==12||j==13||j==23||j==4)continue;
                box({x-1.499f,y+.015f,z},{.099f,.024f,5.904f},Enamel,snow);
                box({x,y+.015f,z+2.876f*dir},{3.099f,.024f,.099f},Enamel,snow);
                if(garage){
                    if(j%8!=3){
                        placeKit(ParkingRack,x,z,dir>0?0:pi);
                        if(j%4)placeKit(j%3?CompactCar:Saloon,x,z,dir>0?0:pi);
                        if(j%5)placeKit(j%2?Saloon:CompactCar,x,z,dir>0?0:pi,2.021f,vec3(.954f));
                    }
                }else if(j%3==1){
                    placeKit(VanCart,x,z,dir>0?0:pi);
                }else if(j%4){
                    for(int d=-1;d<=1;++d)placeKit(Pallet,x,z+1.352f*d);
                }
            }
        }
        for(float z:{-20.292f,19.895f}){
            float s=z>0?1:-1;
            for(int j=0;j<12;++j){
                float x=-37.568f+6.82f*j;
                box({x,y+.012f,z},{3.596f,.019f,.117f},Enamel,gold);
                if(j%3==0){
                    vec3 c(x,y+.016f,z);
                    for(float d:signs)strip(c+X*(s*1.821f),c+X*s*.735f+Z*d*.896f,.027f,.119f,Enamel,gold);
                }
            }
        }
        for(float x:{-41.7f,-33.152f,-22.625f,-11.334f,3.631f,15.821f,28.62f,39.382f}){
            placeKit(garage?CompactCar:Loader,x,4.334f,x>0?0:pi);
            if(!garage)for(int k=0;k<3;++k)placeKit(Pallet,x+.43f+1.517f*k,-2.825f);
        }
        for(float x:{-40.f,3.f,31.f})signStand(x,10.119f,3.646f,garage?Parking:Loading);
        placeKit(Fountain,1.654f,14.379f);
        if(!garage)for(int j=0;j<5;++j)placeKit(Panel,-42.f+j*1.712f,-14.055f);
    }
    float h=head-.227f;
    for(float z:{-16.27f,6.739f,17.753f,32.934f}){
        duct({-44.51f,h,z},{44.51f,h,z},.269f,Titanium,steel);
        for(float s:signs)tube({-45.367f,h,z+s*.693f},{45.367f,h,z+s*.693f},.103f,s<0?blueWater:redMain);
        if(f==-5&&z>0)continue;
        for(float x:{-44.261f,43.808f})tube({x,y+.27f,z-.694f},{x,h,z-.694f},.119f,redMain);
    }
    for(float x:{-33.f,-2.f,32.16f})fireExit(x,-35.297f);
}

void Arcade::outriggers(){
    float a= f==15?-63.751f:-29.771f;
    float b=f==15?16.367f:43.712f;
    float level=head-3.183f;
    for(float z:{6.134f,32.731f}){
        vec3 start(a,level,z),end(b,level,z);
        int n=int(round((b-a)/6.83f));
        for(float h:{0.f,2.879f})strip(start+up*h,end+up*h,.396f,.347f,Titanium,steel);
        for(int j=0;j<n;++j){
            auto side=[&](int k){return mix(start,end,float(k)/n)+up*(k%2?2.879f:0);};
            strip(side(j),side(j+1),.229f,.257f,Titanium,steel);
            strip(side(j)+Z*.151f,side(j+1)+Z*.151f,.057f,.057f,Warm,amber);
        }
        for(float x:{a,b})box({x,y+(head-y)*.5f,z},{.571f,head-y,.601f},Titanium,steel,true);
    }
}
void Arcade::powerGarden(){
    outriggers();
    for(float x:{-24.188f,-12.04f,2.972f,19.121f,37.235f}){
        if(f==15)placeKit(AxialFan,x,-33.655f);
        for(float z:{-17.862f,21.964f,29.114f})placeKit(f==15?GeneratorSet:Chiller,x,z);
        if(f==15)placeKit(Transformer,x-2.452f,-25.61f);
        placeKit(AxialFan,x+2.422f,33.59f,pi);
        tube({x,y+2.036f,29.115f},{x,head-1.231f,29.115f},.181f,blueWater);
        tube({x,y+.234f,-21.791f},{x,head-1.231f,-21.791f},.221f,redMain);
        duct({x,head-1.231f,-21.791f},{x,head-1.231f,29.115f},.508f,Titanium,steel);
    }
    if(f==15){
        // Transfer structure and maintenance deck above the cantilever.
        for(int i=0;i<4;++i){
            float x=-61.264f+i*6.172f;
            for(float z:{10.513f,29.547f}){
                placeKit(GlassVat,x,z,0,0,{1.24f,1.63f,1.24f});
                float t=z<15?15.f:25.f;
                placeKit(BluePump,x,t);
                tube({x,y+7.083f,z},{x+.802f,y+7.083f,t},.154f,blueWater);
                tube({x+.802f,y+7.083f,t},{x+.802f,y+1.851f,t},.154f,blueWater);
            }
        }
        placeKit(OfficeIsland,-21.425f,-2.723f);
        for(int i=0;i<7;i++)placeKit(i%3?Panel:Battery,2.133f+i*2.87f,9.217f);
        signStand(-41.832f,18.824f,3.651f,PlantRoom);
    }else{
        for(float x:{-17.27f,17.941f}){
            placeKit(Planter,x,7.774f);
            placeKit(Planter,x,1.227f);
        }
        for(int i=0;i<6;i++){
            placeKit(AxialFan,24.653f+3.412f*i,-3.316f);
            placeKit(i%2?CommRack:Switch,-26.177f+i*2.132f,-2.323f);
        }
    }
    signStand(-4.478f,18.56f,3.769f,f==15?Power:PlantRoom);
    for(float z:{-16.67f,16.091f,30.441f}){
        duct({-26.421f,head-.664f,z},{43.41f,head-.664f,z},.462f,Titanium,steel);
    }
}
void Arcade::damper(){
    using namespace harukas;
    // Two separately suspended mass blocks on the north and south grids.
    // Sliding bearing beds, reaction frames, cable hangers and hydraulic
    // links occupy their own floor area and share the normal collision world.
    for(float s:signs){
        float x=8.87f+15.624f*s,z=stairAxis+8.498f*s;
        vec3 at(x,y,z);
        box(at+up*.331f,{9.37f,.662f,5.736f},Concrete,steel,true);
        for(float d:signs){
            auto base=at+X*(d*4.16f);
            for(float k:signs){
                auto foot=base+Z*(k*2.357f);
                box(foot+up*3.08f,{.401f,6.161f,.421f},Titanium,chrome,true);
                line(foot+up*5.758f,at+vec3(3.114f*d,2.98f,1.686f*k),.09f,Chrome,steel);
                auto v=at+vec3(2.348f*d,.644f,1.309f*k);
                line(v,v+up*.437f,.388f,Rubber,ink,17,true);
                for(int j=0;j<4;j++)line(v+up*(j*.111f),v+up*(j*.111f+.039f),.409f,Titanium,steel,17,true);
            }
            box(base+up*5.892f,{.509f,.482f,5.361f},Titanium,steel);
            for(float k:signs)line(base+up*5.886f+Z*(k*2.33f),at-vec3(4.16f*d,-5.886f,2.33f*k),.111f,Titanium,chrome);
            strip(at+vec3(-4.4f,5.882f,2.31f*d),at+vec3(4.4f,5.882f,2.31f*d),.432f,.527f,Satin,steel);
        }
        for(int j=0;j<8;j++){
            auto c=at+up*(1.227f+j*.264f);
            box(c,{6.781f,.246f,3.968f},Titanium,j==2||j==5?gold:redMain,true);
            for(float k:signs)box(c+Z*(k*1.991f),{6.681f,.054f,.021f},Vent,storm);
        }
        for(float t:signs)for(int j=-1;j<=1;j++){
            vec3 a=at+vec3(j*2.321f,1.821f,1.88f*t),b=a+Z*(t*.721f);
            line(a,b,.126f,Chrome,chrome,13,true);
            line(mix(a,b,.51f),b,.183f,Titanium,blueWater,14,true);
        }
        placeKit(Panel,x+5.27f,-10.792f);
        placeKit(Panel,x+6.87f,-10.792f);
    }
    for(int i=0;i<5;++i){
        placeKit(Switch,30.246f+i*2.142f,-21.82f);
        placeKit(Transformer,-24.365f+i*1.784f,.943f);
    }
    signStand(9.19f,-15.547f,2.69f,PlantRoom);
    for(float z:{-14.794f,-6.761f})
        duct({-26.347f,head-.488f,z},{44.542f,head-.488f,z},.327f,Titanium,chrome);
}
} // namespace isle::yard
