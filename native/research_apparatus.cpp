#include "research.hpp"
namespace isle::lab {
using namespace yard;
void Builder::turntable(vec3 p,float r){
    line(p,p+up*.103f,r-.081f,Satin,graphite,42,true);
    line(p+up*.079f,p+up*.846f,r*.829f,Titanium,aluminium,42,true);
    line(p+up*.806f,p+up*.964f,r,Carbon,storm,48,true);
    line(p+up*.951f,p+up*.99f,r*.918f,Gel,blue,48,true);
    ring(p+up*.981f,up,r*.973f,.034f,Chrome,steel,48);
    plate(p+up*.996f,X*(1.837f*r),-Z*(1.837f*r),Globe,ice,up);
    barrier(p+up*.488f,{1.87f*r,.98f,1.87f*r});
    for(int j=0;j<12;j++){
        float a=j*tau/12;
        vec3 q=p+forward(a)*(.919f*r)+up*.963f;
        out->box(q,{.419f,.092f,.272f},Satin,aluminium,1.33f,a);
        plate(q+up*.057f,lateral(a)*.389f,forward(a)*.191f,68+100*(j+1),ice,up);
        if(j%3)chair(p+forward(a)*(r+.698f),a+pi+.109f);
    }
}
void Builder::dish(vec3 p,float r){
    // Radial parabolic reflector, reinforced back ribs and tripod feed.
    vec3 n=safe(vec3(-.493f,.434f,-.774f)),a=safe(cross(n,up)),b=safe(cross(a,n));
    vec3 hub=p+up*(r+1.158f);
    auto surface=[&](float angle,float f){
        return hub+r*((a*cos(angle)+b*sin(angle))*f+n*(.242f*f*f));
    };
    for(int j=0;j<36;j++){
        float u=j*tau/36,v=(j+1)*tau/36;
        for(int k=0;k<7;k++){
            float x=k/7.f,y=(k+1)/7.f;
            vec3 c=surface(u,x),d=surface(u,y),e=surface(v,y),f=surface(v,x);
            vec3 normal=safe(n-(d-hub)*(.504f/r));
            face(c,d,e,f,Gel,j%6==0?pale:alabaster,normal);
        }
        if(j%3==0){
            for(int k=0;k<6;k++){
                vec3 start=surface(u,k/6.f),end=surface(u,(k+1)/6.f);
                line(start-n*.049f,end-n*.047f,.051f,Titanium,steel,7);
            }
            if(j%12==0)line(surface(u,.91f),hub+n*(r*1.071f),.022f,Chrome,aluminium,8);
        }
    }
    ring(hub+n*(.242f*r),n,r,.036f,Titanium,aluminium,36,5);
    line(hub+n*(r*.974f),hub+n*(r*1.172f),r*.098f,Rubber,graphite,15,true);
    box(p+up*.103f,{2.231f,.207f,1.869f},Titanium,storm,true);
    line(p+up*.171f,hub-n*.316f,.153f,Satin,steel,12,true);
    for(float s:signs)for(float t:signs){
        vec3 q=p+vec3(s*.918f,.217f,t*.767f);
        line(q,hub-n*.481f,.066f,Titanium,aluminium,9);
    }
    line(hub-n*.794f,hub,.314f,Satin,aluminium,16,true);
    barrier(p+up*(r*.5f+.829f),{3.21f,r+.88f,3.232f});
}
void Builder::capsule(vec3 p,float k){
    // A pressure cabin in a test cradle. The cutaway faces the observation
    // gallery. The seat and instrument panel are behind the access collar.
    auto pos=[&](float t,float r,float angle){
        return p+k*vec3(r*sin(angle),t+1.036f,r*cos(angle));
    };
    constexpr float height[]={0,.194f,.43f,1.171f,2.931f,3.399f,3.821f,4.132f,4.314f};
    constexpr float width[]={1.79f,2.09f,2.241f,2.206f,1.951f,1.755f,1.572f,1.122f,.71f};
    for(int i=0;i<8;i++)for(int j=0;j<40;j++){
        float a=j*tau/40,b=(j+1)*tau/40;
        vec3 l=pos(height[i],width[i],a),r=pos(height[i],width[i],b);
        vec3 c=pos(height[i+1],width[i+1],b),d=pos(height[i+1],width[i+1],a);
        bool gap=j>=15&&j<=24&&i>=3&&i<=4;
        if(!gap){
            bool insulation=i==1||i==6;
            int material=insulation?finish(8,1,PadPanel):i==0||i==7?Titanium:
                        i==2?finish(14,j%5==0?3:1):i==5?finish(16,2):finish(9,2,EnamelPanel);
            face(l,r,c,d,material,i==0||i==5?graphite:i==2?vec3(1.228f):j%5==0?vec3(.877f):vec3(1.121f));
            if(i==3&&j%5==0){
                vec3 normal=safe(cross(r-l,d-l));
                vec3 anchor=(l+d)*.5f;
                line(anchor,anchor+normal*.129f,.128f,Titanium,steel,12,true);
                line(anchor+normal*.114f,anchor+normal*.147f,.084f,Carbon,seal,10,true);
            }
        }
        if(j%5==0&&i>=2)line(l,d,.028f*k,Titanium,steel,6);
        if(i==3||i==5)line(l,r,.023f*k,Chrome,steel,6);
    }
    auto c=[&](float y){return pos(y,0,0);};
    line(c(.423f),c(1.169f),2.173f*k,Carbon,storm,32,true);
    for(float side:signs){
        vec3 frame=p+vec3(side*2.781f,2.691f,-.19f)*k;
        plate(frame,-X*(.396f*k),up*(4.891f*k),finish(6,3),pale,-Z);
        vec3 reel=frame+up*(1.036f*k);
        line(reel,reel-Z*.367f,.301f,Titanium,steel,16,true);
        ring(reel-Z*.354f,Z,.264f,.046f,Paint,yellow,19,4);
        line(reel-Z*.359f,reel-Z*.44f,.099f,Chrome,steel,12,true);
        inset({frame.x,.287f,p.z-2.811f*k},-Z,.501f,.346f,finish(10,7),.028f,graphite);
    }
    line(c(4.264f),c(4.617f),.779f*k,Titanium,storm,19,true);
    ring(c(4.611f),up,.717f*k,.063f*k,Chrome,aluminium,27);
    for(float s:signs){
        soft(c(2.06f)+vec3(.596f*s,0,.23f)*k,vec3(.848f,1.361f,.226f)*k,.11f*k,Leather,storm);
        soft(c(1.577f)+vec3(.591f*s,0,-.511f)*k,vec3(.971f,.399f,.583f)*k,.082f*k,Carbon,ink);
        monitor(c(1.901f)+vec3(.61f*s,0,-.764f)*k,.876f*k,.418f*k,.513f,Flight,ice);
        float x=2.781f*s*k;
        box(p+vec3(x,2.63f*k,0),vec3(.413f,5.264f,.357f)*k,Titanium,storm);
        for(float t:signs){
            vec3 q=p+vec3(x,.099f,2.236f*t*k);
            line(q,p+vec3(x,4.873f*k,0),.099f*k,Titanium,steel,9);
        }
        line(p+vec3(x,2.997f*k,0),c(1.965f),.193f*k,Chrome,steel,11,true);
        // Sagging instrument looms drape over a real side support.
        for(int m=0;m<5;m++){
            auto path=[&](float a){
                return p+vec3(s*(2.196f+.149f*m+.42f*a),3.483f-.779f*a-1.843f*sin(pi*a),
                                -.969f+.067f*m+1.996f*a)*k;
            };
            for(int i=0;i<12;i++)line(path(i/12.f),path((i+1)/12.f),.034f,
                                      Rubber,m%3?ink:lastRed,6);
        }
    }
    box(p+up*.249f,{6.304f*k,.49f,5.619f*k},SteelFloor,graphite);
    box(p+up*.683f,{3.461f*k,.941f,3.32f*k},Titanium,steel);
    barrier(p+up*(2.683f*k),vec3(6.281f,5.396f,5.597f)*k);
}
void Builder::tank(vec3 q,float r,float h,vec3 tone){
    line(q+up*(.18f*h),q+up*(.836f*h),r,Titanium,tone,19,true);
    for(float s:signs){
        vec3 a=q+up*((s<0?.181f:.831f)*h);
        sphere(a,{r,h*.102f,r},Titanium,tone,19,6);
        ring(a,up,r,.037f,Chrome,steel,21,5);
        line(q+vec3(r*.659f*s,0,0),q+vec3(r*.659f*s,h*.186f,0),.068f,Chrome,steel,8,true);
    }
    line(q+up*h*.89f,q+up*h,.107f,Titanium,steel,9,true);
    vec3 gauge=q+up*(.63f*h)-Z*r;
    line(gauge+Z*.08f,gauge-Z*.114f,.142f,Chrome,steel,15,true);
    plate(gauge-Z*.121f,-X*.184f,up*.184f,Dial,ice,-Z);
    label(gauge-up*.439f-Z*.021f,-X*(r*.846f),up*.214f,76,-Z);
    line(q+up*(.229f*h),q+up*(.254f*h),r+.019f,Paint,aluminium,19,true);
    barrier(q+up*h*.448f,{1.92f*r,.892f*h,1.92f*r});
}
void Builder::benches(Type t){
    float d=fit[t].depth;
    auto station=[&](vec3 p){
        // A functional public drinking station with a tap above its basin.
        box(p+up*.456f,{.936f,.912f,.66f},Titanium,aluminium,true);
        line(p+up*.911f,p+up*.952f,.291f,Chrome,steel,18,true);
        ring(p+up*.954f,up,.264f,.019f,Chrome,chrome,18);
        vec3 spout=p+vec3(0,1.216f,.231f);
        line(spout,spout-up*.322f,.027f,Chrome,chrome,8);
        line(spout,spout-Z*.24f,.026f,Chrome,chrome,8);
        line(spout-Z*.239f,spout-Z*.239f-up*.054f,.027f,Chrome,chrome,8,true);
        box(p+vec3(0,1.208f,.312f),{.911f,.565f,.067f},Titanium,aluminium);
        box(p+vec3(0,1.347f,.27f),{.214f,.05f,.022f},Cool,ice);
        kit.fountains.push_back(spout-Z*.271f-up*.038f);
    };
    if(t==Control){
        turntable({0,.021f,10.61f},3.03f);
        for(float s:signs){
            for(int i=0;i<3;i++)desk({s*7.67f,0,6.69f+4.33f*i},-s*pi*.5f,3);
            for(int i=0;i<2;i++)desk({s*(1.762f+3.563f*i),0,d-4.849f},0,2);
            for(int j=0;j<3;j++)for(int i=0;i<2;i++){
                vec3 c(s*(1.265f+2.443f*j),2.37f+1.431f*i,d-.258f);
                box(c,{2.458f,1.453f,.124f},Carbon,ink);
                int mode=(s>0?0:3)+i*6+j;
                plate(c-Z*.077f,-X*2.344f,up*1.348f,68+(1+mode)*100,
                      j==1?ice:vec3(.563f,.863f,1.066f),-Z);
            }
            for(int i=0;i<3;i++)rack({s*(8.103f+.929f*i),0,d-1.047f},0,0);
        }
        station({-8.682f,0,2.255f});
    }else if(t==Radar||t==Optics){
        if(t==Radar){
            dish({-.85f,0,9.861f},1.826f);dish({3.7f,0,14.03f},.923f);
        }else{
            // Optical bench with a collimator, focus stage and lens hood.
            for(float s:signs){
                vec3 c(s*3.444f,1.221f,10.444f);
                box(c-up*.141f,{2.82f,.366f,8.112f},Grate,storm);
                barrier(c-up*.282f,{2.836f,1.912f,8.114f});
                for(int i=0;i<5;i++){
                    vec3 a=c+Z*((i-2)*1.411f);
                    box(a-up*.641f,{1.66f,1.09f,.27f},Titanium,steel);
                    box(a+up*.431f,{.1f,.817f,.077f},Chrome,chrome);
                    ring(a+up*.785f,Z,.316f,.046f,Titanium,aluminium,23,7);
                    line(a+up*.785f-Z*.015f,a+up*.785f+Z*.021f,.296f,Lens,blue,19,true);
                }
                for(int j=0;j<4;j++){
                    vec3 p=c+up*.801f+Z*(2.64f+j*.286f);
                    line(p-Z*.146f,p+Z*.146f,.439f-j*.057f,Titanium,j%2?storm:steel,18,true);
                }
            }
        }
        for(int i=-2;i<=2;i++){
            desk({i*3.282f,0,d-1.892f},0,2);
            rack({-10.29f,0,9.27f+1.101f*i},pi*.5f,0);
            desk({9.691f,0,11.344f+2.26f*i},-pi*.5f,2);
        }
    }else if(t==Capsule||t==Hull){
        for(float s:signs){
            for(int i=0;i<4;i++){
                desk({8.754f*s,0,7.54f+4.732f*i},-s*pi*.5f,2);
                rack({s*(7.361f+i*.906f),0,d-1.217f},0,1);
            }
            casework({s*4.218f,0,d-1.106f},4.163f,1.1f,1.146f,lastRed);
        }
        if(t==Capsule){
            capsule({0,0,12.6f},1.11f);
            desk({-3.732f,0,6.691f},.135f,3);
            desk({3.311f,0,7.443f},-.091f,3);
            for(float s:signs)line({s*3.086f,5.766f,12.6f},{s*3.086f,7.59f,12.6f},.032f,Chrome,steel);
            for(int i=-1;i<=1;i++)tank({i*1.761f,0,21.919f},.606f,3.88f,aluminium);
        }else{
            // A curved alloy shell on compression fixtures, with clamps.
            box({0,.468f,13},{7.741f,.94f,11.774f},SteelFloor,storm,true);
            for(int i=0;i<=24;i++){
                auto at=[&](int j,float z){
                    float a=(j-12)*.094f;
                    return vec3(sin(a)*3.641f,3.689f*cos(a),z);
                };
                if(i<24)face(at(i,7.642f),at(i+1,7.642f),at(i+1,18.27f),at(i,18.27f),Titanium,
                            i%4==0?steel:aluminium);
                if(i%4==0)line(at(i,7.652f),at(i,18.27f),.039f,Chrome,steel);
                if(i<24)for(float z:{7.634f,10.f,14.18f,18.28f}){
                    line(at(i,z),at(i+1,z),.067f,Titanium,graphite);
                    if(i%2==0)box(at(i,z)+up*.072f,{.092f,.086f,.197f},Satin,yellow);
                }
            }
            for(float s:signs){
                vec3 a(s*4.381f,0,12.178f);
                box(a+up*3.25f,{.62f,6.5f,.71f},Titanium,graphite,true);
                girder(a+up*5.959f,{0,5.959f,12.178f},.72f,.79f,steel);
            }
            line({0,3.79f,12.17f},{0,5.727f,12.17f},.497f,Chrome,steel,24,true);
            barrier({0,2.12f,13.047f},{6.842f,3.972f,10.884f});
        }
    }else if(t==Garden||t==Clean||t==Care){
        for(float s:signs){
            for(int j=0;j<3;j++){
                vec3 q(4.353f*s,0,5.524f+.241f*d*j);
                if(t==Care){
                    berth(q,1.041f,2.114f,aluminium,vec3(.452f,.767f,.811f));
                    line(q+vec3(s*.782f,0,.706f),q+vec3(s*.782f,2.011f,.706f),.023f,Chrome,steel);
                    monitor(q+vec3(.837f*s,1.699f,.753f),.546f,.414f,.022f,Screen,jade*1.46f);
                }else{
                    casework(q,4.139f,.956f,1.453f,aluminium);
                    box(q+up*1.032f,{4.223f,.096f,1.522f},StoneTop,pale);
                    for(int i=-3;i<=3;i++){
                        vec3 p=q+vec3(.51f*i,1.077f,.21f);
                        line(p,p+up*.349f,.118f,StoneTop,i%2?alabaster:seaGreen,11,true);
                        line(p+up*.348f,p+up*.416f,.069f,Titanium,graphite,10,true);
                        ring(p+up*.191f,up,.118f,.007f,Marker,ice,11,4);
                    }
                    box(q+up*1.799f+Z*.497f,{4.204f,.065f,.617f},Gel,pale);
                    for(float side:signs)line(q+X*(side*1.931f),q+X*(side*1.931f)+up*1.81f,.037f,Chrome,steel);
                    chair(q-Z*1.28f,.083f,seaGreen);
                }
            }
            for(int i=0;i<4;i++){
                vec3 p(9.924f*s,0,d*(.344f+i*.169f));
                box(p+up*.435f,{1.357f,.871f,2.975f},Satin,steel,true);
                if(t==Garden){
                    if(s<0){
                        box(p+up*1.444f,{1.267f,1.116f,2.846f},Aqua,vec3(.16f,.554f,.588f));
                        for(float j:signs)plate(p+up*1.435f+X*(.651f*j),Z*2.945f,up*1.181f,Clear,jade,X*j);
                        for(float j:signs)box(p+up*(1.452f+.594f*j),{1.332f,.083f,2.988f},Titanium,steel);
                    }else for(int j=0;j<3;j++){
                        vec3 a=p+up*(.893f+j*.611f);
                        box(a,{1.24f,.074f,2.967f},Titanium,aluminium);
                        box(a+up*.564f,{.927f,.038f,2.867f},Marker,i%2?vec3(1.484f,.67f,1.112f):lamp);
                        for(float u:signs)for(int k=-2;k<=2;k++)
                            plant(a+vec3(.261f*u,.039f,k*.517f),.478f-.019f*(k+j));
                    }
                    for(float j:signs)line(p+Z*(1.447f*j),p+Z*(1.447f*j)+up*2.802f,.043f,Chrome,steel);
                    barrier(p+up*1.286f,{1.461f,2.507f,2.918f});
                }else{
                    box(p+up*1.764f+X*(s*.497f),{.373f,1.717f,2.952f},ServicePanel,alabaster,true);
                    box(p+up*2.621f,{1.367f,.139f,3.014f},Titanium,aluminium);
                    box(p+up*2.533f,{.789f,.069f,2.623f},Cool,lamp);
                    for(int k=-1;k<=1;k++)box(p+up*1.19f+Z*(k*.923f),{.876f,.472f,.88f},Gel,pale);
                }
            }
            desk({4.928f*s,0,d-2.212f},0,2);
        }
        station({-7.336f,0,2.216f});
    }else if(t==Commons||t==Quarters){
        for(float s:signs){
            for(int i=0;i<4;i++){
                vec3 p(3.792f*s,0,4.056f+i*3.685f);
                if(t==Quarters){
                    berth(p,1.366f,2.181f,storm,i%2?pale:aluminium,true);
                    box(p+vec3(0,1.123f,1.67f),{4.836f,2.246f,.151f},ServicePanel,cream,true);
                    casework(p+vec3(s*4.974f,0,0),1.894f,1.886f,.984f,industrial);
                    box(p+Z*1.571f+up*1.843f,{1.583f,.094f,.132f},Warm,amber);
                }else{
                    soft(p+up*.741f,{2.669f,.115f,1.166f},.053f,Oak,ash);
                    box(p+up*.371f,{1.306f,.697f,.401f},Titanium,aluminium);
                    barrier(p+up*.393f,{2.688f,.796f,1.173f});
                    for(float j:signs){
                        chair(p+vec3(j*.723f,0,-1.074f),.11f*j,seaGreen);
                        chair(p+vec3(j*.723f,0,1.089f),pi,seaGreen);
                        line(p+vec3(j*.723f,.794f,0),p+vec3(j*.723f,.829f,0),.183f,Gel,cream,15,true);
                    }
                }
            }
            if(t==Commons){
                casework({s*8.829f,0,d-1.478f},4.328f,.934f,1.123f,ash);
                for(int j=0;j<3;j++)plant({s*9.286f,0,7.07f+j*2.69f},1.417f);
                monitor({s*4.96f,2.021f,d-.252f},2.773f,1.349f,.028f,Dial,ice);
            }
        }
        station({-.116f,0,d-1.342f});station({-7.542f,0,2.756f});
    }else if(t==Computing||t==Grid){
        for(float s:signs){
            for(float x:{3.57f,7.924f})for(int i=0;i<(t==Grid?11:9);i++){
                rack({x*s,0,5.18f+i*1.197f},-s*pi*.5f,t==Grid?1:0);
            }
            for(int i=0;i<3;i++)desk({s*(2.018f+i*3.102f),0,d-2.477f},0,3);
            for(int i=0;i<3;i++){
                vec3 c(s*(1.41f+.21f*i),3.412f,1.46f);
                duct(c,c+Z*(d-3.59f),.076f,Cable,i==1?lastRed:storm,8);
            }
        }
    }else if(t==Gas||t==Water){
        for(float s:signs){
            for(int j=0;j<4;j++){
                vec3 p(6.311f*s,0,5.77f+j*4.162f);
                tank(p,1.446f,4.364f,t==Water?steel:industrial);
                if(t==Gas)for(int k=-2;k<=2;k++){
                    vec3 base=p+vec3(s*3.421f,0,k*.628f);
                    tank(base,.236f,1.835f,k%2==0?aluminium:yellow);
                }
                vec3 at=p+up*4.313f;
                duct(at,at-X*(s*2.502f),.151f,Titanium,t==Gas?yellow:blue);
            }
            duct({s*3.809f,4.319f,1.46f},{s*3.809f,4.319f,d-.222f},.213f,Titanium,t==Water?blue:yellow,14);
            desk({s*3.727f,0,d-2.137f},0,2);
        }
        if(t==Water)station({-2.787f,0,2.912f});
    }else{
        for(float s:signs){
            for(int j=0;j<3;j++){
                vec3 p(s*5.314f,0,6.14f+j*(d-10.f)*.5f);
                if(t==Workshop){
                    casework(p,5.752f,1.038f,1.491f,storm);
                    line(p+up*1.458f-X*1.886f,p+up*1.458f+X*1.886f,.424f,Titanium,steel,18,true);
                    for(int k=-2;k<=2;k++)ring(p+up*1.457f+X*(.701f*k),X,.429f,.027f,Chrome,graphite,19);
                    box(p+vec3(1.942f,1.496f,0),{.741f,.967f,1.136f},Satin,seaGreen);
                }else for(int k=-1;k<=1;k++)for(int i=0;i<2;i++){
                    vec3 q=p+vec3(k*1.764f,.697f+1.384f*i,0);
                    soft(q,{1.689f,1.323f,2.911f},.119f,Titanium,i?(k%2?steel:yellow):industrial,true);
                    for(float y:signs)box(q+X*(y*.481f),{.121f,1.39f,2.99f},Rubber,graphite);
                    for(float side:signs)
                        plate(q+Z*(side*1.459f),X*(side*1.449f),up*1.068f,
                              finish(18,((k+4)*2+i+j)%8),i?aluminium:vec3(1),Z*side);
                    label(q-Z*1.466f,-X*.672f,up*.321f,77,-Z);
                }
                rack(p+X*(s*4.44f),-s*pi*.5f,1);
            }
            casework({3.42f*s,0,d-1.142f},4.611f,1.91f,1.154f,steel);
        }
    }
}
} // namespace isle::lab
