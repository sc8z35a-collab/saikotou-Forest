#pragma once
#include "architecture.hpp"
#include "arcade.hpp"

namespace isle::inspection {
namespace arc {
using namespace harukas;
// Rasterise the actual walkable floor, subtracting body-sized obstructions.
// The entrance to the west fire stair is the seed of each flood. Neither
// can a staircase nor an open lift supply a shortcut around blocked doors.
struct Audit {
    Walk& t;
    int missing=0,signs=0,bedCount=0,tapCount=0,lostBeds=0,lostTaps=0,rooms=0;
    static constexpr float dx=.2f;
    static constexpr int w=594,h=443;
    static constexpr vec2 corner{-69.36f,-38.58f};
    vector<uint8_t> cells=vector<uint8_t>(w*h);
    vector<int> pending;
    ivec2 index(vec2 q)const{return ivec2(round((q-corner)/dx));}
    vec2 at(int k)const{return corner+vec2(k%w,k/w)*dx;}
    int id(vec2 p)const{auto i=index(p);return i.y*w+i.x;}
    template<typename F> void scan(vec2 a,vec2 b,F body){
        auto l=clamp(index(min(a,b)),ivec2(1),ivec2(w-2,h-2));
        auto r=clamp(index(max(a,b)),ivec2(1),ivec2(w-2,h-2));
        for(int j=l.y;j<=r.y;j++)for(int i=l.x;i<=r.x;i++)body(j*w+i);
    }
    int f=0;
    float base=0;
    explicit Audit(Walk& a):t(a){pending.reserve(w*h);}
    void raster(int floorNumber){
        f=floorNumber;base=t.origin.y+fl(f);
        std::fill(cells.begin(),cells.end(),0);pending.clear();
        constexpr float r=.282f,body=1.741f;
        vec2 o=plane(t.origin);
        for(auto& d:t.house.floors){
            if(abs(d.a-base)>.045f||abs(d.b-base)>.045f)continue;
            scan(d.center-o-d.size*.5f,d.center-o+d.size*.5f,[&](int k){
                if(d.contains(at(k)+o,.015f))cells[k]=1;
            });
        }
        auto block=[&](vec2 a,vec2 b){
            scan(a-r,b+r,[&](int k){
                vec2 q=at(k);
                if(q.x>=a.x-r&&q.x<=b.x+r&&q.y>=a.y-r&&q.y<=b.y+r)cells[k]=0;
            });
        };
        for(auto& z:t.house.walls)if(z.hi.y>base+.023f&&z.lo.y<base+body)block(plane(z.lo)-o,plane(z.hi)-o);
        for(auto& a:t.house.rails)if(a.y1>base+.023f&&a.y0<base+body){
            auto pt=a.start-o;
            scan(min(pt,pt+a.edge)-1.f,max(pt,pt+a.edge)+1.f,[&](int k){
                if(cells[k]&&a.blocks(at(k)+o,base+.022f,body,r))cells[k]=0;
            });
        }
        for(int j=firstLift;j<lastLift;j++){
            auto& s=passenger[j];
            if(!banks[s.bank].passes(f))continue;
            block(s.at-vec2(s.x,s.z),s.at+vec2(s.x,s.z));
        }
        auto add=[&](int k){if(cells[k]==1){cells[k]=2;pending.push_back(k);}};
        add(id({stairLeft,stairAxis+4.372f}));
        for(size_t j=0;j<pending.size();j++){
            int k=pending[j];
            add(k-1);add(k+1);add(k-w);add(k+w);
        }
        if(pending.empty())logMessage("F%d empty seed",f);
    }
    void destination(vec2 p,const char* kind,float r=.421f){
        signs++;
        bool access=false,any=false;
        scan(p-r,p+r,[&](int k){if(distance(p,at(k))<=r){access|=cells[k]==2;any|=cells[k]!=0;}});
        if(!access&&missing++<29)
            logMessage("F%d: %s %s %.3f %.3f",f,any?"disconnected":"blocked",kind,p.x,p.y);
    }
    bool visible(vec3 p,bool bed){
        vec2 local=plane(p-t.origin);
        vec3 target=p+(bed?up*.184f:vec3(0));
        float limit=bed?2.274f:2.019f;
        for(float r:{.826f,1.161f,1.641f,1.902f,2.113f,.509f}){
            for(int j=0;j<32;++j){
                int k=id(local+plane(ray(tau*j/32.f,0,r)));
                if(cells[k]!=2)continue;
                vec3 a=lift(at(k)+plane(t.origin),base);
                if(distance(a+up*(bed?.58f:1.f),p)>limit)continue;
                vec3 eye=a+up*(bed?1.25f:1.37f);
                auto cast=t.map.camera(eye,target,bed?.05f:.04f,&t.sim.save.lift,&t.sim.save.navigation);
                if(distance(target,cast)<(bed?.118f:.101f))return true;
            }
        }
        return false;
    }
    void tour(){
        for(int k=0;k<levels;++k){
            raster(label(k));
            for(float x:{stairLeft,stairRight})destination({x,stairAxis+4.348f},"stairs");
            for(int j=firstLift;j<lastLift;++j){
                auto& s=passenger[j];
                if(banks[s.bank].serves(f))destination(s.at+vec2(0,s.z+.856f),"lift");
            }
            for(int j=0;j<rises;j++)for(float s:{-1.f,1.f}){
                if(f==stepLevel(j)||f==next(stepLevel(j)))
                    destination(stepCentre(j)+vec2(.814f*s,(f==stepLevel(j)?1:-1)*(run*.5f+1.11f)),"belt");
            }
            if(f==1){
                for(float x:{-32.f,0.f,35.f})destination({x,37.191f},"entrance");
                for(int i=0;i<3;++i)for(float x:{24.531f,31.731f,38.931f})
                    destination({x,-31.716f+i*8.123f},"train");
                destination({26.241f,33.416f},"control centre");
            }
            if(f==38)destination({7.325f,30.815f},"terrace");
            if(f==16){
                destination({-2.121f,-31.f},"garden");
                for(float z:{11.48f,28.77f})for(float x:{-56.f,-38.f,-20.f})
                    destination({x,z},"gallery",1.35f);
            }
            if(f>=39&&f<=55){
                float l=hotel+.233f;
                for(int i=0;i<10;++i){
                    bool large=i==0||i==9;
                    float x=l+(large?4.598f:3.862f);
                    for(float z:{-19.489f,-2.194f}){
                        destination({x,z},"hotel",.33f);++rooms;
                    }
                    l+=large?9.359f:6.7895f;
                }
            }
            for(auto v:t.house.bunks)if(abs(v.y-base-.58f)<1.12f){
                ++bedCount;
                if(!visible(v,true)&&lostBeds++<6)logMessage("F%d cannot reach bed %.2f %.2f",f,v.x-t.origin.x,v.z-t.origin.z);
            }
            for(auto v:t.house.taps)if(abs(v.y-base-1.f)<1.01f){
                ++tapCount;
                if(!visible(v,false)&&lostTaps++<9)logMessage("F%d cannot reach tap %.2f %.2f",f,v.x-t.origin.x,v.z-t.origin.z);
            }
        }
        logMessage("Routing: %d storeys, %d hotel rooms; disconnected %d/%d destinations, %d/%d beds, %d/%d taps",
            levels,rooms,missing,signs,lostBeds,bedCount,lostTaps,tapCount);
        require(rooms==340&&bedCount==int(t.house.bunks.size())&&tapCount==int(t.house.taps.size()),"facility count");
        require(missing==0&&lostBeds+lostTaps==0,"inaccessible amenities");
    }
};
} // namespace arc
} // namespace isle::inspection
