#include "tower.hpp"

namespace isle::yard {
void Tower::flank(float sx,float sz,bool bed){
    // Side bay beyond ST1 or ST2. A clear gallery wraps the inner
    // column, connects the wet zone and opens into a private bedroom.
    float a=sz>0?0:pi;
    auto x=[&](float u){return sx*u;};
    auto z=[&](float v){return sz*v;};
    if(bed){
        front(z(2.726f),x(5.693f),x(10.949f),x(6.963f),1.035f);
        front(z(.763f),x(5.682f),x(10.94f),x(6.895f),1.01f);
        side(x(7.692f),z(.754f),z(2.716f),z(1.686f));
        place(Wetroom,x(9.954f),z(1.742f),sx*.5f*pi);
        box({x(8.384f),y+.473f,z(1.111f)},{1.214f,.926f,.547f},finish(5,1),white,true);
        faucet({x(8.372f),y+.942f,z(1.119f)},.478f,.343f);
        place(Dresser,x(6.17f),z(-1.085f),-sx*.5f*pi);
        if(f==13&&sx>0){
            place(Study,9.971f,z(-.947f),pi*.5f);
            place(OpenShelf,8.471f,z(-2.328f),a);
            place(SoftChair,8.124f,z(-.12f),pi);
        }else if(f==13){
            for(int k=0;k<3;k++){
                vec3 p(-9.842f+k*.659f,y,-1.211f);
                for(float s:signs)line(p+Z*.47f*s,p+up*1.681f,.021f,Walnut,pine);
                picture(p+up*1.041f,Z,.557f,.876f,k);
            }
            place(SoftChair,-8.626f,.019f,pi);
        }else place(Unit((f+int(sx+1))%3),x(8.881f),z(-1.295f),a+pi);
        light(x(7.611f),z(-.66f));
        light(x(8.592f),z(1.649f));
    }else{
        side(x(7.58f),z(2.737f),z(4.08f),z(3.428f),.978f);
        vec3 top(x(8.648f),y+.889f,z(3.026f));
        box(top-up*.448f,{1.873f,.896f,.434f},finish(0,6),white,true);
        faucet(top+up*.016f,.421f,.288f);
        box({x(9.979f),y+.209f,z(3.48f)},{1.013f,.415f,.874f},finish(5,3),white,true);
        box({x(9.984f),y+.444f,z(3.47f)},{.962f,.034f,.814f},Pool,glassBlue);
        light(x(9.022f),z(3.435f));
    }
}
void Tower::compact(float sx,float sz,bool hasWing,bool inner){
    // A mirrored pair shares the floor's central fire wall. Width of
    // the flexible bedroom changes between studio, den and two-bed plans.
    float a=sz>0?0:pi;
    auto x=[&](float u){return sx*u;};
    auto z=[&](float v){return sz*v;};
    float split=inner?4.152f+.084f*(f%4):6.795f;
    side(x(3.472f),z(2.713f),z(4.086f),z(3.439f),1.049f,finish(0,2));
    unitDoor(x(3.472f),z(3.439f),-X*sx);
    front(z(4.099f),0,x(10.954f),x(5.221f),1.097f);
    side(x(split),z(4.101f),z(8.221f),z(5.163f));
    float kitchen=inner?7.449f:3.24f;
    float sofa=inner?9.016f:2.148f;
    float table=inner?5.957f:5.141f;
    float sleeper=inner?1.737f:9.07f;
    bool den=(f==7&&sx<0&&sz<0)||(f==12&&sx>0)||(f==13&&sx<0);
    place((f+int(sx*sz))%3?KitchenPale:KitchenSmoked,x(kitchen),z(4.546f),a);
    place(Unit(SofaMist+(f+(sx>0)+(sz>0))%3),x(sofa),z(7.04f),a+pi);
    place(RoundTable,x(table),z(6.827f),a);
    place(Gallery,x(inner?9.873f:1.113f),z(4.179f),a);
    if(den){
        place(Study,x(1.69f),z(4.624f),a);
        place(Daybed,x(1.624f),z(7.009f),a);
    }else{
        place(f%3==0?Single:Daybed,x(sleeper),z(6.496f),(inner?sx:-sx)*.5f*pi);
        place(Dresser,x(inner?1.414f:9.049f),z(4.527f),a);
    }
    light(x(3.991f),z(3.448f));light(x(sleeper),z(5.27f));
    light(x(sofa),z(5.613f));light(x(table),z(5.013f));
    if(hasWing)flank(sx,sz,true);
    else flank(sx,sz,false);
}
void Tower::northern(){
    // Wide 2/3 LDK across the north face. The east wing divides for
    // the larger family units. A full cross passage runs behind the wet bar.
    side(-5.531f,-8.297f,-2.693f,-3.453f,1.094f);
    side(-2.173f,-7.122f,-4.074f,-4.994f);
    side(6.034f,-8.239f,-2.746f,-4.992f,1.128f);
    front(-4.109f,-5.527f,6.037f,3.724f,1.121f,finish(0,2));
    unitDoor(3.724f,-4.109f,Z);
    for(float s:signs)front(-2.672f,s*5.639f,s*10.936f);
    place(Unit(f%3),-8.998f,-5.972f,.5f*pi);
    place(Dresser,-6.171f,-7.141f,.5f*pi);
    place(SoftChair,-7.443f,-4.193f,pi);
    place(BathDeep,-4.25f,-7.028f);
    place(WetVanity,-2.978f,-5.929f,.5f*pi);
    place(Wetroom,-4.374f,-5.226f,-.5f*pi);
    place(KitchenBar,1.351f,-4.664f,pi);
    place(Unit(SofaMist+(f%3)),-.242f,-7.393f);
    place(RoundTable,4.358f,-6.842f);
    if(f==5||f==9||f==13){
        front(-5.616f,6.055f,10.911f,7.046f);
        place(Single,9.128f,-6.892f,-.5f*pi);
        if(f==13)place(Study,9.956f,-4.332f,.5f*pi);
        else place(Single,9.109f,-4.209f,-.5f*pi);
        place(OpenShelf,6.394f,-6.942f,-.5f*pi);
    }else{
        place(Daybed,9.07f,-5.677f,-.5f*pi);
        place(Study,7.319f,-7.172f);
        place(Console,8.014f,-3.397f,pi);
    }
    for(float x:{-8.f,-3.621f,-.783f,3.936f,7.826f})light(x,-5.462f);
}
void Tower::grand(float s){
    float a=s>0?0.f:pi;
    auto z=[&](float v){return v*s;};
    // 12F & 14/17F, through living / dining bays with a return hall
    // into the principal bedroom occupying one of the lateral bays.
    float wing=-s;
    side(3.506f*wing,z(2.745f),z(4.074f),z(3.428f),1.03f,finish(0,3));
    unitDoor(wing*3.506f,z(3.428f),-X*wing);
    front(z(4.103f),-10.951f,10.951f,wing*3.161f,1.42f);
    side(-5.508f,z(4.081f),z(8.238f),z(5.061f));
    side(5.901f,z(4.081f),z(8.238f),z(5.054f));
    flank(wing,s,true);
    if(f==12){
        side(3.456f,2.716f,4.097f,3.417f);
        place(Dresser,5.262f,3.268f,pi*.5f);
    }else{
        side(-wing*3.652f,z(2.728f),z(4.072f));
        place(f==17&&s>0?Showcase:OpenShelf,-wing*7.765f,z(3.712f),a+pi);
    }
    place(KitchenBar,s*1.581f,z(4.604f),a);
    place(SofaMist,-2.421f,z(7.009f),a+pi);
    place(LongTable,3.126f,z(6.736f),a);
    if(f==17&&s>0){
        place(ScreenSet,-9.856f,6.056f,-pi*.5f);
        place(SofaEarth,-6.461f,6.711f,pi*.5f);
        place(SoftChair,-8.321f,5.427f,pi*.5f);
        box({-8.381f,y+.009f,6.139f},{5.529f,.018f,3.994f},Carpet,graf);
    }else{
        place(DoubleCocoa,-8.903f,z(6.369f),.5f*pi);
        place(Dresser,-6.009f,z(6.968f),.5f*pi);
        place(Gallery,-7.732f,z(4.168f),a);
    }
    place(Daybed,9.095f,z(6.265f),-.5f*pi);
    if(f==17&&s<0)place(OpenShelf,7.464f,z(4.351f),a);
    else place(Study,7.737f,z(4.558f),a);
    for(float x:{-8.135f,-3.818f,.15f,4.843f,8.405f})light(x,z(5.779f));
}
void Tower::suite(float sx){
    // The stacked east and west suites run from the south face around
    // the side of the core to a separate north-facing master bedroom.
    float s=-sx,a=s>0?0:pi;
    auto x=[&](float u){return sx*u;};
    auto z=[&](float v){return s*v;};
    side(x(3.451f),z(2.703f),z(4.1f),z(3.399f),1.07f,finish(0,0));
    unitDoor(x(3.451f),z(3.399f),-sx*X);
    front(z(4.086f),0,x(10.948f),x(5.92f),1.218f);
    side(x(3.816f),z(-4.063f),z(-2.716f));
    side(x(5.421f),z(-8.241f),z(-4.048f));
    side(x(7.512f),z(-3.164f),z(1.14f),z(-.811f),1.05f);
    side(x(7.512f),z(1.14f),z(4.056f),z(1.929f),1.01f);
    front(z(-3.192f),x(5.684f),x(10.933f),x(6.873f));
    front(z(1.142f),x(7.484f),x(10.942f));
    place(Unit(f%3),x(8.987f),z(-5.837f),-sx*.5f*pi);
    place(Dresser,x(6.227f),z(-6.741f),-sx*.5f*pi);
    place(f==16&&sx>0?TeaBed:Single,x(9.237f),z(-.994f),-sx*.5f*pi);
    place(Wetroom,x(9.931f),z(2.441f),sx*.5f*pi);
    place(WetVanity,x(8.428f),z(3.228f),a+pi);
    place(KitchenBar,x(2.271f),z(4.623f),a);
    place(SofaLeaf,x(7.641f),z(7.028f),a+pi);
    place(LongTable,x(3.671f),z(6.719f),a);
    side(.001f,z(4.087f),z(8.236f),z(5.238f));
    front(z(4.096f),0,-sx*5.412f);
    place(Single,-sx*3.725f,z(6.287f),sx*.5f*pi);
    place(Study,-sx*1.534f,z(4.533f),a);
    if(f==16&&sx<0)place(Showcase,x(9.76f),z(4.408f),a);
    else place(Console,x(9.535f),z(4.497f),a);
    for(float u:{-2.371f,2.044f,6.128f,8.379f})light(x(u),z(6.024f));
    for(float v:{-5.711f,-1.901f,1.673f})light(x(6.754f),z(v));
}
void Tower::apartments(){
    if(f==15||f==16){
        suite(-1);suite(1);
    }else if(f==11){
        // This floor has two long side homes plus a north studio.
        for(float s:signs){
            auto x=[&](float u){return s*u;};
            compact(s,1,false,s<0);
            // Convert the central bay into a connected gallery.
            front(2.712f,x(5.59f),x(10.942f),x(6.992f));
            front(-3.106f,x(5.683f),x(10.972f),x(6.771f));
            side(x(5.503f),-8.221f,-2.703f);
            side(x(7.371f),-3.121f,2.686f,.361f);
            front(1.04f,x(7.361f),x(10.969f));
            place(DoublePine,x(9.001f),-5.91f,-s*pi*.5f);
            place(Dresser,x(6.227f),-6.995f,-s*pi*.5f);
            place(Single,x(8.85f),-1.263f,-s*pi*.5f);
            place(Wetroom,x(9.78f),1.901f,s*pi*.5f);
            light(x(6.739f),-.491f);light(x(8.552f),-5.131f);
        }
        side(0,4.109f,8.256f);
        front(-4.067f,-5.475f,5.481f,1.116f,1.061f,finish(0,2));
        unitDoor(1.116f,-4.067f,Z);
        side(-.094f,-8.261f,-4.087f,-5.095f);
        place(Daybed,-3.913f,-6.507f,.5f*pi);
        place(Wetroom,-1.657f,-7.215f);
        place(KitchenSmoked,3.677f,-4.583f,pi);
        place(Loveseat,1.562f,-7.562f);
        place(Study,4.291f,-7.568f);
        light(-1.678f,-5.311f);light(3.022f,-6.451f);
    }else if(f==14||f==17){
        grand(1);grand(-1);
    }else{
        if(f==12)grand(1);
        else{
            compact(-1,1,true);compact(1,1,homesOn[f]==3);
            side(0,4.126f,8.22f);
        }
        if(homesOn[f]==4||f==12){
            compact(-1,-1,false);
            compact(1,-1,true);
            side(0,-8.261f,-4.079f);
        }else northern();
    }
}
} // namespace isle::yard
