uniform vec3 uClipAnchor;
uniform mat4 uVP;
uniform vec3 uRight;
uniform vec4 uFire;
uniform float uNow;
out vec2 vUv;
flat out float vPhase,vIndex;
void main(){
    const vec2 points[6]=vec2[6](vec2(-1.,0.),vec2(1.,0.),vec2(1.,1.),
                                vec2(1.,1.),vec2(-1.,1.),vec2(-1.,0.));
    vUv=points[gl_VertexID];
    float i=float(gl_InstanceID);
    vIndex=i;
    vec3 p=uFire.xyz-vec3(0.,.45,0.);
    if(i<9.){
        float f=fract(uNow*.277-i/9.);
        vPhase=f;
        float radius=.29+.86*f;
        p+=vec3(.27*f*sin(i*1.34+uNow*.61)+.62*f*f,.51+2.65*f,-.37*f*f);
        p+=uRight*vUv.x*radius;
        p.y+=(vUv.y-.5)*2.*radius;
    }else{
        i-=9.;
        float a=i*2.4;
        vPhase=fract(.618*i);
        vec2 shift=vec2(cos(a),sin(a))*.145;
        p.xz+=shift;
        float h=(.32+vPhase*.36+.114*sin(uNow*6.7+a))*uFire.w;
        p+=uRight*vUv.x*.203;
        p.y+=vUv.y*h;
        p.x+=vUv.y*vUv.y*(.11*sin(uNow*4.+a)+.057);
    }
    gl_Position=uVP*vec4(p-uClipAnchor,1.);
}
