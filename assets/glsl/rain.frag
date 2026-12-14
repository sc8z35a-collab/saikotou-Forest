in vec2 vUv;
in float vPower;
uniform float uDay;
out vec4 outColor;
void main(){
    float a=vPower*(1.-abs(vUv.x))*(1.-4.*vUv.y*vUv.y);
    vec3 color=mix(vec3(.24,.32,.38),vec3(.77,.84,.88),uDay);
    outColor=vec4(color*a,a);
}
