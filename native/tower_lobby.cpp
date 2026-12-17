#include "tower.hpp"
namespace isle::yard {
void Tower::entry(){
    // Granite threshold, two-storey illuminated atrium, library lounge,
    // cold store, concierge and a wall of individual brushed brass boxes.
    for(float s:signs){
        box({s*3.988f,y+.004f,5.057f},{.022f,.008f,4.403f},Copper,bronze);
        box({s*3.988f,y+2.174f,5.117f},{.096f,4.348f,.083f},finish(0,4),white);
        box({s*3.929f,y+2.21f,5.117f},{.022f,4.238f,.04f},Warm,amber);
        place(Citrus,3.476f*s,7.773f);
        light(s*4.416f,4.113f,.187f);
    }
    for(float z:{3.029f,7.252f})box({0,y+.005f,z},{7.991f,.009f,.026f},Copper,bronze);
    for(int i=0;i<5;i++){
        float h=3.478f+.343f*i;
        float r=.385f+.103f*i;
        vec3 center(0,y+h,5.063f);
        ring(center,up,r,.029f,Copper,bronze,48,6);
        ring(center-up*.029f,up,r,.02f,Warm,amber,48,5);
        for(int j=0;j<3;j++){
            vec3 p=center+ray(2.0944f*j+i*.18f,0,r);
            line(p,{p.x,6.998f,p.z},.0041f,Titanium,steel,4);
        }
    }
    // A bronze handrail on either side of the entrance. The reception
    // desk is off axis to keep the sight line to both cars open.
    soft({-2.723f,y+.479f,5.937f},{2.164f,.956f,.754f},.104f,finish(0,2),white,true);
    soft({-2.712f,y+.958f,5.944f},{2.222f,.072f,.821f},.036f,finish(5,7),white);
    box({-2.73f,y+.174f,6.319f},{1.945f,.031f,.021f},Warm,amber);
    monitor({-2.798f,y+1.238f,5.913f},.611f,.376f,-.071f,Screen,ice);
    object({-3.456f,y+.999f,5.935f},1,.983f);
    place(SoftChair,-2.73f,5.013f);
    place(SofaLeaf,-9.991f,5.421f,-pi*.5f);
    place(Loveseat,-7.053f,7.478f,pi);
    dinner({-7.963f,y,3.769f},.5f*pi,.82f,1.435f,4,false,0);
    shade({-7.969f,head,3.737f},1.829f,.344f);
    floorLamp({-9.831f,y,7.491f});
    side(-5.361f,2.701f,8.159f,5.25f,2.13f,finish(0,2));
    front(2.819f,-10.91f,-5.543f,-6.657f);
    side(5.412f,2.773f,8.164f,5.691f,1.782f,finish(0,2));
    box({7.974f,y+1.344f,3.049f},{4.47f,2.721f,.374f},finish(0,0),white,true);
    for(int j=0;j<7;j++)for(int i=0;i<7;i++){
        vec3 c(6.191f+.593f*i,y+.455f+.279f*j,3.255f);
        box(c,{.584f,.271f,.064f},finish(2,0),cream);
        box(c+up*.062f+Z*.038f,{.401f,.019f,.01f},Satin,ink);
        line(c+vec3(.204f,-.021f,.021f),c+vec3(.204f,-.021f,.056f),.027f,Chrome,chrome,7,true);
    }
    place(SofaEarth,8.092f,7.406f,pi);
    place(Console,8.012f,4.71f);
    place(SoftChair,9.954f,5.912f,.5f*pi);
    // Packaged services and rear corridor.
    for(float x:{-5.73f,-.781f,5.414f})side(x,-8.236f,-4.126f);
    front(-4.127f,-10.912f,-5.73f,-7.151f,1.272f);
    front(-4.127f,-5.73f,-.783f,-2.936f,1.193f);
    front(-4.127f,-.783f,5.414f,2.311f,1.183f);
    front(-4.127f,5.414f,10.91f,6.972f,1.203f);
    side(-5.755f,-4.097f,-2.674f,-3.403f);
    front(-2.641f,5.663f,10.894f,6.903f);
    side(8.253f,-2.572f,.217f,-1.331f);
    front(.179f,5.683f,10.941f,6.435f);
    front(2.664f,5.681f,10.941f,6.919f);
    place(Wetroom,6.954f,-1.514f);
    place(Study,9.536f,-2.116f);
    place(Study,9.953f,1.431f,.5f*pi);
    place(Fern,7.334f,1.018f);
    place(WetVanity,-8.294f,-7.092f);
    place(OpenShelf,-10.568f,-6.455f,-pi*.5f);
    // Bicycle racks in the western storage gallery.
    for(int j=0;j<9;j++){
        float z=-3.798f+.648f*j;
        vec3 p(-9.874f,y,z);
        for(float s:signs)line(p+X*s*.642f,p+X*s*.642f+up*.541f,.031f,Titanium,steel);
        line(p-X*.642f+up*.538f,p+X*.642f+up*.538f,.031f,Titanium,steel);
        if(j%3!=1)continue;
        for(float s:signs){
            vec3 a=p+vec3(s*.568f,.337f,.133f);
            ring(a,Z,.316f,.028f,Rubber,coal,24,7);
            ring(a,Z,.282f,.012f,Chrome,steel,21,5);
            line(a,p+vec3(s*.294f,.791f,.133f),.027f,Satin,clay);
            line(a,p+vec3(0,.344f,.133f),.021f,Chrome,steel);
            line(p+vec3(0,.344f,.133f),p+vec3(s*.294f,.791f,.133f),.031f,Satin,clay);
        }
        line(p+vec3(-.314f,.792f,.133f),p+vec3(.3f,.792f,.133f),.024f,Satin,clay);
        line(p+vec3(.309f,.822f,-.086f),p+vec3(.309f,.822f,.354f),.029f,Rubber,graf);
        soft(p+vec3(-.317f,.833f,.133f),{.273f,.077f,.134f},.033f,Leather,ink);
    }
    barrier({-9.778f,y+.419f,-1.116f},{1.93f,.89f,5.568f},false);
    for(int k=0;k<4;k++){
        vec3 c(-4.958f+k*.97f,y+.545f,-7.281f);
        soft(c,{.846f,1.083f,.98f},.063f,Satin,sage,true);
        box(c+up*.522f,{.903f,.107f,1.008f},Rubber,graf);
        box(c+Z*.491f,{.47f,.185f,.016f},Enamel,white);
    }
    for(int i=0;i<5;i++){
        vec3 c(.138f+i*1.045f,y+1.129f,-7.377f);
        soft(c,{.984f,2.248f,1.128f},.047f,Enamel,flax,true);
        box(c+Z*.57f+up*.26f,{.716f,.307f,.017f},Satin,ink);
        for(int j=0;j<6;j++){
            box(c+vec3((j-2.5f)*.116f,.258f,.588f),{.053f,.106f,.023f},Marker,j==i?clay:ice);
            box(c+vec3(0,-.598f-j*.057f,.567f),{.821f,.037f,.031f},Perforated,storm);
        }
    }
    for(int j=0;j<3;j++){
        vec3 p(6.546f+j*1.647f,y,-7.104f);
        line(p,p+up*1.913f,.464f,finish(8,6),white,18,true);
        line(p+up*1.875f,p+up*2.473f,.081f,Chrome,steel);
        line(p+up*2.473f,p+up*2.473f+Z*.771f,.081f,Chrome,steel);
        barrier(p+up*.954f,{.916f,1.906f,.931f});
    }
    line({6.546f,y+2.481f,-6.336f},{9.88f,y+2.481f,-6.336f},.117f,Chrome,steel);
    for(float x:{-8.f,-3.5f,2.671f,7.831f})for(float z:{-6.483f,-3.37f,1.457f,6.445f})
        if(z<3||abs(x)>6)light(x,z,.251f);
}
void Tower::mezzanine(){
    // Library around the void. Keep both side bridges and the short
    // corridor leading to the two residential doors walkable.
    for(float z:{4.075f,6.031f})handrail({0,y,z},X,Z,7.475f);
    for(float s:signs)handrail({3.748f*s,y,5.061f},Z,s*X,1.979f);
    for(int i=-2;i<=2;i++)place(OpenShelf,i*1.665f,7.901f,pi);
    for(float x:{-3.22f,-1.694f,1.694f,3.22f})place(SoftChair,x,7.062f,pi);
    side(-5.39f,2.738f,8.238f,4.221f,1.313f);
    front(2.742f,-10.865f,-5.673f,-7.912f);
    for(int i=0;i<4;i++)place(Fitness,-9.726f+i*.957f,5.913f,pi);
    for(float x:{-9.725f,-8.744f,-7.763f}){
        box({x,y+.013f,.673f},{.744f,.024f,1.954f},Linen,sage);
        line({x-.356f,y+.09f,-.227f},{x+.356f,y+.09f,-.227f},.069f,Linen,silk,9,true);
    }
    place(Dresser,-6.123f,-.14f,.5f*pi);
    place(BathDeep,-7.472f,-1.962f);
    place(WetVanity,-9.635f,-1.752f);
    for(float x:{-8.142f,-1.891f,1.918f})for(float z:{3.546f,6.799f})light(x,z);
    side(5.322f,2.733f,8.268f,3.554f,1.073f,finish(0,2));
    unitDoor(5.322f,3.554f,-X);
    front(3.923f,5.312f,10.941f,6.789f,1.147f);
    place(KitchenPale,8.847f,4.41f);
    place(Loveseat,8.896f,7.041f,pi);
    place(SoftChair,7.037f,6.122f,-1.571f);
    light(7.376f,5.293f);
    flank(1,1,true);
    northern();
}
} // namespace isle::yard
