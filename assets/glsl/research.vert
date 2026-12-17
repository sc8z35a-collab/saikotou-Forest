uniform vec3 uClipAnchor;
layout(location=0) in vec3 pos;
layout(location=1) in vec3 normal;
layout(location=2) in vec3 uv;
layout(location=3) in vec4 tint;
layout(location=4) in vec4 origin;
layout(location=5) in vec4 scales;
layout(location=6) in vec2 patchUV;
out vec2 vPatch;
uniform mat4 uVP;
uniform float uNow,uRoll,uStorm,uSway;
out vec3 vP,vN,vTex,vTint,vLocal;
out float vAccess;
flat out vec2 vAxis;
flat out float vNumber;
void main(){
    float a=origin.w;
    vAxis=vec2(cos(a),sin(a));
    mat2 rot=mat2(vAxis,vec2(-vAxis.y,vAxis.x));
    float k=uRoll;
    if(uSway>.5){
        float s=dot(origin.xz,vec2(.16,.72))+uNow*1.52;
        float w=dot(origin.xz,vec2(-.42,.49))+uNow*1.085;
        k=(.020*cos(s)+.038*cos(w))*(.74+.91*uStorm);
    }
    mat2 roll=mat2(cos(k),sin(k),-sin(k),cos(k));
    vec3 p=pos*scales.xyz;
    vec3 n=normal/scales.xyz;
    p.xy=roll*p.xy;
    n.xy=roll*n.xy;
    vLocal=pos;
    vPatch=patchUV;
    p.xz=rot*p.xz;
    n.xz=rot*n.xz;
    vAccess=tint.a;
    vTint=tint.rgb*1.59375;
    vNumber=scales.w;
    vP=p+origin.xyz;vN=normalize(n);vTex=uv;
    gl_Position=uVP*vec4(vP-uClipAnchor,1.);
}
