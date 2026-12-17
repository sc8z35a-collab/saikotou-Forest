// COMMON
in vec3 vP,vN,vC,vTex,vLocal,vGlow;
uniform sampler2D uOrchard,uCanvas;
uniform int uWalker;
out vec4 outColor;
vec3 environment(vec3 r,float lod){
    vec2 uv=vec2(atan(r.z,r.x)/TAU+.5,clamp(.5-asin(clamp(r.y,-1.,1.))/3.141593,.018,.982)*.25);
    vec3 c=textureLod(uOrchard,uv,lod).rgb;
    float sky=smoothstep(.35,.76,c.b)*smoothstep(-.02,.21,r.y);
    c*=mix(vec3(.18,.245,.33),vec3(1.17,1.14,1.11),uDay)*(1.-.26*uStorm);
    return mix(c,skyColor(r),sky*.91);
}
// Object space cells keep the small gold lenticels attached to moving shells.
vec3 seed(vec3 p){
    p=fract(p*vec3(.1031,.1030,.0973));
    p+=dot(p,p.yxz+33.33);
    return fract((p.xxy+p.yxx)*p.zyx);
}
void main(){
    int id=int(vTex.z+.5);
    vec3 p=vP,n=normalize(vN),v=normalize(uEye-p),c=vC;
    float dist=distance(uEye,p),ao=mix(.50,1.,smoothstep(.01,.25,vGlow.z));
    float grain=texture(uNoise,vec2(vLocal.x+vLocal.z*.6,vLocal.y+vLocal.z*.39)*4.2).b;
    float flecks=texture(uNoise,vTex.xy*vec2(3.,.25)).b;
    vec3 result;
    if(id>=8){
        int k=id-8;
        vec2 at=vec2(k%4,k/4);
        vec2 st=clamp(vTex.xy,.011,.989);
        vec3 surface=texture(uCanvas,(at+st)*.25,-.48).rgb;
        // Keep unprinted edges of the photographic turnarounds out of
        // the sidewalls where the curved surface is nearly tangent.
        if(k<4)surface=mix(surface,vec3(.255,.183,.143),smoothstep(.79,.96,min(surface.r,min(surface.g,surface.b))));
        float fabric=texture(uNoise,vTex.xy*vec2(1.03,.873)).b;
        if(k==10||k==11)surface=mix(surface,vec3(.29,.268,.237),.341);
        if(k==8)surface=min(surface,vec3(.51,.48,.41));
        c*=surface*(.943+.112*fabric);
        float gloss=k<4?.133:k==12?.273:.071;
        result=lit(p,n,c,ao,gloss,.0);
    }else if(id==5){
        float pulse=.91+.08*sin(uNow*2.53);
        result=c*vec3(.93,1.53,1.64)*pulse;
    }else if(id==6||id==7){
        if(id==6){
            vec2 st=vTex.xy;
            float main=abs(st.x-.5);
            float vein=abs(fract((st.y-.265*main)*12.)-.5);
            c*=.86+.27*grain+.14*(1.-smoothstep(.0,.065,vein))+.29*(1.-smoothstep(.003,.036,main));
        }
        result=lit(p,n,c,ao,.32,id==6?.38:0.);
    }else{
        bool red=id==0;
        float lacquer=0.;
        if(red&&uWalker==0){
            vec3 xyz=vLocal*144.;
            vec3 s=seed(floor(xyz));
            vec3 d=fract(xyz)-.24-s*.52;
            float r=length(d),blur=min(.19,fwidth(r))+.024;
            float size=.045+.155*s.x;
            float spot=(1.-smoothstep(size-blur,size+blur,r))*smoothstep(.06,.74,s.z);
            spot*=1.-smoothstep(1.1,3.9,dist);
            c*=.916+.156*grain;
            c=mix(c,vec3(.94,.691,.298),spot*.91);
            lacquer=spot;
        }
        float micro=red?.000085:.000033;
        vec3 px=dFdx(p),py=dFdy(p),sx=cross(py,n),sy=cross(n,px);
        float det=dot(px,sx);
        vec3 grad=sign(det)*(sx*dFdx(grain)+sy*dFdy(grain))/max(1.e-12,abs(det));
        n=normalize(n-grad*micro*(1.-smoothstep(1.3,3.1,dist)));
        float rough=(red?.24:id==1?.37:id==2?.263:id==3?.191:.58);
        rough+=(grain-.47)*.139-.055*uStorm;
        vec3 r=reflect(-v,n);
        float fresnel=pow(1.-sat(dot(n,v)),4.5);
        float metal=(red?.114:id==4?.014:id==1?.34:id==3?.79:.66);
        float reflection=mix(metal,.87,fresnel);
        vec3 diffuse=lit(p,n,c,ao,0.,0.);
        vec3 env=environment(r,max(.25,rough*5.6-.35))*sqrt(ao);
        env*=red?mix(vec3(1.),vec3(1.,.84,.65),lacquer):id==4?vec3(.8):(.18+.90*c);
        float h=sat(dot(normalize(v+uSun),n));
        float gloss=pow(h,mix(387.,52.,rough))*max(dot(n,uSun),0.)*shadeAt(p,n);
        vec3 clear=uDirect*gloss*(red?1.42:metal*2.38);
        vec3 l=mix(diffuse*diffuse,env*env,reflection)+clear;
        result=sqrt(max(vec3(0.),l))*(.961+.079*flecks);
    }
    float halo=exp(-vGlow.x*31.)+.92*exp(-vGlow.y*29.);
    if(uWalker!=3)result+=vec3(.027,.199,.204)*halo*(1.33-.57*uDay);
    outColor=vec4(atmosphere(p,result),1.);
}
