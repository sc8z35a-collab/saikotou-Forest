// The pack is the only interface that shows supplies and condition.
// Distances use screen height as a unit so that touches and drawings coincide.
in vec2 vUv;
out vec4 outColor;
uniform highp sampler2DArray uKit,uTiles;
uniform float uOpen,uAspect;
uniform vec2 uStick,uAxis,uFoods;
uniform float uStatus[5];
uniform int uStock[10];
uniform vec3 uFlags;
uniform float uPx;
float sat(float v){return clamp(v,0.,1.);}
float edge(float v){return 1.-smoothstep(-uPx,uPx,v);}
float rounded(vec2 p,vec2 b,float r){
    vec2 q=abs(p)-b+r;
    return length(max(q,0.))+min(max(q.x,q.y),0.)-r;
}
float segment(vec2 p,vec2 a,vec2 b){
    vec2 d=b-a;
    return length(p-a-d*sat(dot(p-a,d)/dot(d,d)));
}
float emblem(int i,vec2 p){
    float s=100.;
    if(i==0){
        p.y+=.001;
        s=min(segment(p,vec2(-.0095,0.),vec2(.0095,0.)),segment(p,vec2(0.,-.0095),vec2(0.,.0095)))-.0039;
    }else if(i==1){
        s=min(length(p-vec2(0.,.004))-.0087,max(abs(p.x)+.56*(-p.y)-.010,max(-p.y-.016,p.y-.003)));
    }else if(i==2){
        s=min(length((p-vec2(0.,.003))*vec2(.94,1.09))-.011,segment(p,vec2(.0,-.006),vec2(.006,-.014))-.0019);
        s=min(s,segment(p,vec2(-.001,-.009),vec2(-.006,-.012))-.0026);
    }else if(i==3){
        s=min(length(p-vec2(0.,.008))-.006,segment(p,vec2(0.,-.011),vec2(0,.007))-.0032);
        s=min(s,segment(p,vec2(.006,-.008),vec2(.011,-.008))-.0015);
    }else{
        s=min(segment(p,vec2(.006,-.013),vec2(-.006,.001)),segment(p,vec2(-.006,.001),vec2(.006,-.001)));
        s=min(s,segment(p,vec2(.006,-.001),vec2(-.005,.013)))-.0024;
    }
    return edge(s);
}
void main(){
    vec2 screen=vec2(vUv.x,1.-vUv.y);
    vec2 q=(screen-vec2(.5,.54))*vec2(uAspect,1.);
    vec3 ivory=vec3(.94,.82,.62);
    if(uOpen<.006){
        vec2 d=(screen-uStick)*vec2(uAspect,1.);
        float a=edge(length(d)-.117)*.075+.28*edge(abs(length(d)-.117)-.0013);
        float thumb=length(d-uAxis*.102);
        a+=.16*edge(thumb-.038)+.27*edge(abs(thumb-.038)-.0014);
        outColor=vec4(vec3(.98,.94,.86),a);
        return;
    }
    float t=smoothstep(0.,1.,uOpen);
    q.y-=.17*(1.-t);
    vec3 shadow=vec3(.034,.035,.026);
    vec3 col=shadow;
    float alpha=(.40+.22*sat(length(q)))*t;
    vec2 p=q+vec2(0.,.049);
    float size=min(.182,(uAspect-.22)/5.72);
    float k=size/.182;
    p/=k;q/=k;
    float panel=rounded(p,vec2(.500,.281),.047);
    vec2 uv=q*vec2(1.31,1.61)+.2;
    vec3 leather=texture(uTiles,vec3(uv,37.)).rgb;
    vec3 canvas=texture(uTiles,vec3(uv*1.62,35.)).rgb;
    if(panel<.0019){
        col=leather*.71;
        col+=.10*edge(abs(panel+.005)-.002);
        col*=mix(.67,1.,smoothstep(-.007,.016,-panel));
        float inset=rounded(p,vec2(.478,.257),.031);
        if(inset<0.)col=mix(col*.54,canvas*vec3(.66,.68,.59),smoothstep(.0,.019,-inset));
        float dash=step(.43,fract((p.x+p.y)*107.));
        col=mix(col,ivory,.64*dash*edge(abs(panel+.013)-.00095));
        vec2 rivet=abs(p)-vec2(.472,.251);
        col=mix(col,vec3(.14,.095,.063),edge(length(rivet)-.009));
        col=mix(col,ivory*(.68-rivet.y*54.),edge(length(rivet)-.006));
        alpha=t;
        // Five enamel dials: health, water, nourishment, warmth, stamina.
        int i=clamp(int(floor(q.x/.133+2.5)),0,4);
        vec2 v=q-vec2((float(i)-2.)*.133,-.244);
        float r=length(v);
        if(r<.042){
            vec3 tone=i==1?vec3(.51,.83,.89):i==2?vec3(.79,.845,.51):i==0?vec3(.93,.51,.39):ivory;
            float s=uStatus[i];
            col=mix(col,shadow*.46,.87*edge(r-.039));
            float ang=fract(atan(v.x,-v.y)/6.283185+1.);
            col=mix(col,mix(ivory*.24,tone,step(ang,s)),edge(abs(r-.0317)-.00245));
            col=mix(col,ivory,emblem(i,v));
        }
        float row=float(q.y>=0.);
        float column=clamp(floor(q.x/.182+2.5),0.,4.);
        if(abs(q.x)<.455&&abs(q.y)<.182){
            int cell=column==4.?8+int(row):int(column+row*4.);
            int count=uStock[cell];
            vec2 d=q-vec2((column-2.)*.182,(row-.5)*.182);
            float pocket=rounded(d,vec2(.0845,.084),.017);
            vec3 rim=mix(leather*.59,canvas*.35,smoothstep(.0,.007,-pocket));
            col=mix(col,rim,edge(pocket));
            col+=.095*edge(abs(pocket+.003)-.0012);
            if(pocket<-.003){
                vec2 item=(d+vec2(0.,.005))/.141+.5;
                float sprite=cell==1?uFoods.x:cell==2?uFoods.y:cell>=8?float(cell+3):float(cell);
                vec4 img=texture(uKit,vec3(clamp(item,.001,.999),sprite));
                bool enabledSlot=count>0||(cell==0&&uFlags.z>.5)||cell==7;
                if(cell==6)enabledSlot=uFlags.x>.5||uFlags.y>.5;
                float a=img.a;
                vec3 icon=img.rgb/max(.02,img.a);
                col*=1.-.5*texture(uKit,vec3(clamp(item-vec2(.023,.042),.001,.999),sprite)).a;
                col=mix(col,enabledSlot?icon*1.11:mix(icon,ivory,.21),a*(enabledSlot?1.:.31));
                if(cell<=5||cell==8){
                    int cap=cell==0?4:cell==4?12:cell==2||cell==8?6:8;
                    float index=floor(d.x/.010+float(cap)*.5);
                    if(index>=0.&&index<float(cap)){
                        float dx=d.x-(index-float(cap)*.5+.5)*.010;
                        float mark=rounded(vec2(dx,d.y-.069),vec2(.00365,.003),.0013);
                        col=mix(col,index<float(count)?ivory:ivory*.26,edge(mark));
                    }
                }else if((cell==7&&count>0)||(cell==6&&uFlags.y>.5)){
                    col=mix(col,vec3(1.,.62,.24),edge(length(d-vec2(.062,-.062))-.006));
                }
            }
        }
    }else{
        alpha=mix(alpha,.9*t,exp(-panel*39.));
    }
    outColor=vec4(col,alpha);
}
