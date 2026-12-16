uniform vec3 uClipAnchor;
layout(location=0) in vec3 pos;
layout(location=4) in vec4 origin;
layout(location=5) in vec4 scales;
uniform mat4 uVP;
// RELIEF
out vec3 vP;
out vec3 vN;
float elev(ivec2 p){
    return heightSample(p+ivec2(576,1472));
}
void main(){
    ivec2 p=ivec2(origin.xz+pos.xz*scales.x);
    int s=int(scales.x);
    float h=elev(p);
    vN=normalize(vec3(elev(p-ivec2(s,0))-elev(p+ivec2(s,0)),2.*scales.x,
                        elev(p-ivec2(0,s))-elev(p+ivec2(0,s))));
    vP=vec3(float(p.x),h+pos.y*scales.x,float(p.y));
    gl_Position=uVP*vec4(vP-uClipAnchor,1.);
}
