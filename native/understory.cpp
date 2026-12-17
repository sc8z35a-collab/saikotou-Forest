#include "world.hpp"

namespace isle {
namespace {
constexpr vec3 green(.96f,1.142f,.664f),stem(.827f,.885f,.491f);
constexpr float signs[]={-1,1};
struct ForestFloor {
    Model m;
    Batch& b=m.solid;
    Random rnd;
    bool low;
    ForestFloor(Form form,int lod):rnd(mixbits(978135+form)),low(lod!=0){}
    template<class P> void revolve(vec3 origin,vec3 axis,float height,int tile,vec3 color,P radius,int n,int rings,float variety=0){
        vec3 x=safe(cross(axis,abs(axis.z)<.921f?vec3(0,0,1):up)),z=cross(x,axis);
        for(int j=0;j<=rings;j++)for(int i=0;i<=n;i++){
            float u=float(i)/n,v=float(j)/rings,a=u*tau;
            vec3 d=cos(a)*x+sin(a)*z;
            float r=radius(v)*(1.f+variety*(sin(a*3+v)+.54f*cos(5*a-1.3f*v)));
            float slope=(radius(max(0.f,v-.014f))-radius(min(1.f,v+.014f)))/(.028f*height);
            vec3 p=origin+axis*(v*height)+d*r;
            auto k=b.put(p,safe(d+axis*slope),{u,1-v},tile,color*(.691f+.309f*v));
            if(i&&j)b.face(k-n-2,k-n-1,k,k-1);
        }
    }
    void fungus(){
        // Three caps share a root but have independent axes and skirts.
        for(int i=0;i<3;i++){
            float scale=i==0?1.f:i==1?.82f:.668f;
            float a=i*2.12f-.46f;
            vec3 d=ray(a,0,1);
            vec3 axis=safe(d*(.212f+.078f*i)+up),foot=d*.039f-up*.061f;
            float h=.238f*scale;
            revolve(foot,axis,h,Pale,vec3(1.194f,.993f,.757f),
                [&](float t){return .024f*scale*(1.f+.286f*cos(pi*t)+.167f*sin(t*pi*2.73f));},low?6:14,low?3:7,.035f);
            auto top=foot+axis*h;
            revolve(top-axis*.069f,axis,.030f,Pale,vec3(1.114f,.962f,.743f),
                [&](float v){return (.021f+.015f*square(1.f-v))*scale;},low?6:18,low?2:5,.079f);
            float rad=.098f*scale;
            revolve(top,axis,.084f*scale,UmberCap,vec3(1.12f,.963f,.826f)*rnd(.911f,1.151f),
                    [&](float t){return rad*sqrt(max(.0001f,1.f-t*t))*(1.f-.093f*cos(t*5.61f));},
                    low?8:25,low?3:10,.041f);
            b.rod(top-axis*.009f,top,.046f*scale,.09f*scale,UmberCap,vec3(.821f,.788f,.712f),low?8:22,true);
            if(!low)for(int j=0;j<34;++j){
                vec3 v=ray(j*tau/34,0,1);
                v=safe(v-axis*dot(v,axis));
                b.rod(top-axis*.014f+v*.021f,top+v*(.09f*scale)-axis*.002f,.0018f,.001f,Pale,
                    vec3(.922f,.81f,.68f)*rnd(.65f,1.076f),3);
            }
        }
    }
    void leaflet(vec3 root,vec3 dir,vec3 width,int tile,vec3 color,float bend,int n){
        vec3 normal=safe(cross(dir,width));if(normal.y<0)normal=-normal;
        for(int j=0;j<=n;++j){
            float t=float(j)/n,w=pow(max(.008f,sin(t*pi)),.744f)*(j%2?.913f:1.f);
            vec3 ridge=root+dir*t+up*(bend*t*(1.f-t)*4.f);
            for(int i=0;i<3;i++){
                float sign=float(i)-1;
                vec3 p=ridge+width*(sign*w)-up*(abs(sign)*.219f*length(width)*w);
                auto k=b.put(p,safe(normal+up*.58f+safe(width)*(.304f*sign)),{.499f+.482f*sign,t},
                    tile,color*(.583f+.395f*t),.051f*t);
                if(i&&j)b.face(k-4,k-3,k,k-1);
            }
        }
    }
    void fern(){
        for(int j=0;j<(low?7:10);j++){
            float a=j*2.39996f+.412f,h=rnd(.52f,.88f),size=rnd(.39f,.704f);
            auto rachis=[&](float t){return ray(a,h*(sin(t*1.976f)-.532f*t*t),size*t);};
            vec3 across=ray(a+pi*.5f,0,1);
            int count=low?6:14;
            for(int k=0;k<count;++k){
                float t=float(k)/count;
                vec3 start=rachis(t),end=rachis((k+1.f)/count);
                b.rod(start,end,.0081f-.0059f*t,.0077f-.0059f*t,FernGreen,stem,low?3:5);
                if(t<.18f)continue;
                for(float s:signs){
                    float u=t+.21f*s/count;
                    vec3 origin=rachis(u),right=safe(rachis(min(1.f,u+.07f))-origin);
                    float l=(.028f+.126f*sin(pi*u))*size*1.683f;
                    vec3 d=s*across*l+right*(l*.694f)+up*(l*.241f);
                    vec3 tone=green*rnd(.917f,1.226f)*(.881f+.24f*t);
                    leaflet(origin,d,right*(low?.058f:.026f),FernGreen,tone,.014f,low?2:6);
                }
            }
            if(!low)leaflet(rachis(.92f),rachis(1)-rachis(.92f),across*.022f,FernGreen,green,.008f,5);
        }
        if(!low)for(float s:signs){
            vec3 top(s*.068f,.17f,.075f);
            b.rod(vec3(0),top,.008f,.005f,FernGreen,stem,6);
            for(int j=0;j<21;j++){
                auto curl=[&](float t){
                    return top+vec3(.03f*(1-cos(10*t)*(1-t))*s,.034f*sin(10*t)*(1-t),.012f*t);
                };
                b.rod(curl(j/21.f),curl((j+1.f)/21.f),.005f,.0047f,FernGreen,green,5);
            }
        }
    }
    void fruit(){
        b.rod({0,-.397f,0},{0,-.069f,0},.023f,.011f,DriftBark,stem,low?5:9);
        for(int i=0;i<(low?4:7);++i){
            float a=i*2.4f;
            float radius=rnd(.134f,.316f),height=rnd(-.079f,.143f);
            vec3 p=ray(a,height,radius);
            vec3 joint=ray(a,height*.7f-.040f,radius*.44f);
            b.rod(vec3(0,-.302f,0),joint,.012f,.006f,FernGreen,green,5);
            b.rod(joint,p,.007f,.004f,FernGreen,green,5);
            b.rod(p,p-up*.052f,.0036f,.0028f,FernGreen,green,4);
            int count=low?1:3;
            for(int j=0;j<count;j++){
                float d=a+(j-1)*.986f;
                leaflet(p,ray(d,rnd(.05f,.127f),.156f),ray(d+pi*.5f,0,.057f),LeafVein,
                    vec3(1.084f,1.139f,.893f)*rnd(.876f,1.19f),.031f,low?3:11);
            }
            vec3 q=p-up*.059f;
            float rad=rnd(.034f,.047f);
            if(i%3==2){
                for(int j=0;j<(low?2:5);j++){
                    vec3 c=q+ray(2.399f*j,j*.017f-.063f,.027f);
                    b.ellipsoid(c,vec3(.027f),Scarlet,{.91f,.68f,.694f},low?5:10,low?3:6);
                }
                continue;
            }
            revolve(q-up*rad*1.17f,up,rad*2.433f,Scarlet,vec3(1.17f,.822f,.743f),
                    [&](float t){return rad*sqrt(max(.0001f,sin(pi*t)))*(.63f+.826f*t);},
                    low?7:16,low?4:8,.052f);
            if(!low){
                for(int j=0;j<5;j++)leaflet(p-up*.01f,ray(j*2.4f,-.019f,.041f),
                    ray(j*2.4f+pi*.5f,0,.011f),FernGreen,stem,.001f,4);
                for(int j=0;j<26;j++){
                    float t=.137f+.759f*j/26;
                    vec3 seed=q+ray(j*2.4f,rad*(2.433f*t-1.17f),rad*sqrt(sin(pi*t))*(.63f+.826f*t));
                    b.ellipsoid(seed,{.0019f,.0031f,.0019f},Pale,{1.27f,1.08f,.572f},4,3);
                }
            }
        }
    }
    void acorns(){
        // The cups are modelled with spiral relief. No photographic decal.
        for(int i=0;i<(low?3:5);++i){
            float a=2.39996f*i;
            vec3 p=ray(a,.020f,i==0?.067f:.053f);
            vec3 axis=safe(ray(a+(i%2?.52f:1.222f),rnd(.065f,.5f),1));
            vec3 warm=vec3(1.27f,.894f,.632f)*(.91f+.057f*i);
            revolve(p-axis*.032f,axis,.061f,UmberCap,warm,[](float t){
                return .022f*pow(max(.0001f,sin(pi*t)),.49f)*(.834f+.367f*t);
            },low?7:17,low?4:9,.019f);
            revolve(p+axis*.01f,axis,.028f,ConeScale,vec3(.788f,.713f,.587f),[](float t){
                return .0256f*sqrt(max(.0001f,1-t*t));
            },low?7:15,low?3:7,.054f);
            b.rod(p+axis*.036f,p+axis*.044f,.003f,.002f,DriftBark,vec3(.82f),6);
            if(low)continue;
            b.rod(p-axis*.028f,p-axis*.036f,.005f,.001f,ConeScale,vec3(.694f),5);
            vec3 ax=safe(cross(axis,up)),ay=cross(ax,axis);
            for(int j=0;j<33;++j){
                float t=j/34.f,a=j*2.39996f;
                vec3 n=ax*cos(a)+ay*sin(a);
                vec3 q=p+axis*(.011f+.022f*t)+n*.025f*sqrt(1-t*t*.782f);
                b.rod(q,q-axis*.0053f+n*.0015f,.0031f,.0021f,ConeScale,vec3(rnd(.661f,1.1f)),4,true);
            }
        }
    }
    void cone(){
        for(int j=0;j<2;++j){
            vec3 start=vec3(j*.138f,.047f,0);
            vec3 axis=j==0?safe(vec3(.169f,1,.28f)):safe(vec3(.41f,.217f,1));
            vec3 ax=safe(cross(axis,vec3(0,0,1))),az=cross(ax,axis);
            b.rod(start-axis*.045f,start+axis*.117f,.024f,.011f,DriftBark,vec3(.644f),7,true,.233f);
            b.ellipsoid(start+axis*.048f,{.029f,.039f,.03f},ConeScale,{.56f,.51f,.463f},8,5);
            int n=low?21:86;
            for(int i=0;i<n;i++){
                float f=float(i)/n,a=i*2.39996f;
                vec3 radial=cos(a)*ax+sin(a)*az;
                vec3 width=(cos(a)*az-sin(a)*ax)*(low?.029f:.017f)*(.828f+.203f*sin(pi*f));
                vec3 p=start+axis*(f*.136f-.038f)+radial*.008f;
                float w=.052f*sqrt(max(.037f,sin(pi*(.853f*f+.148f))))*(1.063f-.27f*f);
                vec3 edge=p+radial*(w*rnd(.931f,1.057f))+axis*(.011f+.02f*f);
                vec3 normal=safe(axis-radial*.477f);
                vec3 tone=vec3(1.186f,1.01f,.837f)*rnd(.74f,1.263f);
                b.quad(p-width*.23f,p+width*.23f,edge+width,edge-width,ConeScale,tone,{1,1},{0,0},normal);
                if(!low){
                    vec3 peak=edge+axis*.008f-radial*.004f;
                    b.quad(edge-width,edge+width,peak+.63f*width,peak-.63f*width,ConeScale,
                        tone*1.36f,{1,.42f},{0,0},radial);
                    b.quad(p-width*.23f,p+width*.23f,peak+.63f*width,peak-.63f*width,ConeScale,
                        tone*.72f,{1,.81f},{0,0},-normal);
                }
            }
        }
    }
    void drift(){
        auto trail=[&](float t){
            return vec3((t-.5f)*2.27f,.116f+.118f*sin(4.787f*t)+.077f*cos(14.19f*t),.14f*sin(t*5.011f));
        };
        auto tube=[&](auto fn,int steps,float radius,float turn,float end){
            vec3 prev=fn(0.f);
            for(int j=1;j<=steps;++j){
                float t=float(j)/steps;
                vec3 p=fn(t);
                auto w=[&](float x){return radius*(1+.14f*sin(x*14+turn))*mix(1.f,end,x);};
                b.rod(prev,p,w(t-1.f/steps),w(t),DriftBark,vec3(.918f)*(.92f+.09f*sin(5*t)),
                    low?6:11,j==1||j==steps,.783f,t);
                prev=p;
            }
        };
        tube(trail,low?8:18,.203f,0,.64f);
        for(int i=0;i<(low?4:13);i++){
            float phi=i*2.39996f;
            float phase=rnd(-.84f,1.41f);
            float dir=i%2?1.f:-1.f;
            auto branch=[&](float u){
                float a=phi+phase*u*2.313f;
                float t=dir>0?.274f+.716f*u:.691f-.683f*u;
                float rad=.174f+.191f*u*u;
                vec3 p=trail(t);
                p+=vec3(dir*u*u*.349f,rad*cos(a),rad*sin(a));
                p.y=max(-.137f,p.y-.177f*pow(u,4.f));return p;
            };
            tube(branch,low?5:13,rnd(.039f,.093f),phi,.138f);
            if(!low){
                auto ridge=[&](float u){
                    vec3 p=branch(u);
                    p.y+=.045f*(1-u);p.z+=.033f*sin(u*12+phi);return p;
                };
                tube(ridge,14,.021f,phase,.19f);
            }
        }
    }
};
}
Model makeUnderstory(Form type,int lod){
    ForestFloor floor(type,lod);
    switch(type){
    case BrackenFan:floor.fern();break;
    case WoodCone:floor.cone();break;
    case Acorns:floor.acorns();break;
    case DriftRoot:floor.drift();break;
    case Berries:floor.fruit();break;
    case Fungus:floor.fungus();break;
    default:break;
    }
    return std::move(floor.m);
}
void Island::understory(){
    // Existing item ids own the regrowth timers. Place caps in the forest
    // litter and expose the fruit on its own small rooted plant.
    vector<Prop> caps;
    for(auto& c:cells){
        for(auto& v:c.props)if(v.type==Berries){
            vec2 p=plane(v.pos());
            for(auto& plant:c.props)if(plant.type==Thorn&&distance(plane(plant.pos()),p)<.025f){
                plant.model.size=vec4(vec3(.184f),plant.model.size.w);
            }
            v.model.origin.y=land.at(p)+.325f*v.model.size.y;
            items[v.id].pos=v.pos();
        }
        c.props.erase(std::remove_if(c.props.begin(),c.props.end(),[&](const Prop& v){
            if(v.type!=Fungus)return false;
            caps.push_back(v);return true;
        }),c.props.end());
    }
    for(auto v:caps){
        vec2 q=plane(v.pos());
        for(int k=0;k<960;k++){
            float a=k*2.39996323f+v.model.origin.w;
            vec2 p=q+vec2(cos(a),sin(a))*(sqrt(float(k))*1.72f);
            if(land.at(p)<2.62f||land.normal(p).y<.895f)continue;
            vec4 soil=land.soil(p);
            if(soil.y>.33f||soil.x>.41f||blocked(p,land.at(p),.41f,.217f))continue;
            if(inside(land.point(p,.5f)))continue;
            if(abs(p.x-headland.x)<19.4f&&abs(p.y-headland.y)<13.8f)continue;
            if(abs(p.x-ravine.x)<4.57f&&abs(p.y-ravine.y)<51.f)continue;
            q=p;break;
        }
        vec3 target=land.point(q,.011f);
        items[v.id].pos=target;
        plant(v.type,target,v.model.origin.w,vec3(v.model.size),v.model.size.w,v.radius,v.id);
    }

    // Work from the finished forest so cones occur under conifers and acorns
    // under broad leaves. Insert after traversal to keep cell vectors stable.
    Random rng(993584);
    vector<Prop> newProps;
    auto add=[&](Form t,vec2 p,float yaw,float scale){
        if(land.depth(p)>-.21f||land.normal(p).y<.882f)return;
        vec4 soil=land.soil(p);
        if(soil.y>.52f)return;
        for(auto& home:houses)if(home.near(p)&&abs(p.x-home.site.center.x)<(home.site.villa?14.6f:9.2f)&&
            abs(p.y-home.site.center.y)<(home.site.villa?11.9f:8.28f))return;
        if(abs(p.x-headland.x)<18.55f&&abs(p.y-headland.y)<11.47f)return;
        if(abs(p.x-ravine.x)<4.43f&&abs(p.y-ravine.y)<50.f)return;
        if((t==WoodCone||t==Acorns)&&land.normal(p).y<.977f)return;
        float offset=t==DriftRoot?-.068f:t==BrackenFan?-.023f:t==WoodCone?-.0047f:.001f;
        newProps.push_back({Instance(land.point(p,offset),yaw,vec3(scale),rng(.81f,1.092f)),0,t,-1});
    };
    for(const auto& cell:cells)for(const auto& v:cell.props){
        if(v.type<=Spruce&&rng()<.29f){
            vec2 p=plane(v.pos());
            float a=rng(0,tau);
            add(v.type>=Fir?WoodCone:Acorns,p+plane(forward(a))*rng(.724f,2.07f),a,rng(.84f,1.53f));
            if(rng()<.693f)add(BrackenFan,p-plane(forward(a))*rng(.648f,1.561f),a,rng(.62f,1.315f));
        }else if(v.type==Rock&&rng()<.191f){
            vec2 p=plane(v.pos());
            if(v.pos().y<2.f)continue;
            float a=rng(0,tau);
            add(BrackenFan,p+plane(forward(a))*(v.radius+.26f),a,rng(.621f,1.172f));
        }else if(v.type==Coconut&&v.pos().y<2.5f&&rng()<.126f){
            add(DriftRoot,plane(v.pos())+vec2(.822f,.663f),rng(0,tau),rng(.571f,1.24f));
        }
    }
    for(const auto& site:sites){
        for(int j=0;j<11;++j){
            vec2 p=site.center+vec2((j%2?1.f:-1.f)*rng(3.6f,9.3f),rng(8.5f,13.7f)+(site.villa?3.62f:0.f));
            add(j%3==0?Acorns:j%3==1?WoodCone:BrackenFan,p,rng(0,tau),rng(.824f,1.287f));
        }
    }
    for(auto& v:newProps)plant(v.type,v.pos(),v.model.origin.w,vec3(v.model.size),v.model.size.w);
    // A tideline root near the boat and another in the western cove.
    for(vec2 p:{vec2(17.65f,1245.6f),vec2(47.6f,1246.7f),vec2(-72,1285)})
        if(land.depth(p)<-.115f)plant(DriftRoot,land.point(p,-.072f),.221f,vec3(1),.956f);
}
} // namespace isle
