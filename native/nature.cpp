#include "world.hpp"

namespace isle {
namespace {
struct Tree {
    Model& m;
    Random rnd;
    int lod;
    vec3 tint;
    void canopy(vec3 center,vec3 extent,int tex,int leaves,vec3 color,float basePower=.75f){
        for(int j=0;j<leaves;j++){
            float a=j*2.3999632f+rnd(-.33,.33);
            float h=rnd(-.49,.86);
            vec3 dir=ray(a,h,sqrt(1.f-h*h));
            vec3 p=center+dir*extent*rnd(.16,.68);
            vec3 across=ray(a+pi*.5f+rnd(-.24,.24),rnd(-.29,.29),1);
            vec3 dy=safe(mix(dir,up,rnd(.25,.86)),up);
            vec3 n=safe(dir*.62f+up*.74f);
            if(j%4==1)dy=safe(mix(dir,up,.12f));
            float dim=rnd(.78,1.16)*extent.x;
            vec3 col=tint*color*(rnd(.81,1.1)+h*.14f);
            m.leaf.card(p-dy*dim*.33f,p+dy*dim*1.04f,across*dim*1.62f,n,tex,col,basePower,{0,1},.22f);
        }
    }
    void broad(Form type){
        bool tall=type==Banyan,low=type==Canopy;
        int count=lod?5:11;
        float height=tall?18.1f:low?10.6f:14.6f;
        float radius=tall?.53f:low?.318f:.39f;
        float drift=rnd(-.3,.3);
        int style=low?1:0;
        vec3 top(0),last(0,-.54f,0);
        float tr=radius*1.36f;
        vec3 lean(rnd(-.122,.122),0,rnd(-.122,.122));
        int wood=type==Banyan?Bark:(type==Canopy?Pine:Bark);
        if(!lod){
            for(int i=0;i<8;i++){
                float a=i*2.39996f;
                vec3 p=ray(a,rnd(.45,1.64),.16f),q=ray(a+.15f,rnd(.035,.42),rnd(.5,1.32));
                m.solid.rod(p,q,radius*.56f,radius*.38f,wood,vec3(.71,.84,.63),6,false,1.47f);
                m.solid.rod(q,q+ray(a,-.68f,rnd(.2,.95)),radius*.4f,.04f,wood,vec3(.69,.73,.48),5,false,1.47f);
            }
        }
        for(int i=1;i<=count;i++){
            float t=i/float(count);
            top=lean*t*height+up*(t*height*.88f)+vec3(.26f*sin(8*t),0,.27f*sin(13*t));
            float w=mix(radius,.042f,t)*mix(1.23f,.88f,ramp(0,.32,t));
            m.solid.rod(last,top,tr,w,wood,mix(vec3(.65f,.75f,.54f),vec3(.91f,.92f,.84f),ramp(0,.36,t)),lod?5:10,false,1.88f,1-t);
            tr=w;last=top;
        }
        int boughs=lod?7:tall?14:11;
        for(int i=0;i<boughs;i++){
            float u=(i+.42f)/boughs;
            float t=mix(low?.20f:tall?.34f:.25f,.88f,u);
            vec3 p=lean*t*height+up*(t*height*.88f)+vec3(.26f*sin(8*t),0,.27f*sin(13*t));
            float angle=2.39996f*i+drift+rnd(-.14,.14);
            float r=(1.f-.52f*u)*height*(low?.35f:.29f)*rnd(.76,1.08);
            vec3 bend=p+ray(angle-.1f,rnd(.075,.12)*height,r*.47f);
            vec3 q=bend+ray(angle+.31f,rnd(.032,.103)*height,r*.58f);
            float width=(.13f-u*.075f)*height/12.f;
            if(lod)m.solid.rod(p,q,width,.038f,wood,vec3(.65),4);
            else{
                m.solid.rod(p,bend,width,.71f*width,wood,vec3(.79),7);
                m.solid.rod(bend,q,width*.74f,.029f,wood,vec3(.73),6);
            }
            float l=(low?1.57f:tall?2.2f:1.85f);
            float shade=.72f+.33f*u;
            if(lod){
                canopy(q,vec3(l*1.51f),4+style,5,vec3(shade));
            }else{
                for(int j=-1;j<=1;j++){
                    vec3 from=mix(bend,q,j==0?.9f:.58f);
                    vec3 to=q+ray(angle+j*1.63f,rnd(.16,.94)*l,rnd(.43,.99)*l);
                    m.solid.rod(from,to,.048f,.011f,wood,vec3(.78f),4);
                    canopy(to,vec3(l*.86f),style+2*rnd.index(2),5,vec3(shade));
                }
                canopy(q,vec3(l),4+style,4,vec3(shade*.93f));
                if(tall&&i%2==0){
                    vec3 prev=bend;
                    int n=rnd.index(7)+5;
                    for(int j=1;j<=n;++j){
                        vec3 next=bend+vec3(.093f*sin(1.4f*j),-.43f*j,.08f*cos(1.8f*j));
                        m.solid.rod(prev,next,.023f,.02f,Bark,vec3(.51,.7,.4),4);
                        if(j%2)m.leaf.card(prev,next-up*.61f,lateral(j)*.54f,up,15,vec3(.74f,.82f,.68f),.62f);
                        prev=next;
                    }
                }
            }
        }
        canopy(top,vec3(height*.18f),lod?4+style:style,lod?6:18,vec3(1.09f));
    }
    void conifer(bool spruce){
        float h=spruce?19.4f:15.6f;
        float w=spruce?.39f:.33f;
        vec3 top(.26f,h,0);
        m.solid.rod(vec3(0,-.54f,0),top,w,.024f,Pine,vec3(.77,.78,.76),lod?5:10,false,2.15f);
        int n=lod?29:73;
        for(int i=0;i<n;i++){
            float t=(i+.1f)/n;
            float f=(spruce?.14f:.21f)+t*(spruce?.86f:.79f);
            float a=i*2.39996f+rnd(-.24,.24);
            float len=(spruce?3.27f:3.65f)*(1.f-.83f*t)*rnd(.78,1.23);
            vec3 p=top*f;
            vec3 end=p+ray(a,len*(-.26f+.38f*t),len);
            if(!lod){
                m.solid.rod(p,end,.06f*(1.11f-t),.012f,Pine,vec3(.57f),4);
                if(i%3==0)m.solid.rod(p-up*1.93f,p+ray(a-.48f,-2.13f,len*.65f),.032f,.006f,Pine,vec3(.58f),4);
            }
            vec3 nrm=safe(ray(a,.83f,.62f));
            int layers=lod?2:4;
            for(int j=0;j<layers;j++){
                float k=(j+.21f)/layers;
                vec3 origin=mix(p,end,k*.76f);
                float axis=a+rnd(-.56,.56);
                vec3 tip=origin+ray(axis,len*(rnd(.13,.44)+t*.32f),len*(1-k*.69f));
                vec3 side=ray(axis+pi*.5f,rnd(-.66,.72)*len,len*(lod?1.58f:1.12f));
                m.leaf.card(origin,tip,side,nrm,6+rnd.index(2),vec3(.87,.9,1.13)*(.8f+.38f*t),.77f);
            }
        }
        m.leaf.card(top-up*1.24f,top+up,lateral(0)*1.3f,up,7,tint);
    }
    void palm(){
        vec3 p(0,-.56,0);
        for(int i=1;i<=12;i++){
            float t=i/12.f;
            vec3 next={t*(4.0-2*t),t*10.65f,sin(t*3.6f)*.49f};
            float r=.236f-.092f*t;
            m.solid.rod(p,next,r+.012f,r,Palm,vec3(1.17,1.10,.94),lod?6:10,false,1.42f);
            if(!lod)m.solid.rod(next,next+up*.056f,r+.021f,r+.006f,Pine,vec3(.7),10);
            p=next;
        }
        m.solid.ellipsoid(p,vec3(.41f,.62f,.41f),Palm,vec3(.72f,.81f,.54f));
        for(int j=0;j<(lod?13:23);j++){
            float t=j/(lod?13.f:23.f);
            float a=2.4f*j;
            float h=mix(-2.15f,4.68f,t);
            float length=(1.0f-abs(.61f-t)*.68f)*rnd(4.36,5.92);
            vec3 start=p+ray(a,t*.54f-.32f,.18f);
            vec3 prev=start;
            vec3 tone=t<.18f?vec3(.96,.68,.51):vec3(.8f+.29f*t,.8f+.33f*t,.89);
            int steps=lod?3:7;
            for(int i=1;i<=steps;i++){
                float u=float(i)/steps;
                vec3 q=start+ray(a+.08f*u,h*u-3.65f*u*u, length*u*(1.23f-.24f*u));
                vec3 side=ray(a+pi*.5f,.22f,1.96f);
                if(!lod)m.solid.rod(prev,q,.041f-.032f*u,.038f-.032f*u,Bamboo,tone,4);
                m.leaf.card(prev,q,side,safe(ray(a,u+.1f,.6f)),8,tone,.84f*u,{float(i-1)/steps,u},.84f*(i-1)/steps);
                prev=q;
            }
        }
        if(!lod)for(int i=0;i<9;i++)
            m.solid.ellipsoid(p+ray(i*2.4f,rnd(-.56,-.12),.37f),vec3(.12,.19,.12),Bark,vec3(.8,1.05,.52),7,5);
    }
    void under(Form t){
        int n=lod?4:9;
        if(t==Thorn||t==Young){
            bool young=t==Young;
            float h=young?3.4f:1.28f;
            if(!lod)m.solid.rod(vec3(0,-.1,0),up*h,.065f,.013f,Bark,vec3(.84),5);
            for(int i=0;i<n;i++){
                float a=i*2.4f;
                vec3 q=ray(a,rnd(.28,.91)*h,rnd(.28,.58)*h);
                if(!lod)m.solid.rod(up*(h*.2f),q,.032,.01,Bark,vec3(.75),4);
                canopy(q,vec3(h*(young?.36f:.56f)),(young?0:1)+rnd.index(2)*2,lod?1:3,vec3(1.04f),.28f);
            }
        }else if(t==Rush||t==Fan||t==Weed){
            int count=lod?5:t==Fan?13:9;
            for(int i=0;i<count;i++){
                float a=2.4f*i;
                float d=t==Fan?rnd(.48,1.18):rnd(.26,.73);
                float h=t==Fan?rnd(.61,1.54):t==Rush?rnd(.72,1.87):rnd(.36,.84);
                float w=t==Fan?rnd(.21,.46):t==Rush?rnd(.18,.32):rnd(.145,.35);
                int mat=t==Fan?9+rnd.index(2):t==Rush?13:14;
                vec3 prev=vec3(0,-.022,0);
                int seg=lod?1:3;
                for(int j=1;j<=seg;j++){
                    float u=j/float(seg);
                    vec3 p=ray(a,h*(1.37f*u-.81f*u*u),d*u);
                    vec3 n=safe(ray(a,u+.42f,.67f));
                    m.leaf.card(prev,p,ray(a+pi*.5f,.073f,w),n,mat,vec3(.87f,.93f,.82f)*(.64f+u*.47f),
                       .37f*u,{float(j-1)/seg,u},.37f*(j-1)/seg);
                    prev=p;
                }
            }
        }else if(t==Branch){
            m.solid.rod({-.33f,.01f,.06f},{.31f,.024f,-.04f},.018,.011,Beam,vec3(.86),5);
            m.solid.rod({-.12f,.018f,.017f},{.19f,.06f,.16f},.013,.004,Bark,vec3(.7),4);
        }else if(t==LeafFall){
            for(int i=0;i<10;i++){
                float a=rnd(0,tau);
                vec3 p=ray(rnd(0,tau),.02f,rnd(0,.34));
                m.leaf.card(p,p+ray(a,.017,rnd(.09,.22)),ray(a+pi*.5f,.01f,.094f),up,13,vec3(1.56f,.88f,.64f),0);
            }
        }else{
            for(int i=0;i<(lod?2:3);i++){
                float a=i*pi/3.f;
                vec3 p=ray(a,-.055,.065);
                m.leaf.card(p,p+ray(a+pi*.5f,rnd(.36,.71),.16),ray(a,0,rnd(.51,1.02)),safe(ray(a,.9f,.28)),t==Dry?12:11,vec3(.94f,.97f,.96f),.37f);
            }
        }
    }
    void rock(Form type){
        int s=type==Rock?Crag:type==Outcrop?Granite:Moss;
        int seg=lod?6:10, rings=lod?4:6;
        float start=rnd(0,1);
        float phase=rnd(0,tau);
        vector<vec3> v;
        for(int j=0;j<=rings;j++)for(int i=0;i<seg;i++){
            float a=i*tau/seg+phase+sin(float(j))*.28f;
            float t=j*pi/rings-pi*.5f;
            vec3 p=ray(a,sin(t),cos(t));
            p=sign(p)*pow(abs(p),vec3(.77f));
            float variation=1+sin(p.x*3+p.y*2.3f+p.z*5)*.098f;
            p*=variation;
            if(j&&j<rings)p+=rnd.jitter(.121f);
            p.y+=p.x*.116f-p.z*.087f;
            v.push_back(p);
        }
        auto face=[&](vec3 a,vec3 b,vec3 c){
            vec3 n=safe(cross(b-a,c-a));
            if(dot(n,a)<0)n=-n;
            vec3 an=abs(n);
            auto put=[&](vec3 p){
                vec2 uv=an.y>max(an.x,an.z)?vec2(p.x,p.z):an.x>an.z?vec2(p.z,-p.y):vec2(p.x,-p.y);
                vec3 tint=mix(vec3(.52f,.57f,.55f),vec3(.96f),ramp(-.6,.51,p.y));
                return m.solid.put(p,safe(mix(n,p,.27f)),uv*.83f+start,s,tint);
            };
            uint32_t k=put(a);put(b);put(c);m.solid.tri(k,k+1,k+2);
        };
        for(int j=1;j<=rings;j++)for(int i=0;i<seg;i++){
            int k=i+j*seg,l=(i+1)%seg+j*seg;
            if(j>1)face(v[k-seg],v[k],v[l-seg]);
            if(j<rings)face(v[k],v[l],v[l-seg]);
        }
    }
};
}
Model makeNatural(Form type,int lod){
    Model m;
    Tree t{m,Random(364035+type*193804),lod,vec3(1)};
    if(type<=Banyan)t.broad(type);
    else if(type==Spruce||type==Fir)t.conifer(type==Spruce);
    else if(type==Coconut)t.palm();
    else if(type>=Rock&&type<=Shale)t.rock(type);
    else if(type==Log){
        m.solid.rod({-2.44f,.01f,0},{2.3f,.12f,.21f},.32f,.23f,Bark,vec3(1.08f),10,true,1.61f);
        for(int i=0;i<5;i++)m.solid.rod({i-.2f-2,.09f,0},{i-1.8f,.41f,.55f*sin(i*1.73f)},.12,.055,Pine,vec3(.97f),5,true);
    }else t.under(type);
    return m;
}
} // namespace isle
