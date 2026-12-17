#pragma once
#include "simulation.hpp"

namespace isle::photo {
struct Flora {
    const char *name;
    Form type;
    float width, focus, elevation;
};
constexpr Flora specimens[]={
    {"mushroom",Fungus,.54f,.111f,.24f},
    {"fern",BrackenFan,1.45f,.24f,.61f},
    {"pinecone",WoodCone,.342f,.071f,.498f},
    {"acorn",Acorns,.283f,.031f,.578f},
    {"fruit",Berries,.83f,-.014f,.32f},
    {"root",DriftRoot,3.26f,.206f,.27f}
};
// Photograph naturally spawned plants in place, including their actual
// neighbours, relief, shadows, and LOD. No separate studio models.
inline bool closeUp(const Island& map,Frame& frame,const string& name,float aspect,float angle=0){
    for(auto& item:specimens){
        const string label=item.name;
        if(name.compare(0,label.size(),label))continue;
        int number=name.size()>label.size()?std::stoi(name.substr(label.size())):0;
        vector<const Prop*> choices;
        for(auto& c:map.cells)for(auto& p:c.props)if(p.type==item.type){
            vec2 q=plane(p.pos());
            if(map.land.normal(q).y<.971f||map.land.depth(q)>-.14f)continue;
            if(map.blocked(q,p.pos().y+.05f,.47f,item.width*.224f))continue;
            choices.push_back(&p);
        }
        require(!choices.empty(),"no subjects for "+label);
        auto cost=[&](const Prop* p){
            vec2 a=plane(p->pos());
            return distance(a,strand)+1250.f*(1-map.land.normal(a).y)-65.f*p->model.size.w;
        };
        std::stable_sort(choices.begin(),choices.end(),[&](auto a,auto b){return cost(a)<cost(b);});
        const auto& prop=*choices.at(number%choices.size());
        vec3 scale=vec3(prop.model.size);
        vec3 focus=vec3(0,item.focus,0);
        if(item.type==WoodCone)focus+=vec3(.084f,0,.042f);
        float arm=item.width*(item.type==Fungus?1.22f:1.06f);
        vec3 eye(arm*sin(angle+.294f),arm*item.elevation,arm*cos(angle+.294f));
        auto at=[&](vec3 local){return prop.pos()+yawed(scale*local,prop.model.origin.w);};
        frame.actor=nullptr;frame.player=prop.pos();
        frame.view.set(at(focus+eye),at(focus),item.type==Fungus?34.f:33.f,aspect);
        frame.hour=10.72f;frame.storm=.06f;
        return true;
    }
    return false;
}
} // namespace isle::photo
