#include "research.hpp"
namespace isle {
using namespace lab;
void Kit::bounds(){
    vec3 lo(1e6f),hi(-1e6f);
    for(auto* g:{&geo.solid,&glass,&cabin})for(auto& v:g->vertices){
        lo=min(lo,v.p);hi=max(hi,v.p);
    }
    center=(lo+hi)*.5f;
    radius=length(hi-lo)*.5f;
}
int Research::make(string name,int lighting,std::function<void(Builder&)> fn,Scene scene,float near){
    auto old=names.find(name);
    if(old!=names.end())return old->second;
    int id=int(kits.size());
    names[name]=id;
    Kit m;
    m.site={{0,0},false,0};m.lighting=lighting;m.scene=scene;m.nearDistance=near;
    Builder build(m);fn(build);
    m.bounds();kits.push_back(std::move(m));
    return id;
}
void Research::place(int id,vec3 p,float a,vec3 span,float code){
    auto& m=kits[id];
    m.poses.emplace_back(p,a,span,code);
    if(m.scene!=Scene::Floor&&m.scene!=Scene::Surface&&m.scene!=Scene::Shaft)return;
    auto point=[&](vec3 q){return p+yawed(q*span,a);};
    for(auto& wall:m.walls){
        vec3 lo=point(wall.lo),hi=point(wall.hi);
        walls.push_back({min(lo,hi),max(lo,hi),wall.camera});
    }
    // Module axes are always cardinal. Swap the run of a flight on
    // quarter turns and preserve the sign of its gradient.
    for(auto& f:m.floors){
        vec2 extent=abs(rotate2(f.size*plane(span),a));
        vec2 run=rotate2(f.across?vec2(1,0):vec2(0,1),a);
        bool reverse=run.x+run.y<0;
        float low=p.y+f.a*span.y,high=p.y+f.b*span.y;
        floors.push_back({plane(point(lift(f.center))),extent,reverse?high:low,reverse?low:high,abs(run.x)>.5f});
    }
    for(auto q:m.bunks)bunks.push_back(point(q));
    for(auto q:m.fountains)fountains.push_back(point(q));
}
void Research::wall(vec3 c,vec3 d,bool camera){walls.push_back({c-.5f*d,c+.5f*d,camera});}
void Research::floor(vec2 c,vec2 d,float y){floors.push_back({c,d,y,y});}
int Research::indexOf(vec2 p)const{
    ivec2 q=ivec2(glm::floor((p-plane(datum)+vec2(192.f,16.f))/16.f));
    return clamp(q.x,0,nx-1)+nx*clamp(q.y,0,nz-1);
}
void Research::finalize(){
    auto list=[&](vec2 lo,vec2 hi,int id,bool isDeck){
        int a=indexOf(lo-1.f),b=indexOf(hi+1.f);
        for(int j=a/nx;j<=b/nx;j++)for(int i=a%nx;i<=b%nx;i++){
            auto& block=index[j*nx+i];
            (isDeck?block.floors:block.walls).push_back(id);
        }
    };
    for(size_t i=0;i<walls.size();++i)list(plane(walls[i].lo),plane(walls[i].hi),int(i),false);
    for(size_t i=0;i<floors.size();++i){
        auto& f=floors[i];list(f.center-f.size*.5f,f.center+f.size*.5f,int(i),true);
    }
}
bool Research::hits(vec2 p,float y,float h,float r,bool camera,const LiftState& state)const{
    bool buried=enclosed(p,y);
    if(!buried&&!inHoist(p,9.f))return false;
    if(inHoist(p,1.f)&&state.collide(p-well,y,h,r))return true;
    const auto& b=index[indexOf(p)];
    for(auto id:b.walls){
        auto& w=walls[id];
        if((w.camera||!camera)&&w.intersects(p,y,h,r))return true;
    }
    if(buried){
        if(cabinDeck(p))return false;
        for(auto i:b.floors){
            auto& floor=floors[i];
            if(!floor.contains(p,.025f))continue;
            float surface=floor.y(p);
            if(surface>y+(camera?.031f:.435f)&&surface<y+h+.107f)return true;
        }
    }
    return false;
}
float Research::ground(vec2 p,float before,float step,const LiftState& state)const{
    if(cabinDeck(p))return state.floor();
    if(inHoist(p,.2f)&&before>lobby.y-1.54f)return lobby.y;
    float y=-1e4f;
    for(auto i:index[indexOf(p)].floors){
        auto& d=floors[i];
        if(!d.contains(p,.018f))continue;
        float v=d.y(p);
        if(v<=before+step)y=max(y,v);
    }
    // Bare rock, edges of the pit and solid partitions are impassable.
    return y< -999.f?lobby.y+20.f:y;
}
void Research::build(){
    kits.reserve(96);
    erect();networks();offshore();finalize();
    logMessage("Station %zu rooms, %zu models, %zu walls, %zu floors, %zu bunks",
        std::size(rooms),kits.size(),walls.size(),floors.size(),bunks.size());
}
void Island::buildResearch(){
    // Regrade only the entrance apron. All ground and collection ids were
    // generated before this step. Move items out of the lift foundation.
    auto margin=[](vec2 p){
        vec2 d=max(abs(p-well-vec2(0,1.76f))-vec2(8.21f,7.14f),vec2(0));
        return length(d);
    };
    vector<Prop> pending;
    for(auto& c:cells){
        auto& a=c.props;
        a.erase(std::remove_if(a.begin(),a.end(),[&](const Prop& o){
            vec2 p=plane(o.pos());
            float distance=margin(p);
            if(distance>11.f)return false;
            Prop item=o;
            item.model.origin.y-=land.at(p);
            if(distance<2.87f+o.radius){
                if(o.id<0)return true;
                p.x=well.x+(p.x>well.x?1.f:-1.f)*(11.94f+fract(1.247f*p.y));
                item.model.origin.x=p.x;
            }
            pending.push_back(item);return true;
        }),a.end());
    }
    for(int x=-20;x<=20;x++)for(int z=-20;z<=20;z++){
        vec2 p=well+vec2(x,z);
        float d=margin(p);
        if(d>10.52f)continue;
        int index=int(p.x)+Relief::cx+(int(p.y)+Relief::cz)*Relief::width;
        float y=mix(lobby.y-.061f,land.at(p),ramp(0,10.52f,d));
        land.elevation[index]=uint16_t(round((y+64)*200));
        if((x%2)==0&&(z%2)==0){
            auto& mask=land.soilMap[(int(p.x)+Relief::cx)/2+(int(p.y)+Relief::cz)/2*Relief::sw];
            mask.y=uint8_t(mix(237.f,float(mask.y),ramp(0,3.1f,d)));
            mask.z=uint8_t(mask.z*ramp(.82f,5.36f,d));
        }
    }
    for(auto o:pending){
        vec2 p=plane(o.pos());
        o.model.origin.y+=land.at(p);
        if(o.id>=0&&o.id<int(items.size()))items[o.id].pos=o.pos();
        auto& c=cell(p);c.low=min(c.low,o.pos().y);c.high=max(c.high,o.pos().y);
        c.props.push_back(o);
    }
    station=std::make_shared<Research>();
    station->build();
}
} // namespace isle

