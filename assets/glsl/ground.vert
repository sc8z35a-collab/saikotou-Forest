layout(location=0) in vec3 pos;
layout(location=4) in vec4 origin;
layout(location=5) in vec4 scales;
uniform mat4 uVP;
uniform usampler2D uHeight;
out vec3 vP;
out vec3 vN;
float elev(ivec2 p){
    ivec2 q=clamp(p+ivec2(576,1472),ivec2(0),ivec2(1152,2944));
    return float(texelFetch(uHeight,q,0).r)*.005-64.;
}
void main(){
    ivec2 p=ivec2(origin.xz+pos.xz*scales.x);
    int s=int(scales.x);
    float h=elev(p);
    vN=normalize(vec3(elev(p-ivec2(s,0))-elev(p+ivec2(s,0)),2.*scales.x,
                        elev(p-ivec2(0,s))-elev(p+ivec2(0,s))));
    vP=vec3(float(p.x),h+pos.y*scales.x,float(p.y));
    gl_Position=uVP*vec4(vP,1.);
}
