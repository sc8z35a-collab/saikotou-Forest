#include "simulation.hpp"

namespace isle {
namespace {
// Correct older saves only in the clearings whose elevations changed.
bool reworked(vec2 p){
    if(p.x>-241.f&&p.x<401.f&&p.y>805.f&&p.y<1393.f)return true;
    if(distance(p,harukas::centre)<131.f)return true;
    if(p.x>-273&&p.x<-159&&p.y>437&&p.y<590)return true;
    constexpr vec2 oldLandings[]={{-63,1191},{244,1205},{207,832},{-116,1213},{70,1127},{255,1004},
        {-300,521},{252,-746},{46,-1170},{-256,-285},{-55,1252}};
    for(auto center:oldLandings)if(all(lessThan(abs(p-center),vec2(19.f))))return true;
    for(auto center:precincts)if(all(lessThan(abs(p-center),vec2(27.f))))return true;
    return false;
}
template<class F> bool findSite(vec2 from,F accept){
    if(accept(from))return true;
    // Search nearby first, then broaden out to cover both banks of the inlet.
    for(int i=1;i<=4096;++i){
        float angle=2.39996323f*i;
        if(accept(from+vec2(cos(angle),sin(angle))*(1.173f*sqrt(float(i)))))return true;
    }
    return false;
}
}
void Simulation::adaptToTerrain(){
    const auto& map=world();
    const auto& land=map.land;
    for(auto& hut:save.huts){
        if(!hut.built||!reworked(plane(hut.center)))continue;
        bool occupied=hut.covers(player()+up*.36f);
        vec3 old=hut.center;
        findSite(plane(old),[&](vec2 q){
            if(land.depth(q)>-.27f||land.normal(q).y<.89f)return false;
            for(auto& other:save.huts)if(other.built&& &other!=&hut&&distance(plane(other.center),q)<6.42f)return false;
            for(auto& c:save.camps)if(c.built&&distance(plane(c.place),q)<3.97f)return false;
            Shelter placed{land.point(q),hut.yaw,1};
            if(!fitShelter(placed,false))return false;
            hut=placed;
            if(occupied)save.position+=placed.center-old;
            return true;
        });
    }
    for(auto& fire:save.camps){
        if(!fire.built||!reworked(plane(fire.place)))continue;
        findSite(plane(fire.place),[&](vec2 q){
            vec3 p=land.point(q);
            if(land.depth(q)>-.27f||land.normal(q).y<.89f||map.blocked(q,p.y,1.25f,.42f)||map.inside(p+up*.5f))return false;
            for(auto& hut:save.huts)if(hut.built&&distance(hut.center,p)<3.31f)return false;
            for(auto& c:save.camps)if(c.built&& &c!=&fire&&distance(c.place,p)<1.52f)return false;
            fire.place=p+up*.028f;
            return true;
        });
    }
    vec2 start=plane(player());
    if(!reworked(start))return;
    auto blocked=[&](vec3 p){
        if(map.blocked(plane(p),p.y+.024f,1.707f,.268f))return true;
        for(auto& hut:save.huts)if(hut.blocks(p+up*.024f,1.707f,.268f))return true;
        return false;
    };
    float floor=map.ground(start,player().y);
    for(auto& hut:save.huts)floor=max(floor,hut.deck(start));
    // Keep rooftop, interior, jump and open water saves intact. Recover only
    // when a new slope, obstruction, or a drop into the inlet requires it.
    if(!blocked(player())&&player().y>=floor-.035f&&
        (player().y<=floor+1.72f||player().y<land.water(start)-.49f))return;
    findSite(start,[&](vec2 q){
        if(land.depth(q)>-.23f||land.normal(q).y<.798f)return false;
        vec3 p=land.point(q);
        for(auto& hut:save.huts)p.y=max(p.y,hut.deck(q));
        if(blocked(p))return false;
        for(auto& fire:save.camps)if(fire.built&&distance(fire.place,p)<.86f)return false;
        save.position=p;
        return true;
    });
}
} // namespace isle
