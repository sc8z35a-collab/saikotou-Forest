#include "simulation.hpp"
#include <queue>

namespace isle::ringo {
namespace {
// These are neighbourhoods. The exact point and route are chosen again
// after each stop, including detours around the player's parked cars.
constexpr vec2 wander[]={
    {29,1231},{17,1215},{4,1225},{13,1244},{33,1238},{48,1221},
    {55,1201},{37,1192},{25,1210},{37,1228},{58,1239},{81,1244},
    {99,1234},{119,1245},{137,1260},{151,1281},{166,1300},
    {190,1309},{217,1314},{192,1311},{166,1301},{149,1280},
    {128,1258},{114,1245},{94,1241},{73,1245},{47,1242}
};
constexpr int nWander=int(std::size(wander));
bool dry(const Simulation& game,vec2 p,float radius,bool player=true){
    auto& map=game.world();
    vec3 q=map.land.point(p);
    if(q.y<map.land.water(p)+.29f||map.land.normal(p).y<.873f)return false;
    if(player&&distance(game.player(),q)<1.04f)return false;
    if(game.carBlocks(p,q.y+.03f,1.67f,radius))return false;
    for(auto& hut:game.save.huts)if(hut.built&&distance(p,plane(hut.center))<3.1f)return false;
    for(auto& camp:game.save.camps)if(camp.built&&distance(p,plane(camp.place))<1.25f)return false;
    // Stay on the beach and forest floor. Do not plan under decks.
    for(auto& h:map.houses)if(h.near(p)){
        for(auto& d:h.floors)if(d.contains(p,radius))return false;
    }
    for(auto& v:map.fleet)if(v.near(p)){
        for(auto& d:v.floors)if(d.contains(p,radius))return false;
    }
    return !map.blocked(p,q.y+.016f,1.68f,radius);
}
}

bool State::valid()const{
    return std::isfinite(length(feet))&&abs(feet.x)<560.f&&abs(feet.z)<1450.f&&
        abs(feet.y)<240.f&&abs(yaw)<=tau&&abs(cycle)<=tau&&abs(turn)<2.f&&
        rest>=0&&rest<=15.f&&gesture>=0&&gesture<3.f&&cooldown>=0&&cooldown<=41.f&&
        pace>=0&&pace<2.f&&destination>=0&&destination<nWander;
}

void Walk::start(Simulation& sim,int who){
    actor=who;
    path.clear();pause=obstructed=0;
    auto& s=sim.save.people[actor];
    s=State{};
    constexpr vec2 initial[]={{39.4f,1238.2f},{88.f,1241.f},{22.1f,1223.f},{5.7f,1209.8f}};
    constexpr int leg[]={0,12,3,2};
    vec2 p=initial[actor];
    s.destination=leg[actor];s.seed+=uint32_t(actor)*0xbc22944fu;
    for(int j=0;j<512;j++){
        vec2 c=p+rotate2(vec2(.52f*sqrt(float(j)),0),2.39996f*j);
        if(dry(sim,c,.53f)){p=c;break;}
    }
    s.feet=sim.world().land.point(p);
    s.yaw=actor==Apple?-1.03f:2.813f;
}

bool Walk::plan(const Simulation& sim){
    const auto& s=sim.save.people[actor];
    const auto& land=sim.world().land;
    Random rng(s.seed);
    vec2 here=plane(s.feet);
    vec2 goal=wander[s.destination]+vec2(rng(-2.9f,2.9f),rng(-2.9f,2.9f));
    vec2 delta=goal-here;
    goal=here+safe2(delta)*min(39.f,length(delta));
    // Bounded A* work for each leg, with a coarse grid and a finer swept
    // clearance check for the shortcut pass. Only evaluate visited cells.
    constexpr int w=91,origin=w*(w/2)+w/2,n=w*w;
    constexpr float stride=.96f;
    struct Node {
        float cost=1.e7f;
        int parent=-1;
        int status=0;
    };
    using Candidate=std::pair<float,int>;
    vector<Node> cells(n);
    std::priority_queue<Candidate,vector<Candidate>,std::greater<Candidate>> queue;
    auto point=[&](int i){return here+stride*vec2(i%w-w/2,i/w-w/2);};
    auto free=[&](int i){
        auto& c=cells[i];
        if(c.status==0)c.status=dry(sim,point(i),.483f)?1:-1;
        return c.status>0;
    };
    int best=origin;
    cells[origin]={0,-1,1};
    queue.push({0,origin});
    for(int j=0;!queue.empty()&&j<950;j++){
        int k=queue.top().second;queue.pop();
        if(cells[k].status==2)continue;
        cells[k].status=2;
        vec2 a=point(k);
        if(distance(a,goal)<distance(point(best),goal))best=k;
        if(distance(a,goal)<.88f)break;
        if(k%w==0||k%w==w-1||k/w==0||k/w==w-1)continue;
        for(int i:{-w-1,-w,-w+1,-1,1,w-1,w,w+1}){
            int l=k+i;
            if(cells[l].status==2||!free(l))continue;
            vec2 b=point(l);
            float dy=abs(land.at(b)-land.at(a)),d=distance(a,b);
            if(dy>.62f*d)continue;
            float cost=cells[k].cost+d+dy*1.9f;
            if(cost>=cells[l].cost||!dry(sim,(a+b)*.5f,.405f,k!=origin))continue;
            // Validate the transition as well as the two nodes. Near the
            // bluffs a short, steep notch can divide two level positions.
            bool open=true;
            for(float t:{.17f,.34f,.66f,.83f}){
                if(!dry(sim,mix(a,b,t),.398f,k!=origin)){open=false;break;}
            }
            if(!open)continue;
            cells[l].cost=cost;cells[l].parent=k;
            queue.push({cost+distance(b,goal)*1.19f,l});
        }
    }
    path.clear();
    if(best==origin)return false;
    vector<vec2> back;
    for(int j=best;j!=origin;j=cells[j].parent)back.push_back(point(j));
    auto clear=[&](vec2 a,vec2 b){
        float len=distance(a,b);
        // Check the first half-metre at stride resolution. A narrow strip of
        // steep terrain between grid samples can otherwise reject every step.
        if(a==here)for(float t=.025f;t<min(.55f,len);t+=.025f)
            if(!dry(sim,mix(a,b,t/len),.316f,false))return false;
        int n=int(ceil(len/.18f));
        for(int i=1;i<=n;i++){
            vec2 p=mix(a,b,float(i)/n);
            if(!dry(sim,p,mix(.315f,.364f,ramp(0,.95f,distance(p,here))),distance(p,here)>1.13f))return false;
        }
        return true;
    };
    while(!back.empty()){
        size_t m=back.size()-1;
        if(!clear(here,back[m])){
            if(path.empty()){
                // Walk away from a blind corner. Resetting the A* lattice
                // from the new point breaks a grid-aligned dead end.
                vec2 ahead=safe2(back[m]-here);
                for(float a:{.46f,-.46f,.97f,-.97f,1.49f,-1.49f,2.1f,-2.1f,pi}){
                    vec2 q=here+rotate2(ahead,a)*1.42f;
                    if(clear(here,q)){path.push_back(q);break;}
                }
            }
            break;
        }
        while(m&&clear(here,back[m-1]))--m;
        path.push_back(here=back[m]);back.resize(m);
    }
    std::reverse(path.begin(),path.end());
    return !path.empty();
}

void Walk::tick(Simulation& game,float dt){
    auto& s=game.save.people[actor];
    vec2 here=plane(s.feet);
    auto& land=game.world().land;
    vec3 observer=game.player()-s.feet;
    float range=length(observer);
    float playerYaw=atan(observer.x,-observer.z);
    float looking=angleDiff(s.yaw,playerYaw);
    s.cooldown=max(0.f,s.cooldown-dt);
    s.gesture=max(0.f,s.gesture-dt);
    s.rest=max(0.f,s.rest-dt);
    pause=max(0.f,pause-dt);
    // A single silent greeting for a nearby survivor, with line of sight.
    if(s.cooldown==0&&range<4.9f&&abs(observer.y)<1.64f&&abs(looking)<1.47f&&!game.driving()){
        vec3 eye=s.feet+up*1.53f,target=game.player()+up*1.42f;
        if(distance(game.world().camera(eye,target,.046f),target)<.19f){
            s.gesture=2.83f;s.cooldown=30.f;s.rest=3.31f;
        }else s.cooldown=.72f;
    }
    float look=range<6.f?clamp(looking,-1.f,1.f):.44f*sin(game.clock*.62f)*ramp(0,.87f,s.rest);
    s.turn=approach(s.turn,look,5.1f,dt);
    auto next=[&](){
        Random rng(s.seed);
        s.destination=(s.destination+1)%nWander;
        s.rest=rng(1.61f,5.76f);s.seed=rng.seed;
        path.clear();
    };
    if(pause==0&&s.rest<=0&&path.empty()&&!plan(game)){
        next();
        s.rest=.28f;
    }
    float moved=0;
    if(!path.empty()&&s.rest<=0&&pause<=0){
        vec2 aim=path.back(),dir=safe2(aim-here);
        float angle=angleDiff(s.yaw,atan(dir.x,-dir.y));
        s.yaw=std::remainder(s.yaw+clamp(angle,-dt*2.863f,dt*2.863f),tau);
        float step=min(distance(aim,here),dt*(actor==Scout?.77f:actor==Michael?1.082f:actor==Citrus?1.31f:1.18f)*
                         (1.f+.113f*sin(game.clock*.436f+actor))*
                         ramp(1.38f,.21f,abs(angle)));
        vec2 q=here+dir*step;
        if(step>.00001f){
            bool free=dry(game,q,.315f,false);
            for(int k=0;k<Count;k++)if(k!=actor){
                vec2 other=plane(game.save.people[k].feet);
                if(distance(q,other)<span[k]+span[actor]+.12f&&distance(q,other)<distance(here,other))free=false;
            }
            if(range<.944f&&distance(q,plane(game.player()))<distance(here,plane(game.player())))free=false;
            if(free){
                moved=distance(q,here);
                s.feet=land.point(q);obstructed=0;
                s.cycle=fmod(s.cycle+tau*moved/(1.24f*stature[actor]),tau);
            }else{
                obstructed+=dt;
                if(obstructed>.506f){
                    path.clear();pause=.132f;obstructed=0;
                    // Try a continuous sidestep at the edge of a locally
                    // blocked polygon before asking for a new path.
                    for(float angle:{.72f,-.72f,1.37f,-1.37f,2.06f,-2.06f,pi}){
                        vec2 elbow=rotate2(dir,angle);
                        bool ok=true;
                        for(int k=1;k<=34;k++){
                            vec2 v=here+elbow*(k*.034f);
                            if(!dry(game,v,.316f+.001f*k,false)||
                               (range<1.33f&&distance(v,plane(game.player()))<distance(here,plane(game.player())))){ok=false;break;}
                        }
                        if(ok){path.push_back(here+elbow*1.14f);break;}
                    }
                    if(path.empty()){next();s.rest=.415f;}
                }
            }
        }
        if(!path.empty()&&distance(aim,plane(s.feet))<.053f){
            path.pop_back();
            if(path.empty()&&distance(aim,wander[s.destination])<6.1f)next();
        }
    }else if(s.gesture>0)s.yaw=std::remainder(s.yaw+clamp(looking,-dt*2.13f,dt*2.13f),tau);
    s.pace=approach(s.pace,moved/(max(.00001f,dt)*stature[actor]),11.4f,dt);
}
} // namespace isle::ringo
