#include "marine.hpp"

namespace isle {
void Island::prepareBerths(){
    // Form small grass/gravel clearings, blending into the existing contour.
    // Generate resources first to keep gather and regrowth ids stable.
    for(int k=-1;k<int(landings.size());++k){
        bool quay=k<0;
        vec2 pad=quay?mooring-vec2(0,15):landings[k];
        vec2 size=quay?vec2(3.1f,18.f):vec2(6.27f,6.55f);
        vec2 feather=quay?vec2(2.4f,1.5f):vec2(8.f,9.f);
        float level=land.at(pad);
        auto dist=[&](vec2 q){return length(max(abs(q-pad)-size,vec2(0))/feather);};
        vector<Prop> replant;
        for(auto& c:cells){
            auto& list=c.props;
            list.erase(std::remove_if(list.begin(),list.end(),[&](const Prop& p){
                vec2 q=plane(p.pos());float d=dist(q);
                if(!quay&&p.type<=Spruce&&distance(q,pad)<14.45f)return true;
                if(!quay&&p.type==Coconut&&distance(q,pad)<14.97f)return true;
                if(!quay&&p.type>=Thorn&&p.type<Nut&&distance(q,pad)<10.03f)return true;
                if(d>1.28f)return false;
                auto moved=p;
                moved.model.origin.y-=land.at(q);
                if(d<.346f||distance(q,pad)<length(size)+p.radius*1.5f){
                    if(p.id<0&&(d<.156f||p.type<=Log))return true;
                    if(p.id>=0){
                        float s=q.x>pad.x?1.f:-1.f;
                        q.x=pad.x+s*(size.x+1.84f+.73f*fract(q.y*.435f));
                        if(quay)q.y=min(q.y,pad.y-10.77f);
                        moved.model.origin.x=q.x;moved.model.origin.z=q.y;
                    }
                }
                replant.push_back(moved);return true;
            }),list.end());
        }
        if(!quay){
            for(int j=-17;j<=17;j++)for(int i=-16;i<=16;i++){
                vec2 p=pad+vec2(i,j);
                float d=dist(p);
                if(d>=1.f)continue;
                int x=int(p.x)+Relief::cx,z=int(p.y)+Relief::cz;
                float h=mix(level,land.at(p),ease(d));
                land.elevation[z*Relief::width+x]=uint16_t(round((h+64)*200));
                if(x%2==0&&z%2==0){
                    auto& mask=land.soilMap[(z/2)*Relief::sw+x/2];
                    float weight=1-ramp(0,.62f,d);
                    mask.y=uint8_t(mix(float(mask.y),184.f+26.f*cos(.77f*i+.42f*j),weight));
                    mask.z=uint8_t(mask.z*(1-weight));
                }
            }
        }
        for(auto& a:replant){
            vec2 q=plane(a.pos());
            a.model.origin.y+=land.at(q);
            if(a.id>=0)items[a.id].pos=a.pos();
            plant(a.type,a.pos(),a.model.origin.w,vec3(a.model.size),a.model.size.w,a.radius,a.id);
        }
    }
}
void Island::buildFleet(){
    auto& yacht=fleet[0];
    yacht.site={mooring,false,0};yacht.base=0;yacht.extent={10.5f,46.f};
    yard::makeYacht(yacht);
    for(size_t k=0;k<landings.size();k++){
        auto& v=fleet[k+1];
        v.site={landings[k],false,int(k+1)};
        v.base=land.at(v.site.center);v.extent={7.3f,7.5f};
        yard::makeLaunch(v,int(k));
    }
}
}
namespace isle::yard {
void Yard::soft(vec3 p,vec3 size,float radius,int mat,vec3 color,bool solid,int steps,mat3 rot){
    auto& batch=*out;
    vec3 half=size*.5f;
    float r=min(radius,.995f*min(half.x,min(half.y,half.z)));
    vec3 core=half-r;
    int last=2*steps+1;
    auto coord=[&](int i,int axis){
        return i<=steps?-half[axis]+r*i/steps:half[axis]-r*(last-i)/steps;
    };
    for(int f=0;f<3;f++)for(float s:signs){
        int u=(f+1)%3,v=(f+2)%3;
        for(int j=0;j<=last;j++)for(int i=0;i<=last;i++){
            vec3 q;
            q[f]=half[f]*s;q[u]=coord(i,u);q[v]=coord(j,v);
            vec3 center=clamp(q,-core,core);
            vec3 n=safe(q-center);
            auto k=batch.put(origin+p+rot*(center+n*r),rot*n,{q[u],q[v]},mat,color);
            if(i&&j){
                if(s>0)batch.face(k-last-2,k-last-1,k,k-1);
                else batch.face(k-1,k,k-last-1,k-last-2);
            }
        }
    }
    if(solid)barrier(p,abs(rot[0])*size.x+abs(rot[1])*size.y+abs(rot[2])*size.z);
}
void Yard::ring(vec3 c,vec3 axis,float r,float tube,int mat,vec3 tone,int slices,int sides){
    axis=safe(axis);
    vec3 x=safe(cross(axis,abs(axis.y)<.95f?up:Z)),y=cross(axis,x);
    for(int j=0;j<=slices;++j)for(int i=0;i<=sides;++i){
        float u=float(j)/slices,v=float(i)/sides;
        vec3 d=x*cos(tau*u)+y*sin(tau*u);
        vec3 n=d*cos(tau*v)+axis*sin(tau*v);
        auto k=out->put(origin+c+d*r+n*tube,n,{u,v},mat,tone);
        if(i&&j)out->face(k-sides-2,k-sides-1,k,k-1);
    }
}
void Yard::cushion(vec3 p,vec3 size,vec3 color,float r){
    soft(p,size,r,Linen,color,false,2);
    bool longSide=size.z>size.x;
    vec3 along=longSide?Z:X,across=longSide?X:Z;
    for(float s:signs){
        vec3 center=p+across*(s*dot(size,across)*.5f);
        vec3 delta=along*(dot(size,along)*.5f-r);
        line(center-delta,center+delta,.005f,Linen,color*.794f,5);
    }
}
void Yard::monitor(vec3 c,float w,float h,float tilt,int mat,vec3 accent){
    mat3 rot=mat3(rotate(mat4(1),tilt,X));
    vec3 n=rot*(-Z),e=rot*up;
    soft(c,{w+.046f,h+.051f,.061f},.023f,Rubber,ink,false,1,rot);
    plate(c+n*.039f,-X*w,e*h,mat,accent,n);
    for(int i=0;i<3;i++){
        vec3 q=c-X*(w*.43f-.023f*i)-e*(h*.5f+.011f)+n*.031f;
        line(q,q+n*.006f,.0042f,i==0?Marker:Chrome,i==0?jade*1.61f:chrome,6,true);
    }
}
void Yard::seats(vec3 p,float k,vec3 leather,vec3 trim,bool flight){
    auto at=[&](vec3 q){return p+q*k;};
    auto pad=[&](vec3 d,vec3 extent,float corner,int tile,vec3 tone,float angle=0.f){
        soft(at(d),extent*k,corner*k,tile,tone,false,1,mat3(rotate(mat4(1),angle,X)));
    };
    barrier(at({0,.669f,0}),vec3(.71f,1.338f,.679f)*k);
    line(at({0,.11f,0}),at({0,.459f,0}),.086f*k,Chrome,steel,13,true);
    line(p,at({0,.054f,0}),.281f*k,Satin,storm,16,true);
    ring(at({0,.067f,0}),up,.19f*k,.014f*k,Chrome,chrome);
    pad({0,.409f,0},{.664f,.121f,.633f},.053f,Satin,trim);
    pad({0,.521f,.075f},{.59f,.153f,.515f},.072f,Leather,leather);
    pad({0,.91f,-.309f},{.673f,.931f,.164f},.075f,Gel,trim,-.16f);
    pad({0,.918f,-.206f},{.542f,.741f,.15f},.072f,Leather,leather,-.16f);
    pad({0,1.341f,-.329f},{.377f,.237f,.208f},.083f,Leather,leather,-.18f);
    for(float s:signs){
        pad({s*.28f,.934f,-.17f},{.116f,.74f,.288f},.052f,Leather,leather*.81f,-.18f);
        pad({s*.368f,.636f,-.03f},{.067f,.291f,.142f},.029f,Satin,trim);
        pad({s*.376f,.788f,.065f},{.118f,.081f,.41f},.033f,Leather,storm);
        if(flight){
            strip(at({s*.194f,1.32f,-.2f}),at({s*.112f,.602f,-.026f}),.017f*k,.063f*k,Carbon,ink);
            pad({s*.16f,.976f,-.103f},{.073f,.067f,.018f},.006f,Chrome,chrome);
            pad({s*.348f,.547f,.17f},{.071f,.083f,.068f},.02f,Marker,{.86f,.053f,.04f});
        }
    }
    for(int i=0;i<4;++i)pad({0,.73f+i*.141f,-.102f-i*.024f},{.393f,.021f,.013f},.005f,Leather,leather*.55f);
}
void Yard::fixture(vec3 p,float w,float d,bool cool){
    box(p,{w+.042f,.039f,d+.045f},Titanium,steel);
    box(p-up*.023f,{w,.013f,d},cool?Cool:Warm,cool?lamp:amber);
}
void Yard::berth(vec3 p,float w,float l,vec3 tone,vec3 cover,bool across){
    vec3 right=across?Z:X,head=across?X:Z;
    auto size=[&](float u,float y,float v){return right*u+up*y+head*v;};
    box(p+up*.216f,size(w-.07f,.432f,l-.04f),Oak,tone,true);
    soft(p+up*.459f,size(w+.048f,.076f,l+.051f),.033f,Oak,tone);
    cushion(p+up*.592f,size(w,.213f,l),porcelain,.084f);
    cushion(p+up*.716f-head*(l*.12f),size(w+.02f,.092f,l*.694f),cover,.044f);
    cushion(p+up*.784f-head*(l*.28f),size(w+.026f,.053f,l*.214f),jade,.026f);
    soft(p+up*.686f+head*(l*.5f),size(w+.115f,1.362f,.117f),.05f,Leather,tone,true);
    int n=w>1.26f?2:1;
    for(int j=0;j<n;j++)cushion(p+head*(l*.348f)+right*(w*((j+.5f)/n-.5f))+up*.772f,
        size(w*.88f/n,.157f,.423f),cream);
    ship.bunks.push_back(origin+p+up*.793f);
}
void Yard::plant(vec3 p,float s){
    out->rod(origin+p,origin+p+up*(s*.274f),.105f*s,.162f*s,Gel,cream,16,true);
    ring(p+up*(s*.274f),up,.154f*s,.011f*s,Copper,bronze,16);
    for(int i=0;i<13;i++){
        float a=i*2.4f,t=i/13.f;
        vec3 root=p+up*(s*.256f),q=root+ray(a,.299f+.32f*t,.154f)*s;
        vec3 end=q+ray(a,-.19f+.29f*t,.178f-.111f*t)*s;
        vec3 w=ray(a+pi*.5f,0,.044f)*s;
        vec3 color=vec3(.137f,.322f,.104f)*(.894f+.43f*t);
        face(root,q-w,q+w,root,Satin,color,up);
        face(q-w,end,end,q+w,Satin,color*1.24f,up);
    }
}
} // namespace isle::yard