namespace isle {
void Research::applyLighting(const Storage& disk){
    auto bytes=disk.read("world/bounce.bin");
    uint32_t h[3]{};
    require(bytes.size()>sizeof(h),"Truncated laboratory illumination");
    std::memcpy(h,bytes.data(),sizeof(h));
    require(h[0]==0x4c414201u&&h[1]==kits.size()&&h[2]<24000000,"Invalid illumination header");
    Bytes raw(h[2]);
    uLongf size=raw.size();
    require(uncompress(raw.data(),&size,bytes.data()+sizeof(h),bytes.size()-sizeof(h))==Z_OK&&size==h[2],
            "Damaged laboratory illumination");
    size_t cursor=0;
    auto read=[&](size_t n){
        require(cursor+n<=size,"Invalid illumination data");
        cursor+=n;return &raw[cursor-n];
    };
    for(size_t i=0;i<kits.size();i++){
        auto& kit=kits[i];
        uint32_t meta[4]{};
        std::memcpy(meta,read(sizeof(meta)),sizeof(meta));
        size_t count=kit.geo.solid.vertices.size()+kit.cabin.vertices.size();
        require(meta[0]==i&&meta[1]==count&&meta[2]<2048&&meta[3]<2048,"Rebake laboratory shadows");
        std::memcpy(&kit.fieldBounds,read(sizeof(vec4)),sizeof(vec4));
        auto vis=read(count);
        for(auto geometry:{&kit.geo.solid,&kit.cabin}){
            for(auto& vertex:geometry->vertices)vertex.tint.a=*vis++;
        }
        kit.fieldSize={meta[2],meta[3]};
        if(meta[2]*meta[3]>0){
            auto n=meta[2]*meta[3];
            auto map=read(n);
            kit.floorField.assign(map,map+n);
        }
    }
    require(cursor==size,"Trailing laboratory illumination data");

    // A separate packet of direct and reflected illumination per kit.
    // Keep each packet compressed until demand-load on the rendering thread.
    raw=disk.read("world/irradiance.bin");size=raw.size();cursor=0;
    uint32_t start[2];
    std::memcpy(start,read(sizeof(start)),sizeof(start));
    require(start[0]==0x3149524c&&start[1]==kits.size(),"Bad light transfer version");
    for(auto& k:kits){
        uint32_t meta[5];
        std::memcpy(meta,read(sizeof(meta)),sizeof(meta));
        size_t vertices=k.geo.solid.vertices.size()+k.cabin.vertices.size();
        require(meta[0]==vertices&&meta[1]<=2048&&meta[2]<=2048&&meta[3]<=vertices/4,
                "Incompatible light transfer mesh");
        k.lightSize={meta[1],meta[2]};
        k.patches.resize(meta[3]);
        if(meta[3]){
            size_t n=meta[3]*sizeof(lab::LightPatch);
            std::memcpy(k.patches.data(),read(n),n);
            for(const auto& patch:k.patches){
                require(size_t(patch.first)+4<=vertices&&
                        (patch.first>=k.geo.solid.vertices.size()||
                         size_t(patch.first)+4<=k.geo.solid.vertices.size()),"Bad light patch");
            }
            require(meta[1]&&meta[2]&&meta[4],"Empty light packet");
            auto src=read(meta[4]);
            k.transport.assign(src,src+meta[4]);
        }
    }
    require(cursor==size,"Excess light transfer data");
}
} // namespace isle
