// COMMON
in vec3 vP;
in vec3 vN;
out vec4 outColor;
uniform sampler2DArray uTiles,uNormal;
uniform sampler2D uSoil,uOcclusion;
uniform vec3 uHero;
uniform vec4 uTrace[12];
vec3 tile(vec2 p,float layer){return texture(uTiles,vec3(p,layer),-.31).rgb;}
void main(){
    vec3 p=vP;float d=distance(p,uEye);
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
    vec2 incline=vec2(p.x+p.z*.61,-p.y+p.z*.18);
    // Broken basalt at the waterline, fine scree between the rocky headlands.
    vec3 rock=mix(tile(incline*.36,p.y<2.4?62.:5.),tile(t*.31,4.),smoothstep(.47,.91,n.y));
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
