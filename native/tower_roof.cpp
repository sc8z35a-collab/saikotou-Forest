#include "tower.hpp"

namespace isle::yard {
void Tower::portico(){
    floor(-6.298f,6.298f,8.50f,11.748f,y,.258f,finish(5,2),white);
    floor(-5.672f,5.672f,11.748f,12.186f,.075f,.182f,stone,white);
    shelter(-5.45f,5.45f,8.468f,11.69f,y-.11f,y+3.46f);
    for(float s:signs){
        // Raked concrete reveals with timber lining, framing a faceted
        // point-fixed glass light in the sheltered drop-off canopy.
        vec3 bottom(4.569f*s,.128f,10.096f),top(5.074f*s,3.834f,10.096f);
        strip(bottom,top,.342f,3.198f,ivory,ivoryTone,X);
        strip(bottom-X*(s*.212f),top-X*(s*.212f),.079f,3.175f,finish(0,3),white,X);
        rail({4.47f*s,8.447f},{4.47f*s,11.69f},y,3.86f,.336f);
        window({1.042f*s,8.347f},{4.996f*s,8.347f},y+.012f,3.724f,1.263f,.058f,coal,true,s<0);
        vec3 trunk(8.161f*s,y,8.976f);
        box(trunk,{4.847f,.774f,.943f},finish(1,2),white,true);
        box(trunk+up*.395f,{4.66f,.021f,.79f},Satin,walnut*.49f);
        for(int i=-3;i<=3;i++)place(i%3?Fern:Citrus,trunk.x+.644f*i,trunk.z,0,.391f);
        for(float x:{3.369f,4.129f})box({s*x,3.572f,10.081f},{.083f,.041f,2.658f},Warm,amber);
        face({s*2.959f,3.655f,10.249f},{s*1.25f,3.645f,8.529f},{5.274f*s,3.781f,8.529f},
             {5.207f*s,3.668f,11.684f},ivory,snow,up);
        box({s*4.03f,3.789f,10.074f},{2.312f,.292f,3.246f},ivory,white);
    }
    box({0,3.773f,11.597f},{10.518f,.379f,.221f},ivory,ivoryTone);
    box({0,3.794f,8.636f},{10.39f,.286f,.278f},ivory,ivoryTone);
    std::array<vec3,4> v={vec3(-2.899f,3.841f,8.725f),{2.899f,3.841f,8.725f},
                          {2.899f,3.788f,11.509f},{-2.899f,3.788f,11.509f}};
    vec3 crown(0,4.179f,10.084f);
    for(int i=0;i<4;i++){
        vec3 a=v[i],b=v[(i+1)%4];
        strip(a,b,.079f,.065f,Chrome,steel);
        strip(a,crown,.062f,.051f,Titanium,steel);
        face(a,b,crown,crown,Clear,glassBlue,up);
        strip((a+b)*.5f,crown,.044f,.036f,Titanium,steel);
        sphere(a,vec3(.067f),Chrome,steel,8,4);
    }
    const vec3 drum(0,y,8.347f);
    // Four retracting wings parked in access mode with two curved
    // screens and a clear opening through both faces of the drum.
    for(float s:signs){
        for(int j=0;j<9;j++){
            auto point=[&](float a){return drum+vec3(s*cos(a),0,sin(a))*1.205f;};
            vec3 p=point(-.791f+j*.176f),q=point(-.791f+(j+1)*.176f);
            face(p,q,q+up*2.577f,p+up*2.577f,Clear,glassBlue,s*X);
            for(float h:{.033f,.942f,2.561f})
                strip(p+up*h,q+up*h,.039f,.043f,Titanium,steel);
            rail(plane(p),plane(q),y,2.735f,.072f);
        }
        for(float z:{-.46f,.46f}){
            vec3 p=drum+vec3(s*.858f,0,z);
            line(p,p+up*2.578f,.024f,Titanium,steel);
            plate(p+up*1.287f,Z*.774f,up*2.555f,Clear,glassBlue,s*X);
            handle(p+up*.973f,up,-s*X,.362f);
        }
    }
    line(drum+up*2.54f,drum+up*2.774f,1.317f,finish(3,1),white,48,true);
    ring(drum+up*2.533f,up,1.173f,.022f,Warm,amber,42,6);
    window({-1.051f,8.347f},{1.051f,8.347f},y+2.77f,3.719f,1.001f,.038f,coal);
    // North of the vestibule the lobby's floor and gallery communicate.
    // Close both ground-level mid-height recesses below the lowest pods.
    for(float s:signs){
        for(float zsign:signs){
            vec3 a(s*12.921f,.008f,zsign*1.57f),b(s*12.921f,4.338f,zsign*1.944f);
            strip(a-X*(s*.856f),b-X*(s*.856f),.286f,1.772f,ivory,white,Z);
            rail(plane(a),{s*11.152f,zsign*1.57f},0,4.35f,.252f);
        }
        box({s*11.932f,.215f,0},{1.356f,.429f,2.709f},finish(1,4),white,true);
        for(int k=-1;k<=1;k++)place(Citrus,s*11.94f,.791f*k,0,.283f);
    }
}
void Tower::top(){
    // Roof access: two stair heads and both elevator lobbies lead to
    // the same outside deck. The additional stair rises from level 19.
    constexpr float h=66.2f;
    wallX(-6.776f,-5.563f,4.245f,y,h-.23f,.223f,ivory,white);
    wallX(7.826f,-5.563f,2.526f,y,h-.23f,.223f,ivory,white);
    wallZ(-5.563f,-6.879f,7.949f,y,h-.23f,.217f,ivory,white);
    front(4.239f,-6.895f,5.814f,4.865f,1.354f,ivory);
    wallZ(2.553f,5.824f,7.914f,y,h-.23f,.136f,ivory,white);
    wallX(5.865f,2.546f,4.29f,y,h-.23f,.119f,ivory,white);
    // Three physical openings to the mechanical plant north of the core.
    box({.117f,y+2.859f,-1.164f},{4.902f,.372f,2.972f},finish(3,0),white);
    box({.117f,y+3.998f,-1.286f},{5.196f,1.974f,3.197f},ivory,white);
    for(float s:signs){
        box({s*4.58f,y+3.1f,-.02f},{2.241f,.357f,5.246f},finish(3,1),white);
        for(float sign:signs){
            line({s*10.557f,y,sign*7.913f},{s*10.557f,y+1.348f,sign*7.913f},.031f,Titanium,steel,7);
            sphere({s*10.557f,y+1.342f,sign*7.913f},vec3(.073f),Marker,clay,8,5);
        }
    }
    // Narrow horizontal vents below the parapet and a bronze overdoor cap.
    for(int k=0;k<9;k++){
        float x=-5.61f+k*1.073f;
        box({x,y+3.758f,4.328f},{.996f,.712f,.029f},Perforated,graf);
        for(int j=0;j<7;j++)box({x,y+3.471f+j*.095f,4.356f},{.989f,.038f,.061f},Titanium,steel);
    }
    box({4.839f,y+2.328f,4.547f},{1.991f,.144f,.702f},finish(3,1),white);
    box({4.841f,y+2.25f,4.63f},{1.234f,.027f,.107f},Warm,amber);
    // Structural shoulders above the glazed openings are closed.
    box({-.431f,h-.28f,3.498f},{12.879f,.56f,1.7f},ivory,ivoryTone);
    box({.488f,h-.28f,-1.52f},{14.919f,.56f,8.338f},ivory,ivoryTone);
    shelter(-6.895f,7.928f,-5.622f,2.644f,y-.103f,h);
    shelter(-6.895f,5.88f,2.63f,4.242f,y-.103f,h);
    // Open perimeter with extensions onto the top faces of the final pods.
    for(int side=0;side<4;side++){
        vec3 n=side==0?Z:side==1?-Z:side==2?X:-X;
        vec3 u=side<2?X:Z;
        float extent=side<2?11.2f:8.5f;
        auto p=up*y+n*(side<2?8.432f:11.133f);
        float last=-extent+.049f;
        for(int k=0;k<(side<2?4:3);k++)if(balcony(19,side,k)==2){
            float mid=5.4f*(k-(side<2?1.5f:1.f));
            float bound=mid-1.76f;
            handrail(p+u*(.5f*(last+bound)),u,n,bound-last,1.15f);
            last=mid+1.76f;
            auto c=p+u*mid+n*.923f;
            out->boxAxes(origin+c-up*.061f,u*3.564f,up*.121f,n*1.837f,finish(0,1),white);
            room.floor(plane(origin+c),abs(plane(u))*3.547f+abs(plane(n))*1.873f,origin.y+y);
            for(float s:signs)handrail(c+u*(s*1.753f),n,u*s,1.843f,1.15f);
            handrail(c+n*.912f,u,n,3.533f,1.15f);
            place(Lounge,c.x+u.x*.49f,c.z+u.z*.49f,atan(-n.x,n.z));
            place(Fern,c.x-u.x*1.187f,c.z-u.z*1.187f);
        }
        handrail(p+u*(.5f*(last+extent-.049f)),u,n,extent-.049f-last,1.15f);
    }
    for(float z:{2.702f,4.086f})handrail({8.038f,y,z},X,Z,4.174f);
    handrail({5.958f,y,3.42f},Z,X,1.347f);
    // R rescue mark, on the headhouse roof. Separate rings and strokes.
    vec3 c(0,h+.013f,-.769f);
    ring(c,up,3.493f,.051f,Gel,clay,64,4);
    auto mark=[&](vec2 a,vec2 b){strip(c+lift(a),c+lift(b),.019f,.305f,Gel,clay);};
    mark({-.81f,1.459f},{-.81f,-1.469f});mark({-.86f,-1.413f},{.394f,-1.413f});
    mark({.395f,-1.413f},{.892f,-.956f});mark({.892f,-.956f},{.892f,-.424f});
    mark({.894f,-.441f},{.391f,.01f});mark({.397f,.009f},{-.887f,.009f});
    mark({.122f,.004f},{1.127f,1.491f});
}
void Tower::roofPlant(){
    interior(false);
    for(int i=0;i<10;i++){
        vec3 p(-9.159f+2.021f*i,y+.419f,-6.956f);
        vec3 slope(0,-.16f,.987f),normal(0,.987f,.16f);
        solarPanel(p,X*1.792f,slope*1.59f,normal,7,9);
        for(float s:signs){
            vec3 q=p+X*(s*.642f);
            line(q-up*.415f,q,.042f,Titanium,steel);
            strip(q-slope*.705f-up*.054f,q+slope*.705f-up*.054f,.066f,.051f,Titanium,steel);
        }
        barrier(p,{1.776f,.579f,1.583f});
    }
    for(int i=0;i<6;i++){
        vec3 p(-5.408f+1.642f*i,y+.556f,-4.513f);
        soft(p,{1.327f,1.112f,1.217f},.079f,Enamel,flax,true);
        line(p+up*.554f,p+up*.645f,.473f,Perforated,ink,20,true);
        for(float r:{.137f,.214f,.273f,.352f,.426f,.467f})ring(p+up*.661f,up,r,.009f,Titanium,steel,19,4);
        for(int k=-5;k<=5;k++)box(p+vec3(0,k*.069f,.615f),{1.227f,.041f,.071f},Satin,graf);
        for(float s:signs)line(p+X*(s*.296f)+Z*.641f,p+X*(s*.296f)+Z*.641f-up*.531f,.026f,Copper,bronze);
    }
    box({5.896f,y+.671f,-4.476f},{2.899f,1.341f,1.472f},finish(8,3),white,true);
    for(float x:{4.779f,5.911f,7.049f})line({x,y+1.397f,-3.754f},{x,y+.071f,-3.754f},.036f,Chrome,chrome);
    for(float z:{-3.127f,1.046f,3.531f})for(float x:{-4.976f,0.f,4.769f})light(x,z,.304f);
    place(SofaMist,-2.132f,5.838f);dinner({1.621f,y,6.502f},pi*.5f,.917f,2.323f,6,false,0);
    place(SofaLeaf,-8.416f,3.419f,.5f*pi);place(Citrus,-7.796f,6.541f);
    for(int i=0;i<4;i++)place(Lounge,-9.676f,-4.019f+i*1.417f,.5f*pi);
}
} // namespace isle::yard
