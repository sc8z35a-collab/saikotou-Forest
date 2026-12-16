#include "civil.hpp"

namespace isle::yard {
// Wrap the lower nose and canopy as one continuous volume. Intermediate
// sections at the shoulders carry the change from bow width to door width.
void Civil::nose(int style){
    struct Bow {float half,sill,base,sweep,rake,shoulder,topcut;};
    static constexpr Bow forms[]={
        {.797f,.562f,.243f,2.48f,.823f,1.117f,.346f},
        {1.273f,.794f,.271f,1.274f,.562f,.548f,.257f},
        {},{1.078f,.141f,.327f,.311f,.063f,.445f,.497f},
        {.911f,.363f,.226f,2.141f,.463f,.836f,.328f},
        {.952f,.729f,.235f,.123f,.057f,.329f,.28f},
        {1.061f,.435f,.234f,2.31f,.426f,.985f,.292f}
    };
    auto f=forms[style];
    bool bubble=style==4,utility=style==0,shuttle=style==3,boxy=style==5,van=style==1;
    float start=.037f,corner=style==3?.216f:.135f;
    float sill=y+f.sill,top=h-(utility?.332f:van?.127f:shuttle?.139f:boxy?.251f:.097f);
    float cheek=front,lead=utility?.343f:start;
    float base=y-f.base;
    vec3 belt=bubble?trim:van?trim:shuttle?metal:paint;
    int bottomMat=shuttle?Titanium:outer;
    // Vertical stem, chine and belly. Above the belt everything is glass
    // or a narrow structural member, including the angled quarter panes.
    loft({{start,f.half,y+.021f,sill,.106f},
          {f.shoulder,w-(utility?.453f:0),base+.031f,sill,corner},
          {cheek,w,base,sill,corner}},bottomMat,belt,0.f,shuttle?1:4,true,false,true);
    float gap=van?.069f:utility?.041f:shuttle?.016f:bubble?.105f:.035f;
    vec3 ribbon=van?metal:shuttle?trim:bubble?pine:style==6?trim:ink;
    loft({{.029f,f.half+.007f,sill-.121f,sill-.121f+gap,.012f},
          {f.shoulder,w-(utility?.453f:0)+.007f,sill-.121f,sill-.121f+gap,.012f},
          {cheek,w+.007f,sill-.121f,sill-.121f+gap,.012f}},van?Enamel:bubble?Walnut:Titanium,ribbon,.05f,1,true,false,true);
    if(van)loft({{.021f,f.half+.011f,sill-.069f,sill+.062f,.031f},
             {f.shoulder,w+.011f,sill-.069f,sill+.062f,.031f},
             {cheek,w+.011f,sill-.069f,sill+.062f,.031f}},Gel,paint,.1f,2,true,false,true);
    if(bubble||style==6){
        loft({{.063f,f.half-.045f,y+.003f,sill-.247f,.039f},
              {f.shoulder+.112f,w-.059f,base+.043f,sill-.221f,.183f},
              {cheek,w-.059f,base-.036f,sill-.21f,.174f}},Gel,bubble?paint:trim,0,5,true,false,true);
    }
    if(utility){
        // The central glass and cockpit sit high between two cheek pods.
        loft({{.019f,.691f,y+.117f,sill+.105f,.13f},{.421f,.843f,y-.028f,sill+.141f,.144f}},Satin,metal,0,1);
    }
    vec3 glass=utility?vec3(.152f,.222f,.236f):bubble?vec3(.614f,.566f,.479f):glassBlue;
    vec3 mullion=shuttle?metal:boxy?graf:utility?paint:bubble?paint:paint;
    float beam=boxy?.025f:shuttle?.104f:utility?.071f:bubble?.051f:.054f;
    int segments=bubble?16:style==6?8:5;
    auto point=[&](int j,float s,int side){
        float t=float(j)/segments;
        float height=mix(sill,top,bubble?sin(t*pi*.5f):t);
        float z=lead+f.sweep*(bubble?1.f-cos(t*pi*.5f):shuttle?ramp(.79f,1.f,t):utility?max(0.f,t-.239f)*1.31f:t);
        float dx=bubble?.083f*square(t):utility?.164f*t:van?.116f*t:.029f*t;
        float half=f.half+dx;
        if(style==6)half+=.148f*sin(t*pi);
        float sideWidth=w-(utility?.453f:0);
        float turn=utility?1.05f:shuttle?.47f:boxy?.343f:bubble?.726f:style==6?.788f:.558f;
        float sideZ=mix(turn,front-.107f,sat((z-turn*.78f)/(front-turn*.48f)));
        switch(side){
            case 0:return vec3(s*half,height,z);
            case 1:return vec3(s*mix(sideWidth,w-(utility?.167f:0),t),height,sideZ);
            default:return vec3(s*(w-(utility?.104f*t:0.f)),height,front);
        }
    };
    // A thin anti-glare liner below the centre glass and an eyebrow over it.
    for(int j=0;j<segments;j++){
        for(int section=-1;section<=1;++section)for(float s:signs){
            if(section<0&&s<0)continue;
            vec3 a=point(j,section<0?-1:s,max(0,section)),b=point(j,s,section+1);
            vec3 u=point(j+1,section<0?-1:s,max(0,section)),v=point(j+1,s,section+1);
            vec3 hint=section<0?vec3(0,.45f,-1):vec3(s,.1f,section==0?-.631f:0.f);
            vec3 n=safe(cross(b-a,u-a));
            if(dot(hint,n)<0)n=-n;
            bool opaque=(shuttle&&section<0&&j<2)||(utility&&section==1);
            face(a,b,v,u,opaque?outer:Clear,opaque?(shuttle?trim:paint):glass,n);
            if(!j||j==segments-1){
                vec3 left=!j?a:u,right=!j?b:v;
                strip(left,right,beam*1.82f,beam*1.31f,outer,mullion);
                line(left+n*(beam*.723f),right+n*(beam*.723f),.013f,Rubber,graf,6);
            }
            if(section>=0&&!(boxy&&section==0)){
                float r=beam*(section==1?.57f:.694f);
                if(!boxy||!section)line(a,u,r,Satin,mullion,8,true);
                if(section==1&&!boxy){
                    strip(b,v,beam*1.381f,.118f,outer,paint,X);
                    line(b-X*(s*.067f),v-X*(s*.067f),.012f,Rubber,coal,6);
                }
            }
            if(section<0){
                if(van||shuttle)for(float f:{.16f,.84f}){
                    vec3 l=mix(a,b,f),r=mix(u,v,f);
                    strip(l,r,beam*1.12f,beam*1.22f,Satin,mullion,X);
                    line(l+n*.029f,r+n*.029f,.014f,Rubber,ink,5);
                }
                if((utility&&j==1)||(shuttle&&j==3)||(van&&j==segments-1))
                    strip(a,b,beam,beam,Satin,paint);
            }
        }
    }
    vec3 a=point(segments,1,0),b=point(segments,1,1),d=point(segments,1,2);
    float ceiling=style==5?h-.258f:min(top,e);
    float highest=utility?h-.235f:style==6?h-.047f:h-.016f;
    float crown=highest-top;
    for(float s:signs){
        vec3 roof0=a,roof1=b,roof2=d;roof0.x*=s;roof1.x*=s;roof2.x*=s;
        vec3 edge0=roof0+up*crown+Z*.049f-X*(s*.077f),
             edge1=roof1+up*crown+Z*.026f-X*(s*f.topcut),edge2=roof2+up*crown-X*(s*f.topcut);
        face(roof0,roof1,edge1,edge0,outer,paint);
        face(roof1,roof2,edge2,edge1,outer,paint);
        face(edge0,edge1,edge2,edge0,outer,paint,up);
        face(edge0,edge2,{0,highest,front},{0,highest,edge0.z},outer,paint,up);
        face(roof0,roof1,roof2,roof0,Satin,lining,-up);
        face(roof0,roof2,{0,top,front},{0,top,roof0.z},Satin,lining,-up);
        if(utility){
            for(int i=0;i<2;i++){
                vec3 p=point(0,s,i),q=point(0,s,i+1);
                vec3 r0=i?vec3(s*(w-.453f),sill,f.shoulder):vec3(s*f.half,sill,start);
                vec3 r1=i?vec3(s*w,sill,front):vec3(s*(w-.453f),sill,f.shoulder);
                face(p,q,r1,r0,Titanium,metal,up);
            }
        }
        auto foot=point(0,s,1);
        rail({s*f.half,.045f},plane(foot),y-.37f,top,.169f);
        rail(plane(foot),{s*w,front},y-.34f,top,.167f);
        if(!utility&&!shuttle)lens({s*f.half*.677f,sill-(van?.005f:.181f),.008f},-Z,boxy?.194f:.329f,boxy?.068f:.108f);
    }
    face({-a.x,a.y,a.z},a,a+vec3(-.077f,crown,.049f),{-a.x+.077f,highest,a.z+.049f},outer,paint);
    barrier({0,(top+y)*.5f,.148f},{f.half*2.f,top-y+.434f,.291f});
    barrier({0,top+.044f,(a.z+front)*.5f},{2*w,.103f,front-a.z});
    // Follow the actual rake of the windshield with narrow collision slices.
    for(int j=0;j<segments;++j){
        vec3 m=point(j,1,0),n=point(j+1,1,0);
        barrier({0,(m.y+n.y)*.5f,(m.z+n.z)*.5f},{2*m.x,n.y-m.y+.019f,abs(n.z-m.z)+.082f});
    }
    // The leather waist rail, oak window shelf and sculpted dash close
    // only the rim. Nothing may cut across the chair backs.
    for(float s:signs){
        vec3 p{s*(f.half-.058f),sill-.054f,.097f},q{s*(w-(utility?.548f:.096f)),sill-.054f,f.shoulder+.034f};
        vec3 t{s*(w-.091f),sill-.054f,front};
        for(int i=0;i<2;i++){
            vec3 u=i?q:p,v=i?t:q;
            vec3 f0=u,f1=v;f0.y=f1.y=y-.024f;
            vec3 clear0=f0,clear1=f1;clear0.x=clear1.x=0;
            face(clear0,f0,f1,clear1,k==5||k==6?Planking:Rubber,k==5?pine:graf,up);
            strip(u,v,.112f,.167f,k==5?Walnut:Leather,k==5?pine:seat);
            strip(u-up*.048f,v-up*.048f,.022f,.179f,Titanium,metal);
            if(!shuttle){
                face(u,v,f1,f0,Satin,lining,-X*s);
                line(u-X*(s*.091f)-up*.091f,v-X*(s*.091f)-up*.091f,.008f,k==3?Cool:Warm,light);
            }
        }
    }
    if(!bubble&&!shuttle&&style!=6){
        box({0,ceiling-.017f,(a.z+front)*.5f},{2.f*(w-f.topcut),.047f,front-a.z},Satin,lining);
    }
}
// An annular reveal in the bay wall. Filling the four corners of the
// aperture leaves a genuine round view through the glazing.
void Civil::port(vec3 p,float r,float wide,float high,vec3 wood,bool){
    vec3 n=p.x>0?X:-X,u=cross(up,n);
    for(int j=0;j<40;j++){
        auto point=[&](int t,bool outer){
            float a=t*tau/40.f;
            vec2 q(cos(a),sin(a));
            float f=outer?.5f/max(abs(q.x)/wide,abs(q.y)/high):r;
            return p+u*(f*q.x)+up*(f*q.y);
        };
        vec3 a=point(j,false),b=point(j+1,false);
        face(a,b,point(j+1,true),point(j,true),Gel,wood,n);
        face(a,b,b-n*.113f,a-n*.113f,Titanium,metal);
        face(p-n*.052f,a-n*.052f,b-n*.052f,p-n*.052f,Clear,glassBlue,n);
    }
    ring(p,n,r,.034f,k==7?Copper:Titanium,k==7?bronze:steel,40,7);
    ring(p-n*.022f,n,r-.016f,.016f,Rubber,ink,32);
    ring(p-n*.109f,n,r,.027f,Chrome,steel,32);
    for(int j=0;j<8;++j){
        float a=j*tau/8.f;vec3 b=p+(up*sin(a)+u*cos(a))*r;
        line(b+n*.025f,b+n*.04f,.011f,Chrome,chrome,6,true);
    }
}
} // namespace isle::yard
