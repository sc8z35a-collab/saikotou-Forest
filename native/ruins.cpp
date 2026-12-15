#include "world.hpp"

namespace isle {
namespace {
constexpr int stairsPerTurn=26,stairs=78,towerSides=42;
constexpr float rise=13.65f/stairs,walkway=stairs*rise,wallR=2.93f,innerR=2.372f;
constexpr vec3 X(1,0,0),Z(0,0,1),chalk(.874f,.855f,.823f),mineral(.838f,.831f,.771f);
constexpr float signs[]={-1.f,1.f};
vec3 radial(float angle,float radius,float y){
    return forward(angle)*radius+up*y;
}
float polar(vec2 p){
    float a=atan(p.x,-p.y);
    return a<0?a+tau:a;
}
int treadAt(vec2 p){
    return min(int(polar(p)*stairsPerTurn/tau),stairsPerTurn-1);
}
// Both structures share the same metrical block sizes and surface scales.
// Model vertices are world coordinates. Collision follows openings and voids.
struct Mason {
    Building& site;
    Batch& b;
    Batch& green;
    vec3 o;
    Random r;
    Mason(Building& h,uint32_t seed):site(h),b(h.geo.solid),green(h.geo.leaf),
        o(lift(h.site.center,h.base)),r(seed){}
    void stone(vec3 p,vec3 size,int tile,vec3 tint=mineral,float scale=2.67f,bool solid=false,float yaw=0){
        b.box(o+p,size,tile,tint,scale,yaw,{r(),r()});
        if(solid)site.wall(o+p,size);
    }
    void floor(vec3 p,vec2 dims,float deep,int tile){
        stone(p-.5f*deep*up,{dims.x,deep,dims.y},tile,mineral,2.07f);
        site.floor(plane(o+p),dims,o.y+p.y);
    }
    void shrub(vec3 p,float h,int count=8){
        for(int j=0;j<count;j++){
            float a=j*2.3994f;
            vec3 start=p+o+r.jitter(h*.089f),bend=start+ray(a,r(.21f,.61f)*h,r(.19f,.38f)*h);
            vec3 tip=bend+ray(a,-r(.103f,.382f)*h,r(.21f,.47f)*h);
            vec3 side=ray(a+.5f*pi,0,h*r(.26f,.45f));
            int tile=r.index(2)+9;
            vec3 color=vec3(.847f,.942f,.64f)*r(.73f,1.22f);
            green.card(start,bend,side,safe(ray(a,.8f,.48f)),tile,color,.18f,{0,.5f});
            green.card(bend,tip,side,up,tile,color,.31f,{.5f,1},.18f);
        }
    }
    void ivy(vec3 p,float length,vec3 across,int strands=4){
        for(int i=0;i<strands;++i){
            float u=(i+.5f)/strands-.5f;
            float drop=length*r(.46f,1.102f)*(1-.56f*abs(u));
            float phase=r(0,tau);
            vec3 stem=o+p+across*(1.18f*u);
            int n=1+int(drop*2.26f);
            for(int j=0;j<n;j++){
                vec3 q=stem-up*(drop/n)+across*(.116f*cos(phase+.94f*j));
                b.rod(stem,q,.018f,.014f,DriftBark,vec3(.412f,.513f,.346f),4);
                if(r()<.92f){
                    vec3 tone=vec3(.728f,.844f,.503f)*r(.68f,1.13f);
                    green.card(stem+up*.24f,q-up*.204f,across*r(.376f,.953f)+r.jitter(.131f),
                        safe(up+cross(across,up)*.85f),15,tone,.145f);
                }
                stem=q;
            }
        }
    }
    void rubble(vec3 p,int count,float size){
        for(int j=0;j<count;j++){
            float t=r(0,tau),d=sqrt(r());
            vec3 q=p+ray(t,0,d*size);
            float w=r(.09f,.483f)*(1.06f-.64f*d);
            vec3 dims(w*r(.8f,1.75f),w*r(.42f,.907f),w);
            vec3 x=ray(r(0,tau),r(-.29f,.31f),1);
            vec3 z=safe(cross(x,up)),y=safe(cross(z,x));
            b.boxAxes(o+q+y*dims.y*.271f,x*dims.x,y*dims.y,z*dims.z,
                j%3==0?Lichen:j%3==1?Pitted:SaltStone,mineral*r(.771f,1.166f),1.47f,{r(),r()});
        }
    }
    // Curved wall with concentric reveals at every open segment. UVs are in
    // arc length so the weathering continues around each surviving course.
    void arc(float a,float f,float inner,float outer,float y,float h,int tile,vec3 c,float span=3.48f){
        auto p=[&](float t,float rad,float ht){return o+radial(t,rad,ht);};
        vec3 lb=p(a,outer,y),rb=p(f,outer,y),lt=p(a,outer,y+h),rt=p(f,outer,y+h);
        vec3 ib=p(a,inner,y),jb=p(f,inner,y),it=p(a,inner,y+h),jt=p(f,inner,y+h);
        float w=(f-a)*outer/span;
        vec2 uv(a*outer/span,-(y+h)/span);
        b.quad(lb,rb,rt,lt,tile,c,{w,h/span},uv,forward((a+f)*.5f));
        b.quad(ib,jb,jt,it,tile,c*.748f,{w,h/span},uv,-forward((a+f)*.5f));
        b.quad(it,jt,rt,lt,tile,c,{w,(outer-inner)/span},uv,up);
        b.quad(ib,jb,rb,lb,tile,c*.68f,{w,(outer-inner)/span},uv,-up);
        vec2 runs((outer-inner)/span,h/span);
        b.quad(ib,lb,lt,it,tile,c*.866f,runs,uv,-lateral(a));
        b.quad(jb,rb,rt,jt,tile,c*.866f,runs,uv,lateral(f));
    }
    void turret(){
        constexpr float da=tau/towerSides;
        for(int i=0;i<towerSides;i++){
            int station=min(i,towerSides-1-i);
            float a=i*da,f=a+da;
            auto section=[&](float rad,float inner,float y,float h,int tile,vec3 c){
                arc(a,f,inner,rad,y,h,tile,c);
            };
            bool entry=station<2;
            section(3.124f,innerR,-.872f,.86f,DampStone,mineral);
            if(!entry){
                section(wallR+.126f,innerR,-.012f,.774f,DampStone,mineral);
                section(wallR,innerR,.762f,2.141f,i%8==0?Crazing:Whitewash,chalk);
            }
            section(wallR,innerR,2.903f,.842f,Whitewash,chalk);
            for(int level=0;level<2;level++){
                float base=3.745f+4.06f*level;
                bool window=(i+1)%10<2;
                section(wallR,innerR,base,.684f,Whitewash,chalk);
                if(!window)section(wallR,innerR,base+.684f,1.889f,(i%11==2)?Crazing:Whitewash,chalk);
                else{
                    section(wallR+.093f,innerR-.06f,base+.684f,.163f,SaltStone,mineral);
                    section(wallR+.072f,innerR,base+2.396f,.177f,Pitted,chalk);
                }
                section(wallR,innerR,base+2.573f,1.487f,Whitewash,chalk);
            }
            section(wallR,innerR,11.865f,.74f,Crazing,chalk);
            section(3.081f,innerR,12.605f,.284f,DampStone,mineral);
            section(3.232f,innerR,12.889f,.476f,Cornice,chalk);
            section(3.48f,innerR,13.365f,.285f,Pitted,mineral);
            section(3.444f,3.023f,walkway,.328f,DampStone,mineral);
            bool high=(i<6||i>10)&&(i<20||i>23);
            if(high){
                vec3 base=o+radial(a,3.269f,walkway+.29f);
                vec3 q=o+radial(f,3.269f,walkway+1.076f);
                b.rod(base,base+up*.792f,.031f,.023f,Rust,vec3(.537f),7);
                b.rod(base+up*.789f,q,.024f,.024f,Rust,vec3(.62f),7);
                b.rod(base+up*.381f,q-up*.409f,.012f,.012f,Rust,vec3(.66f),5);
            }
            if(i%3==1){
                auto p=o+radial(a,2.912f,12.076f);
                b.beam(p,p+forward(a)*.359f+up*.839f,.283f,.265f,Pitted,mineral,1.54f);
            }
        }
        // Architrave around the doorway.
        for(float s:signs){
            vec3 post(s*.984f,1.36f,-2.748f);
            stone(post,{.324f,2.72f,.439f},Pitted,chalk,1.51f);
            stone(post+up*1.284f,{.48f,.327f,.55f},SaltStone,mineral);
        }
        stone({0,2.916f,-2.864f},{2.476f,.374f,.51f},Pitted,chalk,2.45f);
        stone({0,3.14f,-2.864f},{2.654f,.129f,.673f},DampStone,chalk);
        ivy({-.967f,3.15f,-3.179f},2.51f,X,3);
        b.rod(o-up*.19f,o+up*walkway,.764f,.574f,DampStone,mineral,23,true,2.53f);
        // Each surviving stair is also a tread in the movement solver.
        for(int i=0;i<stairs;++i){
            float a=tau*i/stairsPerTurn,f=tau*(i+1)/stairsPerTurn;
            float y=(i+1)*rise;
            arc(a,f,.671f,innerR+.024f,y-.183f,.183f,Flagging,mineral*r(.95f,1.036f),1.581f);
            vec3 p=o+radial(a,.936f,y);
            if((i&1)==0)b.rod(p,p+up*.844f,.024f,.019f,Rust,vec3(.618f),6);
            b.rod(p+up*.844f,o+radial(f,.936f,y+.844f+rise),.032f,.032f,Rust,vec3(.693f),7);
        }
        for(int i=0;i<stairsPerTurn-12;++i){
            arc(i*tau/stairsPerTurn,(i+1)*tau/stairsPerTurn,.587f,innerR,walkway-.175f,.175f,
                Flagging,mineral,2.29f);
        }
        for(float a:{.872f,2.816f,4.771f,5.48f}){
            ivy(radial(a,3.115f,12.772f),r(2.5f,7.7f),lateral(a),4);
            shrub(radial(a,3.339f,walkway+.236f),.61f);
        }
        for(int i=0;i<12;i++){
            float a=r(.539f,5.766f);
            vec3 p=radial(a,wallR+.171f,.079f);
            shrub(p,r(.549f,1.464f));
            if(i%2)ivy(radial(a,wallR+.06f,r(2.76f,6.31f)),3.933f,lateral(a),3);
        }
    }
    // A bay is made from two piers, a window sill and a separate lintel.
    // Missing upper courses leave an irregular roof line.
    void bay(vec3 p,bool across,float span,int id,bool doorway=false){
        vec3 along=across?X:Z,normal=across?Z:X;
        float gap=doorway?1.896f:1.264f;
        float shoulder=(span-gap)*.5f;
        float sill=doorway?0.f:.977f,head=doorway?2.678f:3.14f;
        float top=4.62f+r(-.17f,.125f);
        auto fill=[&](float u,float w,float y,float h,float depth,int tile,bool solid,vec3 color){
            vec3 size=along*w+up*h+normal*depth;
            stone(p+along*u+up*(y+.5f*h),size,tile,color,tile==Whitewash?3.96f:2.73f,solid);
        };
        int mat=id%6==0?Crazing:id%7==0?Climbers:Whitewash;
        bool collapsed=id==4||id==12||id==31;
        for(float s:signs){
            float w=shoulder;
            float center=s*(gap+w)*.5f;
            fill(center,w,-.216f,.706f,.69f,DampStone,true,mineral);
            float h=collapsed?r(1.f,3.84f):top-.49f;
            fill(center,w,.49f,h,.583f,mat,true,chalk);
            if(!collapsed)fill(center,w,top,.148f,.616f,Lichen,false,mineral);
            fill(s*(.5f*gap+.031f),.13f,sill,collapsed?.733f:head-sill,.676f,
                Pitted,false,chalk*.901f);
            if(collapsed){
                for(int j=0;j<4;j++)fill(center+s*(j-1.5f)*w*.237f,.235f*w,h+.486f,
                        r(.083f,.512f),.577f,j==1?SaltStone:Lichen,false,mineral);
            }
        }
        if(sill>0){
            fill(0,gap,-.223f,sill+.223f,.576f,id%3?Crazing:Climbers,true,chalk);
            fill(0,gap+.225f,sill-.117f,.163f,.876f,DampStone,false,chalk);
        }
        if(!collapsed){
            fill(0,gap,head,top-head,.581f,Whitewash,true,chalk);
            fill(0,gap+.36f,head,.24f,.726f,SaltStone,false,mineral);
            fill(0,gap,top,.151f,.632f,Lichen,false,mineral);
            if(doorway)fill(0,gap+.64f,head+.258f,.123f,.831f,Pitted,false,chalk);
            if(id%3==0){
                float sign=id%2?1.f:-1.f;
                vec3 at=p+up*(top+.157f)+normal*(.381f*sign)+along*r(-.76f,.765f);
                ivy(at,r(2.727f,4.691f),along,5);
                shrub(at,.942f);
            }
            for(int j=0;j<4;j++)
                stone(p+along*((j-1.5f)*span*.25f)+up*(top+.156f+r(0,.058f)),
                    along*(span*.249f)+up*r(.109f,.247f)+normal*.617f,Lichen,mineral,2.26f);
        }
    }
    void gable(float x,float z,float span,float y){
        float w=span*.5f;
        float slope=.584f;
        vec3 top(x,y+slope*w,z);
        for(float s:signs){
            vec3 low(x,y,z+s*w);
            b.beam(o+low,o+top,.354f,.689f,DampStone,mineral,2.069f);
            b.beam(o+low+up*.208f,o+top+up*.208f,.124f,.788f,Lichen,vec3(.78f,.852f,.592f));
            vec3 e=low+X*.287f,d=top+X*.287f;
            for(float face:signs){
                vec3 off=face<0?-X*.574f:vec3(0);
                vec3 a=o+e+off,c=o+d+off;
                b.quad(a,c-up*(w*slope),c,c,Whitewash,chalk,{w/3.64f,w*slope/3.64f},vec2(.19f),X*face);
            }
        }
        if(x<0)ivy(top+vec3(-.438f,.213f,.452f),5.43f,Z,6);
        else ivy(top+vec3(.436f,.202f,-.716f),4.618f,Z,5);
    }
    // Thin pockets of soil in the wall caps. Card pairs point both up
    // and down so the same shoots read in an elevated view and beneath
    // the lintels. Keep the centre of the gallery doorways open.
    void encroachment(){
        for(float s:signs){
            for(int j=0;j<17;j++){
                float x=s*(5.057f+j*.697f),z=j%4==0?6.539f:-4.115f;
                if(s>0&&z<0&&abs(x-10.64f)<1.66f)continue;
                vec3 crown(x,4.746f,z);
                float h=.586f+.643f*abs(sin(x*1.047f));
                shrub(crown,h,5);
                if(j%3==0||j==11)
                    ivy(crown+Z*(z<0?-.342f:.342f),r(1.31f,3.89f),X,j%2?3:5);
            }
            for(int j=0;j<14;j++){
                float k=(j+.5f)/14;
                vec3 p(s*16.617f,4.889f+6.432f*min(k,1-k),-4.329f+k*11.05f);
                if(j%4!=0)shrub(p,r(.479f,1.023f),6);
                if(j==4||j==6||j==12)
                    ivy(p+X*(.413f*s),r(2.828f,6.053f),Z,4);
            }
            for(int i=0;i<15;i++){
                float h=.69f+.72f*abs(sin(i*.718f));
                float x=s*(4.889f+.835f*i);
                vec3 p(x,-.05f,r(-9.766f,-6.212f));
                if(abs(abs(x)-10.64f)>1.611f)shrub(p,h,6);
                shrub({s*r(13.89f,17.09f),0,r(7.143f,9.336f)},h,5);
            }
            for(int i=0;i<11;i++){
                float f=(i+.5f)/11;
                vec3 p(s*(2.72f+r(-.276f,.387f)),.038f-2.827f*f,-10.624f-6.95f*f);
                shrub(p,r(.637f,1.341f),7);
            }
        }
        // Climbers on the exposed stone below the iron walkway.
        for(float a:{.422f,1.122f,2.963f,4.492f,5.39f,5.848f}){
            vec3 lip=radial(a,3.057f,13.03f);
            shrub(lip,.859f,6);
            ivy(lip,r(2.668f,6.113f),lateral(a),3);
        }
    }
    void keep(){
        floor({0,-.048f,0},{36.5f,21.5f},.46f,Flagging);
        // Sea wall and an inland flight up from the old carriage approach.
        for(float s:signs){
            stone({s*10.286f,-1.438f,-10.873f},{16.212f,2.88f,.882f},DampStone,mineral,3.27f,true);
            stone({s*10.283f,.056f,-10.866f},{16.22f,.196f,1.057f},Lichen,mineral);
            for(int j=0;j<7;++j){
                vec3 p(s*(3.1f+j*2.216f),.12f,-11.391f);
                if(j%2==0)ivy(p,r(1.786f,2.867f),X,3);
                shrub(p,r(.56f,1.28f));
            }
        }
        constexpr int steps=15;
        constexpr float depth=6.83f/steps;
        for(int j=0;j<steps;j++){
            float z=-17.338f+depth*(j+.5f),y=-2.714f+(2.685f/steps)*(j+1);
            stone({0,y-.18f,z},{4.48f,.36f,depth},Flagging,mineral*r(.82f,1.103f),1.641f);
            for(float s:signs){
                float h=r(.364f,.77f);
                stone({s*2.342f,y+h*.5f-.26f,z},{.524f,h+.53f,depth},j%4?DampStone:Lichen,mineral);
            }
        }
        site.stair(plane(o)+vec2(0,-13.923f),{4.48f,6.83f},o.y-2.647f,o.y-.019f);
        for(float s:signs){
            // Pavement of the two roofless galleries. All rooms are reachable.
            floor({s*10.83f,.068f,1.264f},{11.82f,11.327f},.282f,Flagging);
            int k=s<0?0:10;
            for(int j=0;j<3;++j){
                float x=s*(6.694f+3.948f*j);
                bay({x,0,-4.124f},true,3.948f,k+j+1,j==1);
                bay({x,0,6.516f},true,3.948f,k+5+j,j==0&&s>0);
                bay({s*16.617f,0,-2.353f+3.546f*j},false,3.546f,k+27+j);
                bay({s*4.722f,0,-2.353f+3.546f*j},false,3.546f,k+30+j,j==1);
            }
            gable(s*16.617f,1.196f,11.05f,4.754f);
            if(s<0)gable(s*4.722f,1.196f,10.96f,4.712f);
            // In the collapsed roof only a few damaged rafters remain.
            for(int i=0;i<4;i++){
                vec3 foot(s*(6.14f+i*2.7f),4.609f,6.492f);
                vec3 end=foot+vec3(r(-.19f,.19f),r(.67f,1.974f),r(-3.434f,-.767f));
                b.beam(o+foot,o+end,.211f,.196f,OldWood,vec3(.632f,.582f,.486f),1.49f);
                b.rod(o+end,o+end+vec3(.036f,.104f,-.304f),.057f,.019f,OldWood,vec3(.745f),5);
            }
            for(int j=0;j<7;j++){
                vec3 q(s*r(5.44f,15.77f),.102f,r(.09f,5.94f));
                rubble(q,13,.885f);
                if(j<3)shrub(q,r(.543f,1.375f));
            }
            for(int j=0;j<23;j++){
                vec3 q(s*r(4.7f,17.4f),.031f,r(-5.99f,-4.49f));
                if(abs(abs(q.x)-10.642f)<1.627f)continue;
                shrub(q,r(.42f,1.503f));
                if(j%3==0)rubble(q,8,.793f);
            }
            for(int j=0;j<4;j++){
                vec3 p(s*(3.876f+j*3.591f),.064f,9.51f);
                stone(p+up*.276f,{2.81f,.552f,.59f},j==1?Climbers:Lichen,mineral,2.48f,true);
                shrub(p+Z*.37f,r(.85f,1.59f));
            }
        }
        // The approach is free of rubble. Old wall stubs flank the tower.
        floor({0,-.012f,0},{8.f,8.f},.289f,DampStone);
        turret();
        for(float s:signs){
            stone({s*3.467f,1.974f,2.533f},{2.196f,4.292f,.65f},Crazing,chalk,3.79f,true);
            stone({s*3.467f,4.18f,2.53f},{2.228f,.205f,.873f},Lichen,mineral);
            ivy({s*3.735f,4.224f,2.161f},2.947f,X);
        }
        encroachment();
    }
    void viaductArch(float center,float top,bool upper,int row){
        float radius=upper?3.368f:3.487f;
        float crown=top-1.516f,spring=crown-radius;
        float width=upper?2.156f:2.397f;
        int count=19;
        float phase=r();
        // Wedge-shaped stones on the two faces, a true curved soffit and a
        // solid spandrel which reaches the walkway above the arch.
        for(int i=0;i<count;++i){
            float a0=pi*i/count,a1=pi*(i+1)/count;
            float outer=radius+.464f+(i==count/2?.205f:r(-.033f,.073f));
            auto point=[&](float u,float rad,float x){
                return o+vec3(x,spring+sin(u)*rad,center+cos(u)*rad);
            };
            float thick=width+r(.066f,.146f);
            int tile=i%4==0?Pitted:Keystone;
            vec3 c=mineral*r(.806f,1.142f);
            for(float s:signs){
                vec3 a=point(a0,radius,s*thick),d=point(a0,outer,s*thick);
                vec3 k=point(a1,radius,s*thick),l=point(a1,outer,s*thick);
                b.quad(a,k,l,d,tile,c,{.319f,.231f},{r(),r()},s*X);
                vec3 u=point(a0,radius,s*width),v=point(a1,radius,s*width);
                vec3 h=o+vec3(s*width,top-.204f,0);
                vec3 ru(u.x,h.y,u.z),rv(v.x,h.y,v.z);
                float scale=3.22f;
                auto facet=[&](vec3 p){
                    return b.put(p,s*X,{p.z/scale+phase,-p.y/scale},row%3?Keystone:Lichen,c*.968f);
                };
                uint32_t j=facet(u);facet(v);facet(rv);facet(ru);b.face(j,j+1,j+2,j+3);
            }
            b.quad(point(a0,radius,-thick),point(a1,radius,-thick),point(a1,radius,thick),point(a0,radius,thick),
                i%3?Runoff:DampStone,c*.863f,{.283f,2.02f},{i*.296f,phase},vec3(0,-sin(a0),-cos(a0)));
            for(float angle:{a0,a1})
                b.quad(point(angle,radius,-thick),point(angle,radius,thick),point(angle,outer,thick),point(angle,outer,-thick),
                    Pitted,c*.731f,{1.8f,.248f});
            b.quad(point(a0,outer,-thick),point(a1,outer,-thick),point(a1,outer,thick),point(a0,outer,thick),
                Pitted,c*.846f,{.3f,1.91f});
            float ofs=radius*.5f*(cos(a0)+cos(a1));
            float y=spring+min(sin(a0),sin(a1))*radius;
            site.wall(o+vec3(0,(y+top)*.5f,center+ofs),{width*2,top-y-.06f,radius*abs(cos(a0)-cos(a1))});
        }
        for(float s:signs){
            vec3 p(0,top-.693f,center+s*(4.5f-(4.5f-radius)*.5f));
            float h=top-.215f-spring;
            p.y=top-.215f-h*.5f;
            stone(p,{width*2.f,h,4.5f-radius},row%3?Keystone:Lichen,mineral,3.19f,true);
        }
        for(float s:signs){
            vec3 base(s*(width+.064f),top-.387f,center);
            stone(base,{.22f,.323f,8.993f},Lichen,mineral,2.34f);
            if(r()<.72f)ivy(base+Z*r(-3.f,3.f)+X*(.167f*s)+up*.316f,r(2.131f,6.718f),Z,4);
        }
        floor({0,top,center},{width*2+.304f,9.013f},.23f,Flagging);
    }
    void leg(float z,float top,bool upper,bool broken,int j){
        float width=upper?4.316f:4.814f,height=upper?6.48f:9.177f;
        float y=top-4.864f;
        int tile=(j%3==1?Runoff:j%3==2?Lichen:Keystone);
        float depth=upper?2.268f:2.047f;
        if(broken)height*=.588f;
        vec3 base(0,top-(upper?11.31f:14.06f),z);
        stone(base+up*(height*.5f),{width,height,depth},tile,mineral,3.225f,true);
        stone(base+up*(upper?.216f:1.164f),{width+.502f,upper?.497f:2.712f,depth+.668f},DampStone,mineral,2.788f,true);
        for(float s:signs){
            vec3 root=base+X*s*(width*.5f+.051f);
            stone(root+up*(height*.49f),{.23f,height*.977f,depth*.636f},RootWall,
                  mineral*r(.724f,1.14f),2.586f);
            for(int j=0;j<4;++j){
                stone(root+up*(.754f+j*height*.23f),{.291f,.111f,depth*.704f},Lichen,mineral);
            }
        }
        if(broken){
            rubble(base+up*height,24,1.045f);
            shrub(base+up*height,2.3f,15);return;
        }
        stone({0,y,z},{width+.43f,.366f,depth+.693f},DampStone,mineral,3.07f);
        stone({0,y+.231f,z},{width+.638f,.203f,depth+.889f},Cornice,chalk,2.685f);
        for(float s:signs)if(r()<.633f){
            vec3 a(width*.5f*s+.317f*s,y+.349f,z);
            shrub(a,r(.72f,1.664f));
            ivy(a,r(3.6f,6.771f),Z,3);
        }
    }
    void rail(float s,float z,float y,int j){
        float width=r(.612f,1.47f),height=r(.175f,.587f);
        vec3 p(s*2.126f,y,z);
        if(j%7!=0){
            stone(p+.5f*height*up,{.453f,height,width},j%3?DampStone:Lichen,
                  mineral*r(.841f,1.083f),2.386f,true);
            if(j%4==2)stone(p+height*up,{.537f,.179f,width+.077f},SaltStone,mineral);
        }
        if(j%5==1)shrub(p+up*height,r(.44f,.997f));
    }
    void bridge(){
        constexpr float lower=-11.314f;
        for(float sign:signs){
            int stop=sign>0?2:1;
            for(int j=0;j<5;++j){
                float z=sign*(9.f+9*j);
                leg(z,lower,false,false,j);
                if(j>=stop)leg(z,0,true,false,j+4);
                else if(j==stop-1&&sign>0)leg(z,0,true,true,j);
                if(j==4)continue;
                viaductArch(z+sign*4.5f,lower,false,j);
                if(j<stop)continue;
                viaductArch(z+sign*4.5f,0,true,j+3);
            }
            // Fractured deck ends expose individual blocks rather than a flat cut.
            for(int level=0;level<2;level++){
                float y=level?0:lower;
                float end=level?9.f*(stop+1):9.f;
                float width=level?4.64f:5.094f;
                {
                    float z=end*sign+sign*.57f;
                    stone({0,y-2.478f,z},{width-.242f,4.54f,1.174f},
                          level?Keystone:DampStone,mineral,2.927f,true);
                    stone({0,y-2.742f,(45.54f)*sign},{width-.302f,5.056f,1.105f},Pitted,mineral,2.05f,true);
                }
                floor({0,y,45.77f*sign},{width,1.551f},.299f,Flagging);
                for(int i=0;i<7;++i){
                    float x=width*((i+.5f)/7.f-.5f),reach=r(.51f,1.59f);
                    float z=sign*(end-.5f*reach);
                    floor({x,y,z},{width/7.f,reach},.572f,DampStone);
                    for(int k=1;k<=5;++k){
                        float depth=r(.637f,1.545f)*(1-.073f*k);
                        stone({x,y-.571f-(k-.5f)*.813f,sign*(end-depth*.5f)},
                                {width/7.f-.019f,.823f,depth},k%2?Lichen:Pitted,mineral*r(.791f,1.11f),2.428f,true);
                    }
                    if(r()<.499f)shrub({x,y,z},r(.561f,1.416f));
                    if(i%3==0)ivy({x,y,z-sign*.57f*reach},r(2.49f,6.38f),X,3);
                }
                rubble({.899f,y,sign*(end+1.563f)},26,1.4f);
            }
            for(float side:signs)
                for(int j=0;j<=21;j++){
                    float z=45.642f-j*1.284f;
                    if(z<9.f*(stop+1))continue;
                    rail(side,sign*z,0,j);
                    if(j%3==1)rubble({1.31f*side,0,z*sign},6,.49f);
                }
            // Broken stone steps at the approach.
            for(int j=0;j<3;j++)
                floor({0,-.014f-j*.013f,(46.935f+.706f*j)*sign},{4.84f,.735f},.291f,Lichen);
        }
        // Loose vines link only the surviving lower masonry. They are not a
        // walkable bridge across the missing section.
        for(int strand=0;strand<5;strand++){
            vec3 a(-2.f+strand*.917f,lower+.09f,-10.51f),c(-2.44f+strand*.964f,lower+.274f,10.48f);
            float depth=r(2.2f,6.73f);
            vec3 prev=a;
            for(int j=1;j<=29;j++){
                float u=j/29.f;
                vec3 p=mix(a,c,u)-up*(depth*4*u*(1-u))+X*(.16f*sin(tau*u*1.91f));
                b.rod(o+prev,o+p,.047f,.041f,DriftBark,vec3(.614f,.63f,.535f),6);
                if(r()<.14f)ivy(p,r(.72f,2.09f),Z,1);
                prev=p;
            }
        }
    }
};
} // namespace

float towerTread(vec2 p,float before,float step){
    float d=length(p),best=-100.f;
    if(d>3.465f)return best;
    int k=treadAt(p);
    if(d<innerR+.039f&&d>.67f){
        for(int i=k;i<stairs;i+=stairsPerTurn){
            float h=keepFloor+(i+1)*rise;
            if(h<=before+step)best=h;
        }
    }
    if((d>=innerR||k<stairsPerTurn-12)&&keepFloor+walkway<=before+step)best=keepFloor+walkway;
    return best;
}
bool towerBarrier(vec2 p,float y,float h,float r,bool cam){
    float d=length(p);y-=keepFloor;
    if(d>3.58f+r||y+h<-.869f||y>walkway+1.08f)return false;
    if(d<.883f+r&&y<walkway+.131f)return true;
    if(y>walkway-.094f)return d>3.07f-r&&d<3.452f+r&&y<walkway+.821f;
    if(d>innerR-r&&d<wallR+.102f+r){
        bool door=p.y<0&&abs(p.x)<.838f-r&&y+h<2.65f;
        if(!door)return true;
    }
    if(d<innerR&&cam){
        int k=treadAt(p);
        for(int i=k;i<stairs;i+=stairsPerTurn){
            float level=(i+1)*rise;
            if(y<level&&y+h>level-.19f)return true;
        }
    }
    return false;
}
void Island::buildRuins(){
    auto& tower=ruins[0];auto& arches=ruins[1];
    tower.site={headland,false,0};tower.base=keepFloor;tower.extent=vec2(24);
    arches.site={ravine,false,0};arches.base=bridgeTop;arches.extent={8,55};
    Mason(tower,5118213).keep();
    Mason(arches,89174).bridge();
}
} // namespace isle
