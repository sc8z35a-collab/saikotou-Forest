// COMMON
in vec3 vP,vN,vTint,vTex;
uniform sampler2D uDetail,uProbe;
uniform vec4 uVehicle;
uniform float uCarFloor;
uniform vec2 uMotion;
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
out vec4 outColor;
vec3 environment(vec3 r,float blur){
    float latitude=.5-asin(clamp(r.y,-1.,1.))/3.14159265;
    vec2 uv=vec2((clamp(atan(r.z,r.x)/TAU+.5,.003,.997)+mod(uVehicle.x,2.))*.5,
                 (clamp(latitude,.012,.988)+floor(uVehicle.x*.5))*.25);
    vec3 probe=textureLod(uProbe,uv,blur).rgb;
    // Retain the near tree silhouettes while the sky and light change.
    float openings=smoothstep(.37,.71,probe.b)*smoothstep(-.09,.19,r.y);
    vec3 light=probe*mix(vec3(.19,.25,.34),vec3(1.073,1.052,1.026),uDay);
    light+=vec3(.04,.058,.069)*uDay*smoothstep(-.11,.38,r.y);
    light*=1.-.22*uStorm;
    return mix(light,skyColor(r),openings*.88);
}
float aaLine(float q,float halfWidth,float aa){
    return 1.-smoothstep(halfWidth-aa,halfWidth+aa,abs(q));
}
vec3 instrument(vec2 uv,int mat){
    vec2 q=(uv-.5)*2.;
    q.y=-q.y;
    float d=length(q);
    float aa=clamp(fwidth(d)*.58,.003,.048);
    float a=atan(q.x,q.y+.00001);
    float sweep=2.224;
    float angle=.5+.5*a/sweep;
    float fade=1.-smoothstep(sweep-aa,sweep+aa,abs(a));
    float n=mat==28?9.:mat==29?8.:6.;
    float major=angle*n;
    float minor=major*5.;
    float division=abs(fract(major+.5)-.5)*4.448/n;
    float small=abs(fract(minor+.5)-.5)*4.448/(5.*n);
    float tick=max(aaLine(division,.018,aa)*smoothstep(.669,.702,d),
                   aaLine(small,.008,aa)*smoothstep(.766,.783,d));
    tick*=fade*(1.-smoothstep(.871,.89,d));
    // Labels are measured in dial coordinates, so they stay upright on
    // the curved instrument panel. Speed is in km/h; tach in 1000 rpm.
    float index=clamp(floor(major+.5),0.,n);
    float theta=sweep*(2.*index/n-1.);
    int value=int(index+.01)*(mat==28?20:1);
    vec2 t=(q-vec2(sin(theta),cos(theta))*.562)/.163;
    float number=0.;
    if(abs(t.y)<.51&&abs(t.x)<.999){
        if(value<10)number=digit(t,value);
        else if(value<100)number=max(digit(t+vec2(.247,0.),value/10),digit(t-vec2(.247,0.),value%10));
        else number=max(digit(t+vec2(.476,0.),1),max(digit(t,(value/10)%10),digit(t-vec2(.476,0.),value%10)));
    }
    bool green=uVehicle.x==5.;
    vec3 paper=green?vec3(.661,.821,.716):vec3(.938,.832,.642);
    if(mat==29&&angle>.78&&angle<1.02)paper=vec3(.978,.242,.117);
    vec3 c=mix(vec3(.055,.061,.059),paper,max(tick,number));
    float speed=clamp(uMotion.x,0.,180.);
    float ratio=speed<16.92?1.:speed<31.32?.668:.485;
    float rpm=uMotion.y*(888.+speed*ratio*164.+sin(uNow*31.)*32.);
    float fraction=mat==28?speed/180.:mat==29?rpm/8000.:uMotion.y*.536;
    float b=(fraction*2.-1.)*sweep;
    vec2 axis=vec2(sin(b),cos(b));
    float needle=aaLine(dot(q,vec2(axis.y,-axis.x)),.015,aa);
    needle*=step(-.139,dot(q,axis))*(1.-smoothstep(.806,.84,d));
    c=mix(c,vec3(1.049,.224,.074),needle);
    if(mat==28&&abs(q.y+.314)<.099&&abs(q.x)<.328){
        vec2 uv=vec2((q.x+.327)*9.17,(q.y+.314)*5.48);
        float d=digit(vec2(fract(uv.x)-.5,uv.y),0);
        c=mix(vec3(.032),paper,d);
    }
    return c*(.18+.63*uDay+.24*uMotion.y+.48*uVehicle.y);
}
void main(){
    int mat=int(vTex.z+.5);
    vec3 v=normalize(uEye-vP);
    vec3 n=normalize(vN);
    float facing=dot(n,v);
    if(facing<0.)n=-n;
    float fresnel=pow(1.-sat(abs(facing)),4.);
    float h=vP.y-uCarFloor;
    vec3 c=vTint;
    vec3 r=reflect(-v,n);
    float a=1.;
    vec3 color=vec3(0.);
    float ao=mix(.48,1.,smoothstep(.01,.59,h));
    if(mat==31){
        vec2 p=vTex.xy;
        float knot=.119*sin(TAU*(p.x*1.7+p.y*.11))+.183*sin(TAU*p.x);
        float grain=sin(91.*p.y+8.*knot+1.4*sin(31.*p.y+4.*p.x));
        c*=.891+.139*grain+.079*sin(302.*p.y+61.*knot);
        color=lit(vP,n,c,ao,.37,0.)+environment(r,1.4)*(.064+.32*fresnel);
    }else if(mat==32||mat==34){
        vec2 p=vTex.xy*vec2(56.,13.);
        float k=abs(fract(p.x)-.5);
        c*=.824+.194*smoothstep(.012,.174,k)+.049*sin(44.*p.y);
        color=lit(vP,n,c,ao,.16,0.)+c*.118;
    }else if(mat==33){
        vec2 t=vTex.xy;
        t.y=1.-t.y;
        int serial=3281+int(uVehicle.x)*219;
        float mark=0.;
        t.x=(t.x-.5)*5.8;
        t.y=(t.y-.392)*1.671;
        if(abs(t.x)<2.&&abs(t.y)<.48){
            int k=int(floor(t.x+2.));
            int divisor=k==0?1000:k==1?100:k==2?10:1;
            mark=digit(vec2((fract(t.x)-.5)*.813,t.y),(serial/divisor)%10);
        }
        c=mix(c,uVehicle.x>6.9?vec3(.939,.909,.777):vec3(.076,.148,.122),mark);
        color=lit(vP,n,c,ao,.19,0.);
    }else if(mat>=28&&mat<=30){
        color=instrument(vTex.xy,mat)+environment(r,1.57)*(.028+.17*fresnel);
    }else if(mat==36||mat==37){
        // Radial reflector facets beneath the clear fluted lens.
        vec2 t=(vTex.xy-.5)*2.;
        float radius=length(t);
        float angle=atan(t.y,t.x+.0001);
        float flare=pow(sat(1.-radius),3.);
        float ripple=cos(t.x*59.)*.085+sin(angle*19.+radius*3.)*.114+cos(t.y*26.)*.077;
        float facet=.607+.127*cos(radius*12.+t.y*4.)-.189*t.y+ripple*(1.-smoothstep(.04,.12,fwidth(t.y)));
        vec3 refl=environment(r,.6);
        color=c*facet*(.23+uDay*.73)+refl*(.249+.29*fresnel);
        color+=vec3(.92,.97,1.)*uDay*(.261*pow(sat(1.-abs(t.y+.259-t.x*.26)),9.)+.285*pow(sat(1.-abs(radius-.8)),26.));
        if(mat==36)color+=c*(.177*flare+uVehicle.y*(.874+2.07*flare));
        else color+=c*(.271+uVehicle.y*.361+uVehicle.z*(.95+flare));
    }else if(mat==5||mat==16||mat==10||mat==25||mat==35){
        vec3 refl=environment(r,.52);
        if(mat==10){
            color=refl*.91;
        }else{
            if(facing<0.)discard;
            vec3 glass=c*sqrt(uAmbient)*.94;
            color=mix(glass,refl,.61+.32*fresnel);
            a=min(.96,(mat==5?.349:mat==25?.689:mat==35?.192:.305)+.561*fresnel);
            color+=vec3(.91,.85,.72)*pow(sat(dot(r,uSun)),460.)*uDay*(1.-uStorm);
        }
    }else if(mat==0||mat==2||mat==4||mat==17||mat==18){
        // A coloured base beneath a dielectric clear coat. The alloy and
        // polished trim reflect more of their surroundings than painted steel.
        bool paint=mat==0||mat==17||mat==18;
        if(mat==17){
            // Interference paint: a violet base, cyan mids and a pale gold
            // horizon. Respond to the local half-vector as well as view angle.
            float phase=.73*abs(facing)+.19*dot(n,uSun)+.08*dot(n,vec3(.3,.87,.39));
            vec3 film=mix(vec3(.32,.205,.45),vec3(.107,.407,.52),smoothstep(.13,.45,phase));
            film=mix(film,vec3(.517,.237,.515),smoothstep(.43,.68,phase));
            film=mix(film,vec3(.265,.268,.479),smoothstep(.66,.87,phase));
            c=mix(film,vec3(.683,.653,.523),smoothstep(.02,.31,1.-phase)*smoothstep(.69,.972,n.y));
        }
        if(mat==18)c=mix(c*vec3(.74,.829,.947),c*(.969+.145*n.y),sat(abs(facing)));
        float mirror=mat==4?.82:mat==2?.39:mat==17?.234:mat==18?.156:.142;
        vec3 refl=environment(r,mat==17?.74:paint?1.036:mat==4?.47:1.943);
        float reflection=mirror+(1.-mirror)*fresnel*(paint?.66:.82);
        vec3 diffuse=lit(vP,n,c,ao,paint?.24:.42,0.);
        float spec=pow(sat(dot(r,uSun)),paint?197.:mat==4?420.:73.);
        vec3 clear=spec*uDirect*shadeAt(vP,n)*.78;
        if(paint){
            vec3 pearl=mix(c*vec3(.73,.82,.89),c*vec3(1.08,1.05,1.11),sat(dot(n,v)));
            diffuse*=pearl/max(c,vec3(.02));
            diffuse+=refl*c*.174;
            float glossBand=pow(1.-sat(abs(r.y-.265)),10.);
            clear+=uDay*(1.-uStorm*.55)*vec3(.072,.088,.117)*glossBand*(.43+.57*max(n.y,0.));
            if(mat==17||mat==18){
                float ribbon=pow(sat(1.-abs(r.y-.11)*1.023),9.);
                clear+=vec3(.69,.804,1.)*(.115*ribbon+.031*pow(max(0.,r.y),4.))*uDay*shadeAt(vP,n);
            }
        }
        color=sqrt(max(vec3(0.),mix(diffuse*diffuse,refl*refl*(paint?vec3(1.):c),reflection)+clear));
    }else{
        if(mat==24||mat==23){
            vec2 q=vTex.xy*(mat==23?vec2(46.,39.):vec2(219.,152.));
            float strength=1.-smoothstep(.17,.67,max(fwidth(q.x),fwidth(q.y)));
            float a=sin(TAU*(q.x+q.y))*.59+.41*sin(TAU*(q.y-q.x));
            c*=1.+.13*a*strength;
        }
        if(mat==19||mat==20||mat==27){
            float lum=mat==20?.55+.63*uVehicle.z+.19*uVehicle.y:
                      mat==27?.39+.25*uMotion.y:.73+.29*uMotion.y+.124*uVehicle.y;
            color=c*(lum+.16*sqrt(uDay))+environment(r,1.3)*.081;
            outColor=vec4(atmosphere(vP,color),1.);return;
        }
        if(mat==21||mat==22||mat==26){
            vec3 rgb=texture(uDetail,vTex.xy,-.48).rgb*c;
            if(mat==26){
                // Replace the printed zero in each cluster with live speed.
                vec2 q=uVehicle.x<2.5?(vTex.xy*1024.-vec2(169.,17.))/20.:
                                       (vTex.xy*1024.-vec2(167.,311.))/23.;
                if(abs(q.x)<.72&&abs(q.y)<.49){
                    int speed=int(uMotion.x+.5);
                    float d=speed<10?digit(vec2(q.x,-q.y),speed):
                      max(digit(vec2(q.x+.301,-q.y),speed/10),digit(vec2(q.x-.301,-q.y),speed%10));
                    rgb=mix(vec3(.053,.098,.17),vec3(.856,1.11,1.33),d);
                }
            }
            float strength=mat==22?.783+.437*uVehicle.y:.16+.928*uMotion.y;
            color=rgb*strength+environment(r,1.26)*(.037+.226*fresnel);
            outColor=vec4(atmosphere(vP,color),1.);return;
        }
        if(mat==11||mat==23||mat==1||mat==24){
            float reflection=.023+.124*fresnel;
            if(mat==24)reflection*=1.44;
            c+=environment(r,3.21)*reflection;
        }
        if(mat==14)c+=uVehicle.w*vec3(.773,.847,.911);
        bool printed=mat>=6&&mat<=9;
        if(printed)c*=texture(uDetail,vTex.xy,-.22).rgb;
        float shine=mat==1||mat==12?.09:printed?.39:.15;
        if(mat==15){
            vec2 t=vTex.xy;
            float groove=abs(fract((t.y-.12)*5.2)-.5);
            float tread=abs(fract(t.x*57.+abs(t.y-.5)*1.8)-.5);
            c*=.62+.45*smoothstep(.017,.081,min(groove,tread));
        }
        if(mat==3||mat==15)c*=mix(.77,1.21,smoothstep(.02,.42,h));
        color=lit(vP,n,c,ao,shine,0.);
        if(mat==23||mat==11||mat==24){
            float wrap=.64+.36*n.y;
            color+=c*(.106+.054*uDay)*wrap+vec3(.031,.036,.045)*uDay*wrap;
        }
        if(printed){
            color+=environment(r,1.4)*(.031+.24*fresnel);
            if(mat==8){
                float red=smoothstep(.04,.16,c.r-c.g);
                color+=vec3(1.,.025,.007)*red*(uVehicle.y*.26+.82*uVehicle.z);
                color+=vec3(.86,.84,.7)*step(.14,c.g)*step(.1,c.b)*uVehicle.w;
            }
            if(mat==9)color+=c*vec3(1.,.88,.67)*uVehicle.y*1.69;
            if(mat==7)color+=c*vec3(1.,.51,.086)*uVehicle.y*.57;
        }
        if(mat==13)color+=c*(uVehicle.y*.41+.5*uVehicle.z);
    }
    outColor=vec4(atmosphere(vP,color),a);
}
