#include "world.hpp"

namespace isle {
namespace {
// All architectural dimensions are in metres relative to the centre of the
// inhabited floor. Floor planes, room volumes and walls share these dimensions.
struct Builder {
    Island& map;
    Building& house;
    Batch& b;
    Batch& green;
    vec3 zero;
    Random random;
    int variant;
    vec3 old{.77,.82,.73};
    vec3 chalk{.89,.83,.70};
    explicit Builder(Island& m,Building& h):map(m),house(h),b(h.geo.solid),green(h.geo.leaf),
        zero(lift(h.site.center,h.base+(h.site.villa?.30f:1.38f))),
        random(27004+h.site.variant*127),variant(h.site.variant){}
    // The sheets contain several boards. Pick ONE strip and orient its grain
    // along the longest axis of the actual piece, including sloping rafters.
    void timber(vec3 center,vec3 x,vec3 y,vec3 z,int material,vec3 color){
        if(length(y)>length(x)&&length(y)>length(z))std::swap(y,x);
        if(length(z)>length(x))std::swap(z,x);
        if(dot(cross(x,y),z)<0)z=-z;
        float len=length(x),h=length(y),w=length(z);
        vec3 axis=x/len,ay=y/h,az=z/w;
        Random wood(mixbits(uint32_t(int(round(300*center.x))))^
                    mixbits(uint32_t(int(round(2000+500*center.y))))^
                    mixbits(uint32_t(int(round(300*center.z)))));
        bool indoor=material==Sawn||material==Floor;
        int grain=indoor?Sawn:Cedar;
        int strips=indoor?4:8;
        float row=(wood.index(strips)+.5f)/strips;
        float span=clamp(len*.28f,.16f,1.f);
        float offset=wood(.5f*span,1-.5f*span);
        float flip=wood.index(2)?1.f:-1.f;
        size_t start=b.vertices.size();
        b.boxAxes(zero+center,x,y,z,grain,color);
        for(size_t k=start;k<b.vertices.size();k++){
            Vertex& a=b.vertices[k];
            vec3 d=a.p-(zero+center);
            float u=dot(d,axis)/len;
            float across=dot(d,ay)/h;
            if(abs(dot(a.n,axis))>.9f)u=.08f*dot(d,az)/w;
            if(abs(dot(a.n,ay))>.9f)across=dot(d,az)/w;
            // Inset both edges for bilinear and trilinear filtering.
            a.uv.x=offset+u*span*flip*.982f;
            a.uv.y=row+across*(indoor?.80f:.69f)/strips;
        }
    }
    void box(vec3 pos,vec3 size,int s,vec3 c=vec3(1.f),float tile=1.8f,float a=0){
        vec2 phase(random(0,.33),random(0,.56));
        if(s==Beam||s==Pier||s==Cedar||s==Sawn||s==Faded||s==GreyTimber||s==Board||
           ((s==Floor||s==OldWood)&&min(max(size.x,size.y),max(size.y,size.z))<.32f)){
            timber(pos,lateral(a)*size.x,up*size.y,-forward(a)*size.z,s,c);
            return;
        }
        if(s==Herringbone||s==Pavers){
            // Continuous flooring through doorways and round the stair opening.
            phase=(plane(pos)-plane(size)*.5f)/tile;
        }
        b.box(zero+pos,size,s,c,tile,a,phase);
    }
    void beam(vec3 a,vec3 d,float w,float h,int s,vec3 c=vec3(1)){
        if(s==Beam||s==Pier||s==Faded||s==Floor){
            vec3 x=d-a,z=safe(cross(x,up)),y=safe(cross(z,x));
            timber((a+d)*.5f,x,y*w,z*h,s,c);
        }else b.beam(zero+a,zero+d,w,h,s,c);
    }
    void rod(vec3 a,vec3 d,float w,float r,int s,vec3 c=vec3(1),int n=6){
        b.rod(zero+a,zero+d,w,r,s,c,n,true);
    }
    void obstacle(vec3 center,vec3 size,bool camera=true){
        house.wall(zero+center,size,camera);
    }
    void room(vec3 center,vec3 size){
        house.roof.push_back({zero+center-size*.5f,zero+center+size*.5f});
    }
    void deck(vec3 p,vec2 size,float thickness,int s,vec3 tone,float tile){
        box(p-up*thickness*.5f,vec3(size.x,thickness,size.y),s,tone,tile);
        house.floor(plane(zero+p),size,zero.y+p.y);
    }
    void hanging(vec3 start,float len,vec3 along=vec3(1,0,0),int strands=3){
        for(int j=0;j<strands;j++){
            vec3 p=start+along*random(-.37,.37);
            float height=len*random(.41,1.07);
            float phase=random(0,tau);
            int seg=1+int(height*2.f);
            for(int i=0;i<seg;i++){
                float f=float(i)/seg;
                vec3 q=p+along*(.17f*cos(f*8.f+phase))-up*(height/seg);
                b.rod(zero+p,zero+q,.016f,.011f,Bark,vec3(.48f,.57f,.39f),4);
                if(random()>.18f)green.card(zero+p+up*.13f,zero+q-up*.23f,
                    along*random(.44,.96)+random.jitter(.07),safe(up+cross(along,up)),15,
                    vec3(.65f,.82f,.53f)*random(.82f,1.19f),.22f);
                p=q;
            }
        }
    }
    void foliage(vec3 p,float h){
        for(int i=0;i<9;i++){
            float a=i*2.4f;
            vec3 q=zero+p;
            vec3 m=q+ray(a,random(.27,.63)*h,.34f*h);
            vec3 end=m+ray(a,random(-.67,-.19)*h,.45f*h);
            vec3 axis=ray(a+pi*.5f,0,.33f*h);
            int mat=9+random.index(2);
            green.card(q,m,axis,safe(ray(a,.8f,.6f)),mat,old,.21f,{0,.5f});
            green.card(m,end,axis,up,mat,vec3(1.1f),.36f,{.5f,1},.21f);
        }
    }
    void crate(vec3 center,float s=1.f){
        vec3 p=center+up*s*.42f;
        box(p,{s,.84f*s,.77f*s},OldWood,old,1.1f);
        for(float side:{-.44f,.44f})box(p+vec3(side*s,0,0),{.094f,.86f*s,.81f*s},Beam,vec3(.62));
        for(float y:{-.357f,.357f})box(p+up*y*s,{1.03f*s,.081f,.849f*s},Beam,vec3(.83));
        beam(p+vec3(-.42,-.34,.405)*s,p+vec3(.42,.34,.405)*s,.081f,.04f,Faded,vec3(.58));
        obstacle(p,{s,.84f*s,.79f*s});
    }
    void cask(vec3 p,float h=1.03f){
        vec3 c=zero+p;
        float w=h*.35f;
        for(int i=0;i<6;i++){
            float a=i/6.f,d=(i+1)/6.f;
            float r=w*(.9f+.12f*sin(a*pi));
            b.rod(c+up*a*h,c+up*d*h,r,w*(.9f+.12f*sin(d*pi)),Floor,vec3(.83f),14,!i||i==5,1.6f);
            if(i==0||i==2||i==4||i==5){
                float t=i==5?.93f:a+.06f;
                float hoop=w*(.92f+.12f*sin(t*pi));
                b.rod(c+up*t*h,c+up*(t*h+.035f),hoop,hoop,Metal,vec3(.54f),14);
            }
        }
        obstacle(p+up*h*.5f,vec3(2*w,h,2*w));
    }
    void chair(vec3 p,float a){
        auto local=[&](float x,float y,float z){return p+yawed({x,y,z},a);};
        box(local(0,.46,0),{.51,.056,.5},Floor,old,1.35f,a);
        for(float x:{-.206f,.206f})for(float z:{-.21f,.21f}){
            float h=z<0?.99f:.46f;
            box(local(x,.5f*h,z),{.056,h,.054},Beam,old,1.2f,a);
        }
        for(float y:{.74f,.88f})box(local(0,y,-.21),{.44,.093,.038},Faded,old,1.2f,a);
        obstacle(p+up*.43f,vec3(.53,.86,.54),false);
    }
    void table(vec3 p){
        for(float x:{-1.04f,1.04f})for(float z:{-.48f,.48f}){
            box(p+vec3(x,.3875,z),{.115,.775,.115},Beam,old);
            box(p+vec3(x,.104,z),{.139,.102,.139},Floor,old);
        }
        for(float z:{-.48f,.48f})box(p+vec3(0,.68,z),{2.15,.16,.065},Floor,old);
        for(int i=0;i<6;i++)box(p+vec3(0,.797f,(i-2.5f)*.192f),{2.38,.076,.189},Floor,vec3(random(.77,1)));
        obstacle(p+up*.42f,{2.34,.85,1.14});
        for(int i=0;i<4;i++){
            float x=random(-.97,.98),z=random(-.44,.36);
            box(p+vec3(x,.838f+i*.001f,z),{.22,.003,.31},Paper,old,1,random(-.43,.45));
        }
        for(float x:{-.75f,.81f}){
            rod(p+vec3(x,.84,.25),p+vec3(x,.92,.25),.09,.14,Tiles,vec3(.89f),14);
            rod(p+vec3(x,.916,.25),p+vec3(x,.927,.25),.119,.116,Metal,vec3(.45f),14);
        }
        map.item(Flask,zero+p+vec3(-.39,.849,-.29),.36f);
        map.item(Ration,zero+p+vec3(.33,.845,.16),-.27f);
        chair(p+vec3(.2,0,1.08),2.99f);
        chair(p+vec3(-.72,0,-1.12),.29f);
        chair(p+vec3(1.73,0,.34),1.72f);
    }
    void bunk(vec3 p){
        box(p+up*.27f,{1.92,.34,2.49},Beam,vec3(.71));
        box(p+vec3(0,.54,-1.18),{1.97,1.04,.14},Wicker,old);
        box(p+up*.55f,{1.87,.29,2.33},Pale,vec3(.67,.63,.56));
        box(p+vec3(0,.707,.42),{1.89,.072,1.41},Weave,vec3(.65,.76,.7),1.36f);
        for(int k=0;k<8;k++){
            float t=k/8.f;
            box(p+vec3(.03f*sin(k*.72f),.755f,.06f+t),{1.89f,.043f+random(0,.03),.185f},Canvas,old,1.34f,.028f*sin(k*.92f));
        }
        b.ellipsoid(zero+p+vec3(-.29,.76,-.76),{.56,.129,.312},Pale,vec3(.88,.83,.72),12,6,.15);
        box(p+vec3(.81,.71,.29),{.31,.13,.55},Rug,vec3(.7),1.14,.16);
        obstacle(p+up*.4f,{1.95,.81,2.46});
        map.item(WovenBed,zero+p+up*.81f,0,1);
    }
    void shelves(vec3 p){
        for(float x:{-.984f,.984f})box(p+vec3(x,1.12,0),{.09,2.24,.53},OldWood,old);
        box(p+vec3(0,1.11,-.21),{1.97,2.22,.061},Char,vec3(.76));
        for(int k=0;k<=5;k++){
            float y=.081f+k*.427f;
            box(p+up*y,{1.99,.069,.54},Beam,old);
            if(k<5)for(int i=0;i<9;i++){
                if(random()<.43)continue;
                float h=random(.14,.36);
                vec3 q=p+vec3(-.81+i*.18,y+.038,.09);
                if(k%2==1)rod(q,q+up*h,.073,.072,random()>.48?Metal:Rust,vec3(.86),8);
                else box(q+up*h*.5f,{.117,h,.174},i%3?Hide:Canvas,vec3(random(.62,1.2)),.7);
            }
        }
        obstacle(p+up*1.12f,{2.05,2.25,.53});
        map.item(Ration,zero+p+vec3(.61,2.255,.06),.27);
    }
    void rug(vec3 p,vec2 size){
        b.quad(zero+p+vec3(-size.x,.012,size.y),zero+p+vec3(size.x,.012,size.y),
               zero+p+vec3(size.x,.012,-size.y),zero+p+vec3(-size.x,.012,-size.y),Rug,vec3(.71f,.72f,.7f));
    }
    void balustrade(vec3 a,vec3 d,bool metal){
        int pieces=int(ceil(length(d-a)/2.27f));
        int s=metal?Patina:Pier;
        float side=metal?.063f:.129f;
        for(int i=0;i<=pieces;i++){
            vec3 q=mix(a,d,float(i)/pieces);
            box(q+up*.545f,{side,1.09,side},s,old);
            if(i==0)continue;
            vec3 p=mix(a,d,float(i-1)/pieces);
            beam(p+up*1.017f,q+up*1.017f,side*.81f,side*1.17f,s,old);
            beam(p+up*.175f,q+up*.175f,side*.67f,side*.79f,s,old);
            if(metal)for(int k=1;k<=7;k++){
                vec3 u=mix(p,q,k*.125f);box(u+up*.59f,{.026,.82,.026},Metal,old);
            }else{
                beam(p+up*.198f,q+up*.963f,.081f,.059f,s,old);
                beam(q+up*.198f,p+up*.963f,.071f,.059f,s,old);
            }
        }
        obstacle(.5f*(a+d)+up*.55f,abs(d-a)+vec3(.115,1.1,.115),false);
    }
    void stairs(float cx,float topZ,float footZ,float width,float top,float low,int count,bool masonry){
        float length=footZ-topZ,rise=(top-low)/count,tread=length/count;
        house.stair(plane(zero)+vec2(cx,(topZ+footZ)*.5f),{width,length},zero.y+top,zero.y+low);
        for(int i=0;i<count;i++){
            float z=topZ+tread*(i+.5f),y=top-rise*i;
            float h=masonry?rise+.071f:.097f;
            box({cx,y-.5f*h,z},{width,h,tread+.026f},masonry?Stone:Faded,old,1.83f);
            if(masonry)box({cx,y-.044f,z+.39f*tread},{width,.073f,.112f},Tile,old,1.4f);
            else for(float v:{-.37f,.37f})rod({cx+v*width,y-.01f,z},{cx+v*width,y+.004f,z},.021,.021,Metal,old);
        }
        for(float side:{-.47f,.47f}){
            vec3 p(cx+width*side,top,topZ),q(cx+width*side,low,footZ);
            beam(p-up*.22f,q-up*.21f,.29f,.17f,masonry?Stone:Pier,old);
            beam(p+up*1.03f,q+up*1.03f,.084f,.114f,masonry?Floor:Pier,old);
            for(int i=0;i<=count;i++){
                if(!masonry&&(i%3!=0&&i!=count))continue;
                vec3 u=mix(p,q,float(i)/count);
                float dim=masonry&&i%4?.041f:.117f;
                box(u+up*.52f,{dim,1.06f,dim},masonry&&i%4?Metal:Beam,old);
            }
        }
    }
    // Recessed window panels, substantial sills, broken shutters and clear doors.
    // panel: 0 blank, 1 window, 2 door.
    void wall(vec3 base,float width,float height,bool side,int panel,bool plaster,bool exterior=true){
        float depth=plaster?.39f:.19f;
        vec3 axis=side?vec3(0,0,1):vec3(1,0,0);
        vec3 normal=side?vec3(base.x>0?1.f:-1.f,0,0):vec3(0,0,base.z>0?1.f:-1.f);
        float gap=panel==2?min(exterior?2.75f:3.62f,width-.29f):min(1.95f,width-.69f);
        float sill=panel==1?.96f:0.f,head=panel==2?2.91f:2.64f;
        int outer=variant?Plaster:Lime;
        // One weathered wall in each upstairs room. Its motif is not tiled.
        bool paper=plaster&&!exterior&&panel==0&&side&&base.z<0&&base.y>0;
        if(paper)outer=TornPaper;
        if(plaster&&!exterior&&variant&&panel==0&&base.z>0)outer=SeaPlaster;
        vec3 tone=plaster?vec3(1.03f,.986f,.896f):vec3(.99f,.962f,.893f);
        float course=height/round(height/.247f);
        auto piece=[&](float x,float y,float w,float h){
            if(w<.02f||h<.015f)return;
            vec3 pos=base+axis*x+up*y;
            vec3 size=axis*w+up*h+abs(normal)*depth;
            obstacle(pos,size);
            if(plaster){
                size-=axis*.013f;
                size_t first=b.vertices.size();
                b.box(zero+pos,size,outer,tone,3.9f);
                // Project both sides from the same wall origin. Lintels, jambs
                // and the surfaces below windows meet at identical texels.
                for(size_t i=first;i<b.vertices.size();++i){
                    auto& v=b.vertices[i];
                    if(abs(dot(v.n,normal))<.9f)continue;
                    vec3 delta=v.p-zero-base;
                    v.uv.x=paper?.5f+.98f*dot(delta,axis)/width:dot(v.p-zero,axis)/5.47f+.41f;
                    v.uv.y=.013f+.973f*(1-dot(delta,up)/height);
                }
                return;
            }
            // The dark core is inset behind the narrow physical joints. There
            // is no second patterned wall fighting with the clapboards.
            b.box(zero+pos,axis*(w-.003f)+up*h+abs(normal)*.083f,SolidColor,vec3(.17,.135,.102));
            for(int j=0;j<int(round(height/course));j++){
                float low=max(y-h*.5f,course*j), high=min(y+h*.5f,course*(j+1));
                if(high-low<.006f)continue;
                vec3 q=base+axis*x+up*((low+high)*.5f);
                int count=max(1,int(ceil(w/4.07f)));
                float brightness=random(.935f,1.045f);
                for(int l=0;l<count;l++){
                    vec3 center=q+axis*(w*((l+.5f)/count-.5f));
                    // Two weathered faces, separated only by the wall thickness.
                    for(int sideSign:{-1,1}){
                        vec3 fascia=center+normal*(.079f*sideSign);
                        int grain=sideSign>0&&exterior?Cedar:Sawn;
                        vec3 c=grain==Cedar?tone*brightness:vec3(.942f,.968f,.963f)*brightness;
                        if(variant==1)c*=vec3(.91f,.98f,1.016f);
                        if(variant==2)c*=vec3(1.07f,1.056f,1.065f);
                        if(variant==3)c*=vec3(.827f,.879f,.909f);
                        timber(fascia,axis*(w/count-.006f),up*(high-low-.004f),normal*.078f,grain,c);
                    }
                }
            }
        };
        if(!panel)piece(0,height*.5f,width,height);
        else{
            for(float sign:{-1.f,1.f})piece(sign*(width+gap)*.25f,height*.5f,(width-gap)*.5f,height);
            if(sill>0)piece(0,.5f*sill,gap,sill);
            piece(0,.5f*(height+head),gap,height-head);
            for(float k:{-1.f,1.f}){
                vec3 q=base+axis*k*(gap*.5f+.018f);
                box(q+up*(sill+head)*.5f,axis*.132f+up*(head-sill)+abs(normal)*(depth+.105f),Beam,old);
            }
            box(base+up*head,axis*(gap+.27f)+up*.145f+abs(normal)*(depth+.13f),plaster?Stone:Pier,old);
            if(panel==1){
                box(base+up*sill,axis*(gap+.35f)+up*.121f+abs(normal)*(depth+.34f),plaster?Stone:Beam,old);
                if(exterior){
                    vec3 q=base+up*((sill+head)*.5f)+normal*(.5f*depth+.085f);
                    for(float k:{1.f,-1.f}){
                        if(random()>.77f)continue;
                        float rot=k*random(-.26,.08);
                        vec3 m=q+axis*(k*(gap*.5f+.421f));
                        box(m,axis*.714f+up*1.59f+abs(normal)*.091f,plaster?IvoryPaint:OldPaint,old,1.63f,rot);
                        obstacle(m+normal*.021f,axis*.756f+up*1.59f+abs(normal)*.301f);
                        for(int j=0;j<8;j++){
                            if(random()<.16f)continue;
                            box(m+up*(j*.166f-.591f)+normal*.061f,axis*.553f+up*.11f+abs(normal)*.07f,Faded,old*.79f,1.35f,rot);
                        }
                    }
                }
                if(random()>.43f)box(base+up*1.82f,up*1.68f+axis*.063f+abs(normal)*.093f,Beam,old);
            }
        }
        if(!plaster)box(base+axis*width*.497f+up*height*.5f,axis*.15f+up*height+abs(normal)*.29f,Beam,old);
        if(exterior&&random()>.28f)hanging(base-axis*(width*.435f)+up*height+normal*(depth*.5f+.08f),random(1.3f,height+.53f),axis);
    }
    void roof(float halfX,float front,float rear,float eave,float liftY,bool villa){
        float centerZ=(front+rear)*.5f;
        int mats=villa?Cotto:variant==3?Slate:Zinc;
        float step=villa?1.67f:1.35f;
        int count=int(ceil(halfX*2/step));
        step=2*halfX/count;
        for(float z:{front,rear}){
            vec3 axis(0,-liftY,z-centerZ);
            vec3 ridge(0,eave+liftY,centerZ);
            vec3 n=safe(vec3(0,abs(axis.z),sign(axis.z)*liftY));
            for(int i=0;i<count;i++){
                vec3 center=ridge+vec3(-halfX+(i+.5f)*step,0,0);
                for(int j=0;j<4;j++){
                    if(i>0&&i<count-1&&j>0&&j<3&&random()<(villa?.097:.042))continue;
                    vec3 top=center+axis*(j*.25f)+n*(.028f*(4-j));
                    vec3 across=vec3(step*.500f,0,0);
                    vec3 down=axis*.258f;
                    vec3 tint=villa?vec3(.96,.86,.76):vec3(.94,.87,.78);
                    tint*=random(.913f,1.03f);
                    int s=mats;
                    b.quad(zero+top+down-across,zero+top+down+across,zero+top+across,zero+top-across,s,tint,{1.f,villa?1.5f:.98f},{0,villa?j*1.5f:.01f},n);
                    b.quad(zero+top-across-n*.028f,zero+top+across-n*.028f,zero+top+across+down-n*.028f,zero+top+down-across-n*.028f,Sawn,old*.78f,{1.f,1.f},{0,0},-n);
                    if(villa){
                        for(int q=0;q<6;q++){
                            vec3 p=top+vec3(step*(q/6.f-.5f),0,0);
                            b.rod(zero+p,zero+p+down,.055f,.067f,Cotto,tint*.88f,5);
                        }
                    }else {
                        for(int q=0;q<6;q++){
                            vec3 p=top+vec3(step*(q/6.f-.5f),0,0);
                            beam(p,p+down,.039f,.041f,s,tint*.79f);
                        }
                    }
                }
                beam(center-n*.121f,center+axis-n*.121f,.16f,.154f,Beam,old);
                if(random()<.29f)hanging(center+axis,random(.43f,2.26f));
            }
            for(int k=0;k<=4;k++){
                vec3 p=ridge+axis*(k*.25f)-n*.214f;
                beam(p-vec3(halfX,0,0),p+vec3(halfX,0,0),.15f,.17f,Beam,old);
            }
        }
        for(float x:{-halfX+.71f,halfX-.71f}){
            for(int i=0;i<11;i++){
                float f=(i+.5f)/11;
                box({x,eave+liftY*f-.06f,centerZ},{.18f,liftY/11+.01f,(front-rear)*(1-f)},villa?Plaster:Faded,villa?chalk:old,2.37);
            }
        }
        beam({-halfX,eave+liftY+.126f,centerZ},{halfX,eave+liftY+.126f,centerZ},.187f,.274f,villa?Cotto:Rust,old);
        obstacle({0,eave+.26f,centerZ},{2*halfX,.11f,front-rear});
    }
    void wooden(){
        deck({0,0,1},{17.6f,14.0f},.172f,Floor,vec3(.71,.70,.65),2.8f);
        room({0,1.98f,1},{17.6f,4.52f,14.f});
        for(int i=-3;i<=3;i++){
            float x=i*2.83f;
            for(float z:{-5.81f,-1.48f,4.53f,7.74f}){
                box({x,-.837f,z},{.29,1.86,.29},Pier,old);
                if(i<3){
                    beam({x,-1.54f,z},{x+2.76f,-.18f,z},.16f,.147f,Pier,old);
                    if(z>5)beam({x+.21f,-.21f,z},{x+2.63f,-1.54f,z},.14f,.13f,Pier,old);
                }
            }
            box({x,-.18f,1},{.19,.19,14.5},Beam,old);
        }
        for(float z:{-5.95f,4.96f,7.92f})box({0,-.22f,z},{17.77,.27,.24},Pier,old);
        // Decking, joists, covered porch and a wide entry stair.
        for(int j=0;j<13;j++){
            float z=4.99f+j*.238f;
            for(float x:{-6.575f,-2.188f,2.188f,6.575f})
                box({x,.022f,z},{4.35,.057,.227},Cedar,vec3(random(.85f,.99f)),2.52f);
        }
        stairs(0,7.99f,11.52f,3.12f,.035f,-1.4f,8,false);
        for(float s:{-1.f,1.f}){
            balustrade({s*1.49f,0,7.84f},{s*8.61f,0,7.84f},false);
            balustrade({s*8.64f,0,7.84f},{s*8.64f,0,4.67f},false);
            for(float x:{1.51f,5.03f,8.55f}){
                box({s*x,1.56f,7.79f},{.17,3.19,.19},Pier,old);
                obstacle({s*x,1.56f,7.79f},{.18,3.16,.2});
                beam({s*x,2.1f,7.8f},{s*(x-.84f),3.04f,7.8f},.139,.139,Beam,old);
            }
        }
        box({0,3.07f,7.8f},{18.21,.18,.194},Beam,old);
        for(int i=-8;i<=8;i++){
            float x=i*1.06f;
            vec3 a(x,3.788f,4.48f),q(x,3.08f,8.53f);
            beam(a-up*.05f,q-up*.05f,.133f,.11f,Beam,old);
            vec3 d(.53f,0,0);
            b.quad(zero+q-d+up*.089f,zero+q+d+up*.089f,zero+a+d+up*.089f,zero+a-d+up*.089f,
                   Zinc,vec3(.91,.84,.79),{1,1.02});
            if(i%3==1||i==-6)hanging(q,1.36f);
        }
        for(int i=-2;i<=2;i++){
            wall({i*3.5f,0,4.74f},3.50f,3.81f,false,i==0?2:1,false);
            wall({i*3.5f,0,-5.87f},3.50f,3.81f,false,i==0?0:1,false);
        }
        for(float x:{-8.65f,8.65f})for(int i=0;i<3;i++)wall({x,0,-4.08f+3.515f*i},3.54f,3.81f,true,i==2?0:1,false);
        for(float x:{-3.33f,3.33f}){
            wall({x,0,-.48f},10.59f,3.62f,true,2,false,false);
            box({x,3.72f,-.51f},{.21,.224,10.65},Beam,old);
        }
        roof(9.43,5.58,-6.72,3.73,2.29,false);
        for(float x:{-7.86f,-5.64f,-3.35f,-.11f,3.35f,5.64f,7.86f}){
            box({x,3.64,-.56},{.14,.21,11.93},Beam,old);
            beam({x,3.51f,-5.64f},{x,5.63f,-.55f},.19,.133,Beam,old);
        }
        table({.01,0,-2.68});
        rug({-.1,0,-2.65},{2.4,2.23});
        bunk({-6.44,0,-3.54});
        shelves({5.14,0,-5.37});
        crate({-7.63,0,3.17},1.01);
        crate({-6.39,0,3.23},.82);
        crate({-7.5,.866,3.1},.77);
        cask({7.56f,0,-4.75f});cask({7.55f,0,-3.61f},.85);
        if(variant!=1)bunk({6.36,0,2.75});
        else table({6.29,0,.55});
        cask({6.95,.059f,6.18f},1.18f);crate({-6.25,.06,6.41},1.15);
        map.item(Kindling,zero+vec3(-5.31,.12f,6.81f));
        map.item(Flask,zero+vec3(-6.16,1.04,6.44),.43);
        for(float x:{-8.71f,8.71f}){
            hanging({x,4.14,4.92},4.97);
            hanging({x,3.09,7.86},3.16);
            foliage({x,-1.31,8.55},1.48f);
        }
        for(int i=0;i<12;i++){
            float x=random(2.11,8.43)*(i%2?1:-1);
            foliage({x,-1.34,random(7.81,9.98)},random(.49,1.27));
        }
        for(int i=0;i<19;i++){
            float a=random(-.4,.5);
            box({random(-7.66,7.74),.034f,random(-5.4,3.9)},{random(.2,1.04),.037f,random(.08,.19)},i%2?Beam:Pier,old,1.3f,a);
        }
    }
    void arch(float x,float y,float z,float width){
        float r=width*.5f-.26f;
        float rise=1.62f;
        vec3 origin(x,y+1.87f,z);
        for(float side:{-1.f,1.f}){
            vec3 pillar(x+width*side*.5f,y,z);
            box(pillar+up*.945f,{.53,1.91,.561},Ashlar,chalk,1.72f);
            for(auto h:{.12f,.32f,1.69f,1.828f}){
                box(pillar+up*h,{.661f,h<.29f?.236f:.132f,.689f},Carve,chalk,.91f);
            }
            obstacle(pillar+up*1.75f,{.57f,3.6f,.58f});
        }
        int count=19;
        for(int i=0;i<count;i++){
            float a=pi*i/count,d=pi*(i+1)/count;
            auto curve=[&](float phase,float extra){return origin+vec3(cos(phase)*(r+extra),sin(phase)*(rise+extra),0);};
            vec3 p=curve(a,0),q=curve(d,0);
            vec3 m=curve(a,.27f),n=curve(d,.27f);
            vec3 depth(0,0,.30f);
            b.quad(zero+p+depth,zero+q+depth,zero+q-depth,zero+p-depth,Stone,old,{.26,.33});
            for(float side:{-1.f,1.f}){
                vec3 dz=zero+depth*side;
                b.quad(p+dz,q+dz,n+dz,m+dz,i==9?Carve:Sandstone,chalk*random(.94f,1.04f),{.36,.24},{float(i%5)*.157f,.33f});
                vec3 o=dz-depth*side*.12f;
                b.quad(m+o,n+o,{o.x+n.x,o.y+y+4.09f,o.z+z},{o.x+m.x,o.y+y+4.09f,o.z+z},Lime,chalk,{(n.x-m.x)/4.f,.49f},{m.x/4.f,.26f});
            }
        }
    }
    void mansion(){
        constexpr float floorH=4.16f;
        deck({0,0,0},{27.88f,20.94f},.83f,variant?Pavers:Tile,vec3(.87,.82,.74),1.88f);
        // Remains of a tiled walkway underneath the arched loggia.
        if(!variant)b.box(zero+vec3(0,.002f,8.15f),{27.14f,.021f,2.47f},Pavers,
                          vec3(.82,.80,.77),1.58f);
        room({0,4.08,0},{27.87,8.64,20.88});
        // Upper landing has a real opening down to the full-width return stair.
        for(float side:{-1.f,1.f})deck({side*7.833f,floorH,0},{12.19f,20.94f},.245f,Herringbone,vec3(.93f),1.86f);
        deck({0,floorH,-7.5025f},{3.48f,5.935f},.245f,Herringbone,vec3(.93f),1.86f);
        deck({0,floorH,6.96f},{3.48f,7.02f},.245f,Herringbone,vec3(.93f),1.86f);
        stairs(0,-4.56f,3.46f,3.51f,floorH,0,23,true);
        for(float s:{-1.f,1.f}){
            balustrade({s*1.8f,floorH,-4.45f},{s*1.8f,floorH,3.55f},true);
            obstacle({s*1.78f,floorH*.5f,-.54f},{.14f,floorH,8.04f});
        }
        balustrade({-1.85f,floorH,3.55f},{1.85f,floorH,3.55f},true);
        for(float y:{0.f,floorH}){
            for(int i=-3;i<=3;i++){
                float x=i*3.93f;
                wall({x,y,6.38f},3.94f,4.1f,false,(i==0||abs(i)==2)?2:1,true);
                wall({x,y,-10.24f},3.94f,4.1f,false,i==0?0:1,true);
                arch(x,y,10.05f,3.93f);
                if(y>0)balustrade({x-1.89f,y,10.02f},{x+1.89f,y,10.02f},true);
                if((i+1+variant)%3!=0)hanging({x+1.89f,y+4.09f,10.39f},random(1.37,4.71),vec3(1,0,0),4);
                if(i%2&&y>0)foliage({x-1.42f,y+.04f,10.17f},1.17);
            }
            for(float sign:{-1.f,1.f}){
                for(int i=0;i<4;i++){
                    float z=-8.17f+i*4.155f;
                    wall({sign*13.64f,y,z},4.168f,4.09f,true,i==1?0:1,true);
                    wall({sign*5.96f,y,z},4.168f,4.09f,true,(i==0||i==3)?2:0,true,false);
                }
                wall({sign*9.86f,y,-2.f},7.6f,4.09f,false,2,true,false);
                balustrade({sign*13.66f,y,6.58f},{sign*13.66f,y,10.14f},true);
                box({sign*13.64f,y+3.87f,-.18f},{.62,.26,20.79},Stone,old);
                box({sign*13.65f,y+2.07f,6.37f},{.77,4.12,.84},Plaster,chalk);
                box({sign*13.66f,y+2.04f,10.04f},{.68,4.13,.67},Stone,old);
                box({sign*5.72f,y+1.97f,-1.12f},{.34,3.99,.68},Carve,old,1.89);
            }
            box({0,y+4.04f,10.12f},{28.25f,.32f,.79f},Stone,chalk);
            box({0,y+4.19f,10.18f},{28.51f,.127f,.923f},Arch,old);
            for(int j=-2;j<=2;j++){
                float x=j*5.34f;
                box({x,y+3.84f,-1.9f},{.19f,.22f,16.43f},Beam,old);
            }
            rug({-9.47f,y,1.31f},{2.67f,2.32f});
            if(y>0||variant==0)table({-9.61f,y,1.42f});
            else bunk({-10.11f,y,1.52f});
            shelves({-8.19f,y,-9.67f});bunk({-11.68f,y,-8.25f});bunk({11.08f,y,-7.84f});
            shelves({10.32f,y,-1.54f});crate({7.22f,y,1.45f},1.32f);
            for(int i=0;i<4;i++)cask({12.64f,y,4.55f-i*.96f},random(.77,1.14));
            for(int i=0;i<38;i++){
                vec3 p(random(-13.32,13.31),y+.034f,random(-9.96,9.93));
                if(abs(p.x)<2.34f)continue;
                box(p,{random(.13,.57),random(.039,.138),random(.097,.23)},i%2?Brick:Plaster,old,1.33f,random(-1,1));
            }
        }
        roof(14.61,11.15,-11.16,8.18,3.19,true);
        box({-9.28,10.11,-3.15},{1.29,4.06,1.14},Brickwork,old,1.68f);
        box({-9.28,12.1,-3.15},{1.57,.23,1.48},Plaster,chalk);
        for(float x:{-11.6f,-9.3f,8.2f,10.65f,12.71f}){
            foliage({x,-.16f,10.75f},1.61f);
            if(x<0||x>11)box({x,-.19,12.35},{.87,random(1.36,3.29),.83},Stone,old);
        }
    }
};
}
void Island::construct(Building& h){
    Builder builder(*this,h);
    if(h.site.villa)builder.mansion();else builder.wooden();
}
} // namespace isle
