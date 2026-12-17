#include "modern.hpp"
namespace isle::yard {
void Villa::wallX(float x,float a,float b,float low,float high,float w,int tile,vec3 tone){
    if(b<=a||high<=low)return;
    box({x,(low+high)*.5f,(a+b)*.5f},{w,high-low,b-a},tile,tone,true);
    if(high-low>1.91f){
        box({x,low+.045f,(a+b)*.5f},{w+.021f,.09f,b-a},Walnut,latte);
        box({x,high-.021f,(a+b)*.5f},{w+.017f,.048f,b-a},Satin,flax);
    }
}
void Villa::wallZ(float z,float a,float b,float low,float high,float w,int tile,vec3 tone){
    if(b<=a||high<=low)return;
    box({.5f*(a+b),.5f*(low+high),z},{b-a,high-low,w},tile,tone,true);
    if(high-low>1.91f){
        box({(a+b)*.5f,low+.045f,z},{b-a,.09f,w+.021f},Walnut,latte);
        box({(a+b)*.5f,high-.021f,z},{b-a,.048f,w+.017f},Satin,flax);
    }
}
void Villa::stairGuard(vec3 a,vec3 b,int n,vec3 tone){
    auto delta=b-a;
    vec3 axis=safe(lift(plane(delta))),normal=safe(cross(axis,up));
    for(int i=0;i<=n;++i){
        vec3 p=mix(a,b,float(i)/n);
        line(p-up*.046f,p+up*.951f,.015f,Satin,tone,8,true);
        line(p,p+up*.034f,.037f,Chrome,steel,10,true);
        if(!i)continue;
        vec3 start=mix(a,b,(i-1.f)/n)+axis*.019f,end=p-axis*.019f;
        face(start+up*.082f,end+up*.082f,end+up*.913f,start+up*.913f,Clear,glassBlue,normal);
        rail(plane(start),plane(end),min(start.y,end.y)-.018f,max(start.y,end.y)+.937f,.039f,false);
    }
    line(a+up*.954f,b+up*.954f,.024f,Chrome,tone,10,true);
}
void Villa::rug(vec3 p,float width,float depth,vec3 tone){
    box(p+up*.011f,{width,.016f,depth},Carpet,tone);
    for(float s:signs){
        for(int j=0;j<3;j++){
            float delta=.058f+.024f*j;
            box(p+up*.022f+X*(s*(width*.5f-delta)),{.013f,.004f,depth-.114f},Linen,tone*.68f);
            box(p+up*.022f+Z*(s*(depth*.5f-delta)),{width-.114f,.004f,.013f},Linen,tone*.68f);
        }
        for(int j=0;j<18;j++){
            vec3 c=p+Z*(s*(depth*.5f+.009f))+X*(width*(j/18.f-.47f));
            box(c+up*.008f,{.054f,.008f,.037f},Linen,tone*.891f);
        }
    }
}
void Villa::pavement(vec3 center,vec2 extent){
    // Distinct limestone slabs and a recessed continuous shadow gap.
    int w=max(1,int(round(extent.x/.888f))),d=max(1,int(round(extent.y/.672f)));
    box(center-up*.062f,{extent.x,.054f,extent.y},Concrete,graf);
    for(int j=0;j<d;++j)for(int i=0;i<w;++i){
        float t=.024f*cos(2.841f*i+.627f*j);
        vec3 q=center+vec3(extent.x*((i+.5f)/w-.5f),-.022f,extent.y*((j+.5f)/d-.5f));
        box(q,{extent.x/w-.009f,.043f,extent.y/d-.009f},Concrete,silk*(.92f+t));
    }
}
void Villa::screenWall(vec3 p,float a,float width,float height){
    install(p,a,[&](Fitter& f){
        f.box({0,height*.5f,0},{width,height,.077f},Walnut,walnut,true);
        f.planks({-width*.492f,0,.046f},{width*.492f,height,.046f},.043f,.046f,.054f,latte);
        float size=min(1.786f,width*.829f);
        f.box({0,1.369f,.129f},{size,.57f*size,.087f},Satin,ink);
        f.box({0,1.37f,.177f},{size-.026f,.57f*size-.024f,.023f},Mirror,coal);
        f.box({0,1.369f-.285f*size,.192f},{.032f,.008f,.003f},Marker,clay);
        f.soft({0,.302f,.221f},{width*.99f,.337f,.463f},.038f,Walnut,walnut,true);
        for(int j=-1;j<=1;++j)
            f.box({j*width*.322f,.314f,.458f},{width*.322f-.012f,.292f,.027f},Walnut,pine);
        f.box({0,.493f,.241f},{.899f,.057f,.089f},Perforated,ink);
        f.box({0,.139f,.42f},{width*.962f,.018f,.022f},Warm,amber);
        if(width>1.68f){
            f.plant({-.373f*width,.476f,.219f},.559f);
            f.object({.396f*width,.476f,.245f},2,.792f);
        }
    });
}
void Villa::bookshelf(vec3 p,float a,float width,float height,int divisions){
    install(p,a,[&](Fitter& f){
        f.box({0,height*.5f,-.157f},{width,height,.041f},Walnut,walnut);
        f.barrier({0,height*.5f,0},{width,height,.329f});
        float bay=width/divisions;
        int levels=max(3,int(height/.338f));
        float pitch=height/levels;
        for(int j=0;j<=levels;j++)f.box({0,j*pitch,0},{width,.029f,.331f},Walnut,pine);
        Random rng(5268);
        for(int i=0;i<=divisions;i++){
            float x=-width*.5f+bay*i;
            f.box({x,height*.5f,0},{.026f,height,.327f},Walnut,pine);
            if(i==divisions)break;
            for(int j=0;j<levels;j++){
                vec3 q(x+bay*.5f,j*pitch+.016f,.014f);
                if((i+2*j)%5==2){f.object(q,1,.594f);continue;}
                if((i+j)%4==0){f.object(q,2,.902f);continue;}
                constexpr vec3 tones[]={clay,flax,sage,walnut,blue,ceramic,graf};
                float u=.045f;
                int n=rng.index(6)+4;
                for(int k=0;k<n;k++){
                    float w=rng(.021f,.055f),h=pitch*rng(.56f,.859f);
                    if(u+w>bay-.046f)break;
                    vec3 book(x+u+w*.5f,q.y+h*.5f,rng(.032f,.054f));
                    f.box(book,{w,h,.191f},Linen,tones[rng.index(7)]);
                    if(w>.034f)f.box(book+vec3(0,h*.246f,.097f),{w*.6f,.019f,.006f},Linen,silk);
                    u+=w+.004f;
                }
            }
        }
    });
}
void Villa::workstation(vec3 p,float yaw,float w){
    install(p,yaw,[&](Fitter& f){
        for(float s:signs){
            f.box({s*(w*.5f-.112f),.366f,0},{.034f,.712f,.548f},Satin,graf);
            f.box({s*(w*.5f-.112f),.032f,0},{.058f,.042f,.612f},Titanium,steel);
        }
        f.soft({0,.744f,0},{w,.058f,.627f},.024f,Walnut,pine);
        f.barrier({0,.378f,0},{w,.754f,.614f});
        f.object({-.12f,.775f,.094f},3);
        f.object({w*.314f,.776f,-.036f},2,.871f);
        f.plant({-.381f*w,.776f,-.12f},.512f);
        f.chair({.044f,0,.59f},pi,sage);
        f.line({.122f,.784f,-.146f},{.122f,1.151f,-.146f},.019f,Titanium,graf);
        f.box({.122f,1.148f,-.147f},{.658f,.373f,.037f},Satin,ink);
        f.plate({.122f,1.148f,-.127f},X*.632f,up*.347f,Screen,ice,Z);
    });
}
void Villa::picture(vec3 c,vec3 n,float w,float h,int id){
    vec3 u=cross(up,n);
    auto layer=[&](int z,vec2 center,vec2 size,int mat,vec3 tone){
        out->boxAxes(origin+c+n*(.019f+.013f*z)+u*(center.x*w)+up*(center.y*h),
                    u*(size.x*w),up*(size.y*h),n*(z?.009f:.034f),mat,tone);
    };
    layer(0,vec2(0),vec2(1),Walnut,graf);
    layer(1,vec2(0),vec2(.968f),Plaster,cream);
    layer(2,vec2(0),vec2(.832f),Linen,id%2?latte:ceramic);
    layer(3,{.123f,-.173f},{.521f,.308f},Linen,id%2?clay:jade);
    layer(4,{-.171f,-.066f},{.303f,.608f},Linen,id%2?pine:walnut);
    vec3 a=c+n*.085f+u*(.127f*w)+up*(.139f*h);
    line(a,a+n*.008f,.216f*min(w,h),Linen,id%2?blue:clay,32,true);
}
void Villa::threshold(vec3 p,vec3 n,float width,float height){
    vec3 u=cross(up,n);
    for(float s:signs){
        vec3 jamb=origin+p+u*(s*width*.5f);
        out->boxAxes(jamb+up*(height*.5f),u*.079f,up*height,n*.179f,Walnut,walnut);
        out->boxAxes(jamb+up*(height*.5f)+n*.091f,u*.036f,up*height,n*.02f,Titanium,graf);
    }
    out->boxAxes(origin+p+up*.023f,u*width,up*.042f,n*.193f,Titanium,steel);
    out->boxAxes(origin+p+up*(height-.031f),u*width,up*.058f,n*.194f,Walnut,walnut);
    vec3 pad=origin+p+u*(width*.5f+.147f)+up*1.206f+n*.059f;
    out->boxAxes(pad,u*.171f,up*.295f,n*.053f,Satin,graf);
    plate(pad-origin+n*.03f,u*.134f,up*.219f,Dial,ice,n);
    out->boxAxes(pad+n*.031f-up*.126f,u*.074f,up*.009f,n*.011f,Marker,jade*1.66f);
}
} // namespace isle::yard
