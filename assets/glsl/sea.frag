// COMMON
in vec3 vP;
in float vDepth;
in float vWave;
flat in float vLake;
out vec4 outColor;
uniform sampler2D uWaves;
uniform vec4 uRipples[6];
uniform vec3 uHero;
uniform vec2 uMooring;
uniform vec3 uPosts[17];
uniform int uPostCount;
// RELIEF
// Offshore the perspective mesh is sparse. Resolve the intertidal zone at
// terrain resolution instead of interpolating it across the ocean triangles.
float seabed(vec2 p){
    vec2 z=p+vec2(576,1472);
    if(z.x<0.||z.x>=1152.||z.y<0.||z.y>=2944.)return -56.;
    return floorAt(p);
}
void main(){
    vec3 p=vP;
    vec2 local=p.xz-uMooring;
    float hull=65.;
    if(local.y>-.01&&local.y<43.85&&abs(local.x)<14.){
        float bow=clamp((local.y-25.18)/18.66,0.,1.);
        float beam=4.605-1.177*sq(1.-sat(local.y*.1))-.142*sq((local.y-19.)/21.)
                   -2.088*bow*bow-2.195*pow(bow,5.);
        hull=abs(local.x)-beam;
        if(hull<-.069)discard;
    }
    vec3 toEye=uEye-p;float d=length(toEye);
    vec3 eye=toEye/d;
    float dep=vDepth;
    if(d>44.&&vLake<.5)dep=mix(dep,p.y-seabed(p.xz),smoothstep(44.,97.,d));
    dep=max(.001,dep);
    float t=uNow;
    vec2 uv=p.xz;
    float distant=smoothstep(22.,290.,d);
    vec2 eddy=(texture(uNoise,uv*.0042).rg-.5);
    vec3 longWave=texture(uNoise,uv*.00093+vec2(-.0008,.00036)*t).rgb-.5;
    uv+=eddy*(.45+4.4*distant);
    float scale=mix(1.,.56,vLake);
    mat2 spin=mat2(.82,.572,-.572,.82);
    vec4 a=texture(uWaves,uv*.074+vec2(.006,.020)*t);
    vec4 b=texture(uWaves,spin*uv*.168+vec2(.018,.007)*t+a.rg*.025);
    vec4 c=texture(uWaves,uv*.016+vec2(-.002,.003)*t);
    vec4 flow=texture(uNoise,uv*.049-t*.004);
    vec2 g=(a.xy-.5)*.44+(b.xy-.5)*.25+(c.xy-.5)*.69;
    g+=(vec2(.044,.145)*cos(dot(uv,vec2(.16,.72))+t*1.52)+vec2(-.053,.054)*cos(dot(uv,vec2(-.42,.49))+t*1.085))
       *(1.-smoothstep(45.,178.,d));
    g=mix(g,g*.32+eddy*.33+longWave.rg*.101,distant);
    g*=1.-.76*smoothstep(1500.,5500.,d);
    float wake=0.;
    if(distance(p.xz,uHero.xz)<10.&&d<21.){
        for(int i=0;i<6;i++){
            vec4 r=uRipples[i];
            if(r.w<=0.)continue;
            vec2 delta=p.xz-r.xy;
            float dist=length(delta);
            float swept=(1.-r.w)*2.42*r.z+.092;
            float offset=dist-swept;
            float pulse=exp(-28.*offset*offset)*r.w*r.w*r.z;
            float phase=offset*32.+flow.r*1.3;
            g+=delta/max(.03,dist)*(.42*cos(phase)*pulse);
            wake+=pulse*(.65+.32*sin(phase));
        }
    }
    float under=0.;
    if(vLake<.5&&d<122.&&p.z>1261.&&p.z<1431.&&abs(p.x)<202.){
        for(int i=0;i<17;i++){
            if(i>=uPostCount)break;
            vec2 radial=p.xz-uPosts[i].xy;
            float nearEdge=length(radial)-uPosts[i].z;
            if(nearEdge>3.72)continue;
            float q=nearEdge+.091*sin(dot(radial,vec2(1.314,.78))+1.92*t)+g.y*.125;
            float breakwater=(1.-smoothstep(.02,1.48,q))*smoothstep(-.16,.074,q);
            float crest=sin(8.9*q-2.67*t+flow.g*3.4);
            g+=radial/max(.02,length(radial))*(.214*crest*breakwater);
            wake+=breakwater*(.65+.44*crest)*(.5+.53*flow.b);
            under=max(under,.457*(1.-smoothstep(.03,2.14,q)));
        }
    }
    vec3 n=normalize(vec3(-g.x*scale,1.,-g.y*scale));
    vec3 r=reflect(-eye,n);
    float noV=clamp(dot(n,eye),0.,1.);
    float f=.058+.85*pow(1.-noV,4.1);
    vec3 sky=skyColor(vec3(r.x,abs(r.y),r.z));
    vec3 deep=mix(vec3(.014,.156,.231),vec3(.1,.18,.135),vLake);
    vec3 shallow=mix(vec3(.095,.623,.598),vec3(.28,.42,.32),vLake);
    vec3 color=mix(shallow,deep,1.-exp(-mix(.168,.27,vLake)*dep));
    color*=mix(.28,1.,uDay)*(1.-uStorm*.33);
    color*=.83+.29*flow.b+.12*vWave+.29*longWave.b;
    color+=vec3(.09,.12,.09)*smoothstep(.54,.81,a.b)*exp(-.81*dep)*uDay;
    // The underside blocks the bright sky just beyond the chine.
    float shadowHull=(1.-smoothstep(.1,4.7,hull+g.x*.392))*(1.-smoothstep(2.8,4.16,abs(local.y-21.95)-19.2));
    color*=1.-.53*shadowHull;
    color+=vec3(.058,.06,.069)*uDay*shadowHull*smoothstep(-.04,.11,g.y);
    color=mix(color,sky*vec3(.57,.78,.9),f*(1.-.44*uAerial));
    float shadow=shadeAt(p,n);
    float sh=pow(max(0.,dot(normalize(eye+uSun),n)),278.);
    color+=vec3(1.,.914,.79)*sh*2.55*uDay*(1.-uStorm)*shadow;
    float waterLine=dep+flow.g*.22+g.y*.32;
    float wash=1.-smoothstep(.09,.39,waterLine+.081*sin(1.26*t+flow.b*4.));
    float curling=sin(dep*7.16+t*1.66+flow.r*3.28+.3*sin(uv.x*.65));
    float breaker=smoothstep(.62,.98,curling)*smoothstep(.08,.39,dep)*(1.-smoothstep(.58,1.87,dep));
    float foam=clamp(wash*.95+breaker*.81+smoothstep(.77,1.35,vWave)*.49,0.,1.);
    float lace=smoothstep(.51,.93,.49*a.b+.28*b.b+.34*c.b+.53*foam-.11);
    foam=clamp(foam*(.22+1.16*lace+.18*(flow.r-.5)),0.,1.)*(1.-vLake);
    float swell=mix(.9,.25,smoothstep(.37,1.9,dep+eddy.x*1.8+longWave.r*2.1));
    float spray=(1.-smoothstep(1.7,4.6,dep))*(.849+1.57*eddy.y+longWave.r*.37)*swell;
    spray+=.39*smoothstep(.54,.87,.52+eddy.x*.89+longWave.g*.39)*
           smoothstep(.63,1.42,dep)*(1.-smoothstep(1.61,3.41,dep));
    foam=mix(foam,spray,smoothstep(105.,520.,d))*(1.-vLake);
    foam=clamp(foam+.71*wake*smoothstep(.28,.66,a.b),0.,1.);
    color=mix(color,vec3(.91,.955,.95)*mix(.21,1.,uDay),foam);
    color*=mix(.62,1.,shadow)*(1.-under);
    float alpha=mix(.19,.99,1.-exp(-1.46*dep))+f*.48+foam;
    outColor=vec4(atmosphere(p,color),clamp(alpha+.68*uAerial,.18,1.));
}
