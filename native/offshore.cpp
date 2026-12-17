#include "research.hpp"

namespace isle::lab {
using namespace yard;
namespace {
constexpr vec3 gold(1.031f,.735f,.049f),orange(.985f,.318f,.038f),white(.954f,.966f,.968f),
               shadow(.219f,.245f,.303f),cells(.118f,.208f,.354f);
vec3 radial(float angle,float r,float y){return ray(angle,y,r);}
}
bool seaObstacle(vec2 p,float y,float r){
    for(size_t i=0;i<std::size(buoys);i++)
        if(y<2.29f&&length(p-buoys[i])<(i<3?1.479f:1.713f)+r)return true;
    for(int i=0;i<4;++i){
        vec2 q=rotate2(p-turbines[i],-farmYaw[i]);
        if(length(q)>14+r)continue;
        if(length(q)<r+(i==2?1.517f:1.102f))return true;
        if(i==1||i==3)for(int k=0;k<3;k++){
            vec2 local=rotate2(q,-k*tau/3);
            if(abs(local.x)<2.267f+r&&local.y<0&&local.y>-(i==1?11.2f:7.64f)-r)return true;
            if(length(local+vec2(0,i==1?10.f:6.72f))<1.93f+r)return true;
        }
        if(i==0)for(int k=0;k<4;k++){
            vec2 leg=rotate2({4.098f,0},.239f+k*pi*.5f);
            if(length(q-leg)<.32f+r)return true;
        }
    }
    return false;
}
void Builder::collector(vec3 c,vec3 u,vec3 v){
    vec3 n=safe(cross(u,v));
    if(n.y<0)n=-n;
    out->boxAxes(c,u,v,n*.112f,Titanium,steel);
    plate(c+n*.061f,u*.969f,v*.968f,Solar,cells,n);
    for(float s:signs){
        line(c+n*.064f+u*.5f+v*(s*.5f),c+n*.064f-u*.5f+v*(s*.5f),.028f,Titanium,aluminium,5);
        line(c+n*.064f+v*.5f+u*(s*.5f),c+n*.064f-v*.5f+u*(s*.5f),.028f,Titanium,aluminium,5);
    }
}
void Builder::buoy(int kind){
    bool tower=kind==1;
    float r=tower?1.674f:1.448f;
    auto drum=[&](float y,float z,float a,float b,int mat,vec3 color){
        out->rod({0,y,0},{0,z,0},a,b,mat,color,36,true);
    };
    drum(-1.388f,-.454f,r*.386f,r*.969f,Paint,gold*.832f);
    drum(-.465f,.521f,r,r,Paint,gold);
    drum(.509f,.719f,r,r*.891f,Paint,gold);
    drum(.717f,.777f,r*.896f,r*.851f,Paint,gold);
    drum(-1.457f,-1.378f,r*.443f,r*.443f,Titanium,orange);
    drum(-1.73f,-1.411f,.281f,.277f,Chrome,storm);
    ring(-up*1.827f,X,.152f,.047f,Titanium,graphite,14);
    for(int i=0;i<6;i++){
        float a=tau*i/6;
        vec3 d=forward(a),t=lateral(a);
        ring(d*(r*.759f)+up*.827f,t,.127f,.046f,Paint,orange,13,6);
        ring(d*(r*.798f)-up*.69f,t,.114f,.037f,Titanium,steel,13,6);
        if(tower&&i%2==0){
            vec3 l=forward(a-.128f),v=forward(a+.128f);
            face(l*(r+.013f)-up*.448f,v*(r+.013f)-up*.448f,v*(r+.013f)+up*.521f,
                 l*(r+.013f)+up*.521f,Rubber,shadow,d);
            face(l*(r+.013f)+up*.521f,v*(r+.013f)+up*.521f,v*r*.892f+up*.727f,l*r*.892f+up*.727f,
                 Rubber,shadow,safe(d+up));
        }
        if(!tower){
            vec3 l=forward(a-.124f),v=forward(a+.124f);
            face(l*(r+.018f)-up*.438f,v*(r+.018f)-up*.438f,v*(r+.018f)+up*.514f,
                 l*(r+.018f)+up*.514f,Paint,orange,d);
            face(l*(r+.018f)+up*.51f,v*(r+.018f)+up*.51f,v*r*.86f+up*.754f,l*r*.86f+up*.754f,
                 Paint,orange,safe(d+up));
            vec3 e=d*(r+.025f);
            out->boxAxes(e+up*.199f,t*.357f,up*.079f,d*.013f,Paint,gold);
            if(i%2==0){
                line(d*(r*.558f)-up*1.136f,d*(r*.804f)-up*.922f,.076f,Chrome,graphite,10,true);
                out->boxAxes(d*(r*.738f)+up*.772f,t*.191f,up*.052f,d*.337f,Paint,orange);
            }
            vec3 grips=forward(a+pi/6)*1.151f+up*.789f;
            vec3 u=lateral(a+pi/6);
            for(float sign:signs)line(grips+u*(sign*.171f),grips+up*.083f+u*(sign*.171f),.023f,Paint,gold);
            line(grips+up*.083f-u*.171f,grips+up*.083f+u*.171f,.026f,Paint,gold);
        }
        interior(true);
        for(int k=0;k<6;k++){
            vec3 p=radial(a+.146f*k,r*.821f,.777f);
            line(p,p+up*.023f,.024f,Chrome,chrome,6,true);
        }
        interior(false);
    }
    if(!tower){
        drum(.75f,1.016f,.81f,.751f,Paint,gold);
        drum(1.008f,2.352f,.632f,.478f,Paint,gold);
        drum(2.302f,2.399f,.537f,.529f,Titanium,orange);
        drum(2.391f,3.076f,.517f,.439f,Paint,gold);
        for(int j=0;j<4;j++){
            float a=j*pi*.5f+.415f;
            vec3 d=forward(a),t=lateral(a);
            vec3 p=d*.648f+up*2.376f;
            collector(p,t*.843f,up*1.271f-d*.39f);
            for(float s:signs){
                line(p-up*.489f+t*(.367f*s)+d*.162f,p-up*.584f-d*.294f,.029f,Paint,gold);
            }
            p=d*.579f+up*1.372f;
            out->boxAxes(p,t*.46f,up*.443f,d*.11f,Paint,orange);
            out->boxAxes(p+d*.036f,t*.411f,up*.399f,d*.083f,Paint,gold);
            for(float s:signs)for(float k:signs){
                vec3 q=p+t*(s*.147f)+up*(k*.158f)+d*.078f;
                line(q,q+d*.019f,.021f,Chrome,steel,6,true);
            }
        }
        for(float h:{1.023f,1.102f})ring(up*h,up,.703f,.023f,Paint,orange,27,4);
        drum(3.071f,3.219f,.486f,.491f,Titanium,gold);
        // The receiver pair shares a yoke with independent whip aerials.
        line({-.27f,3.392f,.047f},{.255f,3.392f,.047f},.032f,Paint,gold);
        for(int j=0;j<3;j++){
            vec3 p=radial(j*tau/3,.349f,3.211f);
            line(p,p+up*.238f,.026f,Chrome,aluminium);
            out->rod(p+up*.222f,p+up*.311f,.016f,.079f,Paint,white,10,true);
            line(p+up*.309f,p+up*.323f,.083f,Chrome,graphite,10,true);
        }
        for(float s:signs){
            vec3 p(.221f*s,3.245f,.047f);
            line(p,p+up*.224f,.036f,Titanium,steel);
            sphere(p+up*.293f,{.138f,.127f,.141f},Gel,white,14,8);
            line(p+Z*.183f,p+Z*.183f+up*(s<0?.596f:.83f),.014f,Chrome,steel,6);
        }
        line({0,3.239f,0},{0,3.377f,0},.109f,AmberSignal,orange,12,true);
    }else{
        ring(up*.406f,up,r,.132f,Rubber,graphite,39,8);
        for(float s:signs){
            vec3 p(.573f*s,-.746f,-.612f);
            line(p,vec3(.408f*s,-1.876f,-.48f),.084f,Paint,gold);
            line(vec3(.408f*s,-1.876f,-.48f),vec3(-.408f*s,-1.876f,-.48f),.079f,Paint,gold);
            box({.287f*s,1.157f,.397f},{.377f,.511f,.158f},Paint,gold);
            box({.287f*s,1.157f,.481f},{.319f,.468f,.023f},Paint,orange);
            box({.287f*s,1.157f,.498f},{.29f,.438f,.019f},Paint,gold);
        }
        drum(.775f,1.472f,.453f,.453f,Paint,gold);
        drum(1.47f,5.076f,.139f,.131f,Paint,gold);
        for(int j=0;j<4;j++){
            float a=tau*j/4;
            auto at=[&](int i,float h){return radial(a+i*pi*.5f,.847f-h*.051f,h);};
            auto leg=[&](int i,int k){return at(i,.768f+k*1.055f);};
            line(leg(0,0),leg(0,4),.061f,Paint,gold,9,true);
            for(int k=0;k<4;k++){
                line(leg(0,k),leg(1,k),.039f,Paint,gold);
                line(leg(0,k),leg(1,k+1),.028f,Paint,gold,6);
                line(leg(1,k),leg(0,k+1),.022f,Paint,gold,6);
            }
            vec3 p=radial(a,.847f,.842f);
            line(p,p+up*4.681f,.035f,Paint,gold);
            for(int i=0;i<3;i++){
                vec3 e=p+up*(.24f+i*1.406f);
                line(e,e+forward(a)*.317f,.034f,Paint,gold);
                line(e+forward(a)*.317f,e+forward(a)*.317f+up*1.211f,.03f,Paint,gold);
                line(e+up*1.21f,e+forward(a)*.317f+up*1.211f,.03f,Paint,gold);
            }
        }
        for(float h:{4.995f,5.213f,5.778f,6.139f})ring(up*h,up,h<5.5f?.977f:.444f,.036f,Paint,gold,21,6);
        drum(4.982f,5.063f,.986f,.986f,Paint,gold);
        for(int j=0;j<6;j++)line(radial(tau*j/6,.449f,5.094f),radial(tau*j/6,.449f,6.151f),.023f,Paint,gold);
        drum(5.003f,5.962f,.117f,.112f,Chrome,steel);
        drum(5.68f,5.87f,.188f,.181f,AmberSignal,orange);
        for(int j=0;j<4;j++){
            float a=j*pi*.5f+.381f;
            vec3 c=radial(a,.307f,6.329f);
            collector(c,vec3(-sin(a),0,cos(a))*.392f,up*.337f-radial(a,.273f,0));
        }
        for(int j=0;j<20;j++){
            vec3 p=radial(j*tau/20,.813f,5.037f);
            line(p,p*vec3(1.242f,1,1.242f)+up*.361f,.013f,Chrome,steel,5);
        }
        drum(6.131f,6.683f,.308f,.127f,Titanium,gold);
        drum(6.621f,6.717f,.309f,.151f,Satin,aluminium);
        drum(6.858f,7.112f,.113f,.237f,Satin,graphite);
        for(int j=0;j<5;j++)line(radial(j*tau/5,.188f,7.101f),radial(j*tau/5,.241f,7.298f),.009f,Chrome,aluminium,5);
        drum(6.637f,6.854f,.172f,.218f,SteelFloor,graphite);
        line({.344f,5.04f,0},{.344f,7.081f,0},.016f,Chrome,steel);
    }
}
void Builder::wind(int kind){
    float h=rotorHeight[kind];
    auto tower=[&](float bottom,float top,float w,float tip,int mat,vec3 paint){
        out->rod(up*bottom,up*top,w,tip,mat,paint,28,true);
    };
    if(kind==0){
        // Latticed footing, bolted ring and service platform.
        for(int i=0;i<4;i++){
            float a=i*pi*.5f+.239f;
            auto leg=[&](int j,int k){
                return radial(a+j*pi*.5f,mix(4.79f,2.29f,k*.25f),-4.224f+k*3.819f);
            };
            line(leg(0,0),leg(0,4),.244f,Titanium,steel,12,true);
            line(leg(0,0)-up*19.f,leg(0,0)+up*2.183f,.407f,SteelFloor,storm,12);
            for(int k=0;k<4;k++){
                vec3 p=leg(0,k);
                line(p,leg(1,k),.157f,Paint,white,9);
                line(p,leg(1,k+1),.137f,Satin,aluminium,9);
                line(leg(1,k),leg(0,k+1),.118f,Titanium,steel,8);
            }
            line(leg(0,4),up*9.821f,.193f,Paint,gold);
        }
        tower(10.66f,11.163f,3.169f,3.169f,Paint,gold);
        // Twisted oval mast and tapered ribs at the transition casting.
        auto casing=[&](float u,float a){
            float y=mix(11.14f,h-.256f,u),k=a+u*3.135f;
            float r=mix(1.494f,.824f,u)+.093f*sin(u*pi);
            return yawed({cos(a)*r*1.116f,y,sin(a)*r*.763f},k-a);
        };
        for(int i=0;i<26;i++)for(int j=0;j<28;j++){
            float a=j*tau/28.f,b=(j+1)*tau/28.f,u=i/26.f,v=(i+1)/26.f;
            vec3 n=safe(cross(casing(v,a)-casing(u,a),casing(u,b)-casing(u,a)));
            face(casing(u,a),casing(v,a),casing(v,b),casing(u,b),Gel,
                 j<4||j>24?vec3(.926f,.941f,.953f):white,n);
        }
        for(int j=0;j<4;j++){
            float a=j*pi*.5f+.239f;
            vec3 c=radial(a,2.714f,11.19f);
            vec3 tip=radial(a,1.293f,14.547f);
            vec3 side(-sin(a),0,cos(a));
            strip(c,tip,.376f,.213f,Paint,gold,side);
            line(c+side*.414f,tip,.083f,Paint,gold);
            line(c-side*.414f,tip,.083f,Paint,gold);
            line(c,radial(a,1.023f,11.191f),.132f,Paint,gold);
            vec3 foot=radial(a,4.327f,-1.547f);
            line(foot,foot+up*1.947f,.321f,Chrome,steel,13,true);
            line(foot+up*1.937f,foot+up*2.082f,.438f,Paint,gold,13,true);
        }
        for(int i=0;i<28;i++){
            vec3 q=radial(i*tau/28,1.923f,11.168f);
            line(q,q+up*.093f,.081f,Chrome,steel,6,true);
        }
        ring(up*11.981f,up,3.029f,.048f,Paint,gold,32);
        for(int i=0;i<22;i++){
            vec3 q=radial(i*tau/22,3.036f,11.157f);line(q,q+up*.836f,.052f,Paint,gold,7);
        }
    }else if(kind==2){
        tower(-35,7,1.53f,1.48f,Paint,gold);
        tower(7.f,7.51f,2.354f,2.354f,Paint,gold);
        tower(7.51f,h-.29f,1.483f,.761f,Gel,white);
        for(float y:{7.721f,8.181f,8.636f})ring(up*y,up,2.294f,.04f,Paint,gold,32);
        for(int j=0;j<23;j++){
            vec3 p=radial(j*tau/23,2.294f,7.464f);
            line(p,p+up*1.202f,.034f,Paint,gold);
        }
        for(int j=0;j<23;j++)line({-.308f,.379f*j,1.569f},{.308f,.379f*j,1.569f},.032f,Chrome,steel);
        for(float s:signs)line({.305f*s,0,1.569f},{.305f*s,8.573f,1.569f},.053f,Paint,gold);
        for(int j=0;j<6;j++){
            vec3 f=radial(j*tau/6,1.637f,-.781f);
            line(f,f+up*3.441f,.073f,Chrome,graphite);
            line(f+up*1.173f,f+up*2.939f,.112f,Paint,white);
        }
        // Continuous blade-like fairing wrapped around the tapered tower.
        auto helix=[&](float u,float flange,float height){
            float radius=1.456f-.534f*u+flange*(.286f+.378f*sin(pi*u));
            return radial(tau*1.172f*u+.261f,radius,10.67f+33.104f*u+height);
        };
        for(int j=0;j<88;j++){
            float u=j/88.f,v=(j+1)/88.f;
            face(helix(u,0,0),helix(u,1,0),helix(v,1,0),helix(v,0,0),Grate,steel);
            face(helix(u,1,0),helix(u,1,.673f),helix(v,1,.673f),helix(v,1,0),Satin,aluminium);
            line(helix(u,1,.791f),helix(v,1,.791f),.034f,Chrome,steel,6);
            line(helix(u,1,.127f),helix(v,1,.127f),.053f,Gel,white,6);
            if(j%2==0)line(helix(u,1,0),helix(u,1,.818f),.019f,Chrome,steel,5);
            if(j%5==0)line(helix(u,1,0),helix(u,0,-.53f),.032f,Chrome,steel,5);
        }
    }else{
        bool hybrid=kind==1;
        float extent=hybrid?10.f:6.72f;
        for(int j=0;j<3;j++){
            float a=j*tau/3;
            vec3 v=forward(a),t=lateral(a),p=v*extent;
            line(p-up*1.988f,p+up*1.291f,1.896f,Carbon,shadow,18,true);
            line(p-up*.095f,p+up*1.21f,1.921f,Paint,white,18,true);
            ring(p+up*.891f,up,1.93f,.036f,Paint,gold,21,6);
            for(int k=0;k<9;k++){
                vec3 q=radial(k*tau/9,1.896f,.076f);
                line(p+q,p+q+up*1.154f,.037f,Chrome,steel,6);
            }
            auto fair=[&](float f,float x,float offset){
                float y=hybrid?1.586f+1.174f*(1-f*f):1.966f+.217f*(1-f);
                return v*(extent*f)+t*x+up*(y+offset);
            };
            for(int k=0;k<3;k++){
                float u=.377f*k,w=u+.377f;
                vec3 a=fair(u,0,0),b=fair(w,0,0);
                strip(a,b,.718f,4.387f,Satin,aluminium);
                strip(a+up*.421f,b+up*.421f,.116f,.846f,Grate,graphite);
                for(float s:signs){
                    vec3 c=fair(u,1.422f*s,.681f),d=fair(w,1.422f*s,.681f);
                    collector((c+d)*.5f,(d-c)*.997f,t*(1.979f*s)-up*.741f);
                    line(fair(u,s*.404f,.958f),fair(w,s*.404f,.958f),.031f,Paint,gold,7);
                    line(fair(u,s*.404f,1.283f),fair(w,s*.404f,1.283f),.034f,Paint,gold,7);
                    for(int i=0;i<4;i++){
                        float l=mix(u,w,(i+.04f)*.25f);
                        line(fair(l,s*.404f,.46f),fair(l,s*.404f,1.31f),.022f,Paint,gold,6);
                    }
                    line(fair(u,s*2.198f,.268f),fair(w,s*2.198f,.268f),.048f,Paint,gold,7);
                }
            }
            for(float s:signs){
                // Swept root gussets merge each pontoon into the mast.
                auto at=[&](float f){
                    return t*(s*.176f)+v*(.671f+f*f*(extent-.738f))+up*(hybrid?2.526f+8.34f*(1-f)*(1-f)+.91f*(1-f*f*f):
                         2.681f+1.816f*(1-f)*(1-f));
                };
                for(int i=0;i<12;i++)
                    strip(at(i/12.f),at((i+1)/12.f),.594f,.283f,Gel,white,t);
                line(p+t*(s*1.846f)+up*1.749f,p+t*(s*1.846f)+up*2.841f,.042f,Paint,gold);
            }
            vec3 edge=p+v*.982f+up*(hybrid?1.743f:2.387f);
            out->boxAxes(edge,v*.663f,t*4.171f,up*.396f,Paint,hybrid?gold:steel);
            for(float k:{.039f,.576f,.941f})line(edge-t*2.035f+up*k,edge+t*2.035f+up*k,.034f,Paint,gold,6);
            for(float k:signs){
                vec3 post=edge+t*(2.018f*k);
                line(post,post+up*.952f,.028f,Paint,gold,6);
                line(post+up*.844f,post+up*1.049f,.069f,AmberSignal,orange,10,true);
                vec3 side=post-t*(.297f*k)+v*.372f;
                out->boxAxes(side,t*.32f,up*.277f,v*.262f,Carbon,graphite);
                line(side,side+v*.189f,.106f,Cool,ice,10,true);
            }
            line(p+v*.172f-up*2.072f,p+v*.189f-up*1.212f,.504f,Titanium,storm,10,true);
        }
        tower(-2.2f,3.1f,1.616f,1.276f,Titanium,aluminium);
        tower(3.072f,hybrid?h:29.241f,1.218f,hybrid?.541f:.47f,Gel,white);
        if(!hybrid){
            for(float y:{3.711f,5.824f,28.567f}){
                tower(y-.344f,y+.339f,1.302f,1.35f,Carbon,shadow);
                ring(up*y,up,1.371f,.069f,Paint,gold,24);
            }
            return;
        }
    }
    float k=kind==2?1.316f:kind==0?1.116f:.76f;
    soft({0,h,-1.041f*k},vec3(2.196f,2.409f,5.552f)*k,.81f*k,Gel,white,false,3);
    soft({0,h+.052f,-3.658f*k},vec3(1.693f,1.961f,.682f)*k,.29f*k,Satin,aluminium);
    box({0,h,-4.01f*k},{1.286f*k,1.304f*k,.17f},Slats,shadow);
    for(float s:signs){
        box({1.111f*s*k,h,-2.386f*k},vec3(.057f,.798f,1.361f)*k,Slats,graphite);
        line({s*.476f*k,h+.978f*k,-2.841f*k},{s*.476f*k,h+1.91f*k,-2.834f*k},.024f,Chrome,steel);
    }
    line({0,h,1.431f*k},{0,h,2.315f*k},.672f*k,Titanium,steel,17,true);
    sphere({0,h+1.276f*k,-1.107f*k},{.11f,.122f,.11f},AmberSignal,lastRed,11,7);
}
void Builder::blades(int kind){
    if(kind==3){
        for(int i=0;i<3;i++){
            float a=i*tau/3;
            auto point=[&](float u,float w,float side){
                float k=a+pi*(u-.5f)*.953f;
                float r=4.628f+.81f*sin(pi*u)+.196f*side*sqrt(max(.004f,1.f-w*w));
                r+=.157f*(1.f-w*w);
                return radial(k+w*(.258f-.087f*abs(2*u-1.f)),r,(u-.5f)*22.f);
            };
            // Hollow airfoil, white outer skin and a blue-grey underside.
            // Follow the leading edge with the curved, split yellow livery.
            for(int j=0;j<60;j++){
                float u=j/60.f,v=(j+1)/60.f;
                for(float s:signs){
                    for(int k=0;k<10;k++){
                        float x=k*.2f-1.f,y=x+.2f;
                        float course=abs(u-.5f);
                        bool trim=k==0||(k==1&&course<.42f&&course>.333f);
                        vec3 c=s<0?mix(shadow,aluminium,.393f):course<.198f?aluminium:white;
                        if(trim)c=course<.146f?seaGreen:gold;
                        if(k==9)c=shadow;
                        face(point(u,x,s),point(v,x,s),point(v,y,s),point(u,y,s),Gel,c);
                    }
                    if(j%3==1){
                        vec3 l=point(u,-.477f,s),r=point(u,.651f,s),o=point(u,0,s);
                        line(l,o,.027f,Satin,shadow,5);line(o,r,.027f,Satin,shadow,5);
                    }
                }
            }
            for(float d:signs){
                float top=d>0?1.f:0.f;
                vec3 tip=point(top,0,0),hub=up*(d*11.f),o=tip-hub;
                vec3 side=safe(cross(up,o));
                vec3 near=hub+o*.146f;
                for(float w:signs){
                    strip(near+side*(.431f*w),tip+side*(.756f*w),.417f,.339f,Gel,white);
                    strip(near-up*(d*.717f)+side*(.283f*w),tip+side*(.654f*w),.21f,.245f,Satin,aluminium);
                }
                strip(tip-side*.799f,tip+side*.799f,.418f,.697f,Chrome,steel);
                line(tip,tip-up*(.344f*d),.316f,Chrome,aluminium,12,true);
                line(up*(d*1.221f),point(.5f+d*.061f,0,-1.f),.089f,Titanium,aluminium,10);
            }
        }
        return;
    }
    float r=rotorRadius[kind],k=kind==2?1.316f:kind==0?1.116f:.76f;
    sphere({0,0,.421f*k},vec3(1.101f,1.101f,1.726f)*k,Gel,white,27,16);
    ring(-Z*.303f*k,Z,.982f*k,.085f*k,Chrome,aluminium,26);
    for(int j=0;j<3;j++){
        float a=j*tau/3+.019f;
        vec3 n(sin(a),cos(a),0),s(cos(a),-sin(a),0);
        // Airfoil with chord taper, twisted pitch and a swept tip. On the
        // first model the trailing edge has visible sawtooth serrations.
        auto skin=[&](float f,int i){
            float theta=2*pi*i/12;
            float chord=r*(.071f+.039f*sin(pi*pow(f,.611f))-.058f*f);
            if(kind==0)chord*=1.246f+.119f*sin(10.61f*f)+.093f*cos(27.33f*f);
            float vert=cos(theta);
            float thick=r*(.022f-.019f*f);
            float twist=.49f-.434f*f;
            float lateral=chord*.5f*vert;
            if(kind==0)lateral+=.017f*r*sin(tau*f*1.216f);
            vec3 c=n*r*(.036f+.964f*f)+s*r*((kind==0?.096f:.039f)*f*f-.011f)+Z*(r*.019f*f*f);
            return c+s*(lateral*cos(twist)+.011f*r*sin(pi*f))+
                Z*(lateral*sin(twist)+thick*sin(theta)+.034f*chord*vert);
        };
        for(int i=0;i<36;i++){
            float u=i/36.f,v=(i+1)/36.f;
            for(int q=0;q<12;q++){
                vec3 p=skin(u,q),a1=skin(u,q+1),b=skin(v,q+1),c=skin(v,q);
                bool band=i>32||(kind==0&&(q==1||q==10)&&((i>3&&i<=14)||(i>24)));
                bool dark=kind==0?(q==1||q==2||q==9||q==10||((q==3||q==8)&&i>7&&i<23)):
                    kind==2&&(q==1||q==10)&&i>9&&i<29;
                face(p,a1,b,c,band?int(Paint):int(Gel),band?gold:dark?shadow:white);
            }
            if(kind==0&&i>=17){
                auto p=skin(u,6),q=skin(v,6),tip=p-s*(.034f*r)+n*(.006f*r);
                vec3 q1=tip+s*.016f+n*(.007f*r);
                face(p,q,q1,tip,Gel,i%3?white:aluminium,Z);
            }
        }
        line(n*.681f*k,n*(r*.101f),.332f*k,Chrome,aluminium,12);
        line(n*.742f*k,n*1.093f*k,.467f*k,Gel,alabaster,14,true);
        ring(n*(1.053f*k),n,.457f*k,.038f*k,Chrome,steel,17,6);
        for(int b=0;b<8;b++){
            vec3 q=n*(1.112f*k)+(s*sin(b*tau/8)+Z*cos(b*tau/8))*.438f*k;
            line(q-n*.063f,q+n*.078f,.038f*k,Satin,graphite,6,true);
        }
    }
}
} // namespace isle::lab
namespace isle {
void Research::offshore(){
    using namespace lab;
    for(int j=0;j<2;j++){
        int id=make("buoy"+std::to_string(j),10,[j](Builder& b){b.buoy(j);},Scene::Float,38);
        for(int k=0;k<3;k++)place(id,lift(buoys[3*j+k]),k*1.738f,vec3(1),float(j*3+k+1));
    }
    for(int j=0;j<4;j++){
        int frame=make("base"+std::to_string(j),10,[j](Builder& b){b.wind(j);},Scene::Offshore,98);
        int head=make("rotor"+std::to_string(j),10,[j](Builder& b){b.blades(j);},
                      j==3?Scene::Helix:Scene::Rotor,98);
        float k=j==2?1.316f:j==0?1.116f:j==1?.76f:0;
        vec3 origin=lift(turbines[j]);
        vec3 boss=origin+yawed({0,rotorHeight[j],2.314f*k},farmYaw[j]);
        place(frame,origin,farmYaw[j],vec3(1),float(j+1));
        place(head,boss,farmYaw[j],vec3(1),float(j+1));
    }
}
} // namespace isle
