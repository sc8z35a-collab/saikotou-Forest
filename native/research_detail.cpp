#include "research.hpp"

// Millimetre-scale parts are in the detail stream. Their frames and the
// faces behind them stay readable when the small hardware drops out.
namespace isle::lab {
using namespace yard;
namespace {
constexpr vec3 nickel(.683f,.707f,.714f), gunmetal(.196f,.223f,.236f),
               ivory(.964f,.942f,.853f),honey(1.292f,.691f,.17f);
vec3 horizontal(vec3 n){return safe(cross(up,n),X);}
}
void Builder::fastener(vec3 p,vec3 n,float r){
    line(p,p+n*(r*.557f),r,Chrome,nickel,6,true);
    line(p+n*(r*.557f),p+n*(r*.671f),r*.473f,Rubber,ink,6,true);
}
void Builder::inset(vec3 p,vec3 n,float w,float h,int art,float depth,vec3 surround){
    // A four-sided rebated frame. Its cap projects past the panel, the
    // inner bevel returns into a gasket and casts a real edge shadow.
    vec3 u=horizontal(n),v=cross(n,u);
    const float r=min(min(w,h)*.076f,.024f);
    auto at=[&](float x,float y,float inset,float z){
        return p+u*((w*.5f-inset)*x)+v*((h*.5f-inset)*y)+n*z;
    };
    for(int i=0;i<4;++i){
        float x=i==0||i==3?-1:1,y=i<2?-1:1;
        float X1=-y,Y1=x;
        auto edge=[&](float a,float b,float z0,float z1,int mat,vec3 tone){
            face(at(x,y,a,z0),at(X1,Y1,a,z0),at(X1,Y1,b,z1),at(x,y,b,z1),mat,tone);
        };
        edge(0,0,-.002f,depth*.801f,Titanium,surround*.633f);
        edge(0,r*.37f,depth*.801f,depth,Chrome,surround*1.163f);
        edge(r*.37f,r,depth,depth,Satin,surround);
        edge(r,r*1.48f,depth,depth*.543f,Rubber,seal);
    }
    plate(p+n*(depth*.55f),u*(w-r*2.89f),v*(h-r*2.89f),art,vec3(1),n);
}
void Builder::grill(vec3 p,vec3 n,float w,float h,int art,int count){
    inset(p,n,w,h,art,.066f,nickel);
    vec3 u=horizontal(n),v=cross(n,u);
    float pitch=(h-.086f)/count;
    for(int j=0;j<count;j++){
        vec3 a=p+n*.039f+v*((j+.722f-.5f*count)*pitch);
        vec3 b=a+n*.026f-v*(pitch*.537f);
        vec3 end=u*(w*.5f-.037f);
        face(a-end,a+end,b+end,b-end,Titanium,nickel*.812f,safe(n*.47f+v));
        face(b-end,b+end,b+end-v*.007f,b-end-v*.007f,Titanium,gunmetal,n);
    }
    if(w>.613f)strip(p+n*.067f-v*(h*.46f),p+n*.067f+v*(h*.46f),.012f,.021f,Satin,steel,u);
}
void Builder::gauge(vec3 p,vec3 n,float r,float angle){
    vec3 u=horizontal(n);
    auto arc=[&](float a){return r*(u*sin(a)+up*cos(a));};
    line(p,p+n*(r*.342f),r,Carbon,ink,24,true);
    vec3 face=p+n*(r*.477f);
    line(face-n*(r*.157f),face,r*.931f,Gel,ivory,26,true);
    ring(face,n,r*.94f,r*.068f,Chrome,chrome,22,5);
    // The scale, hub, needle and its short counterbalance have different
    // depths. Keep hash lengths large enough to resolve at arm's length.
    for(int i=-15;i<=15;i++){
        float a=i*.151f;
        vec3 q=arc(a),t=arc(a+1.5708f)*(i%5==0?.017f:.009f);
        vec3 base=face+n*(r*.019f),k=base+q*(i%5==0?.637f:.753f),tip=base+q*.856f;
        this->face(k-t,k+t,tip+t,tip-t,Paint,i>10?lastRed:ink,n);
    }
    vec3 hub=face+n*(r*.044f),dir=arc(angle);
    vec3 a=hub-dir*.239f,b=hub+dir*.756f,t=arc(angle+pi*.5f);
    this->face(a-t*.061f,a+t*.061f,b+t*.012f,b-t*.012f,Paint,lastRed,n);
    line(hub-n*(r*.044f),hub+n*(r*.073f),r*.106f,Titanium,gunmetal,11,true);
}
void Builder::splice(vec3 p,vec3 n,int kind){
    // Service junction with clamped, curved pigtails and compression glands.
    vec3 u=horizontal(n);
    inset(p,n,.672f,.584f,kind?finish(17,7):finish(11,6),.152f,steel);
    for(int i=-1;i<=1;i++){
        vec3 start=p+u*(i*.191f)+n*.063f-up*.286f;
        line(start,start-up*.082f,.042f,Chrome,steel,8,true);
        vec3 a=start-up*.073f;
        for(int j=1;j<=7;j++){
            float q=j/7.f;
            vec3 b=start+u*(q*q*(i*.043f+.169f))-up*(.073f+.361f*q)+n*(.091f*sin(pi*q)-.071f*q*q*q);
            line(a,b,.021f,Cable,i==1?lastRed*.713f:i==-1?blue:ink,6);
            if(j==4)line(mix(a,b,.12f),mix(a,b,.41f),.026f,Titanium,chrome,6,true);
            a=b;
        }
    }
    for(float x:signs)for(float y:signs)
        fastener(p+n*.153f+u*(x*.322f)+up*(y*.278f),n,.013f);
}
void Builder::cabinetDetail(vec3 c,vec3 n,int kind){
    // A two-bay instrument stack. The right bay is a removable card cage.
    vec3 u=horizontal(n);
    inset(c,n,1.394f,1.411f,finish(7,1),.087f,gunmetal);
    vec3 base=c+n*.051f;
    for(float s:signs){
        int top=kind==0?(s>0?5:3):kind==1?(s>0?2:0):(s>0?7:6);
        inset(base+u*(s*.313f)+up*.315f,n,.61f,.606f,finish(7,top,LivePanel),.044f,aluminium);
        inset(base+u*(s*.313f)-up*.315f,n,.61f,.606f,finish(7,s<0?8:4),.044f,gunmetal);
        vec3 pin=base+u*(s*.664f)+n*.056f;
        for(float y:signs){
            line(pin+up*(y*.211f)-n*.027f,pin+up*(y*.211f)+n*.046f,.019f,Titanium,nickel,8,true);
            fastener(pin+up*(y*.584f)-n*.017f,n);
        }
        line(pin-up*.217f+n*.044f,pin+up*.217f+n*.044f,.018f,Chrome,chrome);
        for(int i=0;i<3;i++){
            vec3 q=base+u*(s*(.414f-i*.098f))+n*.039f;
            line(q,q+n*.015f,.013f,i?int(Marker):int(AmberSignal),i==1?ice:i==2?jade*1.61f:honey,7,true);
        }
    }
    vec3 b=base+n*.037f-up*.342f-u*.257f;
    line(b,b+n*.027f,.054f,Carbon,seal,14,true);
    line(b+n*.026f,b+n*.062f,.039f,Gel,lastRed,14,true);
}

void Builder::liningDetail(int style,bool portal){
    bool vault=style==Mine||style==Service||style==Rail;
    kit.nearDistance=portal?30.f:22.f;
    if(portal){
        float edge=style==Rail?2.991f:2.241f;
        for(float s:signs)for(float d:signs){
            vec3 n=Z*d,c((edge+1.239f)*s,1.547f,d*.224f);
            inset(c,n,.717f,1.731f,finish(12,s*d>0?5:3),.061f,gunmetal);
            interior(true);
            vec3 a=c+n*.063f;
            for(float k:signs)for(float j:signs)
                fastener(a+X*(k*.282f)+up*(j*.796f),n,.025f);
            vec3 p((edge+.674f)*s,1.381f,d*.224f);
            inset(p,n,.289f,.526f,finish(7,3,LivePanel),.077f,gunmetal);
            for(float k:signs){
                vec3 q((edge+.819f)*s,1.655f+k*.317f,d*.353f);
                line(q-n*.149f,q,.065f,Titanium,nickel,8,true);
            }
            plate({s*(edge+1.21f),2.316f,.294f*d},X*(d*.237f),up*.24f,finish(10,3,EnamelPanel),ivory,n);
            if(style==Rail)grill({(edge+2.213f)*s,1.583f,d*.223f},n,.89f,1.591f,finish(3,7),17);
            interior(false);
        }
        return;
    }
    if(!vault){
        for(float s:signs){
            vec3 p(s*2.61f,1.17f,-.01f);
            inset(p,-Z,.847f,.86f,finish(5,style==Berths?5:s>0?6:3,EnamelPanel),.042f,nickel);
            interior(true);
            grill(p+up*.781f,-Z,.837f,.554f,finish(5,7),7);
            for(float a:signs)
                fastener(p+vec3(.371f*a,-.363f,-.044f),-Z,.017f);
            interior(false);
        }
        if(style==CleanWing){
            inset({0,1.47f,-.023f},-Z,1.11f,1.384f,finish(12,4,EnamelPanel),.051f,nickel);
            for(float s:signs)inset({1.053f*s,1.418f,-.014f},-Z,.397f,.48f,
                                    finish(5,s<0?1:8,EnamelPanel),.061f,ivory);
        }
        return;
    }
    // Service panels are mounted behind the pipework. Clamps pass around
    // the pipes in front of each stanchion, without blocking the path.
    for(float s:signs){
        plate({s*1.42f,1.518f,-.016f},-X*2.227f,up*2.067f,
              finish(style==Rail?0:6,style==Rail?3:s>0?7:2),vec3(.772f),-Z);
        interior(true);
        vec3 p(s*1.487f,2.623f,-.018f);
        inset(p,-Z,.901f,.623f,finish(11,s<0?0:1),.118f,gunmetal);
        for(float k:signs)fastener(p+vec3(.384f*k,.237f,-.076f),-Z,.032f);
        interior(false);
    }
    interior(true);
    for(int i=-1;i<=1;i++){
        vec3 c(i*2.975f,1.681f,-.467f);
        for(float t:signs){
            vec3 q=c+up*(t*.912f);
            plate(q,-X*.299f,up*.219f,finish(0,0),nickel,-Z);
            fastener(q-Z*.017f,-Z,.039f);
        }
    }
    for(int i=0;i<3;i++){
        vec3 valve(.738f,1.108f+.482f*i,-.225f);
        line(valve+X*.047f,valve-X*.047f,.19f,Titanium,gunmetal,12,true);
        line(valve-Z*.138f,valve-Z*.263f,.043f,Chrome,steel,9,true);
        if(i==1){
            vec3 hub=valve-Z*.266f;
            ring(hub,Z,.126f,.014f,Paint,lastRed,16,5);
            for(int j=0;j<3;j++)line(hub,hub+vec3(.127f*cos(j*tau/3),.127f*sin(j*tau/3),0),.009f,Paint,lastRed,6);
        }else gauge(valve-Z*.204f,-Z,.114f,i==0?-.756f:.372f);
    }
    interior(false);
}
void Builder::carDetail(){
    vec3 top(0,3.029f,0);
    for(float s:signs){
        vec3 n=-X*s;
        for(float j:signs){
            // Sill gaskets, bolted sashes, ventilated liners and jambs.
            vec3 p(s*1.986f,1.666f,1.022f*j);
            for(float y:signs){
                vec3 a=p+up*(y*.779f);
                box(a,{.058f,.064f,1.934f},Carbon,ink);
                line(a+n*.034f-Z*.937f,a+n*.034f+Z*.937f,.015f,Chrome,chrome,8);
                for(float k:signs)fastener(a+n*.032f+Z*(k*.871f),n,.018f);
            }
            grill(p+n*.089f-up*1.203f,n,1.672f,.411f,finish(3,7),6);
            inset(p+up*1.032f,n,1.677f,.321f,finish(14,1,EnamelPanel),.039f,nickel);
            inset({s*1.652f,2.297f,j*2.159f},-Z*j,.454f,.441f,
                  finish(17,j==s?4:6),.048f,nickel);
            vec3 shaft(s*1.13f,3.121f,1.421f*j);
            inset(shaft,-up,.417f,.48f,finish(1,1,Diffuser),.05f,gunmetal);
            for(int k=1;k<5;k++){
                float x=k*.291f;
                vec3 q(x*s,.009f,j*1.842f);
                plate(q,X*.239f,-Z*.079f,finish(13,1),steel,up);
            }
        }
        box({0,.008f,s*1.771f},{3.741f,.014f,.042f},Titanium,graphite);
        for(int i=-3;i<=3;i++){
            vec3 q(i*.391f,.011f,1.769f*s);
            fastener(q,up,.017f);
        }
    }
    inset(top,-up,1.432f,1.334f,finish(12,1),.036f,storm);
    for(float x:signs)for(float y:signs)fastener(top+vec3(x*.619f,-.028f,y*.572f),-up,.031f);
}
void Builder::shaftDetail(){
    interior(true);
    for(float s:signs){
        vec3 n=-Z*s;
        // The two opposing walls stop at their respective door reveals.
        for(int j=0;j<12;j++){
            float y=5.802f+4.455f*j;
            vec3 p(0,y,s*2.432f);
            if(j==11&&s>0)continue;
            for(float side:signs){
                plate(p+X*(1.267f*side),-X*(2.32f*s),up*4.113f,
                      finish(0,side>0?1:8,EnamelPanel),vec3(.87f),n);
                vec3 q=p+X*(1.342f*side)+up*.211f;
                inset(q,n,1.446f,1.431f,finish(6,((j+int(s+side)+9)%3)*3+1),.049f,nickel);
                for(float a:signs)fastener(q+X*(.643f*a)+n*.036f,n,.047f);
            }
        }
        for(int i=0;i<17;i++)for(float d:signs){
            vec3 p(s*2.294f,i*3.582f-1.118f,d*1.661f);
            for(float j:signs)fastener(p+vec3(s*.339f,j*.124f,0),-s*X,.031f);
        }
        for(int j=0;j<10;j++){
            // The travel envelope is clear of this fixed trunking.
            vec3 c(-2.796f,5.946f*j+2.917f,s*1.19f);
            plate(c,-Z*.461f,up*5.926f,finish(11,5),nickel,X);
        }
        box({3.674f*s,4.734f,-2.493f},{1.512f,3.395f,.219f},Bedrock,cement);
        for(float v:signs){
            float y=v<0?0.f:travel;
            vec3 n=Z*v;
            vec3 base(s*2.745f,y,v*2.709f);
            box(base+up*.154f,{2.677f,.287f,.088f},Carbon,graphite);
            for(int j=0;j<3;++j){
                vec3 q=base+up*(.773f+j*.903f)+X*(s*.361f);
                plate(q,X*(1.421f*v),up*.894f,finish(14,j==1?3:1,EnamelPanel),vec3(.934f),n);
                for(float k:signs){
                    vec3 rivet=q+X*(.645f*k)+up*.397f;
                    fastener(rivet+n*.01f,n,.024f);
                }
            }
            for(float k:signs){
                vec3 p=base+X*(s*(.361f+k*.748f));
                box(p+up*1.57f,{.082f,3.126f,.176f},Titanium,gunmetal);
                line(p+n*.091f+up*.433f,p+n*.091f+up*2.846f,.021f,Chrome,nickel);
            }
            inset(base+X*(s*.37f)+up*.873f+n*.024f,n,.724f,.771f,
                  finish(12,6),.073f,gunmetal);
            grill(base+X*(s*.37f)+up*2.291f+n*.019f,n,.941f,.473f,finish(17,7),6);
            box({2.739f*s,y+3.167f,v*2.702f},{2.741f,.217f,.242f},Satin,storm);
            box({2.861f*s,y+3.096f,v*2.842f},{2.017f,.079f,.048f},Warm,amber);
        }
        vec3 p(s*2.131f,1.523f,-2.705f);
        inset(p,-Z,.527f,.911f,finish(12,7),.061f,steel);
    }
    interior(false);
}

void Builder::roomDetail(Type t){
    const float d=fit[t].depth,h=fit[t].height;
    bool sterile=t==Clean||t==Care||t==Garden,utility=t==Water||t==Gas||t==Grid;
    bool rest=t==Commons||t==Quarters;
    bool shop=h>7||t==Workshop||utility;
    // Load-bearing reveals frame the glass on both sides of each opening.
    for(float s:signs){
        int index=sterile?5:shop?12:rest?18:14;
        int image=sterile?(s>0?5:3):shop?(s>0?0:7):rest?2:s>0?3:1;
        inset({s*10.498f,1.596f,-.003f},-Z,1.215f,1.512f,finish(index,image,EnamelPanel),.079f,
              shop?gunmetal:nickel);
        interior(true);
        vec3 mark(s*1.846f,1.233f,.395f);
        inset(mark,Z,.585f,.966f,finish(12,rest?1:4,EnamelPanel),.034f,nickel);
        // Replace a thin anonymous kick panel with a bolted air return.
        grill({s*5.43f,.442f,-.003f},-Z,1.462f,.327f,finish(17,3),4);
        for(float k:signs){
            vec3 pivot(s*1.717f,1.35f+k*.842f,-.062f);
            box(pivot,{.107f,.29f,.118f},Satin,gunmetal);
            line(pivot-up*.119f-Z*.062f,pivot+up*.119f-Z*.062f,.049f,Chrome,nickel,9,true);
            for(float y:signs)fastener({s*1.529f,1.332f+k*.91f+y*.053f,-.222f},-Z,.017f);
            vec3 track(s*2.841f,1.214f+k*.493f,-.047f);
            box(track,{.096f,.089f,.127f},Titanium,gunmetal);
        }
        line({s*2.841f,.673f,-.113f},{s*2.841f,1.768f,-.113f},.022f,Chrome,steel,8,true);
        vec3 badge(s*2.484f,1.431f,-.006f);
        int plaque=utility?finish(10,t==Grid?3:2,EnamelPanel):sterile?finish(5,2,AlloyPanel):
                   rest?finish(9,3):t==Computing?finish(7,6,LivePanel):finish(16,7,EnamelPanel);
        inset(badge,-Z,.382f,.347f,plaque,.034f,nickel);
        if(shop){
            plate({s*9.534f,1.806f,-.083f},X*.111f,up*1.773f,finish(6,3),nickel,-Z);
            inset({s*2.452f,.579f,-.008f},-Z,.612f,.495f,finish(17,8),.059f,gunmetal);
        }
        if(h>4.f){
            // Segmented rectangular duct seam closures and reveal liners.
            for(float i=2.69f;i<d-1.f;i+=3.61f){
                vec3 q(s*7.144f,h-.851f,i+.819f);
                plate(q,X*.603f,Z*.953f,finish(3,2),nickel,-up);
                for(float k:signs){
                    vec3 b=q+vec3(k*.434f,.373f,.768f);
                    plate(b,Z*(1.511f*k),up*.529f,finish(11,4,EnamelPanel),vec3(.878f),X*k);
                }
            }
        }
        // An access cover is flush-mounted at floor level away from the
        // central aisle. It is not a separate virtual floor.
        vec3 hatch(s*8.206f,.008f,1.247f);
        plate(hatch,X*.893f,-Z*.94f,finish(12,shop?5:1),nickel,up);
        for(float k:signs)fastener(hatch+X*(k*.367f)+Z*.379f,up,.016f);
        interior(false);
    }
    // Actual sensor housings at irregular heights, indexed by room type.
    interior(true);
    vec3 crown(0,2.889f,-.062f);
    inset(crown,-Z,.718f,.229f,finish(16,8),.095f,gunmetal);
    line(crown-Z*.08f,crown-Z*.115f,.073f,Chrome,nickel,12,true);
    sphere(crown-Z*.116f,{.051f,.049f,.039f},Lens,blue,10,5);
    for(int i=0;i<3;i++){
        vec3 p(-10.664f+float(i)*.486f,1.719f,.307f);
        inset(p,Z,.456f,1.031f,finish(18,(int(t)+i)%8,EnamelPanel),.114f,nickel);
    }
    plate({11.401f,2.026f,4.903f},Z*2.143f,up*1.253f,finish(11,3),vec3(.813f),-X);
    grill({10.032f,.838f,4.911f},-X,1.644f,.421f,finish(7,1),5);
    inset({10.073f,.332f,4.911f},-X,1.641f,.362f,finish(12,3),.053f,gunmetal);
    if(rest||sterile){
        inset({-11.712f,1.69f,d*.505f},X,1.517f,1.686f,
              finish(rest?8:5,rest?4:3,rest?PadPanel:EnamelPanel),.069f,nickel);
        for(float s:signs)inset({11.708f*s,2.447f,d*.685f},-X*s,1.381f,.837f,
              finish(9,s>0?6:2,EnamelPanel),.049f,nickel);
    }else{
        // Split service, sockets and relay panels. One wall is kept
        // clear of machinery to expose the wiring and the sill channel.
        int bays=int(d/4.f);
        float pitch=d/bays;
        for(int j=1;j<bays;j++){
            float z=j*pitch;
            vec3 c(-11.711f,2.17f,z);
            if(j==1||j==bays-1)cabinetDetail(c,X,(j+int(t))%3);
            else if(j==2)splice(c,X,1);
            else inset(c,X,1.277f,1.307f,finish(11,(j+int(t))%9),.126f,gunmetal);
            if(j>=2){
                vec3 top(11.709f,h-.96f,z);
                inset(top,-X,1.81f,1.042f,finish(11,j%2==0?2:7),.153f,nickel);
            }
            for(float s:signs){
                vec3 end(s*11.349f,.726f,z-pitch*.5f);
                plate(end,Z*(s*.31f),up*1.37f,finish(6,7),vec3(.68f),-s*X);
            }
        }
        if(t!=Control){
            for(float s:signs){
                vec3 c(s*6.921f,h-.99f,d-.314f);
                grill(c,-Z,2.351f,1.121f,finish(2,7),11);
            }
        }
    }
    if(t==Grid||t==Computing){
        for(float s:signs)for(float x:{3.57f,7.924f}){
            float end=t==Grid?17.16f:14.75f;
            vec3 p(s*x,2.296f,4.866f);
            for(int j=-1;j<=1;j++){
                vec3 a=p+X*(j*.187f);
                line(a,vec3(a.x,a.y,end),.045f,Cable,j==0?seaGreen:j<0?gunmetal:lastRed,7);
                line(a,a+up*.291f,.032f,Cable,ink,7);
            }
            for(int j=0;j<5;j++){
                vec3 q=mix(p,vec3(p.x,p.y,end),j*.25f);
                box(q,{.743f,.145f,.067f},Titanium,steel);
                line(q+up*.059f,q+up*(h-2.296f),.019f,Titanium,steel,5);
            }
        }
    }else if(t==Water||t==Gas){
        for(float s:signs)for(int j=0;j<4;j++){
            vec3 n=-X*s,p(s*4.893f,1.903f,5.77f+j*4.162f);
            line(p-n*.073f,p+n*.218f,.163f,Titanium,gunmetal,12,true);
            gauge(p+n*.182f,n,.231f,(j-1.3f)*.653f*s);
            for(float f:signs){
                vec3 q=p+Z*(f*.419f)-n*.083f;
                vec3 elbow=q+n*.14f;
                line(q,elbow,.045f,Copper,bronze,8,true);
                line(elbow,elbow+up*.913f,.041f,Chrome,nickel,9);
                line(elbow+up*.905f,q+up*.905f,.045f,Titanium,steel,8,true);
            }
            vec3 label=p+n*.04f-up*.691f;
            inset(label,n,.476f,.354f,finish(17,2),.071f,gunmetal);
        }
    }else if(t==Workshop){
        for(float s:signs)for(int j=0;j<3;j++){
            vec3 p(s*5.314f+1.942f,1.496f,6.14f+j*(d-10.f)*.5f-.569f);
            inset(p,-Z,.63f,.813f,finish(7,j==0?7:j==1?3:5,LivePanel),.078f,gunmetal);
            for(int k=-1;k<=1;k++){
                vec3 q=p-Z*.067f+up*(k*.141f)+X*.219f;
                line(q,q-Z*.064f,.047f,Satin,gunmetal,12,true);
                line(q-Z*.064f,q-Z*.077f,.033f,Marker,k==0?jade:honey,12,true);
            }
        }
    }else if(t==Quarters){
        for(float s:signs)for(int j=0;j<4;j++){
            vec3 p(3.792f*s,1.261f,5.648f+j*3.685f);
            inset(p,-Z,2.082f,.931f,finish(8,4,PadPanel),.054f,nickel);
            inset(p+X*(1.662f*s),-Z,.457f,.624f,finish(5,5,EnamelPanel),.068f,ivory);
        }
    }
    interior(false);
}

void Builder::bayDetail(bool orbital){
    // Conformal blankets never use a rectangular decal tangent to the
    // cylinder. Subdivide and bend the trim and the substrate together.
    const vec3 center(0,-drop+6.471f,28);
    for(int j=-3;j<=3;j++){
        float x=7.225f*j;
        float r=orbital?3.371f-(abs(j)%2)*.59f:3.779f-.272f*abs(j);
        auto point=[&](float dx,float a,float extra){
            return center+vec3(x+dx,(r+extra)*cos(a),(r+extra)*sin(a));
        };
        for(float s:signs){
            auto panel=[&](float l,float width,float from,float arc,int material,vec3 shade){
                const int n=max(2,int(arc*9));
                const float f=l+width;
                for(int i=0;i<n;i++){
                    float v0=float(i)/n,v1=float(i+1)/n;
                    float a=s*(from+arc*v0),b=s*(from+arc*v1);
                    uint32_t start=uint32_t(out->vertices.size());
                    vec3 na(0,cos(a),sin(a)),nb(0,cos(b),sin(b));
                    out->put(point(l,a,.028f),na,{0,v0},material,shade);
                    out->put(point(f,a,.028f),na,{1,v0},material,shade);
                    out->put(point(f,b,.028f),nb,{1,v1},material,shade);
                    out->put(point(l,b,.028f),nb,{0,v1},material,shade);
                    out->face(start,start+1,start+2,start+3);
                }
            };
            for(int k=-1;k<=1;k++){
                int id=orbital?(j%2?0:(k==0?1:7)):((k+j)%2==0?4:1);
                panel(1.851f*k-.89f,1.788f,.371f,.646f,finish(orbital?8:14,id,PadPanel),
                      orbital?vec3(.962f):vec3(1.088f));
                panel(1.851f*k-.89f,1.788f,2.126f,.615f,finish(orbital?16:17,k==0?1:6),vec3(.891f));
            }
            for(float side:signs){
                float dx=1.966f*side;
                panel(dx-.707f,1.414f,1.058f,.842f,finish(orbital?17:12,j%2?4:6),pale);
                for(float angle:{.357f,1.021f,1.931f,2.097f,2.754f}){
                    line(point(dx-.912f,s*angle,.037f),point(dx+.919f,s*angle,.037f),
                         .042f,Titanium,aluminium,6);
                }
            }
            vec3 base(x,-drop,28+s*4.833f);
            if(j==0||abs(j)==3){
                // Separate sheathed looms hang with a smooth gravity sag.
                for(int i=0;i<4;i++){
                    vec3 a=point(-1.773f+i*.321f,s*2.179f,.051f);
                    vec3 b=base+vec3(.881f+i*.163f,1.109f,1.17f*s);
                    vec3 p=a;
                    for(int step=1;step<=13;step++){
                        float t=step/13.f;
                        vec3 next=mix(a,b,t)+vec3(.049f*i,-1.351f+.11f*i,1.077f*s)*sin(t*pi);
                        line(p,next,.067f,Cable,i==0?lastRed:i==1?steel:ink,7);
                        if(step==2||step==7||step==10)
                            line(mix(p,next,.388f),mix(p,next,.727f),.082f,Chrome,nickel,7);
                        p=next;
                    }
                }
                box(base+vec3(1.067f,.644f,s*1.22f),{1.592f,1.288f,.922f},Titanium,gunmetal,true);
                inset(base+vec3(1.067f,.71f,s*1.688f),Z*s,1.334f,.887f,finish(16,7,LivePanel),.056f,nickel);
            }
        }
    }
    interior(true);
    for(float s:signs){
        for(int i=-2;i<=2;i++){
            vec3 p(i*11.637f,-drop,28+4.987f*s);
            vec3 n=Z*s;
            plate(p+n*.506f+up*2.981f,X*(.724f*s),up*3.828f,finish(6,3),vec3(1),n);
            for(float k:signs){
                vec3 ram=p+up*.836f+X*(1.39f*k);
                vec3 head=p+up*3.412f+X*(.413f*k);
                vec3 mid=mix(ram,head,.638f);
                line(ram,mid,.124f,Paint,yellow,12,true);
                line(mid,head,.082f,Chrome,chrome,12,true);
                line(head-Z*.242f,head+Z*.242f,.169f,Titanium,nickel,12,true);
                for(float d:signs)fastener(ram+Z*(d*.37f),up,.067f);
            }
            inset(p+up*.447f+n*.982f,n,1.389f,.578f,finish(6,0),.055f,nickel);
            for(int k=0;k<6;k++){
                vec3 cleat=p+up*(1.214f+.564f*k)+n*.531f;
                line(cleat-X*.331f,cleat+X*.331f,.034f,Chrome,nickel,7,true);
            }
        }
        // Equipment channels return around the upper gallery, above the
        // pit retaining wall. Keep the full stair width free of detailing.
        for(int i=-5;i<=5;i++){
            vec3 p(11.36f*i,3.464f,28+s*27.439f);
            if(s<0)continue;
            inset(p,-Z,4.472f,4.133f,finish(11,i%2==0?2:5),.229f,gunmetal);
            for(float k:signs){
                vec3 q=p+X*(2.558f*k);
                line(q-up*3.461f,q+up*5.894f,.173f,Titanium,steel,10);
                for(int j=-1;j<=1;j++){
                    vec3 clamp=q+up*(j*2.648f);
                    line(clamp-up*.078f,clamp+up*.078f,.207f,Chrome,steel,10,true);
                }
            }
        }
    }
    for(int i=0;i<3;i++){
        float x=(i-1)*37.f+4.143f,z=21.747f+i*5.412f;
        for(float s:signs){
            vec3 p(x,3.044f,z+s*.556f);
            inset(p,Z*s,.749f,.734f,finish(6,8),.096f,gunmetal);
            line(p+Z*(s*.084f),p+Z*(s*.153f),.129f,Chrome,steel,10,true);
            vec3 carrier(x+s*1.647f,8.828f,0);
            for(int j=0;j<7;j++)
                plate(carrier+Z*(11.31f+5.509f*j),-Z*(5.41f*s),up*.681f,
                      finish(6,0),mix(nickel,yellow,.532f),X*s);
        }
        for(int j=-6;j<=6;j++)ring({x+j*.138f,9.916f,z},X,.529f,.037f,Cable,graphite,15,4);
    }
    interior(false);
}
} // namespace isle::lab
