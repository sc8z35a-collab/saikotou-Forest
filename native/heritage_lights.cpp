#include "heritage.hpp"

namespace isle::coach {
namespace {
constexpr vec3 headlamp(.798f,.758f,.673f),scarlet(.723f,.045f,.023f),orange(.907f,.38f,.069f);
}
void Heritage::lamp(vec3 p,vec3 normal,float r,float ratio,int mat,vec3 glass,bool frame){
    vec3 z=safe(normal),x=safe(cross(up,z)),y=cross(z,x);
    int n=tess(32),m=tess(6);
    if(frame){
        arch(b,p-z*r*.06f,z,r*1.10f,r*.122f,Trim,coal,tess(28),6,ratio);
        arch(b,p,z,r*1.035f,r*.053f,Bright,chrome,tess(30),7,ratio);
    }
    for(int i=0;i<=n;i++)for(int j=0;j<=m;j++){
        float a=tau*i/n,t=float(j)/m;
        vec2 q=t*vec2(cos(a),sin(a));
        vec3 d=x*q.x+y*q.y*ratio;
        vec3 v=p+r*(d+z*(.27f-.266f*t*t));
        auto k=b.put(v,safe(z+.556f*d),q*.5f+vec2(.5f),mat,glass);
        if(j&&i)b.face(k-m-2,k-1,k,k-m-1);
    }
}
void Heritage::ends(){
    switch(id){
    case Mist:coolBlue();break;
    case Seafoam:jade();break;
    case Garnet:port();break;
    case PorcelainGT:ivory();break;
    }
    rear();
    // Folded steel number plates with separate surrounds and screws.
    for(float dir:signs){
        float z=dir>0?endZ(1,0,.559f)+.051f:-(car.halfLength+(id==PorcelainGT?-.032f:.014f));
        float h=dir>0?.559f:id==Seafoam?.392f:id==Garnet?.297f:id==Mist?.351f:.296f;
        vec3 o(0,h,z);
        vec2 d(.316f,id==Mist?.098f:.125f);
        pad(b,o-dir*.013f*aft,{d.x*.54f,d.y*.61f,.018f},Alloy,coal,.277f);
        inlay(o+dir*.007f*aft,across*dir,up,d.x,d.y,.008f,Number,id==PorcelainGT?vec3(.329f,.362f,.349f):vec3(.83f,.839f,.783f));
        if(!lite)for(float side:signs)bar(o+vec3(.115f*side,d.y*.345f,0),o+vec3(.115f*side,d.y*.345f,dir*.011f),.004f);
    }
}
void Heritage::coolBlue(){
    auto grill=[&](float u,float v,float offset=0.f){
        float w=mix(.446f,.377f,v);
        float q=2*u-1;
        return vec3(w*q,.474f+v*.286f+.006f*(1-q*q),-1.991f+.032f*q*q+offset);
    };
    surface(b,tess(20),tess(6),Trim,coal,-aft,[&](float u,float v){return grill(u,v);});
    for(float e:{0.f,1.f}){
        line(b,[&](float t){return grill(t,e,-.015f);},tess(14),.013f,Bright,chrome,7);
        line(b,[&](float t){return grill(e,t,-.015f);},tess(7),.013f,Bright,chrome,7);
    }
    int n=lite?7:25;
    for(int i=1;i<n;i++){
        float u=float(i)/n;
        b.rod(grill(u,0,-.007f),grill(u,1,-.007f),.0036f,.0042f,Bright,chrome*.754f,4);
    }
    for(int i=1;i<8;i++){
        float v=float(i)/8;
        line(b,[&](float u){return grill(u,v,-.009f);},tess(10),.0037f,Alloy,chrome*.66f);
    }
    vec3 medallion(0,.622f,-2.027f);
    lamp(medallion,-aft,.034f,1.475f,Alloy,{.497,.117,.12},true);
    for(float side:signs){
        bar(medallion+vec3(side*.018f,.034f,-.011f),medallion+vec3(0,-.025f,-.011f),.004f);
        pad(b,{side*.554f,.682f,-1.912f},{.182f,.106f,.047f},Alloy,chrome*.65f,.768f);
        for(int j=0;j<2;j++){
            vec3 p(side*(.479f+j*.166f),.667f+j*.025f,-1.983f+j*.009f);
            lamp(p,{side*.109f,.037f,-1},.079f,1,HeadLens,headlamp);
            arch(b,p-aft*.006f,{side*.109f,.037f,-1},.088f,.006f,Bright,chrome,34);
        }
        vec3 g(side*.595f,.482f,-1.928f);
        pad(b,g,{.081f,.046f,.029f},Trim,rubber);
        pad(b,g-aft*.014f,{.079f,.043f,.024f},Bright,chrome);
        pad(b,g-aft*.032f,{.069f,.033f,.009f},HeadLens,{.544,.497,.371});
        vec3 stop(side*.468f,.333f,-2.048f);
        pad(b,stop,{.04f,.087f,.069f},Bright,chrome);
        pad(b,stop-aft*.066f,{.023f,.079f,.013f},Trim,rubber);
        for(float dir:signs){
            line(b,[&](float t){float a=t*pi*.5f;
                return vec3(side*(.63f+.132f*sin(a)),.333f,dir*(1.874f+.118f*cos(a)));
            },tess(14),.047f,Bright,chrome,10);
            bar({side*.762f,.333f,dir*1.874f},{side*.768f,.333f,dir*1.616f},.046f,Bright,chrome,10);
            if(side>0)line(b,[&](float t){
                float x=2*t-1;return vec3(.63f*x,.333f,dir*(2.021f-.029f*x*x));
            },tess(24),.049f,Bright,chrome,12);
        }
    }
}
void Heritage::jade(){
    // Wraparound lamp plane follows the bumper's elliptical nose.
    auto face=[&](float x,float y,float offset=0.f){
        return vec3(x,y,endZ(-1,x/.779f,y)-offset);
    };
    auto piece=[&](Batch& batch,float x,float y,float w,float h,float off,int mat,vec3 tint){
        surface(batch,tess(14),tess(6),mat,tint,-aft,[&](float u,float v){
            return face(x+(u-.5f)*w,y+(v-.5f)*h,off);
        });
    };
    piece(b,0,.567f,1.438f,.123f,.008f,Trim,coal);
    for(int i=0;i<3;i++)piece(b,0,.535f+i*.035f,.594f,.013f,.028f,Alloy,{.174f,.176f,.182f});
    piece(b,0,.151f,1.343f,.022f,.005f,Trim,coal);
    piece(b,0,.374f,1.334f,.074f,.009f,Trim,coal);
    piece(b,0,.251f,.867f,.118f,.018f,Trim,coal);
    if(!lite){
        for(int i=0;i<4;i++)piece(b,0,.223f+i*.019f,.84f,.007f,.024f,Trim,rubber);
        for(int i=0;i<11;i++){
            float x=(i-5)*.079f;bar(face(x,.201f,.02f),face(x,.301f,.02f),.0036f,Trim,rubber);
        }
    }
    for(float side:signs){
        float x=side*.504f;
        piece(b,x,.563f,.393f,.108f,.014f,Alloy,rubber);
        for(int k=0;k<3;k++){
            float a=side*(.359f+k*.117f);
            lamp(face(a,.565f,.021f),{side*.116f,0,-1},.045f,.974f,HeadLens,k?headlamp:vec3(.711f,.648f,.269f),false);
        }
        piece(m.windows,x,.565f,.385f,.097f,.049f,SilkGlass,{.519f,.611f,.629f});
        piece(b,side*.66f,.567f,.093f,.105f,.042f,HeadLens,{.504,.469,.381});
        piece(b,side*.709f,.564f,.058f,.101f,.029f,Marker,orange);
        piece(b,side*.579f,.382f,.184f,.069f,.014f,Marker,orange*.885f);
        piece(b,side*.571f,.251f,.189f,.084f,.019f,Trim,coal);
        // Pedestals continue up out of the trunk skin.
        pad(b,{side*.614f,.964f,1.929f},{.047f,.089f,.106f},Lacquer,paint,.557f);
        bar({side*.616f,1.026f,1.962f},{side*.638f,1.041f,2.073f},.037f,Lacquer,paint);
    }
    pad(b,{0,1.042f,2.026f},{.666f,.027f,.121f},Lacquer,paint,.48f);
    b.box({0,1.034f,2.145f},{.359f,.026f,.012f},BrakeLens,scarlet);
}
void Heritage::port(){
    auto nose=[&](float x,float h,float d=0.f){return vec3(x,h,endZ(-1,x/.746f,h)-d);};
    surface(b,tess(24),tess(7),Trim,coal,-aft,[&](float u,float v){
        return nose((u-.5f)*(.833f+.077f*v),.227f+v*.147f,.013f);
    });
    if(!lite)for(int i=0;i<4;i++)line(b,[&](float u){return nose(.82f*(u-.5f),.252f+i*.027f,.017f);},13,.004f,Trim,rubber);
    line(b,[&](float t){return nose((2*t-1)*.709f,.399f,.038f);},tess(32),.038f,Trim,{.115f,.116f,.119f},9);
    auto emblem=panel(0,-1.933f);
    lamp(emblem+up*.005f,{0,.726f,-.683f},.028f,1,Alloy,{.241,.254,.278});
    for(float side:signs){
        line(b,[&](float t){return mix(nose(side*.709f,.399f,.038f),flank(side,.397f,-1.541f,.02f),t);},tess(6),.037f,Trim,rubber,9);
        // Blister lamps: a deep reflector with a slanted elliptical clear
        // fairing, set against a blacked-out backing and a rolled rim.
        vec3 base(side*.577f,.554f,-1.863f);
        vec3 z=safe(vec3(.226f*side,.823f,-.639f));
        vec3 x=safe(cross(up,z)),y=cross(z,x);
        auto cover=[&](float a,float t){
            vec2 q=t*vec2(cos(a),sin(a));
            return base+x*(.116f*q.x*(1+.151f*q.y))+y*(.208f*q.y)+across*side*.051f*q.y+z*(.063f*(1-t*t));
        };
        line(b,[&](float t){return cover(t*tau,1);},tess(34),.0125f,Trim,coal,6);
        line(b,[&](float t){return cover(t*tau,1)+z*.006f;},tess(34),.007f,Bright,chrome,6);
        surface(b,tess(32),tess(8),Lacquer,paint*.46f,z,[&](float t,float v){
            return cover(t*tau,v)-z*(.061f*(1-v*v)+.004f);
        });
        surface(m.windows,tess(34),tess(9),SilkGlass,{.313,.33,.347},z,[&](float u,float v){
            return cover(tau*u,v);
        });
        lamp(base+y*.051f+z*.028f+side*.01f*across,{side*.22f,.332f,-1},.079f,.937f,HeadLens,headlamp);
        surface(b,tess(10),tess(5),Marker,orange,-aft,[&](float u,float v){
            return nose(side*(.422f+(.189f+.026f*v)*u),.274f+v*.076f,.026f);
        });
    }
}
void Heritage::ivory(){
    auto nose=[&](float x,float h,float d=0.f){return vec3(x,h,endZ(-1,x/.654f,h)-d);};
    surface(b,tess(32),tess(9),Trim,coal,-aft,[&](float u,float v){
        return nose((u-.5f)*(.993f+.085f*v),.303f+.166f*v,.018f);
    });
    for(float y:{.303f,.386f,.469f}){
        line(b,[&](float u){return nose((u-.5f)*.983f,y,.028f);},tess(23),.007f,Bright,chrome);
    }
    bar(nose(0,.319f,.031f),nose(0,.381f,.031f),.009f);
    for(float side:signs){
        for(int i=0;i<4;++i){
            float x=side*(.096f+i*.09f);
            bar(nose(x,.309f,.022f),nose(x,.467f,.022f),.005f,Alloy,rubber,5);
        }
        float x=side*.481f;
        vec3 p=nose(x,.381f,.019f);
        pad(b,p,{.136f,.129f,.063f},Bright,chrome,.572f);
        pad(b,p-aft*.027f,{.124f,.108f,.049f},Alloy,chrome*.289f,.584f);
        lamp(p-aft*.091f,{side*.213f,.082f,-1},.089f,.997f,HeadLens,headlamp);
        arch(b,p-aft*.089f,{side*.213f,.082f,-1},.106f,.009f,Bright,chrome);
        bar(nose(side*.333f,.316f,.051f),nose(side*.357f,.457f,.048f),.015f);
        line(b,[&](float t){return mix(p+vec3(side*.114f,0,0),flank(side,.384f,-1.683f,.018f),t);},tess(15),.027f,Bright,chrome,8);
        if(lite)continue;
        vec3 under=flank(side,.315f,-1.86f,.018f);
        pad(b,under,{.028f,.027f,.107f},HeadLens,{.432,.385,.267},.6f);
        line(b,[&](float t){
            float a=t*tau;
            float u=.766f+.163f*sign(cos(a))*pow(abs(cos(a)),.706f);
            float z=-1.831f+.147f*sign(sin(a))*pow(abs(sin(a)),.656f);
            return panel(side*u,z)+up*.001f;
        },39,.0023f,Trim,coal);
        line(b,[&](float u){return panel(side*(.333f+.084f*u),-1.707f-u*.195f);},11,.006f,Bright,chrome);
    }
}
void Heritage::rear(){
    auto tail=[&](float x,float y,float d=0.f){
        return vec3(x,y,endZ(1,x/(id==PorcelainGT?.642f:.759f),y)+d);
    };
    auto piece=[&](float x,float y,float w,float height,float offset,int mat,vec3 c){
        surface(b,tess(18),tess(6),mat,c,aft,[&](float u,float v){return tail(x+(u-.5f)*w,y+(v-.5f)*height,offset);});
    };
    if(id==Seafoam){
        piece(0,.675f,1.366f,.221f,.013f,Trim,coal);
        piece(0,.738f,1.318f,.071f,.019f,BrakeLens,scarlet*.761f);
        piece(0,.359f,1.428f,.027f,.011f,Trim,rubber);
    }else if(id==Garnet){
        piece(0,.606f,1.311f,.235f,.019f,Trim,coal);
        line(b,[&](float u){return tail((u-.5f)*1.369f,.37f,.077f);},tess(29),.038f,Trim,rubber,8);
        pad(b,{0,.886f,1.965f},{.662f,.063f,.082f},Lacquer,paint,.65f);
    }else if(id==PorcelainGT){
        piece(0,.524f,1.128f,.169f,.017f,Trim,coal);
        line(b,[&](float u){return tail((u-.5f)*1.096f,.364f,.062f);},tess(28),.026f,Bright,chrome,8);
    }
    pad(b,tail(0,.561f,.004f),{.182f,.079f,.033f},Trim,coal);
    for(float side:signs){
        if(id==Seafoam||id==Garnet){
            float y=id==Seafoam?.629f:.605f;
            piece(side*.427f,y,.404f,.14f,.024f,BrakeLens,scarlet);
            piece(side*.30f,y-.022f,.103f,.059f,.029f,Reverse,vec3(.687f));
            piece(side*.582f,y+.023f,.103f,.073f,.029f,Marker,orange);
            if(!lite)for(int j=0;j<2;++j)piece(side*.428f,y+(j-.5f)*.063f,.398f,.004f,.032f,Trim,coal);
        }else if(id==Mist){
            pad(b,tail(.631f*side,.601f,.015f),{.068f,.172f,.046f},Bright,chrome,.61f);
            pad(b,tail(.631f*side,.633f,.033f),{.057f,.12f,.045f},BrakeLens,scarlet,.64f);
            lamp(tail(.631f*side,.491f,.058f),{.14f*side,0,1},.038f,.881f,Reverse,vec3(.493f));
        }else{
            lamp(tail(.443f*side,.519f,.027f),{side*.091f,0,1},.084f,1,BrakeLens,scarlet);
            lamp(tail(.296f*side,.512f,.027f),aft,.045f,1,Reverse,vec3(.53f));
        }
        if(side>0&&(id==Mist||id==Seafoam))continue;
        float x=id==Garnet?-.511f+.046f*side:side*.419f,y=id==Seafoam?.165f:.182f;
        vec3 p(x,y,car.halfLength-.029f);
        b.rod(p-.351f*aft,p,.041f,.044f,Bright,chrome,tess(18));
        b.rod(p-.069f*aft,p+.003f*aft,.033f,.037f,Trim,coal*.526f,tess(18),true);
    }
}
} // namespace isle::coach
