// COMMON
in vec2 vUv;
out vec4 outColor;
uniform vec3 uFront,uRight,uTop;
void main(){
    vec2 q=2.*vUv-1.;
    outColor=vec4(skyColor(normalize(uFront+uRight*q.x+uTop*q.y)),1.);
}
