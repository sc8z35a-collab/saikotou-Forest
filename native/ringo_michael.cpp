#include "ringo.hpp"

namespace isle::ringo {
namespace {
constexpr int Graphite=1,Silver=2,Metal=3,Fabric=7,Front=8,Right=9,Left=10,Rear=11,
    Webbing=12,Harness=13,Pack=14,Pouch=15,Sleeve=16,Zip=17,Trousers=18,
    Olive=19,Knee=20,Laces=21,Roll=22,Stubble=23;
constexpr vec3 X(1,0,0),Z(0,0,1);
constexpr vec3 charcoal(.103f,.098f,.083f),oil(.219f,.21f,.186f),iron(.423f,.434f,.46f),
    tin(.658f,.645f,.567f),buff(.527f,.424f,.299f),canvas(.36f,.312f,.209f),
    green(.302f,.306f,.235f),skin(.72f,.506f,.394f),hair(.11f,.082f,.064f);
struct Section {float y,w,d,z=0,x=0;};
struct Tailor {
    bool fine;
    Batch model,b;
    explicit Tailor(bool near):fine(near){}
    void apply(int part){
        for(auto& v:b.vertices)v.tint.a=uint8_t(part);
        model.append(b);b.clear();
    }
    void beam(vec3 a,vec3 d,float w,float h,int m,vec3 c){
        b.beam(a,d,w,h,m,c,.127f);
    }
    void tube(vec3 a,vec3 d,float r,vec3 c,int m=Silver){
        b.rod(a,d,r,r,m,c,fine?13:7,true,.107f);
    }
    void strap(std::initializer_list<vec3> path,float w,float d,vec3 tint){
        auto q=path.begin();
        for(size_t j=1;j<path.size();++j)beam(q[j-1],q[j],w,d,Fabric,tint);
    }
    void patch(vec3 p,float w,float h,int material,float sign=-1.f){
        vec3 a=X*w*(.5f*sign),v=up*h*.5f;
        b.quad(p-v-a,p-v+a,p+v+a,p+v-a,material,vec3(1.145f),{1,1},{0,0},sign*Z);
    }
    void pocket(vec3 p,vec3 d,int design,float sign=-1.f){
        vec3 e=p+sign*Z*(d.z*.5f);
        // Remove the outward lid before fitting the textured canvas. A
        // second coplanar face would shimmer on a 16-bit depth buffer.
        size_t start=b.indices.size();
        b.box(p,d,Fabric,canvas);
        auto face=b.indices.begin()+start+(sign>0?0:6);
        b.indices.erase(face,face+6);
        patch(e+sign*Z*.003f,d.x,d.y,design,sign);
        if(!fine)return;
        for(float s:{-1.f,1.f}){
            vec3 top=e+X*s*(.5f*d.x-.003f);
            beam(top-up*d.y*.49f,top+up*d.y*.49f,.0037f,.004f,Fabric,canvas);
        }
        if(design==Pouch){
            b.box(e+up*d.y*.19f+sign*Z*.003f,{d.x*.85f,.007f,.006f},Fabric,buff);
            tube(e+sign*Z*.001f,e+sign*Z*.007f,.006f,oil,Graphite);
        }
    }
    // Tapered cloth tubes have moving folds, real cuffs, and separate front
    // and rear fabric coordinates. A quarter-turn accent avoids repeated seams.
    void cloth(std::initializer_list<Section> data,int mat,vec3 c,float wrinkle=.003f,int n=22){
        if(!fine)n=10;
        auto point=[&](int k,float t){
            auto p=data.begin()[clamp(k,0,int(data.size())-1)];
            float a=t*tau;
            float folds=sin(p.y*116.f+4.f*sin(a*3.f+1.8f))+sin(176.f*p.y+a*5.f)*.66f;
            return vec3(p.x+(p.w+wrinkle*folds)*sin(a),p.y,p.z-(p.d+wrinkle*folds)*cos(a));
        };
        for(int j=0;j<int(data.size());++j){
            for(int i=0;i<=n;i++){
                float t=float(i)/n-.5f;
                vec3 p=point(j,t);
                vec3 u=point(j,t+.004f)-point(j,t-.004f);
                vec3 nrm=safe(cross(point(j+1,t)-point(j-1,t),u));
                float y=(data.end()[-1].y-p.y)/(data.end()[-1].y-data.begin()->y+.00001f);
                float x=t<-.25f?2.f*t+1.5f:t>.25f?2.f*t-.5f:.5f-2.f*t;
                auto ix=b.put(p,nrm,{x,y},mat,c*(j?.98f:.718f));
                if(i&&j)b.face(ix-n-2,ix-1,ix,ix-n-1);
            }
        }
    }
    void head();
    void vest();
    void arm(int i);
    void leg(int i);
};
void Tailor::head(){
    constexpr Section profile[]={
        {-.109f,.019f,.028f,-.048f},{-.101f,.038f,.047f,-.041f},{-.091f,.048f,.059f,-.028f},
        {-.076f,.057f,.07f,-.016f},{-.062f,.064f,.073f,-.013f},{-.053f,.066f,.077f,-.008f},
        {-.045f,.069f,.082f,-.002f},{-.031f,.074f,.088f,.001f},{-.018f,.076f,.084f,.004f},
        {-.008f,.076f,.087f,.005f},{.003f,.076f,.09f,.007f},{.014f,.075f,.095f,.007f},
        {.026f,.073f,.093f,.008f},{.044f,.076f,.096f,.011f},{.067f,.077f,.094f,.012f},
        {.083f,.067f,.084f,.015f},{.102f,.047f,.062f,.014f},{.115f,.021f,.038f,.011f},
        {.117f,.001f,.001f,.007f}
    };
    int n=fine?56:20;
    auto surface=[&](int j,int i){
        auto r=profile[clamp(j,0,int(std::size(profile))-1)];
        float a=tau*i/n,x=r.x+sin(a)*r.w;
        float nose=exp(-square((x+.001f)/.014f))*(.028f*exp(-square((r.y+.037f)/.022f))+
                                                    .011f*exp(-square((r.y+.009f)/.033f)));
        float eye=.007f*exp(-square((abs(x)-.032f)/.019f)-square((r.y-.001f)/.011f));
        float cheek=.005f*exp(-square((abs(x)-.043f)/.024f)-square((r.y+.026f)/.014f));
        float brow=.004f*exp(-square((r.y-.014f)/.009f));
        return vec3(x,r.y,r.z-cos(a)*r.d-(nose+cheek-eye+brow)*ramp(.33f,.86f,cos(a)));
    };
    // Each face of the skull projects into one of four distinct photographs.
    // Split the UVs at the temple and ear rather than interpolating tile IDs.
    for(int j=1;j<int(std::size(profile));j++)for(int i=0;i<n;i++){
        float a=(i+.5f)*tau/n;
        int view=cos(a)>.487f?Front:cos(a)<-.681f?Rear:sin(a)>0?Right:Left;
        auto vertex=[&](int v,int u){
            vec3 p=surface(v,u);
            vec3 d=safe(cross(surface(v+1,u)-surface(v-1,u),surface(v,u+1)-surface(v,u-1)));
            vec2 uv;
            if(view==Front)uv=vec2(.663f-p.x*4.71f,.475f-p.y*4.49f);
            else if(view==Rear)uv=vec2(.5f+p.x*5.83f,.691f-p.y*5.51f);
            else uv={.498f+(view==Right?-1.f:1.f)*p.z*4.01f,.488f-p.y*4.177f};
            return b.put(p,d,clamp(uv,vec2(.02f),vec2(.98f)),view,vec3(.994f));
        };
        auto k=vertex(j-1,i);
        vertex(j,i);vertex(j,i+1);vertex(j-1,i+1);b.face(k,k+1,k+2,k+3);
    }
    for(float s:{-1.f,1.f}){
        b.ellipsoid({s*.076f,-.014f,.007f},{.012f,.025f,.015f},Fabric,skin*.842f,11,7);
        b.ellipsoid({s*.082f,-.014f,.007f},{.006f,.017f,.009f},Fabric,skin*.634f,9,5);
        if(fine){
            b.ellipsoid({s*.076f,.021f,-.024f},{.008f,.015f,.019f},Graphite,oil,11,7);
            vec3 p(s*.082f,.022f,-.024f);
            tube(p,p+X*s*.008f,.007f,{.818f,.528f,.194f},Metal);
            tube(p+X*s*.008f,p+X*s*.009f,.003f,oil);
        }
    }
    b.ellipsoid({0,.076f,.019f},{.083f,.059f,.092f},Fabric,hair,22,11);
    b.ellipsoid({.002f,.087f,-.036f},{.068f,.021f,.045f},Fabric,hair*1.277f,26,9,0,0,.079f);
    if(fine)for(int j=0;j<75;j++){
        float x=2.f*j/74.f-1.f;
        float z=-.089f+.043f*x*x;
        vec3 a(.069f*x,.069f+.007f*sin(x*4.6f)+.003f*sin(x*41.f),z);
        vec3 m=a+vec3(.006f,.016f,-.003f);
        vec3 d=a+vec3(.017f,.031f+.005f*cos(x*17.f),.019f);
        auto c=hair*(1.43f+.40f*cos(x*45.f));
        b.rod(a,m,.0027f,.0044f,Fabric,c,5);
        b.rod(m,d,.0041f,.0001f,Fabric,c*1.19f,5);
    }
    // The nape and temples are close-cropped. Layer short curved locks
    // over the crown following the natural asymmetry of the part.
    for(int j=0;j<(fine?88:24);++j){
        float a=2.43f*j;
        vec3 p(.071f*sin(a),.073f+.004f*sin(a*7.f),.011f+.087f*cos(a));
        if(p.z>-.058f)b.rod(p-up*.031f,p+up*.023f,.004f,.007f,Fabric,hair,4);
    }
    Random rng(417855u);
    for(int i=0;i<(fine?313:38);i++){
        float t=rng(-pi,pi),q=rng(.061f,.986f);
        vec3 v=ray(t,q,sqrt(1.f-q*q));
        vec3 root=v*vec3(.081f,.056f,.094f)+vec3(0,.076f-.022f*max(0.f,v.z),.013f);
        vec3 tip=root+vec3(.005f+.014f*q,.004f+.006f*q,.012f)*rng(.59f,1.14f)+rng.jitter(.004f);
        vec3 mid=mix(root,tip,.56f)+up*.006f;
        vec3 c=hair*rng(.823f,2.214f);
        b.rod(root,mid,.0045f,.0041f,Fabric,c*.941f,4);
        b.rod(mid,tip,.0041f,.00036f,Fabric,c,4);
    }
    strap({{.071f,.019f,-.033f},{.062f,-.043f,-.045f},{.031f,-.088f,-.068f},
           {.011f,-.104f,-.075f}},.013f,.004f,oil);
    apply(Head);
}

void Tailor::vest(){
    cloth({{-.071f,.067f,.062f},{-.047f,.139f,.086f},{.074f,.158f,.106f},
           {.122f,.151f,.097f}},Trousers,vec3(1.05f));
    cloth({{.046f,.163f,.107f},{.072f,.162f,.105f},{.103f,.154f,.103f}},Fabric,charcoal,0);
    b.box({0,.075f,-.11f},{.063f,.047f,.012f},Graphite,oil);
    for(float s:{-1.f,1.f})pocket({s*.143f,.039f,-.051f},{.072f,.099f,.069f},Pouch);
    apply(Hip);
    cloth({{-.24f,.157f,.098f},{-.221f,.172f,.113f},{-.197f,.162f,.102f},
           {-.174f,.169f,.111f},{-.13f,.157f,.091f},{-.075f,.156f,.092f},
           {-.027f,.171f,.104f},{.094f,.188f,.116f},{.139f,.201f,.107f},
           {.16f,.195f,.096f},{.186f,.109f,.088f},{.194f,.073f,.067f}},Zip,vec3(1.04f),.006f,31);
    tube({0,.135f,0},{0,.324f,0},.061f,charcoal,Graphite);
    for(int i=0;i<5;i++)tube({0,.211f+i*.01f,0},{0,.217f+i*.01f,0},.0614f,oil);
    size_t collar=b.vertices.size();
    cloth({{.095f,.119f,.107f,.026f},{.151f,.154f,.132f,.046f},{.189f,.141f,.123f,.047f},
           {.221f,.117f,.112f,.044f},{.248f,.093f,.088f,.039f},{.23f,.08f,.079f,.031f}},
           Olive,vec3(1.163f,1.204f,1.135f),.0037f);
    for(size_t i=collar;i<b.vertices.size();++i){
        auto& v=b.vertices[i];float k=ramp(.024f,-.061f,v.p.z);
        v.p.y-=k*(.048f+.048f*(1.f-ramp(.0f,.069f,abs(v.p.x))));
        v.p.z-=k*.037f;
    }
    for(float s:{-1.f,1.f}){
        strap({{0,.104f,-.127f},{s*.044f,.157f,-.118f},{s*.104f,.223f,-.034f},
               {s*.082f,.228f,.097f}},.016f,.018f,green*.735f);
    }
    pocket({0,.025f,-.115f},{.24f,.225f,.065f},Webbing);
    pocket({0,-.062f,-.155f},{.222f,.104f,.043f},Harness);
    pocket({0,.041f,.177f},{.288f,.387f,.184f},Pack,1);
    b.ellipsoid({0,.229f,.166f},{.138f,.037f,.083f},Fabric,canvas,17,8);
    pocket({0,-.041f,.281f},{.236f,.158f,.048f},Pack,1);
    b.rod({-.142f,-.195f,.176f},{.142f,-.195f,.176f},.055f,.055f,Roll,vec3(1.f),19,true,.18f);
    for(float s:{-1.f,1.f}){
        strap({{s*.105f,.067f,.162f},{s*.138f,.174f,.114f},{s*.132f,.194f,.033f},
               {s*.143f,.169f,-.075f},{s*.124f,.104f,-.133f},{s*.125f,-.075f,-.125f}},
               .026f,.052f,canvas);
        strap({{s*.07f,.211f,.225f},{s*.082f,.199f,.272f},{s*.081f,.039f,.285f},
               {s*.082f,.011f,.311f},{s*.083f,-.097f,.303f}},.01f,.022f,buff*.726f);
        b.box({s*.082f,.061f,.297f},{.031f,.031f,.015f},Silver,oil);
        pocket({s*.147f,-.052f,-.114f},{.062f,.118f,.084f},Pouch);
        pocket({s*.161f,.015f,.201f},{.067f,.157f,.116f},Pouch,1);
        strap({{s*.132f,.168f,-.082f},{s*.127f,.122f,-.144f},{s*.131f,.029f,-.149f}},
              .013f,.031f,green);
        b.box({s*.134f,.082f,-.145f},{.045f,.022f,.013f},Graphite,oil);
        b.box({s*.134f,.082f,-.151f},{.033f,.01f,.007f},Fabric,buff);
        for(int i=0;i<4;i++){
            vec3 a=vec3(s*.146f,-.195f,.176f);
            tube(a+X*(s*.001f*i),a+X*(s*.001f*(i+1)),.053f-.011f*i,i%2==0?green:charcoal,Fabric);
        }
        tube({s*.079f,-.195f,.176f},{s*.094f,-.195f,.176f},.057f,oil,Fabric);
    }
    if(fine){
        for(int i=0;i<5;i++)b.box({0,.112f-.02f*i,-.149f},{.219f,.003f,.004f},Fabric,canvas);
        for(int i=0;i<17;i++)b.box({0,-.125f-i*.006f,-.114f},{.008f,.002f,.004f},Silver,oil);
    }
    apply(Chest);
}

void Tailor::leg(int i){
    float s=i?-1.f:1.f;
    cloth({{-.391f,.073f,.087f},{-.36f,.081f,.092f},{-.343f,.089f,.089f},
           {-.316f,.091f,.098f},{-.262f,.086f,.086f},{-.198f,.101f,.103f},
           {-.114f,.096f,.098f},{-.013f,.092f,.094f},{.039f,.084f,.084f}},
           Trousers,vec3(1.224f),.0063f);
    pocket({s*.08f,-.227f,.003f},{.058f,.121f,.127f},Pouch);
    beam({s*.098f,-.158f,.068f},{s*.096f,-.155f,-.071f},.028f,.029f,Fabric,green);
    if(fine)for(float t:{-1.f,1.f})b.rod({s*.101f,-.166f,t*.036f},{s*.118f,-.166f,t*.036f},.006f,.004f,Graphite,iron,7,true);
    apply(RightLeg+i);
    cloth({{-.309f,.059f,.066f},{-.285f,.072f,.078f},{-.267f,.069f,.073f},
           {-.242f,.082f,.086f},{-.231f,.073f,.082f},{-.208f,.08f,.082f},
           {-.168f,.074f,.082f},{-.11f,.07f,.081f},{-.056f,.079f,.084f},
           {.011f,.076f,.083f},{.044f,.071f,.076f}},Trousers,vec3(1.21f),.0057f);
    for(float y:{-.088f,.012f}){
        cloth({{y-.018f,.08f,.086f},{y+.018f,.081f,.086f}},Fabric,charcoal,.0004f);
    }
    b.ellipsoid({0,-.021f,-.064f},{.071f,.097f,.047f},Graphite,oil,14,8);
    patch({0,-.02f,-.108f},.102f,.112f,Knee);
    tube({.057f*s,0,0},{.086f*s,0,0},.039f,oil,Graphite);
    tube({.086f*s,0,0},{.094f*s,0,0},.032f,iron,Graphite);
    tube({.094f*s,0,0},{.095f*s,0,0},.021f,charcoal,Graphite);
    apply(RightShin+i);
    cloth({{-.081f,.058f,.135f,-.054f},{-.058f,.063f,.136f,-.056f},
           {-.029f,.061f,.128f,-.049f},{-.014f,.056f,.096f,-.027f},
           {.021f,.053f,.069f},{.086f,.061f,.067f},{.127f,.067f,.073f}},Laces,vec3(.927f),.0023f);
    b.ellipsoid({0,-.046f,-.124f},{.062f,.035f,.078f},Fabric,oil,15,8);
    b.box({0,-.072f,-.051f},{.119f,.025f,.257f},Fabric,charcoal);
    if(fine){
        for(int j=0;j<7;j++){
            float y=j*.016f,z=-.089f+.019f*ramp(0,.04f,y);
            for(float t:{-1.f,1.f}){
                vec3 p(.036f*t,y,z);
                tube(p,p-Z*.006f,.0053f,iron);
                beam(p-Z*.007f,{-.033f*t,y+.016f,z-.009f},.0041f,.0039f,Fabric,buff*.781f);
            }
        }
        for(int j=0;j<9;j++)b.box({0,-.085f,-.158f+.027f*j},{.112f,.006f,.017f},Fabric,charcoal);
    }
    apply(RightFoot+i);
}
void Tailor::arm(int i){
    float s=i?-1.f:1.f;
    if(i==0){
        cloth({{-.289f,.059f,.065f},{-.262f,.069f,.064f},{-.218f,.052f,.074f},
               {-.174f,.068f,.068f},{-.153f,.064f,.066f},{-.111f,.072f,.076f},{-.08f,.068f,.072f},
               {-.024f,.079f,.083f},{.024f,.074f,.082f},{.056f,.063f,.066f},{.061f,.014f,.019f}},
               Sleeve,vec3(.873f,.918f,.834f),.0041f);
        b.ellipsoid({0,.038f,0},{.074f,.033f,.079f},Fabric,green*.817f,16,9);
        b.box({s*.062f,-.093f,.0f},{.024f,.096f,.084f},Fabric,green);
    }else{
        b.ellipsoid({0,.004f,0},{.087f,.08f,.085f},Graphite,oil,fine?23:11,fine?13:6);
        b.ellipsoid({-.019f,.018f,0},{.078f,.073f,.09f},Graphite,iron*.814f,fine?27:12,fine?14:7);
        if(fine){
            for(int j=0;j<9;j++){
                float a=j*.292f;
                vec3 q(-.081f,.003f+.052f*cos(a),.053f*sin(a));
                tube(q,q-X*.012f,.003f,tin);
            }
            for(float t:{-1.f,1.f})
                strap({{-.082f,.046f,.023f*t},{-.068f,.037f,.068f*t},{-.023f,.018f,.094f*t},
                       {.028f,.01f,.075f*t}},.006f,.004f,charcoal);
        }
        tube({-.029f,.008f,0},{-.082f,.008f,0},.059f,iron);
        tube({-.082f,.008f,0},{-.087f,.008f,0},.044f,charcoal);
        tube({-.087f,.008f,0},{-.09f,.008f,0},.037f,iron);
        for(float t:{-1.f,1.f}){
            tube({t*.029f,-.04f,0},{t*.033f,-.249f,0},.021f,iron);
            tube({t*.029f,-.07f,0},{t*.031f,-.144f,0},.023f,oil);
            tube({t*.031f,-.151f,0},{t*.03f,-.21f,0},.013f,tin);
            beam({t*.043f,-.076f,-.037f},{t*.028f,-.231f,-.013f},.019f,.025f,Graphite,oil);
        }
        b.ellipsoid({0,-.111f,.007f},{.054f,.093f,.055f},Graphite,iron,16,9);
        if(fine)for(int j=0;j<7;j++)b.box({0,-.06f-j*.011f,-.043f},{.066f,.006f,.013f},Graphite,charcoal);
        tube({0,-.104f,-.054f},{0,-.243f,-.022f},.009f,tin);
    }
    apply(RightArm+i);
    if(!i){
        b.rod({0,.027f,0},{0,-.239f,0},.052f,.031f,Fabric,skin,16,true,.102f);
        cloth({{-.127f,.048f,.051f},{-.102f,.058f,.054f},{-.056f,.063f,.058f},{.032f,.061f,.056f}},
                Sleeve,vec3(1.25f),.005f);
        cloth({{-.137f,.057f,.05f},{-.131f,.064f,.06f},{-.105f,.069f,.069f},
               {-.093f,.06f,.067f}},Sleeve,vec3(1.326f));
        tube({0,-.217f,0},{0,-.246f,0},.037f,oil,Fabric);
        b.box({s*.031f,-.23f,0},{.021f,.041f,.042f},Graphite,iron);
    }else{
        tube({-.053f,0,0},{.044f,0,0},.043f,iron);
        tube({-.056f,0,0},{-.04f,0,0},.031f,charcoal);
        tube({-.059f,0,0},{-.053f,0,0},.022f,tin);
        tube(-up*.003f,-up*.253f,.032f,oil,Graphite);
        for(float t:{-1.f,1.f}){
            vec3 q(.026f*t,-.034f,.014f);
            tube(q,q-up*.177f,.014f,tin);
            tube(q-up*.032f,q-up*.077f,.017f,iron,Graphite);
            beam(q-Z*.036f,q-up*.161f-Z*.041f,.023f,.012f,Silver,iron);
        }
        b.ellipsoid({-.024f,-.126f,.008f},{.031f,.093f,.046f},Graphite,iron*.721f,16,11);
        tube({0,-.042f,-.041f},{0,-.19f,-.036f},.0081f,tin);
        tube({0,-.05f,-.041f},{0,-.106f,-.04f},.011f,oil);
        if(fine)for(int n=0;n<4;n++)tube({-.029f,-.12f+n*.017f,-.024f},
                {-.029f,-.116f+n*.017f,-.031f},.0022f,{.893f,.421f,.118f},Metal);
        tube({0,-.204f,0},{0,-.242f,0},.037f,iron);
    }
    apply(RightSleeve+i);
    b.ellipsoid({0,-.046f,0},{.029f,.058f,.051f},i?Graphite:Fabric,oil,14,10);
    for(int j=0;j<5;j++){
        float height=j==4?.041f:.08f-.006f*abs(j-1);
        vec3 q(j==4?-s*.019f:0,j==4?-.032f:-.082f,j==4?-.035f:(j-1.5f)*.02f);
        vec3 turn=q-up*height*.653f-X*(s*.012f)-Z*(j==4?.025f:0);
        vec3 tip=turn-up*height*.34f-X*.021f*s;
        b.rod(q,turn,.011f,.01f,i?Graphite:Fabric,i?iron:oil,fine?9:5,true);
        b.rod(turn,tip,.0104f,.008f,i?Graphite:Fabric,i?oil:skin,fine?9:5,true);
        if(i)b.ellipsoid(turn,vec3(.011f),Silver,iron,8,5);
    }
    apply(RightHand+i);
}
} // namespace
Batch explorer(bool distant){
    Tailor m(!distant);m.head();m.vest();
    for(int i=0;i<2;i++){m.leg(i);m.arm(i);}
    return std::move(m.model);
}
} // namespace isle::ringo
