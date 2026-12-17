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
    bool complex=v.site.variant==arcId;
    for(int j=0;j<int(v.storeys.size());++j){
        auto& floor=v.storeys[j];
        auto& buf=g.levels[j];
        float height=abs(from.y-floor.level-1.44f);
        if(lateral>=(complex?115.f:42.f)||height>(complex?14.44f:6.91f)){
            if(buf.active&&(height>(complex?18.6f:12.7f)||lateral>(complex?133.f:58.f)))buf.destroy();
            continue;
        }
        if(depth&&height>(complex?9.8f:5.48f))continue;
        if(!buf.active){
            buf.solid.load(floor.interior);
            buf.glass.load(floor.glass);
            buf.active=true;
        }
        (glass?buf.glass:buf.solid).draw(stats);
    }
    if(!v.pieces.empty()&&lateral<(complex?146.f:101.f)){
        Frustum fr(depth?shadowVP:f.view.vp);
        vector<Instance> visible;
        for(size_t k=0;k<v.pieces.size();++k){
            auto& model=v.pieces[k];
            auto& buf=g.pieces[k];
            if(glass&&model.glass.indices.empty())continue;
            float rangeLimit=(model.outdoor?79.f:complex?38.f:21.f)*(depth?.81f:1.f)+model.bounds;
            visible.clear();
            for(auto& pose:model.poses){
                vec3 p(pose.origin);
                vec3 d=p-f.view.eye;
                if(!model.outdoor&&abs(d.y+1.38f)>(complex?10.12f:4.91f))continue;
                if(dot(d,d)<rangeLimit*rangeLimit&&fr.visible(p,model.bounds))visible.push_back(pose);
            }
            if(visible.empty())continue;
            if(!buf.active){
                buf.solid.load(model.mesh);buf.glass.load(model.glass);
                buf.active=true;
            }
            (glass?buf.glass:buf.solid).draw(stats,visible);
        }
    }
    if(glass||lateral>(complex?110.f:47.f))return;
    if(complex){
        using namespace harukas;
        vector<Instance> castings;
        for(int lane=0;lane<rises;lane++){
            int f0=stepLevel(lane);
            float lo=fl(f0),dy=rise(f0);
            vec2 c=stepCentre(lane);
            if(from.y<lo-3.f||from.y>lo+dy+5.2f||distance(c,plane(from))>31.f)continue;
            constexpr int count=28;
            float h=run/count,r=dy/count;
            float phase=fract(f.time*travelSpeed/sqrt(r*r+h*h));
            for(float sign:{-1.f,1.f})for(int j=-1;j<=count;j++){
                float t=j+sign*phase;
                float a=max(0.f,t),b=min(float(count),t+1.f);
                if(b-a<.002f)continue;
                vec3 q(c.x+.814f*sign,lo+b*r,c.y+run*.5f-h*(a+b)*.5f);
                castings.emplace_back(base+q,0,vec3(1,r+.023f,h*(b-a)));
            }
        }
        if(!castings.empty()){
            auto& proto=g.pieces.back();
            if(!proto.active){proto.solid.load(v.pieces.back().mesh);proto.active=true;}
            proto.solid.draw(stats,castings);
        }
    }
    for(auto& cabin:v.cabins){
        auto& h=passenger[cabin.serial];
        if(complex&&distance(plane(from),h.at)>51.f)continue;
        auto& l=f.navigation.lifts[cabin.serial];
        auto& gpu=vertical[cabin.serial];
        if(abs(from.y-l.y)<10.f){
            if(!gpu.car.resident())gpu.car.load(cabin.car);
            gpu.car.draw(stats,Instance(up*l.y));
        }
        for(int j=0;j<2;j++){
            vector<Instance> instances;
            for(int k=0;k<h.stops;k++){
                if(abs(from.y-h.level(k))>10.f)continue;
                instances.emplace_back(vec3((j?1:-1)*h.gap*l.open(k),h.level(k),0));
            }
            if(instances.empty())continue;
            if(!gpu.leaves[j].resident())gpu.leaves[j].load(cabin.leaves[j]);
            gpu.leaves[j].draw(stats,instances);
        }
    }
}
} // namespace isle
