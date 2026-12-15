#include "launch.hpp"
namespace isle::yard {
void Launch::hull(){
    float tail=-half+.296f;
    float wd=windshield;
    float top=roof-.357f;
    auto ridge=[&](float s,float a,float b,vec2 u,vec2 v,int tile,vec3 paint){
        vec3 p(s*u.x,u.y,a),q(s*v.x,v.y,a);
        face(p,q,q+Z*(b-a),p+Z*(b-a),tile,paint,safe(vec3(s*(v.y-u.y),u.x-v.x,0)));
    };
    for(float s:signs){
        // Three long creases around the central pressure hull.
        ridge(s,tail,wd,{w-.463f,.199f},{w-.137f,.442f},Carbon,ink);
        ridge(s,tail,wd,{w-.137f,.442f},{w,.586f},Titanium,accent);
        ridge(s,tail,wd,{w,.586f},{w,y},Satin,storm);
        ridge(s,tail,wd,{w,top},{w-.226f,roof-.084f},kind==1?Titanium:Gel,color);
        ridge(s,tail,wd,{w-.226f,roof-.084f},{w-.51f,roof},Gel,color);
        line({s*(w-.193f),roof-.117f,tail},{s*(w-.193f),roof-.117f,wd},.016f,Titanium,edge,6);
        sidePanel(s);pod(s);
    }
    box({0,.357f,(wd+tail)*.5f},{(w-.393f)*2,.329f,wd-tail},Carbon,ink);
    floor(-w,w,tail,wd,y,.176f,Carbon,deck);
    soft({0,(y+roof)*.5f,-half+.26f},{2*w-.17f,roof-y+.1f,.543f},.201f,kind==1?Titanium:Gel,color,true,2);
    // Separate rear hatches with a gasket, service handles and latches.
    soft({0,1.759f,-half-.031f},{2.717f,2.284f,.163f},.081f,Carbon,ink);
    soft({0,1.761f,-half-.109f},{2.571f,2.147f,.144f},.068f,Titanium,edge);
    for(float s:signs){
        soft({s*.622f,1.761f,-half-.167f},{1.226f,2.016f,.138f},.066f,kind==1?Titanium:Gel,color);
        box({s*.683f,1.245f,-half-.239f},{.789f,.42f,.043f},Vent,ink);
        for(int n=0;n<5;n++)box({s*.683f,1.077f+n*.081f,-half-.261f},{.822f,.026f,.039f},Satin,edge);
        for(float d:signs){
            soft({s*1.191f,1.838f+d*.603f,-half-.212f},{.255f,.118f,.188f},.053f,Satin,accent);
            line({s*.213f,1.97f+d*.164f,-half-.302f},{s*.213f,1.97f+d*.164f,-half-.237f},.024f);
        }
        line({s*.213f,1.806f,-half-.302f},{s*.213f,2.134f,-half-.302f},.026f);
        box({s*.627f,2.538f,-half-.238f},{.722f,.063f,.029f},Marker,lum);
    }
    box({0,.68f,-half+.152f},{w*1.902f,.483f,.25f},Satin,accent);
    for(float s:signs){
        soft({s*(w-.399f),1.799f,-half+.056f},{.465f,1.89f,.216f},.085f,Titanium,accent);
        for(int j=0;j<4;j++)box({s*(w-.396f),1.163f+.084f*j,-half-.054f},{.314f,.038f,.018f},Marker,j==1?lum:ink);
        box({s*(w-.396f),2.511f,-half-.054f},{.168f,.093f,.014f},Marker,{1.36f,.049f,.029f});
    }
    float aft=-half+1.57f,front=-1.06f;
    float cut=kind==1?.482f:kind==2?1.227f:.82f;
    auto panel=[&](float l,float r,float a,float b,vec3 paint){
        box({(l+r)*.5f,roof-.063f,(a+b)*.5f},{r-l,.126f,b-a},Gel,paint,true);
    };
    panel(-w+.502f,w-.502f,tail,aft,color);
    panel(-w+.502f,w-.502f,front,wd,color);
    for(float s:signs){
        float e=w-.5f;
        panel(s<0?-e:cut,s<0?-cut:e,aft,front,color);
        float width=kind==0?.863f:kind==1?.661f:1.238f;
        float a=kind==2?-.835f:-.472f;
        soft({s*.639f,roof+.021f,a},{width,.085f,1.167f},.042f,kind==1?Titanium:Gel,kind==1?steel:accent);
        box({s*.674f,roof+.067f,a},{width-.173f,.014f,.73f},Vent,ink);
        for(int i=0;i<8;i++)box({s*.674f,roof+.082f,a-.346f+.095f*i},{width-.156f,.024f,.027f},Satin,accent);
        strip({s*(w-.574f),roof+.005f,tail},{s*(w-.574f),roof+.005f,wd},.013f,.036f,Copper,edge);
    }
    vec3 skylight(0,roof-.037f,(front+aft)*.5f);
    plate(skylight,X*(cut*2),Z*(front-aft),Clear,blue,up);
    barrier(skylight,{cut*2,.074f,front-aft});
    for(float s:signs){
        strip({s*cut,roof,aft},{s*cut,roof,front},.067f,.086f,Titanium,edge);
        strip({-cut,roof,s<0?aft:front},{cut,roof,s<0?aft:front},.059f,.094f,Titanium,edge);
    }
    if(kind==1){
        soft({0,roof+.056f,(front+aft)*.5f},{1.183f,.187f,front-aft+.167f},.086f,Titanium,steel);
        ring({0,roof+.162f,(front+aft)*.5f},up,.486f,.022f,Chrome,storm,36);
    }
    if(kind==2)for(int j=1;j<=3;j++)
        box({0,roof-.028f,mix(aft,front,j*.25f)},{cut*2,.083f,.056f},Copper,bronze);
    shelter(-w,w,tail,1.258f,y-.195f,roof-.054f);
    canopy();hatch();legs();
}
void Launch::sidePanel(float s){
    float top=roof-.357f,tail=-half+.291f;
    float x=w*s,x0=door-opening*.5f,x1=door+opening*.5f;
    int paint=kind==1?Titanium:Gel;
    auto body=[&](float a,float b,float h0,float h1){
        if(b-a<.006f)return;
        vec3 center(x-.055f*s,(h0+h1)*.5f,(a+b)*.5f);
        box(center,{.11f,h1-h0,b-a},paint,color,true);
        if(h1-h0<.423f)return;
        box({x,h0+.191f,center.z},{.028f,.378f,b-a},Satin,accent);
        box({x,h0+.397f,center.z},{.026f,.023f,b-a},Copper,edge);
        if(b-a<.457f)return;
        int panels=max(1,int(round((b-a)/1.268f)));
        for(int j=0;j<panels;j++){
            float depth=(b-a)/panels,mid=a+(j+.5f)*depth;
            soft({x+.009f*s,h1-.452f,mid},{.016f,.503f,depth-.133f},.008f,Titanium,storm);
            soft({x+.018f*s,h1-.452f,mid},{.019f,.487f,depth-.151f},.009f,paint,color);
            for(float sign:signs){
                vec3 bolt(x+.03f*s,h1-.637f,mid+sign*(depth*.5f-.14f));
                line(bolt,bolt+X*(s*.01f),.019f,Chrome,storm,7,true);
            }
            box({x+.012f*s,h0+.691f,mid},{.039f,.196f,min(.72f,depth-.127f)},Vent,storm);
        }
    };
    if(s==side){
        body(tail,x0,y,top);body(x1,windshield,y,top);
        body(x0,x1,y+2.17f,top);
        for(float sign:signs){
            float a=door+sign*(opening*.5f+.046f);
            soft({x,y+1.049f,a},{.192f,2.134f,.096f},.043f,Titanium,accent);
            box({x+.105f*s,y+1.052f,a},{.027f,2.092f,.025f},Chrome,edge);
        }
        soft({x,y+2.202f,door},{.206f,.133f,opening+.191f},.046f,Titanium,accent);
        box({x,y+2.123f,door},{.167f,.023f,1.077f},kind==0?Cool:Warm,lum);
        // Sliding hatch is recessed in the double skin beside the entry.
        box({x-.202f*s,y+1.079f,x0-.181f},{.090f,2.151f,.548f},Satin,edge);
        box({x-.201f*s,y+1.095f,x0+.066f},{.113f,2.166f,.064f},Rubber,ink,true);
        for(int j=0;j<5;j++)box({x+.104f*s,y+1.054f+j*.046f,x0-.2f},{.017f,.024f,.067f},Marker,j==4?ice:amber);
        box({x+.066f*s,y+1.14f,x0-.204f},{.091f,.36f,.159f},Titanium,ink);
    }else{
        body(tail,x0,y,top);body(x1,windshield,y,top);
        body(x0,x1,y,1.531f);body(x0,x1,2.35f,top);
        plate({x,1.941f,door},Z*opening,up*.83f,Clear,blue,X*s);
        barrier({x,1.941f,door},{.14f,.83f,opening});
        for(float d:signs){
            box({x,1.941f+d*.387f,door},{.137f,.064f,opening},Titanium,accent);
            box({x,1.941f,door+d*(opening*.5f-.03f)},{.11f,.827f,.069f},Titanium,accent);
        }
    }
}
void Launch::hatch(){
    float outside=w+2.387f;
    constexpr int steps=7;
    float t=(outside-w)/steps;
    float width=opening-.043f;
    vec3 start(side*outside,.019f,door),end(side*(w-.019f),y,door);
    for(int j=0;j<steps;j++){
        vec3 c=mix(start,end,(j+.5f)/steps);
        c.y=(j+1)*y/steps;
        box(c-up*.059f,{t+.017f,.119f,width},Titanium,accent);
        box(c-up*.001f,{t*.83f,.009f,width-.112f},Vent,storm);
        for(float s:signs){
            box(c+Z*(s*(width*.5f-.07f)),{.166f,.015f,.026f},Marker,lum);
            line(c+Z*(s*.51f)+X*(side*t*.38f),c+Z*(s*.51f)+X*(side*t*.38f)+up*.016f,.014f,Chrome,chrome,7,true);
        }
    }
    auto x=plane((start+end)*.5f)+ship.site.center;
    ship.floors.push_back({x,{outside-w+.047f,width},side>0?ship.base+y:ship.base,
                          side>0?ship.base:ship.base+y,true});
    for(float s:signs){
        auto a=start+Z*(s*opening*.5f),b=end+Z*(s*opening*.5f);
        strip(a,b,.147f,.067f,Titanium,edge);
        line(b+X*(side*.056f),b+X*(side*.756f)-up*.201f,.058f,Titanium,storm,9,true);
        line(b+X*(side*.756f)-up*.205f,a,.035f,Chrome,chrome);
        if(kind==1||s<0){
            line(a,a+up*.844f,.026f);
            line(b,b+up*.844f,.034f);
            line(a+up*.844f,b+up*.844f,.035f,Titanium,edge,9,true);
            for(int k=0;k<5;k++)barrier(mix(a,b,(k+.5f)/5)+up*.444f,{.487f,.875f,.067f},false);
        }
    }
}
void Launch::legs(){
    for(float s:signs)for(float d:signs){
        vec3 foot((w-.431f)*s,.059f,d*(half-1.599f));
        soft(foot,{.563f,.135f,1.221f},.059f,Carbon,ink,true);
        for(float t:signs){
            vec3 a=foot+Z*(t*.397f),b=foot-X*(s*.263f)+Z*(t*.118f)+up*.436f;
            line(a,b,.069f,Titanium,steel,10,true);
            line(a,mix(a,b,.48f),.099f,Satin,storm,12,true);
            line(a-X*.156f,a+X*.156f,.098f,Chrome,steel,9,true);
        }
    }
}
void Launch::pod(float s){
    // Octagonal nacelle, aft nozzle and split intake with recessed vanes.
    float front=door-opening*.5f-.263f,back=-half+.023f,mid=.5f*(front+back);
    float extent=front-back;
    float width=kind==1?1.026f:1.072f,height=kind==0?1.809f:1.896f;
    float x=(w+width*.5f+.034f)*s;
    vec3 base(x,1.708f,0);
    auto point=[&](int i,float z,float k){
        static constexpr vec2 outline[]={{-.72f,-1},{.72f,-1},{1,-.777f},{1,.739f},
                                          {.695f,1},{-.704f,1},{-1,.744f},{-1,-.774f}};
        vec2 q=outline[i%8]*vec2(width,height)*k*.5f;
        return base+vec3(q,z);
    };
    auto band=[&](float a,float b,float sa,float sb,int tile,vec3 tone){
        for(int j=0;j<8;++j){
            auto p=point(j,a,sa),q=point(j+1,a,sa);
            face(p,q,point(j+1,b,sb),point(j,b,sb),tile,tone);
        }
    };
    barrier({x,base.y,mid},{width,height,extent});
    box({s*w,base.y,mid},{.348f,1.209f,extent*.91f},Carbon,ink);
    band(front,front-.071f,.794f,.941f,Titanium,edge);
    band(front-.071f,front-.233f,.941f,1.f,Satin,accent);
    band(front-.233f,front-.281f,1.f,.998f,Rubber,seal);
    band(front-.281f,mid,1,1,Gel,color);
    band(mid,mid-.032f,1.f,.99f,Titanium,storm);
    band(mid-.032f,back+.818f,.99f,.907f,Gel,color);
    band(back+.818f,back+.627f,.907f,.883f,Satin,accent);
    band(back+.627f,back+.261f,.883f,.865f,Carbon,ink);
    band(back+.261f,back,.865f,.703f,Titanium,edge);
    for(int i=0;i<4;i++)band(back+.283f+i*.08f,back+.319f+i*.08f,.904f,.889f,Titanium,steel);
    for(int j=0;j<8;++j){
        face(point(j,front,.794f),point(j+1,front,.794f),point(j+1,front-.116f,.713f),
             point(j,front-.116f,.713f),Titanium,ink);
        line(point(j,front,.779f),point(j+1,front,.779f),.022f,Chrome,steel);
    }
    box(base+Z*(front-.158f),{.764f,1.41f,.101f},Rubber,seal);
    box(base+Z*(front-.045f),{.78f,.078f,.151f},Titanium,storm);
    for(float d:signs){
        vec3 intake=base+vec3(0,d*.351f,front-.076f);
        for(int i=0;i<7;i++){
            vec3 p=intake+up*((i-3)*.073f);
            box(p,{width*.61f,.037f,.071f},Satin,storm);
            box(p+up*.017f+Z*.036f,{width*.599f,.008f,.007f},Chrome,steel);
        }
        vec3 nozzle=base+vec3(0,d*.308f,back-.023f);
        box(base+Z*(back+.068f),{.709f,1.337f,.121f},Satin,ink);
        line(nozzle,nozzle+Z*.16f,.276f,Vent,seal,24,true);
        ring(nozzle,Z,.262f,.033f,Titanium,steel,24);
        ring(nozzle-Z*.006f,Z,.191f,.021f,Marker,lum*.73f,24);
        ring(nozzle-Z*.016f,Z,.118f,.029f,Titanium,storm,16);
        for(int j=0;j<12;j++){
            float a=tau*j/12;
            line(nozzle-Z*.014f,nozzle+vec3(.192f*cos(a),.192f*sin(a),-.013f),.008f,Titanium,storm,4);
        }
    }
    for(int j=0;j<7;j++){
        vec3 p(x+s*width*.494f,1.597f,mid+.165f+j*.139f);
        box(p,{.033f,.466f,.092f},Carbon,ink);
        line(p+up*.218f+X*(.021f*s),p-up*.22f+X*(.021f*s),.011f,Chrome,steel,4);
    }
    for(int i=0;i<2;i++){
        float z=mid-.286f+i*.452f;
        soft({x,2.596f,z},{.769f,.092f,.372f},.043f,Satin,accent);
        box({x,2.647f,z},{.62f,.024f,.29f},Vent,storm);
    }
}
void Launch::canopy(){
    // The cockpit is a loft of matching horizontal sections. The transparent
    // windshield really closes the space between the sill and roof panel.
    struct Rib {float z,w,chin,sill,rail,peak,across;};
    const Rib root{windshield,w,.588f,1.412f,roof-.361f,roof,w-.485f};
    const Rib pearl[]={
        root,{1.65f,w-.011f,.585f,1.941f,2.873f,3.272f,1.401f},
        {2.443f,1.828f,.595f,1.637f,2.782f,3.148f,1.397f},
        {3.148f,1.755f,.617f,1.447f,2.639f,2.96f,1.385f},
        {4.224f,1.561f,.67f,1.311f,1.914f,2.074f,1.359f},
        {5.11f,1.411f,.745f,1.224f,1.376f,1.478f,1.197f},
        {half,1.327f,.795f,1.24f,1.268f,1.287f,1.091f}
    };
    const Rib alloy[]={
        root,{1.406f,1.958f,.582f,1.872f,3.007f,3.415f,1.462f},
        {2.252f,1.948f,.583f,1.579f,2.989f,3.406f,1.479f},
        {2.732f,1.873f,.62f,1.337f,2.847f,3.272f,1.475f},
        {3.598f,1.843f,.639f,1.172f,2.218f,2.57f,1.449f},
        {4.545f,1.694f,.736f,1.265f,1.933f,2.062f,1.449f},
        {half,1.518f,.854f,1.274f,1.295f,1.326f,1.326f}
    };
    const Rib liner[]={
        root,{1.584f,2.002f,.592f,1.768f,2.839f,3.266f,1.502f},
        {2.325f,1.944f,.623f,1.567f,2.746f,3.191f,1.455f},
        {3.241f,1.912f,.633f,1.388f,2.602f,3.026f,1.439f},
        {4.201f,1.857f,.681f,1.118f,2.423f,2.659f,1.424f},
        {5.487f,1.728f,.798f,1.204f,2.262f,2.342f,1.417f},
        {half,1.605f,.863f,1.287f,1.314f,1.334f,1.363f}
    };
    const auto* profile=kind==0?pearl:kind==1?alloy:liner;
    const int post=kind==2?2:1;
    const int shade=kind==1?Titanium:Gel;
    for(int i=0;i<6;++i){
        Rib a=profile[i],b=profile[i+1];
        float mid=(a.z+b.z)*.5f;
        bool window=i>=post,visor=i>=3;
        for(float s:signs){
            auto profileAt=[&](Rib r){
                return std::array<vec3,7>{{{0,.19f+.046f*r.z,r.z},
                    {s*(r.w-.287f),r.chin-.171f,r.z},{s*r.w,r.chin,r.z},
                    {s*r.w,r.sill,r.z},{s*(r.w-.137f),r.rail,r.z},{s*r.across,r.peak,r.z},
                    {0,r.peak+.054f,r.z}}};
            };
            auto p=profileAt(a),q=profileAt(b);
            for(int j=0;j<6;j++){
                // The two taller noses have a separate, nearly vertical
                // windscreen below the sun visor, down to the forward gasket.
                bool glass=window&&(j==3||(j>=4&&visor&&(i<5||kind!=0)));
                vec3 n=safe(cross(q[j]-p[j],p[j+1]-p[j])*(-s));
                face(p[j],q[j],q[j+1],p[j+1],glass?Clear:j<=1?Satin:shade,
                     glass?blue:j<=1?accent:color,n);
            }
            if(i==5)for(int j=0;j<6;++j){
                vec3 c=q[j],d=q[j+1];
                face(c,d,vec3(0,d.y,d.z),vec3(0,c.y,c.z),j<2?Satin:j==2?shade:Clear,
                     j<2?accent:j==2?color:blue,Z);
            }
            vec3 rim=p[2]+up*.309f,tip=q[2]+up*.309f;
            face(p[2]+X*s*.021f,q[2]+X*s*.021f,tip+X*s*.021f,rim+X*s*.021f,Satin,accent,X*s);
            line(rim+X*s*.021f,tip+X*s*.021f,.026f,Chrome,edge);
            line(p[2],q[2],.054f,Satin,accent);
            // Continuous cockpit coaming hides the fronts of the consoles.
            vec3 top=p[3]+X*s*.006f,cap=q[3]+X*s*.006f;
            strip(top,cap,.111f,.147f,Titanium,ink);
            strip(top-up*.122f,cap-up*.122f,.138f,.126f,shade,color);
            if(i==post||i==3||i==5)
                strip(p[3]-up*.174f,p[2]+up*.347f,.012f,.019f,Titanium,storm);
            if(i<post){
                strip(p[2]+up*.636f,q[2]+up*.636f,.134f,.069f,Vent,storm);
                vec3 mid=mix(p[3],q[3],.531f);
                line(mid,mid+X*(s*.043f),.046f,Chrome,steel,8,true);
            }
            line(p[3],q[3],.049f,Titanium,storm);
            if(kind==2)line(p[3]-up*.062f,q[3]-up*.062f,.043f,Copper,edge);
            line(p[5],q[5],kind==1?.103f:kind==2?.097f:.069f,shade,color);
            if(i>=post&&i<=2){
                strip(p[4],q[4],.173f,.245f,shade,color);
                line(p[4]-up*.088f,q[4]-up*.088f,.036f,Titanium,ink);
                if(i==2)strip(q[4],q[5],.119f,.165f,shade,color);
            }
            if(i==3&&kind!=1){
                // Cast shoulders flow into the sides of the windscreen.
                vec3 cut=mix(q[4],p[4],.581f);
                face(p[5]+up*.022f,cut+X*(s*.019f),p[4]+X*(s*.022f),p[5]+up*.022f,
                         shade,color,safe(vec3(s,.661f,.331f)));
                strip(p[5],cut,.054f,.089f,shade,color);
                line(p[4],cut,.053f,shade,color);
                line(cut,q[5],.042f,Titanium,storm);
            }
            if(i==5){
                line(p[4],p[5],.053f,Satin,accent);
                if(kind!=0){
                    line(q[5],q[6],.068f,shade,color);
                    line(q[5]+Z*.028f+up*.047f,q[6]+Z*.028f+up*.047f,.022f,Copper,edge);
                    line(p[5],q[5],.042f,Titanium,ink);
                    line(q[4],q[5],.046f,Titanium,edge);
                }
                strip(p[4],p[3],.092f,.119f,shade,color,X);
            }
            if(i>=3)line(p[5]-X*(.082f*s),q[5]-X*(.082f*s),.037f,Titanium,storm);
            if(kind==2||kind==1)line(p[4],q[4],kind==1?.073f:.052f,kind==1?Satin:Copper,edge);
            if(i==post||i==5||(kind==1&&i==3)){
                strip(p[3],p[4],.183f,kind==1?.227f:.17f,shade,color,X);
                if(i==post){
                    vec3 low=p[3]+X*(s*.007f),high=p[4];
                    vec3 lower=low+Z*.739f-up*.318f;
                    face(low,lower,high+Z*.129f,high,shade,color,X*s);
                    strip(lower,high+Z*.129f,.099f,.083f,Titanium,edge,X);
                }
                line(p[4],p[5],.072f,shade,color);
            }
            if(i==3||i==5||(i==4&&kind==1))line(p[5],p[6],kind==0?.037f:.072f,shade,color);
            if(kind==1&&i>=3)line(p[6],q[6],.051f,Titanium,steel);
            if(i==4){
                // Lower gasket, paired wiper arms and a polished rim.
                line(q[5],q[6],.036f,Titanium,ink);
                vec3 a=mix(p[5],p[6],.365f),b=mix(q[5],q[6],.791f);
                vec3 shift=up*.043f+Z*.047f;
                line(b+shift,mix(a,b,.472f)+shift,.018f,Titanium,ink);
                line(mix(p[5],p[6],.376f)+shift,mix(q[5],q[6],.624f)+shift,.014f,Rubber,ink,5);
            }
            if(i<3){
                float u=(a.across+b.across)*.319f;
                strip({s*u,a.peak+.05f,a.z},{s*u,b.peak+.05f,b.z},.036f,kind==2?.729f:.411f,
                    Satin,accent);
            }
            barrier({(a.w+b.w-.13f)*s*.5f,y+1.12f,mid},{.192f+abs(a.w-b.w),2.35f,b.z-a.z});
        }
        if(i<4){
            floor(-b.w,b.w,a.z,b.z,y,.116f,Carbon,deck);
            float low=min(a.peak,b.peak);
            barrier({0,low+.13f,mid},{b.w*2,.27f,b.z-a.z});
        }
    }
    vec3 railBase(0,1.132f,half+.039f);
    strip(railBase-X*1.326f,railBase+X*1.326f,.241f,.054f,Titanium,accent);
    // The long padded dashboard follows the rake behind the nose.
    soft({0,1.402f,3.452f},{2.918f,.254f,.878f},.098f,Leather,ink);
    soft({0,1.259f,4.053f},{2.704f,.186f,.941f},.081f,Carbon,ink);
    for(float s:signs){
        strip({s*1.48f,1.458f,3.22f},{s*1.315f,1.247f,4.529f},.124f,.148f,Leather,storm);
        for(int j=0;j<4;j++)box({s*(.43f+j*.166f),1.542f,3.458f},{.118f,.017f,.272f},Vent,storm);
    }
    for(float s:signs){
        // Utility access panels and recessed pin fasteners below the glazing.
        vec3 a(s*(w+.071f),1.638f,.739f);
        soft(a,{.083f,.665f,.183f},.031f,Satin,accent);
        for(int j=-1;j<=1;j++){
            vec3 q=a+up*(j*.19f)+X*(s*.043f);
            line(q,q+X*(s*.019f),.034f,Chrome,steel,8,true);
            line(q+X*(s*.02f),q+X*(s*.023f),.017f,Rubber,ink,6,true);
        }
    }
    // The approach lights, tow rings, hatch catches and tinted lip
    // sit on the nose, below both pilots' lines of sight.
    for(float s:signs){
        vec3 at(s*.304f,.766f,half-.117f);
        soft(at,{.238f,.12f,.33f},.041f,Carbon,ink);
        ring(at+Z*.153f,X,.07f,.018f,Chrome,chrome,13);
        vec3 stripEnd(s*(profile[6].w-.163f),.876f,half+.055f);
        line(stripEnd,stripEnd+up*.206f,.021f,Titanium,edge);
        for(float d:signs)
            line(stripEnd+up*(.104f+d*.089f),stripEnd+up*(.104f+d*.089f)+Z*.01f,.026f,Chrome,chrome,8,true);
        for(int j=0;j<5;j++){
            vec3 a(s*(.294f+.118f*j),.967f,half+.108f);
            box(a,{.077f,.017f,.013f},j==4?Marker:Vent,j==4?lum:seal);
        }
    }
    float console=profile[3].z;
    barrier({0,1.3f,(console+half)*.5f},{2*profile[4].w,1.82f,half-console});
    for(float s:signs){
        vec3 p((profile[6].w-.451f)*s,1.002f,half+.017f);
        soft(p,{.731f,.362f,.213f},.09f,Satin,ink);
        soft(p+Z*.101f,{.426f,.154f,.058f},.027f,Chrome,chrome);
        for(int i=-1;i<=1;i++)box(p+Z*.134f+X*(i*.104f),{.086f,.092f,.015f},Cool,lamp);
        strip(p+Z*.066f+up*.19f-X*(s*.429f),p+Z*.066f+up*.19f+X*(s*.421f),.032f,.029f,Titanium,edge);
    }
    soft({0,1.021f,half+.012f},{kind==0?1.014f:1.526f,.401f,.177f},.075f,Satin,accent);
    box({0,1.108f,half+.104f},{.728f,.053f,.012f},Vent,storm);
    if(kind==2)box({0,1.274f,half+.019f},{3.158f,.066f,.067f},Copper,bronze);
    shelter(-w+.136f,w-.136f,1.217f,console+.232f,y-.168f,roof-.17f);
}
void makeLaunch(Vessel& v,int id){
    Launch l(v,id);
    l.hull();l.interior(true);
    if(id==0)l.lab();
    if(id==1)l.freighter();
    if(id==2)l.cabin();
}
} // namespace isle::yard
