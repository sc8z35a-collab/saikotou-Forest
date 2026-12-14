#include "world.hpp"

namespace isle {
namespace {
void loop(Batch& b,vec3 center,vec3 x,vec3 z,float r,int mat,vec3 tint,int count=20,bool markings=false){
    vec3 prev=center+x;
    for(int i=1;i<=count;i++){
        vec3 p=center+x*cos(i*tau/count)+z*sin(i*tau/count);
        bool band=markings&&i%(count/4)<2;
        b.rod(prev,p,r,r,band?Pale:mat,band?vec3(1.23):tint,7);
        prev=p;
    }
}
}
Model makeShip(){
    // A clinker-built skiff run up on the sand, heeled over with a broken stern.
    Model out;
    Batch hull;
    Random rnd(659120);
    auto point=[](float u,float layer,float side){
        float a=-3.72f+u*7.58f;
        float breadth=.38f+.92f*pow(max(.001f,sin(pi*u)),.59f);
        breadth*=1.f-.64f*smoothstep(.86f,1.0f,u);
        float rise=.49f*pow(abs(2.f*u-1),2.33f);
        return vec3(a,rise+1.16f*layer,side*breadth*(.34f+.71f*sqrt(layer)));
    };
    for(float side:{-1.f,1.f}){
        for(int j=0;j<9;j++)for(int k=0;k<17;k++){
            if((k==0&&j>4)||(k==1&&j>6)||(side==-1&&k>=1&&k<=4&&j>3&&j+k<11))continue;
            vec3 a=point(k/17.f,j/9.f,side),b=point((k+1)/17.f,j/9.f,side);
            vec3 c=point((k+1)/17.f,(j+1)/9.f,side),d=point(k/17.f,(j+1)/9.f,side);
            if(k<5&&j>=4){
                a+=rnd.jitter(.051f);
                b+=rnd.jitter(.056f);
            }
            int s=j<2?RedPaint:j<=6?OldPaint:j==7?Faded:OldPaint;
            vec3 n=safe(cross(b-a,d-a))*side;
            hull.quad(a,b,c,d,s,vec3(rnd(.81f,1.15f)),{.31f,.14f},{k*.31f,.13f*j},n);
            hull.quad(b-n*.042f,a-n*.042f,d-n*.042f,c-n*.042f,OldWood,vec3(.79f),{.39f,.139f},{k*.39f,j*.139f},-n);
            hull.beam(c,d,.016f,.027f,s,vec3(.71));
            if(j==8)hull.beam(c,d,.09f,.118f,Faded,vec3(.79f));
            if(k%2==0&&j<8)hull.beam(a-n*.071f,d-n*.071f,.071f,.081f,Beam,vec3(.65f));
        }
        hull.beam(point(.02f,.04f,side),point(.98f,.04f,side),.09,.14,Beam);
    }
    for(int i=0;i<10;i++)hull.box({.05,.32,(i-4.5f)*.15f},{5.56,.08,.147},Floor,vec3(.74f));
    for(float u:{.34f,.56f,.78f}){
        vec3 a=point(u,.69f,-1),b=point(u,.69f,1);
        hull.beam(a,b,.117f,.44f,Planks,vec3(.87f));
    }
    hull.beam({3.77,.34,0},{3.95,1.96,0},.22,.22,Pier);
    hull.rod({-.11,.11,.01},{-.22,2.81,.21},.101,.078,Beam,vec3(.83),10,true,1.53f);
    hull.rod({-.22,2.71,.204},{-.39,3.12,.26},.051,.012,Faded,vec3(.72),5);
    hull.rod({-.23,2.73,.17},{2.52,1.05,1.8},.077,.063,Faded,vec3(.91),8,true);
    for(int i=0;i<6;i++)loop(hull,{-.19f,1.72f+i*.037f,.147f},{.116,0,0},{0,0,.116},.021,Cord,vec3(.86),12);
    for(int line=0;line<3;line++){
        vec3 from(-.22,2.56,.21),to=line==0?vec3(3.78,1.69,0):line==1?vec3(-2.83,1.28,-.56):vec3(1.4,1.16,-1.32);
        vec3 prev=from;
        for(int i=1;i<=15;i++){
            float t=i/15.f;
            vec3 q=mix(from,to,t)-up*(sin(pi*t)*(.43f+.12f*line));
            hull.rod(prev,q,.018f,.018f,Cord,vec3(.7f),5);
            prev=q;
        }
    }
    // Torn sail folded across the rail. Narrow red edge tape catches the light.
    auto sail=[](float t,float v){
        return vec3(-.18f+.99f*t+2.11f*v*t,2.65f-t*(1.96f-.54f*v)+.097f*sin(v*26.f)*t,
          .27f+t*(1.73f-.94f*v)+.058f*sin(v*25.f+t*5.f));
    };
    for(int j=0;j<11;j++)for(int i=0;i<17;i++){
        if(j>8&&(i==6||i==5||i==13))continue;
        float t=j/11.f,u=i/17.f;
        hull.quad(sail(t+.09f,u),sail(t+.09f,u+.059f),sail(t,u+.059f),sail(t,u),
                  i<2||j==9?RedPaint:Pale,vec3(.95,.92,.87),{.08,.11},{u,t},safe(vec3(-.33,1,.6)));
    }
    loop(hull,{1.22,1.03,-1.336},{.39,0,0},{0,.39,-.05},.106,RedPaint,{1.53,.62,.34},28,true);
    mat3 transform=mat3(rotate(rotate(rotate(mat4(1),-wreckYaw,up),.275f,vec3(1,0,0)),-.089f,vec3(0,0,1)));
    out.solid.append(hull,lift(wreck,.14f),transform);
    for(int i=0;i<12;i++){
        vec3 p=lift(wreck,.23f)+vec3(rnd(-5.6f,2.7f),rnd(-.09,.041),rnd(-1.94,1.9));
        out.solid.box(p,{rnd(.4f,2.34f),.094f,rnd(.081,.26)},i%2?OldPaint:Pier,vec3(.83f),1.32f,rnd(-1.5,1.4));
    }
    for(int i=0;i<3;i++){
        vec3 p=lift(wreck+crateOffset(i),.55f);
        float a=crateYaw(i);
        out.solid.box(p,{.96f,.71f,.73f},Floor,vec3(.77),1.26f,a);
        for(float s:{-1.f,1.f})out.solid.box(p+lateral(a)*.34f*s,{.093,.743,.762},i==2?Metal:OldWood,vec3(.83),1.2f,a);
    }
    loop(out.solid,lift(wreck,.46f)+vec3(-4.1f,0,-2.18f),{.41,0,0},{0,-.07,.41},.114f,RedPaint,{1.53,.52,.29},32,true);
    return out;
}
Model makeGoods(Form type,int lod){
    Model m;auto& b=m.solid;Random rnd(type+673);
    switch(type){
    case Nut:
        b.ellipsoid({0,.015,0},{.174,.156,.164},Bark,{1.25,1.17,.62},12,8,.1,.42);
        b.ellipsoid({0,.05,0},{.143,.136,.14},Canvas,{1.15,1.1,.54},9,6);
        for(int j=0;j<3;j++)b.ellipsoid({(j-1)*.031f,.138,.08f},{.016,.015,.023},Char,vec3(.48),6,3);
        break;
    case Berries:
        for(int i=0;i<13;i++){
            vec3 p=ray(i*2.4f,rnd(-.11,.15),rnd(.18,.54));
            b.rod({0,-.21f,0},p,.016,.008,Beam,vec3(.67),4);
            for(int j=0;j<5;j++){
                float radius=rnd(.025,.046);
                vec3 center=p+rnd.jitter(.057);
                if(!lod)b.ellipsoid(center,vec3(radius),RedPaint,{1.54,.43,.34},6,4);
                else if(!j)b.ellipsoid(p,vec3(.071),RedPaint,{1.54,.43,.34},4,3);
            }
        }
        break;
    case Kindling:
        for(int i=0;i<8;i++)b.rod({rnd(-.22,-.44),rnd(0,.055),rnd(-.156,.166)},
            {rnd(.24,.49),rnd(0,.125),rnd(-.18,.19)},rnd(.019,.05),.024,i%3?Bark:Beam,vec3(.97),6,true);
        break;
    case PalmBundle:
        for(int i=0;i<4;i++){
            vec3 a(-.74f,.025f*i,.057f*i-.094f);
            vec3 d=ray(i*.19f-.28f,.0f,1.5f+.23f*sin(2.f*i));
            vec3 v=cross(up,d)*.28f;
            vec3 prev=a;
            for(int j=1;j<=4;j++){
                float t=j*.25f;
                vec3 q=a+t*d+up*(.125f*sin(t*pi));
                b.rod(prev,q,.023f-.015f*t,.017f-.012f*t,Bamboo,vec3(1.12f),5);
                m.leaf.card(prev,q,v,up,8,i==1?vec3(1.37f,1.04f,.62f):vec3(.89f,.91f,.61f),.21f,{t-.25f,t},.12f);
                prev=q;
            }
        }
        break;
    case Flint:
        for(int i=0;i<5;i++)
            b.ellipsoid(ray(i*2.4f,.006f,rnd(.051,.173)),{rnd(.087,.147),.083,.096},i%2?Crag:Granite,vec3(1.11),6,4);
        break;
    case Fungus:
        for(int i=0;i<5;i++){
            vec3 p=ray(2.4f*i,0,rnd(.06,.22));
            float h=rnd(.102,.198);
            b.rod(p,p+up*h,.029,.019,Pale,vec3(.93),7,true);
            b.ellipsoid(p+up*h,{.091,.053,.091},Floor,{1.24,.84,.43},10,5);
        }
        break;
    case Flask:
        b.ellipsoid({0,.142,0},{.102,.146,.064},OldPaint,{.76,1.11,1.13},12,8);
        b.box({0,.124,0},{.173,.154,.132},Canvas,vec3(1.08,.99,.81),.69);
        b.box({0,.13,0},{.031,.173,.138},Hide,vec3(.86),.68);
        b.rod({0,.236,0},{0,.316,0},.036,.038,Metal,vec3(.9),10,true);
        b.rod({0,.296,0},{0,.335,0},.044,.045,Faded,vec3(1.2),10,true);
        break;
    case Ration:
        b.rod({0,0,0},{0,.161,0},.081,.081,RedPaint,vec3(1.37,.85,.65),12,true,.48);
        for(float h:{.008f,.06f,.095f,.157f})
            b.rod(up*h,up*(h+.009f),.084,.084,h<.05||h>.12?Metal:Pale,vec3(1.16),12,true);
        break;
    case Shellfish:
        for(int i=0;i<8;i++){
            vec3 p=ray(i*2.4f,.026f,rnd(.02,.17));
            b.ellipsoid(p,{.049,.033,.083},i%3?Crag:Pale,vec3(.97,1.03,1.14),8,5,i*1.7f);
        }break;
    case FireRing:
        for(int i=0;i<12;i++){
            vec3 q=ray(i*tau/12,.04,.46);
            b.ellipsoid(q,{.16f,rnd(.09,.16),.157f},Granite,vec3(.73),7,5);
        }
        for(int i=0;i<8;i++)b.rod(ray(i*2.4,.08,.35),ray(i*2.4+.66,.44,.05),.065,.041,Char,vec3(.73),7,true);
        break;
    default:break;
    }
    return m;
}
} // namespace isle
