#include "research.hpp"
namespace isle::lab {
using namespace yard;
void Builder::bay(Type type){
    const bool orbital=type==Orbital;
    // 136 x 56 m excavated chamber. The B1 ring surrounds a 112 x
    // 42 m workpit, with two staggered stair flights at opposite corners.
    floor(-68,68,0,7,0,.51f,SteelFloor,industrial);
    floor(-68,68,49,56,0,.51f,SteelFloor,industrial);
    for(float s:signs)floor(s<0?-68.f:56.f,s<0?-56.f:68.f,7,49,0,.51f,SteelFloor,industrial);
    floor(-56,56,7,49,-drop,.81f,Concrete,industrial);
    box({0,13.426f,28},{136,.452f,56},Bedrock,industrial,true);
    box({0,6.622f,55.733f},{136,13.319f,.534f},Bedrock,cement,true);
    for(float s:signs){
        box({s*67.723f,6.6f,28},{.557f,13.296f,56},Bedrock,cement,true);
        // The concrete head of the retaining wall is recessed beneath
        // the stair nosing, including the capsule radius of a footstep.
        box({s*56.294f,-5.522f,28},{.562f,10.504f,42},Bedrock,cement,true);
        box({s*56.294f,-.129f,28},{.562f,.28f,42},Bedrock,cement);
        box({0,-5.38f,28+21.283f*s},{112,10.871f,.567f},Bedrock,industrial,true);
        vec3 p(0,0,28+21.086f*s);
        rail(p-X*55.98f,p+X*55.98f);
        barrier(p+up*.579f,{112,1.186f,.132f});
        stripe(p-X*56.f+Z*(.429f*s)+up*.008f,p+X*56.f+Z*(.429f*s)+up*.008f,.113f,.009f,yellow);
        line({-66,8.247f,28+s*18.79f},{66,8.247f,28+s*18.79f},.181f,Chrome,steel,10);
        girder({-67,7.854f,28+s*18.79f},{67,7.854f,28+s*18.79f},.728f,.931f,yellow);
        for(int j=-6;j<=6;j++){
            float x=j*10.f;
            vec3 tip(x,7.811f,28+18.79f*s);
            line(tip,tip+up*5.488f,.117f,Titanium,storm);
            vec3 column(x,0,28+23.707f*s);
            box(column+up*6.6f,{.927f,13.228f,1.064f},Concrete,cement,true);
            girder(column+up*6.986f,tip,.443f,.48f,steel);
            box(column+up*.715f,{1.041f,1.436f,1.168f},Safety,yellow,true);
            if(abs(j)<6){
                vec3 q(x,-drop,28+s*19.403f);
                for(float k:signs){
                    vec3 p=q+X*(k*2.762f);
                    line(p,p+up*7.054f,.098f,Titanium,aluminium,10);
                    box(p+up*6.998f,{1.002f,.688f,.168f},Carbon,storm);
                    box(p+up*6.998f-Z*(.118f*s),{.884f,.507f,.094f},Cool,lamp);
                }
            }
        }
        // The stair cuts are diametrically opposite. The upper landing
        // always joins the deck, the lower one is level with the shop floor.
        float z=s<0?12.f:44.f;
        for(auto range:{vec2(7,z-2.014f),vec2(z+2.014f,49)}){
            rail({s*56.084f,0,range.x},{s*56.084f,0,range.y});
            barrier({s*56.074f,.59f,(range.x+range.y)*.5f},{.15f,1.19f,range.y-range.x});
        }
        for(int j=0;j<3;j++){
            float x0=s*(56.f-j*9.6f),x1=x0-s*7.44f,y0=-3.6f*j,y1=-3.6f*(j+1);
            for(int i=0;i<24;i++){
                vec3 c(x0-s*(i+.5f)*.31f,y0-(i+1)*.15f-.079f,z);
                box(c,{.313f,.159f,4.f},SteelFloor,steel);
                box(c+up*.083f+X*(.128f*s),{.051f,.008f,4.f},Paint,i%8==0?yellow:storm);
            }
            ship.floors.push_back({{(x0+x1)*.5f,z},{7.44f,4.f},s<0?y0:y1,s<0?y1:y0,true});
            if(j!=2){
                float x2=x1-s*2.16f;
                floor(min(x1,x2),max(x1,x2),z-2,z+2,y1,.274f,Grate,aluminium);
                for(float t:signs){
                    rail({x1,y1,z+t*1.971f},{x2,y1,z+t*1.971f});
                    plate({(x1+x2)*.5f,y1+.561f,z+t*1.971f},X*2.164f,up*1.13f,Clear,blue,Z*t);
                    barrier({(x1+x2)*.5f,y1+.561f,z+t*1.971f},{2.166f,1.19f,.126f});
                    vec3 pier((x1+x2)*.5f,(y1-drop)*.5f,z+t*1.722f);
                    box(pier,{.39f,drop+y1,.433f},Titanium,storm,true);
                }
            }
            for(float t:signs){
                vec3 a(x0,y0,z+t*1.97f),b(x1,y1,z+t*1.97f);
                rail(a,b);
                strip(a-up*.21f,b-up*.21f,.351f,.186f,Satin,graphite);
                for(int k=0;k<12;k++){
                    vec3 q=mix(a,b,(k+.5f)/12);
                    barrier(q+up*.397f,{.648f,1.616f,.158f});
                    if(k%4==0)box(q-up*.117f,{.187f,.067f,.235f},Warm,amber);
                }
            }
        }
    }
    // Open gate at centre, windows to both sides, two additional doors
    // beside the crane supports. A single continuous viewing gallery.
    for(int j=-8;j<=8;j++){
        float x=8.f*j;
        bool door=j==0||abs(j)==6;
        box({x,8.327f,.25f},{8,9.784f,.485f},Concrete,cement,true);
        for(float s:signs){
            box({x+s*3.502f,1.817f,.255f},{.995f,3.635f,.493f},Concrete,cement,true);
            box({x+s*3.049f,1.789f,.281f},{.193f,3.578f,.877f},Titanium,storm,true);
        }
        if(!door){
            box({x,.463f,.251f},{6.128f,.917f,.468f},ServicePanel,industrial,true);
            box({x,3.181f,.213f},{6.148f,.629f,.515f},Concrete,cement,true);
            plate({x,1.888f,.241f},-X*6.016f,up*2.046f,Clear,blue,-Z);
            box({x,1.772f,.242f},{.106f,2.604f,.324f},Titanium,steel);
            barrier({x,1.847f,.24f},{6.095f,2.052f,.203f});
        }else{
            box({x,3.114f,.219f},{6.219f,.687f,.792f},Titanium,graphite,true);
            label({x,3.149f,-.192f},-X*2.214f,up*.515f,-1,-Z);
            for(float s:signs)box({x+2.917f*s,1.407f,-.218f},{.262f,2.814f,.136f},Safety,yellow);
        }
    }
    for(const auto& pipe:lines){
        vec3 a(pipe.offset,3.103f,.313f),b(pipe.offset,3.103f,2.774f+pipe.offset);
        line(a,b,pipe.radius*.56f,Titanium,pipe.color);
        line(b,{b.x,6.444f,b.z},pipe.radius*.56f,Titanium,pipe.color);
        line({-66,6.444f,b.z},{66,6.444f,b.z},pipe.radius,Titanium,pipe.color);
        for(float s:signs){
            float x=s*(53.f-.712f*pipe.offset),z=7.758f+.537f*pipe.offset;
            float y=5.83f-.477f*pipe.offset;
            duct({x,6.444f,b.z},{x,y,b.z},pipe.radius*.714f,Titanium,pipe.color);
            duct({x,y,b.z},{x,y,z},pipe.radius*.714f,Titanium,pipe.color);
            duct({x,y,z},{x,-10.84f,z},pipe.radius*.714f,Titanium,pipe.color);
        }
    }
    // Moving bridge crane hardware, suspended cable drum and a workshop
    // line with actual open space between the test stands and crew desks.
    for(int n=0;n<3;n++){
        float x=(n-1)*37.f+4.143f;
        for(float s:signs){
            girder({x+1.253f*s,8.841f,8.432f},{x+1.253f*s,8.841f,47.568f},1.187f,.735f,yellow);
            box({x,8.566f,28+18.791f*s},{4.461f,.591f,1.726f},Paint,industrial);
            for(int j=0;j<3;j++){
                vec3 a(x+1.427f*s,7.244f,12.228f+j*15.271f);
                box(a+up*.431f,{1.614f,.948f,1.017f},Satin,graphite);
                box(a-up*.056f,{1.411f,.139f,.92f},Cool,lamp);
            }
        }
        float z=21.747f+n*5.412f;
        box({x,9.579f,z},{3.822f,.824f,3.187f},Paint,yellow);
        line({x-1.06f,9.916f,z},{x+1.06f,9.916f,z},.527f,Chrome,steel,16,true);
        for(float s:signs)for(float t:signs)
            line({x+.801f*s,9.494f,z+t*.596f},{x+.284f*s,3.164f,z+t*.279f},.033f,Cable,ink,6);
        box({x,3.033f,z},{1.325f,.906f,1.101f},Safety,yellow);
        ring({x,2.098f,z},Z,.531f,.089f,Titanium,storm,18);
    }
    for(int i=-5;i<=5;i++){
        float x=11.367f*i;
        girder({x,11.612f,1.317f},{x,11.612f,54.794f},.733f,.64f,storm);
        for(int j=-1;j<=1;j++){
            vec3 p(x,10.894f,28+j*18.263f);
            box(p,{2.716f,.326f,1.881f},Slats,graphite);
            for(float k:signs)box(p+vec3(.657f*k,-.188f,0),{1.209f,.103f,1.606f},Cool,lamp);
        }
    }
    for(int j=-5;j<=5;j++)for(float s:signs){
        if(abs(j)==4||(j<0&&s<0)||(j>0&&s>0))continue;
        vec3 q(j*9.328f,-drop,28+s*13.988f);
        if(j%3==0)desk(q,s>0?0.f:pi,2);
        else{
            box(q+up*.587f,{4.789f,1.171f,2.607f},SteelFloor,storm,true);
            for(int k=0;k<3;k++)
                box(q+vec3((k-1)*1.442f,1.741f,0),{1.162f,1.122f,1.998f},
                    ServicePanel,k==1?aluminium:lastRed,true);
        }
    }
    for(float s:signs){
        for(int j=0;j<4;j++)
            rack({s*51.347f,-drop,26.427f+j*1.245f},-s*pi*.5f,1);
        stripe({-54,-drop+.011f,28+s*8.216f},{54,-drop+.011f,28+s*8.216f},.167f,.014f,yellow);
    }
    orbiter(orbital);
    bayDetail(orbital);
}
void Builder::orbiter(bool orbital){
    // Modular spacecraft suspended between the lifting stands.
    vec3 mid(0,-drop+6.471f,28);
    auto pos=[&](float x){return mid+X*x;};
    for(float s:signs)for(int j=-2;j<=2;j++){
        float x=j*11.637f;
        vec3 base(x,-drop,28+4.987f*s);
        box(base+up*.423f,{3.714f,.846f,1.946f},Paint,yellow,true);
        box(base+up*2.813f,{.82f,5.571f,.989f},Satin,graphite,true);
        line(base+up*4.859f,base+up*6.463f,.371f,Chrome,steel,11,true);
        girder(base+up*5.872f,pos(x),.694f,.869f,steel);
        line(base+up*.556f,pos(x)-up*3.353f,.178f,Titanium,aluminium,9,true);
    }
    for(int j=-3;j<=3;j++){
        float x=7.225f*j;
        float r=orbital?3.371f-(abs(j)%2)*.59f:3.779f-.272f*abs(j);
        vec3 tone=orbital?(j%2?bronze:alabaster):(j%2?pale:aluminium);
        line(pos(x-3.6125f),pos(x+3.6125f),r,orbital&&j%2?Copper:Gel,tone,40,true);
        for(float s:signs){
            ring(pos(x+3.412f*s),X,r+.039f,.169f,Titanium,graphite,36,6);
            ring(pos(x+2.984f*s),X,r+.042f,.066f,Chrome,steel,36,6);
            vec3 port=pos(x)+Z*(s*(r-.173f));
            line(port,port+Z*(.29f*s),1.122f,Carbon,storm,24,true);
            ring(port+Z*(.289f*s),Z,.979f,.107f,Titanium,steel,26);
            line(port+Z*(.251f*s),port+Z*(.341f*s),.771f,Lens,blue,22,true);
            for(int n=0;n<9;n++){
                vec3 bolt=port+Z*(.38f*s)+.972f*(up*cos(tau*n/9)+X*sin(tau*n/9));
                line(bolt,bolt+Z*(.114f*s),.057f,Chrome,steel,6,true);
            }
            for(int n=0;n<4;n++){
                float a=(n-2)*.315f;
                vec3 t=pos(x)+up*((r+.012f)*cos(a))+Z*(s*(r+.012f)*sin(a));
                line(t-X*3.181f,t+X*3.19f,.072f,Titanium,storm,7);
            }
        }
        if(orbital&&j%2==0){
            for(float s:signs){
                line(pos(x)+up*1.922f,pos(x)+up*6.f+Z*(s*8.82f),.331f,Titanium,aluminium);
                vec3 wing=pos(x)+up*6.f+Z*(s*10.5f);
                for(float offset:signs){
                    vec3 q=wing+Z*(2.211f*offset);
                    box(q,{6.939f,.274f,4.191f},Satin,steel);
                    plate(q+up*.148f,X*6.728f,Z*4.04f,Solar,blue,up);
                }
            }
        }
    }
    for(float s:signs){
        vec3 end=pos(25.27f*s);
        out->rod(end,end+X*(s*4.746f),3.056f,orbital?1.198f:1.931f,Titanium,aluminium,36,true);
        line(end+X*(s*4.703f),end+X*(s*5.441f),1.24f,Satin,storm,32,true);
        ring(end+X*(5.484f*s),X,1.187f,.153f,Chrome,steel,36);
        line(end+X*(5.477f*s),end+X*(5.59f*s),.962f,Carbon,seal,27,true);
        for(int j=0;j<6;j++){
            vec3 t=ray(tau*j/6,0,1.f);
            vec3 d(0,t.x,t.z);
            line(end+d*2.931f,end+X*(s*4.522f)+d*(orbital?1.163f:1.923f),.101f,Chrome,steel,8);
        }
    }
    barrier(mid,{61.21f,7.646f,6.483f});
}
} // namespace isle::lab
