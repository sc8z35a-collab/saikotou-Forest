#include "dragon.hpp"
#include "navigation.hpp"

namespace isle::yard {
void Dragon::wheel(){
    // Paired cast spokes, inlaid wood, binnacle, brass handgrips and lamp.
    vec3 a=helm+Z*.237f;
    soft(a-up*.564f,{.423f,1.126f,.448f},.081f,Oak,walnut,true,2);
    for(float y:{-.989f,-.91f,-.29f,-.212f})
        soft(a+up*y,{.509f,.056f,.481f},.025f,Gilt,gold);
    line(helm-Z*.136f,a+Z*.171f,.093f,Gilt,antique,23,true);
    line(helm-Z*.061f,helm+Z*.068f,.123f,Gilt,gold,23,true);
    jewel(helm-Z*.118f,-Z,.093f,enamelBlue);
    ring(helm,Z,.395f,.043f,Oak,walnut,40,9);
    for(float s:signs)ring(helm+Z*(s*.036f),Z,.393f,.011f,Gilt,gold,40,6);
    for(int j=0;j<10;j++){
        float t=j*tau/10;
        vec3 n=cos(t)*X+sin(t)*up;
        line(helm+n*.097f,helm+n*.496f,.019f,Gilt,lightGold,9);
        line(helm+n*.164f,helm+n*.267f,.037f,Oak,walnut,9,true);
        line(helm+n*.434f,helm+n*.533f,.029f,Oak,walnut,10,true);
        for(float f:{.166f,.271f,.432f,.531f})
            line(helm+n*f,helm+n*(f+.016f),.04f,Gilt,gold,9,true);
        sphere(helm+n*.548f,vec3(.042f),Gilt,gold,9,6);
    }
    line(a,a+up*.173f,.232f,Gilt,antique,20,true);
    ring(a+up*.197f,up,.184f,.024f,Gilt,gold,26,8);
    plate(a+up*.189f,X*.28f,Z*.28f,Dial,cream,up);
    jewel(a+up*.193f,up,.126f,{.66f,.835f,.932f},true);
}
void Dragon::furnishings(){
    // The forward two steps lead to the head and the companionway runs aft.
    // All below-deck rooms share the same world-space rigid transform.
    const float lower=-1.54f;
    floor(-2.186f,2.186f,-6.868f,5.533f,lower,.145f,Teak,latte);
    for(float s:signs){
        box({s*2.218f,-.402f,-.653f},{.116f,2.38f,12.449f},Walnut,sunwood,true);
        for(int j=0;j<=9;j++){
            float z=-6.694f+j*1.336f;
            box({s*2.132f,-.392f,z},{.085f,2.31f,.108f},Oak,walnut);
            box({s*2.162f,-.143f,z},{.081f,.063f,.154f},Gilt,gold);
        }
        for(float y:{-.748f,-1.423f,.467f})box({s*2.156f,y,-.653f},{.061f,.091f,12.402f},Gilt,antique);
        box({s*1.673f,.713f,-2.646f},{1.016f,.202f,5.488f},Oak,walnut);
        // Companionway fretwork and star-shaped panels leave daylight.
        for(int j=0;j<=6;j++){
            float z=.056f-j*.899f;
            vec3 p(s*1.216f,pontoon,z);
            box(p+up*.431f,{.076f,.862f,.076f},Oak,walnut);
            sphere(p+up*.894f,vec3(.061f),Gilt,gold,10,6);
            if(j==6)break;
            vec3 c=p+vec3(0,.467f,-.45f);
            ring(c,X,.241f,.018f,Gilt,gold,18,6);
            for(int k=0;k<6;k++){
                float a=k*tau/6;
                vec3 u=cos(a)*Z+sin(a)*up;
                ring(c+u*.138f,X,.082f,.011f,Gilt,lightGold,11,4);
            }
            for(float f:signs)for(float h:signs){
                vec3 d=vec3(0,.153f*f,.174f*h);
                curl({vec4(c+d,.017f),vec4(c+d*1.532f,.025f),
                    vec4(c+d*1.841f+Z*(.114f*h),.012f)},X,Gilt,antique,3,5);
            }
        }
        for(float h:{.131f,.786f})box({s*1.216f,pontoon+h,-2.638f},{.091f,.072f,5.49f},Gilt,gold);
        barrier({s*1.216f,pontoon+.427f,-2.639f},{.104f,.858f,5.493f},false);
        // Backed benches fitted into the actual changing beam.
        for(int j=0;j<2;j++){
            float z=j?-3.1f:2.761f;
            float x=(j?2.721f:2.712f)*s;
            soft({x,pontoon+.231f,z},{.541f,.452f,j?3.82f:3.41f},.103f,Oak,sunwood,true,2);
            soft({x,pontoon+.473f,z},{.608f,.08f,j?3.87f:3.46f},.038f,Oak,pine);
            box({x,pontoon+.189f,z},{.564f,.041f,j?3.751f:3.298f},Gilt,lightGold);
            for(int k=-1;k<=1;k++)box({x,pontoon+.223f,z+k*1.376f},{.573f,.394f,.043f},Gilt,antique);
        }
        berth({s*1.482f,lower,2.859f},1.077f,2.413f,sunwood,s<0?blue:plum);
        for(float z:{.923f,4.083f,-5.461f})sconce({s*2.078f,-.117f,z},-X*s,false,.344f);
        for(int k=0;k<3;k++){
            float z=1.783f+k*.975f;
            vec3 p(2.132f*s,-.08f,z);
            line(p,p-X*(s*.011f),.207f,Titanium,blue,19,true);
            ring(p-X*(s*.022f),X,.223f,.037f,Gilt,gold,23,8);
            for(int l=0;l<8;l++)
                sphere(p-X*(s*.058f)+.227f*(up*cos(l*tau/8)+Z*sin(l*tau/8)),vec3(.017f),Gilt,lightGold,7,4);
        }
    }
    box({0,.728f,2.824f},{4.352f,.168f,5.447f},Oak,pine);
    box({0,.714f,-6.121f},{4.352f,.206f,1.461f},Oak,walnut);
    box({0,-.429f,-6.817f},{4.341f,2.39f,.104f},Walnut,walnut,true);
    box({0,-.429f,5.478f},{4.341f,2.39f,.104f},Walnut,sunwood,true);
    shelter(-2.17f,2.17f,-6.86f,-5.372f,lower-.073f,.763f);
    shelter(-2.17f,2.17f,.101f,5.532f,lower-.042f,.763f);
    for(float s:signs)shelter(1.629f*s-.53f,1.629f*s+.53f,-5.372f,.101f,lower-.076f,.772f);
    stairZ(-3.815f,.098f,0,2.329f,lower,pontoon,14,Oak,sunwood);
    // Transverse end rail protects the open stair without obstructing
    // headroom at the landing. The lower passage runs down both sides.
    for(float h:{.146f,.788f})box({0,pontoon+h,-5.389f},{2.494f,.075f,.098f},Gilt,gold);
    for(int i=-4;i<=4;i++)box({i*.241f,1.291f,-5.391f},{.05f,.656f,.057f},Oak,latte);
    barrier({0,1.264f,-5.409f},{2.491f,.831f,.127f},false);
    install({0,lower,-6.462f},0,[](Fitter& f){f.counter(2.61f,.548f,.876f,walnut,false,true);});
    fixture({0,.593f,-5.981f},1.292f,.16f);
    for(float z:{.683f,2.721f,4.743f})fixture({0,.581f,z},.612f,.119f);
    // Navigation chest, latched map case and two engraved sun disks.
    box({0,-1.209f,5.033f},{2.638f,.624f,.548f},Oak,walnut,true);
    soft({0,-.87f,5.013f},{2.69f,.117f,.631f},.038f,Gilt,lightGold);
    for(int k=-1;k<=1;k++){
        vec3 p(.717f*k,-.261f,5.409f);
        ring(p,Z,.272f,.039f,Gilt,gold,19,7);
        plate(p-Z*.009f,-X*.451f,up*.451f,Dial,k?cream:ice,-Z);
    }
}
} // namespace isle::yard
