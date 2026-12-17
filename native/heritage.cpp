#include "heritage.hpp"

namespace isle::coach {
namespace {
float power(float a,float b){return sign(a)*pow(abs(a),b);}
float bell(float t){return exp(-t*t);}
// Interpolate the transverse body stations with a C1 slope. End stations
// have horizontal tangents. The bias prevents overshoots at the waist.
float spline(float z,std::initializer_list<vec2> stations){
    auto a=stations.begin();
    if(z<=a->x)return a->y;
    for(auto c=a+1;c!=stations.end();a=c++){
        if(z>c->x)continue;
        float t=(z-a->x)/(c->x-a->x),k=t*(1-t)*(c->x-a->x);
        auto derivative=[&](const vec2* p){
            if(p==stations.begin()||p+1==stations.end())return 0.f;
            float u=(p->y-p[-1].y)/(p->x-p[-1].x),v=(p[1].y-p->y)/(p[1].x-p->x);
            return u*v<=0?0.f:2*u*v/(u+v);
        };
        return mix(a->y,c->y,ease(t))+k*((1-t)*derivative(a)-t*derivative(c));
    }
    return a->y;
}
float glassWidth(int id,float z,const Shell& s){
    float crown=ramp(s.rearRail,s.backGlass,z);
    return (id==Mist?.912f:id==Seafoam?.916f:.902f)-crown*(id==Mist?.071f:id==Seafoam?.131f:.213f);
}
}
void Heritage::bar(vec3 p,vec3 q,float r,int mat,vec3 color,int n){
    b.rod(p,q,r,r,mat,color,lite?4:n,true);
}
void Heritage::arch(Batch& batch,vec3 p,vec3 axis,float r,float gauge,int mat,vec3 c,int n,int sides,float oval){
    vec3 z=safe(axis),x=safe(cross(abs(z.y)<.92f?up:aft,z)),y=cross(z,x);
    n=lite?max(8,n/3):n;sides=lite?4:sides;
    for(int i=0;i<=n;++i){
        float a=tau*i/n;
        vec3 radial=cos(a)*x+sin(a)*y;
        vec3 q=p+r*(cos(a)*x+sin(a)*oval*y);
        for(int j=0;j<=sides;++j){
            float t=tau*j/sides;
            vec3 normal=radial*cos(t)+z*sin(t);
            auto k=batch.put(q+normal*gauge,normal,{float(i)/n,float(j)/sides},mat,c);
            if(i&&j)batch.face(k-sides-2,k-1,k,k-sides-1);
        }
    }
}
void Heritage::pad(Batch& batch,vec3 p,vec3 half,int mat,vec3 tint,float e,mat3 basis){
    int n=lite?8:16,m=lite?4:8;
    vec3 inv=vec3(1)/max(vec3(.0001f),half);
    for(int j=0;j<=m;++j){
        float v=float(j)/m,t=(v-.5f)*pi;
        for(int i=0;i<=n;++i){
            float u=float(i)/n;
            float a=tau*u;
            // Snap axes to zero before taking fractional powers.
            vec3 d(i%(n/2)==n/4?0.f:cos(a)*cos(t),j==m/2?0.f:sin(t),i%(n/2)==0?0.f:sin(a)*cos(t));
            if(j==0||j==m)d.x=d.z=0;
            auto shape=[&](float h){return vec3(power(d.x,h),power(d.y,h),power(d.z,h));};
            auto k=batch.put(p+basis*(half*shape(e)),basis*safe(shape(2-e)*inv),{u,1-v},mat,tint);
            if(i&&j)batch.face(k-n-2,k-n-1,k,k-1);
        }
    }
}
void Heritage::inlay(vec3 c,vec3 h,vec3 v,float w,float d,float r,int mat,vec3 color){
    if(lite){b.boxAxes(c,w*h,d*v,.002f*safe(cross(h,v)),mat,color);return;}
    badge(b,c,h,v,{w,d},r,mat,color);
}
// The leading and trailing decks end on different curves, while paint,
// bumpers, lamps and trim all use the same local coordinate system.
float Heritage::belt(float z)const{
    switch(id){
    case Mist:return spline(z,{{-2.07,.824},{-1.58,.861},{-.68,.884},{.47,.891},{1.52,.871},{2.07,.842}});
    case Seafoam:return spline(z,{{-2.24,.654},{-1.63,.762},{-.82,.827},{.29,.868},{1.49,.913},{2.24,.895}});
    case Garnet:return spline(z,{{-2.12,.467},{-1.74,.682},{-1.24,.803},{-.38,.822},{.57,.847},{1.25,.869},{2.12,.824}});
    default:return spline(z,{{-2.09,.498},{-1.87,.637},{-1.34,.749},{-.43,.774},{.33,.791},{1.16,.823},{1.63,.801},{2.09,.637}});
    }
}
float Heritage::beam(float z)const{
    switch(id){
    case Mist:return spline(z,{{-2.07,.732},{-1.41,.783},{-.51,.766},{.5,.761},{1.4,.773},{2.07,.711}});
    case Seafoam:return spline(z,{{-2.24,.755},{-1.48,.836},{-.83,.819},{.28,.816},{1.17,.839},{1.78,.829},{2.24,.741}});
    case Garnet:return spline(z,{{-2.12,.706},{-1.76,.775},{-1.21,.826},{-.38,.779},{.25,.769},{1.22,.841},{1.77,.807},{2.12,.706}});
    default:return spline(z,{{-2.09,.627},{-1.74,.731},{-1.17,.791},{-.48,.739},{.18,.732},{1.27,.786},{1.71,.748},{2.09,.588}});
    }
}
float Heritage::endZ(float dir,float u,float y)const{
    bool front=dir<0;
    float a=u*u;
    float edge=0,wrap=0;
    switch(id){
    case Mist:edge=front?.131f:.119f;wrap=front?.048f:.079f;break;
    case Seafoam:
        edge=front?spline(y,{{.14,.086},{.23,.051},{.37,.01},{.438,.024},{.49,.082},{.67,.106}}):
                   spline(y,{{.14,.13},{.23,.083},{.424,.012},{.51,.058},{.906,.128}});
        wrap=front?.131f:.105f;break;
    case Garnet:edge=(front?.077f:.109f)+.082f*ramp(.38f,.193f,y);wrap=front?.211f:.104f;break;
    default:edge=front?.051f+.155f*ramp(.399f,.153f,y):.062f+.18f*ramp(.54f,.21f,y);wrap=front?.208f:.221f;
    }
    return dir*(car.halfLength-edge-wrap*(.42f*a+.58f*a*a*a));
}
float Heritage::extremity(float z,float u,float y)const{
    float nz=sign(z);
    return z+(endZ(nz,u,y)-nz*car.halfLength)*ramp(car.halfLength-.68f,car.halfLength,abs(z));
}
float Heritage::wing(float z,float u)const{
    float a=u*u;
    float rise=0;
    switch(id){
    case Mist:rise=.023f-.061f*ramp(-1.6f,-2.07f,z)-.021f*ramp(1.32f,2.f,z);break;
    case Seafoam:rise=.018f+.012f*ramp(1.25f,2.2f,z)-.029f*ramp(-1.3f,-2.2f,z);break;
    case Garnet:rise=.007f-.081f*bell((z+1.31f)/.551f)+.047f*bell(u/.226f)*ramp(-2.069f,-1.2f,z)*(1-ramp(-.68f,-.38f,z));break;
    default:rise=.005f-.089f*bell((z+1.35f)/.616f)+.031f*bell((z+2.08f)/.182f)+.037f*ramp(1.31f,2.11f,z);
    }
    float lip=(id==Seafoam?.021f:id==Mist?.039f:.055f);
    if(id>=Garnet)lip*=1-ramp(-1.61f,-2.08f,z)*.65f;
    return belt(z)+(1-a)*rise-lip*pow(a,7.f);
}
vec3 Heritage::flank(float side,float y,float z,float offset)const{
    float edge=wing(z,1),t=sat((y-s.belly)/(edge-s.belly));
    float x=beam(z);
    switch(id){
    case Mist:x+=profile(t,{{0,-.063},{.14,-.017},{.41,.001},{.6,.007},{.85,.011},{.89,.009},{.91,.004},{1,-.009}});break;
    case Seafoam:x+=profile(t,{{0,-.032},{.12,-.01},{.34,.003},{.38,.001},{.4,.009},{.73,.005},{.8,.006},{.82,.001},{1,-.016}});break;
    case Garnet:x+=profile(t,{{0,-.09},{.14,-.036},{.23,-.018},{.63,.012},{.76,.017},{.81,.015},{1,-.018}});break;
    default:x+=.032f-.133f*pow(abs(t-.61f),2.f)-.064f*pow(1-t,5.f)-.05f*pow(t,6.f);
    }
    return {side*(x+offset),y,extremity(z,1,y)};
}
vec3 Heritage::panel(float t,float z)const{
    float h=wing(z,t);
    return {flank(1,wing(z,1),z).x*t,h,extremity(z,t,h)};
}
float Heritage::wheelArch(float z)const{
    float d=min(abs(z-car.front),abs(z-car.rear)),r=car.radius+(id==Garnet?.056f:.042f);
    float y=car.radius+sqrt(max(0.f,r*r-d*d));
    if(id==Mist&&z>0)y-=.024f*bell(d/.143f);
    return mix(y,s.belly,ramp(r,r+.021f,d));
}
vec3 Heritage::canopy(float t,float z)const{
    float u=sat((z-s.frontRail)/(s.rearRail-s.frontRail)),a=t*t;
    float x=s.roofRadius*(1+.025f*sin(u*pi)-.039f*ramp(.6f,1.f,u));
    float y=s.height-.042f*a-.025f*pow(a,5.f)-.029f*pow(2*u-1,2.f);
    float end=mix(-.05f,id==Mist?.04f:.086f,u);
    return {x*t,y,z+end*(1-a)};
}
vec3 Heritage::screen(float dir,float u,float t)const{
    float base=dir<0?s.frontGlass:s.backGlass;
    vec3 a=panel(u*glassWidth(id,base,s),base);
    vec3 c=canopy(u,dir<0?s.frontRail:s.rearRail);
    float bow=sin(pi*t);
    return mix(a,c,t)+bow*(up*.017f+vec3(.008f*u,0,dir*(.036f-.022f*u*u)));
}
vec3 Heritage::window(float side,float u,float v)const{
    float z=mix(s.frontGlass,s.backGlass,u);
    auto a=panel(side*glassWidth(id,z,s),z);
    auto c=canopy(side,mix(s.frontRail,s.rearRail,u));
    float bow=sin(pi*v);
    return mix(a,c,v)+bow*vec3(.008f*side,.017f,.014f*(2*u-1));
}
void Heritage::body(){
    vector<float> station;
    int n=tess(76);
    for(int i=0;i<=n;i++)station.push_back(car.halfLength*(2.f*i/n-1));
    for(float z:{car.front,car.rear}){
        float r=car.radius+(id==Garnet?.056f:.042f);
        for(int i=0;i<=tess(32);i++)station.push_back(z+r*cos(pi*i/tess(32)));
        for(float side:signs)for(float w:{.012f,.022f,.043f})station.push_back(z+side*(r+w));
    }
    std::sort(station.begin(),station.end());
    auto zAt=[&](float u){return station[size_t(round(u*(station.size()-1)))];};
    auto upper=[&](float z){return wing(z,1);};
    auto longitudinal=[&](float side,float low,float top,int mat,vec3 c,int rows){
        surface(b,int(station.size()-1),rows,mat,c,side*across,[&](float u,float v){
            float z=zAt(u);
            float arch=wheelArch(z);
            float y=mix(max(arch,mix(s.belly,upper(z),low)),max(arch,mix(s.belly,upper(z),top)),v);
            return flank(side,y,z);
        });
    };
    for(float side:signs){
        float split=id==Seafoam?.348f:0.f;
        if(split>0)longitudinal(side,0,split,Lacquer,s.lower,tess(5));
        longitudinal(side,split,1,Lacquer,paint,tess(17));
        // Folded arch lip and deep black felt liners. These close the
        // body from every angle, including when the front wheels turn.
        surface(b,int(station.size()-1),1,Trim,coal,across*side,[&](float u,float v){
            float z=zAt(u);auto p=flank(side,wheelArch(z),z);
            return mix(p,vec3(side*.416f,p.y-.012f,p.z),v);
        });
        surface(b,int(station.size()-1),1,Trim,rubber*.46f,across*side,[&](float u,float v){
            float z=zAt(u);
            return vec3(side*.416f,mix(s.belly,wheelArch(z)-.012f,v),extremity(z,1,wheelArch(z)));
        });
        // Cabin-side shoulder beside the glass.
        surface(b,tess(39),tess(6),Lacquer,paint,up,[&](float u,float v){
            float z=mix(s.frontGlass,s.backGlass,u);
            return panel(side*mix(glassWidth(id,z,s),1.f,v),z);
        });
    }
    for(float dir:signs){
        float end=dir*car.halfLength;
        float from=dir<0?s.frontGlass:s.backGlass;
        surface(b,tess(44),tess(36),Lacquer,paint,up,[&](float u,float v){
            return panel(2*u-1,mix(from,end,v));
        });
        auto valance=[&](float lo,float hi,int mat,vec3 tint,int ny){
            surface(b,tess(44),tess(ny),mat,tint,aft*dir,[&](float u,float v){
                float t=2*u-1,y=mix(s.belly,wing(end,t),mix(lo,hi,v));
                return vec3(flank(1,min(y,upper(end)),end).x*t,y,endZ(dir,t,y));
            });
        };
        float split=id==Seafoam?.348f:id==Garnet?(dir<0?.76f:.255f):0;
        if(split>0)valance(0,split,Lacquer,s.lower,9);
        valance(split,1,Lacquer,paint,14);
    }
    b.box({0,s.belly+.027f,0},{.85f,.069f,2*car.halfLength-.65f},Trim,coal);
    b.box({0,s.belly+.069f,.028f},{1.326f,.148f,1.483f},Trim,s.carpet);
    b.box({0,.441f,s.frontGlass-.266f},{1.119f,.289f,.512f},Trim,coal);
    b.box({0,.493f,1.547f},{.982f,.274f,.473f},Trim,coal);
}
void Heritage::greenhouse(){
    surface(b,tess(38),tess(23),Lacquer,paint,up,[&](float u,float v){
        return canopy(2*u-1,mix(s.frontRail,s.rearRail,v));
    });
    bool black=id==Seafoam;
    vec3 gasket=black?coal:chrome;
    int trim=black?Trim:Bright;
    for(float dir:signs){
        surface(m.windows,tess(36),tess(16),Glass,{.237,.283,.286},dir*aft,[&](float u,float v){
            return screen(dir,2*u-1,v);
        });
        for(float t:{0.f,1.f}){
            auto rim=[&](float u){return screen(dir,2*u-1,t);};
            line(b,rim,tess(22),black?.017f:.013f,Trim,rubber);
            if(!lite&&!black)line(b,[&](float u){return rim(u)+vec3(0,.008f,.008f*dir);},25,.005f,Bright,chrome);
        }
    }
    for(float side:signs){
        auto section=[&](Batch& mesh,vec2 from,vec2 to,int mat,vec3 color,int n){
            surface(mesh,tess(n),tess(13),mat,color,side*across,[&](float t,float v){
                float a=mix(from.x,from.y,v),d=mix(to.x,to.y,v);
                return window(side,mix(a,d,t),v);
            });
        };
        vec2 pillar=id==Mist?vec2(.584,.705):id==Seafoam?vec2(.571,.749):id==Garnet?vec2(.522,.667):vec2(.529,.642);
        vec2 flying=id==Mist?vec2(.895,.861):id==Seafoam?vec2(.789,.835):id==Garnet?vec2(.713,.845):vec2(.673,.837);
        auto post=[&](vec2 uv,float width,int mat,vec3 color){
            line(b,[&](float v){return window(side,mix(uv.x,uv.y,v),v);},tess(10),width,mat,color,8);
        };
        section(m.windows,{0,0},pillar,SideGlass,{.211,.278,.289},18);
        section(m.windows,pillar,flying,SideGlass,{.19,.242,.239},9);
        section(b,flying,{1,1},Lacquer,paint,12);
        post({0,0},.031f,Lacquer,paint);
        post({1,1},.022f,trim,gasket);
        post(pillar,id==Seafoam?.033f:.018f,Trim,rubber);
        post(flying,.016f,trim,gasket);
        if(id==Mist)post({.088f,.052f},.009f,Bright,chrome);
        for(float v:{0.f,1.f})line(b,[&](float t){return window(side,t,v);},tess(28),.015f,trim,gasket);
        if(!lite){
            line(b,[&](float v){return window(side,0,v)-aft*.028f;},11,.007f,trim,gasket);
            line(b,[&](float v){return window(side,mix(pillar.x,pillar.y,v),v)+side*.017f*across;},10,.007f,trim,gasket);
            line(b,[&](float u){return window(side,u,1)-up*.014f;},29,.009f,Trim,coal);
        }
    }
}
} // namespace isle::coach

namespace isle {
Automobile makeHeritage(int id,bool distant){
    coach::Heritage h(id,distant);
    h.body();h.greenhouse();h.details();h.ends();h.shoes();h.cockpit();
    return std::move(h.m);
}
} // namespace isle
