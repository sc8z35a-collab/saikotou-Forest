in vec2 vUv;
out vec4 outColor;
uniform sampler2D uScene,uSceneDepth,uNoise;
uniform vec2 uPixel,uDepth;
uniform vec3 uSunScreen;
uniform vec4 uStatus;
uniform vec3 uEye,uFront,uRight,uTop,uLens;
uniform float uNow,uStorm,uLetter;
uniform int uQuality;
float sat(float f){return clamp(f,0.,1.);}
float luma(vec3 c){return dot(c,vec3(.239,.64,.121));}
float zAt(vec2 uv){return uDepth.x/max(.000001,1.-uDepth.y*texture(uSceneDepth,uv).r);}
float random(vec2 p){return fract(52.982*fract(dot(p,vec2(.06711,.005837))));}
// Integrate drifting pockets of mist between the lens and the terrain.
// The cloud field is anchored in metres, so peaks pierce it as the camera pans.
float valleyMist(vec3 ray,float depth){
    if(ray.y>-.035)return 0.;
    float sum=0.;
    for(int i=0;i<8;i++){
        float h=69.+float(i)*13.;
        float t=(h-uEye.y)/ray.y;
        if(t>depth+54.||t<0.)continue;
        vec2 p=uEye.xz+ray.xz*t;
        vec2 a=(p-vec2(-93,375))/vec2(329.,213.);
        vec2 b=(p-vec2(100,-343))/vec2(440.,242.);
        float inside=1.-smoothstep(.10,1.18,min(dot(a,a),dot(b,b)));
        if(inside<=0.)continue;
        vec2 v=p*.00113+vec2(-.0017,.0003)*uNow+h*vec2(.00053,.00026);
        vec3 n=textureLod(uNoise,v,0.).rgb;
        float billow=smoothstep(.27,.82,.57*n.b+.32*n.r+.11*n.g);
        float height=1.-smoothstep(.16,1.,abs(h-114.-34.*(n.b-.5))/57.);
        sum+=billow*inside*height*smoothstep(-36.,34.,depth-t);
    }
    return min(.62,1.-exp(-.205*sum));
}
vec3 focusBlur(vec2 p,vec3 col,float depth,float target,float seed){
    float coc=clamp(abs(1.-target/max(.1,depth))-.22,0.,1.);
    float radius=coc*uLens.z*.0054;
    if(radius<uPixel.y*.7)return col;
    float angle=6.2831853*seed;
    vec2 a=vec2(cos(angle),sin(angle));
    float total=1.;
    for(int i=0;i<10;i++){
        vec2 offs=a*vec2(uPixel.x/uPixel.y,1.)*sqrt((.5+float(i))*.10)*radius;
        float dz=zAt(p+offs);
        float weight=depth<target?.90:smoothstep(.73,1.22,dz/target);
        col+=textureLod(uScene,p+offs,0.).rgb*weight;
        total+=weight;
        a=mat2(-.737,.675,-.675,-.737)*a;
    }
    return col/total;
}
vec3 edgeAA(vec2 p,vec3 color){
    vec3 n=texture(uScene,p+vec2(0.,uPixel.y)).rgb;
    vec3 s=texture(uScene,p-vec2(0.,uPixel.y)).rgb;
    vec3 e=texture(uScene,p+vec2(uPixel.x,0.)).rgb;
    vec3 w=texture(uScene,p-vec2(uPixel.x,0.)).rgb;
    float center=luma(color);
    vec4 lum=vec4(luma(n),luma(s),luma(e),luma(w));
    float hi=max(max(lum.x,lum.y),max(lum.z,lum.w));
    float lo=min(min(lum.x,lum.y),min(lum.z,lum.w));
    float contrast=max(hi,center)-min(lo,center);
    vec3 avg=.25*(n+s+e+w);
    if(contrast<.115)return color+(color-avg)*.27;
    vec2 v=vec2(lum.x-lum.y,lum.w-lum.z);
    v=normalize(v+.0001)*uPixel*.68;
    vec3 smoothCol=.5*(texture(uScene,p+v).rgb+texture(uScene,p-v).rgb);
    return mix(mix(color,smoothCol,.48),avg,.21);
}
void main(){
    vec2 uv=vUv;
    float time=uNow;
    float wet=uStatus.y;
    float pain=uStatus.w;
    vec2 lens=uv-.5;
    float vign=dot(lens,lens);
    if(wet>.015){
        vec4 drop=texture(uNoise,uv*vec2(.88,.55)+vec2(0.,time*.048));
        uv+=.021*wet*(drop.rg-.5)*smoothstep(.47,.81,drop.a);
    }
    vec3 c=texture(uScene,uv).rgb;
    c=edgeAA(uv,c);
    float z=zAt(uv);
    float rnd=random(gl_FragCoord.xy);
    if(uLens.x>.5&&uQuality>0){
        vec2 screen=2.*uv-1.;
        vec3 ray=uFront+screen.x*uRight+screen.y*uTop;
        c=mix(c,vec3(.87,.914,.93),valleyMist(ray,z));
    }else if(uLens.y>.01)c=focusBlur(uv,c,z,uLens.y,rnd);
    if(uQuality>0&&z<49.){
        float radius=clamp(.032/z,3.*uPixel.y,18.*uPixel.y);
        vec2 a=vec2(cos(6.283*rnd),sin(6.283*rnd));
        float oc=0.;
        for(int i=0;i<6;i++){
            vec2 v=a*vec2(uPixel.x/uPixel.y,1.)*radius*(.44+.22*float(i));
            float dz=z-zAt(uv+v);
            oc+=smoothstep(.028,.115,dz)*(1.-smoothstep(.12,1.21,dz));
            a=mat2(-.737,.675,-.675,-.737)*a;
        }
        c*=1.-oc*.060*(1.-smoothstep(22.,49.,z));
    }
    if(uQuality>0&&uSunScreen.z>0.){
        vec2 sun=uSunScreen.xy;
        vec2 ray=(sun-uv)*.042;
        vec2 p=uv+ray*rnd;
        float rays=0.;
        for(int i=0;i<9;i++){
            rays+=smoothstep(65.,425.,zAt(p));
            p+=ray;
        }
        c+=vec3(.065,.058,.044)*rays/9.*uSunScreen.z*exp(-5.9*dot(uv-sun,uv-sun));
    }
    if(uStorm>.32){
        vec2 q=vec2(uv.x-uv.y*.109,uv.y)*vec2(4.1,.36)+time*vec2(.08,.93);
        float drops=smoothstep(.86,.99,texture(uNoise,q).r)+.51*smoothstep(.86,.99,texture(uNoise,q*1.68+time*.42).g);
        c+=vec3(.51,.56,.61)*drops*(uStorm-.31)*.48;
    }
    c=mix(c,vec3(luma(c)),.073);
    c=(c-.417)*1.047+.417;
    c+=vec3(.022,.012,-.009)*smoothstep(.52,.91,c.r);
    c+=vec3(-.006,.004,.009)*(1.-smoothstep(.18,.68,c.g));
    c*=1.-vign*(.271+.054*uLens.z);
    c=mix(c,c*vec3(.63,.84,1.08)+vec3(.045,.075,.12),sat(uStatus.z*vign*2.6));
    c=mix(c,c*vec3(.75,.34,.29)+vec3(.13,.021,.014),sat(pain*vign*(1.75+.34*sin(time*4.8))));
    c+=(rnd-.5)*.011;
    c*=smoothstep(uLetter,uLetter+.002,min(vUv.y,1.-vUv.y));
    outColor=vec4(clamp(c,0.,1.)*(1.-uStatus.x),1.);
}
