layout(location=0) in vec3 pos;
layout(location=4) in vec4 origin;
layout(location=5) in vec4 scales;
uniform vec3 uEye;
uniform mat4 uVP;
uniform float uNow,uStorm,uAerial;
uniform usampler2D uHeight;
out vec3 vP;
out float vDepth;
out float vWave;
flat out float vLake;
float depthAt(ivec2 q){
    q=clamp(q,ivec2(0),ivec2(1152,2944));
    return float(texelFetch(uHeight,q,0).r)*.005-64.;
}
float floorAt(vec2 p){
    vec2 v=p+vec2(576,1472);ivec2 c=ivec2(floor(v));vec2 b=fract(v);
    return mix(mix(depthAt(c),depthAt(c+ivec2(1,0)),b.x),
               mix(depthAt(c+ivec2(0,1)),depthAt(c+ivec2(1,1)),b.x),b.y);
}
void main(){
    vLake=scales.w;
    vec3 p=origin.xyz+vec3(pos.x*scales.x,0.,pos.z*scales.z);
    float h=floorAt(p.xz);
    float depth=p.y-h;
    float t=uNow;
    float a=dot(p.xz,vec2(.16,.72))+t*1.52;
    float b=dot(p.xz,vec2(-.42,.49))+t*1.085;
    float c=dot(p.xz,vec2(.26,.145))+t*.86;
    vWave=(.41*sin(a)+.31*sin(b)+.69*sin(c))*(1.-smoothstep(34.,190.,distance(uEye,p)));
    p.y+=mix(.061+.37*smoothstep(.02,4.,depth),.011,vLake)*(1.+.58*uStorm)*vWave;
    vP=p;vDepth=p.y-h;
    gl_Position=uVP*vec4(p,1.);
}
