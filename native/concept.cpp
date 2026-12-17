#include "coachwork.hpp"

namespace isle {
namespace {
using namespace coach;
constexpr vec3 ink(.032f,.044f,.064f),frost(.79f,.895f,.985f),ice(.205f,.801f,1.27f);
constexpr vec3 cherry(1.21f,.098f,.038f),gunmetal(.206f,.221f,.251f),gold(.826f,.622f,.36f);
constexpr vec3 violet(.536f,.326f,.788f);
float hump(float v,float w){return exp(-square(v/w));}
// Piecewise cubic with shared tangents. The control points describe the
// silhouette at the midpoint, at each axle and at the two overhangs.
float curve(float x,std::initializer_list<vec2> knots){
    auto first=knots.begin(),last=knots.end()-1;
    if(x<=first->x)return first->y;
    if(x>=last->x)return last->y;
    auto slope=[&](const vec2* p){
        auto a=p-(p!=first),b=p+(p!=last);
        return (b->y-a->y)/(b->x-a->x);
    };
    auto a=first;
    while(x>a[1].x)++a;
    float span=a[1].x-a->x,t=(x-a->x)/span;
    return mix(a->y,a[1].y,ease(t))+t*(1-t)*span*((1-t)*slope(a)-t*slope(a+1));
}
vec3 bezier(vec3 a,vec3 b,vec3 c,vec3 d,float u){
    return mix(mix(mix(a,b,u),mix(b,c,u),u),mix(mix(b,c,u),mix(c,d,u),u),u);
}
// Sweep a wire or beading along the curve. Adjacent rings share vertices so
// there are no open joins on the luminous bands, even at cockpit distances.
template<class F> void wire(Batch& b,F path,int n,float r,int mat,vec3 color,int sides=6,float taper=0.f){
    vec3 guide(0);
    for(int i=0;i<=n;i++){
        float t=float(i)/n;
        vec3 p=path(t),d=safe(path(min(t+.003f,1.f))-path(max(t-.003f,0.f)),aft);
        if(!i)guide=abs(d.y)>.86f?aft:up;
        vec3 x=safe(cross(guide,d),across);
        guide=safe(cross(d,x));
        float rad=r*mix(1.f,.071f+t*(1-t)*3.716f,taper);
        for(int j=0;j<=sides;j++){
            float v=float(j)/sides;
            vec3 normal=guide*cos(v*tau)+x*sin(v*tau);
            auto k=b.put(p+normal*rad,normal,{t,v},mat,color);
            if(i&&j)b.face(k-sides-2,k-sides-1,k,k-1);
        }
    }
}

struct Studio {
    Automobile m;
    Batch& b=m.coach;
    bool wild,low;
    CarSpec spec;
    int lacquer;
    vec3 paint,glazing;
    float nose,tail,start,end,roofY;
    Studio(int id,bool lod):wild(id==3),low(lod),spec(cars[id]),lacquer(wild?Prismatic:Porcelain),
        paint(wild?vec3(.707,.64,.866):vec3(.764,.856,.931)),glazing(wild?vec3(.107,.202,.237):vec3(.131,.17,.201)),
        nose(wild?-2.341f:-2.312f),tail(wild?2.322f:2.279f),start(wild?-1.186f:-1.036f),
        end(wild?1.537f:1.632f),roofY(wild?1.283f:1.298f){}
    int res(int n)const{return low?max(2,n/3):n;}
    float width(float z)const{
        float ratio=curve(z,{{nose,wild?.759f:.695f},{nose+.19f,.884f},{-1.82f,.967f},
            {spec.front,.994f},{-.802f,.964f},{-.23f,wild?.87f:.926f},{.549f,wild?.91f:.933f},
            {spec.rear,1.0f},{1.95f,.958f},{tail,.814f}});
        return spec.halfWidth*ratio;
    }
    float spine(float z)const{
        return curve(z,{{nose,wild?.423f:.526f},{nose+.19f,wild?.539f:.629f},
            {-1.692f,.729f},{start,.852f},{-.445f,.87f},{.56f,.898f},
            {1.38f,wild?.951f:.916f},{1.92f,.828f},{tail,wild?.826f:.795f}});
    }
    float haunch(float z)const{
        float f=hump(z-spec.front,.546f),r=hump(z-spec.rear,.635f);
        return curve(z,{{nose,wild?.663f:.519f},{-2.05f,wild?.745f:.613f},
             {-1.59f,wild?.784f:.731f},{-.87f,wild?.702f:.817f},{-.19f,wild?.65f:.754f},
             {.784f,wild?.729f:.776f},{1.651f,.791f},{tail,.747f}})+
             f*(wild?.136f:.133f)+r*(wild?.138f:.102f);
    }
    float arch(float z)const{
        float d=min(abs(z-spec.front),abs(z-spec.rear));
        float r=spec.radius+(wild?.048f:.037f);
        float k=spec.radius+sqrt(max(.0f,r*r-d*d));
        float floor=(wild?.106f:.129f)+.029f*hump(z-2.21f,.35f);
        return mix(k,floor,ramp(r,r+.058f,d));
    }
    float sideX(float z,float t)const{
        float middle=hump(z-.02f,.781f);
        float relief=hump(t-.524f,.226f)*middle;
        float front=ramp(-1.89f,nose,z),rear=ramp(1.78f,tail,z);
        float shoulder=(wild?.052f:.045f)*ramp(.65f,1.f,t);
        float sidecut=wild?.076f:.022f;
        return width(z)-shoulder-(.045f+sidecut*middle)*(1-t)*(1-t)
             + .022f*hump(t-.09f,.126f)*middle-relief*sidecut
             +front*.051f*sin(1.72f*pi*t)+rear*(.061f*t-.082f*(1-t)*(1-t));
    }
    vec3 side(float s,float z,float t)const{
        return {s*sideX(z,t),mix(arch(z),haunch(z),t),z};
    }
    vec3 cap(float x,float z)const{
        float f=abs(x)/sideX(z,1.f);
        float flare=hump(z-spec.front,.842f)+hump(z-spec.rear,.821f);
        float t=pow(min(f,1.f),wild?2.12f:1.92f);
        float y=mix(spine(z),haunch(z),ease(t));
        y+=hump(f-.88f,.146f)*(.032f+.036f*flare)*(1-ramp(.88f,1.f,f));
        y+=.034f*(1-f)*f+.026f*sin(pi*t)*hump(z,.76f);
        if(wild)y+=.025f*hump(f-.33f,.11f)*hump(z+1.766f,.51f);
        return {x,y,z};
    }
    // Continuous cross section at either end including the rolled lower edge.
    vec3 fascia(float dir,float u,float t)const{
        float z=dir<0?nose:tail;
        vec3 edge=side(1,z,t);
        float x=edge.x*u;
        float top=cap(u*sideX(z,1.f),z).y;
        float a=abs(u),k=1-a*a;
        float y=mix(arch(z),top,t);
        float bow=dir<0?.037f:.057f;
        float depth=bow*k*(1.f-.82f*pow(t,8.f));
        if(dir<0){
            float lower=wild?k*.011f:k*(.004f+.073f*(1-ramp(.402f,.755f,a)));
            y+=lower*(1-ramp(.03f,.43f,t));
            depth-=k*(wild?.073f:.034f)*hump(t-.359f,.264f);
            depth+=k*(wild?.009f:.026f)*hump(t-.686f,.161f);
        }else depth-=k*.052f*hump(t-.38f,.25f);
        return {x,y,z+dir*depth};
    }
    vec3 mask(float dir,float u,float t,float out)const{
        return fascia(dir,u,t)+aft*(dir*out);
    }
    void shell(){
        // Subdivide around the arch spring lines to keep vertical wheel cuts.
        vector<float> cuts{nose,start,end,tail};
        float gap=spec.radius+(wild?.048f:.037f);
        for(float hub:{spec.front,spec.rear})for(float s:signs)
            for(float d:{gap+.058f,gap+.035f,gap+.012f,gap,gap-.006f,gap-.02f,gap-.056f})
                cuts.push_back(hub+s*d);
        std::sort(cuts.begin(),cuts.end());
        vector<float> zs;
        for(size_t i=1;i<cuts.size();i++){
            int n=int(ceil((cuts[i]-cuts[i-1])/(low?.122f:.042f)));
            for(int k=0;k<n;k++)zs.push_back(mix(cuts[i-1],cuts[i],float(k)/n));
        }
        zs.push_back(tail);
        auto slab=[&](int count,int mat,vec3 tone,vec3 n,auto fn,auto visible){
            for(size_t j=0;j<zs.size();j++)for(int i=0;i<=count;i++){
                float z=zs[j],t=float(i)/count;
                vec3 p=fn(t,z),u=fn(min(1.f,t+.003f),z)-fn(max(0.f,t-.003f),z);
                vec3 v=fn(t,min(tail,z+.003f))-fn(t,max(nose,z-.003f));
                vec3 normal=safe(cross(u,v),n);
                auto k=b.put(p,dot(normal,n)<0?-normal:normal,{t,z},mat,tone);
                if(i&&j&&visible((zs[j-1]+z)*.5f))b.face(k-count-2,k-count-1,k,k-1);
            }
        };
        auto all=[](float){return true;};
        constexpr float cut=.741f;
        for(float s:signs){
            slab(res(15),lacquer,paint,across*s,[&](float t,float z){return side(s,z,t);},all);
            // The narrow rail over the tyre terminates at a recessed dark liner.
            slab(2,Carbon,coal,-up,[&](float t,float z){
                vec3 p=side(s,z,0);
                p.x-=s*.343f*t;p.y+=.005f*t;return p;
            },all);
            slab(res(11),lacquer,paint,up,[&](float t,float z){
                float x=sideX(z,1.f);
                return cap(s*mix(min(cut,x*.88f),x,t),z);
            },all);
            slab(res(18),lacquer,paint,up,[&](float t,float z){
                return cap(s*t*min(cut,sideX(z,1.f)*.88f),z);
            },[&](float z){return z<start||z>end;});
            slab(2,Leather,ink,s*across,[&](float t,float z){
                vec3 p=cap(s*min(cut,sideX(z,1.f)*.88f),z);
                p.y=mix(.163f,p.y,t);return p;
            },all);
            for(float hub:{spec.front,spec.rear}){
                auto lip=[&](float t){
                    float z=hub+cos(pi*t)*gap;
                    vec3 p=side(s,z,0);
                    p.x+=s*.001f;return p;
                };
                wire(b,lip,res(52),.009f,wild?Indigo:Trim,wild?violet:rubber,5);
                if(!low){
                    wire(b,[&](float t){return lip(t)+up*.013f;},52,.011f,lacquer,paint,6);
                    for(float endSign:signs){
                        wire(b,[&](float t){return side(s,hub+endSign*(gap+.0579f*t),0);},8,.009f,Trim,coal);
                    }
                }
            }
        }
        for(float dir:signs){
            surface(b,res(62),res(21),lacquer,paint,aft*dir,[&](float u,float t){return fascia(dir,u*2-1,t);});
            surface(b,res(62),2,lacquer,paint,up,[&](float u,float t){
                vec3 p=fascia(dir,u*2-1,1);
                p.z=mix(dir<0?nose:tail,p.z,t);return p;
            });
        }
        b.box({0,.166f,0},{1.265f,.089f,4.278f},Carbon,ink);
        surface(b,1,1,Print,vec3(.9f),-up,[&](float u,float v){
            return vec3((v-.5f)*1.213f,.119f,(u-.5f)*4.248f);
        },wild?122:121);
        if(!low)for(float z:{spec.front,spec.rear})for(float s:signs){
            vec3 hub(s*.816f,spec.radius,z);
            for(float t:signs)b.rod({s*.337f,.16f,z+t*.21f},hub,.027f,.032f,Alloy,gunmetal,8);
            for(int k=0;k<4;k++)b.rod({s*.664f,.398f+.064f*k,z},{s*.664f,.421f+.064f*k,z},
                .072f,.075f,Alloy,wild?gold:gunmetal,10,true);
        }
    }
    float heightMix(float z)const{
        float peak=wild?.146f:.211f;
        float u=z<peak?(z-start)/(peak-start):(end-z)/(end-peak);
        return sin(sat(u)*pi*.5f);
    }
    vec3 glass(float u,float z)const{
        float r=heightMix(z);
        float x=u*mix(.741f,wild?.537f:.599f,r);
        float crown=roofY-.048f*u*u-.019f*pow(abs(u),8.f);
        return {x,mix(cap(x,z).y,crown,r),z};
    }
    vec3 quarter(float s,float z,float v)const{
        vec3 rail=cap(.741f*s,z);
        vec3 p=mix(rail,glass(s,z),v);
        p.x+=s*.037f*sin(v*pi)*heightMix(z);
        return p;
    }
    void canopy(){
        // The glass roof and side lights share their seam with the pillars.
        float f=wild?-.229f:-.134f;
        float r=wild?.581f:.784f;
        for(int j=0;j<3;j++){
            float lo=j==0?start:j==1?f:r;
            float hi=j==0?f:j==1?r:end;
            surface(m.windows,res(32),res(22),j==1?Smoked:Glass,glazing,up,
                [&](float u,float v){return glass(u*2-1,mix(lo,hi,v));});
            auto beam=[&](float z){
                wire(b,[&](float u){return glass(u*2-1,z);},res(32),.024f,Trim,ink,7);
            };
            beam(lo);if(j==2)beam(hi);
        }
        for(float s:signs){
            surface(m.windows,res(64),res(9),SideGlass,glazing,across*s,[&](float u,float v){
                return quarter(s,mix(start,end,u),v);});
            auto rail=[&](float u){return glass(s,mix(start,end,u));};
            auto belt=[&](float u){return cap(.741f*s,mix(start,end,u));};
            wire(b,rail,res(64),.036f,Trim,ink);
            wire(b,belt,res(64),.026f,Trim,ink);
            wire(b,[&](float u){return rail(u)+across*(s*.021f)+up*.012f;},res(62),.036f,lacquer,paint,9);
            wire(b,[&](float u){return belt(u)+across*(s*.021f);},res(62),.014f,
                wild?Prismatic:Bright,wild?paint:chrome,6);
            for(int j=0;j<2;++j){
                float v=j==0?start:end,dz=j==0?.252f:-.426f;
                surface(b,res(11),res(21),lacquer,paint,s*across,[&](float u,float t){
                    float z=v+u*dz*(1.f-.35f*t);
                    auto p=quarter(s,z,t);
                    p.x+=.007f*s;return p;
                });
                wire(b,[&](float t){return quarter(s,v+dz*(1.f-.35f*t),t);},res(15),.018f,Trim,ink);
            }
            // Long swept buttress. The rear edge rolls down towards the tail.
            if(wild){
                surface(b,res(38),res(8),Prismatic,paint,up,[&](float t,float k){
                    float z=mix(.36f,2.099f,t);
                    vec3 a=glass(s,z> end?end:z);
                    if(z>end)a=cap(.766f*s,z);
                    vec3 p=a;
                    p.x+=s*(.014f+.172f*k)*sqrt(t);
                    p.y=mix(1.18f,.888f,t)+.099f*sin(t*pi)-.13f*k*k*t;
                    p.z=z;return p;
                });
            }
            if(low)continue;
            float bar=wild?.597f:.572f;
            wire(b,[&](float t){return quarter(s,bar+t*.083f,t);},12,.013f,Bright,gunmetal);
            // Short stalks and asymmetric mirrors.
            vec3 mount=quarter(s,start+.412f,.087f);
            vec3 mirror(s*1.069f,wild?.969f:.947f,start+.563f);
            wire(b,[&](float t){return bezier(mount,mount+aft*.088f,mirror-s*across*.139f-up*.071f,mirror,t);},
                13,.019f,Alloy,gunmetal,9);
            b.ellipsoid(mirror,{.138f,.047f,.053f},lacquer,paint,23,12,-.118f*s,.021f,s*.114f);
            vec3 ax=safe(across+aft*(s*.151f));
            badge(b,mirror+aft*.058f,ax,up,{.224f,.075f},.035f,Trim,ink);
            badge(b,mirror+aft*.067f,ax,up,{.205f,.062f},.027f,Mirror,chrome);
            // Sweep the rear shutline over the door and curve it into the sill.
            for(float edge:signs){
                auto key=[&](float u){return edge<0?-.789f+.348f*square(1-u):.823f-.273f*square(1-u)-.037f*pow(u,12.f);};
                wire(b,[&](float u){return side(s,key(u),.04f+u*.96f)+across*(s*.001f);},
                    34,.0026f,PaintLine,coal,5);
                wire(b,[&](float u){float z=mix(key(1),key(1)-edge*.106f,u);
                    return cap(s*mix(sideX(z,1),.741f,u),z);},14,.0028f,PaintLine,coal);
            }
            // Recessed handle.
            wire(b,[&](float u){return side(s,.419f+u*.216f,.863f+u*.026f);},12,.012f,Trim,ink,7,.648f);
            wire(b,[&](float u){return side(s,.431f+u*.186f,.866f+u*.027f)+across*(s*.008f);},
                12,.007f,Alloy,chrome,7,.48f);
        }
        if(wild){
            // Hexagonal glass retainer with a wide central spine.
            auto join=[&](float x,float z,float x2,float z2){
                wire(b,[&](float t){return glass(mix(x,x2,t),mix(z,z2,t));},res(8),.008f,Alloy,gunmetal,5);
            };
            for(float s:signs){
                join(0,f,s*.247f,.061f);join(.247f*s,.061f,.244f*s,.374f);
                join(.244f*s,.374f,0,r);
                join(.247f*s,.061f,.754f*s,-.019f);
                join(.244f*s,.374f,.754f*s,.464f);
                join(.754f*s,.464f,s,.329f);join(.754f*s,-.019f,s,.144f);
            }
            for(int i=0;i<2;i++)for(float s:signs){
                auto fin=[&](float u,float v){
                    float z=mix(.506f,2.164f,u);
                    float x=(.106f+v*(.34f-.153f*u))*(1-.713f*pow(u,5.f));
                    vec3 p=z<end?glass(s*x,z):cap(s*x*.76f,z);
                    p.y+=.025f+.137f*ramp(.04f,.58f,u)*(1-u)+.028f*(1-v)-i*.046f;return p;
                };
                surface(b,res(36),res(9),i?Carbon:lacquer,i?ink:paint,up,fin);
            }
        }else{
            wire(b,[&](float t){return glass(0,mix(f,r,t));},res(24),.057f,Trim,ink,10);
            for(float s:signs)wire(b,[&](float t){return glass(s*.1f,mix(f,r,t));},res(16),.005f,Alloy,gunmetal);
        }
    }
    void sides(){
        for(float s:signs){
            auto rail=[&](float u,float v){
                float z=mix(-.995f,.964f,u);
                vec3 p=side(s,z,v*.142f);
                p.x+=s*(.032f+.041f*sin(u*pi))*(1-v);
                p.y-=.025f*(1-v);
                return p;
            };
            surface(b,res(38),res(6),wild?Prismatic:Alloy,wild?paint:gunmetal,s*across,rail);
            wire(b,[&](float t){return rail(t,0);},res(38),.017f,Carbon,ink);
            auto fold=[&](float u,float v){
                float z=mix(wild?-.863f:-.926f,wild?.968f:.758f,u);
                float k=sin(pi*u),t=mix(.718f,.241f,sqrt(u));
                if(wild)t=.54f+.344f*u-.218f*k;
                auto p=side(s,z,t-v*k*(wild?.282f:.103f));
                p.x+=s*(.003f+(1-v)*k*(wild?.096f:.045f));return p;
            };
            surface(b,res(41),res(8),wild?Carbon:lacquer,wild?ink:paint*.95f,s*across,fold);
            wire(b,[&](float t){return fold(t,0);},res(36),wild?.026f:.006f,lacquer,paint,6,.87f);
            if(!wild){
                // Inset sail vent and body crease beneath the window.
                wire(b,[&](float t){return side(s,-.897f+.247f*t,.624f-.435f*t)+s*across*.005f;},
                    res(24),.012f,Trim,coal,6,.95f);
                continue;
            }
            // Deep sill turbines with concentric bezels.
            for(float endSign:signs){
                float z=endSign*.797f;
                auto center=vec3(s*(endSign>0?1.002f:.988f),.334f,z);
                b.ellipsoid(center-s*across*.074f,{.143f,.212f,.221f},Prismatic,paint,res(27),res(18));
                b.rod(center-s*across*.035f,center+s*across*.057f,.193f,.157f,Carbon,ink,res(38),true);
                for(int j=0;j<3;++j){
                    float radius=.158f-j*.047f;
                    wire(b,[&](float t){return center+s*across*(.061f+j*.011f)+
                        (up*cos(t*tau)+aft*sin(t*tau))*radius;},res(37),j==0?.012f:.005f,
                        j==1?Lumen:Bright,j==1?ice:gunmetal);
                }
                vec3 target=center+s*across*.079f;
                badge(b,target,-aft*s,up,vec2(.231f),.114f,LED,vec3(.943f),114);
                b.ellipsoid(target+across*(s*.014f),{.018f,.047f,.047f},Lumen,frost,res(18),res(12));
            }
            // Blade sweeping across the outside of each wheel.
            for(float hub:{spec.front,spec.rear}){
                bool rear=hub>0;
                vec3 p(s*1.116f,.176f,hub-.361f),q(s*1.111f,.519f,hub+.413f);
                for(int j=0;j<2;j++){
                    auto arc=[&](float t){
                        auto point=bezier(p,vec3(s*1.164f,.261f,hub-.112f),vec3(s*1.154f,.451f,hub+.205f),q,t);
                        point.y+=j*.119f*(1-.475f*t);return point;
                    };
                    wire(b,arc,res(21),.037f,Prismatic,paint,8,.27f);
                    if(!low)wire(b,[&](float t){return arc(t)+s*across*.031f;},20,.006f,
                        j?Lumen:Indigo,j?ice:violet,5,.74f);
                    vec3 endPoint=side(s,rear?1.921f:-.493f,rear?.748f:.741f);
                    wire(b,[&](float t){
                        vec3 origin=arc(1);
                        return bezier(origin,origin+aft*.139f,endPoint-aft*.162f,endPoint,t);
                    },res(19),.041f,Prismatic,paint,8);
                }
                wire(b,[&](float t){return mix(p,vec3(s*.93f,.16f,hub-.514f),t);},4,.042f,Carbon,coal);
            }
            for(int j=0;j<3;++j){
                wire(b,[&](float t){
                    vec3 p=side(s,.646f+j*.079f+.087f*sin(t*pi)-t*.163f,.647f+.33f*t);
                    p.x+=s*(.056f*(1-t)+.025f*sin(t*pi));return p;
                },res(17),.022f,Carbon,ink,6,.97f);
            }
        }
    }
    // Front and rear light signatures, extractors and diffuser.
    void ends(){
        for(float dir:signs){
            bool front=dir<0;
            float lip=front?.057f:.069f;
            surface(b,res(56),res(6),Carbon,ink,aft*dir,[&](float u,float v){
                float x=2*u-1;
                float cut=front&&!wild?.017f:.088f;
                auto p=mask(dir,x,cut*v,lip*(1-v)+.0049f);
                float split=ramp(.28f,.62f,abs(x));
                p.y=mix(.079f+(front&&!wild?.013f:.026f)*split,p.y,v);
                p.x*=1+.079f*(1-v);return p;
            });
            for(int j=-3;j<=3;j++){
                if(!j)continue;
                vec3 p=mask(dir,j*.226f,.031f,.006f);
                b.beam(p-aft*(dir*.226f),p-up*.021f,front?.053f:.122f,.022f,Carbon,ink);
            }
        }
        if(wild)prismEnds();else silverEnds();
    }
    void silverEnds(){
        // Polished rolled edge around the air dam, following the fascia.
        auto splitter=[&](float t){
            return mask(-1,t*2-1,.018f,.006f);
        };
        wire(b,splitter,res(64),.0095f,Alloy,gunmetal,6,.89f);
        wire(b,[&](float t){
            float u=t*2-1;
            auto p=mask(-1,u,.0f,.052f);
            p.y=.092f+.013f*ramp(.28f,.62f,abs(u));
            p.x*=1.059f;
            return p;
        },res(62),.008f,Alloy,gunmetal,6);
        if(!low)for(float side:{-1.f,0.f,1.f}){
            vec3 p=splitter(.5f+side*.254f);
            b.rod(p-aft*.011f,p-aft*.051f-up*(side==0?.111f:.082f),.007f,.010f,Alloy,gunmetal,6,true);
        }
        // A single white strip continues across both headlamp recesses.
        auto light=[&](float x,float v,float out){
            float t=ramp(.38f,.998f,abs(x));
            float rise=.438f+.063f*t;
            float cross=cap(abs(x)*sideX(nose,1.f),nose).y;
            return mask(-1,x,(rise-arch(nose))/(cross-arch(nose))+v,out);
        };
        auto rear=[&](float u,float v,float out){
            return mask(1,u,.788f-.057f*pow(abs(u),4.f)+v,out);
        };
        auto stripe=[&](auto fn,float half,int mat,vec3 c,float depth){
            surface(b,res(62),2,mat,c,vec3(0,0,1),[&](float u,float v){
                float x=(u*2-1)*.986f;
                return fn(x,(v*2-1)*half,depth);
            });
        };
        stripe(light,.059f,Trim,gunmetal,.005f);
        stripe(light,.026f,Lumen,frost,.011f);
        stripe(rear,.061f,Trim,ink,.006f);
        stripe(rear,.023f,RedLumen,cherry,.012f);
        auto center=cap(0,nose+.102f)+up*.011f;
        vec3 v=safe(vec3(0,.475f,1));
        wire(b,[&](float t){return center+.041f*(across*cos(t*tau)+v*sin(t*tau));},res(36),.005f,Bright,chrome);
        wire(b,[&](float t){return center+safe(v+across)*(.081f*(t-.5f));},3,.005f,Bright,chrome);
        for(float s:signs){
            auto head=[&](float u,float v){
                float x=mix(.389f,.978f,u);
                return light(s*x,(-.154f+.278f*v)*pow(sat(sin(pi*u*.872f)),.64f),.018f);
            };
            surface(b,res(31),res(9),Trim,ink,-aft,head);
            wire(b,[&](float t){return head(t,1);},res(27),.0043f,Lumen,frost);
            wire(b,[&](float t){return head(t,.104f)-aft*.003f;},res(27),.0034f,Alloy,chrome);
            wire(b,[&](float t){return head(t,.554f)-aft*.004f;},res(29),.008f,Lumen,frost);
            for(float x:{.685f,.87f}){
                auto p=light(s*x,.087f,.035f);
                badge(b,p,across,up,{.087f,.024f},.009f,LED,frost,107);
            }
            if(!low)for(int k=0;k<13;k++){
                float u=.24f+.047f*k;
                vec3 p=head(u,.147f)-aft*.002f;
                b.rod(p,p+vec3(-s*.008f,.024f,0),.0028f,.0022f,Alloy,gunmetal,5);
            }
            // Side ducts under the lamp.
            auto slot=[&](float t,float j){
                float x=.824f+.153f*t+(j-.5f)*.115f*sqrt(sat(sin(pi*t)));
                return mask(-1,s*x,.174f+.614f*t,.013f);
            };
            surface(b,res(18),res(6),Carbon,ink,-aft,slot);
            wire(b,[&](float t){return slot(t,1);},res(21),.009f,Alloy,chrome,5,.59f);
            wire(b,[&](float t){
                float z=mix(nose+.162f,start-.015f,t);
                float x=(.423f+.23f*t)*mix(.75f,1.f,ramp(0,.13f,t));
                return cap(s*x,z);},res(46),.0026f,Trim,coal);
            auto f=[&](float t){
                float z=mix(tail,1.898f,t);
                auto a=side(s,z,.747f-ease(t)*.088f);
                return a+across*(s*.002f);
            };
            wire(b,f,res(23),.026f,Trim,ink,8,.88f);
            wire(b,[&](float t){return f(t)+s*across*.026f;},res(23),.01f,RedLumen,cherry,6,.74f);
        }
        for(float s:signs){
            b.rod(rear(s*.931f,.011f,.004f),side(s,tail,.732f),.008f,.008f,RedLumen,cherry,7);
            b.box({s*.526f,.212f,tail+.004f},{.083f,.036f,.035f},Reverse,frost);
        }
        auto vent=[&](float u,float v){
            return mask(1,(u*2-1)*(.884f-.068f*v),.047f+.263f*v+.041f*sin(u*pi),.009f);
        };
        surface(b,res(36),res(9),Carbon,ink,aft,vent);
        wire(b,[&](float t){return vent(t,1);},res(42),.013f,Trim,gunmetal);
    }
    void prismEnds(){
        for(float s:signs){
            // The outer lamps sit higher than the inner projector.
            auto pod=[&](float u,float v){
                float a=sin(pi*u*.918f);
                float x=.38f+u*.574f;
                float lo=.752f-.066f*a-.214f*u;
                float hi=.752f+.223f*a+.109f*u;
                return mask(-1,s*x,mix(lo,hi,v),.02f);
            };
            surface(b,res(32),res(10),Carbon,ink,-aft,pod);
            for(float v:{0.f,1.f})wire(b,[&](float t){return pod(t,v);},res(28),.009f,Alloy,gunmetal,6,.78f);
            wire(b,[&](float t){return pod(t,.113f)-aft*.004f;},res(34),.009f,Lumen,ice,7,.61f);
            wire(b,[&](float t){return pod(.99f+.008f*sin(pi*t),.12f+.81f*t);},res(9),.008f,Lumen,frost,5,.63f);
            int j=0;
            for(float u:{.464f,.751f,.929f}){
                vec3 p=pod(u,u>.9f?.751f:.55f)-aft*.028f;
                float r=j==2?.026f:j==1?.056f:.042f;
                b.rod(p+aft*.035f,p,r*1.21f,r*1.082f,Alloy,chrome,res(20),true);
                badge(b,p-aft*.003f,across,up,vec2(2*r),r,LED,frost,112);
                wire(b,[&](float t){return p-aft*.006f+(up*cos(t*tau)+across*sin(t*tau))*.99f*r;},res(22),.004f,Lumen,ice);
                ++j;
            }
            auto intake=[&](float u,float v){
                float x=mix(.078f,.958f,u);
                float lo=.042f+.075f*sin(pi*u);
                float hi=.53f+.178f*sin(pi*u)-.112f*u;
                return mask(-1,s*x,mix(lo,hi,v),.011f);
            };
            surface(b,res(26),res(10),Carbon,ink,-aft,intake);
            wire(b,[&](float u){return intake(u,0);},res(27),.011f,Prismatic,paint);
            for(int j=0;j<3;j++){
                auto vein=[&](float t){
                    float x=.04f+.059f*j+.57f*pow(t,1.82f);
                    return intake(x,.028f+.962f*(1.f-pow(1-t,3.f)))-aft*.009f;
                };
                wire(b,vein,res(31),.017f,Alloy,gunmetal,7,.53f);
                wire(b,[&](float t){return vein(t)-aft*.014f;},res(31),.008f,Lumen,ice,6,.58f);
            }
            wire(b,[&](float u){return intake(.613f+.318f*sin(1.94f*u),1-u*u)-aft*.018f;},
                res(31),.011f,Lumen,frost);
            for(int j=1;j<5;++j){
                wire(b,[&](float u){return intake(.49f+.394f*u,j*.184f);},res(13),.009f,Trim,coal);
            }
            // Aft pods, with the second loop of blue immediately below.
            auto after=[&](float u,float v){
                float x=.186f+.793f*u;
                return mask(1,s*x,.754f+.09f*ease(u)+v*(.027f+.092f*hump(u-.746f,.214f)),.011f);
            };
            surface(b,res(39),res(11),Carbon,ink,aft,[&](float u,float v){return after(u,(v-.5f)*3.46f);});
            wire(b,[&](float t){
                float p=cos(t*tau)*.5f+.5f;
                return after(p,sin(t*tau))+aft*.01f;},res(64),.011f,RedLumen,cherry,7);
            for(int j=0;j<3;j++)wire(b,[&](float t){
                return mask(1,s*(.211f+.528f*t+.056f*j),.32f+t*t*.311f+j*.047f,.021f);
            },res(24),.006f,Lumen,ice,6,.74f);
            // Blade fins emerging from the rear wheel fairings.
            for(int a=0;a<2;++a){
                auto fin=[&](float t,float k){
                    vec3 foot=cap(s*(a?.641f:.867f),a?1.28f:1.533f);
                    vec3 p=foot+vec3(s*(.195f*t+.024f*sin(k*pi)),t*(a?.26f:.398f),.68f*t);
                    p.z+=(1.f-t)*.621f*(k-.36f);
                    p.y+=sin(k*pi)*.073f*(1.f-t)-.058f*(1-t);
                    return p;
                };
                surface(b,res(19),res(8),Alloy,vec3(.45f,.681f,.834f),s*across,fin);
                wire(b,[&](float t){return fin(t,0);},res(14),.009f,Lumen,ice,5,.92f);
            }
            // Slotted extractor blades follow the long curves of the bonnet.
            for(int a=0;a<2;++a){
                auto slot=[&](float u,float v){
                    float x=(a?.221f:.48f)+(a?.127f:.119f)*u;
                    float z=a?mix(1.38f,2.196f,u):mix(-2.05f,-1.26f,u);
                    float w=sqrt(sat(sin(pi*u)))*(a?.082f:.106f);
                    vec3 p=cap(s*(x+w*(v*2-1)),z);p.y+=.004f;return p;
                };
                surface(b,res(27),res(7),Carbon,ink,up,slot);
                for(int j=0;j<10;j++)
                    wire(b,[&](float t){return slot(.09f+j*.087f+.041f*sin(t*pi),t)+up*.005f;},
                        res(14),.007f,Alloy,gunmetal*1.38f,5,.37f);
            }
        }
        for(int i=0;i<3;i++){
            vec3 c=mask(1,i==0?0.f:i==1?.161f:-.161f,i==0?.718f:.5f,.061f);
            float r=i==0?.103f:.082f;
            b.rod(c-aft*.108f,c,r*1.24f,r,Carbon,ink,res(34),true);
            badge(b,c+aft*.003f,across,up,vec2(r*1.765f),r,LED,vec3(.91f),115);
            wire(b,[&](float t){return c+(across*cos(t*tau)+up*sin(t*tau))*r;},res(32),.008f,Bright,chrome);
        }
        wire(b,[&](float t){
            float a=t*tau;
            return mask(1,.067f*cos(a)*(1+.31f*sin(a)),.236f+.118f*sin(a),.023f);
        },res(38),.011f,RedLumen,cherry);
        vec3 p=cap(0,nose+.052f);
        badge(b,p+up*.009f,across,safe(up*.71f+aft),{.061f,.055f},.024f,Print,vec3(1),113);
    }
    void wheels(){
        Batch& w=m.wheel;
        float tire=spec.radius,r=tire-(wild?.051f:.057f),h=spec.width*.5f;
        int count=res(62);
        auto point=[](float x,float rad,float a){return vec3(x,rad*cos(a),rad*sin(a));};
        auto band=[&](float x0,float r0,float x1,float r1,int mat,vec3 color){
            for(int i=0;i<=count;i++){
                float u=float(i)/count,t=u*tau;
                vec3 n=safe(point(r1-r0,x0-x1,t));
                auto k=w.put(point(x0,r0,t),n,{u,.5f+.5f*x0/h},mat,color);
                w.put(point(x1,r1,t),n,{u,.5f+.5f*x1/h},mat,color);
                if(i)w.face(k-2,k-1,k+1,k);
            }
        };
        band(h*.951f,r,h*1.027f,tire-.036f,Tire,rubber);
        band(h*1.027f,tire-.036f,.95f*h,tire-.013f,Tire,rubber*1.15f);
        band(h*.95f,tire-.013f,.79f*h,tire,Tread,rubber);
        band(h*.79f,tire,-.79f*h,tire,Tread,rubber);
        band(-h*.79f,tire,-.966f*h,tire-.015f,Tread,rubber);
        band(-h*.966f,tire-.015f,-h,r,Tire,rubber);
        band(-h,r,-h,0,Trim,ink);
        band(-h,r,h*.918f,r,Alloy,gunmetal);
        band(h*.919f,r,h*.98f,r-.008f,Bright,chrome);
        band(h*.95f,r-.008f,h*.86f,r-.035f,Alloy,wild?gunmetal:chrome);
        band(h*.86f,r-.035f,h*.44f,r-.059f,Carbon,ink);
        band(h*.207f,r-.062f,h*.207f,.056f,Alloy,gunmetal*1.456f);
        band(h*.198f,.086f,h*.773f,.073f,Alloy,gunmetal);
        band(h*.773f,.073f,h*.833f,0,Trim,ink);
        if(wild){
            for(float scale:{.38f,.66f,.875f}){
                float rad=r*scale;
                band(h*.83f,rad-.013f,h*.83f,rad+.013f,Lumen,ice);
                band(h*.83f,rad+.014f,h*.76f,rad+.026f,Prismatic,paint);
                band(h*.83f,rad-.013f,h*.677f,rad-.026f,Bright,gunmetal);
            }
            w.ellipsoid({h*.813f,0,0},{.065f,.15f,.15f},Alloy,vec3(.283f,.527f,.792f),res(28),res(18));
            w.ellipsoid({h*1.128f,0,0},{.034f,.083f,.083f},Lumen,frost,res(23),res(14));
            if(!low)for(int i=0;i<28;i++){
                float phi=tau*i/28.f;
                w.beam(point(.105f,.142f,phi),point(.11f,.28f,phi+.125f),.011f,.016f,Alloy,gunmetal);
            }
        }else{
            // Five scimitar spokes with a brushed shoulder and a dark channel.
            for(int j=0;j<5;j++){
                auto blade=[&](float t,float v){
                    float z=mix(.061f,r-.023f,t);
                    float a=j*tau/5.f+.952f*t-.416f*t*t+v*(.099f+.253f*pow(t,3.f)+.175f*(1-t));
                    return point(h*(.792f+.124f*sin(pi*t)+.101f*t+.055f*cos(pi*v)),z,a);
                };
                surface(w,res(16),res(7),Alloy,chrome,across,[&](float u,float v){return blade(u,v*2-1);});
                surface(w,res(16),2,Carbon,coal,across,[&](float u,float v){return blade(u,v*.48f-.627f)+across*.001f;});
                wire(w,[&](float u){return blade(u,1);},res(17),.009f,Bright,chrome);
                if(low)continue;
                float phi=tau*j/5.f;
                w.rod(point(.097f,.056f,phi),point(.124f,.056f,phi),.011f,.009f,Bright,chrome,6,true);
                for(int i=0;i<4;i++){
                    vec3 p=point(h*.21f,.219f,phi+.28f*i);
                    w.rod(p,p+across*.003f,.006f,.006f,Trim,ink,6,true);
                }
            }
            if(!low)badge(w,vec3(.124f,0,0),-aft,up,vec2(.078f),.038f,Print,chrome,104);
        }
    }
};
} // namespace
void trimInterior(Automobile&,int id,bool distant);
Automobile makeConcept(int id,bool distant){
    Studio shop(id,distant);
    shop.shell();shop.canopy();shop.sides();shop.ends();shop.wheels();
    trimInterior(shop.m,id,distant);
    return std::move(shop.m);
}
} // namespace isle
