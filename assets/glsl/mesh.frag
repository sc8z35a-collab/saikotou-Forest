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
uniform float uUnderground;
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
        if(mat==8.){
            trans=.86;
            gloss=.16+.25*uStorm;
            // More light through the thin tips than at the central rib.
            float tip=abs(vTex.x-.5)*2.;
            base*=mix(vec3(.91,.91,.82),vec3(1.23,1.19,1.2),tip);
        }
    }
#else
    vec3 base=texture(uTiles,vTex,-.32).rgb*vTint;
    if(mat==10.||mat==11.||mat==12.){
        vec2 nor=texture(uNormal,vec3(vTex.xy,mat==12.?5.:3.)).rg*2.-1.;
        n=normalize(n+vec3(n.z*nor.x,nor.y,-n.x*nor.x)*.47);
        if(mat==12.){
            vec3 fleck=texture(uNoise,vTex.xy*vec2(.54,.47)).rgb;
            float ring=vTex.y*6.18+.08*sin(vTex.x*12.566+vTex.y*3.2)+.17*fleck.g+.29*sin(vTex.y*6.7);
            float line=abs(fract(ring)-.5);
            float split=(1.-smoothstep(.009,.097,line))*(1.-smoothstep(.03,.41,fwidth(ring)));
            base*=mix(.84,1.19,fleck.r)*mix(.63,1.08,smoothstep(.04,.59,fleck.b));
            base*=1.-split*(.26+.35*fleck.r);
            base*=.93+.1*smoothstep(.24,.62,fract(2.87*ring+.44*fleck.r));
            base+=vec3(.052,.049,.039)*smoothstep(.76,.87,fleck.g);
        }
    }
    if(mat==4.||mat==5.||mat==13.){
        vec2 b=texture(uNormal,vec3(vTex.xy,2.)).rg*2.-1.;
        n=normalize(n+vec3(b.x,b.y*.4,b.y)*.5);
        base*=mix(vec3(.57,.64,.62),vec3(1.),smoothstep(.04,.92,p.y));
        gloss+=.47*(1.-smoothstep(.1,1.24,p.y));
    }
    if(mat>=81.&&mat<=98.){
        // Surface gradient bump mapping. Preserve the original tile at full
        // resolution and derive relief directly in its world tangents.
        float relief=dot(base,vec3(.264,.611,.125));
        vec3 px=dFdx(p),py=dFdy(p),sx=cross(py,n),sy=cross(n,px);
        float det=dot(px,sx);
        vec3 grad=sign(det)*(sx*dFdx(relief)+sy*dFdy(relief))/max(abs(det),1.e-9);
        float height=mat<93.?(mat==85.||mat==86.?.018:.032):.0013;
        grad*=height*(1.-smoothstep(11.,43.,vDist));
        n=normalize(n-grad*min(1.,.54/max(.0001,length(grad))));
        if(mat<93.){
            vec2 uv=vec2(p.x+.623*p.z,p.y-.28*p.x+.243*p.z);
            vec3 speckles=texture(uNoise,uv*.076).rgb;
            float moss=smoothstep(.418,.757,.41*speckles.g+.403*speckles.b+.187*speckles.r);
            float damp=1.-smoothstep(.344,2.44,p.y);
            base*=mix(vec3(1.06,1.029,1.02),vec3(.671,.782,.51),moss*(mat>=85.&&mat<=86.?.47:.87));
            base*=.921+.166*speckles.b;
            base*=mix(vec3(1.),vec3(.48,.55,.54),damp);
            gloss+=damp*.539;
            ao*=mix(.84,1.,smoothstep(.122,.43,relief));
        }else if(mat==96.){
            gloss=.472;
            trans=.21;
        }else if(mat==94.||mat==97.){trans=.514;gloss=.079;}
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
    if(uUnderground>.5){
        vec3 k=normalize(vec3(-.46,.91,.4));
        float key=.41+.84*sat(dot(k,n))+.20*sat(dot(n,normalize(uEye-p)));
        float edge=pow(1.-sat(dot(normalize(uEye-p),n)),3.);
        vec3 c=base*sqrt(key*mix(.63,1.,smoothstep(.01,.94,p.y-uHero.y)))*vec3(.978,1.027,1.076);
        c+=vec3(.117,.163,.181)*edge+.067*base*n.y;
        outColor=vec4(c,1.);return;
    }
    vec3 col=lit(p,n,base,ao,gloss,trans);
    outColor=vec4(atmosphere(p,col),1.);
}
