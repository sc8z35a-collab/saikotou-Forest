#include "render.hpp"
#include "marine.hpp"
namespace isle {
namespace yard {
// Keep the real profile of glass, decks, door openings and their long
// trim. Omit sub-pixel fasteners and upholstery stitching at long range.
// Never move facade vertices onto a coarse grid that can crack a seam.
Batch skyline(const Batch& original,int type){
    Batch result;
    float low=type>=firstModern?.069f:.047f;
    if(type==quayId||type==0)low=.081f;
    float threshold=square(low*low);
    vector<int> remap(original.vertices.size(),-1);
    auto add=[&](int k){
        if(remap[k]<0){
            remap[k]=int(result.vertices.size());
            result.vertices.push_back(original.vertices[k]);
        }
        result.indices.push_back(uint32_t(remap[k]));
    };
    for(size_t j=0;j<original.indices.size();j+=3){
        int a=original.indices[j],b=original.indices[j+1],c=original.indices[j+2];
        vec3 v=original.vertices[a].p;
        vec3 u=original.vertices[b].p-v,w=original.vertices[c].p-v;
        vec3 area=cross(u,w);
        if(dot(area,area)<threshold&&max(dot(u,u),dot(w,w))<.36f)continue;
        add(a);add(b);add(c);
    }
    return result;
}
} // namespace yard

void Renderer::drawLevels(const Vessel& v,VesselBatches& g,const Frame& f,bool glass,bool depth){
    vec3 base=lift(v.site.center,v.base);
    vec3 from=f.view.eye-base;
    float lateral=length(plane(from));
    for(int j=0;j<int(v.storeys.size());++j){
        auto& floor=v.storeys[j];
        auto& buf=g.levels[j];
        float height=abs(from.y-floor.level-1.44f);
        if(lateral>=42.f||height>6.91f){
            if(buf.active&&(height>12.7f||lateral>58.f))buf.destroy();
            continue;
        }
        if(depth&&height>5.48f)continue;
        if(!buf.active){
            buf.solid.load(floor.interior);
            buf.glass.load(floor.glass);
            buf.active=true;
        }
        (glass?buf.glass:buf.solid).draw(stats);
    }
    if(!v.pieces.empty()&&lateral<101.f){
        Frustum fr(depth?shadowVP:f.view.vp);
        vector<Instance> visible;
        for(size_t k=0;k<v.pieces.size();++k){
            auto& model=v.pieces[k];
            auto& buf=g.pieces[k];
            if(glass&&model.glass.indices.empty())continue;
            float far=(model.outdoor?79.f:21.f)*(depth?.81f:1.f)+model.bounds;
            visible.clear();
            for(auto& pose:model.poses){
                vec3 p(pose.origin);
                vec3 d=p-f.view.eye;
                if(!model.outdoor&&abs(d.y+1.38f)>4.91f)continue;
                if(dot(d,d)<far*far&&fr.visible(p,model.bounds))visible.push_back(pose);
            }
            if(visible.empty())continue;
            if(!buf.active){
                buf.solid.load(model.mesh);buf.glass.load(model.glass);
                buf.active=true;
            }
            (glass?buf.glass:buf.solid).draw(stats,visible);
        }
    }
    if(glass||lateral>47.f)return;
    for(auto& cabin:v.cabins){
        auto& h=passenger[cabin.serial];
        auto& l=f.navigation.lifts[cabin.serial];
        auto& gpu=vertical[cabin.serial];
        if(abs(from.y-l.y)<10.f)gpu.car.draw(stats,Instance(up*l.y));
        for(int j=0;j<2;j++){
            vector<Instance> instances;
            for(int k=0;k<h.stops;k++){
                if(abs(from.y-h.level(k))>10.f)continue;
                instances.emplace_back(vec3((j?1:-1)*h.gap*l.open(k),h.level(k),0));
            }
            gpu.leaves[j].draw(stats,instances);
        }
    }
}
} // namespace isle
