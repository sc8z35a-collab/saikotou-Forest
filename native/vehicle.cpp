#include "coachwork.hpp"

namespace isle {
namespace {
using namespace coach;
struct Shop {
    Automobile m;
    Batch& b=m.coach;
    bool sedan,low;
    CarSpec spec;
    vec3 paint;
    float nose,tail,floor,glassFront,roofFront,roofRear,glassRear,roofY,roofW;
    Shop(int id,bool distant):sedan(id==1),low(distant),spec(cars[id]),
        paint(sedan?vec3(.821f,.68f,.859f):vec3(.532f,.723f,.859f)),
        nose(sedan?-1.968f:-2.026f),tail(sedan?2.061f:2.062f),floor(sedan?.104f:.206f),
        glassFront(sedan?-.856f:-.721f),roofFront(sedan?-.283f:-.087f),
        roofRear(sedan?.975f:.856f),glassRear(sedan?1.554f:1.75f),
        roofY(sedan?1.281f:1.269f),roofW(sedan?.679f:.642f){}
    int steps(int n)const{return low?max(2,n/3):n;}
    float shoulder(float z)const{
        if(sedan)return profile(z,{{nose,.729},{-1.85,.754},{-1.55,.79},{-1.15,.814},
            {-.81,.836},{.26,.865},{1.33,.881},{1.91,.887},{tail,.862}});
        return profile(z,{{nose,.641},{-1.91,.711},{-1.68,.759},{-1.36,.794},{-.72,.862},
            {-.33,.885},{.78,.903},{1.57,.913},{1.98,.906},{tail,.882}});
    }
    float dzAxle(float z)const{return min(abs(z-spec.front),abs(z-spec.rear));}
    float width(float y,float z)const{
        float top=shoulder(z);
        float d=dzAxle(z);
        if(sedan){
            float t=profile(y,{{.10,.877},{.124,.889},{.152,.885},{.173,.849},{.212,.844},
                {.225,.849},{.436,.873},{.454,.869},{.465,.864},{.655,.871},{.724,.868},{.89,.828}});
            float flare=1-ramp(.366f,.61f+.18f*(.5f-y),d);
            float side=t+flare*(.099f+.024f*ramp(.22f,.61f,y))*(1-ramp(top-.148f,top+.008f,y));
            float bump=max(ramp(1.63f,1.80f,z),ramp(-1.71f,-1.83f,z));
            side+=bump*profile(y,{{.096,.051},{.21,.049},{.39,.067},{.428,.064},{.445,.023},{.476,.006},{.52,0}});
            side-=.067f*ramp(1.74f,2.111f,abs(z))*ramp(.415f,.602f,y);
            return side;
        }
        float t=profile(y,{{.19,.832},{.212,.844},{.25,.851},{.32,.869},{.408,.882},
            {.535,.878},{.573,.889},{.622,.891},{.683,.89},{.771,.877},{.924,.826}});
        return t-.056f*ramp(1.67f,2.116f,abs(z))+.025f*(1-ramp(.38f,.52f,d))*(1-ramp(top-.09f,top,y));
    }
    vec3 side(float sign,float y,float z,float offset=0)const{
        return {sign*(width(y,z)+offset),y,z};
    }
    float end(float sign,float x,float y)const{
        bool front=sign<0;
        float edge=front?nose:tail;
        float norm=clamp(abs(x)/width(y,edge),0.f,1.f);
        float d=1.f-.25f*norm*norm-.75f*pow(norm,6.f);
        float reach=0;
        if(sedan){
            reach=front?profile(y,{{.09,.196},{.117,.204},{.172,.167},{.273,.198},{.382,.235},
                       {.418,.228},{.452,.206},{.474,.139},{.509,.127},{.68,.112},{.737,.08}}):
                   profile(y,{{.10,.138},{.20,.115},{.359,.172},{.43,.182},{.472,.153},
                       {.513,.086},{.72,.072},{.82,.061},{.87,.037}});
        }else{
            reach=front?profile(y,{{.196,.167},{.231,.174},{.337,.157},{.422,.192},{.513,.196},
                        {.549,.183},{.571,.146},{.621,.14},{.651,.127}}):
                  profile(y,{{.178,.096},{.284,.147},{.442,.171},{.569,.17},{.603,.121},
                        {.66,.105},{.806,.069},{.89,.034}});
        }
        return edge+sign*(d*reach);
    }
    // Pinched nose, rocker moulding, rolled fenders and real circular wheel openings.
    void panels(){
        vector<float> ys=sedan?vector<float>{floor,.12,.151,.176,.212,.226,.359,.383,.418,.436,.453,.466,.476,.508,.577,.652,.724,.777,.81,.89}:
                  vector<float>{floor,.231,.253,.315,.387,.422,.488,.515,.544,.57,.579,.62,.638,.676,.735,.79,.855,.93};
        if(low)ys=sedan?vector<float>{floor,.18,.38,.436,.48,.65,.725,.89}:vector<float>{floor,.27,.422,.53,.58,.63,.735,.93};
        vector<float> zs;
        for(int i=0;i<=steps(52);++i)zs.push_back(mix(nose,tail,float(i)/steps(52)));
        float arc=sedan?.373f:.391f;
        for(float z:{spec.front,spec.rear}){
            for(float dir:signs){
                zs.push_back(z+dir*(arc+.015f));
                zs.push_back(z+dir*(arc+.006f));
                zs.push_back(z+dir*(arc+.10f));
            }
            for(int i=0;i<=steps(34);++i)zs.push_back(z+arc*cos(pi*i/steps(34)));
        }
        std::sort(zs.begin(),zs.end());
        auto lower=[&](float z){
            float dz=dzAxle(z);
            if(dz>arc+.015f)return floor;
            return mix(spec.radius+sqrt(max(0.f,arc*arc-dz*dz)),floor,sat((dz-arc)/.015f));
        };
        for(float sign:signs){
            for(size_t j=1;j<ys.size();++j){
                float y0=ys[j-1],y1=ys[j];
                for(size_t i=1;i<zs.size();++i){
                    float z0=zs[i-1],z1=zs[i];
                    if(z1-z0<.000001f)continue;
                    auto point=[&](float y,float z){return side(sign,clamp(y,lower(z),shoulder(z)),z);};
                    vec3 a=point(y0,z0),c=point(y1,z1),e=point(y1,z0),f=point(y0,z1);
                    if(abs(a.y-e.y)+abs(f.y-c.y)<.00001f)continue;
                    auto add=[&](vec3 p){
                        float dxdy=(width(p.y+.004f,p.z)-width(p.y-.004f,p.z))/.008f;
                        float dxdz=(width(p.y,p.z+.016f)-width(p.y,p.z-.016f))/.032f;
                        vec3 n=safe(vec3(sign,-dxdy,-dxdz));
                        return b.put(p,n,vec2(p.z,p.y),Lacquer,paint*mix(.80f,1.f,ramp(floor,.48f,p.y)));
                    };
                    uint32_t k=add(a);add(e);add(c);add(f);b.face(k,k+1,k+2,k+3);
                }
            }
            for(float axle:{spec.front,spec.rear}){
                auto wheelArch=[&](float t,float extra,float inward){
                    float a=t*pi;
                    return side(sign,spec.radius+(arc+extra)*sin(a),axle+(arc+extra)*cos(a),inward);
                };
                surface(b,steps(34),2,Lacquer,paint*.91f,vec3(sign,0,0),[&](float t,float v){
                    return wheelArch(t,v*.022f,.004f+.005f*sin(v*pi));
                });
                surface(b,steps(34),1,Trim,coal,up,[&](float t,float v){
                    return wheelArch(t,0,.003f-v*.298f);
                });
                for(float s:signs){
                    float z=axle+s*arc;
                    vec3 p=side(sign,spec.radius,z),q=side(sign,floor,z+s*.015f);
                    b.quad(p,q,q-across*(sign*.305f),p-across*(sign*.305f),Trim,coal);
                }
            }
        }
        for(float sign:signs){
            float z=sign<0?nose:tail;
            for(size_t i=1;i<ys.size();++i){
                float y0=ys[i-1],y1=min(shoulder(z),ys[i]);
                if(y1<=y0)continue;
                surface(b,steps(32),1,Lacquer,paint,aft*sign,[&](float t,float v){
                    float y=mix(y0,y1,v),x=(t*2-1)*width(y,z);
                    return vec3(x,y,end(sign,x,y));
                });
            }
        }
        // The underside also has a dedicated photograph from each car.
        surface(b,2,2,Print,vec3(.51f),-up,[&](float u,float v){
            return vec3((v-.5f)*1.33f,floor+.012f,mix(nose,tail,u));
        },sedan?16:15);
        b.box({0,floor+.082f,0},{1.344f,.149f,4.009f},Trim,coal);
        for(float z:{spec.front,spec.rear})b.box({0,.473f,z},{1.338f,.326f,.731f},Trim,coal);
    }
    vec3 bonnet(float x,float z)const{
        float y=shoulder(z);
        float s=abs(x);
        float arch=1-ramp(.88f,1.f,s);
        float rise=.026f*(1-x*x)+.039f*arch;
        rise+=.011f*exp(-square((s-(sedan?.57f:.48f))/.048f));
        float zz=z;
        if(z<nose+.26f)zz+=ramp(nose+.26f,nose,z)*(end(-1,x*width(y,nose),shoulder(nose))-nose);
        if(z>tail-.24f)zz+=ramp(tail-.24f,tail,z)*(end(1,x*width(y,tail),shoulder(tail))-tail);
        float factor=ramp(nose-.001f,nose+.195f,z)*ramp(tail+.001f,tail-.132f,z);
        return {x*width(y,z),y+rise*factor,zz};
    }
    void deck(){
        for(int f=0;f<2;f++){
            float first=f?glassRear-.19f:nose,last=f?tail:glassFront+.19f;
            surface(b,steps(48),steps(32),Lacquer,paint,up,[&](float u,float v){
                return bonnet(2*u-1,mix(first,last,v));
            });
            if(!low)for(float s:signs){
                line(b,[&](float t){return bonnet(s*mix(.846f,.89f,t),mix(first,last,t))+up*.002f;},29,.0039f,PaintLine);
            }
        }
    }
    float endGlass(float sign,float v)const{
        return sign<0?mix(glassFront,roofFront,v):mix(glassRear,roofRear,v);
    }
    vec3 cabinSide(float s,float z,float v)const{
        float x=mix(width(shoulder(z),z)*.938f,roofW,v)+.016f*sin(v*pi);
        return {s*x,mix(shoulder(z)+.029f,roofY,v),z};
    }
    vec3 wind(float sign,float t,float v)const{
        float z=endGlass(sign,v);
        vec3 q=cabinSide(1.f,z,v);
        float round=1.f-t*t;
        return {t*q.x,q.y+(.026f+.011f*v)*round,z+sign*round*(.079f-.034f*v)};
    }
    // The glass has true depth separation from the seats, pillars and dashboard.
    void cabin(){
        for(float sign:signs){
            float f=glassFront,r=glassRear;
            surface(b,steps(36),3,Lacquer,paint,sign*across+up,[&](float t,float v){
                float z=mix(f,r,t);
                vec3 q=cabinSide(sign,z,0);
                return mix(side(sign,shoulder(z),z),q,v)+up*.008f*sin(v*pi);
            });
            // Dimensioned belt line and pillars. The fastback has a raked quarterlight.
            auto partition=[&](int i,float v){
                float a=endGlass(-1,v),d=endGlass(1,v);
                float post=sedan?.241f:.727f-.224f*v;
                float bow=.048f*ramp(.72f,1.f,v);
                switch(i){
                case 0:return a;
                case 1:return a+.054f+bow;
                case 2:return a+.072f+bow;
                case 3:return post-.068f-.54f*bow;
                case 4:return post-.047f-.54f*bow;
                case 5:return post+(sedan?.033f:.162f)+.38f*bow;
                case 6:return post+(sedan?.05f:.188f)+.38f*bow;
                case 7:return d-(sedan?.335f:.104f)-bow;
                case 8:return d-(sedan?.315f:.082f)-bow;
                default:return d;
                }
            };
            float levels[]={0,.048f,.089f,.888f,.927f,1};
            for(int j=0;j<5;++j){
                for(int i=0;i<9;++i){
                    bool pane=i==2||i==6;
                    bool glass=pane&&j==2;
                    bool seal=(pane&&(j==1||j==3))||((i==1||i==3||i==5||i==7)&&j>=1&&j<=3);
                    vec3 tone=glass?vec3(.18f,.229f,.253f):seal?coal:paint;
                    surface(glass?m.windows:b,pane?steps(9):2,j==2?steps(8):2,glass?SideGlass:seal?Trim:Lacquer,
                           tone,across*sign,[&](float t,float a){
                        float v=mix(levels[j],levels[j+1],a);
                        float z=mix(partition(i,v),partition(i+1,v),t);
                        return cabinSide(sign,z,v);
                    });
                }
            }
            if(sedan){
                line(b,[&](float t){return cabinSide(sign,.819f+.01f*t,mix(.08f,.908f,t));},8,.011f);
                for(int i=0;i<3;++i){
                    float v=.085f+.039f*i;
                    vec3 p=cabinSide(sign,partition(8,v)+.043f,v)+across*(sign*.004f);
                    b.beam(p,p+aft*.199f,.008f,.014f,Trim,rubber);
                }
            }
            surface(m.windows,steps(22),steps(10),Glass,vec3(.16,.207,.208),aft*sign+up,[&](float t,float v){
                return wind(sign,t*2-1,v);
            });
            // The rounded rubber seals wrap around the curved windscreen.
            for(float v:{0.f,1.f}){
                line(b,[&](float t){return wind(sign,t*2-1,v);},steps(26),v>.5f?.019f:.021f,Trim);
            }
            for(float s:signs){
                line(b,[&](float t){return wind(sign,s,t);},steps(7),.022f,Trim);
                line(b,[&](float t){return wind(sign,s,t)+across*(s*.014f);},steps(7),.018f,Lacquer,paint);
            }
            if(!low&&sign<0)for(float k:{-.51f,.29f}){
                auto q=wind(-1,k+.082f,.085f)-aft*.009f;
                b.rod(wind(-1,k-.139f,.041f),q,.006f,.006f,Trim,coal);
                line(b,[&](float t){return wind(-1,k+.61f*(t-.41f),.09f+.029f*t)-aft*.009f;},8,.008f);
            }
        }
        surface(b,steps(28),steps(17),Lacquer,paint,up,[&](float u,float v){
            float t=u*2-1;
            vec3 p=mix(wind(-1,t,1),wind(1,t,1),v);
            p.y+=sin(pi*v)*(.019f+.009f*(1-pow(abs(t),8.f)));
            p.x+=t*.009f*sin(pi*v);
            return p;
        });
        for(float s:signs){
            b.beam({s*(roofW-.013f),roofY+.003f,roofFront},{s*(roofW-.013f),roofY+.003f,roofRear},
                   .019f,.023f,PaintLine,paint*.57f);
        }
    }
    void appointments(){
        // Door faces and window sills enclose the cabin below the belt line.
        for(float s:signs){
            b.box({s*.757f,.672f,.316f},{.116f,.395f,2.332f},Leather,rubber);
            b.box({s*.731f,.837f,.279f},{.127f,.072f,2.038f},Leather,coal);
        }
        b.box({0,.741f,1.197f},{1.544f,.199f,.878f},Leather,vec3(.116f,.122f,.124f));
        b.box({0,.798f,glassFront+.122f},{1.53f,.194f,.422f},Leather,vec3(.15,.155,.163));
        if(low)return;
        for(float s:signs){
            auto stool=[&](float z,float y,bool rear){
                vec3 foot(s*.372f,y,z);
                vec3 dark(.125f,.138f,.158f);
                b.ellipsoid(foot,{.277,.077,.318},Leather,dark,14,7);
                b.ellipsoid(foot+vec3(0,.269,.235),{.246,.369,.091},Leather,dark,15,9,0,.211f);
                for(float e:signs){
                    b.ellipsoid(foot+vec3(.194f*e,.257,.189),{.058,.292,.062},Leather,rubber,11,6,0,.217f);
                    b.rod(foot+vec3(e*.076,.539,.281),foot+vec3(e*.076,.685,.299),.010,.009,Bright,chrome,7);
                    b.ellipsoid(foot+vec3(.195f*e,.055f,-.018f),{.058,.06,.274},Leather,dark,10,6);
                }
                b.ellipsoid(foot+vec3(0,rear?.645f:.683f,.295),{.172,.132,.074},Leather,dark,16,9,0,.126);
                for(int i=-3;i<=3;i++)
                    b.rod(foot+vec3(i*.038,.117,.113),foot+vec3(i*.038,.471,.191),.003,.003,Leather,coal,5);
            };
            stool(-.074f,.396f,false);
            if(sedan)stool(.687f,.397f,true);
            vec3 mirror=cabinSide(s,glassFront+.246f,.16f);
            vec3 center=mirror+vec3(s*.194,.019,-.035);
            b.beam(mirror-across*(.024f*s),center,.049f,.058f,Trim,rubber);
            b.ellipsoid(center,{.131,.072,.061},Lacquer,paint,18,11,s*.137f);
            auto plate=[&](float offset){return center+vec3(0,.001f,offset);};
            vec3 right=normalize(vec3(1,0,-s*.17f));
            badge(b,plate(.066f),right,up,{.219,.123},.042,Trim,coal);
            badge(b,plate(.072f),right,up,{.203,.107},.035,Mirror,chrome);
        }
        float z=glassFront+.306f;
        vec3 wheel(-.366f,.768f,z+.068f);
        vec3 dark(.186f,.193f,.205f);
        b.box({0,.694f,z-.132f},{1.371f,.344f,.239f},Weft,dark);
        surface(b,32,8,Weft,dark,up,[&](float u,float v){
            float x=u*2-1;
            return vec3(x*.72f,.892f-.037f*v*v+.015f*(1-x*x),mix(glassFront-.034f,z,v));
        });
        b.ellipsoid({-.365f,.856f,z-.103f},{.242f,.093f,.116f},Leather,dark,28,14);
        auto edge=[&](float t){
            return vec3(-.366f+.221f*cos(t*pi),.797f+.137f*pow(max(0.f,sin(t*pi)),.63f),z+.004f);
        };
        line(b,edge,29,.014f,Leather,rubber);
        badge(b,{-.369f,.822f,z+.012f},across,up,{.401f,.164f},.068f,Trim,coal);
        badge(b,{-.369f,.822f,z+.018f},across,up,{.355f,.117f},.043f,Gauge,vec3(1.18f),7);
        if(!sedan){
            for(int j=-1;j<=1;j++){
                float x=-.369f+.119f*j;
                vec3 c(x,.819f,z+.023f);
                b.rod(c,c+aft*.004f,.057f,.055f,Trim,rubber,29,true);
                for(int k=0;k<=24;k++){
                    float a=mix(-.687f,3.839f,k/24.f);
                    vec3 dir=across*cos(a)+up*sin(a);
                    b.rod(c+aft*.005f+dir*.042f,c+aft*.005f+dir*.05f,.00092f,.00077f,
                        k%4==0?Lumen:Alloy,k%4==0?vec3(.512f,.793f,.646f):chrome,4);
                }
                b.rod(c+aft*.009f,c+aft*.008f+vec3(.043f*cos(2.456f+j),.043f*sin(2.456f+j),0),
                      .0025f,.0011f,RedLumen,vec3(.952f,.356f,.064f),5);
            }
        }
        vec3 console(0,.684f,z+.047f);
        badge(b,console-aft*.018f,across,up,{.259f,.224f},.01f,Trim,rubber);
        badge(b,console,across,up,{.218,.202},.011,Print,vec3(1.09f),8);
        for(float x:{-.63f,.018f,.612f}){
            vec3 p(x,.837f,z+.031f);
            badge(b,p,across,up,{.157f,.082f},.018f,Trim,coal);
            badge(b,p+aft*.005f,across,up,{.142,.069},.011,Print,vec3(1.38f),9);
        }
        for(float s:signs){
            b.box({s*.704f,.675f,.138f},{.053f,.371f,1.191f},Weft,dark);
            b.box({s*.648f,.567f,.076f},{.093f,.068f,.406f},Leather,rubber);
            b.box({s*.666f,.762f,.105f},{.009f,.021f,1.22f},Alloy,sedan?vec3(.454f,.285f,.186f):chrome);
            b.box({s*.657f,.716f,-.167f},{.025f,.045f,.163f},Trim,coal);
            b.box({s*.637f,.718f,-.145f},{.015f,.02f,.093f},Alloy,chrome);
        }
        b.box({.399f,.755f,z+.013f},{.438f,.018f,.014f},Alloy,sedan?vec3(.454f,.285f,.186f):chrome);
        badge(b,{.405f,.677f,z+.012f},across,up,{.449f,.141f},.019f,Leather,rubber);
        badge(b,{.405f,.713f,z+.025f},across,up,{.101f,.017f},.007f,Alloy,chrome);
        vec3 normal=safe(vec3(0,.389,1));
        vec3 vertical=cross(normal,across);
        auto rim=[&](float t){return wheel+.164f*(across*cos(t*tau)+vertical*sin(t*tau));};
        m.pivot=wheel;
        line(m.helm,rim,52,.018f,Leather,dark,10);
        line(m.helm,[&](float t){return mix(wheel,rim(t),.928f)+normal*.012f;},49,.0017f,Leather,vec3(.347f,.329f,.319f));
        for(float t:{.015f,.485f,.75f})m.helm.beam(wheel,rim(t),.042f,.019f,Trim,rubber);
        m.helm.boxAxes(wheel,across*.162f,vertical*.095f,normal*.042f,Leather,dark);
        badge(m.helm,wheel+normal*.022f,across,vertical,{.169f,.102f},.031f,Leather,dark);
        for(float s:signs){
            b.rod(wheel+vec3(s*.052f,0,-.071f),wheel+vec3(s*.211f,.013f,-.059f),.009f,.016f,Trim,rubber,9,true);
            m.helm.beam(wheel+across*(s*.048f)-vertical*.021f,rim(s>0?.951f:.55f),.036f,.021f,Leather,dark);
        }
        if(!sedan)badge(m.helm,wheel+normal*.026f,across,vertical,{.086f,.026f},.007f,Print,chrome,12);
        if(sedan)badge(m.helm,wheel+normal*.026f,across,vertical,{.056,.056},.028,Print,chrome,11);
        b.box({0,.486,.053},{.227,.172,.733},Leather,rubber);
        b.rod({0,.55,-.208},{0,.679,-.2},.023,.01,Alloy,chrome,9);
        b.ellipsoid({0,.68,-.2},{.028,.037,.03},Leather,coal);
        vec3 stalk=wind(-1,0,.897f)+aft*.025f;
        b.rod(stalk,stalk+aft*.117f-up*.026f,.013,.013,Trim,rubber);
        b.box(stalk+aft*.115f-up*.026f,{.236f,.072f,.026f},Trim,coal);
        badge(b,stalk+aft*.129f-up*.026f,across,up,{.227,.06},.012,Mirror,chrome);
        // A seated figure at the wheel. Only submitted while this car is occupied.
        Batch& d=m.driver;
        vec3 body(-.373,.74,-.035),skin(.61,.403,.299),shirt(.41,.403,.306),hair(.148,.107,.084);
        d.ellipsoid(body,{.201,.267,.137},Leather,shirt,17,10);
        d.rod(body+up*.14f,body+up*.26f,.075,.065,Trim,skin);
        d.ellipsoid(body+up*.316f,{.084,.122,.104},Trim,skin,20,14);
        d.ellipsoid(body+vec3(0,.355,.027),{.101,.105,.104},Leather,hair,18,12);
        d.ellipsoid(body+vec3(0,.256,.094),{.058,.171,.064},Leather,hair,11,7,0,-.31);
        for(float s:signs){
            vec3 shoulder=body+vec3(.17*s,.097,-.015),elbow=body+vec3(.23*s,-.083,-.19);
            vec3 hand=rim(s<0?.424f:.071f);
            d.rod(shoulder,elbow,.069,.05,Leather,shirt,10);
            d.ellipsoid(shoulder,{.071,.071,.074},Leather,shirt);
            d.rod(elbow,hand,.052,.031,Trim,skin,11);
            d.ellipsoid(hand,{.035,.05,.039},Trim,skin);
        }
    }
    // Spin about local X. The same wheel is instanced on both sides.
    void wheel(){
        Batch& w=m.wheel;
        float hw=spec.width*.5f,r=spec.radius,barrel=sedan?.254f:.242f;
        int n=steps(52);
        vec3 metal=sedan?vec3(.358,.347,.344):vec3(.749,.752,.766);
        auto turn=[&](float x,float rad,float a){return vec3(x,rad*cos(a),rad*sin(a));};
        auto band=[&](float x0,float r0,float x1,float r1,int finish,vec3 color){
            for(int i=0;i<=n;++i){
                float u=i/float(n),phi=u*tau;
                vec3 normal=safe(vec3(r1-r0,(x0-x1)*cos(phi),(x0-x1)*sin(phi)));
                uint32_t k=w.put(turn(x0,r0,phi),normal,{u,.5f+x0/(hw*2)},finish,color);
                w.put(turn(x1,r1,phi),normal,{u,.5f+x1/(hw*2)},finish,color);
                if(i)w.face(k-2,k,k+1,k-1);
            }
        };
        vec3 tire(.112,.115,.126);
        band(hw*.91f,barrel,hw*1.047f,r-.045f,Tire,tire);
        band(hw*1.047f,r-.045f,hw*.95f,r-.013f,Tire,tire*1.08f);
        band(hw*.95f,r-.013f,hw*.76f,r,Tread,tire);
        band(hw*.76f,r,-hw*.76f,r,Tread,tire);
        band(-hw*.76f,r,-hw*.95f,r-.013f,Tread,tire);
        band(-hw*.95f,r-.013f,-hw*.96f,barrel,Tire,tire);
        band(-hw*.96f,barrel,-hw*.96f,0,Trim,coal);
        band(hw*.949f,barrel-.018f,hw*.974f,barrel,Bright,metal);
        band(hw*.978f,barrel,hw*.904f,barrel+.004f,Alloy,metal);
        band(hw*.94f,barrel-.018f,-hw*.85f,barrel-.021f,Alloy,vec3(.15f));
        if(!low){
            for(float rad:{barrel+.012f,r-.033f,r-.029f})
                band(hw*1.049f,rad,hw*1.052f,rad+.002f,Tire,tire*1.23f);
            for(int i=0;i<3;i++){
                float edge=hw*.968f-.005f*i;
                band(edge,barrel-.024f+i*.003f,edge,barrel-.022f+i*.003f,Alloy,chrome);
            }
            band(.029,.066,.029,.189,Alloy,vec3(.35f,.329f,.29f));
            band(.031,.088,.031,.124,Alloy,vec3(.255f,.242f,.238f));
            for(int i=0;i<20;i++){
                float a=i*tau/20;
                w.rod(turn(.031f,.166f,a),turn(.033f,.166f,a),.004f,.004f,Trim,coal,5,true);
            }
        }
        int spokes=sedan?16:11;
        for(int i=0;i<spokes;i++){
            float a=i*tau/spokes;
            vec3 p=turn(hw*.779f,.06f,a),q=turn(hw*.795f,barrel-.009f,a);
            vec3 acrossS=turn(0,1.f,a+pi*.5f);
            float width=sedan?.008f:.012f;
            auto rib=[&](float v,float depth){
                return mix(p,q,v)+across*depth;
            };
            for(float s:signs){
                vec3 u=acrossS*(width*s);
                w.quad(rib(0,.006f)+u*1.55f,rib(1,.006f)+u,rib(1,-.018f)+u,rib(0,-.018f)+u*1.55f,
                       Alloy,metal*.63f,vec2(1),vec2(0),acrossS*s);
                w.quad(p+across*.014f,q+across*.014f,rib(1,.006f)+u,rib(0,.006f)+u*1.55f,
                       Alloy,metal,vec2(1),vec2(0),safe(across+.47f*acrossS*s));
            }
        }
        w.rod({.028f,0,0},{hw*.91f,0,0},.103f,.078f,Alloy,metal,steps(28),true);
        if(!low){
            w.rod({hw*.91f,0,0},{hw*.957f,0,0},.043f,.042f,Bright,metal,20,true);
            w.rod({hw*.96f,0,0},{hw*.97f,0,0},.036f,.034f,Alloy,metal*.63f,18,true);
            for(int i=0;i<5;i++){
                float a=i*tau/5;
                w.rod(turn(hw*.91f,.059f,a),turn(hw*.962f,.059f,a),.011,.01,Trim,coal,10,true);
                w.rod(turn(hw*.96f,.059f,a),turn(hw*1.01f,.059f,a),.007,.008,Alloy,metal,6,true);
            }
        }
    }
    void trim(){
        for(float s:signs){
            // A stamped door seam follows the actual curved side, down to the sill.
            auto crease=[&](float y0,float z0,float y1,float z1){
                line(b,[&](float t){return side(s,mix(y0,y1,t),mix(z0,z1,t),.002f);},16,.0031f,PaintLine);
            };
            float first=sedan?-.791f:-.68f;
            float last=sedan?1.154f:.766f;
            float sill=sedan?.218f:.329f;
            crease(sill,first+.078f,.446f,first);
            crease(.446f,first,.68f,first-.015f);
            crease(.68f,first-.015f,shoulder(first),first+.039f);
            crease(sill,first+.078f,sill,sedan?.773f:last-.123f);
            if(sedan){
                crease(sill,.224f,.479f,.199f);
                crease(.479f,.199f,shoulder(.21f),.217f);
                crease(sill,.773f,.47f,.858f);
                crease(.47f,.858f,.63f,.951f);
                crease(.63f,.951f,.739f,1.128f);
                crease(.739f,1.128f,shoulder(last),last);
            }else{
                crease(sill,last-.123f,.373f,last-.067f);
                crease(.373f,last-.067f,.54f,last-.011f);
                crease(.54f,last-.011f,.63f,last);
                crease(.63f,last,shoulder(last),last-.02f);
            }
            for(int k=0;k<(sedan?2:1);k++){
                float z=sedan?(k?.964f:.063f):.574f;
                float y=sedan?.779f:.791f;
                auto pos=[&](vec2 d){return side(s,y+d.y,z+d.x,.006f);};
                insert(b,pos,{.179f,.066f},.024f,Trim,paint*.49f,across*s);
                b.box(side(s,y,z,.019f),{.036f,.029f,.203f},sedan?Trim:Lacquer,sedan?rubber:paint);
                b.rod(side(s,y,z-.088f,.037f),side(s,y,z-.088f,.041f),.009f,.009f,Bright,chrome,8,true);
            }
            if(!sedan){
                // Blue coupe rub rail is interrupted by the wheel wells.
                for(auto span:{vec2(nose,spec.front-.303f),vec2(spec.front+.305f,spec.rear-.305f),vec2(spec.rear+.307f,tail)}){
                    surface(b,steps(16),3,Lacquer,paint*.625f,across*s,[&](float t,float v){
                        return side(s,.581f+v*.046f,mix(span.x,span.y,t),.008f+.003f*sin(v*pi));
                    });
                }
                insert(b,[&](vec2 d){return side(s,.601f+d.y,-1.829f+d.x,.015f);},
                       {.147f,.034f},.005f,Marker,{1,.467,.073},across*s);
                b.box({s*.798f,.198f,-.047f},{.107f,.02f,1.796f},Trim,rubber);
            }else{
                b.box({s*.866f,.108f,-.013f},{.079f,.034f,1.921f},Lacquer,paint);
                line(b,[&](float t){return side(s,.746f+.034f*t,mix(-1.07f,1.58f,t),.003f);},
                    32,.005f,Lacquer,paint*1.1f);
            }
            if(low)continue;
            if(s>0){
                float z=sedan?1.319f:1.624f;
                float y=sedan?.817f:.778f;
                for(float edge:{.008f,0.f})
                    insert(b,[&](vec2 t){return side(s,y+t.y,z+t.x,edge>0?.004f:.008f);},
                        {.16f+edge,(sedan?.092f:.132f)+edge},.019f,edge>0?Trim:Lacquer,edge>0?coal:paint,across*s);
            }
        }
    }
    // Each light and moulding tracks the curve of the nose or rear panel.
    vec3 frontGrille(float x,float y,float dz)const{
        return {x,y,-2.116f+(y-.59f)*.124f+.092f*x*x-dz};
    }
    void inlay(float dir,float x,float y,float w,float h,float r,float depth,
               int mat,vec3 c,int tile=-1,bool flip=false){
        auto at=[&](vec2 d){
            vec2 p=vec2(x,y)+d;
            return vec3(p.x,p.y,end(dir,p.x,p.y)+dir*depth);
        };
        insert(b,at,{w,h},r,mat,c,aft*dir,tile,flip);
    }
    void nosePanel(){
        auto face=[&](float x,float y,float z){return vec3(x,y,end(-1,x,y)-z);};
        if(sedan){
            // The inset grille has a separate polished surround, dark slats,
            // centre rail and vertical fins recessed behind the lip.
            insert(b,[&](vec2 d){return frontGrille(d.x,.607f+d.y,.028f);},
                   {.817,.273},.042,Bright,chrome,-aft);
            insert(b,[&](vec2 d){return frontGrille(d.x,.595f+d.y,.034f);},
                   {.756,.214},.027,Trim,vec3(.039f),-aft);
            line(b,[&](float t){return frontGrille(.786f*(t-.5f),.737f-.012f*square(2*t-1),.025f);},
                 21,.012f,Bright,chrome,8);
            for(int i=-3;i<=3;i++){
                float y=.588f+i*.028f;
                line(b,[&](float t){return frontGrille(.725f*(t-.5f),y,.039f);},steps(9),i==0?.005f:.0035f,
                    i==0?Bright:Alloy,i==0?chrome:vec3(.263f));
            }
            if(!low)for(int i=-6;i<=6;i++){
                float x=i*.055f;
                b.rod(frontGrille(x,.493f,.04f),frontGrille(x,.697f,.04f),i==0?.007:.003,i==0?.007:.003,
                      i==0?Bright:Alloy,i==0?chrome:vec3(.223f),6);
            }
            for(float s:signs){
                inlay(-1,s*.566,.59,.375,.18,.019,.027,Trim,coal);
                inlay(-1,s*.552,.59,.301,.154,.009,.039,Head,vec3(.988f),0,s>0);
                inlay(-1,s*.744,.59,.088,.146,.014,.035,Amber,vec3(1),1);
                insert(b,[&](vec2 uv){return side(s,.59f+uv.y,nose+.094f+uv.x,.017f);},
                       {.167,.142},.015,Amber,vec3(.96,.89,.70),across*s,1);
            }
            for(int i=-2;i<=2;++i){
                float x=i*.168f;
                inlay(-1,x,.249f,abs(i)==2?.117f:.154f,.144f,abs(i)==2?.052f:.013f,.031f,Print,vec3(.89f),10);
            }
            surface(b,steps(34),3,Trim,vec3(.133f),up,[&](float u,float v){
                float x=(u*2-1)*.931f;
                return vec3(x,.103f-.014f*v,mix(-1.757f,end(-1,x,.114f)-.066f,v));
            });
            line(b,[&](float t){return face((t*2-1)*.93f,.095f,.068f);},steps(32),.011f,Trim,rubber);
            if(!low){
                // Raised bonnet ornament and plinth.
                vec3 p(0,.743f,-2.046f);
                b.rod(p-.025f*up,p+.021f*up,.021,.012,Bright,chrome,12,true);
                vec3 c=p+up*.054f;
                auto ring=[&](float t){return c+.039f*(up*cos(t*tau)+across*sin(t*tau));};
                line(b,ring,22,.0024f,Bright,chrome);
                for(int i=0;i<3;++i)b.rod(c,ring(i/3.f),.004,.0016,Bright,chrome,6);
            }
        }else{
            for(float s:signs){
                inlay(-1,s*.514f,.598f,.559f,.069f,.011f,.017f,Trim,coal);
                inlay(-1,s*.638f,.596f,.298f,.051f,.007f,.029f,Amber,vec3(1),6,s>0);
                for(int i=-1;i<=1;++i){
                    float y=.599f+i*.015f;
                    line(b,[&](float u){return face(s*(.261f+u*.214f),y,.022f);},4,.002f,Alloy,vec3(.226f));
                }
                inlay(-1,s*.68f,.318f,.187f,.112f,.024f,.028f,Trim,coal);
                inlay(-1,s*.68f,.318f,.152f,.088f,.016f,.039f,Head,vec3(1),3);
                // Independently hinged lamps. The lids become flush with the bonnet.
                float x=s*.543f;
                Batch& pod=m.lamps;
                vec3 pivot(0,shoulder(-1.66f)+.057f,-1.66f);
                vec3 lip(x,.722f,-1.96f);
                vec3 front=lip+vec3(0,-.081,-.001);
                b.box({x,.684f,-1.914f},{.296,.045,.181},Trim,coal);
                pod.beam({x,pivot.y,pivot.z},lip,.018f,.296f,Lacquer,paint);
                for(float s0:signs){
                    vec3 shift=across*(s0*.143f);
                    vec3 t=lip+shift+(pivot.z-lip.z)*aft+up*(pivot.y-lip.y);
                    pod.quad(t,lip+shift,lip+shift-up*.163f,t-.023f*up,Trim,rubber);
                }
                vec3 right=-across,vertical=safe(vec3(0,1,-.21f));
                badge(pod,front,right,vertical,{.285,.168},.029,Trim,coal);
                badge(pod,front-aft*.005f,right,vertical,{.24,.151},.029,Alloy,vec3(.437));
                badge(pod,front-aft*.009f,right,vertical,{.224,.138},.029,Head,vec3(.946f),2);
            }
            inlay(-1,0,.317f,1.087f,.17f,.042f,.024f,Trim,vec3(.035f));
            for(float y:{.292f,.348f})
                line(b,[&](float t){return face(1.074f*(t-.5f),y,.042f);},18,.008f,Lacquer,paint*.85f,7);
            for(int i=-3;i<=3;i++){
                float x=i*.144f;
                b.beam(face(x,.236f,.039f),face(x,.391f,.038f),.006f,.009f,Lacquer,paint*.65f);
            }
            inlay(-1,0,.459f,.418f,.095f,.008f,.016f,Lacquer,paint*.85f);
            for(float s:signs)inlay(-1,s*.13f,.471f,.01f,.011f,.005f,.021f,Alloy,coal);
            line(b,[&](float t){return face(1.686f*(t-.5f),.204f,.004f);},steps(32),.018f,Trim,rubber,8);
            if(!low)badge(b,bonnet(0,-1.982f)+up*.006f,-across,safe(vec3(0,.54f,1)),
                          {.094,.04},.019,Print,vec3(1),12);
        }
    }
    void backPanel(){
        if(sedan){
            for(float s:signs){
                inlay(1,s*.53f,.637f,.477f,.167f,.013f,.025f,Trim,coal);
                inlay(1,s*.53f,.637f,.454f,.132f,.009f,.036f,Stop,vec3(1.17f),4,s>0);
                insert(b,[&](vec2 uv){return side(s,.637f+uv.y,tail-.065f+uv.x,.008f);},
                       {.129f,.128f},.015f,Marker,{.93,.426,.083},across*s);
            }
            inlay(1,0,.752f,.617f,.024f,.007f,.027f,Trim,rubber);
            inlay(1,-.497f,.786f,.298f,.039f,.002f,.033f,Print,vec3(1),13);
            inlay(1,0,.805f,.077f,.077f,.038f,.016f,Print,vec3(1),11);
            inlay(1,0,.607f,.53f,.151f,.018f,.024f,Lacquer,paint*.832f);
            // Uprights bend inwards to meet the wide, cambered top plane.
            for(float s:signs){
                surface(b,steps(10),steps(8),Lacquer,paint,across*s,[&](float t,float v){
                    return vec3(s*(.714f-.096f*v+.018f*sin(pi*t)),.886f+v*.229f,1.589f+t*(.411f-.154f*v)+.319f*v);
                });
                b.beam({s*.719f,.895f,1.565f},{s*.712f,.91f,2.026f},.044f,.117f,Lacquer,paint);
                b.beam({s*.714f,.881f,1.994f},{s*.619f,1.123f,2.17f},.04f,.052f,Lacquer,paint);
            }
            wing(1.118f,2.036f,.708f,.241f);
        }else{
            inlay(1,0,.722f,1.63f,.175f,.033f,.026f,Trim,coal);
            inlay(1,0,.719f,1.461f,.141f,.007f,.033f,Trim,vec3(.266f,.055f,.068f));
            for(float s:signs){
                inlay(1,s*.563f,.717f,.471f,.148f,.023f,.052f,Stop,vec3(1.12f),5,s>0);
                insert(b,[&](vec2 t){return side(s,.719f+t.y,tail-.055f+t.x,.003f);},
                       {.112,.149},.011f,Trim,{.394,.044,.06},across*s);
            }
            inlay(1,0,.686f,.488f,.191f,.024f,.065f,Trim,coal);
            inlay(1,0,.677f,.398f,.138f,.009f,.068f,Lacquer,paint*.49f);
            inlay(1,0,.591f,1.627f,.048f,.007f,.014f,Alloy,vec3(.203f));
            inlay(1,.557f,.589f,.357f,.042f,.008f,.023f,Print,vec3(1.08f),14);
            for(float s:signs){
                b.beam({.709f*s,.895f,1.681f},{.757f*s,1.006f,2.113f},.057f,.086f,Lacquer,paint);
                b.beam({s*.457f,.902f,1.876f},{s*.477f,.996f,2.037f},.02f,.04f,Trim,coal);
            }
            wing(.995f,2.036f,.801f,.188f);
            b.box({0,.993f,2.134f},{.44f,.021f,.014f},Marker,{.62,.031,.007});
        }
        for(float s:signs){
            float x=(sedan?-.435f:.493f)+s*.049f;
            float y=sedan?.139f:.199f,z=sedan?2.236f:2.217f;
            b.rod({x,y,1.81f},{x,y,z},.052,.047,Bright,chrome,steps(25));
            b.rod({x,y,z-.069f},{x,y,z+.001f},.031,.041,Trim,vec3(.038f),steps(25),true);
        }
        for(float s:signs)inlay(1,s*.144f,sedan?.652f:.717f,.014f,.014f,.006f,.074f,Alloy,chrome);
    }
    void wing(float y,float z,float w,float length){
        for(float s:signs)
            surface(b,steps(18),steps(8),Lacquer,paint,up*s,[&](float t,float v){
                float a=2*t-1;
                return vec3(a*w,y+.012f*(1-a*a)+s*(.005f+.011f*sin(v*pi))+.011f*(v-.5f),z+length*(v-.5f));
            });
        for(float s:signs)b.rod({-w,y,z+s*length*.5f},{w,y,z+s*length*.5f},.012f,.012f,Lacquer,paint,8,true);
    }
};
}
Automobile makeConcept(int id,bool distant);
Automobile makeHeritage(int id,bool distant);
Automobile makeCar(int id,bool distant){
    if(id>=4)return makeHeritage(id,distant);
    if(id>=2)return makeConcept(id,distant);
    Shop shop(id,distant);
    shop.panels();shop.deck();shop.cabin();shop.appointments();
    shop.wheel();shop.trim();shop.nosePanel();shop.backPanel();
    return std::move(shop.m);
}
CarPose carPose(const Relief& land,int id,Parking location){
    CarPose out;
    const auto& c=cars[id];
    float z=location.yaw;
    vec4 y;
    for(int i=0;i<4;i++)
        y[i]=land.at(location.center+rotate2(c.hub(i),z));
    float longitudinal=(y.z+y.w-y.x-y.y)*.5f/(c.rear-c.front);
    float transverse=(y.y+y.w-y.x-y.z)*.25f/c.track;
    float h=(y.x+y.y+y.z+y.w)*.25f-longitudinal*.5f*(c.front+c.rear);
    vec3 right=lateral(z)+up*transverse,back=-forward(z)+up*longitudinal;
    vec3 normal=safe(cross(back,right));
    out.model=mat4(vec4(safe(right),0),vec4(normal,0),vec4(safe(cross(right,normal)),0),
                   vec4(lift(location.center,h-.008f),1));
    for(int i=0;i<4;i++)out.travel[i]=clamp(y[i]-out.point(lift(c.hub(i))).y-.008f,-.081f,.048f);
    return out;
}
} // namespace isle
