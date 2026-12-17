#include "research.hpp"
namespace isle::lab {
using namespace yard;
void Builder::shell(Type type){
    const float d=fit[type].depth,h=fit[type].height;
    bool lounge=type==Commons||type==Quarters,white=type==Clean||type==Care||type==Garden;
    bool shop=h>7.f||type==Workshop||type==Water||type==Gas||type==Grid;
    int wall=shop?int(Concrete):int(ServicePanel);
    vec3 base=white?alabaster:lounge?cream:shop?cement:industrial;
    floor(-12,12,0,d,0,.305f,lounge?RubberFloor:shop?SteelFloor:Epoxy,
          shop?industrial:white?alabaster:vec3(.716f,.712f,.701f));
    box({0,h+.122f,d*.5f},{24,.254f,d},white||lounge?Cove:Concrete,base,true);
    box({0,h*.5f,d-.156f},{24,h,.311f},wall,base,true);
    vec3 trim=lounge?vec3(.568f,.524f,.446f):white?vec3(.723f,.757f,.786f):storm;
    for(float s:signs){
        box({s*11.857f,h*.5f,d*.5f},{.285f,h,d},wall,base,true);
        for(int j=0;j<int(d/4);j++){
            float z=(j+.5f)*d/int(d/4);
            vec3 p(11.546f*s,h*.5f,z);
            box(p,{.332f,h,.335f},shop?int(Concrete):int(Satin),shop?cement:trim,true);
            if(shop){
                box({11.525f*s,.691f,z},{.357f,1.382f,.38f},Paint,yellow);
                girder({11.39f*s,h-.872f,z},{(s*11.39f)-s*.869f,h-.124f,z},.257f,.207f,aluminium);
            }
        }
        // The walls facing the gallery are cut for real observation
        // windows. A protected rim and a second frame are on the room side.
        box({s*2.314f,1.638f,.152f},{1.622f,3.276f,.304f},wall,base,true);
        box({s*10.783f,1.638f,.152f},{2.446f,3.276f,.304f},wall,base,true);
        box({s*6.34f,.481f,.154f},{6.461f,.962f,.306f},wall,base,true);
        box({s*6.34f,2.94f,.154f},{6.461f,.678f,.306f},wall,base,true);
        for(int j=0;j<3;j++){
            vec3 p(s*(4.195f+2.146f*j),1.778f,.166f);
            if(lounge||type==Gas||type==Computing)
                box(p,{2.146f,1.724f,.258f},ServicePanel,base);
            else plate(p,-X*2.145f,up*1.664f,Clear,blue,-Z);
            for(float edge:signs){
                box(p+X*(edge*1.039f),{.073f,1.779f,.476f},Satin,trim);
                box(p+up*(edge*.849f),{2.213f,.094f,.491f},Titanium,trim);
            }
        }
        barrier({s*6.339f,1.768f,.152f},{6.425f,1.697f,.299f});
        box({s*6.35f,.867f,.176f},{6.7f,.132f,.874f},Titanium,trim);
        box({s*6.821f,.115f,-.044f},{10.337f,.223f,.154f},Satin,trim);
        soft({s*1.527f,1.386f,.149f},{.254f,2.807f,.73f},.114f,Titanium,trim,true);
        box({s*1.523f,1.526f,-.236f},{.035f,2.19f,.031f},Cool,ice);
        // Pocket door leaves remain recessed when open.
        box({s*1.983f,1.313f,.331f},{1.166f,2.656f,.118f},Satin,industrial,true);
        vec3 panel(s*1.981f,1.322f,-.041f);
        soft(panel,{.439f,.635f,.114f},.052f,Titanium,storm);
        box(panel-Z*.059f+up*.123f,{.293f,.163f,.047f},Screen,ice);
        for(int j=0;j<3;j++)for(int i=0;i<3;i++)
            box(panel+vec3(.087f*(i-1),-.041f-.069f*j,-.064f),{.062f,.046f,.019f},
                j==2&&i==1?Marker:Rubber,j==2&&i==1?jade:steel);
        box({s*1.518f,.012f,.149f},{.124f,.024f,1.859f},Paint,shop?yellow:trim);
        if(lounge){
            vec3 q(s*1.891f,1.842f,.43f);
            line(q,q+Z*.042f,.27f,Frosted,blue,22,true);
            ring(q+Z*.047f,Z,.278f,.036f,Chrome,steel,26);
        }
        // Indirect cove and backing behind the laboratory benches.
        box({11.436f*s,1.341f,d*.5f},{.039f,.151f,d-.619f},Satin,trim);
        box({11.563f*s,.141f,d*.5f},{.376f,.282f,d-.255f},Titanium,trim);
        if(shop)stripe({s*4.67f,.005f,1.629f},{s*4.67f,.005f,d-1.26f},.082f,.013f,yellow);
        for(int j=0;j<4;j++){
            float x=s*(2.112f+2.438f*j);
            box({x,h-.11f,d*.5f},{.127f,.248f,d-.123f},Satin,trim);
        }
    }
    box({0,(h+3.268f)*.5f,.164f},{24,h-3.261f,.333f},wall,base,true);
    box({0,2.989f,.134f},{3.061f,.622f,.367f},wall,base,true);
    soft({0,2.72f,.149f},{3.312f,.207f,.683f},.087f,Titanium,trim);
    box({0,2.593f,.183f},{2.434f,.046f,.136f},Cool,lamp);
    for(float s:signs){
        vec3 p(s*2.353f,2.094f,-.022f);
        box(p,{1.267f,.453f,.071f},Satin,graphite);
        label(p-Z*.046f,-X*1.208f,up*.361f,-1,-Z);
    }
    float bottom=shop?h-.977f:h-.294f;
    int rows=int((d-1)/4.54f);
    for(int j=0;j<rows;j++){
        float z=(j+.5f)*d/rows;
        if(shop)girder({-11.706f,h-.287f,z},{11.706f,h-.287f,z},.447f,.321f,storm);
        for(int i=-2;i<=2;i++){
            vec3 p(i*4.312f,bottom,z);
            box(p,{.585f,.147f,2.537f},Satin,trim);
            for(float s:signs){
                line(p+Z*(s*.993f),{p.x,h,p.z+s*.993f},.023f,Titanium,steel,6);
                box(p+up*(-.077f)+X*(.129f*s),{.201f,.036f,2.423f},
                    lounge?Warm:Cool,lounge?vec3(1.244f,1.106f,.821f):lamp);
            }
        }
    }
}
void Builder::room(Type type){
    shell(type);
    services(type);
    benches(type);
    roomDetail(type);
}
void Builder::chair(vec3 p,float a,vec3 tone){
    auto at=[&](vec3 c){return p+yawed(c,a);};
    mat3 m=mat3(lateral(a),up,-forward(a));
    line(p+up*.087f,p+up*.449f,.043f,Chrome,chrome,8,true);
    soft(at({0,.47f,0}),{.57f,.134f,.514f},.064f,Leather,tone,false,1,m);
    soft(at({0,.83f,-.251f}),{.579f,.613f,.121f},.058f,Leather,tone,false,1,m);
    barrier(p+up*.543f,{.613f,1.08f,.623f});
    interior(true);
    for(int j=0;j<5;j++){
        vec3 base=p+ray(j*tau/5,.083f,.299f);
        line(p+up*.151f,base,.026f,Titanium,storm,5);
        line(base-X*.029f,base+X*.029f,.065f,Rubber,seal,7,true);
    }
    for(float s:signs){
        line(at({s*.28f,.441f,0}),at({s*.28f,.716f,0}),.019f,Chrome,steel);
        strip(at({s*.28f,.716f,-.117f}),at({s*.28f,.716f,.169f}),.054f,.071f,Satin,storm);
    }
    interior(false);
}
void Builder::desk(vec3 p,float a,int count,bool seat){
    auto at=[&](vec3 c){return p+yawed(c,a);};
    mat3 m=mat3(lateral(a),up,-forward(a));
    auto offset=[&](vec3 v){return m*v;};
    float w=max(1.881f,.812f*count+.264f);
    out->box(at({0,.788f,0}),{w,.083f,.899f},ServicePanel,aluminium,1.61f,a);
    barrier(p+up*.386f,abs(m[0])*w+abs(m[2])*.869f+up*.797f);
    for(float s:signs){
        vec3 q=at({s*(w*.5f-.174f),0,.097f});
        out->box(q+up*.374f,{.236f,.756f,.711f},Satin,graphite,1.2f,a);
        out->box(q+up*.051f,{.311f,.102f,.791f},Chrome,steel,1.2f,a);
    }
    for(int i=0;i<count;i++){
        vec3 q=at({(i+.5f-count*.5f)*.784f,1.222f,.202f});
        out->box(q,{.746f,.474f,.057f},Rubber,ink,1.f,a);
        int channel=(int(abs(17.f*p.z+5.f*p.x))+i*5)%12;
        plate(q-m[2]*.034f,-m[0]*.695f,up*.42f,68+(channel+1)*100,ice,-m[2]);
        line(q-up*.408f,q-up*.187f,.034f,Titanium,storm,9);
        out->box(q-up*.374f,{.364f,.048f,.231f},Titanium,storm,1.f,a);
    }
    if(seat)chair(at({-.136f,0,-.831f}),a+.117f);
    interior(true);
    auto pad=at({-.096f,.846f,-.209f});
    out->box(pad,{.492f,.029f,.162f},Rubber,ink,1.f,a);
    for(int i=0;i<5;i++)for(int j=0;j<11;j++)
        out->box(pad+offset(vec3(.04f*(j-5),.018f,.028f*(i-2))),{.036f,.009f,.024f},Satin,storm,1.f,a);
    sphere(at({.287f,.839f,-.271f}),{.04f,.031f,.059f},Leather,storm,8,4);
    vec3 cup=at({-.647f,.83f,-.182f});
    line(cup,cup+up*.145f,.064f,Gel,cream,10,true);
    line(cup+up*.145f,cup+up*.148f,.054f,Leather,walnut*.394f,10,true);
    ring(cup+up*.082f+m[0]*.072f,m[2],.038f,.008f,Gel,cream,10,4);
    interior(false);
}
void Builder::casework(vec3 c,float w,float h,float d,vec3 tone){
    box(c+up*(h*.5f),{w,h,d},Satin,tone,true);
    box(c+up*(h+.021f),{w+.062f,.044f,d+.061f},Titanium,steel);
    int n=max(1,int(w/.617f));
    for(int i=0;i<n;i++){
        vec3 p=c+vec3(w*((i+.5f)/n-.5f),h*.498f,-d*.505f);
        box(p,{w/n-.034f,h*.908f,.043f},ServicePanel,tone*.947f);
        line(p+vec3(-.097f,h*.278f,-.042f),p+vec3(.097f,h*.278f,-.042f),.021f,Chrome,chrome,6,true);
        if(h>1.23f)box(p+vec3(0,h*.349f,-.026f),{w/n*.661f,.157f,.033f},Slats,storm);
    }
}
void Builder::rack(vec3 p,float a,int style){
    auto at=[&](vec3 c){return p+yawed(c,a);};
    vec3 x=lateral(a),z=-forward(a);
    out->box(p+up*1.101f,{.874f,2.173f,.959f},Titanium,style==1?aluminium:storm,1.4f,a);
    barrier(p+up*1.101f,{.924f,2.17f,.924f});
    for(int i=0;i<8;i++){
        vec3 q=at({0,.205f+.251f*i,-.483f});
        out->box(q,{.794f,.226f,.058f},Satin,style?industrial:ink,1,a);
        const int panels[]={6,1,5,0,3,7,4,6};
        int offset=int(abs(p.z*9.312f+p.x*4.314f))%8;
        plate(q-z*.035f,-x*.538f,up*.207f,finish(7,panels[(i+offset)%8],LivePanel),vec3(1),-z);
        vec3 rail=q-z*.051f-x*.326f;
        line(rail-up*.071f,rail+up*.071f,.014f,Chrome,steel,6,true);
        for(int j=0;j<3;j++)out->box(q+x*(.277f+.039f*j)-z*.037f,
            {.022f,.047f,.019f},Marker,j==1?ice:i%4?jade:amber,1,a);
    }
    for(int j=0;j<2;j++)
        plate(at({0,.574f+j*1.066f,.482f}),x*.803f,up*1.044f,finish(7,style?2:j?1:4),vec3(1),z);
    for(float s:signs){
        for(int j=0;j<2;j++)plate(at({.439f*s,.574f+j*1.066f,0}),-z*(.917f*s),up*1.036f,
                                   finish(7,style?8:j?4:1),aluminium,x*s);
        line(at({s*.398f,.089f,-.509f}),at({s*.398f,2.133f,-.509f}),.012f,Chrome,chrome,6);
    }
}
void Builder::cart(vec3 p,float w){
    box(p+up*.623f,{w,.235f,6.92f},Titanium,graphite,true);
    box(p+up*.793f,{w+.108f,.133f,6.93f},SteelFloor,aluminium);
    for(float s:signs)for(int i=-2;i<=2;i++){
        plate(p+vec3(s*(w*.5f+.073f),.657f,i*1.336f),Z*(s*1.286f),up*.201f,finish(6,0),yellow,X*s);
    }
    barrier(p+up*.447f,{w,.899f,6.987f});
    for(float s:signs){
        box(p+X*(s*w*.5f)+up*.657f,{.139f,.224f,6.801f},Safety,yellow);
        box(p+Z*(3.458f*s)+up*.601f,{w,.269f,.149f},Paint,yellow);
        for(float d:signs)for(int i=0;i<2;i++){
            vec3 a=p+vec3(.7175f*s,.28f,d*(2.891f-i*.713f));
            line(a-X*.079f,a+X*.079f,.254f,Chrome,steel,18,true);
            line(a-X*.377f,a+X*.377f,.087f,Titanium,storm,9,true);
        }
    }
    vec3 drum=p+up*1.997f;
    line(drum-Z*2.706f,drum+Z*2.692f,1.022f,Gel,alabaster,28,true);
    barrier(p+up*1.933f,{2.058f,2.127f,5.48f});
    for(int i=-2;i<=2;i++)ring(drum+Z*(1.209f*i),Z,1.027f,.049f,Titanium,storm,25);
    for(float s:signs){
        box(drum+Z*(s*1.965f)-up*.955f,{w-.177f,.452f,.312f},Paint,yellow);
        line(drum+Z*(s*2.684f),drum+Z*(s*2.734f),.603f,Titanium,steel,28,true);
        ring(drum+Z*(s*2.738f),Z,.467f,.044f,Chrome,storm,19);
        plate(drum+Z*(s*2.746f),X*(s*.593f),up*.593f,finish(2,4),vec3(1),Z*s);
        for(int j=0;j<12;j++)fastener(drum+Z*(s*2.735f)+.546f*(X*cos(j*tau/12)+up*sin(j*tau/12)),Z*s,.027f);
    }
}
} // namespace isle::lab
