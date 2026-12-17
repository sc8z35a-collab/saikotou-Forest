#include "world.hpp"
namespace isle {
namespace {
// Layer 0 holds the entire vertical stack of floor candidates. The next
// layers index barriers, rails and headroom in 8 x 12 x 8 metre cells.
constexpr int W=20,D=14,H=30;
int slot(ivec3 c){return (c.y*D+c.z)*W+c.x;}
ivec3 bin(vec3 q){
    return clamp(ivec3(floor((q+vec3(80,36,56))/vec3(8,12,8)))+ivec3(0,1,0),
        ivec3(0,1,0),ivec3(W-1,H,D-1));
}
}
void Vessel::indexGeometry(){
    sectors.clear();sectors.resize(W*D*(H+1));
    auto origin=lift(site.center,base);
    auto cover=[&](vec3 lo,vec3 hi,auto f){
        auto a=bin(lo-origin-vec3(1,3.125f,1)),b=bin(hi-origin+vec3(1));
        for(int y=a.y;y<=b.y;y++)for(int z=a.z;z<=b.z;z++)for(int x=a.x;x<=b.x;x++)
            f(sectors[slot({x,y,z})],sectors[slot({x,0,z})],y==a.y);
    };
    for(size_t i=0;i<walls.size();i++){
        auto& r=walls[i];
        cover(r.lo,r.hi,[&](CellList& s,CellList&,bool){s.walls.push_back(int(i));});
    }
    for(size_t i=0;i<rails.size();i++){
        auto& r=rails[i];
        vec2 d=r.start+r.edge;
        cover(lift(min(d,r.start)-r.width,r.y0),lift(max(d,r.start)+r.width,r.y1),
            [&](CellList& s,CellList&,bool){s.rails.push_back(int(i));});
    }
    for(size_t i=0;i<floors.size();i++){
        auto& d=floors[i];
        cover(lift(d.center-d.size*.5f,min(d.a,d.b)),lift(d.center+d.size*.5f,max(d.a,d.b)),
            [&](CellList& cell,CellList& column,bool first){
                cell.surfaces.push_back(int(i));
                if(first)column.surfaces.push_back(int(i));
            });
    }
}
const Vessel::CellList* Vessel::chunk(vec2 p,float y)const{
    return sectors.empty()?nullptr:&sectors[slot(bin(lift(p-site.center,y-base)))];
}
float Vessel::support(vec2 p,float top,float best)const{
    auto check=[&](const Deck& deck){
        if(!deck.contains(p,.022f))return;
        float y=deck.y(p);
        if(y<=top)best=max(best,y);
    };
    if(sectors.empty())for(auto& deck:floors)check(deck);
    else{
        auto c=bin(lift(p-site.center));c.y=0;
        for(int i:sectors[slot(c)].surfaces)check(floors[i]);
    }
    return best;
}
bool Vessel::obstacle(vec2 p,float baseY,float h,float r,bool cam)const{
    auto hit=[&](const Deck& d){
        if(!d.contains(p,.009f))return false;
        float level=d.y(p);
        return level>baseY+(cam?.036f:jumpStep+.017f)&&level<baseY+h+.117f;
    };
    auto cell=r<=.987f&&h<=2.98f?chunk(p,baseY):nullptr;
    if(cell){
        for(int i:cell->rails)if((!cam||rails[i].camera)&&rails[i].blocks(p,baseY,h,r))return true;
        for(int i:cell->walls)if((!cam||walls[i].camera)&&walls[i].intersects(p,baseY,h,r))return true;
        for(int i:cell->surfaces)if(hit(floors[i]))return true;
    }else{
        for(auto& rail:rails)if((!cam||rail.camera)&&rail.blocks(p,baseY,h,r))return true;
        for(auto& w:walls)if((!cam||w.camera)&&w.intersects(p,baseY,h,r))return true;
        for(auto& f:floors)if(hit(f))return true;
    }
    return false;
}
} // namespace isle
