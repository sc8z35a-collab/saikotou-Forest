#include "host.hpp"
#include "simulation.hpp"
#include "research.hpp"
#include <filesystem>
#include <set>

using namespace isle;
using namespace isle::lab;
namespace fs=std::filesystem;
int main(int argc,char** argv)try{
    require(argc==2,"lab OUTPUT");
    auto dir=fs::path(argv[1])/"at-station";
    fs::create_directories(dir);
    Storage disk=localDisk(dir.string());
    Island map;map.build(disk);
    auto& lab=*map.station;
    int n=0,triangles=0,placements=0;
    for(auto& pair:lab.names){
        const auto& k=lab.kits[pair.second];
        require(!k.poses.empty()&&k.radius>0&&k.radius<500,"empty model "+pair.first);
        for(auto g:{&k.geo.solid,&k.cabin,&k.glass}){
            for(auto& v:g->vertices)require(std::isfinite(length(v.p))&&std::isfinite(length(v.uv))&&
                    abs(length(v.n)-1.f)<.0015f,"invalid vertex in "+pair.first);
            for(auto id:g->indices)require(id<g->vertices.size(),"invalid triangle in "+pair.first);
            triangles+=int(g->indices.size()/3);
        }
        placements+=int(k.poses.size());
        for(auto& v:k.poses)require(std::isfinite(length(v.origin))&&std::isfinite(length(v.size)),"invalid instance");
    }
    float lowest=200.f,highest=-200.f;
    for(int z=0;z<=750;z++)for(int x=-175;x<=175;x++){
        float y=map.land.at(plane(datum)+vec2(x,z));
        lowest=min(lowest,y);highest=max(highest,y);
        require(y>datum.y+14.f,"chamber exceeds surface");
    }
    logMessage("Ground SL%+.2f .. %+.2f over 750 x 350 m footprint, main floor SL%.1f, pit SL%.1f",
        lowest,highest,datum.y,datum.y-drop);
    logMessage("%zu kits: %d unique triangles, %d placements",lab.kits.size(),triangles,placements);
    require(std::size(rooms)==70&&lab.fountains.size()>12&&lab.bunks.size()>=64,"furniture");
    for(auto p:buoys)require(map.land.at(p)<-.75f&&map.blocked(p,-.48f,1.71f,.269f,false),"stranded or passable buoy");
    for(auto p:turbines)require(map.land.at(p)<-.82f,"wind farm not in water");
    Simulation g;g.init(map,disk,false);g.restart(false);
    g.save.position=map.land.point(well+vec2(0,13));
    g.camBase=g.player().y;
    auto& l=g.save.lift;
    constexpr float dt=1.f/60.f;
    float meters=0,dy=0;
    auto tick=[&](bool full){
        vec3 old=g.player();
        if(full)g.advance(dt);else g.walkStep(dt);
        n++;meters+=distance(plane(old),plane(g.player()));
        dy=max(dy,abs(old.y-g.player().y));
        require(length(g.player()-old)<.32f,"discontinuous travel");
        require(!g.inWater&&g.save.vitals.health>.98f,"swimming or damage underground");
        if(n%31==0){
            auto eye=g.follow().eye;
            require(std::isfinite(length(eye))&&length(eye-g.player())<4.72f,"camera");
            if(below(g.player())&&g.player().y<10.f)require(below(eye)&&g.beneathRoof(),"camera outside rock or missing roof");
        }
    };
    string context="approach";
    auto go=[&](float x,float z,float height=0,bool full=false){
        vec2 goal=plane(datum)+vec2(x,z);
        int count=160+int(52*distance(goal,plane(g.player())));
        while(count-->0){
            vec2 d=goal-plane(g.player());
            if(length(d)<.056f)break;
            g.save.yaw=atan(d.x,-d.y);
            g.moveAxis=vec2(0,-clamp(length(d)*1.766f,.26f,.76f));
            tick(full);
        }
        auto q=g.player()-datum;
        if(count<=0||abs(q.y-height)>.087f){
            logMessage("%s blocked at (%.3f, %.3f, %.3f) heading to (%.3f, %.3f, %.3f), stage=%d",
                context.c_str(),q.x,q.y,q.z,x,height,z,l.stage);
            throw std::runtime_error("station walk");
        }
    };
    auto resume=[&](){
        require(g.store(),"write save");
        Simulation other;other.init(map,disk);
        require(other.player()==g.player()&&other.ready()&&!other.inWater&&other.inCover,"resume station");
        require(other.save.lift.valid()&&other.save.lift.position==l.position&&
            other.save.lift.phase==l.phase&&other.save.lift.stage==l.stage,"resume drive");
        if(l.stage==2){
            for(int i=0;i<45;i++){other.advance(dt);tick(true);}
            require(distance(other.player(),g.player())<.001f,"elevator resume continuity");
        }
    };
    auto ride=[&](bool descent){
        int moving=0;
        g.moveAxis=vec2(0);
        for(int i=0;i<1460;i++){
            float level=l.floor();
            tick(true);
            require(l.valid(),"invalid lift phase");
            require(abs(l.floor()-level)<.0576f&&abs(g.player().y-l.floor())<.021f,"lift floor discontinuity");
            require((l.floor()-level)*(descent?-1:1)>=-.001f,"wrong lift direction");
            if(l.stage==2){
                require(!l.open(false)&&!l.open(true),"opened shaft while moving");
                require(l.collide({0,2.26f},lobby.y,1.722f,.26f)&&l.collide({0,-2.26f},datum.y,1.722f,.26f),
                       "unguarded landing");
                if(++moving==379)resume();
            }
        }
        require(moving>1070&&moving<1160&&l.stage==0&&l.open(!descent)==1&&l.open(descent)==0,"incomplete lift trip");
        require(l.armed==0&&abs(g.player().y-(descent?datum.y:lobby.y))<.012f,"unexpected lift return");
        logMessage("55 m %s passed, %d frames at 60Hz including mid-stroke save",descent?"descent":"ascent",moving+45);
    };
    go(0,744,travel,true);
    go(0,738,travel,true);ride(true);
    go(0,731,0,true);
    std::set<string> visited;
    for(int run:{1,0,2}){
        float lane=runs[run].x+(run==2?2.36f:0.f);
        if(run==0){go(0,55);go(lane,55);}
        if(run==2){go(-118,695);go(lane,695);}
        for(int j=0;j<int(std::size(rooms));++j){
            auto& cell=rooms[run==0?j:std::size(rooms)-1-j];
            if(cell.rail!=run)continue;
            context=cell.id;
            auto inside=[&](float x,float z,float h=0.f){
                vec2 p=plane(cell.station()+yawed({x,0,z},cell.yaw())-datum);
                go(p.x,p.y,h);
            };
            go(lane,cell.z);inside(0,2.921f);
            require(g.inCover&&below(g.player()),"exposed room "+context);
            if(cell.bay()){
                resume();
                for(float s:{-1.f,1.f}){
                    float z=s<0?12.f:44.f;
                    inside(0,2.937f);inside(s*62.f,2.937f);
                    inside(s*62.f,z);inside(s*27.f,z,-drop);resume();
                    inside(s*62.f,z);inside(s*62.f,2.937f);inside(0,2.937f);
                }
                logMessage("%s gallery and both stairs passed (72 steps each)",cell.id);
            }
            go(lane,cell.z);
            visited.insert(cell.id);
        }
        logMessage("Spine %d, %zu rooms verified",run,visited.size());
    }
    require(visited.size()==std::size(rooms),"missed rooms");
    for(int i=0;i<5;i++){
        context="cross-gallery "+std::to_string(i+1);
        float z=links[i];
        float sign=(i%2)?-1.f:1.f;
        if(!i){go(120.36f,z);go(150.f,z);}
        go(173.f*sign,z);go(-173.f*sign,z);float x=sign>0?-118.f:120.36f;go(i==4?0.f:x,z);
        if(i!=4)go(x,links[i+1]);
    }
    context="return";
    go(0,732);go(0,738,0,true);ride(false);go(0,749,travel,true);
    require(!g.beneathRoof()&&g.contact,"could not return outside");
    logMessage("Walked all %zu rooms and 5 cross passages in %d uninterrupted steps, %.1f m, max vertical step %.4f",
               visited.size(),n,meters,dy);
    fs::remove(dir/"strand.sav");fs::remove(dir);
    return 0;
}catch(const std::exception& e){logMessage("Failed: %s",e.what());return 1;}
