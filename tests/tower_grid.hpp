#pragma once
#include "tower.hpp"
#include "architecture.hpp"
#include <fstream>
namespace isle::inspection {
// Independent horizontal clearance audit. Work in plan space at 62.5 mm
// spacing including body clearance. The route runner then walks the paths
// in the actual controller instead of changing floors or position directly.
struct PlanGrid {
    static constexpr int K=16,W=28*K+1,H=24*K+1;
    vector<uint8_t> map=vector<uint8_t>(W*H);
    vector<int> parent=vector<int>(W*H,-1);
    const Vessel& house;
    vec2 base;
    int n;
    float floor;
    static int index(vec2 p){return W*(int(round(K*p.y))+H/2)+int(round(K*p.x))+W/2;}
    static vec2 pos(int j){return vec2(j%W-W/2,j/W-H/2)/float(K);}
    template<class Filter> void stamp(vec2 lo,vec2 hi,Filter apply,uint8_t value){
        ivec2 a=max(ivec2(1),ivec2(glm::floor((lo-base)*float(K)))+ivec2(W/2,H/2)-1);
        ivec2 b=min(ivec2(W-2,H-2),ivec2(glm::ceil((hi-base)*float(K)))+ivec2(W/2,H/2)+1);
        for(int v=a.y;v<=b.y;v++)for(int u=a.x;u<=b.x;u++){
            int i=u+v*W;
            if(apply(base+pos(i)))map[i]=value;
        }
    }
    PlanGrid(const Vessel& h,int level):house(h),base(h.site.center),n(level),floor(h.base+yard::Tower::level(level)){
        constexpr float r=.296f,ht=1.707f;
        for(auto& f:h.floors){
            if(abs(f.a-floor)>.087f)continue;
            stamp(f.center-f.size*.5f,f.center+f.size*.5f,[&](vec2 p){return f.contains(p,.011f);},1);
        }
        for(auto& f:h.floors){
            if(f.a<floor+.382f||f.a>floor+1.848f)continue;
            stamp(f.center-f.size*.5f,f.center+f.size*.5f,[&](vec2 p){return f.contains(p,.013f);},0);
        }
        for(auto& w:h.walls){
            if(floor+.028f>=w.hi.y||floor+ht+.019f<w.lo.y)continue;
            stamp(plane(w.lo)-r,plane(w.hi)+r,[&](vec2 p){return w.intersects(p,floor+.024f,ht,r);},2);
        }
        for(auto& w:h.rails){
            if(floor+.028f>=w.y1||floor+ht+.019f<w.y0)continue;
            vec2 end=w.start+w.edge;
            stamp(min(w.start,end)-r-w.width,max(w.start,end)+r+w.width,
                  [&](vec2 p){return w.blocks(p,floor+.024f,ht,r);},2);
        }
        std::queue<int> queue;
        int first=index({1.331f,.948f});
        require(map[first]==1,"obstructed lift landing");
        queue.push(first);parent[first]=first;
        while(!queue.empty()){
            int cur=queue.front();queue.pop();
            for(int d:{-W,W,-1,1}){
                int k=cur+d;
                if(parent[k]<0&&map[k]==1){
                    parent[k]=cur;queue.push(k);
                }
            }
        }
    }
    int nearest(vec2 p,float radius)const{
        int offset=int(ceil(radius*K)),from=index(p),chosen=-1;
        float best=radius;
        for(int i=-offset;i<=offset;i++)for(int j=-offset;j<=offset;j++){
            int q=from+i*W+j;
            if(q<0||q>=W*H||parent[q]<0)continue;
            float d=distance(p,pos(q));
            if(d<best){chosen=q;best=d;}
        }
        return chosen;
    }
    bool clear(vec2 a,vec2 b)const{
        int n=int(ceil(distance(a,b)*K*3))+1;
        for(int j=1;j<=n;j++){
            int q=index(mix(a,b,float(j)/n));
            if(parent[q]<0)return false;
        }
        return true;
    }
    vector<vec2> path(int dest)const{
        vector<vec2> result;
        int i=dest;
        while(i>=0){
            result.push_back(pos(i));
            if(parent[i]==i)break;
            int candidate=parent[i];
            while(parent[candidate]!=candidate&&clear(pos(i),pos(parent[candidate])))candidate=parent[candidate];
            i=candidate;
        }
        return result;
    }
    void debug(const std::filesystem::path& p)const{
        std::ofstream out(p/("audit-"+std::to_string(n)+".pgm"),std::ios::binary);
        out<<"P5\n"<<W<<" "<<H<<"\n255\n";
        for(int i=0;i<W*H;i++){
            int c=map[i]==2?34:map[i]==0?122:parent[i]<0?184:249;
            if(map[i]==1&&(i%K==0||((i/W)%K==0)))c-=18;
            out.put(char(c));
        }
    }
};
inline vector<vec2> doors(int n){
    vector<vec2> list;
    if(n==2)list={{5.686f,3.515f},{3.711f,-4.518f}};
    else if(n==11)list={{-4,3.417f},{4,3.417f},{1.116f,-4.495f}};
    else if(n==12)list={{-4,3.42f},{-4,-3.415f},{4,-3.415f}};
    else if(n>=14&&n<=17)list={{-4,3.42f},{4,-3.421f}};
    else if(n>=18)list={{.864f,4.496f}};
    else{
        list={{-4,3.417f},{4,3.417f}};
        if(n==4||n==6||n==7||n==8){list.push_back({-4,-3.418f});list.push_back({4,-3.418f});}
        else list.push_back({3.733f,-4.545f});
    }
    require(int(list.size())==yard::homesOn[n],"door schedule");
    return list;
}
inline void survey(Walk& t,const std::filesystem::path& path){
    auto& h=t.house;
    int b=0,bed=0,tap=0,blocked=0,entries=0;
    for(int n=1;n<=20;n++){
        PlanGrid g(h,n);
        auto check=[&](vec2 p,const char* what,float radius){
            if(g.nearest(p,radius)<0){
                logMessage("No path on %dF to %s (%.3f,%.3f)",n,what,p.x,p.y);blocked++;
            }
        };
        if(n>=2&&n<=19){
            for(auto p:doors(n)){entries++;check(p,"suite",.24f);}
            for(int side=0;side<4;side++)for(int i=0;i<(side<2?4:3);i++){
                if(!yard::balcony(n,side,i))continue;
                float k=(i-(side<2?1.5f:1.f))*5.4f;
                vec2 p=side<2?vec2(k,side==0?9.335f:-9.335f):vec2(side==2?11.974f:-11.974f,k);
                check(p,"balcony",.357f);b++;
            }
        }
        for(auto p:h.bunks)if(abs(p.y-g.floor-.65f)<.721f){check(plane(p)-g.base,"bed",2.035f);bed++;}
        for(auto p:h.taps)if(abs(p.y-g.floor-.86f)<.921f){check(plane(p)-g.base,"tap",1.891f);tap++;}
        g.debug(path);
    }
    logMessage("Survey of %d units, %d balconies, %d beds, %d taps: %d obstructions",entries,b,bed,tap,blocked);
    require(entries==49&&blocked==0,"room accessibility");
}
inline void visits(Walk& t){
    auto& h=t.house;
    t.go(0,5.441f);t.go(1.331f,4.588f);t.go(1.331f,.91f);
    t.settle(1450);
    t.go(1.331f,-1.337f);
    int visits=0,walked=0;
    for(int n=2;n<=19;n++){
        PlanGrid g(h,n);
        t.ride(1,n-1);
        t.go(1.331f,.94f);
        float y=yard::Tower::level(n);
        for(auto p:doors(n)){
            int nearest=g.nearest(p,.227f);
            require(nearest>=0,"apartment landing");
            auto route=g.path(nearest);
            for(auto i=route.rbegin();i!=route.rend();i++)t.go(i->x,i->y,y);
            t.settle(13);
            require(t.sim.beneathRoof(),"inside apartment");
            ++visits;
            for(auto q:route)t.go(q.x,q.y,y);
        }
        for(int side=0;side<4;side++)for(int i=0;i<(side<2?4:3);i++){
            if(!yard::balcony(n,side,i))continue;
            float k=(i-(side<2?1.5f:1.f))*5.4f;
            vec2 p=side<2?vec2(k,side==0?9.335f:-9.335f):vec2(side==2?11.974f:-11.974f,k);
            int nearest=g.nearest(p,.35f);
            require(nearest>=0,"balcony approach");
            auto route=g.path(nearest);
            for(auto it=route.rbegin();it!=route.rend();it++)t.go(it->x,it->y,y);
            t.settle(9);
            require(abs(t.local().y-y)<.022f,"balcony level");
            require(!t.sim.inWater,"unexpected water");
            if((++walked)%49==0)t.resume();
            for(auto q:route)t.go(q.x,q.y,y);
        }
        if(n==11||n==18)t.resume();
        t.go(1.331f,-1.312f);
    }
    t.ride(1,0);
    t.go(1.331f,4.092f,.15f);t.go(0,5.469f);t.go(0,13.565f);
    require(visits==49&&walked==182,"missing unit or balcony");
    logMessage("Walked onto %d real balconies",walked);
    logMessage("Walked through all %d entrances on actual floors. %d total ticks",visits,t.steps);
}
} // namespace isle::inspection
