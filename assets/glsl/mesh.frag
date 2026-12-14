// COMMON
in vec3 vTex;
in vec3 vN;
in vec3 vP;
in vec3 vTint;
in float vDist;
layout(location=0) out vec4 outColor;
uniform sampler2DArray uTiles,uLeaves,uNormal;
uniform sampler2D uOcclusion;
uniform float uInside;
uniform vec3 uHero;
void main(){
    vec3 p=vP,n=normalize(vN);
    float mat=floor(vTex.z+.5);
    float ao=1.;
    float gloss=.09+uStorm*.28;
    float trans=0.;
#ifdef CUT
    vec4 tex=texture(uLeaves,vTex,-.38);
    float isTree=step(15.5,mat);
    float threshold=mix(.47,.21,smoothstep(1.,34.,vDist));
    if(tex.a<mix(threshold,.145,isTree))discard;
    vec3 base=tex.rgb/max(.18,tex.a)*vTint;
    trans=.75;
    ao=.96;
    if(isTree>.5){
        vec2 d=vTex.xy-vec2(.5,.44);
        vec3 dir=normalize(vec3(-n.z,0.,n.x));
        n=normalize(vec3(0.,.81,0.)+dir*d.x*.87+n*.16);
        trans=.38;
        ao=.85;
        base*=vec3(.89,.875,.964);
        if(uAerial>.5){
            float cloud=cloudLayer(p);
            float sunlit=smoothstep(.02,.78,1.-d.y*1.82-d.x*.55);
            base*=mix(vec3(.42,.54,.65),vec3(1.01,1.02,.91),sunlit);
            base*=mix(.74,1.09,smoothstep(.28,.61,cloud));
        }
    }else{
        float back=pow(max(0.,dot(normalize(p-uEye),uSun)),4.);
        base+=vec3(.068,.093,.024)*back*uDay;
        base*=vec3(.961,.918,1.06);
    }
#else
    vec3 base=texture(uTiles,vTex,-.32).rgb*vTint;
    if(mat==10.||mat==11.||mat==12.){
        vec2 nor=texture(uNormal,vec3(vTex.xy,mat==12.?5.:3.)).rg*2.-1.;
        n=normalize(n+vec3(n.z*nor.x,nor.y,-n.x*nor.x)*.47);
    }
    if(mat==4.||mat==5.||mat==13.){
        vec2 b=texture(uNormal,vec3(vTex.xy,2.)).rg*2.-1.;
        n=normalize(n+vec3(b.x,b.y*.4,b.y)*.5);
        base*=mix(vec3(.57,.64,.62),vec3(1.),smoothstep(.04,.92,p.y));
        gloss+=.47*(1.-smoothstep(.1,1.24,p.y));
    }
    if(mat==21.||mat==22.||mat==43.)gloss+=.37;
    if(mat>=99.){
        // Numeric material ids above the surface bank are reserved for the actor.
        base=vTint;gloss=.14;
    }
    if(mat==100.){
        outColor=vec4(atmosphere(p,base),1.);
        return;
    }
    float cavity=texture(uOcclusion,(p.xz+vec2(576.5,1472.5))/vec2(1153.,2945.)).r;
    ao*=mix(1.,cavity,.41);
#endif
    vec3 col=lit(p,n,base,ao,gloss,trans);
    outColor=vec4(atmosphere(p,col),1.);
}
