#include "habitat.hpp"
namespace isle {
void Island::preparePrecincts(){
    // Save files use persistent integer ids. Relocate any resource affected by
    // a foundation after generation, keeping its population and regrowth timer.
    for(int k=int(civil.size());k<14;k++){
        vec2 p=k==11?estateCenter:k==12?towerCenter:k==13?harukas::centre:precincts[k];
        vec2 half=k==11?vec2(21.391f,13.153f):k==12?vec2(14.2f,16.65f):k==13?vec2(51.8f,47.5f):clearanceSize(k);
        auto margin=[&](vec2 q){return length(max(abs(q-p)-half,vec2(0)));};
        float y=land.at(p),r=k==11?23.f:k==12?24.5f:k==13?32.5f:10.5f;
        vector<Prop> reset;
        for(auto& c:cells){
            auto& props=c.props;
            props.erase(std::remove_if(props.begin(),props.end(),[&](const Prop& prop){
                vec2 q=plane(prop.pos());float a=margin(q);
                if(k>=12&&a<.41f&&prop.id<0&&prop.type>=Thorn&&prop.type<=LeafFall)return true;
                if(k==13&&prop.id<0&&q.x<p.x-39&&q.x>p.x-78&&q.y>p.y-8&&q.y<p.y+47)return true;
                if(prop.type<=Coconut){
                    // Keep branches out of the living room view. Retain
                    // low ground cover and a wooded backdrop on both sides.
                    vec2 axis=k>=11?vec2(-.27f,.963f):vec2(.55f,.835f),d=q-p;
                    float depth=dot(d,axis);
                    if(depth>0&&depth<(k==11?41.f:k==12?51.f:k==10?30.f:24.f)&&
                       abs(dot(d,vec2(axis.y,-axis.x)))<(k==11?24.f:k==12?19.f:k==10?14.f:10.f))return true;
                }
                if(a>=r+1.82f)return false;
                if(prop.id<0){
                    if(prop.type<=Coconut&&a<(k==10?8.75f:7.11f))return true;
                    if(prop.type<=Log&&a<max(3.45f,prop.radius*1.76f))return true;
                    if(a<1.f)return true;
                }
                Prop replacement=prop;
                replacement.model.origin.y-=land.at(q);
                if(prop.id>=0&&a<.86f){
                    float sign=q.x>p.x?1.f:-1.f;
                    q.x=p.x+sign*(half.x+1.27f+.863f*fract(q.y*.463f));
                    replacement.model.origin.x=q.x;
                }
                reset.push_back(replacement);
                return true;
            }),props.end());
        }
        int d=int(ceil(half.y+r)),w=int(ceil(half.x+r));
        for(int v=-d;v<=d;v++)for(int u=-w;u<=w;u++){
            vec2 q=p+vec2(u,v);float a=margin(q);if(a>r)continue;
            int x=int(q.x)+Relief::cx,z=int(q.y)+Relief::cz;
            float elevation=mix(y,land.vertex(int(q.x),int(q.y)),ease(a/r));
            land.elevation[z*Relief::width+x]=uint16_t(round((elevation+64.f)*200.f));
            if(x%2==0&&z%2==0){
                auto& mask=land.soilMap[(z/2)*Relief::sw+x/2];
                float weight=1.f-ramp(.05f,r*.62f,a);
                mask.y=uint8_t(mix(float(mask.y),130.f+22.f*sin(u*1.14f+.38f*v),weight));
                mask.z=uint8_t(mask.z*(1.f-weight));
            }
        }
        for(auto q:reset){
            q.model.origin.y+=land.at(plane(q.pos()));
            if(q.id>=0)items[q.id].pos=q.pos();
            plant(q.type,q.pos(),q.model.origin.w,vec3(q.model.size),q.model.size.w,q.radius,q.id);
        }
    }
}
void Island::buildAnnexes(){
    for(int k=0;k<int(precincts.size());++k){
        auto& v=fleet[firstCivil+k];
        bool house=k>=int(civil.size());
        v.site={precincts[k]+anchorOffset(k),house,firstCivil+k};
        v.base=house?land.at(precincts[k]):pontoon-civil[k].floor;
        v.extent=clearanceSize(k)+abs(anchorOffset(k))+vec2(2);
        if(house)yard::modernHome(v,k-int(civil.size()));
        else yard::civilShip(v,k);
    }
    auto& house=fleet[estateId];
    house.site={estateOrigin,true,estateId};house.base=land.at(estateCenter);
    house.extent={46,27};
    yard::makeEstate(house);
    auto& high=fleet[towerId];
    high.site={towerCenter,true,towerId};high.base=land.at(towerCenter);
    high.extent={16.f,16.f};
    yard::makeTower(high);
    auto& arc=fleet[arcId];
    arc.site={harukas::centre,true,arcId};arc.base=land.at(arc.site.center);
    arc.extent={78.f,55.f};
    yard::makeHarukas(arc);
    arc.indexGeometry();
    high.indexGeometry();
}
float Island::lowHeadroom(vec2 p,float y)const{
    const auto& gt=fleet[firstCivil+2];
    vec2 d=abs(p-precincts[2]);
    if(d.x>2.47f||d.y>3.18f||abs(y-gt.base)>1.91f)return 0;
    return 1.f-ramp(0,.694f,max(d.x-1.764f,d.y-2.472f));
}
} // namespace isle
