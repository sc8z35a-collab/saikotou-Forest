#include "arcade.hpp"
namespace isle::yard {
namespace {
using namespace harukas;
constexpr float quarter=pi*.5f;
constexpr vec3 deep(.159f,.306f,.322f),goldLeaf(.739f,.516f,.272f),charcoal(.122f,.142f,.193f);
void lightRing(Arcade& a,float x,float z,float h,float r){
    a.placeKit(Suspension,x,z,0,h,{r,1,r});
    auto p=vec3(x,a.y+h+.904f,z);
    if(a.head>p.y)a.line(p,{x,a.head,z},.021f,Chrome,bronze);
}
void grouping(Arcade& a,float x,float z,int sofa){
    a.box({x,a.y+.012f,z},{4.014f,.022f,4.117f},Carpet,sofa==SofaLeaf?deep:plum);
    a.placeKit(sofa,x,z-1.449f);
    a.placeKit(TeaTable,x,z);
    a.placeKit(Lounge,x-.857f,z+1.314f,pi-.286f);
    a.placeKit(Lounge,x+.857f,z+1.314f,pi+.286f);
    a.placeKit(PalmTub,x+1.931f,z-.873f);
}
void showcase(Arcade& a,float x,float z,int type,float yaw,float k){
    a.placeKit(Pedestal,x,z,0,0,{k,1,k});
    a.placeKit(type,x,z,yaw,.923f,vec3(min(k,1.389f)));
}
void frontDesk(Arcade& a,float x,float z,int label){
    for(float s:signs){
        a.placeKit(Reception,x+s*2.32f,z);
        a.placeKit(SoftChair,x+s*2.32f,z-1.071f);
        a.placeKit(Planter,x+s*5.876f,z);
    }
    a.box({x,a.y+1.411f,z-2.226f},{11.567f,2.821f,.219f},finish(0,3),white,true);
    a.box({x,a.y+2.478f,z-2.098f},{10.89f,.047f,.058f},Warm,amber);
    a.stripSign({x,a.y+1.887f,z-2.074f},X,4.643f,.774f,label);
    a.placeKit(Brochures,x-5.633f,z-1.065f,0);
    a.placeKit(MapCase,x+7.611f,z);
}
}
void Arcade::galleryFloor(){
    // North winter garden above the low block. The six galleries of
    // the projecting museum are arranged around one open through-route.
    for(int i=0;i<8;++i){
        float x=-25.733f+i*9.697f;
        placeKit(RoofTree,x,-22.187f,0,0,{1.35f,1.555f,1.35f});
        placeKit(Planter,x+2.107f,-22.327f);
        placeKit(ViewingBench,x+1.077f,-20.314f);
        if(x>-9&&x<20)placeKit(PalmTub,x,-4.191f);
    }
    for(float x:{-6.929f,2.377f,11.683f,20.941f}){
        box({x,y+.011f,stairAxis},{8.068f,.026f,6.61f},finish(0,7),white);
        placeKit(Planter,x,-13.454f);
        placeKit(Planter,x,-7.604f,pi);
        placeKit(ViewingBench,x+2.082f,-10.513f,quarter);
        placeKit(ViewingBench,x-2.091f,-10.513f,-quarter);
        lightRing(*this,x,-10.648f,5.88f,1.935f);
    }
    signStand(5.81f,-16.537f,4.007f,GardenSign);
    // Outdoor palm promenade across the northern transfer roof.
    railTop({hotel+.12f,north+.106f},{east-.12f,north+.106f},y,1.621f);
    for(float a:{hotel+.12f,east-.12f})railTop({a,north+.106f},{a,back},y,1.621f);
    for(int j=0;j<9;j++){
        float x=-24.207f+j*8.129f;
        placeKit(PalmTub,x,-33.87f,0,0,{1.437f,1.742f,1.437f});
        placeKit(ViewingBench,x+2.342f,-32.136f,pi);
        placeKit(Planter,x+4.339f,-34.272f);
    }
    for(int j=0;j<10;j++)box({-23.178f+j*6.963f,y+.013f,-30.423f},{.083f,.018f,9.383f},StoneTop,deep);
    for(float x:{-47.326f,-28.91f}){
        opening({x,4.17f},{x,18.14f},8.4f,3.423f,ivory,3.83f);
        opening({x,21.792f},{x,35.409f},6.809f,3.48f,ivory,3.886f);
    }
    for(int i=0;i<3;++i){
        float x=-56.531f+18.342f*i;
        for(int j=0;j<2;++j){
            float z=j?28.441f:11.44f;
            int art=3*j+i;
            vec3 c=art==1?deep:art==4?plum:art==2?jade:art==3?clay:glassBlue;
            if(j==0&&i>0){
                // The two inner rooms wrap the lift banks.
                partition({x-7.52f,4.166f},{x+7.52f,4.166f},ivory,.241f);
                for(float d:{-1.f,0.f,1.f})
                    plate({x+4.743f*d,y+2.067f,4.299f},X*3.111f,up*2.491f,artPanel,mix(c,sage,.29f*d),Z);
                placeKit(Tripod,i==1?-44.618f:-11.144f,8.281f);
                continue;
            }
            float wall=j?34.791f:4.595f,turn=j?-1:1;
            partition({x-8.47f,wall},{x+8.47f,wall},ivory,.215f);
            for(float d:{-1.f,0.f,1.f}){
                vec3 p(x+d*5.147f,y+2.583f,wall+turn*.128f);
                box(p,{4.562f,3.526f,.066f},Walnut,walnut);
                plate(p+Z*(turn*.037f),X*(4.431f*turn),up*3.399f,artPanel,mix(c,deep,.307f*(1+d)),Z*turn);
                box(p+vec3(0,-1.936f,turn*.027f),{.739f,.173f,.014f},Titanium,bronze);
                box(p+vec3(0,1.894f,turn*.321f),{3.27f,.055f,.121f},Warm,amber);
            }
            opening({x-8.47f,j?21.735f:18.211f},{x+8.47f,j?21.735f:18.211f},8.47f,4.22f,finish(1,0),3.624f);
            for(float d:signs){
                int type=d<0?art%2?Globe:Crystal:art%3?Shuttle:Marble;
                showcase(*this,x+4.146f*d,z,type,.486f*art,1.674f);
                placeKit(Tripod,x+4.772f*d,z+1.744f,0,0,vec3(.716f));
            }
            placeKit(ViewingBench,x,z+1.842f*turn);
            lightRing(*this,x,z,5.326f,1.924f);
        }
    }
    frontDesk(*this,3.089f,17.67f,GallerySign);
    for(float x:{-10.172f,-1.711f,6.816f,15.773f}){
        placeKit(Planter,x,26.583f);
        placeKit(ViewingBench,x,28.117f);
        lightRing(*this,x,27.23f,5.693f,1.477f);
    }
    for(float z:{6.323f,26.324f})grouping(*this,35.322f,z,SofaEarth);
    signStand(-45.829f,19.937f,3.81f,Artwork);
    signStand(17.313f,8.311f,3.76f,Observatory);
    for(int i=0;i<4;i++)placeKit(Turnstile,21.767f+i*1.82f,6.55f);
}
void Arcade::mezzanineWalk(){
    if(f==17||f==18){
        opening({-30.238f,18.947f},{-30.238f,35.507f},7.962f,3.226f,cedar);
        signStand(-42.539f,15.184f,3.14f,f==17?Amphitheatre:LibrarySign);
        if(f==17){
            box({-41.428f,y+.013f,26.291f},{18.09f,.027f,16.625f},Carpet,plum);
            for(int i=0;i<8;i++)for(int j=-5;j<=5;j++){
                if(j==0||j==3)continue;
                placeKit(Lounge,-41.493f+1.247f*j,22.583f+i*1.449f,pi);
            }
            box({-41.436f,y+1.5f,17.249f},{17.029f,3.017f,.292f},Slats,walnut,true);
            plate({-41.44f,y+1.698f,17.409f},X*6.735f,up*2.256f,Screen,ice,Z);
            placeKit(Podium,-45.511f,19.248f);
        }else{
            for(int j=0;j<5;j++)for(int i=0;i<3;i++)
                placeKit(Stack,-49.812f+j*2.982f,20.326f+i*2.583f,quarter);
            for(int i=0;i<3;++i)placeKit(MeetingTable,-48.171f+i*5.871f,32.414f);
        }
    }
}
void Arcade::skylineLobby(){
    bool inn=f==19||f==38;
    int key=f==38?ClubSign:inn?HotelSign:f==17?OfficeSign:LibrarySign;
    frontDesk(*this,5.27f,(f==38?-20.069f:-18.932f),key);
    for(float x:{-20.27f,27.771f,38.376f}){
        if(f==18)placeKit(Conference,x,-19.548f);
        else grouping(*this,x,-20.141f,inn?SofaEarth:SofaMist);
    }
    placeKit(Fountain,-9.327f,-21.817f);
    for(float x:{-15.358f,17.699f}){
        placeKit(InfoKiosk,x,-16.78f);
        placeKit(BellCart,x+1.563f,-16.736f);
    }
    if(f==38){
        for(int j=0;j<6;j++){
            float x=-22.915f+12.096f*j;
            grouping(*this,x,-.57f,j%2?SofaMist:SofaEarth);
            placeKit(HotelCoffee,x+3.61f,-.049f);
        }
        for(int j=0;j<3;j++){
            placeKit(BellCart,-2.046f+j*6.193f,-7.117f);
            placeKit(Planter,2.821f+j*6.193f,-13.788f);
        }
        // South promenade. A continuous exterior floor sits directly
        // above the 37F truss. The windscreen protects all three edges.
        railTop({middle+.159f,south-.151f},{east-.159f,south-.151f},y,1.847f);
        for(float x:{middle+.159f,east-.159f})railTop({x,terrace},{x,south-.151f},y,1.847f);
        railTop({middle+.159f,terrace},{hotel,terrace},y,1.847f);
        for(int j=0;j<8;++j){
            float x=-26.083f+j*9.212f;
            placeKit(RoofTree,x,29.786f,0,0,vec3(1.643f));
            placeKit(Planter,x,6.511f);
            placeKit(ViewingBench,x+3.673f,31.671f);
            if(j%2==0)placeKit(Binoculars,x+2.383f,34.53f,pi);
            if(j==4)continue;
            box({x,y+.025f,18.029f},{6.443f,.046f,12.169f},Teak,pine);
            for(float z:{14.441f,21.883f}){
                placeKit(Patio,x,z);
                placeKit(PalmTub,x+2.386f,z);
            }
            for(float s:signs)for(float t:signs){
                vec3 p(x+3.127f*s,y,18.029f+5.987f*t);
                line(p,p+up*3.211f,.068f,Titanium,bronze);
                barrier(p+up*1.61f,{.151f,3.216f,.151f});
                strip(p+up*3.186f,p+up*3.186f-X*6.254f*s,.089f,.143f,Satin,cream);
            }
            for(int k=0;k<16;k++){
                auto p=vec3(x+(k-7.5f)*.421f,y+3.274f,18.029f);
                box(p,{.188f,.077f,12.206f},Walnut,ash);
            }
        }
        for(float x:{-29.4f,44.54f})placeKit(Mobile,x,11.47f);
        placeKit(Fountain,43.837f,-1.713f,quarter);
        signStand(10.161f,-5.163f,3.675f,Lobby);return;
    }
    mezzanineWalk();
    placeKit(Brochures,-12.426f,6.677f);
    placeKit(InfoKiosk,12.736f,6.272f);
    placeKit(PalmTub,12.13f,2.218f);
    placeKit(PalmTub,-10.534f,1.137f);
    for(int k=0;k<6;k++){
        float x=-25.055f+k*12.534f;
        grouping(*this,x,31.624f,k%2?SofaLeaf:SofaEarth);
        if(f==18||f==17){
            placeKit(f==18?int(Stack):int(OfficeIsland),x,22.883f);
        }else{
            showcase(*this,x,22.018f,k%3==0?Globe:k%3==1?Wing:Marble,.271f*k,1.04f);
            lightRing(*this,x,22.018f,4.26f,1.374f);
        }
    }
    if(f==19){
        for(float x:{-21.04f,1.31f,30.566f})placeKit(Planter,x,-3.183f);
        for(float x:{-23.223f,-15.771f,17.23f,27.474f,37.718f})placeKit(BellCart,x,6.353f);
    }
    signStand(-3.268f,15.939f,4.768f,key);
}

void Arcade::clinic(){
    bool wellness=f==22;
    signStand(8.646f,-4.397f,3.692f,wellness?SpaSign:ClinicSign);
    for(int j=0;j<6;++j){
        float x=-20.915f+j*11.997f;
        // Each treatment bay has a separate entry and hand basin.
        opening({x-5.977f,-15.223f},{x+6.021f,-15.223f},5.993f,1.743f,ivory);
        if(j!=0)partition({x-5.974f,-24.534f},{x-5.974f,-15.223f},finish(1,1));
        stripSign({x,y+2.632f,-15.106f},X,2.517f,.318f,wellness?SalonSign:FirstAid);
        placeKit(wellness?Massage:Gurney,x-1.877f,-20.85f);
        placeKit(wellness?Pedicure:Machine,x-3.681f,-21.351f);
        placeKit(wellness?int(HotelCoffee):int(Pharmacy),x+2.853f,-23.348f);
        placeKit(Fountain,x-3.727f,-16.279f,pi);
        placeKit(wellness?int(Loveseat):int(Desk),x+3.663f,-18.687f,quarter);
        partition({x-.223f,-24.439f},{x-.223f,-19.323f},ivory,.171f,true);
    }
    for(float x:{-27.133f,-19.221f,-10.742f,12.331f,24.421f,36.887f}){
        placeKit(MedicalBench,x,19.872f,0);
        placeKit(Planter,x,18.664f,pi);
    }
    for(int i=0;i<5;i++){
        float x=-23.27f+i*14.993f;
        if(i>0)partition({x-7.496f,24.197f},{x-7.496f,35.481f},finish(1,0));
        opening({x-7.496f,24.197f},{x+7.496f,24.197f},7.496f,2.17f,finish(0,4));
        if(wellness){
            placeKit(SpaBench,x-4.334f,32.573f);
            for(int j=0;j<3;++j)placeKit(Fitness,x+.119f+j*2.037f,32.416f);
            placeKit(HotelSpa,x+4.571f,26.252f);
            placeKit(WetVanity,x-4.234f,25.477f);
            placeKit(PalmTub,x-1.153f,30.693f);
        }else{
            for(int j=0;j<3;++j){
                float dx=x-4.653f+4.624f*j;
                placeKit(Gurney,dx,31.665f);
                placeKit(Machine,dx+1.442f,31.085f);
                if(j<2)partition({dx+2.43f,30.314f},{dx+2.43f,35.477f},finish(1,0));
            }
            placeKit(Pharmacy,x-4.399f,24.891f);
            placeKit(Pharmacy,x+4.61f,24.891f);
        }
    }
    placeKit(Reception,-16.526f,6.875f);
    placeKit(Reception,20.492f,6.876f);
    placeKit(MapCase,-1.537f,13.657f);
    placeKit(Fountain,36.54f,3.962f);
}
void Arcade::offices(){
    // A-05. Two daylit office strips, with the central well and
    // fully glazed project rooms along the outer circulation spines.
    bool special=f==25||f==31||f==32;
    float northSide=(f==31||f==32)?-20.969f:-24.537f;
    for(float s:signs){
        float back=s>0?35.44f:northSide;
        float entrance=s>0?18.241f:-15.219f;
        float side=entrance+(s>0?1.18f:-.36f);
        for(int i=0;i<6;i++){
            float x=-21.669f+i*12.113f;
            float mid=.5f*(back+side);
            bool executive=(i+f)%5==1||i==5||special;
            if(executive){
                if(i>0)partition({x-6.056f,side},{x-6.056f,back},ivory,.105f,true);
                if(i<5&&!special&&(i+f+1)%5!=1&&i!=4)
                    partition({x+6.056f,side},{x+6.056f,back},ivory);
                for(float u:signs){
                    vec2 a(x+u*6.047f,side),b(x+u*1.087f,side);
                    partition(a,b,ivory,.105f,true);
                    strip(lift(a,y+1.133f),lift(b,y+1.133f),.127f,.054f,Titanium,bronze);
                }
                placeKit(i%2?Conference:MeetingTable,x,mid);
                if(back>0){
                    placeKit(ScreenSet,x,back-.725f,pi);
                    placeKit(OfficePair,x-3.81f,back-2.685f,pi);
                    placeKit(Loveseat,x+3.691f,back-1.467f,pi);
                    placeKit(Planter,x-3.53f,side+1.572f);
                    placeKit(Fountain,x+3.994f,side+1.016f);
                }else{
                    placeKit(InfoKiosk,x+4.611f,mid,quarter);
                    placeKit(Brochures,x-4.567f,mid,-quarter);
                }
            }else{
                int rows=s>0?3:f==31||f==32?1:2;
                for(int j=0;j<rows;++j)for(float t:signs)
                    placeKit(OfficeIsland,x+t*2.946f,mix(side,back,(j+.5f)/rows));
            }
        }
    }
    for(float x:{-20.766f,13.713f}){
        placeKit(Planter,x,8.161f);
        placeKit(ViewingBench,x,6.612f,pi);
    }
    for(float x:{-14.984f,-1.119f,9.736f,30.317f}){
        placeKit(Planter,x,-4.837f);
        placeKit(CopyRoom,x-2.011f,-4.837f);
        placeKit(Locker,x+3.538f,-4.837f);
    }
    placeKit(HotelCoffee,14.825f,8.985f);
    placeKit(IceBox,-10.214f,7.147f);
    placeKit(Fountain,42.851f,11.321f,quarter);
    placeKit(Fountain,-28.589f,12.474f,-quarter);
    signStand(-1.136f,11.937f,2.914f,OfficeSign);
}
void Arcade::lookout(){
    if(f==58){
        // This is the real floor visible through both upper openings.
        box({13.542f,y+.031f,stairAxis},{22.873f,.061f,14.686f},Teak,ash);
        for(float s:signs){
            float z=stairAxis+s*6.257f;
            for(int j=0;j<7;++j){
                float x=4.119f+j*3.098f;
                placeKit(j%3==0?RoofTree:Planter,x,z,0,.061f,j%3==0?vec3(1.45f,1.97f,1.45f):vec3(1));
            }
            for(int j=0;j<3;j++)placeKit(ViewingBench,6.675f+6.886f*j,z-s*1.667f,s>0?pi:0,.062f);
        }
        for(float x:{3.733f,23.41f})placeKit(PalmTub,x,stairAxis,0,.062f,vec3(1.361f,2.f,1.361f));
        showcase(*this,13.541f,stairAxis,Globe,.42f,2.656f);
        placeKit(Suspension,13.541f,stairAxis,0,5.121f,vec3(1.348f,1,1.348f));
        for(float x:{-20.f,32.33f}){
            grouping(*this,x,-20.23f,SofaLeaf);
            grouping(*this,x,-.777f,SofaEarth);
        }
        signStand(-6.621f,-2.187f,3.947f,GardenSign);
    }else if(f==59){
        frontDesk(*this,-12.685f,-19.428f,HarbourGifts);
        for(int j=0;j<7;++j){
            float x=2.264f+j*5.493f;
            placeKit(j%2?DisplayBags:Crockery,x,-22.387f);
            placeKit(j%2?SalesGlass:Perfume,x,.58f,pi);
        }
        for(int j=0;j<3;j++){
            float x=29.831f+j*4.388f;
            placeKit(HotBar,x,-15.216f);
            placeKit(TableFour,x,-7.421f);
        }
        signStand(31.227f,-12.611f,3.411f,Cafe);
    }else{
        // Ceiling light sculpture hangs 10 m into the central garden,
        // keeping the glass-lined observation walk open all around it.
        for(int j=0;j<4;++j)lightRing(*this,13.541f,stairAxis,-5.28f+j*2.503f,2.051f+.744f*j);
        for(float z:{-23.877f,2.492f}){
            bool north=z<0;
            for(int i=0;i<8;i++){
                float x=-24.663f+9.35f*i;
                placeKit(Binoculars,x,z,north?0:pi);
                if(i!=7)placeKit(ViewingBench,x+4.67f,z+(north?1:-1),north?pi:0);
            }
        }
        for(float s:signs){
            for(float z:{-18.721f,-2.793f})placeKit(Binoculars,s>0?44.323f:-26.141f,z,s*quarter);
        }
        for(int j=0;j<4;j++){
            placeKit(MapCase,29.87f+3.502f*j,-14.824f);
            placeKit(PalmTub,30.87f+j*3.516f,-5.817f);
        }
        signStand(13.556f,-.596f,4.684f,RoofSign);
        signStand(-15.719f,-4.251f,3.752f,Observatory);
    }
    placeKit(Fountain,-21.436f,-4.709f);
    placeKit(IceBox,-18.384f,-4.812f);
}
} // namespace isle::yard
