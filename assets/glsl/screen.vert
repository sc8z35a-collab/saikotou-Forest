out vec2 vUv;
void main(){
    vec2 p=vec2(gl_VertexID==1?2.:0.,gl_VertexID==2?2.:0.);
    vUv=p;gl_Position=vec4(p*2.-1.,1.,1.);
}
