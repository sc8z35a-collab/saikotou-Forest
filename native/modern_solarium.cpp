#include "solarium.hpp"
namespace isle::yard {
namespace {
using namespace court;
// Match each walking region to the physical deck. A horizontal scan of
// the two eccentric ellipses also cuts the swept slot over the rising stair.
void terrace(Villa& v,bool top){
    const Ellipse& plan=top?upper:first;
    int slices=top?240:144;
    float y=top?high:low,bottom=top?soffit:.477f;
    auto opening=[&](float z){
        auto hole=well.span(z);
        float dy=abs(z-datum.y);
        if(dy<ro*sin(half))hole.y=datum.x+sqrt(ro*ro-dy*dy)+.064f;
        return hole;
    };
    for(int i=0;i<slices;i++){
        float a=mix(-plan.radii.y,plan.radii.y,float(i)/slices);
        float b=mix(-plan.radii.y,plan.radii.y,float(i+1)/slices);
        vec2 start=plan.span(a),end=plan.span(b),c=opening(a),d=opening(b);
        auto tile=[&](float x0,float x1,float u,float w){
            vec3 p(x0,y,a),q(x1,y,a),m(u,y,b),n(w,y,b);
            float width=.5f*(x1-x0+w-u);
            if(width<.002f)return;
            v.face(p,q,n,m,Teak,pine,up);
            vec3 dy=up*(bottom-y);
            v.face(p+dy,q+dy,n+dy,m+dy,top?Walnut:Concrete,top?latte:silk,-up);
            v.room.floor(plane(v.origin)+vec2(.25f*(x0+x1+u+w),.5f*(a+b)),{width,b-a},v.origin.y+y);
        };
        if(top&&(abs((a+b)*.5f-datum.y)<=ro*sin(half))){
            tile(start.x,c.x,end.x,d.x);
            auto innerEdge=[&](float z){
                float d=abs(z-datum.y);
                return datum.x+(d<=ri*sin(half)?sqrt(ri*ri-d*d):d/tan(half));
            };
            float ca=well.span(a).y,cb=well.span(b).y;
            tile(ca,innerEdge(a),cb,innerEdge(b));
            v.face({innerEdge(a),bottom,a},{innerEdge(b),bottom,b},
                {innerEdge(b),y,b},{innerEdge(a),y,a},Enamel,snow,X);
            tile(c.y,start.y,d.y,end.y);
            v.face({c.y,bottom,a},{d.y,bottom,b},{d.y,y,b},{c.y,y,a},Satin,snow,-X);
        }else tile(start.x,start.y,end.x,end.y);
    }
    constexpr int n=160;
    for(int j=0;j<n;j++){
        float a=j*tau/n,b=(j+1)*tau/n;
        auto p=plan.point(a,y),q=plan.point(b,y);
        vec3 na=plan.normal(a),nb=plan.normal(b);
        float inset=top?.387f:.66f;
        vec3 u=p-up*.131f,m=q-up*.131f,w=p-na*inset+up*(bottom-y),r=q-nb*inset+up*(bottom-y);
        v.face(p,q,m,u,Enamel,snow,safe(na+nb));
        v.face(u,m,r,w,Gel,porcelain,safe(na+nb-up));
        v.line(u,m,.019f,Titanium,steel,6);
        if(top){
            vec3 j0=well.point(a,y),j1=well.point(b,y);
            v.face(j0,j1,j1-up*.399f,j0-up*.399f,Walnut,walnut,-well.normal(a));
            // Recessed glass at the base of the open-air light well keeps
            // rain off the first-floor lounge without covering the roof cut.
            vec3 c=lift(well.center,soffit+.026f);
            v.face(c,j0-up*.374f,j1-up*.374f,c,Clear,glassBlue,-up);
            if(j%10==0)v.line(c,j0-up*.374f,.015f,Titanium,steel,6);
        }
    }
}
// A discretised annular curtain wall. All mullions are radial, thin panes
// connect the exact ellipse vertices, and each sash omits its passage.
void curtain(Villa& v,Ellipse shape,int panels,float y,float height,float gate,float clear,bool rail,bool outside=true){
    float frame=rail?.026f:.048f;
    int n=panels*3;
    auto paneHeight=[&](float a){return height>0?y+height:head(a)+.032f;};
    for(int j=0;j<n;++j){
        float a=j*tau/n,b=(j+1)*tau/n,mid=.5f*(a+b);
        bool door=clear>0&&abs(angleDiff(mid,gate))<clear;
        if(door)continue;
        vec3 normal=shape.normal(mid)*(outside?1.f:-1.f);
        vec3 p=shape.point(a,y),q=shape.point(b,y);
        vec3 u=shape.point(a,paneHeight(a)),w=shape.point(b,paneHeight(b));
        vec3 glassTone=rail?vec3(.446f,.621f,.702f):glassBlue;
        v.face(p,q,w,u,Clear,glassTone,normal);
        v.strip(p+up*.031f,q+up*.031f,rail?.063f:.096f,rail?.049f:.164f,Titanium,rail?steel:graf);
        if(rail)v.line(u,w,.017f,Chrome,chrome,7);
        else{
            v.strip(u,w,.117f,.17f,Satin,ink);
            v.line(u-up*.067f,w-up*.067f,.013f,Titanium,steel,5);
        }
        if(j%3==0||abs(angleDiff(a,gate+clear))<.033f)
            v.strip(p,u,frame,rail?.032f:.156f,Titanium,rail?steel:graf,cross(up,normal));
        v.rail(plane(p),plane(q),y-.029f,max(u.y,w.y),rail?.047f:.124f,!rail);
    }
}
// The V legs use the four base pins and eight steel head plates scheduled on
// the elevation. Pivot pins, collars and weld bands are separate geometry.
void braces(Villa& h){
    for(float s:signs)for(int j=0;j<2;j++){
        vec3 foot=j?vec3(5.6f,low,3.35f*s):vec3(-.8f,low,4.55f*s);
        vec3 a=j?vec3(4.1f,high,5.2f*s):vec3(-2.5f,high,4.9f*s);
        vec3 b=j?vec3(7.4f,high,4.45f*s):vec3(1,high,5.3f*s);
        h.box(foot+up*.037f,{.609f,.079f,.534f},Titanium,steel);
        h.line(foot+up*.139f-Z*.267f,foot+up*.139f+Z*.267f,.13f,Titanium,storm,16,true);
        for(float k:signs)for(float d:signs){
            vec3 q=foot+vec3(k*.237f,.082f,d*.193f);
            h.line(q,q+up*.029f,.031f,Chrome,steel,6,true);
        }
        for(vec3 top:{a,b}){
            // The architectural datum is the top of slab. The exposed
            // length terminates at the underside of the connection plate.
            vec3 end=mix(foot,top,(soffit-low+.025f)/(high-low));
            h.line(foot,end,.1337f,Satin,silk,22,true);
            h.line(mix(foot,end,.942f),end,.151f,Titanium,steel,18,true);
            h.box(end-up*.027f,{.479f,.067f,.461f},Satin,steel);
            for(int k=0;k<9;k++){
                vec3 p=mix(foot,end,(k+.5f)/9);
                h.barrier(p,{.34f,.343f,.312f});
            }
        }
    }
}
void roofSkin(Villa& v){
    // Eccentric rings lift and twist towards the east. A separate cedar
    // underside follows the variable clear height of the second floor.
    constexpr int n=144;
    for(int i=0;i<n;i++){
        float a=tau*i/n,b=tau*(i+1)/n;
        vec3 outer=roof.normal((a+b)*.5f),inner=well.normal((a+b)*.5f);
        for(int j=0;j<10;++j){
            float t=j/10.f,s=(j+1)/10.f;
            vec3 p=canopy(a,t,true),q=canopy(b,t,true),u=canopy(a,s,true),w=canopy(b,s,true);
            v.face(p,q,w,u,Enamel,porcelain);
            auto c=canopy(a,t,false),d=canopy(b,t,false),e=canopy(a,s,false),f=canopy(b,s,false);
            v.face(c,d,f,e,j<9?Walnut:Enamel,j<9?pine:snow,-up);
            if(j==0){
                v.face(p,q,d,c,Enamel,snow,-inner);
                v.line(p,q,.017f,Satin,steel,7);
                v.line(c,d,.019f,Warm,amber*.861f,6);
            }
            if(j==9){
                v.face(u,w,f,e,Enamel,snow,outer);
                v.line(u,w,.024f,Chrome,steel,6);
            }
            if(i%9==0)v.line(p+up*.004f,u+up*.004f,.008f,Titanium,steel,5);
        }
        // Curved laminated wood ribbons occupy the north side.
        if(i>=n/2-8||i<3)for(int j=0;j<5;++j){
            float t=.042f+.047f*j;
            auto p=canopy(a,t,true),q=canopy(b,t,true);
            v.strip(p+up*.088f,q+up*.088f,.162f,.104f,Walnut,walnut);
        }
        // Radial shingled photovoltaic strings split into replaceable modules.
        if(i<n/2+2||i>n-26){
            for(int j=0;j<2;j++){
                float t=.406f+.139f*j,s=t+.137f;
                auto p=canopy(a,t,true)+up*.069f,q=canopy(b,t,true)+up*.069f,
                     u=canopy(a,s,true)+up*.069f,w=canopy(b,s,true)+up*.069f;
                v.face(p,q,w,u,Photovoltaic,solar,up,{2,5});
                v.line(p,q,.012f,Titanium,steel,6);
                v.line(p,u,.009f,Titanium,graf,5);
                if(j==1)v.line(u,w,.019f,Titanium,steel,6);
            }
        }
        // Curtain on the inside of the open court. The top is glass-free
        // across the full 7.80 x 4.30 m ellipse.
        vec3 c=well.point(a,high),d=well.point(b,high);
        vec3 p=canopy(a,0,false),q=canopy(b,0,false);
        v.face(c,d,q,p,Clear,glassBlue,-inner);
        v.strip(c,d,.089f,.127f,Titanium,storm);
        if(i%6==0)v.strip(c,p,.049f,.093f,Satin,ink,cross(up,inner));
        v.rail(plane(c),plane(d),high-.287f,max(p.y,q.y),.083f);
    }
    // Ceiling collision follows the ring, preserving the open centre.
    for(int i=0;i<90;i++){
        float z=(i-44.5f)*.15f;
        auto o=roof.span(z),h=well.span(z);
        auto cap=[&](float x,float y){
            if(y-x>.003f)v.barrier({.5f*(x+y),7.437f,z},{y-x,.517f,.152f});
        };
        if(abs(z-well.center.y)<well.radii.y){cap(o.x,h.x);cap(h.y,o.y);}
        else cap(o.x,o.y);
    }
}
} // namespace
namespace {
using namespace court;
void landing(Villa& v,vec3 a,vec3 b,vec3 c,vec3 d,int tile,vec3 tone){
    // Store actual top and bottom faces and thin fascia, then subdivide
    // the rotated footprint for the same physical floor queries as a slab.
    v.face(a,b,c,d,tile,tone,up);
    v.face(a-up*.078f,d-up*.078f,c-up*.078f,b-up*.078f,Titanium,steel,-up);
    vec3 corner[]={a,b,c,d,a};
    for(int j=0;j<4;j++){
        vec3 p=corner[j],q=corner[j+1];
        v.face(p,q,q-up*.078f,p-up*.078f,Enamel,flax);
    }
    float lo=min(min(a.z,b.z),min(c.z,d.z)),hi=max(max(a.z,b.z),max(c.z,d.z));
    int n=max(1,int(ceil((hi-lo)/.048f)));
    float step=(hi-lo)/n;
    for(int j=0;j<n;j++){
        float z=lo+(j+.5f)*step,l=100,r=-100;
        for(int k=0;k<4;k++){
            vec3 p=corner[k],q=corner[k+1];
            if(z<min(p.z,q.z)||z>max(p.z,q.z)||abs(q.z-p.z)<1e-6f)continue;
            float x=mix(p.x,q.x,(z-p.z)/(q.z-p.z));
            l=min(l,x);r=max(r,x);
        }
        if(r>l)v.room.floor(plane(v.origin)+vec2((l+r)*.5f,z),{r-l,step},v.origin.y+a.y);
    }
}
} // namespace
void Villa::ribbonStair(){
    using namespace court;
    for(int j=0;j<count;++j){
        float u=float(j)/count,v=float(j+1)/count;
        auto a=stair(u,ri),b=stair(u,ro),c=stair(v,ro),d=stair(v,ri);
        a.y=b.y=c.y;
        landing(*this,a,b,c,d,Walnut,pine);
        strip(a-up*.051f,b-up*.051f,.026f,.034f,Chrome,steel);
        strip(a-up*.073f+safe(b-a)*.135f,b-up*.073f-safe(b-a)*.135f,.013f,.034f,Warm,amber);
        for(float radius:{ri+.117f,ro-.117f}){
            vec3 p=stair(u,radius)-up*.089f,q=stair(v,radius)-up*.089f;
            strip(p,q,.139f,.092f,Satin,graf);
        }
        for(float radius:{ri-.014f,ro+.014f}){
            vec3 p=stair(u,radius),q=stair(v,radius);
            if(j%2==0)line(p,p+up*1.028f,.016f,Titanium,steel,8,true);
            face(p+up*.134f,q+up*.134f,q+up*1.029f,p+up*1.029f,Clear,glassBlue);
            line(p+up*1.041f,q+up*1.041f,.027f,Walnut,walnut,10,true);
            rail(plane(p),plane(q),p.y-.082f,q.y+1.024f,.047f,false);
        }
    }
    // Landing east of the light well. Continue the outer rail only where
    // the floor borders the open stairwell.
    for(int j=0;j<count;j++){
        float a=mix(half,-half,float(j)/count),b=mix(half,-half,float(j+1)/count);
        auto p=tread(a,ro+.071f,high),q=tread(b,ro+.071f,high);
        if(j%4==0)line(p,p+up*.989f,.013f);
        face(p,q,q+up*.998f,p+up*.998f,Clear,glassBlue);
        rail(plane(p),plane(q),high-.054f,high+1.f,.036f,false);
        line(p+up,q+up,.018f);
    }
    // Six broad diagonal exterior steps. The top edge overlaps the arc.
    vec3 approach=safe(X*.45f+Z),w=cross(up,approach)*1.25f;
    vec3 toe=first.point(1.033f,0)+approach*1.703f;
    for(int i=0;i<6;i++){
        vec3 a=toe-approach*(i*.371f)+up*((i+1)*.15f),b=a-approach*.374f;
        landing(*this,a-w,a+w,b+w,b-w,Concrete,porcelain);
        line(a-w-up*.049f,a+w-up*.049f,.013f,Satin,steel,8);
        if(i%2==0)for(float s:signs)strip(a+w*(s*.652f),b+w*(s*.652f)-up*.145f,.067f,.063f,Titanium,steel);
    }
    for(float s:signs)
        stairGuard(toe+w*s+up*.127f,toe+w*s+up*low-approach*2.097f,3);
}
void Villa::solarium(){
    using namespace court;
    // Datum centres, spans, offsets and true opening are from the envelope
    // schedule. The drawing's +Y axis points north, world +Z points south.
    for(int i=0;i<96;i++){
        vec3 p=living.point(i*tau/96,0)*vec3(.91f,1,.913f),q=living.point((i+1)*tau/96,0)*vec3(.91f,1,.913f);
        face(p,q,q+up*.514f,p+up*.514f,Concrete,graf);
        rail(plane(p),plane(q),-.078f,.53f,.22f);
    }
    terrace(*this,false);terrace(*this,true);
    curtain(*this,first,42,low,1.1f,1.033f,.195f,true);
    curtain(*this,living,32,low,soffit-low,1.052f,.203f,false);
    curtain(*this,upper,54,high,1.1f,0,0,true);
    curtain(*this,suite,48,high,-1,0,.229f,false);
    for(float angle:{.855f,1.263f}){
        vec3 point=living.point(angle,low);
        line(point,point+up*2.89f,.046f,Satin,graf,10,true);
        handle(point+up*1.192f,up,living.normal(angle),.487f);
    }
    for(float a:{.228f,-.228f}){
        vec3 point=suite.point(a,high);
        line(point,point+up*(head(a)-high),.054f,Satin,graf,10,true);
        handle(point+up*1.19f,up,suite.normal(a),.493f);
    }
    braces(*this);ribbonStair();roofSkin(*this);
    // The west canopy shades the outside lounge and produces electricity.
    for(int i=0;i<14;++i){
        float angle=2.586f+(i+.5f)*1.103f/14;
        vec3 n=first.normal(angle),span=safe(cross(n,up));
        solarPanel(first.point(angle,soffit+.007f)-n*.046f,n*.889f,span*.424f,up,5,3);
    }
    shelter(-5.421f,6.668f,-3.909f,3.39f,.713f,3.802f);
    shelter(-7.316f,11.58f,-5.547f,5.354f,4.128f,7.356f);
    solariumInside();
}
} // namespace isle::yard
