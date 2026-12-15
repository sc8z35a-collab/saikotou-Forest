// COMMON
in vec3 vP,vN,vTex,vTint;
in float vDist;
out vec4 outColor;
uniform vec4 uHull;
uniform sampler2D uProbe;
uniform sampler2DArray uTiles;
vec3 reflections(vec3 dir,float blur){
    vec2 p=vec2(atan(dir.z,dir.x)/TAU+.5,.5-asin(clamp(dir.y,-1.,1.))/3.14159265);
    p.y=(uHull.w+clamp(p.y,.012,.988))*.25;
    vec3 env=textureLod(uProbe,p,blur).rgb;
    float sky=smoothstep(.35,.74,env.b)*smoothstep(-.112,.239,dir.y);
    env*=mix(vec3(.136,.167,.249),vec3(1.13,1.103,1.09),uDay)*(1.-uStorm*.24);
    return mix(env,skyColor(dir),sky*.897);
}
float hair(float x,float w,float aa){return 1.-smoothstep(w,w+aa,abs(x));}
float box2(vec2 q,vec2 size,float aa){return 1.-smoothstep(0.,aa,max(abs(q.x)-size.x,abs(q.y)-size.y));}
// Moving artificial horizon, instrument repeater and sample spectrogram.
// The displays are attached to physical panels, with no screen-space HUD.
vec3 scope(int mode,vec2 uv,vec3 tint){
    vec2 p=uv-.5;
    vec2 fw=fwidth(p);
    float aa=clamp(max(fw.x,fw.y)*.72,.002,.114);
    vec3 col=vec3(.016,.039,.066);
    vec3 line=mix(tint,vec3(.387,.899,1.),.31);
    vec2 scale=vec2(21.,12.);
    vec2 mesh=abs(fract(uv*scale)-.5)/scale;
    float g=hair(min(mesh.x,mesh.y),.0006,aa);
    col+=line*g*.121;
    col+=line*.56*hair(abs(p.y)-.431,.004,aa)*(1.-step(.46,abs(p.x)));
    if(mode==14){
        float r=length(p),a=atan(p.x,p.y);
        float l=1.-smoothstep(.002,.008+aa,abs(r-.367));
        float radial=smoothstep(.297,.316,r)*(1.-smoothstep(.34,.357,r));
        col+=line*(l*.9+.437*hair(r-.223,.002,aa)+radial*step(.127,cos(32.*a)));
        float arm=.437*uNow-a;
        col+=line*(.474*pow(sat(cos(arm)),32.)+.617*pow(sat(cos(arm)),647.))*step(r,.315);
        col+=vec3(.171,.89,.657)*box2(p-vec2(.117,.178),vec2(.025),aa);
    }else if(mode==25){
        vec2 q=p*vec2(1.97,1.);
        q.y+=.062*sin(uNow*.788)+q.x*.123;
        float r=length(q);
        float rim=hair(r-.367,.004,aa);
        col+=mix(vec3(.043,.258,.439),vec3(.25,.148,.056),smoothstep(-.01,.01,q.y))*step(r,.364);
        col+=line*(rim+.797*hair(q.y,.004,aa)*step(r,.361));
        col+=vec3(1.,.768,.241)*hair(p.y,.007,aa)*step(abs(p.x),.066);
        col+=line*.694*step(.247,abs(p.x))*step(abs(p.x),.388)*
             step(abs(fract(p.y*16.)-.5),.127)*step(abs(p.y),.327);
    }else{
        vec2 q=p*vec2(1.481,1.);
        float y=.116*sin(q.x*16.-uNow)+.072*cos(q.x*23.+uNow*1.671);
        col+=line*.817*hair(q.y-y,.006,aa)*step(abs(q.x),.427);
        col+=vec3(.98,.592,.17)*hair(q.y+.074-.09*sin(q.x*23.61+uNow),.004,aa)*step(abs(q.x),.432);
        float v=fract(p.y*9.)-.5;
        col+=line*.701*step(.33,abs(p.x))*box2(vec2(abs(p.x)-.39,v),vec2(.061,.133),aa);
        col+=line*.47*box2(p-vec2(-.114,.327),vec2(.198,.017),aa);
    }
    float row=fract(uv.y*121.);
    col*=.95+.05*smoothstep(.0,.29,row);
    return mix(col,line*.211,smoothstep(.017,.117,aa));
}
void main(){
    vec3 p=vP-uHull.xyz;
    vec3 view=normalize(uEye-vP);
    vec3 n=normalize(vN);
    if(dot(n,view)<0.)n=-n;
    vec3 r=reflect(-view,n);
    float nv=sat(dot(view,n));
    float f=pow(1.-nv,4.);
    int mat=int(floor(vTex.z+.5));
    vec3 c=vTint;
    vec3 cell=(vP+n*.149-uRoomOrigin)*uRoomScale;
    float exterior=1.;
    vec2 lum=vec2(0.);
    if(all(lessThan(abs(cell-.5),vec3(.5)))){
        vec3 b=textureLod(uRoom,cell,0.).rgb;
        exterior=smoothstep(.063,.789,b.r);
        lum=b.gb;
    }
    if(mat==10||mat==11||mat==12){
        c*=mat==12?.99:1.067;
        outColor=vec4(atmosphere(vP,c),1.);return;
    }
    if(mat==13||mat==14||mat==25){
        vec3 panel=scope(mat,vTex.xy,c);
        panel+=reflections(r,1.83)*(.037+.129*f)*(.357+.643*exterior);
        outColor=vec4(atmosphere(vP,panel),1.);return;
    }
    if(mat==1){
        float phase=.873+.127*exterior;
        bool outer=dot(normalize(vN),view)>0.;
        float base=uHull.w==0.?.637:.694;
        vec3 reflected=reflections(r,.629);
        float sun=pow(sat(dot(r,uSun)),294.)*uDay*shadeAt(vP,n);
        vec3 tint=c*sqrt(uAmbient)*.306+reflected*(.453+.347*f);
        tint+=vec3(.047,.079,.112)*pow(max(0.,1.-abs(r.y-.175)),7.)*uDay;
        if(uHull.w==0.&&p.y>9.15)tint*=1.18;
        tint+=vec3(.94,.883,.745)*sun*(1.-uStorm);
        // Cabin glass has a low-reflectance interior finish.
        float weight=(base+.619*f)*phase;
        if(!outer)weight*=.274;
        else if(uHull.w==0.&&p.y>9.15)weight*=.37;
        else if(uHull.w==0.&&p.y>3.7&&fract((p.y-3.65)/2.81)<.33)weight*=.62;
        outColor=vec4(atmosphere(vP,tint),clamp(weight,.081,.969));return;
    }
    if(mat==15){
        vec2 uv=vTex.xy;
        vec3 waves=texture(uNoise,uv*.273+vec2(.013,.021)*uNow).rgb;
        n=normalize(n+vec3(waves.r-.5,0.,waves.g-.5)*.31);
        vec3 pool=c*(.44+.41*waves.b)*(.494+.509*uDay);
        pool+=reflections(reflect(-view,n),1.3)*(.22+.481*f);
        outColor=vec4(atmosphere(vP,pool),1.);return;
    }
    // A stable metric projection makes the grain continuous across modular pieces.
    vec3 plane=abs(n);
    vec2 uv=plane.y>.637?p.xz:plane.x>plane.z?vec2(p.z,-p.y):vec2(p.x,-p.y);
    float mirror=.044,gloss=.314;
    float ao=mix(.741,1.,exterior);
    vec3 noise=texture(uNoise,uv*.246).rgb;
    if(mat==0||mat==17){
        // White gelcoat above a dark waterline, with a thin clear layer.
        mirror=mat==17?.194:.108;
        gloss=.46;
        c*=1.017+.049*noise.b;
    }else if(mat==2||mat==3||mat==4||mat==22||mat==20){
        vec2 fleck=texture(uNoise,uv*vec2(.387,2.17)).rg-.5;
        c*=1.104+.123*fleck.x;
        mirror=mat==2?.771:mat==3?.293:mat==22?.41:mat==20?.827:.151;
        gloss=mat==2?.693:.397;
    }else if(mat==5||mat==6){
        bool teak=mat==6;
        vec2 t=teak?uv:vec2(uv.x,-uv.y);
        float board=t.x*(teak?8.425:3.037);
        float grain=texture(uTiles,vec3(t*vec2(.602,.199),72.)).r;
        float line=abs(fract(board)-.5);
        float caulk=hair(line,teak?.014:.004,.006+.514*fwidth(board))*(1.-smoothstep(.06,.63,fwidth(board)));
        float varies=fract(sin(floor(board+.5)*12.63)*754.27);
        c*=(.706+.493*grain+.202*noise.r)*(.919+.152*varies)*(1.-(teak?.823:.56)*caulk);
        mirror=teak?.051:.082;gloss=.32;
    }else if(mat==7||mat==9||mat==16||mat==8){
        float fuzz=texture(uTiles,vec3(uv*(mat==7?2.89:1.173),mat==7?37.:mat==16?41.:35.)).r;
        c*=(.857+.311*fuzz);
        if(mat==8){
            float twill=.5+.5*sin((uv.x+uv.y)*441.)*cos((uv.y-uv.x)*423.);
            c*=1.+.283*(twill-.5)*(1.-smoothstep(.003,.013,fwidth(uv.x)));
        }
        mirror=mat==7?.022:mat==8?.078:.005;
        gloss=mat==7?.196:.077;
    }else if(mat==18||mat==24){
        vec2 local=vec2(uv.x*37.,uv.y*36.);
        float mask=1.-smoothstep(.25,.77,max(fwidth(local.x),fwidth(local.y)));
        vec2 edges=abs(fract(local)-.5);
        float punch=mat==18?1.-smoothstep(.314,.411,length(edges)):1.-smoothstep(.113,.177,edges.y);
        c*=mix(.506,1.-.896*punch,mask);
        mirror=.029;gloss=.279;
    }else if(mat==19){
        float vein=abs(sin(uv.x*2.18+uv.y*.951+noise.g*4.861+noise.b*1.243));
        c*=.994-.137*(1.-smoothstep(.0,.201,vein))+.052*noise.r;
        mirror=.108;gloss=.487;
    }else if(mat==23){
        vec2 st=abs(fract(uv*11.5)-.5);
        c*=.835+.225*noise.g+.364*hair(max(st.x,st.y)-.489,.006,.031);
        mirror=.121;
    }else if(mat==21){mirror=.012;gloss=.061;}
    float nearSurface=smoothstep(.0,.363,p.y);
    ao*=.49+.51*nearSurface;
    vec3 diffuse=lit(vP,n,c,ao,gloss,0.);
    float spec=pow(sat(dot(r,uSun)),mix(46.,303.,gloss));
    vec3 env=reflections(r,mix(3.15,.37,gloss+mirror*.451));
    env*=mix(.265,1.,exterior);
    env+=vec3(1.093,.811,.501)*lum.x*.57+vec3(.383,.797,1.14)*lum.y*.616;
    if(mat==22||mat==2||mat==20)env*=sqrt(c);
    float reflection=mirror+(1.-mirror)*f*min(.78,6.*mirror);
    vec3 lacquer=spec*uDirect*shadeAt(vP,n)*gloss;
    vec3 color=sqrt(max(vec3(0.),mix(diffuse*diffuse,env*env,reflection)+lacquer));
    color+=vec3(.085,.094,.109)*gloss*pow(sat(1.-abs(r.y-.063)),8.)*uDay;
    outColor=vec4(atmosphere(vP,color),1.);
}
