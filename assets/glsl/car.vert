uniform vec3 uClipAnchor;
layout(location=0) in vec3 pos;
layout(location=1) in vec3 normal;
layout(location=2) in vec3 uv;
layout(location=3) in vec4 tint;
uniform mat4 uVP,uModel;
out vec3 vP,vN,vTint,vTex;
void main(){
    vec4 p=uModel*vec4(pos,1.);
    vP=p.xyz;
    vN=mat3(uModel)*normal;
    vTint=tint.rgb*1.59375;
    vTex=uv;
    gl_Position=uVP*vec4(p.xyz-uClipAnchor,1.);
}
