// World coordinates are metres from the centre of the island, y up.
uniform vec3 uEye, uSun, uDirect, uAmbient, uFog;
uniform vec4 uFire,uLamp,uHeadlamp,uBeam;
uniform highp sampler3D uRoom;
uniform vec3 uRoomOrigin,uRoomScale;
uniform vec2 uRoomAxis;
vec3 roomPoint(vec3 p){
    vec3 q=p-uRoomOrigin;
    q.xz=vec2(dot(q.xz,uRoomAxis),dot(q.xz,vec2(-uRoomAxis.y,uRoomAxis.x)));
    return q*uRoomScale;
}
uniform float uNow, uDay, uDusk, uStorm, uDensity, uAerial, uAboard;
uniform mat4 uShadow;
uniform sampler2DShadow uDepthMap;
uniform highp sampler2D uNoise;
uniform sampler2DArray uSky;
uniform float uTexel;
const float TAU=6.28318531;
float sat(float x){return clamp(x,0.,1.);}
float sq(float x){return x*x;}
float cloudLayer(vec3 p) {
    vec2 uv=p.xz*.0018+vec2(-.0006,.00019)*uNow;
    return texture(uNoise,uv).b;
}
float shadeAt(vec3 p,vec3 n){
    vec3 clip=(uShadow*vec4(p+n*.047,1.)).xyz;
    vec3 v=clip*.5+.5;
    float edge=max(max(abs(clip.x),abs(clip.y)),abs(clip.z));
    if(edge>=1.)return 1.;
    v.z-=.00012+.00021*(1.-sat(dot(uSun,n)));
    vec2 a=uTexel*vec2(.35,.86),b=vec2(a.y,-a.x);
    float q=(texture(uDepthMap,vec3(v.xy+a,v.z))+texture(uDepthMap,vec3(v.xy-a,v.z))+
             texture(uDepthMap,vec3(v.xy+b,v.z))+texture(uDepthMap,vec3(v.xy-b,v.z)))*.25;
    return mix(q,1.,smoothstep(.83,.998,edge));
}
vec3 lit(vec3 p,vec3 n,vec3 albedo,float ao,float gloss,float transmission){
    vec3 v=normalize(uEye-p);
    float nl=dot(n,uSun);
    float hemi=sat(.61+.39*n.y);
    float sh=shadeAt(p,n);
    vec3 cell=roomPoint(p+n*mix(.202,.155,uAboard));
    vec3 bounce=vec3(0.);
    float room=1.;
    if(all(lessThan(abs(cell-.5),vec3(.5)))){
        vec3 field=textureLod(uRoom,cell,0.).rgb;
        float sky=field.r;
        bounce=(vec3(1.39,.91,.511)*field.g+vec3(.483,1.13,1.51)*field.b)*uAboard;
        room=mix(.27,1.,smoothstep(.12,.875,sky));
        ao*=room;
    }
    float cloud=mix(.56,1.,smoothstep(.24,.69,cloudLayer(p)));
    float light=(max(0.,nl)+transmission*(.18+.42*max(0.,-nl)))*cloud*sh;
    vec3 amb=uAmbient*mix(vec3(.74,.69,.64),vec3(1.),hemi);
    amb*=mix(vec3(1.19,1.05,.88),vec3(1.),room);
    vec3 diffuse=amb*ao+bounce*(.42+.59*ao)+uDirect*(light*mix(ao,1.,.64));
    vec3 halfV=normalize(v+uSun);
    float spec=pow(max(0.,dot(n,halfV)),mix(14.,74.,gloss))*gloss*sh*max(0.,nl);
    float f=.038+.14*pow(1.-sat(dot(n,v)),4.);
    vec3 col=albedo*albedo*diffuse+spec*uDirect*f;
    if(uFire.w>.001){
        vec3 l=uFire.xyz-p;
        float strength=uFire.w*(.80+.09*sin(uNow*7.4)+.07*sin(uNow*17.));
        col+=albedo*albedo*vec3(5.1,1.98,.49)*(.3+.7*sat(dot(n,normalize(l))))*strength/(.35+dot(l,l));
    }
    if(uHeadlamp.w>.001){
        vec3 d=p-uHeadlamp.xyz;
        float z=dot(d,uBeam.xyz);
        if(z>.01&&z<uHeadlamp.w){
            vec3 axis=normalize(cross(uBeam.xyz,vec3(0.,1.,0.)));
            vec2 q=vec2(abs(dot(d,axis))-.68,dot(d,cross(axis,uBeam.xyz)));
            float cone=length(q/vec2(.38+.39*z,.20+.172*z));
            float gain=(1.-smoothstep(.33,1.24,cone))*(1.-smoothstep(uHeadlamp.w*.71,uHeadlamp.w,z));
            gain*=smoothstep(.0,.23,z)*(.32+.68*sat(dot(n,normalize(-d))))/(.91+.009*z*z);
            col+=gain*albedo*albedo*mix(vec3(3.4,2.72,1.83),vec3(2.56,3.15,3.79),uBeam.w);
        }
    }
    if(uLamp.w>.001){
        vec3 l=uLamp.xyz-p;
        col+=albedo*albedo*vec3(3.9,2.51,1.02)*uLamp.w*(.3+.7*sat(dot(n,normalize(l))))/(.64+dot(l,l));
    }
    return sqrt(max(col,vec3(0.)));
}
vec3 atmosphere(vec3 p,vec3 col){
    vec3 d=p-uEye;float dist=length(d);
    float density=uDensity*(1.-.41*smoothstep(15.,240.,p.y));
    float f=1.-exp(-density*max(0.,dist-3.));
    float sun=pow(max(0.,dot(d/max(.001,dist),uSun)),5.);
    vec3 fog=uFog+vec3(.134,.091,.049)*sun*uDay;
    if(uAerial>.5){
        density*=1.-.39*smoothstep(48.,208.,p.y);
        f=1.-exp(-density*max(0.,dist-590.));
        fog*=vec3(.74,.833,.91);
        f=mix(f,.735,smoothstep(5300.,29500.,dist));
    }
    float lowCloud=smoothstep(24.,85.,p.y)*(1.-smoothstep(122.,189.,p.y));
    float t=lowCloud*smoothstep(60.,420.,dist)*smoothstep(.49,.77,cloudLayer(p))*mix(.38,.63,uStorm);
    f=1.-(1.-f)*(1.-t);
    return mix(col,fog,f);
}
vec3 skyColor(vec3 ray){
    float a=atan(ray.z,ray.x)-atan(uSun.z,uSun.x);
    float y=1.-asin(clamp(ray.y,0.,1.))*.63661977;
    y-=.154*uAerial*smoothstep(-.027,.134,ray.y)*(1.-smoothstep(.137,.62,ray.y));
    float u=fract(a/TAU+.594727);
    float alt=asin(clamp(uSun.y,0.,1.))*.63661977;
    float v=clamp(y+(alt-.5332)*smoothstep(0.,.15,1.-y),.003,.996);
    vec3 noon=textureLod(uSky,vec3(u,v,0.),0.).rgb;
    vec3 evening=textureLod(uSky,vec3(u,clamp(y+(alt-.1406)*.63,.002,.998),2.),0.).rgb;
    vec3 night=textureLod(uSky,vec3(fract(u+.19),y,3.),0.).rgb*vec3(.20,.28,.46);
    vec3 col=mix(noon,evening*vec3(1.18,.95,.82),uDusk);
    col=mix(night,col,uDay);
    vec3 overcast=textureLod(uSky,vec3(u,clamp(y,.004,.992),1.),0.).rgb*mix(vec3(.17,.21,.29),vec3(.83,.89,.94),uDay);
    col=mix(col,overcast,uStorm*.96);
    float sun=max(0.,dot(ray,uSun));
    col+=vec3(1.,.85,.55)*(pow(sun,330.)*.21+smoothstep(.999895,.999976,sun)*1.2)*uDay*(1.-uStorm);
    return mix(uFog,col,smoothstep(-.025,mix(.103,.049,uAerial),ray.y));
}
