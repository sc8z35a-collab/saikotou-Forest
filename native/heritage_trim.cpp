#include "heritage.hpp"

namespace isle::coach {
void Heritage::mirror(float side){
    vec3 p;
    int finish=id==Mist||id==PorcelainGT?Bright:Trim;
    auto c=finish==Trim?rubber:chrome;
    if(id==Seafoam){
        p=window(side,.078f,.055f)+vec3(side*.225f,.058f,.016f);
        pad(b,p-vec3(0,0,.018f),{.118f,.064f,.079f},Trim,coal,.684f);
        pad(b,p+aft*.045f,{.103f,.052f,.007f},Mirror,chrome,.59f);
        pad(b,p-vec3(side*.129f,.04f,0),{.085f,.021f,.04f},Trim,coal);
    }else{
        float z=id==Mist?-1.034f:id==Garnet?-1.263f:-1.211f;
        vec3 mount=panel(side*.844f,z);
        p=mount+vec3(.076f*side,id==Garnet?.187f:.126f,-.019f);
        vec3 axis=safe(vec3(-.25f*side,.092f,1));
        pad(b,mount,{.039f,.015f,.054f},finish,c,.669f);
        b.rod(mount,p-aft*.012f,.016f,.009f,finish,c,tess(12));
        b.rod(p-axis*.099f,p,.016f,.073f,finish,c,tess(24),true);
        b.ellipsoid(p-axis*.09f,vec3(.022f),finish,c,tess(12),tess(6));
        arch(b,p,axis,.07f,.007f,finish,c);
        if(!lite)b.rod(p,p+axis*.006f,.064f,.064f,Mirror,chrome,25,true);
    }
}
void Heritage::details(){
    bool wedge=id==Seafoam,wide=id==Garnet;
    for(float side:signs){
        mirror(side);
        for(float z:{car.front,car.rear}){
            float r=car.radius+(wide?.056f:.042f);
            auto rim=[&](float t,float v){
                float a=mix(-.34f,pi+.34f,t);
                float x=z+cos(a)*(r+.007f+v*(wide?.082f:.022f));
                float h=car.radius+sin(a)*(r+.009f+v*(wide?.063f:.021f));
                if(id==Mist&&z>0)h-=.024f*exp(-pow((x-z)/.143f,2.f));
                return flank(side,h,x,.002f+(wide?.017f+.035f*(1-v*v):.003f*(1-v)));
            };
            int material=wide?Trim:Lacquer;
            auto color=wide?vec3(.121f,.118f,.129f):paint;
            surface(b,tess(40),tess(6),material,color,across*side,[&](float u,float v){return rim(u,v);});
            surface(b,tess(40),1,material,color*.645f,-up,[&](float u,float v){
                return rim(u,0)-across*side*(wide?.067f:.021f)*v;
            });
            if(wide&&!lite){
                for(int i=0;i<7;++i){
                    auto p=rim(.078f+i*.14f,.725f);
                    bar(p,p+across*side*.007f,.008f,Bright,chrome*.766f,6);
                }
                line(b,[&](float u){return rim(u,1.f);},32,.005f);
            }
        }
        if(lite)continue;
        float z0=s.frontGlass+.018f,z1=mix(s.frontGlass,s.backGlass,wedge?.573f:id==Mist?.583f:.525f);
        // Door cut line blends into the lower sill then rises on the
        // tightening radius of the rear haunch.
        auto seam=[&](float h,float z){return flank(side,h,z,.002f);};
        auto at=[&](float a){return mix(z0+.027f,z1-.094f,a);};
        float bottom=s.belly+(id==Mist?.102f:.064f);
        line(b,[&](float t){
            float h=mix(wing(z0,1),bottom,t);
            return seam(h,z0+.027f*pow(t,6.f));
        },23,.0023f);
        line(b,[&](float t){
            return seam(bottom+.002f*sin(t*pi),at(t));
        },25,.0023f);
        line(b,[&](float t){return seam(mix(bottom,wing(z1,1),t),z1-.094f*pow(1-t,5.f)+.012f*sin(pi*t));},24,.0024f);
        float z=z1-.137f,y=wing(z,1)-.081f;
        if(wedge){
            auto p=seam(y,z);
            pad(b,p,{.013f,.042f,.093f},Lacquer,paint*.89f);
            pad(b,p+across*side*.012f,{.005f,.024f,.076f},Trim,coal);
            pad(b,p+across*side*.021f+up*.013f,{.009f,.014f,.068f},Lacquer,paint);
        }else{
            vec3 p=seam(y,z);
            pad(b,p,{.017f,.026f,.083f},Trim,coal);
            auto handle=p+vec3(.022f*side,.007f,.004f);
            pad(b,handle,{.018f,.018f,.092f},Bright,chrome);
            auto lock=seam(y-.061f,z+.05f);
            bar(lock,lock+side*across*.015f,.014f);
            b.beam(lock+side*across*.016f-up*.008f,lock+side*across*.016f+up*.008f,.003f,.003f,Trim,coal);
        }
        if(id==Mist||wedge){
            float band=wedge?.346f:.101f;
            auto bandPoint=[&](float t){float q=mix(car.front+.404f,car.rear-.414f,t);
                return flank(side,mix(s.belly,wing(q,1),band),q,.011f);};
            line(b,bandPoint,31,.012f,wedge?Trim:Bright,wedge?coal:chrome,7);
            line(b,[&](float t){
                float q=mix(-car.halfLength+.24f,car.halfLength-.22f,t);
                return flank(side,mix(s.belly,wing(q,1),wedge?.838f:.901f),q,.003f);
            },48,.003f,Lacquer,paint*1.1f);
        }
        if(id==PorcelainGT){
            line(b,[&](float t){
                float q=cos(t*tau),h=sin(t*tau);
                return seam(.453f+.165f*sign(h)*pow(abs(h),.27f),-.561f+.098f*sign(q)*pow(abs(q),.27f));
            },30,.0026f);
        }
        if(id==Mist||id==Garnet){
            auto p=flank(side,id==Mist?.721f:.516f,id==Mist?-1.744f:-1.618f,.005f);
            pad(b,p,{.014f,.026f,.052f},Bright,chrome,.61f);
            pad(b,p+side*across*.008f,{.012f,.02f,.045f},Marker,{.91,.421,.061},.567f);
        }
        if(wide){
            auto cap=window(side,.863f,.465f);
            vec3 axis=safe(vec3(side,.534f,.268f));
            arch(b,cap,axis,.04f,.006f,Bright,chrome,19,5);
            b.rod(cap,cap+axis*.007f,.034f,.035f,Alloy,coal,17,true);
        }
        auto crest=flank(side,id==Mist?.719f:id==PorcelainGT?.659f:.365f,at(.056f)-.203f,.009f);
        for(float dir:signs)bar(crest,crest+vec3(0,.018f,dir*.052f),.004f);
        b.ellipsoid(crest,{.008f,.018f,.015f},Bright,chrome,12);
        // Twin articulated windshield wipers and cowl vents.
        float x=side*.452f;
        vec3 spindle=screen(-1,x+.207f,.018f)-aft*.017f;
        auto point=[&](float t){
            return screen(-1,x+.085f-(t-.5f)*.723f,.057f+.056f*(1-t))-aft*.008f+up*.007f;
        };
        bar(spindle,point(.53f)+up*.013f,.006f,id==Mist?Bright:Trim,id==Mist?chrome:rubber);
        line(b,point,12,.007f,Trim,coal);
        for(int i=0;i<14;i++){
            float u=side*(.155f+i*.028f);
            bar(panel(u,s.frontGlass-.037f),panel(u,s.frontGlass-.115f),.0037f,Trim,coal,5);
        }
        float hoodWidth=id==Mist?.424f:wedge?.842f:wide?.633f:.606f;
        line(b,[&](float t){
            auto p=panel(side*(hoodWidth+.043f*sin(pi*t)),mix(s.frontGlass-.031f,-car.halfLength+(wide?.139f:.021f),t));
            return p+up*.0011f;
        },40,.002f,Trim,coal);
        if(id==Mist||wedge){
            line(b,[&](float t){
                auto p=panel(side*(id==Mist?.418f:.439f),mix(s.frontGlass-.117f,-car.halfLength+.014f,t));
                return p;
            },38,id==Mist?.009f:.006f,id==Mist?Bright:Lacquer,id==Mist?chrome:paint);
        }
    }
    if(lite)return;
    for(float sign:signs){
        float z=sign<0?s.frontGlass-.024f:s.backGlass+.079f;
        line(b,[&](float t){return panel((t*2-1)*.843f,z);},28,.0027f,Trim,coal);
    }
}
void Heritage::shoes(){
    Batch& w=m.wheel;
    float r=car.radius,h=car.width*.5f;
    float rim=id==Mist?.193f:id==Seafoam?.192f:id==Garnet?.216f:.199f;
    int n=lite?19:54;
    auto roll=[&](float a,float b,float x,float y,int mat,vec3 c,bool close=false){
        w.rod(a*across,b*across,x,y,mat,c,n,close);
    };
    auto dot=[&](float x,float y,float t){return vec3(x,y*cos(t),y*sin(t));};
    // Revolve a tyre section. Keep a shared UV origin around the
    // circumference so the grooves continue between the shoulders.
    const vec2 section[]={{-1,rim*.95f/r},{-1,.76},{-1.018,.882},{-.97,.958},{-.89,.989},{-.757,1},{.757,1},{.89,.989},{.97,.958},{1.018,.882},{1,.76},{1,rim*.95f/r}};
    for(int j=0;j<11;++j){
        surface(w,n,1,j==5?Tread:Tire,rubber*(j==5?.759f:1.f),j<5?-across:across,[&](float t,float v){
            vec2 d=mix(section[j],section[j+1],v);
            return dot(d.x*h,d.y*r,t*tau);
        });
    }
    roll(-h*.96f,h*.911f,rim,rim,Alloy,coal,true);
    roll(h*.893f,h*1.058f,rim-.013f,rim,Alloy,chrome);
    arch(w,across*h*1.054f,across,rim-.004f,.008f,Bright,chrome,n,6);
    if(!lite)for(float band:{.024f,.069f})arch(w,across*(h*1.005f),across,rim+band,.0028f,Tire,rubber*1.2f,n,4);
    if(id==Mist){
        roll(h*1.075f,h*1.09f,rim+.036f,rim+.048f,Leather,vec3(.859f,.821f,.729f));
        roll(h*.967f,h*1.05f,rim-.003f,.153f,Alloy,chrome,true);
        for(int i=0;i<(lite?0:13);++i){
            float t=tau*i/13;
            w.ellipsoid(dot(h*1.066f,.171f,t),{.009f,.008f,.026f},Trim,coal,10,5,0,t);
        }
        arch(w,across*h*1.11f,across,.149f,.008f,Bright,chrome,n);
        w.ellipsoid(across*(h*1.009f),{.051f,.137f,.137f},Bright,chrome,n,tess(16));
        roll(h+.047f,h+.054f,.034f,.028f,Bright,chrome,true);
    }else if(id==Seafoam){
        roll(.88f*h,1.032f*h,rim-.006f,.134f,Alloy,chrome,true);
        for(int i=0;i<(lite?7:14);++i){
            float t=tau*i/(lite?7:14);
            auto q=dot(h*.974f,.154f,t);
            w.ellipsoid(q,{.008f,.027f,.017f},Trim,coal,tess(12),tess(6),0,t);
        }
        roll(1.032f*h,1.088f*h,.137f,.052f,Alloy,chrome,true);
        roll(1.084f*h,1.107f*h,.055f,.032f,Bright,chrome,true);
    }else if(id==Garnet){
        roll(.64f*h,1.024f*h,rim-.019f,rim-.015f,Alloy,rubber*1.46f);
        arch(w,across*h*1.037f,across,rim-.018f,.011f,Alloy,vec3(.265f),n);
        roll(.87f*h,h*1.094f,.074f,.059f,Alloy,vec3(.228f),true);
        for(int i=0;i<8;i++){
            float t=tau*i/8;
            auto p=dot(h*1.06f,.131f,t);
            w.ellipsoid(p,{.018f,.085f,.022f},Alloy,{.243,.23,.215},tess(14),tess(8),0,t);
        }
        roll(h*1.097f,h*1.152f,.037f,.026f,Alloy,chrome,true);
    }else{
        roll(.862f*h,1.066f*h,rim-.024f,rim-.018f,Bright,chrome*.771f);
        roll(.838f*h,1.436f*h,.055f,.043f,Alloy,chrome,true);
        for(int row=0;row<(lite?1:3);row++){
            int count=lite?17:27;
            for(int i=0;i<count;i++){
                float t=tau*(i+row*.3333f)/count;
                w.rod(dot(h*(row==0?.962f:1.233f),.048f,t),dot(h*(row==2?.956f:1.043f),rim-.018f,t+(row==1?-.433f:.533f)),.0028f,.0021f,Bright,chrome,5);
            }
        }
        for(int i=0;i<3;i++)w.rod(across*h*1.343f,dot(h*1.48f,.081f,i*tau/3),.018f,.012f,Bright,chrome,8,true);
        roll(h*1.432f,h*1.547f,.035f,.031f,Bright,chrome,true);
    }
    if(!lite){
        for(int i=0;i<4;i++){
            float a=tau*i/4+.7854f;
            if(id==Garnet||id==Seafoam){
                auto p=dot(h*(id==Garnet?1.076f:1.084f),id==Garnet?.047f:.067f,a);
                w.rod(p,p+across*.005f,.015f,.014f,Trim,coal,9,true);
                w.rod(p,p+across*.012f,.009f,.008f,Bright,chrome,6,true);
            }
        }
    }
}
} // namespace isle::coach
