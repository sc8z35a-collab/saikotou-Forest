// Bake branch cards and ground cover from individual CC0 leaf scans.
// Build with GLM 1.0.1, run from the raw RGBA directory. 1024 px input / output.
#include <glm/glm.hpp>
#include <array>
#include <vector>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <random>
using namespace glm;
using byte=unsigned char;
using image=std::array<u8vec4,1024*1024>;
static image canvas;
image *read(const char *name) {
    image *out=new image;
    FILE *f=fopen(name,"rb");
    if(!f || fread(out->data(),1,sizeof(image),f)!=sizeof(image)) throw std::runtime_error(name);
    fclose(f);
    return out;
}
static std::mt19937 eng(12340);
float r(float a=0,float b=1){return a+(b-a)*((eng()>>8)/16777216.f);}
vec2 dir(float a){return {sin(a),-cos(a)};}
void pixel(int x,int y,vec3 c){
    if(x<0||y<0||x>=1024||y>=1024) return;
    canvas[y*1024+x]=u8vec4(clamp(c,vec3(0),vec3(255)),255);
}
void line(vec2 a,vec2 b,float ra,float rb,vec3 color) {
    vec2 V=b-a; float len=length(V);
    vec2 N=normalize(vec2(-V.y,V.x));
    for(float f=0;f<1;f+=.6f/(len+.01f)){
        float w=mix(ra,rb,f);
        for(float s=-w;s<w;s+=.64f){
            vec2 p=a+f*V+N*s;
            pixel(p.x,p.y,color*(.96f+.22f*s/w+r(-.1,.1)));
        }
    }
}
struct Cut {
    image *src;
    float x,y,w,h;
    void stamp(vec2 base,float ang,float len,float width,vec3 tint){
        vec2 Y=dir(ang); vec2 X=vec2(-Y.y,Y.x);
        vec2 center=base+Y*(len*.5f);
        vec2 rad=abs(X*width)*.5f+abs(Y*len)*.5f;
        ivec2 a=max(ivec2(center-rad)-1,ivec2(0)),b=min(ivec2(center+rad)+1,ivec2(1024));
        for(int j=a.y;j<b.y;++j)for(int i=a.x;i<b.x;++i){
            vec2 d=vec2(i,j)-base;
            float u=dot(X,d)/width+.5f,v=dot(Y,d)/len;
            if(u<=0||v<0||v>=1||u>=1)continue;
            int ix=clamp(int((x+u*w)*3.2f),0,1023),iy=clamp(int((y+(1-v)*h)*3.2f),0,1023);
            u8vec4 c=(*src)[iy*1024+ix];
            if(c.a>=120)pixel(i,j,vec3(c)*tint*(.84f+v*.26f));
        }
    }
};
image *broad=read("island_tree_01.raw"), *shrub=read("shrub_01.raw"), *fir=read("fir_tree_01.raw"),
      *fern=read("fern_02.raw"), *grass=read("grass_medium_01.raw"), *nett=read("nettle_plant.raw");
Cut leaf[]={{broad,2,4,48,143},{broad,51,4,58,126},{broad,164,4,50,116},{broad,65,181,54,139},
            {shrub,139,0,85,127},{shrub,61,124,93,137},{shrub,222,119,79,122},{shrub,4,186,79,111}};
