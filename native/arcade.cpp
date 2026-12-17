#include "arcade.hpp"

namespace isle::yard {
namespace {
using namespace harukas;
void subtract(vector<Zone>& list,Zone cut){
    size_t count=list.size();
    auto add=[&](Zone z){if(z.w()>.001f&&z.d()>.001f)list.push_back(z);};
    for(size_t i=0;i<count;i++){
        Zone r=list[i];
        float x0=max(cut.l,r.l),x1=min(cut.r,r.r);
        float z0=max(cut.n,r.n),z1=min(cut.s,r.s);
        if(x0>=x1||z0>=z1)continue;
        list[i]={0,0,0,0};
        add({r.l,r.r,r.n,z0});add({r.l,r.r,z1,r.s});
        add({r.l,x0,z0,z1});add({x1,r.r,z0,z1});
    }
    list.erase(std::remove_if(list.begin(),list.end(),[](auto z){return z.w()<.001f;}),list.end());
}
}
void makeHarukas(Vessel& building){
    Arcade a(building);
    a.assemble();
}
void Arcade::assemble(){
    using namespace harukas;
    room.pieces.resize(ModelCount+1);
    // One shared, ribbed step. The renderer composes the moving escalators
    // from these castings with the exact pitch of each floor rise.
    auto& tread=room.pieces.back();
    tread.mesh.box({0,-.497f,0},{1.379f,1.006f,.999f},Titanium,graf);
    tread.mesh.box({0,.008f,.446f},{1.351f,.048f,.091f},Gel,{.971f,.599f,.058f});
    for(int i=-17;i<=17;i++){
        tread.mesh.box({i*.038f,.009f,-.049f},{.021f,.045f,.887f},Titanium,steel);
    }
    tread.bounds=.916f;
    fittings.resize(ModelCount-KitCount);
    room.storeys.reserve(levels);
    for(int k=0;k<levels;++k){
        f=label(k);y=benchmark[k];upper=benchmark[k+1];head=y+clearHeight(f);
        interior(false);
        outline();
        plateFloor();
        casing();
        if(f==1)groundApron();
        if(f==15||f==25||f==31||f==37||f==56)frameTruss();
        if(f==60)canopyRoof();
        for(auto z:shell)shelter(z.l,z.r,z.n,z.s,y-.214f,upper-.214f);
        auto exteriorGlass=std::move(room.glass);
        room.glass={};
        interior(true);
        shaftAndStairs();
        trim();
        dress();
        ceiling();
        room.storeys.push_back({y,std::move(room.cabin),std::move(room.glass)});
        room.cabin={};
        room.glass=std::move(exteriorGlass);
    }
    interior(false);
    for(int serial=firstLift;serial<lastLift;++serial)buildHoist(room,serial);
    require(rooms==340&&sweeps==128&&escalators==94,"High rise floor count disagreement");
}
void Arcade::outline(){
    using namespace harukas;
    shell.clear();cuts.clear();
    if(f<0){
        shell.push_back({west,east,north,south});
    }else if(f<=14){
        // The north-west cut-out is 18.10 x 11.00 m.
        shell.push_back({hotel,east,north,back});
        shell.push_back({west,east,back,south});
    }else if(f<=16){
        if(f==15)shell.push_back({hotel,east,north,back});
        shell.push_back({middle,east,back,terrace});
        shell.push_back({cantilever,east,terrace,south});
    }else if(f<=37){
        float notch=f==31||f==32?-21.4f:back;
        shell.push_back({hotel,east,notch,2.5f});
        shell.push_back({middle,east,2.5f,south});
        if(f<=18)shell.push_back({-52.2f,middle,6.2f,south});
    }else shell.push_back({hotel,east,back,terrace});
    for(float x:{stairLeft,stairRight})
        cuts.push_back(rectangle({x,stairAxis},4.24f,7.4f));
    for(auto& bank:banks){
        if(!bank.passes(f))continue;
        float left=bank.start.x-liftX-.045f;
        float right=bank.start.x+(bank.cars-1)*pitch+liftX+.045f;
        cuts.push_back({left,right,bank.start.y-liftZ-.031f,bank.start.y+liftZ+.113f});
    }
    for(int i=0;i<rises;++i)
        if(f==stepLevel(i)||f==next(stepLevel(i))){
            auto zone=rectangle(stepCentre(i),3.292f,run);
            bool have=false;
            for(auto w:cuts)if(length(w.center()-zone.center())<.01f)have=true;
            if(!have)cuts.push_back(zone);
        }
    // Air wells, natural light and a true open sky above the garden.
    if(f>=18&&f<=37)cuts.push_back({-8.46f,8.11f,-.52f,9.87f});
    if(f>=39&&f<=55)cuts.push_back({-8.12f,24.94f,-14.026f,-7.409f});
    if(f>=59)cuts.push_back({1.74f,25.346f,-18.515f,-2.948f});
}
void Arcade::plateFloor(){
    using namespace harukas;
    vector<Zone> blocks=shell;
    for(auto& hole:cuts)subtract(blocks,hole);
    float depth=f==-5?1.698f:f==15||f==37?.571f:.286f;
    int surface=f< -2||f==15||f==37||f==56?finish(1,1):
        f>=38&&f<=55?finish(0,4):f>=21&&f<=36?Carpet:polishedFloor;
    vec3 tone=surface==Carpet?vec3(.369f,.443f,.464f):surface==polishedFloor?vec3(.838f,.827f,.784f):white;
    for(auto& z:blocks){
        floor(z.l,z.r,z.n,z.s,y,depth,surface,tone);
        if(f!=-5){
            // Suspended ceiling with the same penetrations as the slab.
            float h=benchmark[index(f)-1]+clearHeight(label(index(f)-1));
            float delta=y-h;
            if(delta>depth+.015f){
                vec3 q=lift(z.center(),(y+h-depth)*.5f);
                box(q,{z.w(),delta-depth,z.d()},Plaster,f==16||f==38?steel:snow);
            }
        }
    }
    // A floor under the lower landing and a ceiling over the upper
    // landing. Between them the same space is a continuous shaft.
    for(float x:{stairLeft,stairRight}){
        auto q=rectangle({x,stairAxis},4.24f,7.4f);
        if(f==-5)floor(q.l,q.r,q.n,q.s,y,depth,concrete,white);
        if(f==60)box(lift(q.center(),head+.11f),{q.w(),.224f,q.d()},Plaster,white);
    }
    if(f==1)floor(west,hotel,north,back,y,.362f,concrete,white);
    // The setbacks leave horizontal terraces, not open ceilings.
    if(f==15||f==16||f==17||f==19||f==31||f==38){
        auto original=shell;
        int old=f;
        --f;outline();f=old;
        auto previous=std::move(shell);
        outline();
        for(auto& range:original)subtract(previous,range);
        for(auto z:previous){
            floor(z.l,z.r,z.n,z.s,y,.524f,finish(1,2),white);
            float h=benchmark[index(f)-1]+clearHeight(f-1);
            box(lift(z.center(),(h+y-.52f)*.5f),{z.w(),y-.52f-h,z.d()},Plaster,white);
        }
    }
    if(f==15){
        // Retain the actual 20.8 m cantilever above the shop frontage.
        for(float x:{-62.6f,-54.1f,-46.3f})
            box({x,y-.353f,19.78f},{.353f,.249f,32.45f},Satin,steel);
    }
}
void Arcade::trim(){
    using namespace harukas;
    if(f>=17&&f<=37){
        auto cage=[&](Zone z){
            for(float x:{z.l,z.r})railTop({x,z.n},{x,z.s},y);
            for(float t:{z.n,z.s})railTop({z.l,t},{z.r,t},y);
        };
        if(f>=18)cage({-8.46f,8.11f,-.52f,9.87f});
        if(f==17){
            box({-.17f,y+.036f,4.61f},{16.24f,.064f,10.03f},StoneTop,storm);
            for(int i=-2;i<=2;++i)placeKit(Planter,i*2.84f,4.68f);
        }
    }
    if(f>=38&&f<=56){
        if(f>=39&&f<=55){
            for(float x:{-8.12f,24.94f})railTop({x,-14.026f},{x,-7.409f},y);
            for(float z:{-14.026f,-7.409f})railTop({-8.12f,z},{24.94f,z},y);
        }
        for(float x:{-5.276f,9.034f,23.344f}){
            vec3 base(x,y,stairAxis);
            box(base+up*((upper-y)*.5f),{1.947f,upper-y,1.947f},Perforated,steel,true);
            for(float sign:signs){
                box(base+vec3(sign*1.087f,(upper-y)*.5f,0),{.112f,upper-y,2.235f},Titanium,steel);
                box(base+vec3(0,(upper-y)*.5f,sign*1.087f),{2.235f,upper-y,.079f},Slats,walnut);
                box(base+vec3(0,.064f,sign*1.14f),{2.16f,.038f,.03f},Warm,amber);
            }
        }
    }
    if(f>=59){
        for(float x:{1.74f,25.346f})railTop({x,-18.515f},{x,-2.948f},y,1.452f);
        for(float z:{-18.515f,-2.948f})railTop({1.74f,z},{25.346f,z},y,1.452f);
    }
    // Public cores have conventional floor numbers instead of HUD prompts.
    for(float x:{stairLeft,stairRight}){
        vec3 p(x+1.649f,y+1.644f,stairAxis+3.84f);
        plate(p,X*.507f,up*.505f,buttonCode(f),white,Z);
    }
}
void Arcade::inscription(vec3 p,vec3 right,float width,int key,vec3 color,float h){
    if(h==0)h=width*.234375f;
    plate(p,right*width,up*h,arcLabel+key,color,safe(cross(right,up)));
}
void Arcade::stripSign(vec3 p,vec3 r,float w,float h,int key){
    auto normal=safe(cross(r,up));
    strip(p-r*(w*.527f),p+r*(w*.527f),h+.048f,.085f,Titanium,bronze);
    inscription(p+normal*.045f,r,w,key,cream,h);
}
void Arcade::signStand(float x,float z,float w,int key){
    vec3 center(x,y+2.579f,z);
    stripSign(center,X,w,.467f,key);
    for(float side:signs){
        auto q=center+X*(w*.406f*side);
        line(q+up*.222f,{q.x,head,q.z},.013f,Titanium,steel,6);
    }
}
void Arcade::railTop(vec2 a,vec2 b,float base,float h){
    vec3 l=lift(a,base+.066f),r=lift(b,base+.066f),u=up*(h-.096f);
    face(l,r,r+u,l+u,Clear,glassBlue);
    strip(l,r,.116f,.089f,Titanium,steel);
    strip(l+u,r+u,.057f,.066f,Titanium,bronze);
    int n=int(ceil(distance(a,b)/1.66f));
    for(int i=0;i<=n;i++){
        auto p=mix(l,r,float(i)/n);
        line(p,p+u,.018f,Titanium,steel,5);
    }
    rail(a,b,base-.075f,base+h,.073f,false);
}
void Arcade::partition(vec2 a,vec2 b,int mat,float depth,bool lite){
    if(distance(a,b)<.003f)return;
    if(lite){
        window(a,b,y+.016f,head,1.57f,.034f,graf,true,false,glassBlue);
        return;
    }
    float h=head-y;
    strip(lift(a,y+h*.5f),lift(b,y+h*.5f),h,depth,mat,white);
    rail(a,b,y-.071f,head,depth);
}
void Arcade::opening(vec2 a,vec2 b,float center,float gap,int mat,float ht){
    auto axis=safe2(b-a);
    vec2 p=a+axis*center;
    vec2 l=p-axis*(gap*.5f),r=p+axis*(gap*.5f);
    partition(a,l,mat);partition(r,b,mat);
    float high=head-y-ht;
    if(high>0){
        strip(lift(l,head-.5f*high),lift(r,head-.5f*high),high,.153f,mat,white);
        rail(l,r,y+ht,head,.14f);
    }
    for(vec2 d:{l,r})box(lift(d,y+.5f*ht),{.181f,ht,.181f},Titanium,bronze,true);
    strip(lift(l,y+ht),lift(r,y+ht),.062f,.18f,Titanium,bronze);
}
} // namespace isle::yard
