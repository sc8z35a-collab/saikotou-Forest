#include "coachwork.hpp"
namespace isle {
namespace {
using namespace coach;
constexpr vec3 ink(.045f,.05f,.062f),stitch(.62f,.61f,.55f),white(.894f,.932f,.962f);
constexpr vec3 piping(.176f,.619f,1.21f),silver(.433f,.504f,.572f),grain(.166f,.174f,.192f);
struct InteriorTrim {
    Automobile& m;
    Batch& b;
    bool prism,low;
    int finish;
    vec3 cushion,bolster;
    InteriorTrim(Automobile& car,int id,bool distant):m(car),b(car.coach),prism(id==3),low(distant),
        finish(prism?Prismatic:Alloy),cushion(prism?vec3(.196,.225,.274):vec3(.757,.782,.805)),
        bolster(prism?vec3(.085,.101,.123):vec3(.578,.617,.684)){}
    void chairs(){
        for(float s:signs){
            vec3 root(s*.39f,.327f,.13f);
            b.box(root-up*.077f,{.425f,.113f,.561f},Carbon,ink);
            b.ellipsoid(root,{.246f,.084f,.313f},Weft,cushion,low?9:21,low?5:12);
            vec3 shoulder=root+vec3(0,.39f,.332f);
            // A continuous shell with an inset cushion and raised side wings.
            auto shell=[&](float u,float v){
                float t=u*2-1;
                float w=.253f+.028f*sin(v*pi)-.093f*ramp(.596f,.898f,v);
                float z=.26f+.189f*v-.113f*pow(abs(t),3.f)-.052f*sin(v*pi);
                return root+vec3(t*w,.07f+.751f*v-.046f*t*t*ramp(.72f,1.f,v),z);
            };
            surface(b,low?7:21,low?9:19,Weft,cushion,-aft,shell);
            b.ellipsoid(shoulder+vec3(0,-.057f,.053f),{.227f,.329f,.086f},Leather,bolster,
                low?9:21,low?5:14,0,.231f);
            b.ellipsoid(shoulder+vec3(0,.298f,.074f),{.156f,.138f,.091f},Leather,cushion,
                low?9:22,low?5:13,0,.24f);
            if(low)continue;
            for(float side:signs){
                float u=side<0?0.f:1.f;
                line(b,[&](float v){return shell(u,v);},21,.033f,Leather,bolster,8);
                line(b,[&](float v){return shell(u,v)+vec3(.014f*side,0,-.029f);},
                    24,.005f,prism?Lumen:Bright,prism?piping:chrome);
                b.ellipsoid(root+vec3(.205f*side,.031f,0),{.053f,.089f,.263f},Leather,bolster,14,9);
                // Buckle and webbing.
                b.box(root+vec3(-s*.231f,.141f,.16f),{.042f,.057f,.06f},Trim,ink);
                b.box(root+vec3(-s*.231f,.172f,.16f),{.031f,.012f,.048f},Trim,vec3(.807,.104,.052));
            }
            for(int i=-5;i<=5;++i){
                auto seam=[&](float t){
                    float d=prism?sin(4.28f*t)*.054f+.008f*sin(17.f*t):0.f;
                    return shell(.5f+.063f*i+d,t*.643f)-aft*.003f;
                };
                auto thread=prism?(i%2==0?vec3(.323,.522,.603):vec3(.602,.322,.565)):stitch;
                line(b,seam,13,.0026f,Weft,thread);
                line(b,[&](float t){
                    float x=i*.031f,z=(t-.5f)*.404f;
                    float y=.085f*sqrt(max(.0f,1-square(x/.246f)-square(z/.313f)));
                    return root+vec3(x,y,z);
                },10,.0017f,Weft,thread);
            }
            // Three point belt anchor and slot in the head restraint.
            badge(b,shoulder+vec3(0,.146f,-.053f),across,up,{.19f,.052f},.024f,Trim,ink);
            if(prism)badge(b,shoulder+vec3(0,.146f,-.054f),across,up,{.174f,.027f},.013f,Alloy,silver);
            b.beam({s*.646f,.365f,.295f},{s*.685f,1.039f,.56f},.041f,.009f,Weft,coal);
        }
        b.box({0,.461f,.719f},{1.469f,.556f,.235f},Carbon,ink);
        b.box({0,.739f,1.005f},{1.477f,.133f,.578f},Weft,grain);
    }
    void door(float s){
        vec3 lateral=s*across;
        b.box({s*.711f,.474f,-.05f},{.058f,.53f,1.703f},Weft,ink);
        auto top=[&](float u,float v){
            float p=sin(u*pi);
            float x=.717f-p*.057f*sin(v*pi);
            return vec3(x*s,.836f-.107f*p-.042f*u+.061f*v,-.836f+u*1.694f);
        };
        surface(b,23,7,Leather,grain,lateral,top);
        auto arm=[&](float u,float t){
            float p=sin(pi*u);
            return vec3(s*(.693f-.089f*p*sin(t*pi)),.65f+.049f*cos(pi*u)-t*.197f*p,-.718f+u*1.289f);
        };
        surface(b,23,9,finish,prism?white:cushion,lateral,arm);
        if(low)return;
        line(b,[&](float t){return top(t,.512f)-lateral*.003f;},27,.005f,prism?Lumen:Bright,prism?piping:chrome);
        line(b,[&](float t){return arm(t,.46f)-lateral*.003f;},25,.0042f,Leather,prism?ink:white);
        vec3 doorAxis=-s*aft;
        if(prism)badge(b,{s*.626f,.679f,-.352f},doorAxis,up,{.338f,.089f},.042f,Gauge,white,111);
        else{
            badge(b,{s*.679f,.706f,-.461f},doorAxis,up,{.21f,.052f},.021f,Trim,ink);
            badge(b,{s*.671f,.713f,-.451f},doorAxis,up,{.137f,.019f},.007f,Alloy,chrome);
        }
        for(int i=0;i<3;++i){
            b.box({s*.622f,.57f,-.295f+i*.066f},{.037f,.014f,.052f},Trim,ink);
            b.box({s*.622f,.578f,-.283f+i*.066f},{.024f,.005f,.004f},Alloy,silver);
        }
        // Dash vents at the base of the A-pillar.
        for(int i=0;i<7;i++)
            b.rod({s*.586f,.823f,-.802f+i*.024f},{s*.688f,.818f,-.798f+i*.024f},.006f,.004f,Trim,ink);
    }
    void dashboard(){
        auto face=[&](float u,float v){
            float x=(2*u-1)*.734f;
            float rise=.035f*exp(-square((x+.391f)/.217f));
            float sag=.05f*v*v;
            return vec3(x,.539f+.292f*v+rise*v,-.556f+.112f*x*x-sag);
        };
        surface(b,low?14:52,low?5:18,Leather,grain,aft,face);
        surface(b,low?14:51,low?4:12,Leather,grain,up,[&](float u,float v){
            vec3 p=face(u,1);
            p.z=mix(p.z,-1.117f,v);p.y+=.026f*sin(v*pi)-.071f*v;return p;});
        b.box({0,.404f,-.823f},{1.469f,.438f,.495f},Weft,coal);
        b.box({0,.238f,-.018f},{1.39f,.072f,1.73f},Weft,ink);
        for(float s:signs)door(s);
        if(low)return;
        for(int i=0;i<2;i++){
            float x=-.416f+.147f*i;
            b.box({x,.331f,-.551f},{.079f,.12f,.044f},Alloy,silver);
            for(int j=0;j<5;j++)b.box({x,.297f+.018f*j,-.524f},{.06f,.009f,.014f},Tire,coal);
        }
        vec3 slope=safe(vec3(0,1,-.233f));
        // The central instrument is sampled in the car shader. Its two
        // speed digits are redrawn at road speed, including when reversing.
        b.ellipsoid({-.389f,.789f,-.611f},{.244f,.092f,.139f},Leather,ink,24,12);
        vec3 center(-.39f,.783f,-.457f);
        badge(b,center,across,slope,{.405f,.168f},.079f,Trim,ink);
        badge(b,center+aft*.003f,across,slope,{.368f,.137f},.063f,Dial,white,prism?108:100);
        b.box({-.399f,.667f,-.475f},{.086f,.069f,.226f},Leather,ink);
        for(float s:signs){
            vec3 a(-.392f,.728f,-.403f),e=a+vec3(s*.211f,.027f,.016f);
            b.rod(a,e,.011f,.016f,Trim,ink,8,true);
            b.rod(e-across*(s*.036f),e-across*(s*.031f),.015f,.016f,Alloy,silver,10);
        }
        // Curving fascia, light guides and stitched crash pad.
        auto mould=[&](float u,float v){
            vec3 q=face(u,.129f+v*.456f);
            q.z+=.055f+.023f*sin(v*pi)+.025f*sin(u*pi);
            q.y+=prism?.058f*sin(u*4*pi):0.f;
            return q;
        };
        surface(b,47,11,finish,prism?white:cushion,aft,mould);
        line(b,[&](float t){return mould(t,.757f)+aft*.004f;},49,.008f,prism?Lumen:Bright,prism?piping:chrome);
        for(float t:{.014f,.982f})line(b,[&](float u){return mould(u,t);},44,.003f,Leather,ink);
        if(prism){
            auto surround=[&](float u){
                vec3 p=mix(vec3(-.669f,.781f,-.494f),vec3(-.143f,.783f,-.459f),u);
                p.y+=.108f*pow(max(0.f,sin(pi*u)),.72f);
                return p;
            };
            line(b,surround,34,.024f,Prismatic,white,9);
            line(b,[&](float t){return surround(t)+aft*.024f-up*.009f;},33,.004f,Lumen,piping);
            auto panel=[&](float u,float v){
                float x=.129f*(u*2-1);
                return vec3(x,.479f+.342f*v,-.172f-.314f*v+.078f*sin(pi*v));
            };
            surface(b,21,19,Gauge,white,aft,panel,109);
            for(float s:{0.f,1.f})
                line(b,[&](float u){return panel(s,u)-aft*.012f;},24,.022f,Prismatic,white,9);
            badge(b,{.448f,.787f,-.526f},across,slope,{.434f,.073f},.031f,Prismatic,white);
            badge(b,{.448f,.787f,-.512f},across,slope,{.369f,.009f},.004f,Lumen,piping);
        }else{
            // Media and vehicle status are physical screens only. No map.
            badge(b,{.216f,.77f,-.472f},across,slope,{.872f,.148f},.046f,Trim,ink);
            badge(b,{-.011f,.771f,-.469f},across,slope,{.135f,.117f},.014f,Gauge,white,101);
            badge(b,{.341f,.77f,-.469f},across,slope,{.464f,.114f},.012f,Gauge,white,102);
            for(int j=0;j<5;j++)
                b.box({-.084f+.049f*j,.625f,-.45f},{.043f,.012f,.021f},Alloy,chrome);
            vec3 vertical=safe(vec3(0,.68f,-1));
            vec3 console(0,.537f,-.323f);
            badge(b,console,across,vertical,{.271f,.323f},.029f,Trim,ink);
            badge(b,console+up*.006f,across,vertical,{.234f,.191f},.016f,Gauge,white,103);
            for(float s:signs)
                b.beam(console+s*across*.136f-vertical*.16f,console+s*across*.136f+vertical*.16f,.014f,.017f,Alloy,chrome);
        }
        b.box({0,.327f,.09f},{.239f,.184f,.902f},Leather,ink);
        b.box({0,.417f,.133f},{.233f,.056f,.588f},Carbon,grain);
        b.ellipsoid({0,.468f,.263f},{.147f,.062f,.264f},Leather,cushion,22,10);
        for(float s:signs){
            b.rod({s*.124f,.45f,-.179f},{s*.124f,.457f,.269f},.007f,.006f,prism?Lumen:Bright,prism?piping:chrome);
        }
        vec3 knob(0,.46f,-.124f);
        b.rod(knob,knob+up*.043f,.045f,.039f,Alloy,chrome,28,true);
        for(int i=0;i<22;++i){
            vec3 k=knob+ray(tau*i/22.f,.009f,.042f);
            b.rod(k,k+up*.024f,.0017f,.0015f,Trim,coal,4);
        }
        badge(b,knob+up*.044f,across,-aft,vec2(.066f),.033f,prism?Gauge:Print,white,prism?120:104);
        // Rear view mirror and overhead switches.
        vec3 mirror(0,1.11f,-.358f);
        b.rod(mirror-aft*.014f,mirror+vec3(0,.106f,-.027f),.014f,.021f,Trim,ink);
        if(prism){
            b.ellipsoid({0,1.211f,-.147f},{.136f,.044f,.137f},Carbon,ink,18,9);
            for(float s:signs)b.rod({s*.072f,1.17f,-.288f},{s*.048f,1.165f,-.111f},.006f,.004f,Lumen,piping);
        }else{
            badge(b,mirror,across,up,{.247f,.069f},.024f,Trim,coal);
            badge(b,mirror+aft*.009f,across,up,{.232f,.061f},.019f,Mirror,chrome);
        }
    }
    void steer(){
        Batch& w=m.helm;
        vec3 wheel(-.39f,.753f,-.277f);
        m.pivot=wheel;
        vec3 normal=safe(vec3(0,.389f,1.f)),axis=cross(normal,across);
        auto rim=[&](float phi,float radius=.169f){
            float x=cos(phi),y=max(-.886f,sin(phi));
            return wheel+radius*(across*x+axis*y);
        };
        vec3 face=wheel+normal*.022f;
        if(prism){
            // Two open grips with crystal centres and individual controls.
            for(float s:signs){
                auto handle=[&](float u){
                    float a=mix(-1.26f,.814f,u);
                    return wheel+s*across*(.162f*cos(a))+axis*(.159f*sin(a));};
                line(w,handle,low?9:31,.017f,Alloy,silver,low?6:11);
                if(!low){
                    line(w,[&](float u){return handle(u)+normal*.016f;},28,.003f,Lumen,piping);
                    vec3 slot=wheel+across*(s*.123f);
                    badge(w,slot,across,axis,{.059f,.041f},.016f,Alloy,chrome);
                    badge(w,slot+normal*.003f,across,axis,{.053f,.038f},.015f,Gauge,white,117);
                    for(float top:signs){
                        vec3 button=wheel+s*across*.073f+top*axis*.047f;
                        w.rod(button-normal*.018f,button+normal*.011f,.015f,.013f,Alloy,silver,12,true);
                        badge(w,button+normal*.013f,across,axis,vec2(.022f),.011f,Gauge,white,110);
                    }
                }
                w.beam(wheel,handle(.56f),.026f,.017f,Alloy,silver);
            }
            w.rod(wheel-normal*.026f,face,.051f,.063f,Alloy,chrome,24,true);
            badge(w,face+normal*.004f,across,axis,vec2(.121f),.061f,Gauge,white,110);
        }else{
            line(w,[&](float t){return rim(t*tau);},low?18:54,.016f,Leather,rubber,low?6:11);
            if(!low)line(w,[&](float t){return rim(t*tau,.158f)+normal*.011f;},53,.0024f,Alloy,silver);
            for(float s:signs){
                vec3 p=wheel+across*(s*.128f);
                w.beam(wheel+s*across*.034f,rim(s>0?0.f:pi),.065f,.021f,Leather,ink);
                w.beam(wheel+across*(s*.045f),wheel+across*(s*.027f)-axis*.141f,.015f,.012f,Alloy,chrome);
                if(!low){
                    badge(w,p+normal*.014f,across,axis,{.067f,.051f},.018f,Alloy,chrome);
                    badge(w,p+normal*.017f,across,axis,{.059f,.044f},.014f,Gauge,white,s<0?105:106);
                }
            }
            w.rod(wheel-normal*.038f,face,.052f,.065f,Leather,grain,24,true);
            badge(w,face+normal*.002f,across,axis,vec2(.074f),.037f,Print,white,104);
        }
        if(low)return;
        Batch& driver=m.driver;
        vec3 shoulder(-.39f,.804f,.239f),skin(.641f,.436f,.323f),shirt(.397f,.396f,.324f);
        driver.ellipsoid(shoulder-up*.122f,{.204f,.267f,.136f},Weft,shirt,22,12,0,.127f);
        driver.rod(shoulder+up*.038f,shoulder+up*.174f,.069f,.076f,Leather,skin,11);
        vec3 head=shoulder+vec3(0,.222f,-.052f);
        driver.ellipsoid(head,{.087f,.123f,.109f},Leather,skin,19,13);
        driver.ellipsoid(head+vec3(0,.047f,.027f),{.097f,.104f,.112f},Weft,vec3(.145f,.106f,.082f),18,11);
        driver.ellipsoid(head+vec3(0,-.028f,.113f),{.075f,.157f,.071f},Weft,vec3(.157f,.116f,.087f),12,8,0,-.27f);
        for(float s:signs){
            auto arm=shoulder+s*across*.168f;
            vec3 elbow=arm+vec3(s*.047f,-.112f,-.25f),grip=rim(s<0?pi-.284f:.284f);
            driver.rod(arm,elbow,.067f,.052f,Weft,shirt,11);
            driver.ellipsoid(arm,{.069f,.069f,.073f},Weft,shirt,13,8);
            driver.rod(elbow,grip,.054f,.027f,Leather,skin,13);
            driver.ellipsoid(grip,{.034f,.045f,.038f},Leather,skin,12,8);
            vec3 thigh(-.393f+s*.09f,.41f,.123f),knee(-.39f+s*.113f,.469f,-.218f);
            driver.rod(thigh,knee,.092f,.076f,Weft,grain,14,true);
            driver.rod(knee,knee+vec3(0,-.145f,-.233f),.073f,.053f,Weft,grain,14,true);
        }
        driver.beam(shoulder+vec3(-.153f,.062f,-.113f),shoulder+vec3(.156f,-.311f,-.132f),
                    .05f,.009f,Weft,ink,.6f,across);
    }
};
} // namespace
void trimInterior(Automobile& car,int id,bool distant){
    InteriorTrim session(car,id,distant);
    session.chairs();session.dashboard();session.steer();
}
} // namespace isle