Cut twig[]={{fir,56,1,84,104},{fir,202,15,99,109},{fir,97,124,111,129},{fir,225,139,82,126}};
void save(int k) {
    char path[24];
    snprintf(path,sizeof(path),"%02d.bin",k);
    FILE *file=fopen(path,"wb");
    fwrite(canvas.data(),1,sizeof(canvas),file); fclose(file);
    canvas.fill(u8vec4(0));
}
int kind=0;
void foliage(vec2 p,float angle,float size,float mult) {
    int k=int(r(0,4))+(kind==1||kind==3||kind==5?4:0);
    vec3 tone=vec3(r(.85,1.05),r(.97,1.12),r(.84,1.09))*mult;
    if(k<4)tone*=vec3(.98,1.18,1.15);
    leaf[k].stamp(p,angle,size,size*r(.33,.71)*(k>=4?1.15f:1.f),tone);
}
void limb(vec2 p,float a,float len,int depth,float thickness,float light) {
    int n=depth==0?6:5;
    float drift=r(-.12,.12);
    for(int i=0;i<n;i++){
        float t=i/float(n);
        a+=drift+r(-.18,.18);
        vec2 q=p+dir(a)*len/float(n);
        float radius=thickness*(1.f-.70f*t);
        line(p,q,radius,radius*.88f,vec3(91,77,45)*light);
        if(depth>0 && i>0){
            float branchAngle=a+(i%2==0?-1:1)*r(.49,1.38);
            limb(q,branchAngle,len*r(.43,.64),depth-1,thickness*.43f,light*r(.82,1.12));
        }else if(depth==0) {
            float leafLen=r(52,88)*(kind==2?.73f:1.f);
            if(i>0||r()>.35f)foliage(q,a+(i%2==0?-1:1)*r(.57,1.54),leafLen,light*r(.75,1.24));
            if(i==n-1||r()>.72f)foliage(q,a+r(-.5,.5),leafLen,light*r(.74,1.24));
        }
        p=q;
    }
}
int main(){
    for(kind=0;kind<4;++kind){
        for(int j=0;j<4;++j)
            limb({512,960},(j-1.5f)*.42f+r(-.18,.18),r(347,475),2,r(4,7),.78f+.13f*j);
        save(kind);
    }
    for(kind=4;kind<6;kind++){
        for(int k=0;k<8;k++){
            float a=r(0,6.28);
            limb(vec2(512,524)+dir(a)*r(0,113),a,r(165,219),2,4.2,.58f+.10f*k);
        }
        save(kind);
    }
    for(int t=0;t<2;t++){
        for(int j=-1;j<=1;j++){
            vec2 p=vec2(512,1008);
            float a=j*.5f;
            float gain=.82f+(j==0?.3f:0.f);
            for(int i=0;i<12;++i){
                vec2 q=p+dir(a)*r(43,65);
                line(p,q,8.-i*.6,6.-i*.45,vec3(91,60,32));
                if(i>0)for(int side:{-1,1}){
                    float an=a+side*r(.33,1.28);
                    float s=r(164,298)*(j!=0?.74f:1.f);
                    if(t)an+=r(-.45,.45);
                    twig[int(r(0,4))].stamp(q,an,s,s*r(.57,1.05),vec3(.87,1.5,1.26)*(r(.75,1.13)*gain));
                }
                p=q;a+=r(-.10,.07);
            }
        }
        save(6+t);
    }
    // Feathered coconut palm frond, the outer pinnae droop asymmetrically.
    for(int side:{-1,1})for(int i=0;i<96;++i){
        float t=i/96.f;
        vec2 p={512.f+sin(6.f*t)*6.f,1012.f-964*t};
        float len=(.7f+.3f*sin(3.14f*t))*r(406,534)*(1-t*t*.77);
        float angle=side*(1.34f-.78f*t+r(-.13,.13));
        vec3 c=vec3(84,115,45)*r(.65,1.14);
        if(r()<.06f)continue;
        for(int j=0;j<10;++j){
            vec2 q=p+dir(angle)*len*.1f;
            line(p,q,8.1f-.73f*j,7.5f-.72f*j,c*(.76f+.041f*j));
            angle+=side*r(-.05,.088);
            p=q;
        }
    }
    for(int j=0;j<32;++j)line({512.f+sin(6.f*j/32)*6.f,1013.f-30.1f*j},
        {512.f+sin(6.f*(j+1)/32)*6.f,1013.f-30.1f*(j+1)},10.4f-.28f*j,10.2f-.28f*j,vec3(126,145,61));
    save(8);
    Cut{fern,91,5,58,264}.stamp({512,1018},0,1000,980,vec3(1.16,1.2,1.18));save(9);
    Cut{fern,24,30,52,275}.stamp({512,1018},0,1000,952,vec3(1.1,1.23,1.28));save(10);
    for(int k=0;k<2;k++){
        for(int i=0;i<285;i++){
            float x=r(130,895),h=(1.f-.001f*std::abs(x-512))*r(285,989);
            vec2 p={x,r(948,1110)};
            float a=(x-512)*.0005f+r(-.3,.3);
            float bend=r(-.072,.072);
            float w=r(3,11);
            vec3 tone=k?vec3(156,137,69):vec3(87,120,48);
            tone*=r(.55,1.19);
            if(r()>.81f)tone=vec3(142,121,75);
            for(int j=0;j<14;j++){
                vec2 q=p+dir(a)*(h/14);
                float f=j/14.f;
                line(p,q,w*(1-f*f),.94f*w*(1-f*f),tone*(.29f+.86f*f));
                a+=bend;
                p=q;
            }
        }
        save(11+k);
    }
    leaf[1].stamp({512,1008},0,997,925,vec3(1.04,1.26,1.11));save(13);
    leaf[4].stamp({512,1008},0,997,930,vec3(.93,1.13,1.04));save(14);
    for(int j=0;j<6;j++){
        float a=r(-.5,.5);
        vec2 p={r(211,816),r(952,1021)};
        for(int i=0;i<8;i++){
            vec2 q=p+dir(a)*r(77,128);
            line(p,q,3,2,vec3(85,85,50));
            for(int side:{-1,1}){
                float s=r(67,178);
                leaf[5].stamp(q,a+side*r(.73,2.04),s,s*.89f,vec3(.76,.84,.77)*r(.7,1.16));
            }
            a+=r(-.21,.21);p=q;
        }
    }
    save(15);
}
