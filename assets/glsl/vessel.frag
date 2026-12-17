// COMMON
in vec3 vP,vN,vTex,vTint;
in float vDist;
out vec4 outColor;
uniform vec4 uHull;
uniform highp sampler2DArray uContact;
uniform highp float uStoreys[66];
uniform vec4 uMapRect;
float floorContact(vec3 p,float d){
    // Lookup uses true elevations, including the B5/1F transition.
    int i=0;
    for(int j=64;j>0;j=j/2){
        int next=min(i+j,64);
        if(p.y+.021>=uStoreys[next])i=next;
    }
    float z=p.y-uStoreys[i];
    float strength=1.-smoothstep(.025,.353,z);
    vec2 q=(p.xz-uMapRect.xy)/uMapRect.zw;
    float lod=clamp(log2(max(.001,d*.018)),0.,3.);
    float oc=textureLod(uContact,vec3(q,float(i)),lod).r;
    return 1.-strength*clamp(1.-oc,0.,.718);
}
uniform sampler2D uProbe,uWaves;
uniform sampler2DArray uTiles;
uniform sampler2DArray uFinishBase,uFinishFine;
uniform sampler2D uPier;
uniform ivec4 uFinishIndex[21];
vec3 finishSample(int id,vec2 uv){
    int k=clamp(id,0,80);
    int layer=uFinishIndex[k>>2][k&3];
    vec2 dx=dFdx(uv),dy=dFdy(uv);
    // Alternate reversed copies at the boundary of a scanned panel.
    // Keep the true footprint for mip selection at every reflection seam.
    vec2 flip=mod(floor(uv),2.);
    vec2 q=.009+.982*mix(fract(uv),1.-fract(uv),flip);
    if(layer>0)return textureGrad(uFinishFine,vec3(q,float(layer-1)),dx,dy).rgb;
    return textureGrad(uFinishBase,vec3(q,float(-layer-1)),dx,dy).rgb;
}
vec3 reflections(vec3 dir,float blur){
    vec2 p=vec2(atan(dir.z,dir.x)/TAU+.5,.5-asin(clamp(dir.y,-1.,1.))/3.14159265);
    if(uHull.w<4.)p.y=(uHull.w+clamp(p.y,.012,.988))*.25;
    else{
        float tile=uHull.w-4.;
        p=(clamp(p,vec2(.006,.012),vec2(.994,.988))+vec2(mod(tile,4.),floor(tile/4.)))*.25;
    }
    vec3 env=textureLod(uProbe,p,blur).rgb;
    float sky=smoothstep(.35,.74,env.b)*smoothstep(-.112,.239,dir.y);
    env*=mix(vec3(.136,.167,.249),vec3(1.13,1.103,1.09),uDay)*(1.-uStorm*.24);
    return mix(env,skyColor(dir),sky*.897);
}
// INSTRUMENTS
float readout(vec2 q,int value){
    int table[10]=int[10](63,6,91,79,102,109,125,7,127,111);
    int mask=table[clamp(value,0,9)];
    vec2 d=abs(q);
    float line=1.;
    if((mask&1)!=0)line=min(line,length(max(abs(q-vec2(0.,-.3))-vec2(.122,.018),0.)));
    if((mask&2)!=0)line=min(line,length(max(abs(q-vec2(.127,-.15))-vec2(.018,.127),0.)));
    if((mask&4)!=0)line=min(line,length(max(abs(q-vec2(.127,.15))-vec2(.018,.127),0.)));
    if((mask&8)!=0)line=min(line,length(max(abs(q-vec2(0.,.3))-vec2(.122,.018),0.)));
    if((mask&16)!=0)line=min(line,length(max(abs(q-vec2(-.127,.15))-vec2(.018,.127),0.)));
    if((mask&32)!=0)line=min(line,length(max(abs(q-vec2(-.127,-.15))-vec2(.018,.127),0.)));
    if((mask&64)!=0)line=min(line,length(max(d-vec2(.122,.018),0.)));
    return 1.-smoothstep(.004,.026,line);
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
    vec3 cell=roomPoint(vP+n*.149);
    float exterior=1.;
    vec2 lum=vec2(0.);
    if(all(lessThan(abs(cell-.5),vec3(.5)))){
        vec3 b=textureLod(uRoom,cell,0.).rgb;
        exterior=smoothstep(.063,.789,b.r);
        lum=b.gb;
    }
    if(mat>=300&&mat<350){
        float k=float(mat-300);
        vec2 q=(clamp(vTex.xy,vec2(.005,.012),vec2(.995,.988))+vec2(mod(k,4.),floor(k*.25)))/vec2(4.,13.);
        float ink=texture(uPier,q,-.42).r;
        vec3 back=vec3(.033,.062,.073)*(.58+.63*uDay)+reflections(r,2.31)*.043;
        vec3 panel=mix(back,c*(.896+.264*uDay),ink);
        outColor=vec4(atmosphere(vP,panel),1.);return;
    }
    if(mat>=130&&mat<215){
        bool basement=mat>=150&&mat<155;
        int v=basement?155-mat:mat>=155?mat-154:mat-129;
        vec2 q=vTex.xy-.5;
        float a=v<10?readout(q,v):max(readout(q+vec2(.19,0.),v/10),readout(q-vec2(.19,0.),v%10));
        if(basement){
            vec2 z=q+vec2(.19,0.);
            float l=1.-smoothstep(.017,.041,length(z-vec2(-.124,clamp(z.y,-.31,.31))));
            a=max(max(readout(z,8)*step(-.04,z.y),l),readout(q-vec2(.19,0.),v));
        }
        vec3 tint=mix(vec3(.036,.041,.054),basement?vec3(.478,1.167,1.36):vec3(1.14,.879,.527),a);
        outColor=vec4(atmosphere(vP,tint),1.);return;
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
    if(mat==215||mat==217){
        // The curtain wall has a lightly reflective inner face and a
        // double silver low-E coat outside. Cap mullions in the distance.
        vec2 uv=vTex.xy;
        vec2 cell=floor(uv),tile=fract(uv);
        vec2 aa=min(vec2(.48),fwidth(uv));
        float bay=fract(sin(dot(cell+floor(p.y/4.),vec2(37.02,51.42)))*113.743);
        float ridge=1.-smoothstep(.011-aa.x*.56,.016+aa.x*.56,min(tile.x,1.-tile.x));
        float hor=1.-smoothstep(.003-aa.y*.68,.009+aa.y*.68,min(tile.y,1.-tile.y));
        float rim=max(ridge/(1.+14.*aa.x),hor/(1.+27.*aa.y));
        bool outside=dot(normalize(vN),view)>0.;
        float distant=smoothstep(57.,123.,vDist);
        vec3 rr=normalize(r+vec3(.003,.011,-.002)*(bay-.5));
        vec3 reflected=reflections(rr,.87);
        float skyMix=smoothstep(-.134,.328,r.y)*smoothstep(10.,157.,p.y);
        reflected=mix(reflected,skyColor(rr),skyMix*.85);
        vec3 col=mix(c,reflected,.636+.25*f)*(.306+.796*uDay);
        col*=.893+bay*.124;
        col+=vec3(.123,.185,.252)*pow(sat(1.-abs(rr.y-.077)),6.)*uDay;
        col+=vec3(1.15,.98,.71)*uDay*pow(sat(dot(r,uSun)),367.)*(1.-uStorm);
        float op=outside?mix(.513+.225*f,.983,distant):.055+.257*f;
        if(mat==217)op*=.665;
        if(outside&&mat==215){
            vec3 lived=mix(vec3(.16,.233,.298),vec3(.886,.658,.376),smoothstep(.685,.71,bay));
            float strip=smoothstep(.118,.159,tile.y)*(1.-smoothstep(.186,.227,tile.y));
            col+=lived*(.09+.781*strip+.201*bay)*(1.-uDay)*distant;
        }
        col=mix(col,vec3(.282,.37,.42)*(.206+.953*uDay),rim);
        op=mix(op,1.,rim);
        outColor=vec4(atmosphere(vP,col),min(op,1.));return;
    }
    if(mat==1){
        float phase=.873+.127*exterior;
        bool outer=dot(normalize(vN),view)>0.;
        float base=uHull.w>=12.?.453:uHull.w==0.?.637:.694;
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
    if(mat==117){
        vec2 uv=p.xz;
        vec3 a=texture(uWaves,uv*.151+vec2(.016,.021)*uNow).rgb;
        vec3 b=texture(uWaves,uv.yx*.281-vec2(.013,.038)*uNow).rgb;
        vec2 slope=(a.xy+b.yx-1.)*.349;
        n=normalize(n+vec3(slope.x,0.,slope.y));
        vec3 rr=reflect(-view,n);
        float fr=pow(1.-sat(dot(n,view)),3.09);
        float spark=pow(sat(dot(rr,uSun)),360.)*uDay;
        vec3 mirrorImage=mix(reflections(rr,.463),skyColor(rr),.21+.24*fr);
        vec3 col=mirrorImage*(.57+.58*fr)+c*(.612+.092*a.b)*(.29+.71*uDay);
        col+=vec3(1.41,1.29,1.12)*spark;
        outColor=vec4(atmosphere(vP,col),clamp(.37+.63*fr+.53*spark,.24,.94));return;
    }
    if(mat==118){
        vec2 q=vTex.xy;
        float flame=texture(uNoise,q*.53-vec2(0.,-.61)*uNow).g;
        float h=smoothstep(.56,1.,q.y+.42*flame);
        vec3 ember=vec3(1.63,.69,.14)*h+vec3(.92,.64,.28)*pow(h,4.);
        outColor=vec4(atmosphere(vP,c*.25+ember),1.);return;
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
    if(mat==216){
        float phase=vTex.y+sign(c.r-c.g)*uNow*1.25;
        float edge=abs(fract(phase)-.5);
        float groove=sin(512.*vTex.x)*.088*(1.-smoothstep(.004,.031,fwidth(vTex.x)));
        float yellow=smoothstep(.436,.462,edge)+smoothstep(.463,.479,abs(vTex.x-.5));
        c=mix(vec3(.292,.31,.33)+groove,vec3(.947,.646,.155),sat(yellow));
        mirror=.083;gloss=.271;
    }else if(mat==218||mat==220){
        float slit=smoothstep(.44,.491,abs(fract(p.y*4.8)-.5))*(1.-smoothstep(.032,.144,fwidth(p.y)));
        c*=.727+.196*noise.x+.103*noise.g;
        c*=1.-.615*slit;
        mirror=mat==218?.377:.124;gloss=.54;
    }else if(mat==219){
        vec2 tile=fract(p.xz*.5882);
        vec2 edge=min(tile,1.-tile);
        float joint=1.-smoothstep(.001,.004,min(edge.x,edge.y));
        c*=.904+.109*noise.x+.047*noise.g-.291*joint;
        mirror=.216;gloss=.735;
    }else if(mat==221){
        vec2 st=vTex.xy*2.-1.;
        float sun=1.-smoothstep(.22,.226,length(st-vec2(-.38,-.19)));
        float ridge=sin(st.x*4.+c.g*7.)*.071+noise.g*.023;
        vec3 pigment=mix(vec3(.878,.85,.732),vec3(.844,.331,.203),sun);
        pigment=mix(pigment,c,smoothstep(.04,.055,st.y+ridge));
        pigment=mix(pigment,c*.47,smoothstep(.13,.15,st.y+sin(st.x*3.)*.277));
        pigment=mix(pigment,vec3(.052,.154,.171),smoothstep(.55,.58,st.y+noise.r*.091));
        c=pigment*(.849+.243*noise.r);
        mirror=.026;gloss=.14;
    }else if(mat>=119&&mat<=122){
        // Hammered gilt, polished trim and cut crystal. Project grain in
        // the moving hull frame, then perturb normals back in world space.
        vec3 local=vec3(dot(p.xz,uRoomAxis),p.y,dot(p.xz,vec2(-uRoomAxis.y,uRoomAxis.x)));
        vec2 uv=local.xy+local.z*vec2(.613,.327);
        vec3 fleck=texture(uNoise,uv*.827).rgb-.5;
        vec3 micro=texture(uNoise,uv*3.179).rgb-.5;
        vec3 scratch=texture(uNoise,uv*vec2(.47,17.31)).rgb-.5;
        float reach=1.-smoothstep(10.,59.,vDist);
        bool metal=mat==119||mat==122;
        float rough=mat==122?.51:.079;
        vec3 dent=rough*(fleck*.703+micro*.398+scratch*.29)*reach;
        if(metal)n=normalize(n+dent);
        vec3 rr=reflect(-view,n);
        float grazing=pow(1.-sat(dot(view,n)),4.);
        vec3 sky=skyColor(vec3(rr.x,abs(rr.y),rr.z));
        vec3 sea=mix(vec3(.064,.22,.251),vec3(.164,.391,.44),rr.y+1.)*(.279+.721*uDay);
        vec3 env=mix(sea,sky,smoothstep(-.084,.115,rr.y));
        vec3 pano=reflections(rr,metal?rough*4.+.51:.293);
        env=mix(env,pano,.39+.21*(1.-exterior));
        float rim=pow(sat(1.-abs(rr.y+.039)),19.);
        float pin=sat(dot(rr,uSun));
        vec3 sparkle=uDirect*shadeAt(vP,n)*(3.51*pow(pin,264.)+.63*pow(pin,28.));
        vec3 outLight;
        if(metal){
            vec3 pigment=c*vec3(.889,.855,.912)*(.962+.119*fleck.r+.059*scratch.b);
            vec3 foil=mix(pigment,vec3(1.),.116+.47*grazing);
            vec3 illumination=lit(vP,n,pigment,.917*ao,.58,0.);
            vec3 sheen=(.142+.941*env+.263*rim)*foil;
            sheen+=foil*.132*pow(sat(1.-abs(rr.y-.57)),6.);
            sheen*=mix(.35,1.,uDay)*(.597+.403*exterior);
            outLight=illumination*.227+sheen*.935+sparkle*foil;
            outLight*=.827+.177*sat(dot(n,vec3(.41,.61,-.423))+.39);
            if(mat==122)outLight*=.883+.213*fleck.g;
            if(p.y<.367)outLight*=.77+.23*smoothstep(-.19,.367,p.y);
        }else{
            float glint=pow(sat(.49+.5*dot(rr,vec3(.27,.893,-.34))),4.);
            vec3 facet=reflections(refract(-view,n,.662),.459);
            outLight=c*(.37+.69*facet+.317*glint)+env*(.173+.367*grazing);
            outLight+=sparkle+vec3(.65,.897,1.071)*pow(glint,5.)*.713;
            if(mat==121)outLight=outLight*.71+vec3(.171,.151,.193)*(.47+.26*sin(.671*uNow));
            outLight*=.743+.253*uDay;
        }
        outColor=vec4(atmosphere(vP,outLight),1.);return;
    }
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
    else if(mat==26){
        // Cut-corner monocrystalline cells, busbars and fine contact fingers.
        vec2 s=vTex.xy;
        vec2 fxy=abs(fract(s)-.5);
        float visibility=1.-smoothstep(.17,.88,max(fwidth(s.x),fwidth(s.y)));
        float bevel=max(max(fxy.x,fxy.y)-.478,fxy.x+fxy.y-.873);
        float seam=smoothstep(-.012,.006,bevel);
        float lines=1.-smoothstep(.014,.05,abs(fract(3.*s.x)-.5));
        float silver=visibility*max(seam*.617,lines*.273);
        float fingers=cos(94.248*s.y)*(1.-smoothstep(.01,.06,fwidth(s.y)));
        c=c*(.804+.26*noise.g+.067*fingers)+silver*vec3(.497,.546,.531);
        mirror=.248;gloss=.671;
    }else if(mat==27){
        float paint=texture(uNoise,uv*2.387).r;
        c*=.92+.183*paint;
        mirror=.088;gloss=.77;
    }else if(mat==28||mat==31){
        float plaster=texture(uTiles,vec3(uv*.61,mat==28?25.:38.)).g;
        c*=mat==28?.967+.084*plaster:.729+.419*plaster+noise.r*.101;
        mirror=mat==28?.026:.014;gloss=.181;
    }else if(mat==29||mat==32||mat==33){
        vec2 wood=mat==29?uv.yx:uv;
        float spread=wood.x*(mat==32?5.4:2.3);
        float idx=floor(spread+.5);
        float drift=fract(sin(51.132*idx)*673.51);
        vec2 board=wood*vec2(.71,.286)+drift;
        float grain=texture(uTiles,vec3(board,72.)).r;
        float fiber=texture(uNoise,board*vec2(4.06,.276)).b;
        float cut=hair(abs(fract(spread)-.5),.003,.004+.412*fwidth(spread));
        float seam=mat==32?.52:mat==33?.0:.167;
        c*=(.676+.45*grain+.194*fiber)*(.956+.104*drift)*(1.-seam*cut);
        gloss=mat==33?.419:.299;mirror=mat==33?.072:.044;
    }else if(mat==30){
        vec2 q=uv*69.;
        q.x+=mod(floor(q.y),2.)*.5;
        float m=1.-smoothstep(.13,.68,fwidth(q.y));
        c*=mix(.709,.27+.73*smoothstep(.28,.403,length(fract(q)-.5)),m);
        mirror=.099;gloss=.254;
    }
    else if(mat>=34&&mat<=114){
        int id=mat-34,group=id/9,part=id%9;
        vec2 repeats=vec2(.47);
        if(group==0)repeats=vec2(.591,.387);
        if(group==1)repeats=vec2(.469,.48);
        if(group==2||group==3||group==8)repeats=vec2(.91,.76);
        if(group==4)repeats=part==1||part==0||part==3?vec2(1.41):vec2(.877);
        if(group==5)repeats=vec2(.542);
        if(group==6)repeats=vec2(.443);
        if(group==7)repeats=vec2(1.);
        vec2 q=group==7?vTex.xy:uv*repeats;
        vec3 raw=finishSample(id,q);
        c*=raw*(group==7?1.28:1.055);
        if(group==1||group==6){
            c*=.96+.071*noise.r;
            if(group==1&&part==0)c*=1.063;
        }
        float relief=dot(raw,vec3(.27,.62,.11));
        vec3 px=dFdx(vP),py=dFdy(vP);
        vec3 sx=cross(py,n),sy=cross(n,px);
        float det=dot(px,sx);
        vec3 grad=sign(det)*(sx*dFdx(relief)+sy*dFdy(relief))/max(abs(det),1.e-8);
        float bump=group==6?.016:group==0?.0048:group==1?.0051:group==4?.0042:.00146;
        grad*=bump*(1.-smoothstep(9.,28.,vDist));
        n=normalize(n-grad*min(1.,.44/max(.00001,length(grad))));
        r=reflect(-view,n);
        bool metal=group==3||group==8||(group==2&&part<3);
        mirror=metal?.22:group==7?.214:group==4?.117:group==5?.056:group==0?.046:.014;
        gloss=metal?.66:group==7?.797:group==5?.46:group==1?.139:.23;
        if(group==4&&part<7&&uHull.w==17.&&p.y<.89){
            float caustic=texture(uNoise,uv*.427+vec2(.037,-.052)*uNow).g;
            float b=texture(uNoise,uv.yx*.529+vec2(.019,.062)*uNow).r;
            c*=.89+.74*pow(sat(1.-abs(caustic-b)*2.),12.);
        }
    }else if(mat==115||mat==116){
        vec2 q=clamp(vTex.xy,.003,.997);
        q.y=mat==115?q.y*.2:.2+.8*q.y;
        c*=texture(uPier,q,-.49).rgb;
        c*=.916+.131*noise.g;
        if(mat==115)c*=.82+.301*finishSample(7,uv*vec2(.371,.911)).r;
        mirror=.017;gloss=.17;
    }
    float nearSurface=uHull.w==19.?1.:smoothstep(.0,.363,p.y);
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
    if(uHull.w==19.){
        // The dense atrium light field and direct sun can exceed display
        // white. Reserve headroom for the windows and specular highlights.
        float contact=floorContact(p,vDist);
        float lift=mix(.71,1.,smoothstep(.67,.95,n.y));
        color*=mix(1.,contact,lift);
        vec3 e=color*(.916-.085*uDay);
        vec3 excess=max(e-.713,0.);
        color=min(e,vec3(.713))+excess/(1.+excess*3.42);
    }
    outColor=vec4(atmosphere(vP,color),1.);
}
