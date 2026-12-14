// Host-only integration test. Build a conservative one-metre accessibility
// map, then use real locomotion and collision along every route. This file
// and its path data are never compiled into the Android game.
#include "host.hpp"
#include "simulation.hpp"
using namespace isle;
namespace {
constexpr int w=Relief::width,h=Relief::height;
constexpr int idx(int x,int z){return (z+Relief::cz)*w+x+Relief::cx;}
vec2 point(int id){return vec2(id%w-Relief::cx,id/w-Relief::cz);}
int index(vec2 p){return idx(int(round(p.x)),int(round(p.y)));}
struct Routes {
    vector<int> parent=vector<int>(w*h,-2);
    int first=index(strand);
    int connected=0;
    explicit Routes(const Island& map){
        for(int z=-1399;z<=1399;z++)for(int x=-499;x<=499;x++){
            float y=map.land.vertex(x,z);
            if(y>.53f)parent[idx(x,z)]=-1;
        }
        // A movement margin for a player's radius, turning inertia and
        // the trunks that bend away from their roots.
        for(auto& c:map.cells)for(auto& o:c.props){
            if(o.radius<=0||o.type>Log)continue;
            vec2 p=plane(o.pos());
            float radius=o.radius+(o.type==Coconut?1.08f:.73f);
            int n=int(ceil(radius));
            for(int z=int(p.y)-n;z<=int(p.y)+n;z++)for(int x=int(p.x)-n;x<=int(p.x)+n;x++){
                vec2 d=vec2(x,z)-p;
                if(dot(d,d)<radius*radius)parent.at(idx(x,z))=-2;
            }
        }
        for(auto& s:sites){
            ivec2 bounds=s.villa?ivec2(15,12):ivec2(10,10);
            for(int z=-bounds.y;z<=bounds.y;z++)for(int x=-bounds.x;x<=bounds.x;x++)
                parent[index(s.center+vec2(x,z))]=-2;
        }
        for(int z=-4;z<=4;z++)for(int x=-6;x<=6;x++)parent[index(wreck+vec2(x,z))]=-2;
        require(parent[first]==-1,"strand obstructed");
        vector<int> wave;
        wave.reserve(1800000);wave.push_back(first);parent[first]=first;
        while(connected<int(wave.size())){
            int i=wave[connected++];
            for(int off:{-w,1,w,-1,1-w,w+1,w-1,-w-1}){
                int next=i+off;
                if(parent[next]!=-1)continue;
                int dz=off>1?w:off<-1?-w:0;
                int dx=off-dz;
                if(dz&&dx&&(parent[i+dz]==-2||parent[i+dx]==-2))continue;
                int slope=abs(int(map.land.elevation[i])-int(map.land.elevation[next]));
                if(slope>(dx&&dz?212:154))continue;
                parent[next]=i;wave.push_back(next);
            }
        }
    }
    vector<vec2> to(vec2 end)const{
        int last=-1;
        float best=2.9f;
        for(int j=-3;j<=3;j++)for(int i=-3;i<=3;i++){
            int id=index(end+vec2(i,j));
            float d=length(point(id)-end);
            if(d<best&&parent[id]>=0){best=d;last=id;}
        }
        if(last<0)logMessage("Missing link at %.1f, %.1f",end.x,end.y);
        require(last>=0,"isolated destination");
        vector<vec2> path{end};
        int direction=0;
        while(last!=first){
            int delta=parent[last]-last;
            if(delta!=direction)path.push_back(point(last));
            direction=delta;last=parent[last];
        }
        std::reverse(path.begin(),path.end());
        return path;
    }
};
}
int main()try{
    Storage fs=localDisk("");
    Island map;map.build(fs);
    Routes routes(map);logMessage("Connected sample points %d",routes.connected);
    Simulation g;g.init(map,fs,false);
    auto check=[&](vec2 end,int home){
        auto path=routes.to(end);
        if(home>=0)path.push_back(sites[home].center+vec2(0,1.6f));
        g.restart(false);
        float distance=0;
        for(auto p:path){
            float start=length(p-plane(g.player()));
            int ticks=int(160+start*40);
            while(ticks-->0){
                vec2 delta=p-plane(g.player());
                if(length(delta)<.145f)break;
                g.save.yaw=atan(delta.x,-delta.y);
                g.moveAxis=vec2(0,-.61f);
                vec3 prev=g.player();
                g.walkStep(1.f/30);
                distance+=length(g.player()-prev);
            }
            if(ticks<0){
                auto x=g.player();
                logMessage("Blocked at %.2f %.2f %.2f moving toward %.2f %.2f, goal %.2f %.2f",
                           x.x,x.y,x.z,p.x,p.y,end.x,end.y);
                throw std::runtime_error("disconnected route");
            }
        }
        g.moveAxis=vec2(0);
        for(int j=0;j<30;++j)g.walkStep(1.f/30);
        if(home>=0)require(map.houses[home].inside(g.player()+up*.4f),"missed doorway");
        else require(map.land.spring(plane(g.player()))>=0,"missed pool");
        logMessage("Reached %s at %.0f,%.0f after %.0f m on foot",home>=0?"house":"spring",end.x,end.y,distance);
    };
    for(int i=0;i<int(sites.size());i++)check(sites[i].center+vec2(0,13.4f),i);
    for(auto p:springs)check(p,-1);
    return 0;
}catch(const std::exception& e){logMessage("Traversal failed: %s",e.what());return 1;}
