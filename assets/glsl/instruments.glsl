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
