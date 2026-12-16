#include "estate.hpp"
namespace isle::yard {
void Estate::terraces(){
    // The water plane is transparent. The bottom, lights and seven actual
    // treads are visible through it and carry the same collision surfaces.
    constexpr float l=11.6f,r=26.f,a=17.9f,b=21.9f,water=.867f,bottom=water-1.4f;
    floor(l,r,a,b,bottom,.127f,finish(4,0),white);
    for(float z:{a,b}){
        float s=z==a?1:-1;
        box({18.8f,.156f,z+.012f*s},{r-l,1.407f,.047f},finish(4,1),white);
        for(int j=0;j<7;++j){
            vec3 p(l+1.013f+j*2.041f,.193f,z+s*.043f);
            line(p,p+Z*s*.021f,.116f,Titanium,steel,15,true);
            line(p+Z*s*.021f,p+Z*s*.028f,.083f,Cool,ice,16,true);
        }
    }
    for(float x:{l,r})box({x==l?x+.017f:x-.017f,.158f,19.9f},{.057f,1.409f,4.f},finish(4,0),white);
    for(int i=0;i<7;i++){
        float x=23.83f+.31f*i,h=mix(bottom,.899f,(i+1)/7.f);
        floor(x,x+.31f,17.947f,20.017f,h,.222f,finish(4,3),white);
        box({x+.028f,h+.003f,18.981f},{.046f,.007f,2.069f},finish(4,1),white);
        if(i)box({x+.162f,.5f*(bottom+h-.22f),20.006f},{.31f,h-bottom-.22f,.025f},finish(4,0),white);
    }
    auto* batch=out;
    out=&room.glass;
    plate({18.8f,water,19.9f},X*14.392f,Z*3.998f,PoolWater,{.093f,.534f,.619f},up);
    plate({18.8f,.652f,22.431f},X*14.398f,up*.448f,PoolWater,{.212f,.581f,.621f},Z);
    out=batch;
    box({18.8f,.66f,22.406f},{14.36f,.466f,.049f},finish(4,3),white);
    for(int j=0;j<18;j++)
        box({11.991f+j*.7988f,.896f,21.959f},{.776f,.027f,.114f},finish(4,8),steel);
    // Long low reflecting lip. Narrow deck lighting avoids visible poles.
    for(float x:{4.104f,11.238f,26.247f,33.923f}){
        box({x,.481f,22.416f},{.291f,.118f,.042f},finish(3,1),white);
        box({x,.481f,22.441f},{.213f,.044f,.017f},Warm,amber);
    }
    for(int i=0;i<4;i++){
        float x=i==0?17.926f:i==1?20.472f:i==2?22.074f:27.488f;
        loungers(x,16.811f,.664f-.078f*i);
    }
    loungers(28.873f,16.811f,.651f);
    for(int i=0;i<2;i++)loungers(32.782f+1.422f*i,12.724f,.657f);
    dinner({36.378f,GF,18.539f},pi*.5f,1.094f,3.205f,8,false,0);
    dinner({38.97f,GF,13.488f},pi*.5f,.962f,2.475f,6,false,0);
    chair({38.794f,UF,12.12f},-.312f,flax);
    chair({40.342f,UF,12.182f},.255f,cream);
    for(vec2 q:{vec2(39.585f,12.351f),vec2(17.113f,16.961f)}){
        float y=q.y>15?GF:UF;
        line(lift(q,y),lift(q,y+.534f),.158f,Walnut,pine,18,true);
        line(lift(q,y+.502f),lift(q,y+.539f),.298f,StoneTop,silk,24,true);
        object(lift(q,y+.541f),1,.746f);
    }
    settee({7.043f,.45f,18.614f},0,3.049f,flax,.692f);
    settee({5.273f,.45f,20.013f},-pi*.5f,1.921f,silk,.689f);
    settee({9.602f,.45f,19.811f},pi*.5f,2.282f,flax,.718f);
    box({7.484f,.661f,20.011f},{1.639f,.421f,.91f},finish(5,5),white,true);
    box({7.484f,.874f,20.011f},{1.084f,.042f,.493f},Carbon,coal);
    for(float s:signs){
        plate({7.484f,1.052f,20.011f+s*.116f},X*.869f,up*.297f,Incandescent,cognac,Z*s);
        for(int i=0;i<8;i++){
            vec3 at(7.109f+.101f*i,.917f,20.013f+s*.121f);
            line(at-Z*.082f,at+Z*.096f,.039f,Walnut,walnut*.291f,6);
        }
    }
}
void Estate::loungers(float x,float z,float tilt){
    vec3 c(x,GF,z);
    box(c+up*.217f,{.691f,.186f,1.648f},Walnut,walnut,true);
    for(float s:signs)for(float t:signs)
        box(c+vec3(.289f*s,.109f,.713f*t),{.074f,.217f,.074f},Walnut,pine);
    cushion(c+vec3(0,.359f,.306f),{.726f,.113f,1.228f},cream,.049f);
    vec3 o=c+vec3(0,.337f,-.31f);
    vec3 p=o+vec3(0,sin(tilt),-cos(tilt))*.644f;
    strip(o,p,.094f,.677f,Walnut,walnut);
    strip(o+up*.066f,p+up*.071f,.107f,.733f,Linen,silk);
    cushion(p+up*.126f+Z*.143f,{.626f,.101f,.217f},snow,.049f);
}
void Estate::planter(float x,float z,float w,float d,float scale,int count){
    vec3 p(x,GF+.152f,z);
    box(p,{w,.339f,d},finish(1,6),white,true);
    box(p+up*.184f,{w-.06f,.049f,d-.061f},finish(4,7),walnut);
    for(int j=0;j<count;++j){
        vec3 root=p+vec3(((j+.5f)/count-.5f)*(w-.13f),.213f,.08f*sin(3.21f*j));
        for(int i=0;i<23;i++){
            float a=2.39f*i+3.47f*j;
            float height=scale*(.148f+.479f*fract(a*.5536f));
            float dist=.441f*scale*(.85f-height*.66f);
            vec3 mid=root+ray(a,height*.83f,.392f*dist);
            vec3 top=root+ray(a,height,dist),side=ray(a+pi*.5f,0,.051f*scale);
            vec3 tone=mix(vec3(.092f,.207f,.094f),vec3(.451f,.609f,.172f),fract(a*.782f));
            face(root,mid-side,mid+side,root,Satin,tone,safe(up+ray(a,0,-.64f)));
            face(mid-side,top,top,mid+side,Satin,tone*1.34f,safe(up+ray(a,0,-.31f)));
        }
    }
}
void Estate::garden(){
    for(float x:{2.224f,39.678f})planter(x,21.457f,3.866f,.982f,1.09f,8);
    for(float x:{15.62f,25.164f})planter(x,16.169f,1.445f,.637f,.868f,4);
    planter(10.72f,18.485f,1.108f,.889f,.811f,3);
    planter(39.74f,15.261f,3.216f,.694f,.743f,6);
    // Wind-trained courtyard tree with secondary boughs and leaf sprays.
    auto tree=[&](vec3 root,float h,float radius,int branches){
        auto stem=[&](vec3 a,vec3 b,float x,float y){
            out->rod(origin+a,origin+b,x*h,y*h,Walnut,walnut*.637f,8);
        };
        vec3 p=root+vec3(-.046f,.29f,.021f)*h,q=p+vec3(.077f,.247f,-.034f)*h;
        stem(root,p,.027f,.021f);stem(p,q,.021f,.013f);
        barrier(root+up*(.242f*h),{radius,.485f*h,radius});
        Random random(732456);
        for(int j=0;j<branches;j++){
            float u=j/float(branches),a=j*2.39996f;
            vec3 s=mix(p,q,min(1.f,u*1.36f)),t=s+ray(a,.147f+.126f*u,.161f-.077f*u)*h;
            stem(s,t,.012f-.006f*u,.0053f);
            for(int b=0;b<3;b++){
                float v=a+(b-1)*.923f;
                vec3 c=t+ray(v,.15f+.059f*u,.063f+.097f*(1-u))*h;
                stem(t,c,.0048f,.00093f);
                for(int l=0;l<39;l++){
                    vec3 mid=c+vec3(random(-.122f,.122f),random(-.058f,.074f),random(-.122f,.122f))*h;
                    float angle=l*2.54f+a;
                    vec3 leaf=ray(angle,random(-.013f,.022f),.024f)*h,w=ray(angle+pi*.5f,.006f,.012f)*h;
                    vec3 tone=mix(vec3(.087f,.182f,.061f),vec3(.324f,.493f,.127f),random());
                    face(mid-leaf,mid-w,mid+leaf,mid+w,Satin,tone,safe(up+random.jitter(.78f)));
                }
            }
        }
    };
    box({27.613f,.938f,12.63f},{2.886f,.089f,5.059f},finish(4,7),white);
    tree({27.617f,.982f,12.281f},6.069f,.289f,16);
    tree({26.662f,.998f,14.338f},2.813f,.163f,9);
    for(float u:{26.277f,28.956f})
        for(float z:{10.621f,12.266f,14.42f})
            line({u,.982f,z},{u,1.008f,z},.117f,Warm,amber,13,true);
}
void Estate::exterior(){
    for(vec3 c:{vec3(2.53f,GF,15.86f),vec3(11.772f,GF,15.89f),vec3(25.256f,GF,15.885f),
                vec3(30.066f,GF,11.689f),vec3(1.415f,UF,15.88f)})
        sconce(c+up*1.979f,Z,false,.419f);
    for(float x:{1.286f,8.831f,14.f,24.924f,28.13f,34.842f,40.834f})
        line({x,.9f,22.294f},{x,.922f,22.294f},.059f,Warm,amber,11,true);
}
} // namespace isle::yard
