#include "habitat.hpp"

namespace isle::yard {
void Fitter::panel(vec3 a,vec3 b,float base,float top,float thick,int mat,vec3 color,bool solid){
    a.y=b.y=(base+top)*.5f;
    strip(a,b,top-base,thick,mat,color);
    if(solid)rail(plane(a),plane(b),base,top,thick);
}
void Fitter::window(vec2 start,vec2 end,float lower,float upper,float pitch,float trim,vec3 frame,bool solid,bool flip,vec3 tint){
    vec3 a=lift(start,lower),b=lift(end,lower),d=b-a;
    vec3 axis=safe(d),normal=safe(cross(axis,up))*(flip?-1.f:1.f);
    float h=upper-lower;
    int count=max(1,int(round(length(d)/pitch)));
    float base=trim*1.44f;
    for(float y:{0.f,h}){
        strip(a+up*y,b+up*y,base,trim*2.17f,Satin,frame);
        strip(a+up*y-normal*trim*1.13f,b+up*y-normal*trim*1.13f,trim*.31f,.006f,Titanium,steel);
    }
    for(int i=0;i<=count;++i){
        vec3 p=a+d*(float(i)/count);
        out->boxAxes(origin+p+up*(h*.5f),axis*trim,up*h,normal*trim*1.98f,Satin,frame);
        if(!i)continue;
        vec3 q=a+d*(float(i-1)/count);
        face(q,p,p+up*h,q+up*h,Clear,tint,normal);
        if(trim>.031f)for(float s:signs){
            vec3 u=p+normal*(trim*s);
            strip(u,u+up*h,trim*.47f,trim*.23f,Rubber,frame*.47f,axis);
        }
    }
    if(solid)rail(start,end,lower,upper,trim*1.84f);
}
void Fitter::solarPanel(vec3 p,vec3 w,vec3 d,vec3 n,int nx,int nz){
    n=safe(n);
    out->boxAxes(origin+p-n*.025f,w,d,n*.047f,Titanium,graf);
    plate(p,w-safe(w)*.046f,d-safe(d)*.044f,Photovoltaic,solar,n);
    // The cell layout follows the individual panel, including panels that
    // bend around a roof. Use the two panel axes for its material coordinates.
    for(int i=1;i<=4;++i){
        auto& uv=out->vertices[out->vertices.size()-i].uv;
        uv.x*=nx;uv.y*=nz;
    }
    for(float s:signs){
        strip(p+w*(s*.5f)-d*.5f,p+w*(s*.5f)+d*.5f,.022f,.019f,Satin,steel,n);
        strip(p+d*(s*.5f)-w*.5f,p+d*(s*.5f)+w*.5f,.022f,.019f,Satin,steel,n);
    }
}
void Fitter::planks(vec3 a,vec3 b,float depth,float width,float pitch,vec3 color){
    vec3 d=b-a;
    int count=max(1,int(round(length(plane(d))/pitch)));
    float height=d.y;d.y=0;
    for(int i=0;i<count;++i){
        vec3 c=a+d*((i+.5f)/count);
        out->boxAxes(origin+c+up*(.5f*height),safe(d)*width,up*height,safe(cross(up,d))*depth,
            Walnut,color*(.927f+.095f*fract(.6083f*i)));
    }
}
void Fitter::stairX(float a,float b,float z,float w,float low,float high,int n,int mat,vec3 tint){
    for(int i=0;i<n;i++){
        float u=mix(a,b,float(i)/n),v=mix(a,b,float(i+1)/n),y=mix(low,high,float(i+1)/n);
        floor(min(u,v),max(u,v),z-w*.5f,z+w*.5f,y,.06f,mat,tint);
        box({u,y-.048f,z},{.024f,.061f,w+.012f},Titanium,steel);
        box({u,y-.066f,z},{.026f,.012f,w*.83f},Warm,amber*.93f);
    }
    for(float s:signs)strip({a,low+.047f,z+s*w*.32f},{b,high-.113f,z+s*w*.32f},.103f,.083f,Satin,graf);
}
void Fitter::stairZ(float a,float b,float x,float w,float low,float high,int n,int mat,vec3 tint){
    for(int i=0;i<n;i++){
        float u=mix(a,b,float(i)/n),v=mix(a,b,float(i+1)/n),y=mix(low,high,float(i+1)/n);
        floor(x-w*.5f,x+w*.5f,min(u,v),max(u,v),y,.074f,mat,tint);
        box({x,y-.059f,u},{w+.012f,.059f,.024f},Titanium,steel);
        box({x,y-.071f,u},{w*.82f,.012f,.025f},Warm,amber*.93f);
    }
    for(float s:signs)strip({x+s*w*.32f,low+.047f,a},{x+s*w*.32f,high-.113f,b},.103f,.083f,Satin,graf);
}
void Fitter::sconce(vec3 p,vec3 n,bool cool,float h){
    n=safe(n);
    vec3 side=safe(cross(up,n));
    out->boxAxes(origin+p,side*.146f,up*(h+.038f),n*.065f,Titanium,graf);
    out->boxAxes(origin+p+n*.048f,side*.113f,up*h,n*.049f,cool?Cool:Warm,cool?lamp:amber);
    for(float s:signs)out->boxAxes(origin+p+up*(s*h*.5f)+n*.032f,side*.132f,up*.026f,n*.093f,Copper,bronze);
}
void Fitter::handle(vec3 c,vec3 axis,vec3 n,float length){
    vec3 v=axis*length*.5f;
    line(c-v+n*.034f,c+v+n*.034f,.009f,Chrome,chrome,9,true);
    for(float s:signs)line(c+v*(s*.87f),c+v*(s*.87f)+n*.035f,.007f,Satin,steel,8);
}
void Fitter::shade(vec3 p,float h,float r,bool warm){
    line(p,p-up*(h-r),.006f,Carbon,ink,6);
    line(p,p-up*.047f,.059f,Titanium,steel,12,true);
    vec3 c=p-up*h;
    line(c+up*(r*1.05f),c+up*(r*.546f),.04f,Copper,bronze,12,true);
    out->rod(origin+c,origin+c+up*(r*.63f),r,.4f*r,Satin,warm?bronze:storm,24,true);
    line(c-up*.015f,c,.869f*r,warm?Warm:Cool,warm?amber:lamp,24,true);
    ring(c,up,r,.008f,Copper,bronze);
}
void Fitter::faucet(vec3 p,float w,float d){
    // Faucet, jet, stopper, bowl and separate mixer lever.
    box(p,{w,.016f,d},Chrome,chrome);
    box(p+up*.011f,{w-.028f,.009f,d-.03f},Titanium,storm);
    for(float s:signs){
        box(p+up*.018f+X*(s*(w-.017f)*.5f),{.019f,.028f,d},Chrome,steel);
        box(p+up*.018f+Z*(s*(d-.017f)*.5f),{w-.013f,.028f,.018f},Chrome,steel);
    }
    line(p+up*.016f,p+up*.02f,.037f,Chrome,steel,16,true);
    line(p+up*.021f,p+up*.023f,.018f,Perforated,ink,12,true);
    vec3 foot=p-Z*(d*.5f-.029f)+up*.027f;
    line(foot,foot+up*.223f,.018f,Chrome,chrome,14,true);
    line(foot,foot+up*.065f,.027f,Chrome,steel,12,true);
    line(foot+X*.019f+up*.043f,foot+X*.079f+up*.108f,.008f,Chrome,chrome,8,true);
    vec3 last=foot+up*.222f;
    for(int i=1;i<=12;i++){
        float a=i*pi/12;
        vec3 q=foot+up*(.222f+.064f*sin(a))+Z*(.064f-.064f*cos(a));
        line(last,q,.014f,Chrome,chrome,10);last=q;
    }
    line(last,last-up*.042f,.019f,Chrome,steel,12,true);
    room.taps.push_back(origin+last+Z*.039f);
}
void Fitter::counter(float w,float d,float h,vec3 wood,bool hob,bool upper){
    box({0,h*.5f,-.027f},{w-.021f,h-.046f,d-.058f},Satin,graf,true);
    box({0,.067f,0},{w-.061f,.134f,d-.104f},Satin,ink);
    int count=max(2,int(round(w/.501f)));
    float span=w/count;
    for(int i=0;i<count;i++){
        float x=-w*.5f+span*(i+.5f);
        int n=i%3==0?3:1;
        for(int k=0;k<n;k++){
            float hh=(h-.148f)/n;
            vec3 c(x,.108f+hh*(k+.5f),d*.5f-.039f);
            box(c,{span-.009f,hh-.009f,.048f},Walnut,wood*(.99f-.04f*fract(i*.491f)));
            handle(c+vec3(0,hh*.5f-.067f,.026f),X,Z,min(.21f,span*.51f));
        }
        if(upper){
            box({x,h+.884f,-d*.177f},{span-.006f,.519f,d*.603f},Enamel,wood*.76f);
            box({x,h+.897f,d*.135f},{span-.011f,.496f,.026f},Walnut,wood);
            box({x,h+.621f,d*.035f},{span-.029f,.012f,.026f},Warm,amber);
        }
    }
    soft({0,h-.022f,0},{w+.026f,.048f,d+.031f},.012f,StoneTop,flax);
    if(hob){
        float ww=min(.526f,.426f*w),dd=min(.429f,d-.045f);
        vec3 at(.254f*w,h+.006f,.024f);
        soft(at,{ww,.014f,dd},.005f,Mirror,coal);
        for(float s:signs){
            vec3 q=at+vec3(s*ww*.232f,.009f,s*.069f);
            float r=min(.104f,ww*.207f);
            ring(q,up,r,.0037f,Titanium,steel);
            ring(q,up,r*.75f,.0021f,Satin,storm);
            line(q+Z*.119f,q+Z*.129f,.004f,Marker,clay,6,true);
        }
    }
    faucet({hob?-w*.23f:0,h+.002f,0},min(.479f,w*.413f),min(.388f,d-.057f));
    if(w>1.95f)object({0,h+.002f,-.093f},1,.78f);
}
// A small wet room. Local back wall is towards -Z. Keep the entrance
// unobstructed on the front. The glass return is a physical corner.
void Fitter::bath(vec3 c,float w,float d,float h,bool shower,bool toilet){
    box(c+up*.011f,{w,.021f,d},Tile,ceramic);
    vec3 back=c-Z*(d*.5f-.029f),left=back-X*(w*.26f);
    box(back+up*(h*.486f),{w,h*.972f,.054f},Tile,snow,true);
    if(shower){
        vec3 head=left+up*(h-.204f)+Z*.313f;
        line(left+up*.715f+Z*.068f,left+up*(h-.15f)+Z*.068f,.016f);
        line(left+up*(h-.15f)+Z*.068f,head+up*.054f,.016f);
        line(head+up*.067f,head,.021f);
        line(head,head-up*.024f,min(.157f,w*.152f),Chrome,chrome,18,true);
        line(head-up*.025f,head-up*.027f,min(.146f,w*.134f),Perforated,ink,18,true);
        vec3 mix=left+up*.917f+Z*.083f;
        line(mix-X*.137f,mix+X*.137f,.028f,Chrome,chrome,14,true);
        for(float s:signs){
            vec3 q=mix+X*(s*.097f);
            line(q-Z*.035f,q+Z*.049f,.035f,Satin,steel,12,true);
            line(q+Z*.05f,q+Z*.053f,.021f,Marker,s>0?ice:clay,10,true);
        }
        vec3 drain=c-X*(w*.25f)+up*.026f;
        box(drain,{.278f,.009f,.083f},Vent,steel);
    }
    if(toilet){
        vec3 seat=c+X*(shower?.246f*w:0)-Z*(d*.5f-.339f);
        soft(seat+up*.238f,{.371f,.445f,.528f},.147f,Gel,snow,true,2);
        soft(seat+up*.447f,{.414f,.051f,.531f},.025f,Satin,graf);
        soft(seat+up*.483f,{.409f,.048f,.53f},.023f,Gel,snow);
        soft(seat+up*.647f-Z*.239f,{.41f,.561f,.126f},.047f,Gel,porcelain);
        box(seat+up*.791f-Z*.169f,{.14f,.081f,.018f},Chrome,steel);
        for(float s:signs)line(seat+vec3(s*.026f,.791f,-.159f),seat+vec3(s*.026f,.791f,-.153f),s>0?.018f:.024f,Titanium,storm,10,true);
    }
    if(!shower&&!toilet){
        install(back+Z*.253f,0,[&](Fitter& f){f.counter(w-.09f,.419f,.815f,pine,false,false);});
        box(back+up*1.447f+Z*.042f,{w-.137f,.817f,.018f},Mirror,steel);
        box(back+up*1.88f+Z*.067f,{w-.107f,.048f,.076f},Warm,amber);
    }
    fixture(c+up*(h-.039f),.374f,.112f,true);
}
void Fitter::chair(vec3 p,float angle,vec3 fabric,bool arms){
    install(p,angle,[&](Fitter& f){
        for(float a:signs)for(float s:signs){
            f.line({.199f*s,.002f,.224f*a},{.154f*s,.408f,.165f*a},.019f,Walnut,walnut,7,true);
        }
        f.soft({0,.406f,0},{.468f,.054f,.471f},.024f,Walnut,walnut);
        f.cushion({0,.463f,0},{.454f,.086f,.435f},fabric,.04f);
        for(float s:signs){
            f.strip({.185f*s,.396f,-.191f},{.201f*s,.856f,-.245f},.037f,.042f,Walnut,walnut);
            if(arms){
                f.strip({.226f*s,.642f,-.197f},{.226f*s,.622f,.145f},.038f,.048f,Oak,walnut);
                f.line({.226f*s,.612f,.094f},{.206f*s,.402f,.118f},.014f,Satin,graf,7);
            }
        }
        f.soft({0,.741f,-.231f},{.471f,.244f,.076f},.034f,Linen,fabric);
        f.barrier({0,.41f,0},{.444f,.82f,.456f});
    });
}
void Fitter::settee(vec3 p,float angle,float width,vec3 color,float depth){
    install(p,angle,[&](Fitter& f){
        int n=max(1,int(round(width/.754f)));
        f.soft({0,.214f,0},{width,.263f,depth},.098f,Leather,color*.728f);
        f.barrier({0,.216f,.009f},{width,.432f,depth-.047f});
        f.barrier({0,.472f,-.398f*depth},{width,.924f,.149f});
        f.soft({0,.556f,-.405f*depth},{width,.68f,.165f},.064f,Leather,color*.734f);
        float segment=(width-.203f)/n;
        for(int i=0;i<n;i++){
            float x=(i+.5f-n*.5f)*segment;
            f.cushion({x,.367f,depth*.081f},{segment-.008f,.179f,depth*.829f},color,.07f);
            f.soft({x,.668f,-.257f*depth},{segment-.014f,.49f,.192f},.081f,Linen,color,false,2,mat3(rotate(mat4(1),-.153f,X)));
        }
        for(float s:signs){
            float x=(width*.5f-.056f)*s;
            f.soft({x,.474f,0},{.139f,.339f,depth},.063f,Leather,color*.878f);
            for(float d:signs)f.line({x,.01f,d*depth*.34f},{x,.15f,d*depth*.34f},.022f,Chrome,steel,8,true);
            if(width>1.15f)f.soft({x*.713f,.617f,-depth*.016f},{.358f,.334f,.154f},.076f,
                Linen,s<0?clay:cream,false,2,mat3(rotate(rotate(mat4(1),.237f*s,Z),.537f*s,up)));
        }
    });
}
void Fitter::dinner(vec3 p,float a,float width,float length,int places,bool pendant,float ceiling){
    install(p,a,[&](Fitter& f){
        for(float x:signs)for(float z:signs)f.strip({x*width*.425f,0,z*length*.422f},
            {x*width*.392f,.726f,z*length*.396f},.052f,.054f,Walnut,walnut);
        f.soft({0,.742f,0},{width,.055f,length},.024f,Walnut,pine);
        f.barrier({0,.384f,0},{width,.769f,length});
        for(int i=0;i<places;i++){
            float s=i%2?1.f:-1.f,z=length*((i/2+.5f)/(places/2)-.5f);
            f.chair({s*(width*.5f+.216f),0,z},s*pi*.5f,flax,false);
            f.object({s*(width*.5f-.201f),.77f,z},0,.86f);
        }
        f.object({0,.77f,.04f},1,1);
        if(pendant)f.shade({0,ceiling,0},max(.366f,ceiling-1.632f),.223f);
    });
}
void Fitter::object(vec3 c,int type,float k){
    auto at=[&](vec3 v){return c+v*k;};
    if(type==0){
        vec3 q=at({0,.022f,0});
        out->rod(origin+c,origin+q,.081f*k,.132f*k,Gel,porcelain,18,true);
        ring(q,up,.129f*k,.005f*k,Copper,bronze,18);
        ring(q,up,.092f*k,.003f*k,Gel,silk,18);
        for(int i=0;i<2;++i)line(at({.154f+i*.019f,.005f,-.089f}),at({.154f+i*.019f,.005f,.094f}),.005f*k,Chrome,steel,6,true);
        vec3 mug=at({-.054f,0,-.183f});
        line(mug,mug+up*(.119f*k),.043f*k,Gel,porcelain,14,true);
        line(mug+up*(.119f*k),mug+up*(.121f*k),.039f*k,Mirror,walnut*.49f,14,true);
        ring(mug+vec3(.037f,.058f,0)*k,Z,.033f*k,.007f*k,Gel,silk,14,5);
    }else if(type==1){
        out->rod(origin+c,origin+at({0,.119f,0}),.059f*k,.085f*k,StoneTop,cream,16,true);
        out->rod(origin+at({0,.119f,0}),origin+at({0,.192f,0}),.085f*k,.031f*k,StoneTop,cream,16,true);
        line(at({0,.19f,0}),at({0,.254f,0}),.03f*k,StoneTop,cream,16,true);
        for(int i=0;i<5;i++){
            vec3 p=at({0,.233f,0}),q=at(ray(i*2.4f,.406f+.093f*cos(i*1.6f),.105f));
            line(p,q,.0025f*k,Walnut,sage,5);
            sphere(q,vec3(.027f,.034f,.027f)*k,Linen,i%2==0?cream:clay,8,5);
            vec3 v=mix(p,q,.635f),side=ray(i*2.4f,0,.037f*k);
            face(v,mix(p,q,.37f)+side,q+side*.87f,v+side*.63f,Linen,sage);
        }
    }else if(type==2){
        for(int i=0;i<4;i++){
            vec3 p=at({0,i*.037f+.018f,0});
            box(p,vec3(.227f,.036f,.152f)*k,Linen,i%2==0?jade:cognac);
            box(p+X*(.004f*k),vec3(.226f,.029f,.154f)*k,Linen,cream);
        }
    }else if(type==3){
        soft(at({0,.014f,0}),vec3(.352f,.023f,.249f)*k,.01f*k,Titanium,steel);
        box(at({0,.028f,-.027f}),vec3(.327f,.006f,.112f)*k,Perforated,graf);
        vec3 p=at({0,.123f,-.146f});
        vec3 e(0,.964f,-.266f),g(0,.266f,.964f);
        out->boxAxes(origin+p,X*(.351f*k),e*(.226f*k),g*.015f,Titanium,storm);
        plate(p+g*.009f,X*(.33f*k),e*(.203f*k),Screen,ice,g);
    }
}
} // namespace isle::yard
