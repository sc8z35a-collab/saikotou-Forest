uniform vec3 uClipAnchor;
layout(location=0) in vec3 pos;
layout(location=1) in vec3 normal;
layout(location=2) in vec3 uv;
layout(location=3) in vec4 tint;
layout(location=4) in vec4 origin;
layout(location=5) in vec4 scales;
uniform mat4 uVP;
uniform vec3 uEye;
uniform float uNow,uStorm;
out vec3 vTex;
out vec3 vN;
out vec3 vP;
out vec3 vTint;
out float vDist;
void main(){
    float a=origin.w;
    mat2 rot=mat2(cos(a),sin(a),-sin(a),cos(a));
    vec3 p=pos*scales.xyz;
    p.xz=rot*p.xz;
    p+=origin.xyz;
    vec3 n=normal/scales.xyz;
    n.xz=rot*n.xz;
    if(tint.a>0.){
        // Share the wind deformation between the rachis, blade and cutout,
        // including the shadow pass. Stiff branches have zero flex.
        float power=tint.a*(.047+.19*uStorm);
        vec2 phase=p.xz*vec2(.53,.38)+p.y*.28;
        vec2 wave=sin(vec2(1.51,1.79)*uNow+phase)+.35*sin(phase*3.1+uNow*3.71);
        p.xz+=power*wave;
        p.y+=power*.35*wave.y;
        if(pos.y>4.8){
            float variation=sin(dot(origin.xz,vec2(.42,.35))+pos.x*.48+pos.z*.63);
            p.y+=variation*tint.a*min(1.,(pos.y-4.8)*.36)*.37;
        }
    }
    vTint=tint.rgb*1.59375*scales.w;
    vP=p;vN=normalize(n);vTex=uv;
    vDist=distance(p,uEye);
    gl_Position=uVP*vec4(p-uClipAnchor,1.);
}
