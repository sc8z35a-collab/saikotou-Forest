// COMMON
in vec3 vP;
in vec3 vN;
out vec4 outColor;
uniform sampler2DArray uTiles,uNormal;
uniform sampler2D uSoil,uOcclusion;
uniform vec3 uHero;
uniform vec2 uShaft;
uniform vec4 uSkids,uSprig[7];
uniform int uSprigs;
uniform vec4 uTrace[12],uCarGround[4];
vec3 tile(vec2 p,float layer){return texture(uTiles,vec3(p,layer),-.31).rgb;}
void main(){
    vec3 p=vP;float d=distance(p,uEye);
    if(all(lessThan(abs(p.xz-uShaft),vec2(2.91,2.48))))discard;
    vec2 uv=(p.xz+vec2(576.5,1472.5))/vec2(1153.,2945.);
    vec4 soil=texture(uSoil,(p.xz+vec2(577.,1473.))/vec2(1154.,2946.));
    float occ=texture(uOcclusion,uv).r;
    vec3 n=normalize(vN);
    vec3 variation=texture(uNoise,p.xz*.017).rgb;
    vec2 shift=variation.rg-.5;
    vec2 t=p.xz+shift*.42;
    float speck=texture(uNoise,p.xz*.152).g;
    float grain=(speck-.5)*.53+(variation.b-.5)*1.85;
    float sand=1.-smoothstep(1.05,3.52,p.y+grain*1.82+1.72*(1.-soil.r));
    float trail=smoothstep(.17,.81,soil.g+.42*grain);
    float stone=max(1.-smoothstep(.63,.865,n.y+grain*.23),(1.-soil.r)*(1.-smoothstep(.43,4.37,p.y)));
    float patchy=smoothstep(-.33,.51,grain+variation.g-.39);
    // Blend two vertical rock projections on escarpments. Sampling a
    // horizontal chart here stretches a foliation line across a whole cliff.
    vec2 incline=vec2(p.x,-p.y)+shift*.143;
    // Broken basalt at the waterline, fine scree between the rocky headlands.
    float rockID=p.y<2.4?62.:5.;
    vec3 ridge=tile(incline*.264,rockID);
    if(n.y<.905){
        float a=sq(n.x)/(sq(n.x)+sq(n.z)+.0001);
        ridge=mix(ridge,tile((vec2(p.z,-p.y)+shift*.146)*.245,rockID),a);
        vec3 moss=tile((vec2(p.z-.83*p.x,p.y)+shift*.278)*.331,13.);
        ridge=mix(ridge,moss,.43*smoothstep(.42,.88,variation.b+.218*grain));
    }
    vec3 rock=mix(ridge,tile(t*.31,4.),smoothstep(.47,.91,n.y));
    vec3 bed=mix(tile(t*.365,2.),tile(t*.26,3.),patchy*.81);
    float highland=smoothstep(43.,108.,p.y)+smoothstep(220.,1110.,-p.z);
    float duff=highland+grain>.63?67.:(soil.b>.31?68.:9.);
    bed=mix(bed,tile(t*.39,duff),smoothstep(.29,.88,variation.b)*.72);
    float mud=smoothstep(.13,.86,uStorm+grain*.52);
    vec3 path=mix(tile(t*.43,7.)*vec3(.82,.81,.78),tile(t*.29,66.)*vec3(.73,.73,.71),mud);
    bed=mix(bed,path,trail);
    vec3 sandColor=mix(tile(t*.19,0.),tile(mat2(.8,.6,-.6,.8)*t*.39,0.),.38)*vec3(1.27,1.28,1.29);
    sandColor=mix(sandColor,tile(t*.49,soil.r>.78?6.:65.),smoothstep(.32,.91,grain)*.59);
    vec3 base=mix(mix(bed,sandColor,sand),rock,stone);
    base*=.85+.29*variation.b;
    float wet=1.-smoothstep(.07,.52,p.y+grain*.14+.04*sin(uNow*1.48));
    base*=mix(vec3(1.),vec3(.62,.69,.74),wet);
    vec2 detail=texture(uNormal,vec3(t*.32,sand>.54?0.:stone>.45?2.:1.)).rg*2.-1.;
    n=normalize(n+vec3(detail.x,0.,detail.y)*mix(.87,.46,sand));
    float ao=mix(occ,sqrt(occ),.53)*soil.a;
    vec2 hd=p.xz-uHero.xz;
    ao*=1.-.38*exp(-9.*dot(hd,hd))*sat(1.-abs(p.y-uHero.y));
    for(int i=0;i<4;i++){
        vec4 car=uCarGround[i];
        vec2 q=p.xz-car.xy;
        if(dot(q,q)<9.){
            q=abs(vec2(dot(q,car.zw),dot(q,vec2(-car.w,car.z))));
            vec2 edge=max(q-vec2(.59,1.62),vec2(0.));
            ao*=.21+.79*smoothstep(.04,.8,length(edge));
            ao*=.37+.63*smoothstep(.04,.28,length(q-(i<2?vec2(.784,1.33):vec2(.852,1.425))));
        }
    }
    if(uSkids.z>0.){
        vec2 q=p.xz-uSkids.xy;
        vec2 foot=abs(q);
        float center=length(max(foot-vec2(1.51,uSkids.z-.648),vec2(0.)));
        float gear=length(max(abs(foot-vec2(1.551,uSkids.z-1.599))-vec2(.235,.539),vec2(0.)));
        float wing=length(max(abs(q+vec2(0.,2.797))-vec2(2.57,1.251),vec2(0.)));
        float steps=length(max(abs(q-vec2(3.*uSkids.w,-.171))-vec2(1.083,.688),vec2(0.)));
        ao*=mix(.194,1.,smoothstep(.09,1.293,center));
        ao*=mix(.101,1.,smoothstep(.014,.234,gear));
        ao*=mix(.486,1.,smoothstep(.0,.889,wing));
        ao*=mix(.492,1.,smoothstep(.0,.35,steps));
    }
    if(d<5.39&&uSprigs>0){
        for(int i=0;i<7;i++){
            if(i>=uSprigs)break;
            vec4 obj=uSprig[i];
            float shade=1.-smoothstep(.06,1.24,length((p.xz-obj.xy)/obj.z));
            ao*=1.-obj.w*shade*(1.-smoothstep(3.96,5.36,d));
        }
    }
    if(d<26.&&sand>.23){
        for(int i=0;i<12;i++){
            vec2 q=p.xz-uTrace[i].xy;
            float a=uTrace[i].z;
            q=mat2(cos(a),-sin(a),sin(a),cos(a))*q;
            vec2 fp=q/vec2(.053,.135);
            float mark=(1.-smoothstep(.58,1.2,length(fp)))*uTrace[i].w;
            ao*=1.-.42*mark;
            n.xz-=fp*mark*.23;
        }
        n=normalize(n);
    }
    vec3 col=lit(p,n,base,ao,.08+.39*wet+.32*uStorm+.18*mud*trail,0.);
    outColor=vec4(atmosphere(p,col),1.);
}
