#include "actor.hpp"

namespace isle {
namespace {
mat3 roll(float a){return mat3(rotate(mat4(1),a,vec3(0,0,1)));}
mat3 pitch(float a){return mat3(rotate(mat4(1),a,vec3(1,0,0)));}
mat3 turn(float a){return mat3(rotate(mat4(1),-a,up));}
// Cylindrical sleeve meshes extend down the local Y axis.
mat3 along(mat3 base,vec3 down,float weight){
    vec3 y=safe(mix(base[1],-safe(down),weight));
    vec3 z=safe(cross(base[0],y),base[2]);
    return mat3(cross(y,z),y,z);
}
struct Ring {float y,w,d,z=0,x=0;};
const vec3 leather(.66,.62,.57),belt(.78,.81,.75),copper(1.19,.95,.60),stitch(.85,.76,.57);
const vec3 jacket(1.04,.99,.87),trousers(.76,.74,.66),skin(.66,.43,.32),hair(.225,.144,.106);
constexpr int plain=SolidColor;
// Elliptic garment panels. Slight helical ridges let grazing light catch folds.
void cloth(Batch& b,std::initializer_list<Ring> profile,int mat,vec3 tint,float fold=0,int steps=18,float tile=1.f){
    auto at=[&](int i)->const Ring&{return profile.begin()[clamp(i,0,int(profile.size())-1)];};
    for(int j=0;j<int(profile.size());++j){
        const Ring& p=at(j);float y=p.y;
        for(int i=0;i<=steps;++i){
            float u=float(i)/steps;
            float a=(u-.5f)*tau;
            float x=sin(a),z=-cos(a);
            float f=sin(y*104.f+3.f*sin(2*a+y*4.f))+.33f*sin(y*144.f-5*a);
            float delta=fold*f;
            vec3 pos(x*(p.w+delta)+p.x,p.y,z*(p.d+delta)+p.z);
            const Ring& r=at(j-1);const Ring& q=at(j+1);
            float dh=max(.0001f,q.y-r.y);
            float dy=-((q.w-r.w)*x*x+(q.d-r.d)*z*z+(q.z-r.z)*z+(q.x-r.x)*x)/dh;
            dy-=fold*49.f*cos(y*104.f+3.f*sin(2*a+y*4.f));
            vec3 n=safe(vec3(x*p.d/max(.001f,p.w),dy,z));
            float shade=(j&&j<int(profile.size())-1)?1.f:.85f;
            auto k=b.put(pos,n,{u*tile,.77f-y*tile},mat,tint*(shade+delta*7.f));
            if(j&&i)b.face(k-steps-2,k-1,k,k-steps-1);
        }
    }
}
void strap(Batch& b,std::initializer_list<vec3> path,float width,float d,int mat,vec3 color){
    auto p=path.begin();
    for(size_t i=1;i<path.size();i++)b.beam(p[i-1],p[i],width,d,mat,color,.53f);
}
void button(Batch& b,vec3 p,float r,vec3 color){
    b.ellipsoid(p,{r,r,.006f},Metal,color,7,4);
}
void buckle(Batch& b,vec3 p,float w,float h){
    for(float sign:{-1.f,1.f}){
        b.box(p+vec3(.5f*sign*w,0,0),{.006,h,.009},Metal,copper,.16);
        b.box(p+vec3(0,.5f*sign*h,0),{w,.006,.009},Metal,copper,.16);
    }
    b.box(p,{.005,h,.009},Metal,copper,.16);
}
}
void Actor::makeHead(){
    // Face UVs are projected onto a contoured skull, with local relief at the
    // nose, orbit, cheekbones and chin. Back and temples are covered by hair.
    struct Cross {float y,x,front,rear;};
    Cross shape[]={{-.119,.016,.071,-.039},{-.112,.032,.086,-.014},{-.097,.047,.091,.032},
       {-.081,.059,.09,.061},{-.07,.064,.093,.071},{-.06,.068,.089,.084},
       {-.05,.07,.089,.091},{-.041,.074,.09,.095},{-.031,.076,.091,.099},
       {-.018,.077,.092,.103},{-.008,.076,.09,.106},{.006,.076,.088,.109},
       {.02,.078,.096,.111},{.039,.08,.095,.113},{.067,.08,.087,.112},
       {.087,.075,.076,.108},{.108,.065,.063,.088},{.122,.044,.042,.063},{.129,.008,.019,.028}};
    int segments=48;
    auto point=[&](int j,int i){
        auto q=shape[clamp(j,0,int(std::size(shape))-1)];
        float a=(float(i)/segments-.5f)*tau;
        float x=q.x*sin(a),z=mix(q.rear,-q.front,cos(a)*.5f+.5f);
        float bridge=.021f*exp(-square(x/.012f)-square((q.y+.038f)/.021f))+.011f*exp(-square(x/.008f)-square((q.y+.011f)/.031f));
        float cheeks=.009f*exp(-square((abs(x)-.043f)/.019f)-square((q.y+.024f)/.015f));
        float eyes=.006f*exp(-square((abs(x)-.03f)/.018f)-square(q.y/.009f));
        z-=(bridge+cheeks-eyes)*ramp(.2,1,cos(a));
        return vec3(x,q.y,z);
    };
    for(int j=0;j<int(std::size(shape));j++)for(int i=0;i<=segments;i++){
        vec3 p=point(j,i);
        vec3 n=safe(cross(point(j+1,i)-point(j-1,i),point(j,i+1)-point(j,i-1)));
        vec2 uv((267.f-p.x*1470.f)/512.f,(265.f-p.y*1536.f)/512.f);
        uint32_t k=head.put(p,n,uv,Portrait,vec3(1.19f,1.18f,1.18f));
        if(i&&j)head.face(k-segments-2,k-1,k,k-segments-1);
    }
    for(float s:{-1.f,1.f})head.ellipsoid({s*.078f,-.029f,.011f},{.013,.031,.017},plain,skin,9,6);
    Random rnd(2830621);
    // Parted damp hair, with clumps following the skull into the nape.
    for(int j=0;j<=12;j++)for(int i=0;i<=32;i++){
        float a=(i/32.f-.5f)*tau;
        float end=1.06f+1.51f*smoothstep(.38f,2.57f,abs(a))+.16f*sin(a*2.31f);
        float v=j/12.f;
        float t=v*end;
        vec3 n={sin(t)*sin(a),cos(t),-sin(t)*cos(a)};
        vec3 p=vec3(.094,.139,.121)*n+vec3(0,.007,.014f);
        if(n.y<0)p.z+=.018f;
        auto k=head.put(p,n,{i*.152f,v},Hide,vec3(.47,.41,.39));
        if(i&&j)head.face(k-34,k-1,k,k-33);
    }
    for(int s:{-1,1})for(int i=0;i<46;i++){
        float t=i/46.f;
        vec3 tint=hair*rnd(.38f,1.09f);
        float dx=rnd(-.005,.005);
        float f=rnd(-.006,.006);
        vec3 a(-.019f+dx,.099f+.038f*t,-.078f+.086f*t);
        vec3 b(s*(.043f+.026f*t),.087f+.037f*t,-.078f+.111f*t);
        vec3 c(s*(.088f+f),.031f+.044f*t,-.031f+.09f*t);
        vec3 d(s*(.078f+f),-.029f+.050f*t,.052f+.061f*t);
        vec3 e(s*(.037f+f),-.104f+.044f*t,.1f);
        vec3 last=a;
        for(int j=1;j<=10;j++){
            float u=j*.1f;
            vec3 p=mix(mix(mix(mix(a,b,u),mix(b,c,u),u),mix(mix(b,c,u),mix(c,d,u),u),u),
                       mix(mix(mix(b,c,u),mix(c,d,u),u),mix(mix(c,d,u),mix(d,e,u),u),u),u);
            p+=vec3(s*.015f,.031f,0)*sin(pi*u);
            p+=vec3(0,0,.029f)*sin(t*pi*.94f);
            float radius=(i%4==0?.0065f:.0037f)*(1.f-.44f*u);
            head.rod(last,p,radius,radius*.9f,plain,tint,i%4==0?5:4);
            last=p;
        }
    }
    for(float side:{-1.f,1.f})for(int i=0;i<9;i++){
        vec3 p={side*.077f,.054f,rnd(-.069,-.039)};
        float n=rnd(.126f,.213f);
        for(int j=0;j<7;j++){
            vec3 q=p+vec3(.005f*cos(i+.83f*j),-n/7,.009f*sin(i+1.27f*j));
            head.rod(p,q,.0043f-.00053f*j,.0038f-.00052f*j,plain,hair*rnd(.51f,.94f),4);
            p=q;
        }
    }
    head.ellipsoid({.006f,-.054f,.089f},{.083,.067,.061},Hide,vec3(.42,.37,.34),15,9);
    for(int i=0;i<15;i++){
        float t=i/15.f;
        vec3 p(.011f*sin(i*2.66f),-.021f*i,.045f*t);
        float size=.038f-.018f*t;
        tail.ellipsoid(p,{size,.033,size*.92f},Hide,vec3(.51,.46,.41),8,5,0,.22f,sin(i*2.66f)*.61f);
        if(i%7==0)tail.rod(p-up*.007f,p+up*.006f,size*1.12f,size*1.09f,Canvas,vec3(.63f),10);
    }
    for(int i=0;i<27;i++){
        vec3 p={rnd(-.014,.014),-.287f,rnd(.029,.056)};
        tail.rod(p,p+vec3(rnd(-.022,.022),rnd(-.105,-.037),rnd(.006,.044)),.004f,.0004f,plain,hair*rnd(.45f,.89f),4);
    }
}
void Actor::makeBody(){
    cloth(pelvis,{{-.091,.158,.086},{-.045,.172,.112},{.039,.16,.108},{.115,.142,.097}},Canvas,trousers,.0029f);
    cloth(pelvis,{{.016,.159,.113},{.025,.175,.12},{.072,.169,.113},{.079,.155,.11}},Hide,belt,.0001f,24);
    for(int i=0;i<9;i++){
        float a=tau*i/9;
        vec3 p(.17f*sin(a),.046f,.113f*cos(a));
        pelvis.box(p,{.029,.075,.022},Canvas,trousers,.51,-a);
    }
    buckle(pelvis,{0,.049f,-.128f},.07,.049);
    cloth(torso,{{.024,.164,.112},{.043,.188,.13},{.067,.183,.122},{.119,.171,.121},
        {.154,.154,.109},{.194,.157,.116},{.229,.165,.121,-.002},{.27,.17,.136,-.009},
        {.321,.182,.14,-.013},{.354,.19,.139,-.014},{.406,.197,.123,-.009},
        {.455,.198,.116,-.004},{.478,.179,.101},{.49,.124,.085},{.51,.068,.065}},Canvas,jacket,.0042f,24,1.54f);
    for(float s:{-1.f,1.f}){
        torso.box({.101f*s,.313f,-.139f},{.115,.13,.028},Canvas,jacket*.84f,.55f,s*.28);
        torso.box({.101f*s,.357f,-.158f},{.121,.039,.013},Canvas,jacket*1.08f,.47f,s*.28);
        button(torso,{.101f*s,.352f,-.166f},.007,belt);
        strap(torso,{{s*.115f,.122f,.091f},{s*.176f,.265f,.083f},{s*.161f,.442f,.093f},{s*.134f,.486f,.067f},
            {s*.117f,.498f,-.01f},{s*.124f,.46f,-.116f},{s*.156f,.298f,-.132f},{s*.161f,.184f,-.067f},{s*.156f,.166f,.104f}},.043,.042,Hide,leather);
        for(int i=0;i<12;i++){
            float y=.145f+.022f*i;
            float z=-.126f-.032f*sin(pi*(y-.115f)/.32f);
            torso.box({s*.018f,y,z},{.009,.022,.016},Hide,stitch,.6);
        }
        buckle(torso,{s*.146f,.376f,-.145f},.042f,.035f);
        torso.ellipsoid({s*.164f,.063f,-.031f},{.059,.079,.073},Hide,leather,10,6);
        button(torso,{s*.171f,.071f,-.104f},.008,copper);
    }
    strap(torso,{{-.167f,.073f,.029f},{-.141f,.123f,-.092f},{-.062f,.211f,-.146f},{.062f,.343f,-.176f},{.136f,.472f,-.115f},{.139f,.499f,.047f}},.041f,.019f,Hide,vec3(.93));
    torso.rod({0,.403f,0},{0,.653f,-.029f},.066f,.058f,plain,skin,18,true);
    for(int i=0;i<6;i++){
        float w=.147f-.009f*i;
        torso.ellipsoid({0,.456f+.021f*i,-.022f},{w,.058f,w*.97f},i%2?Weave:Canvas,i%2?vec3(.48,.44,.39):vec3(.78f,.74f,.69f),17,7,.07,-.19f+.071f*i,.21f*sin(i*1.87f));
    }
    // Canvas pack, rolled tarp, leather keepers, canteen and lashings.
    cloth(torso,{{.066,.105,.052,.184},{.096,.158,.089,.177},{.151,.173,.106,.174},
        {.246,.166,.112,.181},{.342,.157,.089,.181},{.401,.14,.084,.18},{.437,.108,.058,.179},
        {.454,.006,.009,.174}},Hide,vec3(1.11f,1.11f,1.f),.0023f,20,1.25f);
    torso.ellipsoid({0,.356,.208},{.159,.097,.104},Canvas,vec3(.84,.79,.73),18,9);
    torso.box({0,.295f,.285f},{.276,.123,.044},Canvas,vec3(.84,.82,.78),.77);
    torso.rod({-.192,.426,.215},{.191,.426,.215},.061f,.066f,Weave,vec3(.65,.68,.63),16,true,.44f);
    for(float s:{-1.f,1.f}){
        float x=s*.093f;
        torso.box({x,.194f,.278f},{.134f,.132f,.08f},Hide,vec3(.95,.91,.85),.43f);
        torso.box({x,.236f,.323f},{.128f,.042f,.013f},Canvas,vec3(.84,.85,.77),.51f);
        button(torso,{x,.225f,.333f},.011f,copper);
        strap(torso,{{x,.092f,.232f},{x,.141f,.306f},{x,.228f,.335f},{x,.304f,.322f},{x,.399f,.30f},
              {x,.46f,.277f},{x,.483f,.226f},{x,.474f,.147f}},.026f,.014f,Hide,vec3(.74));
        buckle(torso,{x,.272f,.333f},.039,.036);
        torso.rod({x-.018f,.426f,.215f},{x+.018f,.426f,.215f},.068f,.068f,Hide,leather,14);
    }
    for(int i=0;i<6;i++){
        vec3 old;
        for(int j=0;j<=20;j++){
            float a=tau*j/20;
            vec3 p(-.176f-.009f*i,.255f+.126f*sin(a),.176f+.051f*cos(a));
            if(j)torso.rod(old,p,.006,.006,Cord,vec3(.88),4);
            old=p;
        }
    }
    torso.ellipsoid({.177f,.176f,.161f},{.059,.104,.072},Metal,vec3(1.21,1.17,1.03),12,8);
    torso.rod({.18,.259,.16},{.18,.306,.16},.028,.026,Metal,vec3(.59),10,true);
    torso.box({.179,.177,.161},{.12,.063,.128},Canvas,belt,.52);
    light.rod({0,-.17,0},{0,-.086,0},.047,.059,Metal,vec3(.81),9,true);
    light.rod({0,-.09,0},{0,.045,0},.052,.046,Emission,{1.56,1.25,.73},10,true);
    light.rod({0,.042,0},{0,.078,0},.066,.044,Metal,copper,10,true);
}
void Actor::makeLimb(int index){
    auto& limb=side[index];float s=index?1.f:-1.f;
    Batch &th=limb.thigh, &sh=limb.shin, &ft=limb.foot;
    cloth(th,{{-.46,.055,.061},{-.43,.069,.078},{-.404,.073,.075},
      {-.365,.071,.079},{-.307,.075,.083},{-.262,.083,.09},{-.19,.094,.098},
      {-.11,.096,.104},{-.035,.094,.108},{.029,.086,.097},{.052,.046,.069}},Canvas,trousers,.0037,16,1.37);
    th.box({s*.088f,-.201f,.005f},{.052,.168,.153},Canvas,trousers*.96f,.62);
    th.box({s*.117f,-.15f,.004f},{.013,.058,.157},Canvas,trousers*1.1f,.47);
    for(float z:{-.046f,.049f})th.ellipsoid({s*.127f,-.165f,z},vec3(.008),Metal,belt,6,4);
    for(float y:{-.119f,-.291f})th.rod({0,y-.011f,0},{0,y+.011f,0},.099f,.1f,Hide,leather,13);
    cloth(sh,{{-.439,.048,.049},{-.383,.052,.061},{-.3,.054,.064},{-.25,.07,.07,.011},
        {-.174,.078,.084,.017},{-.103,.072,.08,.015},{-.057,.065,.067},{.002,.072,.073},{.027,.05,.051}},Canvas,trousers,.0031,15,1.31);
    cloth(sh,{{-.462,.06,.08,-.013},{-.409,.068,.077},{-.373,.065,.076},
        {-.318,.067,.078},{-.282,.074,.081},{-.259,.078,.088},{-.244,.072,.081}},Hide,leather,.0024f,15);
    for(int i=0;i<6;i++){
        float y=-.398f+.024f*i;
        sh.rod({-.029f,y,-.072f},{.031f,y+.019f,-.077f},.0041,.0041,Cord,stitch,4);
        sh.rod({.029f,y,-.072f},{-.031f,y+.019f,-.077f},.0041,.0041,Cord,stitch,4);
    }
    ft.ellipsoid({0,-.031,-.057},{.075,.079,.164},Hide,leather,14,7,0,-.097);
    ft.ellipsoid({0,-.059,-.144},{.077,.049,.091},Hide,vec3(.56,.49,.41),14,6);
    ft.ellipsoid({0,-.086,-.061},{.082,.027,.177},Char,vec3(.54),14,5);
    ft.box({0,-.093,.037},{.137,.046,.112},Char,leather,.74);
    Batch &ua=limb.upper,&fa=limb.lower,&ha=limb.hand;
    cloth(ua,{{-.34,.048,.051},{-.311,.062,.063},{-.278,.066,.066},
      {-.247,.061,.068},{-.205,.071,.069},{-.157,.07,.075},{-.096,.079,.081},
      {-.043,.079,.087},{.002,.079,.086},{.039,.069,.079},{.062,.046,.056},{.073,.009,.014}},Canvas,jacket,.0051,16,1.31);
    ua.box({s*.068f,-.112f,.012f},{.03,.111,.108},Canvas,jacket*.88f,.48);
    ua.box({s*.085f,-.086f,.012f},{.009,.035,.111},Canvas,jacket,.75);
    ua.ellipsoid({s*.092f,-.094f,.014f},vec3(.008),Metal,copper,6,4);
    cloth(fa,{{-.26,.046,.049},{-.236,.052,.052},{-.182,.054,.058},{-.142,.062,.065},
            {-.102,.067,.067},{-.06,.075,.069},{-.018,.064,.064},{.024,.057,.058},{.044,.03,.025}},Canvas,jacket,.0048,16,1.22);
    fa.rod({0,-.258,0},{0,-.201,0},.056,.053,Hide,belt,12,true);
    ha.ellipsoid({0,-.041,0},{.036,.074,.052},Hide,leather,11,7);
    ha.rod({0,-.039,0},{0,.024,0},.04,.042,Hide,leather,11);
    for(int i=0;i<4;i++){
        vec3 p(0,-.079,-.035f+i*.023f),q(-s*.012f,-.118f,-.035f+i*.023f);
        ha.rod(p,q,.014,.012,Hide,belt,6,true);
        ha.rod(q,q+vec3(-s*.021f,-.033f+.004f*i,.005f),.0117,.0082,plain,skin,6,true);
        ha.ellipsoid(q+vec3(-s*.021f,-.031f+.004f*i,.005f),vec3(.009),plain,skin,6,4);
    }
    ha.rod({-s*.013f,-.032f,-.03f},{-s*.039f,-.073f,-.063f},.021,.016,Hide,belt,7);
    ha.rod({-s*.039f,-.073f,-.063f},{-s*.048f,-.101f,-.054f},.015,.011,plain,skin,6,true);
}
void Actor::create(){
    makeBody();makeHead();makeLimb(0);makeLimb(1);
}
vec3 Actor::draw(const Pose& pose,Model& out)const{
    Batch& b=out.solid;b.clear();out.leaf.clear();
    const float t=pose.clock,a=pose.cycle,run=ramp(2,5.7,pose.speed);
    const float go=ramp(0,.88f,pose.speed),air=pose.air,swim=pose.swim,down=pose.prone;
    float motion=go*(1.f-air)*(1.f-swim)*(1.f-down);
    float reach=pose.reach, sip=pose.sip;
    mat3 facing=turn(pose.yaw);
    float breathe=sin(t*2.31f)*(.01f+pose.sick*.029f);
    float height=.919f-(.032f+.031f*run)*motion+motion*.024f*cos(a*2-.73f)-reach*.325f+swim*.177f;
    // Push off the sand, gather the knees, bring the right foot forward,
    // transfer weight to it, then straighten the legs and raise the head.
    float rise=1.f-down;
    float kneel=ramp(.04f,.44f,rise),stand=ramp(.55f,1.f,rise);
    height=mix(.208f+.288f*kneel,height,stand);
    height-=.446f*pose.crouch;
    vec3 hip=pose.feet+facing*vec3(sin(a)*.023f*motion+.041f*sin(rise*tau),height,
                                  -.132f*down+.219f*kneel*(1.f-stand));
    float couch=mix(1.37f,.91f,kneel)*(1.f-.40f*ramp(.36f,.56f,rise))*(1.f-stand);
    mat3 rest=pitch(-couch-.92f*swim)*roll(.19f*(1.f-kneel));
    mat3 hips=facing*rest*turn(.112f*cos(a)*motion);
    float lean=-.041f-.076f*motion-.16f*run-.59f*reach-.397f*pose.crouch-.074f*pose.sick+breathe;
    mat3 body=facing*rest*turn(-.139f*cos(a)*motion+.48f*pose.torsoTurn)*pitch(lean)*roll(.031f*sin(a)*motion+.067f*reach);
    b.append(pelvis,hip,hips);
    b.append(torso,hip,body);
    vec3 pivot=hip+body*vec3(0,.671f,-.028);
    mat3 skull=body*turn(.04f*sin(t*.76f)+pose.headTurn-.57f*(1.f-kneel))*pitch(pose.headTilt-lean*.69f+.27f*sip+.53f*swim-.09f*reach+.29f*down+.027f*sin(t*1.82f));
    b.append(head,pivot,skull);
    vec3 nape=pivot+skull*vec3(.005f,-.063f,.131f);
    float loose=ramp(.23f,1.33f,couch+.92f*swim);
    b.append(tail,nape,body*roll(.685f+.21f*sin(a+.47f)*motion+.06f*sin(t*2.11f)+loose*.33f)*
                       pitch(-.87f+loose*1.84f+.122f*motion*sin(a)));
    vec3 lampPoint(0);
    for(int i=0;i<2;i++){
        float s=i?1.f:-1.f;
        const auto& l=side[i];
        float footAngle=a+i*pi;
        float swing=cos(footAngle),step=max(0.f,-sin(footAngle));
        vec3 socket=hip+hips*vec3(s*.095f,0,0);
        float stride=.30f+.15f*run;
        float z=-stride*swing*motion+.033f*s;
        float drop=max(.19f,height-.114f-step*(.149f+.221f*run)*motion-pose.stepY[i]);
        float flex=acos(clamp(sqrt(z*z+drop*drop)/.863f,.081f,1.f));
        float k=atan(-z,drop);
        float thighAngle=k+flex,shinAngle=k-flex;
        thighAngle=mix(thighAngle,.48f+.37f*s,air);
        shinAngle=mix(shinAngle,-.47f+.39f*s,air);
        thighAngle=mix(thighAngle,-1.06f+.23f*sin(t*5.14f)*s,swim);
        shinAngle=mix(shinAngle,.65f+.32f*sin(t*5.14f-.52f)*s,swim);
        float footLift=ramp(i?.29f:.58f,i?.56f:.93f,rise);
        if(down>0.f){
            float legZ=mix(.846f-.036f*i,.458f,kneel);
            legZ=mix(legZ,i?-.295f:.057f,footLift);
            legZ=mix(legZ,z,ramp(.77f,1.f,rise));
            float ankleHeight=.114f+.073f*(1.f-footLift)+.159f*sin(pi*footLift);
            float legY=height-ankleHeight;
            float open=acos(clamp(length(vec2(legZ,legY))/.863f,.081f,1.f));
            float pivot=atan(-legZ,legY);
            thighAngle=pivot+open;
            shinAngle=pivot-open;
        }
        mat3 legAxis=facing*roll(.014f*s+.076f*s*down);
        mat3 thigh=legAxis*pitch(thighAngle),shin=legAxis*pitch(shinAngle);
        vec3 knee=socket-thigh*up*.431f,ankle=knee-shin*up*.432f;
        b.append(l.thigh,socket,thigh);b.append(l.shin,knee,shin);
        b.append(l.foot,ankle,legAxis*pitch(-.18f*step*motion-.21f*air-1.08f*(1.f-footLift)-.98f*swim)*turn(.082f*s));
        vec3 shoulder=hip+body*vec3(s*.201f,.401f,0);
        float arm=-.14f-(.46f+.25f*run)*swing*motion-.24f*run+.26f*air;
        float bend=.34f+.59f*run+.19f*motion;
        float abduction=.111f+.043f*motion+.33f*air;
        if(i){
            arm=mix(arm,.66f,reach);bend=mix(bend,.29f,reach);
            arm=mix(arm,.88f,sip);bend=mix(bend,2.06f,sip);
            if(pose.lantern){arm=.46f+.044f*sin(a);bend=.53f;abduction=.29f;}
        }
        arm=mix(arm,.68f+1.52f*cos(t*3.72f)*s,swim);
        bend=mix(bend,.89f+.409f*sin(t*3.72f)*s,swim);
        abduction=mix(abduction,.91f,swim);
        arm+=couch*.78f;
        bend+=couch*.29f;
        mat3 upper=body*roll(s*abduction)*pitch(arm);
        mat3 lower=upper*turn(-s*(.12f+.43f*sip))*pitch(bend);
        float brace=1.f-ramp(.28f+.044f*s,.54f+.05f*s,rise);
        if(brace>.001f){
            vec3 dest=pose.feet+facing*vec3(s*.276f,.062f,-.647f+.079f*s+.21f*kneel);
            vec3 dir=safe(dest-shoulder);
            float d=clamp(length(dest-shoulder),.11f,.542f);
            float a=(square(.289f)-square(.254f)+square(d))/(2.f*d);
            vec3 pole=facing*vec3(s*1.34f,.02f,1.f);
            vec3 joint=dir*a+safe(pole-dot(pole,dir)*dir)*sqrt(max(0.f,square(.289f)-square(a)));
            upper=along(upper,joint,brace);
            lower=along(lower,dir*d-joint,brace);
        }
        vec3 elbow=shoulder-upper*up*.289f;
        vec3 wrist=elbow-lower*up*.254f;
        b.append(l.upper,shoulder,upper);b.append(l.lower,elbow,lower);
        b.append(l.hand,wrist,along(lower*pitch(.044f),facing*vec3(.13f*s,-.14f,-1.f),brace));
        if(i&&pose.lantern){
            lampPoint=wrist+facing*vec3(.017,-.138,-.104);
            b.append(light,lampPoint,facing*roll(.12f*motion*sin(a)));
        }
    }
    return lampPoint;
}
} // namespace isle
