// COMMON
in vec3 vP,vN,vTex,vTint,vLocal;
flat in vec2 vAxis;
flat in float vNumber;
in float vAccess;
uniform sampler2D uProbe,uAtlas,uContact;
uniform vec4 uField;
uniform sampler2DArray uTiles;
uniform int uArea;
uniform vec2 uCarTravel,uDimensions;
uniform float uRange;
uniform vec3 uHero;
out vec4 outColor;
// The source boards are never filtered as atlases. Every cutout has an
// independent mip chain. The sign of the table value selects resolution.
uniform sampler2DArray uLabBase,uLabFine;
uniform ivec4 uLabIndex[43];
vec3 stock(int code,vec2 uv){
    int i=clamp(code,0,170),layer=uLabIndex[i>>2][i&3];
    vec2 dx=dFdx(uv)*.79,dy=dFdy(uv)*.79;
    if(layer>0)return textureGrad(uLabFine,vec3(uv,float(layer-1)),dx,dy).rgb;
    return textureGrad(uLabBase,vec3(uv,float(-layer-1)),dx,dy).rgb;
}
// INSTRUMENTS
vec3 plaque(int id,vec2 uv){
    vec2 wh=vec2(8.,10.);
    vec2 cell=vec2(id%8,id/8);
    vec2 uv0=mix(vec2(.009,.019),vec2(.991,.981),uv);
    float m=max(length(dFdx(uv)*vec2(256.,80.)),length(dFdy(uv)*vec2(256.,80.)));
    return textureLod(uAtlas,(cell+uv0)/wh,clamp(log2(max(.01,m))-.48,0.,3.43)).rgb;
}
vec3 planet(vec2 s,vec3 blue){
    vec2 p=s-.5;
    float r=length(p),aa=clamp(fwidth(r),.001,.029);
    float a=atan(p.y,p.x);
    vec3 c=mix(vec3(.016,.027,.049),vec3(.058,.131,.21),smoothstep(.012,.5,r));
    c+=smoothstep(.714,.842,texture(uNoise,vec2(a*.49,r*2.76)).b)*.125;
    c+=vec3(.51,.78,.92)*pow(texture(uNoise,s).r,14.)*.54;
    c+=vec3(1.,.807,.354)*exp(-35.*r);
    for(int j=0;j<6;j++){
        float u=float(j)+1.,orbit=.072*u;
        float b=1.272*u+uNow*.096/sqrt(u);
        vec2 q=orbit*vec2(cos(b),sin(b));
        vec3 t=mix(blue,vec3(1.,.63,.2),step(0.,cos(u*4.43)));
        c+=t*(.28*hair(r-orbit,.00136,aa)+.936*hair(length(q-p),.0068+.005*sin(u*6.134),aa));
    }
    c+=blue*.38*hair(r-.479,.008,aa)*step(.37,cos(129.*a));
    return c;
}
float bar(vec2 q,vec2 d){
    return 1.-smoothstep(.031,.071,length(q-clamp(q,-d,d)));
}
float digit(vec2 q,int value){
    const int numbers[10]=int[10](63,6,91,79,102,109,125,7,127,111);
    int bits=numbers[clamp(value,0,9)];
    float a=0.;
    if((bits&1)!=0)a+=bar(q-vec2(0.,.364),vec2(.145,0.));
    if((bits&2)!=0)a+=bar(q-vec2(.177,.189),vec2(0.,.125));
    if((bits&4)!=0)a+=bar(q-vec2(.177,-.189),vec2(0.,.125));
    if((bits&8)!=0)a+=bar(q+vec2(0.,.364),vec2(.145,0.));
    if((bits&16)!=0)a+=bar(q+vec2(.177,.189),vec2(0.,.125));
    if((bits&32)!=0)a+=bar(q-vec2(-.177,.189),vec2(0.,.125));
    if((bits&64)!=0)a+=bar(q,vec2(.145,0.));
    return sat(a);
}
vec3 elevator(vec2 uv){
    vec2 q=(vec2(uv.x,1.-uv.y)-.5)*vec2(2.63,1.187);
    int depth=int(floor(uCarTravel.x+.5));
    float b=digit(q-vec2(.326,0.),depth%10)+digit(q+vec2(.251,0.),depth/10);
    if(depth!=0)b+=bar(q+vec2(.686,0.),vec2(.113,0.));
    vec3 c=vec3(.026,.069,.108)+vec3(.572,1.15,1.341)*b;
    vec2 p=q-vec2(.918,0.);
    if(abs(uCarTravel.y)>.026){
        p.y*=sign(uCarTravel.y);
        float k=abs(p.x);
        c+=vec3(1.162,.8,.172)*hair(k+p.y-.117,.033,.04)*step(k,.185);
    }else c+=vec3(.099,.849,.548)*step(length(p),.071);
    return c;
}
vec3 seascape(vec3 dir,float blur){
    vec2 q=vec2(atan(dir.z,dir.x)/TAU+.5,.5-asin(clamp(dir.y,-1.,1.))/3.14159265);
    q.y=clamp(q.y,.009,.991)*.25;
    vec3 env=textureLod(uProbe,q,blur).rgb;
    env*=mix(vec3(.114,.166,.222),vec3(1.097,1.065,1.072),uDay)*(1.-uStorm*.28);
    vec3 marine=mix(vec3(.04,.138,.165),vec3(.178,.301,.338),smoothstep(-.49,-.06,dir.y))*uDay;
    vec3 horizon=mix(marine,skyColor(vec3(dir.x,max(.024,dir.y),dir.z)),smoothstep(-.07,.077,dir.y));
    return mix(horizon,env,.48);
}
// Project a reflected ray onto the lighting grid of the current module.
// The spacings and lamp sizes are those used by Builder::run and ::shell.
vec3 ceiling(vec3 d,float rough){
    vec3 w=vec3(dot(d.xz,vAxis),d.y,dot(d.xz,vec2(-vAxis.y,vAxis.x)));
    bool flatCeil=uArea==1||uArea==2;
    bool room=uArea>=5&&uArea<=7;
    bool bay=uArea==8;
    bool shaft=uArea==9;
    float h=flatCeil?2.949:bay?11.2:shaft?3.03:room?uDimensions.x-.603:3.871;
    vec3 p=vLocal;
    if(shaft&&abs(p.y)>3.32)p.y=mod(p.y,3.732);
    float t=(h-p.y)/max(w.y,.04);
    vec2 q=p.xz+w.xz*min(53.,abs(t));
    vec2 dist;
    if(room){
        float dz=uDimensions.y/floor((uDimensions.y-1.)/4.54);
        dist=abs(mod(q+vec2(2.156,0.),vec2(4.312,dz))-vec2(2.156,.5*dz));
    }else if(bay){
        dist=abs(mod(q+vec2(5.,0.),vec2(10.,9.))-vec2(5.,4.5));
    }else{
        float x=flatCeil?1.774:uArea==3?5.12:shaft?1.439:3.12;
        dist=vec2(abs(abs(q.x)-x),shaft?abs(q.y):abs(mod(q.y,4.)-2.));
    }
    vec2 extent=shaft?vec2(.117,1.971):flatCeil?vec2(.292,.754):bay?vec2(.71,1.864):vec2(.173,1.188);
    vec2 gap=max(vec2(0.),dist-extent);
    float width=.056+(.301+rough*1.068)*min(abs(t)*.129,2.7);
    float key=1.-smoothstep(.004,width,length(gap));
    float spread=1./(1.+dot(gap,gap)/(width*width+.84));
    float gloss=.81-.719*rough;
    vec3 lampTone=uArea==2||uArea==6?vec3(1.,.844,.637):vec3(.872,.937,1.);
    vec3 c=vec3(.119,.133,.149)+.16*max(0.,w.y);
    c+=lampTone*(key*gloss*1.64+.471*spread)*smoothstep(.012,.251,w.y);
    c+=vec3(.147,.119,.095)*pow(1.-abs(w.y),6.);
    return c;
}
float gridDistance(vec2 uv){
    vec2 dd=.5-abs(fract(uv)-.5);
    return min(dd.x,dd.y);
}
float luminance(vec3 c){return dot(c,vec3(.263,.649,.088));}
vec3 veil(vec3 c,float d){
    if(uArea==10)return atmosphere(vP,c);
    vec3 endColor=vec3(.093,.119,.135);
    float dust=1.-exp(-d*d*.000081);
    return mix(c,endColor,max(.824*dust,smoothstep(uRange*.66,uRange,d)));
}
void main(){
    int raw=int(vTex.z+.5),m=raw%100;
    vec3 p=vP,n=normalize(vN),eye=uEye-vP;
    float d=max(.001,length(eye));
    vec3 view=eye/d;
    if(dot(n,view)<0.)n=-n;
    bool sea=uArea==10;
    bool cab=uArea==9;
    bool duct=uArea<=4;
    bool floorMat=m==28||m==39||m==48;
    float alpha=1.;
    bool isGround=uField.z>0.&&n.y>.91&&(abs(vLocal.y)<.042||
                    (uArea==8&&abs(vLocal.y+10.8)<.03)||(sea&&abs(vLocal.y-55.)<.041));
    vec2 floorUV=(vLocal.xz-uField.xy)*uField.zw;
    float occ=isGround?texture(uContact,floorUV).r:mix(.496,1.,vAccess);
    float visibility=isGround?max(.091,occ*occ):pow(occ,1.213);

    vec3 tint=vTint;
    if(m==3&&uArea==4)tint=mix(tint,vec3(.39,.375,.344),.533);
    if(floorMat&&isGround)tint*=m==48?.767:uArea==0||uArea==4?.827:uArea==7||uArea==1?.747:.767;
    if(m==10||m==11||m==12||m==45||m==51){
        float beat=m==51?.416+.923*pow(max(0.,cos(3.26*uNow+vNumber)),8.):1.;
        vec3 color=tint*(m==51?beat*1.47:m==12?.949:1.169);
        outColor=vec4(veil(color,d),1.);return;
    }
    if(m==13||m==14||m==25||m==34||m==37||m==56){
        vec3 c;
        if(m==37){if(length(vTex.xy-.5)>.502)discard;c=planet(vTex.xy,tint);}
        else if(m==56)c=elevator(vTex.xy);
        else if(m==34)c=mix(planet(vTex.xy,tint),scope(13,vTex.xy,tint),.19);
        else c=scope(m,vTex.xy,tint);
        c+=vec3(.042,.062,.076)*pow(1.-sat(dot(n,view)),3.);
        outColor=vec4(veil(c,d),1.);return;
    }
    if(m==46){
        int code=(raw>=100?raw/100:int(vNumber+.5))-1;
        outColor=vec4(veil(plaque(code,vTex.xy)*tint*.976,d),1.);return;
    }
    vec3 axis=abs(n);
    vec2 st=axis.y>max(axis.z,axis.x)?p.xz:axis.x>axis.z?vec2(p.z,-p.y):vec2(p.x,-p.y);
    if(sea||cab)st=axis.y>max(axis.z,axis.x)?vLocal.xz:axis.x>axis.z?vec2(vLocal.z,-vLocal.y):vec2(vLocal.x,-vLocal.y);
    vec3 noise=texture(uNoise,st*.147).rgb;
    vec3 grain=texture(uNoise,st*.487+vec2(.17,.21),-.47).rgb;
    float scratch=texture(uNoise,st*vec2(.155,1.817)).r;
    float fade=1.-smoothstep(11.,37.,d);
    float gloss=.221,metal=0.,ao=1.,height=0.;
    float aa=clamp(length(fwidth(st)),.0005,.3);
    vec3 emission=vec3(0.);
    if(m>=63&&m<=67){
        // Coated doors, anodised fittings, instrument faces, prismatic
        // diffusers and padded blankets share a board but react differently.
        vec2 uv=mix(vec2(.006),vec2(.994),vTex.xy);
        vec3 paint=stock(raw/100-1,uv);
        float v=luminance(paint);
        float relief=m==67?.034:m==64?.013:m==65?.004:.006;
        height=relief*v;
        metal=m==64?.63:m==63?.22:m==65?.161:.028;
        gloss=m==64?.49:m==67?.131:m==65?.713:.374;
        gloss+=.134*(v-.47)+.075*(grain.b-.5);
        tint*=paint*(m==65?1.174:1.061);
        if(m==65){
            float chroma=max(paint.r,max(paint.g,paint.b))-min(paint.r,min(paint.g,paint.b));
            emission=.49*tint*smoothstep(.16,.48,chroma)+tint*.107;
        }
        if(m==66)emission=paint*vTint*.838;
        ao*=.814+.216*smoothstep(.043,.308,v);
    }else if(m==26||m==27){
        bool rock=m==27;
        vec3 pat=texture(uTiles,vec3(st*(rock?.233:.361),rock?5.:92.),-.41).rgb;
        vec3 strata=texture(uTiles,vec3(st*.092+(noise.xy-.5)*.034,rock?4.:85.)).rgb;
        float v=luminance(pat),f=luminance(strata);
        float value=rock?.426+.896*v+.231*f:.793+.256*v+.088*f;
        value*=.813+.24*noise.g+.131*grain.b;
        height=(v+.344*f)*(rock?.166:.036);
        float joint=gridDistance(st*vec2(.413,.654));
        if(!rock)value*=1.-.21*hair(joint,.0015,.003+aa*.47)*fade;
        tint*=mix(vec3(value),pat,rock?.419:.131);
        if(rock)tint*=1.351;
        else {
            tint=mix(tint,vTint*(1.141+.091*(v-.5)),.628);
            height*=.446;
        }
        float low=texture(uNoise,st*.0361+vec2(.313,.741)).g;
        tint*=mix(vec3(.782,.736,.674),vec3(1.046),smoothstep(.18,.717,.622*low+.378*noise.b));
        if(!rock){
            vec3 dust=texture(uTiles,vec3(st*.17,85.)).rgb;
            tint=mix(vTint*(1.015+.093*(dust-.54)),tint,.257);
            tint*=.873+.109*grain.r+.134*low;
            if(n.y>.84)tint*=.859;
            if(abs(n.y)<.45){
                vec2 bay=fract(st*vec2(.41667,.5556))-.5;
                float tie=length(abs(bay)-vec2(.362,.308));
                tint*=1.-(.333*hair(tie,.007,aa+.002)+.118*hair(gridDistance(bay+.5),.0008,aa*.31))*fade;
            }
        }
        vec2 rockUV=st*(rock?.231:.143)+.037*noise.xy;
        int tile=rock?(uArea==8?137:38):uArea==3?36:34;
        vec3 weather=stock(tile,rockUV);
        float wear=luminance(weather);
        float amount=rock?.697:sea?.084:uArea==3?.391:.227;
        tint*=vec3(1.)+amount*(weather-(rock?.438:.515));
        height+=wear*amount*(rock?.163:.028);
        gloss=.079+.064*wear;
    }else if(floorMat||m==31||m==59||m==29||m==58){
        vec3 fine=texture(uTiles,vec3(st*.432,floorMat?77.:85.),-.16).rgb;
        if(floorMat){
            vec3 detail=texture(uTiles,vec3(st*mat2(.63,.37,-.37,.63)*.361,77.)).rgb;
            fine=mix(fine,detail,.463);
        }
        float v=luminance(fine);
        float field=.896+.085*v+.061*noise.g+.052*grain.r;
        vec2 uv=st/(m==29?vec2(1.212,1.568):m==59?vec2(.623,.622):vec2(2.271,2.984));
        float joint=gridDistance(uv);
        float line=hair(joint,.0015,.0027+aa*.361);
        if(m==29||m==39||m==59){
            field-=.22*line*fade;
            vec2 corner=.5-abs(fract(uv)-.5);
            float bolt=length(corner-vec2(.036,.037));
            field-=.41*hair(bolt,.007,.005+aa*.39)*fade;
        }
        if(floorMat&&m!=48){
            field+=.092*(scratch-.5)-.067*line*fade;
            field-=.047*smoothstep(.597,.833,noise.g*.681+noise.r*.412);
        }
        gloss=m==48?.193:m==29?.293:m==59?.216:m==39?.463:.62;
        metal=m==39?.292:.053;
        tint*=field;
        height=(v*.0023+scratch*.00031);
        // Standard 1.20 m modules, 600 mm panels and 900 mm tread plates.
        // Keep the metre grid independent of an 8 m corridor's end cuts.
        bool clean=uArea==7||uArea==1;
        bool hard=uArea==8||uArea==0||uArea==3||uArea==4||uArea==5;
        int surface=m==39?(uArea==8||cab?117:120):m==48?85:m==31?76:m==59?83:m==29?
            (clean?87:hard?127:81):m==58?81:clean?83:hard?125:85;
        vec2 tile=st*(m==39?1.1111:m==31?.654:m==29?.417:m==58?.286:clean?.390625:.29412);
        vec3 skin=stock(surface,tile);
        float h0=luminance(skin);
        float lift=m==39?.41:m==31?.378:m==29?.37:m==58?.175:m==48?.36:clean?.29:.27;
        float mid=m==39?.482:m==31?.66:m==29?(hard?.624:.806):m==58?.81:hard?.513:.671;
        tint*=vec3(1.)+lift*(skin-mid);
        if(m==48)tint*=vec3(.934,.968,1.);
        if(m==29&&hard)tint*=vec3(.918,.963,1.02);
        if(m==39)metal=.444;
        height+=h0*(m==39?.0114:m==31?.0196:m==29?.009:m==58?.005:.0046);
        gloss=clamp(gloss+(h0-mid)*.178+(noise.r-.5)*.17,.023,.962);
    }else if(m==2||m==3||m==4||m==22||m==20||m==49||m==35||m==30||m==36){
        metal=m==20?.996:m==2?.852:m==3?.581:m==22?.561:m==4?.243:.131;
        gloss=m==20?.999:m==4?.381:m==3?.617:m==2?.902:.851;
        if(m==49){
            vec2 q=vTex.xy*vec2(8.,5.);
            float cell=gridDistance(q);
            float edge=hair(cell,.016,.017+aa*1.319)*fade;
            float bus=hair(fract(q.x*3.)-.5,.013,.042+aa*2.)*fade;
            tint=mix(vec3(.055,.138,.241)*(.846+.33*noise.b),vec3(.649,.726,.766),edge*.64+bus*.23);
            metal=.31;gloss=.91;
        }else if(m==36){
            tint*=.81+.43*texture(uNoise,st*.372+vec2(.011,.007)*uNow).g;
            tint+=vec3(.037,.137,.077)*grain.b;
        }else tint*=.937+.084*scratch+.059*noise.b;
    }else if(m==18||m==24||m==33||m==61){
        vec2 q=st*(m==33?21.14:17.62);
        float l=m==33||m==61?gridDistance(q):abs(fract(q.y)-.5);
        float weave=smoothstep(.082,.151,l);
        tint*=mix(.63,1.04-.724*weave,(1.-smoothstep(.011,.044,aa))*fade);
        vec3 perf=stock(m==33?118:m==61?53:25,st*1.31);
        tint*=vec3(.786)+perf*.718;
        height=luminance(perf)*.011;
        metal=.326;gloss=.281;
    }else if(m==32){
        float stripe=sin(15.6*(st.x+st.y));
        tint=mix(vec3(.052,.054,.056),vec3(1.,.629,.063),smoothstep(-.082,.074,stripe));
        tint*=.849+.204*noise.b+.08*grain.r;gloss=.329;
    }else if(m==5||m==6||m==7||m==9||m==16||m==40){
        bool wood=m==5||m==6;
        vec3 fiber=texture(uTiles,vec3(st*(wood?.456:1.541),wood?72.:m==7?37.:39.)).rgb;
        tint*=.763+.422*luminance(fiber);
        height=.006*luminance(fiber);
        gloss=wood?.322:m==7?.271:.075;
    }else if(m==1){
        vec3 r=reflect(-view,n);
        float f=pow(1.-sat(dot(n,view)),4.);
        vec3 env=ceiling(r,.086);
        vec3 light=vec3(.024,.053,.069)+env*.521;
        outColor=vec4(veil(light,d),clamp(.169+f*.491+.117*luminance(env),.154,.759));return;
    }else{
        gloss=m==21?.126:m==44?.478:m==0?.709:.216;
        tint*=.958+.069*noise.g+.037*scratch;
        height=scratch*.00041;
    }
    if(height!=0.&&fade>.01){
        vec3 x=dFdx(p),y=dFdy(p),a=cross(y,n),b=cross(n,x);
        float det=dot(x,a);
        vec3 grad=sign(det)*(a*dFdx(height)+b*dFdy(height))/max(abs(det),.0000001);
        n=normalize(n-grad*min(1.,.52/max(.0001,length(grad)))*fade);
    }
    vec3 refl=reflect(-view,n);
    float fresnel=pow(1.-sat(dot(n,view)),4.);
    vec3 result;
    if(sea){
        ao=(.816+.18*smoothstep(.04,1.34,vLocal.y)+.04*n.y)*visibility;
        vec3 env=seascape(refl,clamp(4.61-3.69*gloss,.391,5.));
        result=lit(p,n,tint,ao,gloss,0.);
        float cap=pow(sat(dot(refl,uSun)),mix(84.,479.,gloss))*uDay*shadeAt(p,n);
        result=mix(result,env*mix(vec3(1.),tint,.232),sat(.526*metal+(.119+.31*fresnel)*gloss));
        result+=vec3(1.,.93,.82)*cap*gloss*(1.29-uStorm);
        result*=.732+.268*smoothstep(-.36,.433,p.y);
    }else{
        vec3 lightColour=uArea==6||uArea==2?vec3(1.154,1.023,.847):
            uArea==7||uArea==1?vec3(.967,1.024,1.128):vec3(1.023,1.014,1.017);
        float zone=uArea==8?.919:uArea==7||uArea==1?1.08:uArea==0?.911:.976;
        vec3 env=ceiling(refl,1.-gloss);
        vec3 key=normalize(vec3(.49,.918,-.31));
        float normalLight=.416+.328*sat(n.y)+.413*sat(dot(n,key))+.227*sat(dot(n,normalize(vec3(-.74,.73,.42))));
        if(!isGround)normalLight+=.149*sat(1.-abs(n.y));
        ao*=visibility;
        float y=cab?vLocal.y:p.y+42.;
        float floorContact=smoothstep(.012,.651,abs(y));
        ao*=mix(.681,1.,max(floorContact,abs(n.y)));
        if(duct&&vLocal.y<.103){
            float w=uArea==3?6.:4.;
            ao*=.58+.42*smoothstep(.12,1.36,w-abs(vLocal.x));
        }
        if(!duct&&!cab&&uArea!=8){
            float gap=min(11.8-abs(vLocal.x),min(vLocal.z,uDimensions.y-vLocal.z));
            ao*=.671+.329*smoothstep(.181,1.284,gap);
        }
        // Soft pools of light beneath the suspended fluorescent fixtures.
        float phase=cos(TAU*.25*vLocal.z+3.14);
        float pulse=.872+.219*phase;
        if(!cab&&!duct&&uArea!=8){
            float row=uDimensions.y/floor((uDimensions.y-1.)/4.54);
            vec2 l=vec2(cos(vLocal.x*TAU/4.312),-cos(vLocal.z*TAU/row));
            pulse=.893+.243*l.x+.193*l.y;
            float rad=smoothstep(.72,2.61,min(abs(vLocal.x-11.73),abs(vLocal.x+11.73)));
            lightColour*=mix(vec3(1.031,.941,.823),vec3(.943,.968,1.014),rad);
        }else if(uArea==8){
            float band=cos(TAU*(vLocal.x+.271)/11.367);
            pulse=.847+.417*band;
            float beam=exp(-abs(abs(vLocal.z-28.)-18.723)*.141);
            lightColour*=.617+.712*beam;
        }
        vec3 c=tint*tint*ao*normalLight*zone*lightColour*(.423+.642*pulse);
        vec3 lamp=uLamp.xyz-p;
        c+=tint*tint*vec3(3.46,2.21,.961)*uLamp.w*(.31+.69*sat(dot(n,normalize(lamp))))/(.743+dot(lamp,lamp));
        float contact=1.-smoothstep(0.,.728,length((p-uHero)*vec3(1.02,1.7,.787)));
        c*=1.-.721*contact;
        float spec=(.054+.193*fresnel)*gloss+.182*metal;
        c+=env*env*spec*ao;
        if(uArea==0||uArea==4||uArea==3){
            float w=uArea==3?5.12:3.12;
            float led=max(.0,abs(vLocal.z)-3.177)+max(.0,.946-abs(vLocal.z));
            vec3 off=vec3(abs(vLocal.x)-w,vLocal.y-3.88,led);
            c+=vec3(.124,.202,.303)*(.41+.856*tint)/(.733+dot(off,off)*1.66);
        }
        result=sqrt(max(c,vec3(0.)));
        if(m==36)result+=vec3(.017,.224,.193);
        if(m==20)result=mix(result,env,.754);
    }
    outColor=vec4(veil(result+emission,d),alpha);
}
