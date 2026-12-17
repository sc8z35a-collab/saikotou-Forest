#ifdef CUT
in vec3 vTex;
uniform sampler2DArray uLeaves;
#endif
void main(){
#ifdef CUT
    if(texture(uLeaves,vTex).a<.38)discard;
#endif
}
