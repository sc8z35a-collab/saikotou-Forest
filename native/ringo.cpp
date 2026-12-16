#include "ringo.hpp"

namespace isle::ringo {
namespace {
enum Finish { Candy, Graphite, Alloy, Brass, Carbon, Led, Foliage, Bark };
constexpr vec3 red(.704f,.091f,.09f),ruby(.537f,.047f,.059f),oxide(.31f,.043f,.057f),
    dark(.155f,.144f,.134f),black(.061f,.066f,.07f),steel(.534f,.522f,.478f),
    chrome(.803f,.774f,.717f),copper(.834f,.563f,.257f),cyan(.228f,.951f,.977f),
    X(1,0,0),Z(0,0,1);
struct Band {float y,w,d,z=0,x=0;};
using Profile=std::initializer_list<Band>;
struct Sculpt {
    Batch all,b;
    bool near;
    explicit Sculpt(bool full):near(full){}
    void put(int part){
        for(auto& v:b.vertices)v.tint.a=uint8_t(part);
        // Nominal 455 mm shoulder-centre span, with thin curved
        // pauldrons. Preserve the machined bearing circles on the sides.
        if(part!=Head&&part!=Leaf){
            for(auto& v:b.vertices){
                float scale=(part==Chest?.912f:part==Hip?.97f:part==RightArm||part==LeftArm?.9f:.966f);
                v.p.x*=scale;
                v.n=safe(vec3(v.n.x/scale,v.n.y,v.n.z));
            }
        }
        all.append(b);
        b.clear();
    }
    void bolt(vec3 p,vec3 axis,float r,vec3 tint=steel,bool slot=true){
        if(!near)return;
        b.rod(p-axis*.001f,p+axis*.0017f,r,r*.81f,Alloy,tint,7,true,.03f);
        vec3 t=safe(cross(axis,vec3(.29f,.71f,.42f)));
        if(slot)b.beam(p+axis*.0018f-t*r*.53f,p+axis*.0018f+t*r*.53f,r*.18f,r*.24f,Carbon,black);
    }
    void cylinder(vec3 a,vec3 d,float r,vec3 color,int mat=Alloy,int n=14){
        b.rod(a,d,r,r,mat,color,near?n:7,true,.153f);
    }
    void pipe(std::initializer_list<vec3> line,float r,vec3 tint,int mat=Graphite){
        auto q=line.begin();
        for(size_t i=1;i<line.size();i++)b.rod(q[i-1],q[i],r,r,mat,tint,near?9:5,false,.146f);
    }
    // Ring sections with a variable superellipse exponent. Partial shells
    // have a folded lip following the same contour as the outer surface.
    void shell(Profile band,int mat=Candy,vec3 color=red,float power=.77f,
               float start=-pi,float stop=pi,int steps=32){
        int count=int(band.size());
        if(!near)steps=max(7,steps/3);
        auto point=[&](int j,float i){
            auto v=band.begin()[clamp(j,0,count-1)];
            float a=mix(start,stop,i/float(steps));
            auto sq=[&](float t){return sign(t)*pow(abs(t),power);};
            return vec3(v.x+sq(sin(a))*v.w,v.y,v.z-sq(cos(a))*v.d);
        };
        for(int j=0;j<count;++j)for(int i=0;i<=steps;i++){
            vec3 p=point(j,float(i));
            vec3 u=point(j,i+.33f)-point(j,i-.33f),v=point(j+1,float(i))-point(j-1,float(i));
            vec3 n=safe(cross(v,u));
            float occ=(j==0?.66f:j==1?.846f:j==count-1?.899f:1.f);
            auto k=b.put(p,n,{i/float(steps),.5f-p.y*4.1f},mat,color*occ);
            if(i&&j)b.face(k-steps-2,k-1,k,k-steps-1);
        }
        if(stop-start<tau-.001f&&near)for(int i:{0,steps})for(int j=1;j<count;j++){
            vec3 a=point(j-1,float(i)),d=point(j,float(i));
            vec3 off=-.005f*safe(vec3(a.x,0,a.z));
            b.quad(a,d,d+off,a+off,mat,color*.79f);
        }
    }
    // Faceted facepiece with a bevelled rolled perimeter. Input contour
    // follows the leading face (negative Z) or the rear (positive Z).
    void plate(std::initializer_list<vec3> edge,float thickness,float bevel,int mat,vec3 color){
        vec3 o(0);for(auto v:edge)o+=v;o/=float(edge.size());
        float s=sign(thickness);
        auto mid=[&](vec3 a){return a+safe(vec3(o.x-a.x,o.y-a.y,0))*bevel-Z*(.7f*s*bevel);};
        auto center=b.put(o-Z*(s*bevel),-s*Z,plane(o),mat,color);
        vec3 d=*(edge.end()-1);
        for(auto p:edge){
            vec3 a=mid(d),q=mid(p);
            vec3 n=safe(cross(a-o,q-o),-s*Z);if(n.z*s>0)n=-n;
            n=safe(n-Z*(1.42f*s));
            auto i=b.put(a,n,vec2(a)*5.f,mat,color);
            b.put(q,n,vec2(q)*5.f,mat,color);
            if(cross(a-o,q-o).z*s<0)b.tri(center,i,i+1);else b.tri(center,i+1,i);
            vec3 out=safe(vec3(d+p-2.f*o)*vec3(1,1,0));
            if(near)b.quad(a,q,p,d,mat,color,{1,1},{0,0},safe(out-.79f*s*Z));
            b.quad(near?d:a,near?p:q,p+Z*thickness,d+Z*thickness,mat,color*.79f,{1,1},{0,0},out);
            d=p;
        }
    }
    void axle(vec3 p,float side,float h,float r,bool gold=false){
        vec3 x=side*X;
        cylinder(p-x*h,p+x*h,r,dark,Graphite,24);
        p+=x*h;
        cylinder(p,p+x*.007f,r*.94f,steel,Alloy,26);
        cylinder(p+x*.007f,p+x*.009f,r*.775f,black,Carbon,26);
        if(!near)return;
        cylinder(p+x*.009f,p+x*.013f,r*.672f,gold?copper:chrome,gold?Brass:Alloy,26);
        cylinder(p+x*.013f,p+x*.014f,r*.536f,dark,Graphite,24);
        cylinder(p+x*.014f,p+x*.015f,r*.41f,gold?copper:steel,Alloy,12);
        bolt(p+x*.015f,x,r*.19f);
        for(int j=0;j<6;j++)bolt(p+x*.007f+ray(j*tau/6,0,1).z*up*(r*.853f)+Z*(cos(j*tau/6)*r*.853f),x,.0021f,black,false);
    }
    void head();
    void torso();
    void lower(int i);
    void arm(int i);
};

void Sculpt::head(){
    b.ellipsoid({0,.005f,.002f},{.090f,.109f,.086f},Graphite,dark,near?28:12,near?16:7);
    // Jaw, chin latch and brow. The circular recess around the stem is
    // deliberately open, with a second charcoal shell underneath.
    shell({{-.109f,.025f,.029f,-.031f},{-.097f,.034f,.054f,-.023f},
           {-.057f,.069f,.073f,-.009f},{-.028f,.078f,.084f,-.005f},
           {.005f,.08f,.092f}},Graphite,black);
    plate({{-.074f,-.012f,-.085f},{0,-.024f,-.109f},{.074f,-.012f,-.085f},
           {.063f,-.044f,-.093f},{.024f,-.094f,-.095f},{0,-.098f,-.097f},
           {-.024f,-.094f,-.095f},{-.063f,-.044f,-.093f}},.043f,.008f,Alloy,{.838f,.81f,.768f});
    for(float s:{-1.f,1.f}){
        axle({s*.077f,.002f,.007f},s,.013f,.050f);
        plate({{s*.049f,-.012f,-.09f},{s*.088f,.009f,-.051f},{s*.091f,-.027f,-.047f},
               {s*.068f,-.069f,-.065f},{s*.026f,-.105f,-.082f},{s*.019f,-.098f,-.089f},
               {s*.055f,-.058f,-.087f}},.048f,.004f,Candy,red);
        b.beam({s*.042f,-.075f,-.092f},{s*.067f,-.043f,-.089f},.004f,.004f,Graphite,dark);
        bolt({s*.078f,-.037f,-.069f},-Z,.0032f);
        // Separate glazing, rubber rim and luminous inset.
        for(int k=0;k<3;k++){
            float h=k==0?.011f:k==1?.0079f:.0046f;
            vec3 o=-Z*(k*.0029f);
            vec3 a=o+vec3(0,-.017f,-.114f),b1=o+vec3(s*.02f,-.013f,-.112f),
                 c=o+vec3(s*.062f,-.002f,-.092f),d=o+vec3(s*.081f,.009f,-.066f);
            auto line=[&](vec3 p,vec3 q,float h1,float h2){
                b.quad(p-up*h1,q-up*h2,q+up*h2,p+up*h1,k==2?Led:Graphite,
                    k==2?cyan:k==1?vec3(.047f,.34f,.36f):black,{1,1},{0,0},safe(cross(q-p,up)*(-s)));
            };
            line(a,b1,h*1.68f,h);line(b1,c,h,h*.81f);line(c,d,h*.81f,h*.44f);
        }
    }
    plate({{-.021f,-.087f,-.097f},{.021f,-.087f,-.097f},{.026f,-.1f,-.093f},
           {.018f,-.112f,-.09f},{-.018f,-.112f,-.09f},{-.026f,-.1f,-.093f}},.030f,.004f,Candy,ruby);
    shell({{-.007f,.083f,.107f,-.004f},{-.003f,.088f,.112f,-.003f},
           {.033f,.092f,.110f},{.074f,.084f,.094f},{.098f,.066f,.074f},
           {.113f,.045f,.055f},{.116f,.029f,.033f},{.09f,.021f,.022f}},Candy,red,.79f,-pi,pi,48);
    for(float s:{-1.f,1.f}){
        pipe({{s*.062f,.003f,-.091f},{s*.064f,.048f,-.083f},{s*.058f,.085f,-.069f},
              {s*.042f,.109f,-.043f},{s*.035f,.116f,.002f},{s*.046f,.11f,.041f},
              {s*.065f,.08f,.071f}},.00135f,oxide);
        bolt({s*.074f,.039f,-.068f},-Z,.0025f,oxide);
    }
    cylinder({0,.092f,0},{0,.106f,0},.031f,dark,Graphite);
    b.rod({0,.104f,0},{.005f,.151f,-.002f},.006f,.0107f,Bark,{.37f,.225f,.105f},11,true);
    cylinder({.005f,.151f,-.002f},{.005f,.153f,-.002f},.009f,{.65f,.476f,.24f},Bark);
    put(Head);
    // Curved living blade with midrib, serrated margins and side veins.
    pipe({{0,0,0},{-.015f,.015f,0},{-.029f,.027f,.004f}},.0022f,{.36f,.428f,.097f},Bark);
    int seg=near?40:10,w=near?10:4;
    auto blade=[&](float u,float t){
        float half=.047f*pow(max(0.f,sin(pi*t)),.86f)*(1.f+.025f*cos(t*tau*17.f));
        return vec3(-.024f-.175f*t,.022f+.0334f*sin(pi*t*.80f)+.0065f*t+half*(.29f*u-.15f*u*u),
                    .003f+.021f*t+half*u);
    };
    for(int j=0;j<=seg;j++)for(int i=0;i<=w;i++){
        float u=i*2.f/w-1.f,t=float(j)/seg;
        vec3 n=safe(cross(blade(u,t+.001f)-blade(u,t-.001f),blade(u+.01f,t)-blade(u-.01f,t)));
        auto k=b.put(blade(u,t),n,{.5f+.5f*u,t},Foliage,vec3(.29f,.524f,.105f)*(.73f+.28f*t+.071f*u));
        if(i&&j)b.face(k-w-2,k-1,k,k-w-1);
    }
    if(near)for(int i=0;i<14;i++)
        b.rod(blade(0,i/14.f),blade(0,(i+1)/14.f),.00145f,.0012f,Foliage,{.58f,.69f,.241f},5);
    put(Leaf);
}

void Sculpt::torso(){
    shell({{-.077f,.04f,.051f},{-.056f,.07f,.083f},{.012f,.107f,.096f},{.073f,.119f,.084f},
           {.102f,.092f,.076f},{.117f,.076f,.067f}},Graphite,dark);
    plate({{-.074f,.066f,-.092f},{.074f,.066f,-.092f},{.056f,.009f,-.101f},
           {.031f,-.069f,-.081f},{-.031f,-.069f,-.081f},{-.056f,.009f,-.101f}},.069f,.011f,Candy,red);
    for(float s:{-1.f,1.f}){
        b.ellipsoid({s*.092f,.004f,0},{.073f,.067f,.071f},Graphite,dark,near?22:9,near?14:6);
        b.ellipsoid({s*.102f,.077f,.005f},{.063f,.026f,.092f},Candy,ruby,near?26:9,near?9:5,0,0,s*.45f);
        plate({{s*.047f,.066f,-.088f},{s*.129f,.104f,-.065f},{s*.149f,.082f,-.059f},
               {s*.094f,.032f,-.072f},{s*.065f,.009f,-.085f}},.047f,.005f,Candy,red);
        bolt({s*.102f,.071f,-.083f},-Z,.0055f,steel);
    }
    put(Hip);
    // Floating abdominal segments, each with a shadow gasket and mirrored
    // back plate. Mechanical rams run diagonally outside the spinal column.
    cylinder({0,-.254f,0},{0,.08f,0},.071f,black,Carbon);
    for(int j=0;j<5;j++){
        float y=-.24f+j*.0485f,w=.075f+j*.010f;
        shell({{y,w*.88f,.072f},{y+.007f,w,.086f},{y+.042f,w+.008f,.091f},
               {y+.047f,w,.079f}},Graphite,dark*(.851f+j*.05f),.57f);
        for(float t:{-1.f,1.f}){
            float z=-t*.091f;
            plate({{-w*.93f,y+.045f,z*.85f},{-.037f,y+.055f,z},{.037f,y+.055f,z},
                   {w*.93f,y+.045f,z*.85f},{w*.78f,y+.013f,z*.87f},
                   {.038f,y+.004f,z},{-.038f,y+.004f,z},{-w*.78f,y+.013f,z*.87f}},
                   t*.035f,.004f,Graphite,vec3(.218f,.209f,.193f));
            for(float s:{-1.f,1.f})bolt({s*w*.746f,y+.031f,z*.957f},-Z*t,.00349f,steel);
        }
    }
    for(float s:{-1.f,1.f})for(float t:{-1.f,1.f}){
        vec3 a(s*.088f,-.242f,t*.047f),d(s*.169f,.031f,t*.076f);
        cylinder(a,d,.0105f,chrome);
        cylinder(a,mix(a,d,.432f),.016f,dark,Graphite);
        cylinder(mix(a,d,.415f),mix(a,d,.513f),.0168f,copper,Brass);
        cylinder(mix(a,d,.674f),d,.021f,steel);
        if(near){
            for(int k=0;k<5;k++)cylinder(mix(a,d,.701f+k*.034f),mix(a,d,.719f+k*.034f),.023f,black,Carbon);
            pipe({a-vec3(s*.017f,0,-t*.011f),{s*.096f,-.151f,t*.061f},{s*.148f,-.064f,t*.071f},
                  {s*.154f,.053f,t*.083f}},.0042f,copper,Brass);
        }
    }
    shell({{-.061f,.104f,.078f},{-.028f,.158f,.099f},{.042f,.19f,.12f},{.149f,.20f,.121f},
           {.192f,.151f,.098f},{.202f,.081f,.061f}},Graphite,dark);
    shell({{-.055f,.086f,.092f},{-.033f,.108f,.127f},{.016f,.126f,.135f},
           {.07f,.116f,.107f}},Candy,ruby,.53f);
    cylinder({0,.18f,0},{0,.262f,0},.052f,black,Carbon);
    for(int j=0;j<4;j++)cylinder({0,.193f+j*.014f,0},{0,.203f+j*.014f,0},.055f,steel,Alloy,19);
    for(float s:{-1.f,1.f}){
        vec3 d={s*.081f,.171f,-.059f};
        cylinder(d,{s*.044f,.252f,-.039f},.0117f,copper,Brass);
        cylinder({s*.116f,.131f,0},{s*.241f,.131f,0},.082f,dark,Graphite,28);
        cylinder({s*.169f,.131f,0},{s*.204f,.131f,0},.089f,steel);
        cylinder({s*.209f,.131f,0},{s*.222f,.131f,0},.088f,black,Carbon);
        for(int j=0;j<8;j++){
            vec3 p={s*.194f,.131f+cos(j*pi*.25f)*.084f,sin(j*pi*.25f)*.084f};
            b.beam(p-X*(.023f*s),p+X*(.018f*s),.007f,.01f,Brass,copper);
        }
        b.box({s*.128f,.18f,-.06f},{.078f,.049f,.071f},Carbon,black);
        if(near)for(int j=0;j<7;j++)
            b.box({s*(.096f+.0094f*j),.185f,-.097f},{.004f,.033f,.009f},Alloy,steel);
        b.ellipsoid({s*.132f,.198f,.003f},{.05f,.026f,.104f},Candy,ruby,near?24:10,near?10:5,0,.02f,s*.124f);
        // Two broad curved chest shells and the dark channel between them.
        plate({{s*.0007f,.155f,-.148f},{s*.051f,.158f,-.139f},{s*.079f,.182f,-.111f},
               {s*.155f,.172f,-.107f},{s*.201f,.141f,-.082f},{s*.214f,.092f,-.097f},
               {s*.19f,.056f,-.115f},{s*.092f,.006f,-.14f},{s*.066f,.064f,-.154f},
               {s*.036f,.091f,-.156f},{s*.0007f,.091f,-.159f}},.081f,.009f,Candy,red);
        vec3 a(s*.125f,.067f,-.14f),q(s*.198f,.099f,-.112f);
        b.beam(a,q,.03f,.009f,Carbon,black);
        for(int k=0;k<3;k++)b.beam(a+vec3(0,.009f*k-.009f,-.005f),q+vec3(0,.009f*k-.009f,-.005f),
                                      .0049f,.004f,k==1?Alloy:Brass,k==1?chrome:copper);
        b.beam({s*.13f,.139f,-.135f},{s*.147f,.16f,-.119f},.011f,.006f,Alloy,steel);
        bolt({s*.087f,-.011f,-.133f},-Z,.0056f,copper);
        // Dorsal fairing, rotary gimbal and folding lower fin.
        b.ellipsoid({s*.112f,.115f,.095f},{.061f,.096f,.059f},Candy,ruby,near?20:9,near?11:6);
        cylinder({s*.075f,.146f,.087f},{s*.075f,.146f,.157f},.028f,dark,Graphite);
        cylinder({s*.075f,.146f,.157f},{s*.075f,.146f,.161f},.019f,steel);
        cylinder({s*.075f,.146f,.161f},{s*.075f,.146f,.163f},.013f,black,Graphite);
        vec3 root(s*.127f,.007f,.089f),tip(s*.273f,-.127f,.191f);
        cylinder(root,mix(root,tip,.198f),.038f,steel);
        cylinder(mix(root,tip,.18f),mix(root,tip,.26f),.032f,dark);
        b.rod(mix(root,tip,.25f),tip,.034f,.014f,Candy,ruby,6,true);
        b.beam(mix(root,tip,.27f),tip,.068f,.019f,Candy,red);
        bolt({s*.116f,.146f,.155f},Z,.0049f);
    }
    plate({{-.061f,.103f,-.149f},{.061f,.103f,-.149f},{.039f,.029f,-.144f},
           {-.039f,.029f,-.144f}},.056f,.007f,Graphite,black);
    for(int j=0;j<3;j++){
        float w=.053f-j*.009f,z=-.154f-.0018f*j,h=.034f-j*.0079f;
        plate({{-w,.067f+h,z},{w,.067f+h,z},{w*.586f,.067f-h,z},
               {-w*.586f,.067f-h,z}},.007f,.002f,j==2?Led:Alloy,
               j==2?cyan:j==1?vec3(.103f,.479f,.492f):dark);
    }
    plate({{-.041f,.179f,.127f},{.041f,.179f,.127f},{.059f,.043f,.148f},
           {.025f,-.026f,.131f},{-.025f,-.026f,.131f},{-.059f,.043f,.148f}},-.055f,.009f,Candy,ruby);
    b.box({0,.042f,.149f},{.054f,.071f,.012f},Alloy,steel);
    if(near)for(int i=0;i<6;i++)b.box({0,.021f+i*.008f,.157f},{.045f,.004f,.004f},Graphite,black);
    put(Chest);
    for(int i=0;i<2;i++){
        vec3 a(0,.031f,0),t(0,.196f,0);
        cylinder(-up*.033f,a,.018f,dark,Graphite);
        cylinder(a,up*.081f,.015f,chrome);
        b.rod(a,t,.026f,.011f,Candy,red,8,true);
        plate({{-.026f,.046f,-.016f},{-.008f,.202f,-.008f},{.012f,.199f,-.007f},
               {.027f,.041f,-.015f}},.016f,.003f,Candy,red);
        b.box({0,.083f,.018f},{.024f,.079f,.009f},Graphite,black);
        if(near)for(int j=0;j<7;j++)b.box({0,.051f+.01f*j,.023f},{.021f,.004f,.006f},Alloy,steel);
        put(RightVane+i);
    }
}

void Sculpt::lower(int i){
    float s=i?-1.f:1.f;
    axle({s*.041f,0,0},s,.023f,.054f);
    cylinder({0,-.015f,0},{0,-.396f,0},.052f,black,Graphite);
    // Thigh: exposed graphite inner limb and oyster-coloured sliding insert.
    shell({{-.325f,.047f,.049f},{-.272f,.066f,.067f},{-.13f,.077f,.076f},
           {-.066f,.071f,.069f},{-.032f,.059f,.061f}},Alloy,steel);
    shell({{-.34f,.056f,.069f,-.01f},{-.318f,.064f,.074f,-.007f},{-.197f,.078f,.09f},
           {-.115f,.082f,.089f},{-.08f,.077f,.083f},{-.068f,.074f,.08f}},Candy,red,.69f,-1.26f+s*.73f,1.26f+s*.73f);
    b.ellipsoid({s*.064f,-.058f,.001f},{.022f,.088f,.07f},Candy,ruby,near?18:9,near?11:5,0,0,-s*.13f);
    b.box({0,-.101f,-.087f},{.044f,.009f,.006f},Alloy,steel);
    plate({{-.043f,-.153f,-.087f},{.043f,-.153f,-.087f},{.038f,-.285f,-.079f},
           {0,-.303f,-.083f},{-.038f,-.285f,-.079f}},.016f,.004f,Candy,red);
    for(float side:{-1.f,1.f}){
        cylinder({side*.041f,-.106f,.047f},{side*.036f,-.346f,.029f},.015f,steel);
        cylinder({side*.036f,-.347f,.029f},{side*.035f,-.381f,.024f},.009f,copper,Brass);
        bolt({side*.029f,-.317f,-.08f},-Z,.0041f);
    }
    b.box({0,-.218f,.067f},{.075f,.151f,.022f},Graphite,dark);
    if(near)for(int j=0;j<8;j++)b.box({0,-.154f-j*.017f,.079f},{.064f,.009f,.009f},Alloy,steel);
    put(RightLeg+i);

    axle({0,0,0},s,.065f,.058f);
    cylinder({0,0,0},{0,-.359f,0},.044f,dark);
    plate({{-.037f,.054f,-.054f},{.037f,.054f,-.054f},{.051f,-.034f,-.07f},
           {.028f,-.077f,-.061f},{-.028f,-.077f,-.061f},{-.051f,-.034f,-.07f}},.043f,.009f,Candy,ruby);
    shell({{-.331f,.045f,.057f,.002f},{-.294f,.052f,.064f},{-.189f,.066f,.077f,.014f},
           {-.099f,.073f,.084f,.012f},{-.037f,.062f,.066f}},Graphite,dark);
    shell({{-.314f,.053f,.067f},{-.285f,.059f,.07f},{-.179f,.076f,.081f,.003f},
           {-.09f,.078f,.088f,.007f},{-.056f,.071f,.078f}},Candy,red,.69f,-1.92f,1.92f);
    plate({{-.041f,-.095f,-.081f},{.041f,-.095f,-.081f},{.024f,-.276f,-.078f},
           {-.024f,-.276f,-.078f}},.017f,.005f,Candy,red);
    for(float a:{-1.f,1.f}){
        cylinder({a*.029f,-.08f,.078f},{a*.029f,-.321f,.047f},.012f,steel);
        cylinder({a*.029f,-.08f,.078f},{a*.029f,-.221f,.063f},.015f,ruby,Candy);
        bolt({a*.031f,-.126f,-.087f},-Z,.0036f);
    }
    b.box({0,-.231f,.085f},{.044f,.037f,.018f},Alloy,steel);
    if(near)for(int k=0;k<3;k++)b.box({0,-.219f-.01f*k,.096f},{.032f,.005f,.006f},Carbon,black);
    put(RightShin+i);

    axle({0,0,0},s,.041f,.038f);
    shell({{-.086f,.052f,.122f,-.049f},{-.079f,.064f,.134f,-.05f},{-.059f,.064f,.134f,-.049f},
           {-.052f,.059f,.122f,-.049f}},Carbon,black,.45f);
    b.box({0,-.056f,-.05f},{.108f,.028f,.229f},Graphite,dark);
    shell({{-.061f,.062f,.132f,-.049f},{-.048f,.065f,.129f,-.049f},{-.033f,.062f,.111f,-.054f},
           {.001f,.05f,.071f,-.021f},{.019f,.043f,.049f}},Candy,ruby,.529f);
    b.ellipsoid({0,-.042f,-.134f},{.062f,.028f,.052f},Candy,red,near?18:8,near?9:4);
    b.box({0,-.037f,.069f},{.098f,.023f,.019f},Alloy,steel);
    if(near)for(int k=0;k<8;k++)b.box({0,-.085f,-.155f+k*.029f},{.106f,.006f,.016f},Carbon,black);
    put(RightFoot+i);
}

void Sculpt::arm(int i){
    float s=i?-1.f:1.f;
    axle({0,0,.011f},s,.039f,.054f,true);
    cylinder({0,-.01f,0},{0,-.27f,0},.036f,dark,Graphite);
    // The pauldron is offset from the bearing and opens towards the chest.
    shell({{-.088f,.066f,.071f,.002f,s*.01f},{-.063f,.074f,.086f,0,s*.005f},
           {-.019f,.079f,.092f},{.023f,.077f,.087f},{.062f,.056f,.068f},
           {.079f,.029f,.039f},{.081f,.009f,.009f}},Candy,red,.846f,
           s*pi*.5f-1.57f,s*pi*.5f+1.57f);
    b.ellipsoid({s*.016f,.029f,0},{.062f,.055f,.083f},Candy,ruby,near?24:10,near?13:6);
    b.ellipsoid({s*.022f,-.004f,0},{.055f,.063f,.065f},Graphite,dark,near?17:9,near?10:5);
    cylinder({s*.007f,-.014f,-.054f},{s*.007f,-.014f,-.092f},.032f,dark,Graphite);
    cylinder({s*.007f,-.014f,-.092f},{s*.007f,-.014f,-.095f},.026f,steel);
    cylinder({s*.007f,-.014f,-.095f},{s*.007f,-.014f,-.097f},.021f,black,Carbon);
    cylinder({s*.007f,-.014f,-.097f},{s*.007f,-.014f,-.1f},.015f,copper,Brass);
    bolt({s*.007f,-.014f,-.101f},-Z,.009f);
    pipe({{s*.007f,.071f,-.052f},{s*.043f,.047f,-.064f},{s*.068f,.021f,-.048f},
          {s*.078f,.003f,0},{s*.068f,.021f,.048f},{s*.043f,.047f,.064f}},.00164f,oxide);
    for(float t:{-1.f,1.f})bolt({s*.055f,.04f,t*.053f},safe(vec3(s,.35f,t)),.0036f,oxide);
    shell({{-.214f,.041f,.044f},{-.183f,.05f,.047f},{-.119f,.054f,.054f},{-.069f,.049f,.052f}},
          Alloy,steel,.59f);
    cylinder({0,-.203f,0},{0,-.22f,0},.044f,black,Graphite);
    cylinder({0,-.22f,0},{0,-.253f,0},.033f,chrome);
    if(near)for(float t:{-1.f,1.f}){
        cylinder({s*.029f,-.099f,t*.029f},{s*.028f,-.247f,t*.023f},.008f,dark);
        cylinder({s*.029f,-.201f,t*.029f},{s*.028f,-.226f,t*.023f},.0089f,copper,Brass);
        bolt({s*.045f,-.161f,t*.031f},s*X,.004f);
    }
    put(RightArm+i);
    axle({0,0,0},s,.042f,.042f);
    cylinder({0,-.014f,0},{0,-.248f,0},.032f,dark,Graphite);
    shell({{-.23f,.04f,.044f},{-.202f,.042f,.049f},{-.131f,.058f,.067f},{-.08f,.061f,.073f},
           {-.032f,.057f,.062f},{.007f,.051f,.047f}},Candy,red,.719f,-2.43f+s*.51f,2.43f+s*.51f);
    cylinder({0,-.227f,0},{0,-.246f,0},.041f,chrome);
    cylinder({0,-.246f,0},{0,-.258f,0},.032f,black,Graphite);
    if(near)for(float t:{-1.f,1.f}){
        cylinder({t*.018f,-.036f,.048f},{t*.018f,-.179f,.037f},.008f,steel);
        cylinder({t*.018f,-.038f,.048f},{t*.018f,-.086f,.044f},.009f,copper,Brass);
        bolt({t*.031f,-.095f,-.067f},-Z,.0031f);
        pipe({{t*.031f,-.102f,-.063f},{t*.029f,-.153f,-.055f},{t*.027f,-.214f,-.041f}},.0011f,oxide);
    }
    put(RightSleeve+i);
    b.box({0,-.045f,0},{.042f,.085f,.074f},Graphite,dark);
    b.ellipsoid({s*.014f,-.042f,0},{.019f,.048f,.044f},Candy,ruby,near?16:8,near?10:5);
    bolt({s*.032f,-.037f,.003f},X*s,.0048f,steel);
    for(int j=0;j<5;j++){
        bool thumb=j==4;
        vec3 root(thumb?-s*.012f:0,thumb?-.027f:-.081f,thumb?-.032f:(j-1.5f)*.0192f);
        vec3 tip=root+vec3(-s*(thumb?.029f:.004f),thumb?-.06f:-(.091f-.009f*abs(j-1.25f)),thumb?-.033f:(j-1.5f)*.0021f);
        if(!near){cylinder(root,tip,.0084f,steel);continue;}
        vec3 end=root;
        for(int k=0;k<3;k++){
            vec3 a=end;
            end=mix(root,tip,(k==0?.41f:k==1?.746f:1.f));
            end.x-=s*(k*k*.0031f);
            b.ellipsoid(a,vec3(.0097f),Carbon,black,9,6);
            b.rod(mix(a,end,.156f),mix(a,end,.91f),.009f,.0085f,Alloy,k==0?steel:dark,8,true);
            b.beam(mix(a,end,.21f)+s*X*.008f,mix(a,end,.86f)+s*X*.008f,.0031f,.010f,Alloy,steel);
        }
    }
    put(RightHand+i);
}
} // namespace

Batch body(bool distant){
    Sculpt body(!distant);
    body.head();
    body.torso();
    for(int i=0;i<2;i++){
        body.lower(i);
        body.arm(i);
    }
    return std::move(body.all);
}
} // namespace isle::ringo
