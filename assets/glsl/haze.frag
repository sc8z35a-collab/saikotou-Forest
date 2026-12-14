uniform sampler2D uNoise;
uniform vec4 uFire;
uniform float uNow,uDay;
in vec2 vUv;
flat in float vPhase,vIndex;
out vec4 outColor;
void main(){
    vec2 p=vUv;
    vec2 uv=p*vec2(.09,.28)+vec2(vIndex*.318,-uNow*(vIndex<9.?.029:.47));
    vec3 n=texture(uNoise,uv).rgb;
    if(vIndex<9.){
        vec2 q=vec2(p.x,p.y*2.-1.);
        float a=(1.-smoothstep(.02,.87,dot(q,q)))*smoothstep(.03,.175,vPhase);
        a*=smoothstep(.21,.77,n.g+.21*(n.r-.5))*(1.-vPhase)*uFire.w*.174;
        vec3 c=mix(vec3(.51,.35,.20),vec3(.15,.178,.197)+.18*uDay,smoothstep(0.,.29,vPhase));
        outColor=vec4(c*a,a);
    }else{
        float side=abs(p.x+(n.g-.5)*p.y*.93);
        float shape=1.-length(vec2(side*1.02,p.y*1.16))+.36*(n.b-.49)+.26*(n.r-.5);
        float a=.62*smoothstep(0.,.57,shape)*smoothstep(.0,.165,p.y)*uFire.w;
        vec3 c=mix(vec3(1.56,.40,.061),vec3(1.67,1.29,.37),smoothstep(.18,.72,shape));
        outColor=vec4(c*a,a*.72);
    }
}
