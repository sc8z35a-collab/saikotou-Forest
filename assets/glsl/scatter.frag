// Average the full footprint of a quarter-resolution pixel. Integrating
// before blurring keeps thin strips of fluorescent light temporally stable.
uniform sampler2D uScene;
uniform vec2 uPitch;
in vec2 vUv;
out vec4 outColor;
void main(){
    vec3 sum=vec3(0.);
    for(int j=0;j<4;j++)for(int i=0;i<4;i++){
        vec3 c=textureLod(uScene,vUv+uPitch*(vec2(float(i),float(j))-1.5),0.).rgb;
        float y=dot(c,vec3(.237,.648,.115));
        float amount=smoothstep(.732,.961,y+.062*max(c.r,c.b));
        sum+=c*c*amount;
    }
    outColor=vec4(sum*.0625,1.);
}
