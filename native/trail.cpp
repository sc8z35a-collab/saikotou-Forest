#include "world.hpp"
#include "vehicle.hpp"

namespace isle {
template<size_t N> static vector<vec2> sampleTrack(const vec2 (&p)[N]){
    constexpr int last=int(N)-1;
    vector<vec2> samples;
    for(int i=0;i<last;i++){
        vec2 a=p[max(0,i-1)],b=p[i],c=p[i+1],d=p[min(i+2,last)];
        int steps=int(ceil(distance(b,c)*2.5f));
        for(int j=0;j<steps;j++){
            float t=float(j)/steps;
            samples.push_back(.5f*(2.f*b+(c-a)*t+(2.f*a-5.f*b+4.f*c-d)*t*t+(3.f*(b-c)+d-a)*t*t*t));
        }
    }
    samples.push_back(p[last]);return samples;
}
// The existing forest path winds between the southern homestead and villa.
// Stay on the lower shoulder of the ridge and skirt both spring basins.
vector<vec2> forestTrack(){
    constexpr vec2 p[]={{20.65f,1207.45f},{33,1207},{45,1198},{56,1187},{75,1173},
        {91,1153},{113,1125},{133,1108},{154,1099},{176,1084},{184,1067},
        {185,1043},{190,1013},{195,985},{201,969},{215,958},{226,945},
        {225,932},{221,919},{224,904},{228,897}};
    return sampleTrack(p);
}
vector<vec2> headlandTrack(){
    constexpr vec2 p[]={{-159,1290},{-145,1281},{-131,1263},{-118,1249},
        {-101,1238},{-83,1224},{-53,1213},{-38,1212},{-22,1217},{-3,1219},
        {12,1217},{24,1214},{36,1205}};
    return sampleTrack(p);
}
vector<vec2> viaductTrack(){
    constexpr vec2 p[]={{228,1031},{216,1025},{207,1016},{197,1011},{190,1013}};
    return sampleTrack(p);
}
vector<vec2> approachRoad(int id){
    if(id==4){
        constexpr vec2 p[]={{-199,497.6},{-211,497.6},{-223,500},{-235,507},{-239,521},{-238,536},
            {-241,549},{-249,559},{-252,571}};
        return sampleTrack(p);
    }
    if(id==5){
        constexpr vec2 p[]={{159,891.5},{171,894},{185,900},{197,902},{210,904},{224,904}};
        return sampleTrack(p);
    }
    if(id==6){
        constexpr vec2 p[]={{192,1276.5},{178,1276.5},{165,1279},{156,1272},{153,1259},{149,1246},{145,1233},
            {139,1218},{127,1208},{117,1206}};
        return sampleTrack(p);
    }
    constexpr vec2 p[]={{72.5,1205},{87,1206},{104,1208},{117,1206},{121,1194},{118,1182},
        {111,1170},{96,1159},{91,1153}};
    return sampleTrack(p);
}
void Island::gradeTrack(){
    grade(viaductTrack(),19.82f);grade(headlandTrack(),21.32f);grade(forestTrack());
}
void Island::grade(const vector<vec2>& path,float bayHeight){
    vec2 lo=path.front(),hi=lo;
    for(vec2 p:path){lo=min(lo,p);hi=max(hi,p);}
    int x0=int(floor(lo.x))-13,z0=int(floor(lo.y))-13;
    int w=int(ceil(hi.x))-x0+14,h=int(ceil(hi.y))-z0+14;
    // Project the narrow strip only. The rest of the island and the baseline
    // relief used by the seeded item generator are untouched.
    struct Station {float d2=121;int k=-1;float t=0;};
    vector<Station> field(w*h);
    vector<float> heights(path.size()),grade(path.size());
    for(size_t i=0;i<path.size();i++){
        vec2 p=path[i];
        heights[i]=land.at(p);
        if(!i)continue;
        vec2 a=path[i-1],v=p-a;
        int cx=int(round(p.x))-x0,cz=int(round(p.y))-z0;
        for(int j=max(0,cz-11);j<=min(cz+11,h-1);j++)for(int k=max(0,cx-11);k<=min(cx+11,w-1);k++){
            vec2 d=vec2(k+x0,j+z0)-a;
            float t=sat(dot(d,v)/max(.00001f,dot(v,v)));
            d-=v*t;
            auto& s=field[j*w+k];float dist=dot(d,d);
            if(dist<s.d2)s={dist,int(i-1),t};
        }
    }
    bool switchback=path.front()==parking[6].center;
    float run=0;
    for(int i=0;i<int(path.size());++i){
        if(i)run+=length(path[i]-path[i-1]);
        float sum=0,total=0;
        for(int j=max(0,i-56);j<=min(i+56,int(path.size())-1);++j){
            float wt=exp(-square((j-i)*.042f));sum+=heights[j]*wt;total+=wt;
        }
        grade[i]=sum/total;
        if(bayHeight>0){
            // Flatten the parking bay, then follow the contour downhill.
            grade[i]=mix(bayHeight,grade[i],ramp(5.f,25.f,distance(path.front(),path[i])));
            if(switchback){
                float formed=mix(bayHeight,5.49f,ramp(6.f,77.f,run));
                grade[i]=mix(formed,grade[i],ramp(58.f,83.f,run));
            }
        }
    }
    auto projection=[&](vec2 p)->Station{
        int x=int(round(p.x))-x0,z=int(round(p.y))-z0;
        if(x<0||x>=w||z<0||z>=h)return {};
        int seed=field[z*w+x].k;
        if(seed<0)return {};
        // Off-grid props need their own closest point. Projecting against the
        // nearest grid vertex can send a trunk along the road instead of aside.
        Station nearest;
        for(int i=max(0,seed-10);i<=min(int(path.size())-2,seed+10);i++){
            vec2 d=p-path[i],v=path[i+1]-path[i];
            float t=sat(dot(d,v)/max(.00001f,dot(v,v)));
            d-=v*t;
            if(dot(d,d)<nearest.d2)nearest={dot(d,d),i,t};
        }
        return nearest;
    };
    auto level=[&](vec2 p,Station s){
        auto k=s.k;
        vec2 d=path[k+1]-path[k];
        float t=sat(dot(p-path[k],d)/max(.00001f,dot(d,d)));
        float bank=length(p-mix(path[k],path[k+1],t));
        return mix(grade[k],grade[k+1],t)-.015f*min(3.f,bank);
    };
    // Preserve prop and resource indices from earlier saves. Relocate only
    // obstructions inside the driving corridor to the adjacent verge.
    vector<Prop> moved;
    for(auto& cell:cells){
        auto& props=cell.props;
        props.erase(std::remove_if(props.begin(),props.end(),[&](const Prop& o){
            vec2 q=plane(o.pos());
            auto s=projection(q);
            if(s.k<0||s.d2>110.f||o.type==WovenBed||o.type==Ration||o.type==Flask)return false;
            bool palm=false;
            if(o.type==Coconut)for(auto& p:palms)if(distance(p.foot,q)<.02f)palm=true;
            if(palm||inside(o.pos()+up*.55f))return false;
            auto v=o;
            v.model.origin.y-=land.at(q);
            vec2 middle=mix(path[s.k],path[s.k+1],s.t);
            vec2 dir=safe2(q-middle);
            if(length(dir)<.2f)dir=vec2(1,0);
            float separation=length(q-middle);
            if(o.id<0&&o.type<=Log){
                float gap=(distance(middle,path.front())<5.f&&bayHeight>0?6.91f:3.44f)+min(3.7f,o.radius)+(o.type==Coconut?.84f:0.f);
                if(separation<gap){
                    q=middle+dir*(gap+.39f*fract(21.33f*q.x));
                    v.model.origin.x=q.x;v.model.origin.z=q.y;
                }
            }else if(o.id<0&&o.type<Branch&&separation<3.45f){
                if(separation<2.28f)return true;
                v.model.size.y*=ramp(2.28f,3.45f,separation);
            }
            moved.push_back(v);return true;
        }),props.end());
    }
    for(int j=0;j<h;j++)for(int i=0;i<w;i++){
        auto& s=field[j*w+i];
        if(s.k<0)continue;
        int x=x0+i,z=z0+j;
        vec2 pos(x,z);
        float d=sqrt(s.d2);
        float bay=bayHeight>0?1.f-ramp(4.6f,10.91f,distance(pos,path.front())):0.f;
        float blend=max(bay,1-ramp(3.23f,10.94f,d))*ramp(7.5f,12.75f,distance(pos,springs[0]))*
                    ramp(7.5f,12.75f,distance(pos,springs[1]));
        if(switchback){
            float clear=length(max(abs(pos-estateCenter)-vec2(21.5f,13.2f),vec2(0)));
            blend*=ramp(0.f,3.6f,clear);
        }
        float y=mix(land.vertex(x,z),level(pos,s),blend);
        land.elevation[(z+Relief::cz)*Relief::width+x+Relief::cx]=uint16_t(round(200.f*(y+64)));
        if(x%2==0&&z%2==0){
            auto& mask=land.soilMap[((z+Relief::cz)/2)*Relief::sw+(x+Relief::cx)/2];
            float amount=max(.82f*bay,1-ramp(1.53f,3.55f,d));
            mask.y=max(mask.y,uint8_t(255*amount));
            mask.z=uint8_t(mask.z*(1-amount));
        }
    }
    for(auto& prop:moved){
        vec2 q=plane(prop.pos());
        prop.model.origin.y+=land.at(q);
        if(prop.id>=0)items[prop.id].pos=prop.pos();
        auto& c=cell(q);
        c.props.push_back(prop);
        c.low=min(c.low,prop.pos().y);c.high=max(c.high,prop.pos().y);
    }
}
} // namespace isle
