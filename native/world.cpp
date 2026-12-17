#include "world.hpp"
#include "vehicle.hpp"
#include "research.hpp"

namespace isle {
void Island::build(const Storage& files){
    land.load(files);
    cells.clear();cells.resize(cellsX*cellsZ);
    items.clear();itemCount=0;
    for(size_t i=0;i<houses.size();i++){
        auto& h=houses[i];
        h=Building{};h.site=sites[i];
        h.base=land.at(h.site.center);
        construct(h);
    }
    ruins={};fleet={};
    grow();
    coastline();
    gradeTrack();
    buildRuins();
    understory();
    prepareBerths();
    buildFleet();
    buildResearch();station->applyLighting(files);
    // Cut new access lanes only after all persistent foraging IDs are assigned.
    for(int id:{4,5,7})grade(approachRoad(id),land.at(parking[id].center));
    preparePrecincts();
    // The west switchback must be graded AFTER the villa's fill is in
    // place, otherwise the edge of its apron creates a severe crossfall.
    grade(approachRoad(6),land.at(estateCenter));
    buildAnnexes();
    // Keep the pull-offs clear without disturbing the generation
    // order or changing ids of resources in existing expeditions.
    for(auto& c:cells){
        auto& a=c.props;
        a.erase(std::remove_if(a.begin(),a.end(),[](const Prop& o){
            if(o.type<Thorn||o.type>LeafFall)return false;
            for(auto park:parking)if(length(plane(o.pos())-park.center)<5.2f)return true;
            return false;
        }),a.end());
    }
    for(int z=0;z<cellsZ;++z)for(int x=0;x<cellsX;++x){
        Cell& c=cells[z*cellsX+x];
        if(c.props.empty())continue;
        c.center={float(x*cellSize-Relief::cx)+cellSize*.5f,(c.low+c.high)*.5f+9,float(z*cellSize-Relief::cz)+cellSize*.5f};
        c.radius=sqrt(square(.5f*(c.high-c.low)+19)+square(cellSize*.7072f+10));
    }
    bakeAO();
}
float Island::ground(vec2 p,float before,float step,const lab::LiftState* car,const Navigation* nav)const{
    if(station&&lab::enclosed(p,before))
        return station->ground(p,before,step,car?*car:lab::LiftState{});
    float best=inPool(p)?fleet[estateId].base-.54f:land.at(p);
    for(int k=0;k<3;++k){
        const auto& shaft=passenger[k];
        if(fleet[shaft.site].cabins.empty()||!shaft.inCar(p-location(shaft)))continue;
        float y=fleet[shaft.site].base+(nav?nav->lifts[k].y:shaft.level(0));
        if(y<=before+step)best=max(best,y);
    }
    if(lab::inCanopy(lift(p,before)))best=max(best,lab::lobby.y);
    for(auto& house:houses){
        if(!house.near(p))continue;
        for(auto& f:house.floors)if(f.contains(p,.035f)){
            float y=f.y(p);
            if(y<=before+step&&y>best)best=y;
        }
    }
    for(const auto& site:ruins)if(site.near(p)){
        for(auto& f:site.floors)if(f.contains(p,.028f)){
            float y=f.y(p);
            if(y<=before+step)best=max(best,y);
        }
    }
    for(const auto& v:fleet){
        auto pose=displacement(nav,v.site.variant);
        vec2 q=pose.local(p);
        if(!v.near(q))continue;
        for(auto& d:v.floors)if(d.contains(q,.022f)){
            float y=d.y(q)+pose.delta.y;
            if(y<=before+step)best=max(best,y);
        }
    }
    if(length(p-headland)<3.53f)best=max(best,towerTread(p-headland,before,step));
    around(p,6,[&](const Prop& o){
        if(o.type<Rock||o.type>Shale||o.radius<=0)return;
        vec2 q=rotate2(p-plane(o.pos()),-o.model.origin.w);
        vec3 size=vec3(o.model.size);
        float k=square(q.x/size.x)+square(q.y/size.z);
        float y=o.pos().y+size.y*sqrt(max(0.f,1.f-k));
        if(k<1.0f&&y<=before+step)best=max(best,y);
    });
    return best;
}
bool Island::blocked(vec2 p,float bottom,float h,float r,bool cam,const lab::LiftState* car,const Navigation* nav)const{
    if(station){
        if(station->hits(p,bottom,h,r,cam,car?*car:lab::LiftState{}))return true;
        if(lab::enclosed(p,bottom))return false;
    }
    if(cam&&land.at(p)>bottom-r&&!inPool(p))return true;
    for(int k=0;k<3;++k){
        const auto& shaft=passenger[k];
        vec2 d=p-location(shaft);
        if(abs(d.x)>2.5f+r||abs(d.y)>2.5f+r||fleet[shaft.site].cabins.empty())continue;
        Ride liftCar=nav?nav->lifts[k]:Ride(shaft.level(0));
        if(liftCar.blocks(shaft,d,bottom-fleet[shaft.site].base,h,r))return true;
    }
    if(p.y>1270.f&&bottom<79.f&&lab::seaObstacle(p,bottom,r))return true;
    vec2 dw=p-wreck;
    if(dot(dw,dw)<square(7.f+r)&&bottom+h>.02f){
        // The stranded hull lists to starboard. Taper collision toward its bow
        // and keep the cargo separate so the sand behind it is walkable.
        vec2 q=rotate2(dw,-wreckYaw);
        float u=sat((q.x+3.72f)/7.58f);
        float breadth=(.38f+.92f*pow(max(.001f,sin(pi*u)),.59f))*(1.f-.64f*ramp(.86f,1.f,u));
        if(q.x>-3.73f-r&&q.x<3.95f+r&&abs(q.y-.23f)<breadth+r&&
           bottom<1.34f+.5f*square(2.f*u-1)-.24f*q.y-.09f*q.x)return true;
        if(bottom<2.84f&&square(q.x+.2f)+square(q.y-.66f)<square(.19f+r))return true;
        if(bottom<.92f)for(int i=0;i<3;i++){
            vec2 c=abs(rotate2(dw-crateOffset(i),-crateYaw(i)));
            if(c.x<.48f+r&&c.y<.38f+r)return true;
        }
    }
    for(const auto& house:houses){
        if(!house.near(p))continue;
        for(auto& w:house.walls)if((!cam||w.camera)&&w.intersects(p,bottom,h,r))return true;
        for(auto& f:house.floors)if(f.contains(p,.01f)){
            float y=f.y(p);
            if(y>bottom+(cam?.04f:jumpStep+.04f)&&y<bottom+h+.12f)return true;
        }
    }
    for(const auto& site:ruins)if(site.near(p)){
        for(auto& w:site.walls)if((!cam||w.camera)&&w.intersects(p,bottom,h,r))return true;
        for(auto& f:site.floors)if(f.contains(p,.02f)){
            float y=f.y(p);
            if(y>bottom+(cam?.041f:jumpStep+.04f)&&y<bottom+h+.12f)return true;
        }
    }
    for(const auto& vessel:fleet){
        auto pose=displacement(nav,vessel.site.variant);
        vec2 q=pose.local(p);
        if(!vessel.near(q))continue;
        float base=bottom-pose.delta.y;
        if(vessel.site.variant==dragonId&&nav&&nav->altitude>.31f){
            vec2 d=abs(q-dragonPier);
            if(!cam&&base<3.12f&&base+h>.8f&&d.x>3.438f-r&&d.x<3.623f+r&&d.y<1.01f+r)return true;
        }
        for(const auto& rail:vessel.rails)if((!cam||rail.camera)&&rail.blocks(q,base,h,r))return true;
        for(const auto& w:vessel.walls)if((!cam||w.camera)&&w.intersects(q,base,h,r))return true;
        for(const auto& f:vessel.floors)if(f.contains(q,.009f)){
            float surface=f.y(q)+pose.delta.y;
            if(surface>bottom+(cam?.036f:jumpStep+.017f)&&surface<bottom+h+.117f)return true;
        }
    }
    if(length(p-headland)<4.64f&&towerBarrier(p-headland,bottom,h,r,cam))return true;
    bool hits=false;
    around(p,7,[&](const Prop& o){
        if(hits||o.radius<=0)return;
        vec3 pos=o.pos();
        vec2 d=p-plane(pos);
        if(o.type==Coconut&&(cam||h>=1.f)){
            vec3 size=o.model.size;
            if(dot(d,d)>square(r+2.46f*size.x))return;
            float ty=palmHeight*size.y;
            if(bottom+h<pos.y||bottom>pos.y+ty)return;
            d=rotate2(d,-o.model.origin.w);
            vec2 a=palmLean(sat((bottom-pos.y)/ty))*size.x;
            vec2 b=palmLean(sat((bottom+h-pos.y)/ty))*size.x;
            vec2 span=b-a;
            float u=sat(dot(d-a,span)/max(1.e-7f,dot(span,span)));
            vec2 delta=d-mix(a,b,u);
            hits=dot(delta,delta)<square(o.radius+r);
            return;
        }
        if(dot(d,d)>square(o.radius+r))return;
        if(o.type<=Coconut)hits=bottom+h>pos.y&&bottom<pos.y+9*o.model.size.y;
        else if(o.type==Log){
            vec2 v=rotate2(d,-o.model.origin.w);
            hits=bottom<pos.y+.41f*o.model.size.y&&bottom+h>pos.y-.24f&&abs(v.x)<r+2.4f*o.model.size.x&&abs(v.y)<r+.27f*o.model.size.z;
        }else if(o.type>=Rock&&o.type<=Shale){
            vec2 v=rotate2(d,-o.model.origin.w);
            vec3 s=vec3(o.model.size);
            float h2=max(0.f,bottom-pos.y+(cam?0.f:jumpStep));
            hits=square(v.x/(s.x+r))+square(v.y/(s.z+r))+square(h2/s.y)<.99f&&bottom+h>pos.y-s.y*.53f;
        }
    });
    return hits;
}
vec3 Island::camera(vec3 pivot,vec3 target,float r,const lab::LiftState* car,const Navigation* nav)const{
    vec3 d=target-pivot;
    int steps=1+int(length(d)/.095f);
    for(int i=1;i<=steps;++i){
        vec3 p=pivot+d*(float(i)/steps);
        if(blocked(plane(p),p.y-r,r*2,r,true,car,nav))return pivot+d*(max(0.f,float(i)-1.4f)/steps);
    }
    return target;
}
void Island::grow(){
    // Candidate coordinates are jittered inside independent grid cells. Hashing the
    // cell index keeps the forest deterministic across Android and desktop builds.
    int totals[FormCount]={};
    auto open=[&](vec2 p){
        for(const auto& h:houses){
            vec2 d=abs(p-h.site.center);
            if(d.x<(h.site.villa?17.f:12.4f)&&d.y<(h.site.villa?15.f:12.4f))return false;
        }
        return length(p-strand)>8.f&&length(p-wreck)>6.f;
    };
    for(int k=0;k<3;++k){
        float spacing=k==0?4.95f:k==1?4.1f:3.5f;
        for(float z=-1430;z<1430;z+=spacing)for(float x=-531;x<532;x+=spacing){
            Random rnd(uint32_t((z+1500)*8)*1140071481U+uint32_t((x+600)*8)*31U+k*32661U);
            // Sequence every random draw that affects saved object identity.
            // Function argument evaluation order differs between GCC and Clang.
            float dz=rnd(.12,.88),dx=rnd(.12,.88);
            vec2 p=vec2(x,z)+vec2(dx,dz)*spacing;
            float y=land.at(p);if(y<-6.5f||!open(p))continue;
            vec4 m=land.soil(p);
            float slope=land.normal(p).y;
            float pine=ramp(36,115,y)*.76f+ramp(-300,-1160,p.y)*.61f;
            if(k==0){
                if(rnd()>m.z*1.28f||y<1.85f||m.y>.61f)continue;
                float scale=rnd(.63f,1.29f);
                Form type=Form(rnd.index(3));
                if(rnd()<pine)type=rnd()>.48?Spruce:Fir;
                else if(y<14&&rnd()<.43)type=Coconut;
                if(m.y>.12f)scale*=.75f;
                float radius=type==Banyan?.54f:type==Coconut?.24f:.36f;
                float shade=rnd(.73,1.14);
                plant(type,lift(p,y-.18f),rnd(0,tau),vec3(scale),shade,radius*scale);
                totals[type]++;
                if(type==Coconut&&rnd()<.41f){
                    float dist=rnd(1,3.2);
                    vec2 q=p+plane(lateral(rnd(0,tau)))*dist;
                    if(land.at(q)>0&&open(q))item(Nut,land.point(q,.13f),rnd(0,tau));
                }
            }else if(k==1){
                float coastal=ramp(6,-1,y)*(.93f-m.x*.76f);
                float rugged=ramp(.92f,.45f,slope);
                float chance=(.048f+.27f*rugged+.63f*coastal)*(1-ramp(.1,.78,m.y));
                if(rnd()>chance||land.spring(p)>=0)continue;
                float scale=rnd(.34f,1.4f)*(1.f+2.1f*coastal+1.36f*rugged);
                if(y<.25f&&y>-1.5f&&m.x>.74f)scale*=.62f;
                if(y<-3.3f)scale*=1.6f;
                float depth=rnd(.7f,1.38f)*scale;
                vec3 size(scale,rnd(.45f,1.14f)*scale,depth);
                Form t=Form(Rock+rnd.index(3));
                float shade=rnd(.72,1.13);
                plant(t,lift(p,y-.24f*size.y),rnd(0,tau),size,shade,max(size.x,size.z));
                totals[t]++;
            }else{
                if(y<.33f||slope<.73f)continue;
                if(rnd()<m.z*.61f){
                    Form type=rnd()<.11f?Young:(rnd()<.48f?Thorn:Fan);
                    float s=rnd(.55,1.41);
                    float shade=rnd(.72,1.16);
                    plant(type,lift(p,y-.05f),rnd(0,tau),vec3(s),shade);totals[type]++;
                    if(type==Thorn&&rnd()<.079f)item(Berries,lift(p,y+.72f*s),rnd(0,tau),1.12f);
                }else if(rnd()<.022f&&m.y<.36f&&y<2.5f){
                    float scale=rnd(.63f,1.08f);
                    float shade=rnd(.79,1.13);
                    plant(Log,lift(p,y+.11f),rnd(0,tau),vec3(scale),shade,2.55f*scale);
                }else if(rnd()<.035f&&m.y<.84f&&land.spring(p)<0){
                    Form type=y<1.2f&&rnd()>.4f?Shellfish:rnd()<.42f?Kindling:rnd()<.56f?Flint:Fungus;
                    float scale=rnd(.89,1.28);
                    item(type,lift(p,y+.038f),rnd(0,tau),scale);
                }
            }
        }
    }
    for(auto v:{vec2(26,1246.9f),vec2(17,1220),vec2(32,1235),vec2(15,1208.4f)})
        item(Nut,land.point(v,.14f),1.1f);
    for(int i=0;i<3;i++){
        item(Kindling,land.point({23.f+i*1.8f,1245.7f-3*i},.04f),1.32f*i);
        item(Flint,land.point({26.6f-2.1f*i,1243.9f-4*i},.08f),.82f*i);
    }
    item(Flask,land.point({29.5f,1252.2f},.07f),.73f);
    // Saplings and thickets have taken over the drip line. Keep the actual
    // stair treads, doorways, and the approaches through the arches clear.
    for(size_t n=0;n<houses.size();n++){
        auto& h=houses[n];
        Random rnd(uint32_t(n+7)*78293U);
        bool villa=h.site.villa;
        for(int i=0;i<(villa?106:73);i++){
            float side=(i&1)?-1.f:1.f;
            vec2 edge=villa?vec2(14.15f,10.82f):vec2(9.17f,7.08f);
            vec2 d;
            if(i%4<2)d=vec2{rnd(-1,1)*edge.x,side*(edge.y+rnd(.08f,4.7f))+(villa?0:1)};
            else d=vec2{side*(edge.x+rnd(.22,5.4f)),rnd(-1,1)*edge.y};
            if(d.y>0&&(abs(d.x)<2.36f||(villa&&abs(abs(d.x)-7.86f)<1.72f)))continue;
            float height=rnd(.47f,1.11f);
            Form t=i%23==0?Young:i%4==0?Thorn:i%3?Fan:Rush;
            vec2 p=h.site.center+d;
            float shade=rnd(.64,1.06);
            plant(t,land.point(p,-.053f),rnd(0,tau),vec3(height),shade);
        }
    }
    // Append fallen fronds after the original items to preserve save indices.
    initialItems=itemCount;
    vector<vec2> fronds{{16.3f,1230.4f},{31.5f,1227.2f},{1.5f,1219.f},{34.3f,1240.2f}};
    Random rake(12750813u);
    for(auto& cell:cells)for(auto& prop:cell.props){
        if(prop.type!=Coconut||rake()>.46f)continue;
        float direction=rake(0,tau);
        vec2 p=plane(prop.pos()+lateral(direction)*rake(1.6f,3.55f));
        float y=land.at(p);
        if(y>1.5f&&land.depth(p)<0&&land.normal(p).y>.966f&&open(p)&&!blocked(p,y,.77f,.36f))
            fronds.push_back(p);
    }
    for(vec2 p:fronds)item(PalmBundle,land.point(p,.058f),rake(0,tau));
    for(auto& p:palms){
        plant(Coconut,land.point(p.foot,-.17f),p.lean,{p.spread,p.height,p.spread},p.shade,.27f*p.spread);
        totals[Coconut]++;
    }
    logMessage("Forest %d trees, %d boulders, %d reusable item slots",totals[0]+totals[1]+totals[2]+totals[3]+totals[4]+totals[5],totals[6]+totals[7]+totals[8],itemCount);
}
void Island::detail(PlantPatch& patch,int x,int z)const{
    patch.x=x;patch.z=z;patch.props.clear();
    Random rnd(uint32_t(x)*16987U+uint32_t(z)*45893U);
    for(int i=0;i<182;i++){
        float dz=rnd(0,12),dx=rnd(0,12);
        vec2 p=vec2(x,z)*12.f+vec2(dx,dz);
        float y=land.at(p);if(y<-.45f||land.depth(p)>.012f)continue;
        vec4 m=land.soil(p);
        bool onPad=(abs(p.x-225.f)<3.7f&&p.y>1309.f)||
            all(lessThan(abs(p-estateCenter),vec2(21.5f,13.171f)))||
            all(lessThan(abs(p-towerCenter),vec2(14.5f,12.5f)));
        for(size_t k=civil.size();k<precincts.size();++k){
            auto d=abs(p-precincts[k]);
            onPad|=all(lessThan(d,clearanceSize(int(k))-vec2(.62f)));
        }
        if(onPad||(abs(p.x-mooring.x)<1.82f&&p.y>mooring.y-32.f&&p.y<mooring.y))continue;
        vec2 keep=abs(p-headland);
        if(keep.x<17.9f&&keep.y<9.3f)continue;
        if(abs(p.x-ravine.x)<3.6f&&abs(p.y-ravine.y)<52.f)continue;
        float amount=m.z,overgrown=0;
        for(const auto& h:houses){
            bool villa=h.site.villa;
            vec2 d=p-h.site.center;
            float side=max(abs(d.x)-(villa?14.f:8.85f),abs(d.y-(villa?0:1))-(villa?10.57f:7.08f));
            if(side<0){amount=0;break;}
            if(side>11.f)continue;
            float path=d.y>0?ramp(1.56f,2.96f,abs(d.x)):1.f;
            if(villa&&d.y>0)path*=ramp(.91f,1.97f,abs(abs(d.x)-7.86f));
            float clump=.68f+.21f*sin(1.21f*d.x+1.69f*d.y)+.27f*sin(d.y*.713f-d.x*.51f);
            overgrown=path*clump*ramp(10.8f,.17f,side);
            break;
        }
        float s=rnd(.47f,1.24f),shade=rnd(.7f,1.13f);
        float k=rnd();
        Form type=Tuft;
        if(k<.086f){
            type=Form(Rock+rnd.index(3));s*=rnd(.025f,.17f);shade*=1.06f;
        }else if(k<.144f&&y>.4f){
            type=rnd()<.43f?Branch:LeafFall;s*=rnd(.48,1.32);
        }else{
            if(y<1.02f||rnd()>max(overgrown*1.54f,(amount*.94f+.035f)*(1-ramp(.50,.88,m.y))))continue;
            type=k<.29f?Fan:k<.51f?Weed:k<.63f?Rush:k<.68f?Dry:Tuft;
            if(type==Fan)s*=.62f;
            if(m.y>.4f)s*=mix(.58f,1.11f,ramp(.05f,.54f,overgrown));
            if(i%2==0&&type==Tuft)s*=.64f;
        }
        float clearance=7.f;
        for(auto& site:parking)clearance=min(clearance,length(p-site.center));
        if(type>=Thorn&&type<Branch){
            if(clearance<3.7f)continue;
            s*=mix(.18f,1.f,ramp(3.7f,5.48f,clearance));
        }
        vec3 loc=lift(p,y+(type<Thorn?-.02f:type>=Branch?.02f:-.055f));
        vec3 size=vec3(s);
        if(type<Thorn)size.y*=.69f;
        patch.props.push_back({Instance(loc,rnd(0,tau),size,shade),0,type,-1});
    }
}
void Island::bakeAO(){
    constexpr int w=Relief::width,h=Relief::height;
    occlusion.assign(w*h,255);
    for(auto& c:cells)for(auto& prop:c.props){
        if(prop.type>Shale)continue;
        vec2 p=plane(prop.pos())+vec2(Relief::cx,Relief::cz);
        bool tree=prop.type<=Coconut;
        float r=tree?prop.model.size.x*5.7f:prop.radius*1.72f;
        int n=int(r)+1;
        for(int j=max(0,int(p.y)-n);j<=min(h-1,int(p.y)+n);j++)for(int i=max(0,int(p.x)-n);i<=min(w-1,int(p.x)+n);i++){
            float d2=dot(p-vec2(i,j),p-vec2(i,j))/square(r);if(d2>1)continue;
            float f=(tree?.205f:.54f)*square(1-d2)+(tree?.28f:.14f)*sat(1-9*d2);
            uint8_t& v=occlusion[j*w+i];v=uint8_t(max(65.f,v*(1-f)));
        }
    }
}
} // namespace isle
