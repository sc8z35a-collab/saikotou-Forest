#include "ringo.hpp"

namespace isle::ringo {
namespace {
constexpr vec3 X(1,0,0),Z(0,0,1);
mat3 spin(float a,vec3 axis){
    return mat3(rotate(mat4(1),a,axis));
}
mat3 yaw(float a){return spin(-a,up);}
mat3 pitch(float a){return spin(a,X);}
mat3 roll(float a){return spin(a,Z);}
mat3 alignDown(vec3 down,vec3 right){
    vec3 y=-safe(down),z=safe(cross(right,y),Z);
    return mat3(cross(y,z),y,z);
}
vec3 solve(vec3 a,vec3 d,float upper,float lower,vec3 pole){
    vec3 dir=safe(d-a,-up);
    float r=clamp(distance(a,d),.004f,upper+lower-.00004f);
    float along=(square(upper)-square(lower)+r*r)*.5f/r;
    return a+dir*along+safe(pole-dir*dot(pole,dir))*sqrt(max(.0f,upper*upper-along*along));
}
}

void articulate(Pose& pose,const State& s,const Island& island,float time,float wind,int who){
    float scale=stature[who];
    auto fit=[&](int part,vec3 p,mat3 r){
        mat4 m(r*scale);m[3]=vec4(s.feet+(p-s.feet)*scale,1);
        pose.joint[part]=m;
    };
    float stride=ramp(.011f,1.13f,s.pace);
    float wave=who!=Scout&&s.gesture>0?ramp(0,.62f,s.gesture)*ramp(2.83f,2.19f,s.gesture):0;
    float t=s.cycle,idle=sin(time*1.923f);
    mat3 base=yaw(s.yaw);
    // A 1.24 m stride. During stance the ankle moves backwards in local
    // space at ground speed. The return arc lifts the toe over the surface.
    vec3 feet[2],normal[2];
    float ground=0;
    for(int i=0;i<2;i++){
        float ph=fract(t/tau+.5f*i);
        float sign=i?-1.f:1.f;
        float back=ph<.5f?ph*2.f:1.f-ease(ph*2-1);
        float height=ph>.5f?square(sin(ph*tau))*.119f*stride:0;
        vec3 offset=vec3(sign*(.124f-.022f*stride),.088f+height,
                          stride*(back-.5f)*.62f+.016f);
        vec3 pos=s.feet+base*offset;
        vec2 foot=plane(s.feet+base*offset*scale);
        float level=clamp((island.land.at(foot)-s.feet.y)/scale,-.196f,.196f);
        normal[i]=island.land.normal(foot);
        feet[i]=pos+up*level;
        ground=min(ground,level);
    }
    float sway=.029f*stride*sin(t);
    float crouch=who==Scout?.126f+.20f*(1.f-stride)*(.5f+.5f*cos(time*1.32f)):0;
    vec3 hip=s.feet+base*vec3(sway,.84f+ground-.035f*stride*square(cos(t))-crouch,.13f*crouch);
    mat3 belt=base*yaw(stride*.106f*cos(t))*roll(.043f*stride*sin(t));
    fit(Hip,hip,belt);
    vec3 chest=hip+belt*vec3(0,.333f,-.009f);
    mat3 ribs=base*yaw(-.149f*stride*cos(t)+.126f*s.turn-.092f*wave)*
              pitch(-.027f-.054f*stride+.007f*idle-.83f*crouch)*roll(-.04f*stride*sin(t));
    fit(Chest,chest,ribs);
    vec3 skull=chest+ribs*vec3(0,.352f,-.007f);
    mat3 helmet=base*yaw(.737f*s.turn+.067f*sin(.881f*time))*pitch(-.021f+.015f*idle+.022f*stride*cos(t*2)-.067f*wave);
    fit(Head,skull,helmet);
    float breeze=(.042f+.158f*wind)*sin(time*3.16f)+stride*.061f*sin(t*2);
    fit(Leaf,skull+helmet*vec3(.001f,.112f,.001f),helmet*roll(breeze)*pitch(.102f*sin(time*2.33f)));
    for(int i=0;i<2;i++){
        float sign=i?-1.f:1.f;
        vec3 a=hip+belt*vec3(sign*.102f,0,0),d=feet[i];
        vec3 k=solve(a,d,.402f,.382f,-base[2]+base[0]*sign*.036f);
        fit(RightLeg+i,a,alignDown(k-a,base[0]));
        fit(RightShin+i,k,alignDown(d-k,base[0]));
        vec3 z=safe(cross(base[0],normal[i]),base[2]);
        mat3 sole(cross(normal[i],z),normal[i],z);
        fit(RightFoot+i,d,sole*yaw(sign*.048f)*pitch(min(0.f,sign*sin(t))*.19f*stride));

        float arm=-sign*stride*.44f*cos(t);
        vec3 shoulder=chest+ribs*vec3(sign*.213f,.131f,0);
        mat3 outer=ribs*roll(sign*(.085f+.031f*stride))*pitch(arm-.143f);
        vec3 elbow=shoulder-outer[1]*.27f;
        mat3 sleeve=outer*pitch(.298f+.174f*stride);
        vec3 wrist=elbow-sleeve[1]*.256f;
        mat3 hand=sleeve*yaw(sign*.145f)*roll(-.093f*sign);
        if(i==0&&wave>.001f){
            vec3 target=skull+helmet*vec3(.215f,-.087f,-.112f);
            target=mix(wrist,target,wave)+ribs*vec3(.114f,0,-.112f)*sin(wave*pi);
            // Keep the elbow outboard while the palm passes the forehead.
            elbow=solve(shoulder,target,.27f,.256f,ribs*(X+.17f*Z));
            outer=alignDown(elbow-shoulder,safe(mix(ribs[0],ribs[2],wave)));
            wrist=target;
            sleeve=alignDown(wrist-elbow,safe(mix(ribs[0],ribs[2],wave)));
            hand=alignDown(mix(-hand[1],helmet*vec3(-.846f,.531f,.024f),wave),
                           safe(mix(hand[0],helmet[2],wave)));
        }
        fit(RightArm+i,shoulder,outer);
        fit(RightSleeve+i,elbow,sleeve);
        fit(RightHand+i,wrist,hand);
        fit(RightVane+i,chest+ribs*vec3(sign*.112f,.194f,.095f),
            ribs*roll(-sign*(.421f+.029f*idle+.137f*wave))*pitch(.569f+.028f*stride*sin(t)));
    }
    pose.center=s.feet+(hip-s.feet)*scale;
    pose.visible=true;
}
} // namespace isle::ringo
