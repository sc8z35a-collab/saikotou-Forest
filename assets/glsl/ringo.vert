uniform vec3 uClipAnchor;
layout(location=0) in vec3 pos;
layout(location=1) in vec3 normal;
layout(location=2) in vec3 uv;
layout(location=3) in vec4 tint;
uniform mat4 uJoints[18],uVP;
out vec3 vP,vN,vC,vTex,vLocal,vGlow;
void main(){
    mat4 m=uJoints[int(tint.a*255.+.5)];
    vP=(m*vec4(pos,1.)).xyz;
    vN=mat3(m)*normal;
    vLocal=pos;
    vTex=uv;
    vC=tint.rgb*1.59375;
    vec3 visor=(uJoints[2]*vec4(0.,-.018,-.123,1.)).xyz;
    vec3 core=(uJoints[1]*vec4(0.,.085,-.162,1.)).xyz;
    vGlow=vec3(length(vP-visor),length(vP-core),vP.y-uJoints[0][3].y+.842);
    gl_Position=uVP*vec4(vP-uClipAnchor,1.);
}
