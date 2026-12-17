uniform vec3 uClipAnchor;
layout(location=0) in vec3 pos;
layout(location=4) in vec4 origin;
layout(location=5) in vec4 scales;
uniform vec3 uEye;
uniform mat4 uVP;
uniform float uNow,uStorm,uAerial;
// RELIEF
out vec3 vP;
out float vDepth;
out float vWave;
flat out float vLake;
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
    vec2 bay=max(abs(p.xz-vec2(226.,1362.))-vec2(61.,27.),vec2(0.));
    float offshore=smoothstep(0.,22.,length(bay));
    float height=mix(.026,(.061+.37*smoothstep(.02,4.,depth))*(1.+.58*uStorm),offshore);
    p.y+=mix(height,.011,vLake)*vWave;
    vP=p;vDepth=p.y-h;
    gl_Position=uVP*vec4(p-uClipAnchor,1.);
}
