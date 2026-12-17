uniform vec3 uClipAnchor;
uniform mat4 uVP;
uniform vec3 uEye,uRight;
uniform vec4 uRoof[18],uAxes[18];
uniform int uCount;
uniform float uNow,uStorm,uPixel;
out vec2 vUv;
out float vPower;
vec3 seed(float i){
    vec3 p=fract((i+1.)*vec3(.1071,.11369,.09733));
    p+=dot(p,p.yzx+19.19);
    return fract((p.xxy+p.yzz)*p.zyx);
}
void main(){
    const vec2 points[6]=vec2[6](vec2(-1.,-.5),vec2(1.,-.5),vec2(1.,.5),
                                vec2(1.,.5),vec2(-1.,.5),vec2(-1.,-.5));
    vUv=points[gl_VertexID];
    vec3 k=seed(float(gl_InstanceID));
    vec3 dir=vec3(.14+.18*uStorm,-1.,-.097);
    vec3 span=vec3(32.,17.,32.);
    vec3 ref=uEye-span*.5;
    vec3 p=ref+mod(k*span+dir*(uNow*(8.87+2.27*k.z))-ref,span);
    vec3 view=uEye-p;
    float d=length(view);
    bool hidden=d<.22;
    for(int i=0;i<18;i++){
        if(i>=uCount)break;
        vec4 r=uRoof[i],a=uAxes[i];
        vec3 v=p-r.xyz;
        vec2 q=mat2(a.x,-a.y,a.y,a.x)*v.xz;
        if(r.w< -1.){
            vec2 hole=(q+.2)/vec2(3.9,2.15);
            if(v.y<0.&&length((q-vec2(2.2,0.))/a.zw)<1.&&(length(hole)>1.||v.y< -2.979))hidden=true;
        }else if(v.y<r.w*q.y+.21&&all(lessThan(abs(q),a.zw)))hidden=true;
    }
    if(hidden){
        vPower=0.;gl_Position=vec4(2.,2.,2.,1.);return;
    }
    float len=mix(.136,.435,k.x)*(.56+.54*uStorm);
    vec3 side=normalize(cross(dir,view)+.0001*uRight);
    float width=max(.0037,d*uPixel*.76);
    vPower=smoothstep(.20,1.,d)*(1.-smoothstep(10.,18.,d));
    vPower*=.48*min(1.,.0068/width)*(.62+.38*k.y)*smoothstep(.32,.81,uStorm);
    p+=dir*len*vUv.y+side*width*vUv.x;
    gl_Position=uVP*vec4(p-uClipAnchor,1.);
}
