#include "research.hpp"
namespace isle::lab {
using namespace yard;
void Builder::headhouse(){
    // Ground floor, with a 5.8 x 5 m void through both the terrain and slab.
    float y=travel;
    floor(-6,6,2.48f,8,y,.384f,Epoxy,industrial);
    floor(-6,6,-4.04f,-2.48f,y,.384f,Concrete,cement);
    for(float s:signs){
        floor(s<0?-6.f:2.91f,s<0?-2.91f:6.f,-2.48f,2.48f,y,.384f,Concrete,industrial);
        box({s*5.78f,y+2.26f,1.963f},{.442f,4.89f,12.179f},Concrete,industrial,true);
        box({s*4.396f,y+2.298f,7.734f},{3.192f,4.691f,.582f},Concrete,industrial,true);
        for(int j=0;j<5;j++){
            vec3 c(s*6.06f,y+1.872f,-2.848f+j*2.406f);
            box(c,{.306f,4.66f,.412f},Concrete,cement,true);
            box(c+X*(.141f*s),{.175f,3.223f,.157f},Satin,graphite);
        }
        for(int j=0;j<4;j++){
            vec3 p(4.683f*s,y+1.898f+j*.338f,8.054f);
            box(p,{1.667f,.261f,.075f},Slats,storm);
            strip(p-X*.884f+up*.154f,p+X*.884f+up*.154f,.067f,.313f,Satin,steel);
        }
        box({s*2.757f,y+1.994f,7.962f},{.393f,4.181f,.616f},Titanium,graphite,true);
        box({s*2.763f,y+1.257f,8.281f},{.288f,2.464f,.057f},Safety,yellow);
        box({s*2.682f,y+3.069f,8.294f},{.091f,.985f,.058f},Warm,amber);
        for(float d:signs){
            vec3 p(s*5.031f,y,d*1.209f);
            box(p+up*.634f,{.946f,1.267f,1.957f},Titanium,steel,true);
            box(p+up*.723f-X*(.477f*s),{.046f,.623f,1.461f},Slats,storm);
            box(p+up*1.29f,{1.117f,.06f,2.178f},Satin,graphite);
        }
        // Gutters, paired drain pipes and exterior pack lights.
        vec3 foot(s*5.795f,y-.129f,8.143f);
        duct(foot,foot+up*5.244f,.091f,Titanium,storm,9);
        for(float k:{1.88f,3.97f}){
            vec3 q=foot+up*k;
            line(q-Z*.234f,q+Z*.026f,.052f,Titanium,steel,7);
        }
        stripe({s*1.436f,y+.007f,2.55f},{s*1.436f,y+.007f,8},.077f,.01f,yellow);
        box({s*3.451f,y+4.572f,5.341f},{.458f,.083f,3.483f},Cool,lamp);
        for(int i=0;i<3;i++){
            vec3 base(2.637f*s,y-.22f,8.795f+1.166f*i);
            line(base,base+up*1.203f,.112f,Satin,yellow,14,true);
            line(base+up*.843f,base+up*1.063f,.114f,Paint,graphite,14);
            line(base+up*.141f,base+up*.391f,.204f,Titanium,steel,12,true);
            barrier(base+up*.761f,{.239f,1.268f,.239f});
        }
    }
    box({0,y+2.163f,-3.815f},{11.833f,5.271f,.461f},Concrete,industrial,true);
    box({0,y+4.892f,5.775f},{12.884f,.488f,6.32f},Concrete,industrial,true);
    box({0,y+4.892f,-3.671f},{12.884f,.488f,2.111f},Concrete,industrial,true);
    for(float s:signs)box({4.721f*s,y+4.892f,0},{3.441f,.488f,5.231f},Concrete,industrial,true);
    box({0,y+4.296f,7.684f},{5.706f,.731f,.737f},Titanium,storm,true);
    label({0,y+4.292f,8.069f},X*3.286f,up*.624f,70,Z);
    box({0,y+5.157f,8.808f},{13.041f,.274f,.348f},Satin,graphite);
    // Hoist penthouse and shaft exhaust cowls.
    for(float s:signs){
        box({s*3.164f,y+6.083f,0},{.271f,1.992f,5.723f},ServicePanel,cement);
        box({0,y+6.083f,s*2.73f},{6.196f,1.992f,.26f},ServicePanel,cement);
    }
    box({0,y+7.101f,0},{6.862f,.203f,5.926f},Satin,graphite);
    for(int i=0;i<4;i++){
        box({(i-1.5f)*1.41f,y+6.149f,2.864f},{1.251f,1.098f,.062f},Vent,storm);
        for(int j=0;j<5;j++)box({(i-1.5f)*1.41f,y+5.745f+.211f*j,2.918f},{1.3f,.055f,.168f},Titanium,steel);
    }
    line({-2.933f,y+6.683f,1.835f},{-2.933f,y+10.49f,1.835f},.034f,Chrome,steel);
    for(int i=-1;i<=1;i++)line({-3.54f,y+9.67f+.247f*i,1.835f},{-2.327f,y+9.67f+.247f*i,1.835f},.024f);
    for(int k=0;k<2;k++){
        vec3 c(4.28f,y+5.128f,.619f+2.158f*k);
        line(c,c+up*.929f,.527f,Titanium,storm,20,true);
        line(c+up*.774f,c+up*.908f,.626f,Chrome,steel,22,true);
    }
}
void Builder::shaft(){
    shaftDetail();
    box({0,-2.247f,0},{6.319f,.49f,5.578f},Concrete,cement);
    for(float s:signs){
        box({s*3.002f,29.19f,0},{.353f,62.594f,5.317f},Concrete,cement);
        // End plates connect the guide bed to the headwall above B1.
        box({3.48f*s,4.529f,-2.528f},{1.182f,2.902f,.202f},Concrete,industrial);
        // Car guides, back plates, bracket pairs and lighting at each lift.
        for(float d:signs){
            vec3 p(2.294f*s,-1.89f,d*1.661f);
            box(p+up*30.391f,{.189f,60.782f,.096f},Titanium,steel);
            box(p+up*30.391f+X*(s*.099f),{.042f,60.782f,.217f},Satin,storm);
            for(int i=0;i<17;i++){
                vec3 q=p+up*(i*3.582f+.772f);
                box(q+X*(s*.274f),{.576f,.156f,.261f},Satin,graphite);
                box(q+X*(s*.497f),{.079f,.336f,.413f},Titanium,steel);
                if(i%2==0){
                    vec3 a=q+up*1.342f+X*(s*.371f);
                    box(a,{.142f,1.061f,.232f},Titanium,storm);
                    box(a-X*(s*.083f),{.028f,.949f,.129f},Cool,ice);
                }
            }
            // Four buffer columns below bottom landing.
            vec3 q(s*1.494f,-2.016f,d*1.499f);
            box(q+up*.136f,{.517f,.269f,.542f},Concrete,cement);
            line(q+up*.231f,q+up*.969f,.172f,Paint,yellow,16,true);
            line(q+up*.937f,q+up*1.323f,.099f,Chrome,steel,13,true);
            line(q+up*1.306f,q+up*1.394f,.145f,Rubber,ink,13,true);
        }
        float opening=s<0?0.f:travel;
        float len=opening+2.124f,top=opening+3.088f;
        box({0,-2.124f+len*.5f,s*2.586f},{5.78f,len,.295f},Concrete,cement,true);
        box({0,(top+61.381f)*.5f,s*2.586f},{5.78f,61.381f-top,.295f},Concrete,cement,true);
        for(float d:signs){
            // The host collar flares into the wall of the landing.
            box({d*2.664f,opening+1.54f,s*2.532f},{2.912f,3.121f,.327f},Satin,industrial,true);
            box({d*1.302f,opening+1.531f,s*2.593f},{.213f,3.168f,.389f},Titanium,graphite,true);
            box({d*1.286f,opening+1.627f,s*2.809f},{.074f,2.57f,.059f},Warm,amber);
            vec3 button(1.676f*d,opening+1.319f,s*2.739f);
            soft(button,{.282f,.605f,.083f},.039f,Titanium,graphite);
            ring(button+Z*(s*.047f),Z,.071f,.012f,Cool,ice,16);
            line(button,button+Z*(s*.059f),.05f,Chrome,steel,12,true);
        }
        box({0,opening+2.913f,s*2.626f},{2.562f,.421f,.476f},Satin,graphite);
        label({0,opening+2.919f,s*2.877f},X*(s*1.642f),up*.329f,s>0?70:71,Z*s);
        box({0,opening+.013f,s*2.427f},{2.498f,.029f,.561f},SteelFloor,steel);
    }
    for(int i=0;i<12;i++){
        float y=3.586f+4.455f*i;
        for(float s:signs){
            box({0,y,2.391f*s},{5.47f,.144f,.076f},Satin,graphite);
            for(int j=0;j<3;j++)
                box({(j-1)*.896f,y+.141f,2.391f*s},{.76f,.038f,.06f},Marker,i%2?ice:amber);
        }
    }
    for(float s:signs)
        box({2.622f,29.217f,.882f*s},{.092f,61.864f,.111f},Chrome,chrome);
    // The upper crosshead passes below the drive wheel.
    box({0,61.957f,0},{6.124f,.314f,5.674f},Concrete,cement);
    for(float s:signs){
        box({1.416f,59.207f,s*.547f},{2.329f,.269f,.27f},Titanium,storm);
        box({1.416f,59.774f,s*.552f},{.223f,1.39f,.137f},Titanium,industrial);
    }
    line({1.416f,60.453f,-1.862f},{1.416f,60.453f,1.246f},.106f,Chrome,steel,16,true);
    line({1.416f,60.453f,-1.841f},{1.416f,60.453f,-.882f},.479f,Paint,seaGreen,24,true);
    for(int j=0;j<9;j++)
        ring({1.416f,60.453f,-1.741f+.085f*j},Z,.481f,.024f,Satin,aluminium,18,4);
}
void Builder::cab(){
    carDetail();
    // A 4.00 x 4.40 m clear through car. Side glazing is directly behind
    // the handrails so cables, guides and the passing wall remain visible.
    box({0,-.149f,0},{4.251f,.28f,4.475f},Titanium,storm);
    box({0,-.014f,0},{4.036f,.029f,4.413f},SteelFloor,steel);
    box({0,3.317f,0},{4.288f,.201f,4.48f},Satin,storm);
    box({0,3.172f,0},{3.94f,.085f,4.371f},Cove,aluminium);
    for(float s:signs){
        vec3 side(s*2.041f,1.617f,0);
        box({side.x,.442f,0},{.107f,.916f,4.324f},ServicePanel,industrial);
        box({side.x,2.834f,0},{.109f,.778f,4.365f},Satin,industrial);
        plate(side+up*.056f,Z*4.364f,up*1.573f,Clear,blue,X*s);
        for(int k=-1;k<=1;k++){
            vec3 a(side.x,1.637f,k*2.063f);
            box(a,{.147f,3.301f,.142f},Titanium,graphite);
            box(a-X*(s*.083f),{.047f,2.849f,.064f},Chrome,steel);
        }
        for(float d:signs){
            vec3 p(1.598f*s,1.62f,d*2.218f);
            box(p,{.789f,3.25f,.116f},Satin,aluminium);
            box(p-X*(s*.315f),{.085f,3.211f,.148f},Rubber,graphite);
            box(p-X*(s*.313f)-Z*(d*.084f),{.038f,2.522f,.039f},Warm,amber);
            vec3 q(1.659f*s,1.412f,d*2.142f);
            soft(q,{.361f,.926f,.056f},.026f,Titanium,graphite,true,1);
            plate(q+up*.236f-Z*(d*.033f),X*(-.304f*d),up*.211f,ElevatorDisplay,ice,-Z*d);
            for(int j=0;j<3;j++){
                auto c=q-up*(.03f+.149f*j)-Z*(d*.033f);
                ring(c,Z,.047f,.009f,j==2?Warm:Cool,j==2?amber:ice,18,4);
                line(c,c-Z*(.014f*d),.038f,Chrome,steel,12,true);
            }
            box({s*1.114f,-.294f,d*1.803f},{1.677f,.25f,.29f},Satin,storm);
            for(float k:{.179f,2.884f}){
                vec3 guide(s*2.089f,k,d*1.667f);
                box(guide,{.211f,.268f,.393f},Titanium,graphite);
                line(guide+Z*.096f,guide-Z*.096f,.121f,Rubber,ink,13,true);
            }
            vec3 start(side.x-s*.191f,1.037f,d*1.78f);
            line(start,start+X*(s*.217f),.024f,Chrome,steel);
            box({side.x-s*.107f,.461f,d*1.036f},{.068f,.449f,1.784f},Slats,storm);
        }
        vec3 a(side.x-s*.19f,1.037f,0);
        line(a-Z*1.798f,a+Z*1.798f,.037f,Chrome,chrome,14,true);
        box({0,2.943f,s*2.181f},{2.564f,.465f,.139f},Titanium,graphite);
        plate({0,2.95f,s*2.104f},X*(-s*1.048f),up*.309f,ElevatorDisplay,ice,-Z*s);
        box({0,.012f,s*1.979f},{3.944f,.018f,.153f},Safety,yellow);
        box({s*1.941f,.009f,0},{.083f,.016f,4.316f},Paint,yellow);
        box({s*1.439f,3.092f,0},{.302f,.109f,4.13f},Carbon,storm);
        box({s*1.439f,3.031f,0},{.233f,.021f,3.977f},Cool,lamp);
        box({s*1.925f,.159f,0},{.034f,.039f,4.133f},Warm,amber);
    }
    box({0,3.102f,0},{1.793f,.087f,1.571f},Titanium,steel);
    box({0,3.053f,0},{1.664f,.039f,1.465f},Grate,storm);
    box({0,3.496f,0},{4.27f,.184f,.544f},Titanium,industrial);
    for(int i=-2;i<=2;i++)line({.376f,3.543f,.103f*i},{.376f,3.777f,.103f*i},.039f,Chrome,steel,8,true);
}
void Builder::door(bool landing){
    box({0,1.329f,0},{1.197f,2.674f,.089f},Titanium,landing?aluminium:steel);
    for(float s:signs){
        vec3 edge(.528f*s,1.358f,0);
        box(edge,{.094f,2.613f,.096f},Rubber,storm);
        for(float d:signs){
            box(edge+Z*(d*.055f),{.029f,2.473f,.022f},Chrome,steel);
            vec3 panel(0,s*.566f+1.372f,.049f*d);
            box(panel,{.842f,.924f,.018f},ServicePanel,landing?cement:industrial);
            plate(panel+Z*(d*.011f),X*(.827f*d),up*.907f,
                  finish(14,landing?1:s>0?3:4,EnamelPanel),vec3(.961f),Z*d);
            for(float k:signs){
                vec3 bolt=panel+X*(.354f*k)+up*(.377f*s);
                line(bolt,bolt+Z*(d*.016f),.018f,Satin,storm,8,true);
            }
            box({0,.229f,d*.054f},{.996f,.137f,.022f},Safety,yellow);
        }
    }
}
void Builder::balance(){
    // Counterweight frame travels opposite to the passenger car.
    for(float s:signs){
        box({2.462f,1.486f,.775f*s},{.291f,3.321f,.137f},Paint,yellow);
        box({2.462f,1.486f+1.536f*s,0},{.282f,.146f,1.548f},Titanium,storm);
    }
    for(int j=0;j<12;j++)
        box({2.461f,.179f+j*.223f,0},{.232f,.208f,1.381f},j==6?int(Safety):int(Satin),j==6?yellow:storm);
}
void Builder::traction(){
    // Local rotation around the axle at (1.416,60.453,0).
    for(int j=-2;j<=2;j++)ring({0,0,.103f*j},Z,1.039f,.056f,Chrome,steel,40,7);
    for(int j=0;j<9;j++){
        vec3 p(cos(j*tau/9),sin(j*tau/9),0);
        strip(p*.116f,p*.996f,.381f,.106f,Paint,yellow,Z);
    }
    line(-Z*.293f,Z*.293f,.257f,Titanium,graphite,18,true);
}
} // namespace isle::lab
