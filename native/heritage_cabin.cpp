#include "heritage.hpp"

namespace isle::coach {
namespace {
const vec3 nut(.422f,.241f,.141f),hide(.107f,.097f,.092f),trimTan(.768f,.631f,.436f);
const vec3 column=safe(vec3(0,.389f,1)),tilt=cross(column,across);
const vec3 dashAxis=safe(vec3(0,.19f,1)),vertical=cross(dashAxis,across);
const mat3 upright(across,vertical,dashAxis);
}
void Heritage::bucket(float side){
    const vec3 o(side*car.eye.x,car.eye.y-.651f,car.eye.z);
    int fabric=id==Seafoam?Weft:Leather;
    vec3 leather=s.interior;
    vec3 insert=id==Mist?vec3(.618f,.526f,.419f):id==Seafoam?vec3(.233f,.266f,.289f):s.interior*1.16f;
    vec3 z=safe(vec3(0,-.184f,1.f)),y=cross(z,across);
    mat3 rake(across,y,z);
    vec3 base=o+vec3(0,-.019f,-.133f);
    vec3 back=o+vec3(0,.286f,.133f);
    pad(b,base,{.247f,.077f,.247f},fabric,leather);
    pad(b,back,{.229f,.289f,.073f},fabric,leather,.494f,rake);
    if(id!=Mist){
        float high=id==Garnet?.361f:.368f;
        for(float sign:signs){
            auto a=back+sign*.084f*across;
            bar(a+y*.259f,a+y*.371f,.007f);
        }
        pad(b,back+y*high-z*.016f,{.137f,.099f,.066f},fabric,leather,.584f,rake);
    }else{
        pad(b,back+y*.275f,{.183f,.032f,.07f},Leather,leather,.46f,rake);
    }
    if(lite)return;
    pad(b,base+up*.061f,{.163f,.024f,.188f},Reed,insert,.461f);
    pad(b,back-.068f*z,{.159f,.021f+.232f,.021f},Reed,insert,.386f,rake);
    for(float a:signs){
        vec3 q=back+across*(a*.184f)-z*.052f;
        pad(b,q,{.054f,.249f,id>=Garnet?.063f:.045f},fabric,leather,.67f,rake);
        pad(b,base+across*(a*.197f)+up*.058f,{.046f,.051f,.21f},fabric,leather,.74f);
        b.rod(q-y*.211f-z*.05f,q+y*.211f-z*.05f,.0021f,.0021f,Stitch,insert*1.448f,5);
        auto rail=o+vec3(a*.152f,-.068f,-.137f);
        b.beam(rail-aft*.191f,rail+aft*.191f,.045f,.035f,Alloy,coal);
    }
    if(id!=Mist){
        auto clip=o+vec3(-side*.239f,.069f,.056f);
        pad(b,clip,{.021f,.039f,.025f},Trim,coal);
        b.box(clip+up*.04f,{.028f,.009f,.028f},Trim,{.687f,.062f,.034f});
        auto upper=vec3(side*.528f,s.height-.115f,car.eye.z+.198f);
        bar(upper,upper+side*across*.062f,.015f,Trim,coal);
        b.beam(upper,o+vec3(side*.241f,0,.039f),.036f,.006f,Weft,rubber);
    }
}
void Heritage::wheel(){
    vec3 p=car.eye+vec3(0,-.369f,-.422f);
    m.pivot=p;
    auto& w=m.helm;
    int mat=id==Seafoam||id==Garnet?Leather:int(Walnut);
    vec3 tone=mat==Walnut?nut:hide;
    float radius=id==Mist?.189f:id==Seafoam?.178f:.169f;
    auto point=[&](float a){return p+radius*(cos(a)*across+sin(a)*tilt);};
    arch(w,p,column,radius,mat==Walnut?.013f:.0175f,mat,tone,64,10);
    if(!lite){
        arch(w,p+column*.011f,column,radius-.007f,.0013f,mat==Walnut?Bright:int(Stitch),mat==Walnut?chrome:s.interior*1.72f,57,4);
        for(int k=0;k<24;++k){
            auto q=point(k*tau/24.f)-column*.009f;
            w.ellipsoid(q,{.011f,.012f,.009f},mat,tone,7,5);
        }
    }
    b.rod(p-.016f*column,p-.342f*column,.034f,.061f,Trim,rubber,16,true);
    if(id==Seafoam){
        pad(w,p,{.102f,.054f,.031f},Leather,rubber,.42f,mat3(across,tilt,column));
        for(float side:signs){
            w.beam(p,point(side>0?.022f:pi-.022f),.051f,.033f,Leather,rubber);
            w.beam(p,point(1.5f*pi+.491f*side),.047f,.025f,Leather,rubber);
            w.beam(p+column*.032f+side*.079f*across,p+column*.016f+side*.132f*across,.016f,.005f,Trim,coal);
        }
        if(!lite)badge(w,p+column*.032f,across,tilt,{.064f,.021f},.004f,Alloy,chrome*.686f);
    }else{
        bool slim=id==Mist;
        for(float a:{-.084f,pi+.084f,1.5f*pi}){
            if(slim&&a>4.f)continue;
            vec3 radial=across*cos(a)+tilt*sin(a),tangential=cross(column,radial);
            vec3 hub=p-.014f*column;
            w.boxAxes(hub+.5f*radius*radial,radius*radial,(slim?.02f:.041f)*tangential,.009f*column,slim?Bright:Alloy,id==Garnet?rubber:chrome);
            if(!lite)for(int j=0;j<3;++j){
                auto q=hub+radial*(.058f+.035f*j);
                float r=slim?.004f:.012f-.0016f*j;
                w.rod(q,q+column*.006f,r,r,Trim,coal,12,true);
            }
        }
        if(slim)arch(w,p+column*.003f,column,.122f,.004f,Bright,chrome,46,5);
        float r=slim?.052f:.048f;
        w.rod(p-column*.026f,p+column*.005f,r,r*.911f,Alloy,chrome,24,true);
        w.rod(p+column*.005f,p+column*.017f,r*.892f,r*.679f,Leather,coal,24,true);
        if(!lite){
            arch(w,p+column*.017f,column,.028f,.001f,Bright,chrome,22,4);
            for(float a:signs)w.rod(p+column*.019f-tilt*.014f,p+across*a*.011f+column*.019f+tilt*.013f,.002f,.002f,Bright,chrome,5,true);
        }
    }
    if(lite)return;
    for(float side:signs){
        vec3 a=p-column*.111f+tilt*.017f,h=a+(side*.223f)*across+tilt*.037f;
        bar(a,h,.008f,id==Mist?Bright:Trim,id==Mist?chrome:rubber);
        bar(h-side*across*.067f,h,.014f,Trim,hide);
        for(int i=0;i<3;++i){
            vec3 q=h-side*across*(.009f+i*.008f);
            bar(q,q-.002f*side*across,.0146f,Trim,vec3(.528f));
        }
    }
}
void Heritage::dial(vec3 p,float radius,int mat){
    int n=lite?10:34;
    b.rod(p-.056f*dashAxis,p-.007f*dashAxis,radius*1.152f,radius*1.115f,Trim,coal,n,true);
    arch(b,p,dashAxis,radius*1.025f,radius*.055f,id==Seafoam?Trim:Bright,id==Seafoam?coal:chrome,n);
    uint32_t hub=b.put(p,dashAxis,vec2(.5f),mat,vec3(1));
    for(int i=0;i<=n;++i){
        float a=tau*i/n;
        auto k=b.put(p+radius*(cos(a)*across+sin(a)*vertical),dashAxis,
                     vec2(.5f)+.5f*vec2(cos(a),-sin(a)),mat,vec3(1));
        if(i)b.tri(hub,k-1,k);
    }
    if(!lite)bar(p,p+.004f*dashAxis,radius*.061f,Bright,chrome*.668f);
}
} // namespace isle::coach

namespace isle::coach {
void Heritage::cluster(){
    float z=car.eye.z-.639f,y=car.eye.y-.342f;
    bool wood=id==Mist||id==PorcelainGT;
    int material=wood?int(Walnut):Leather;
    auto tint=wood?nut:rubber;
    float top=car.eye.y-.207f;
    pad(b,{0,y-.019f,z-.105f},{.666f,.102f,.103f},material,tint,.217f,upright);
    pad(b,{0,top-.037f,(s.frontGlass+z)*.5f-.068f},{.633f,.043f,.099f+(z-s.frontGlass)*.5f},Leather,hide,.416f);
    // A padded glare shield. Its curved edge follows the gauge binnacles.
    auto pod=[&](float cx,float w,float h){
        for(float side:signs)surface(b,tess(26),tess(6),Leather,hide,up*side,[&](float u,float v){
            float a=(u-.5f)*pi;
            return vec3(cx+w*sin(a),y+h*cos(a)+side*.008f+.008f*sin(pi*v),z+.052f-.151f*v);
        });
    };
    vec3 center(car.eye.x,y,z+.047f);
    if(id==Mist){
        pod(center.x,.215f,.117f);
        dial(center,.081f,SpeedFace);
        for(float a:signs)dial(center+across*(a*.144f),.043f,a<0?TachFace:AuxFace);
    }else{
        if(id!=Garnet)pod(center.x,.205f,.129f);
        for(float a:signs){
            vec3 p=center+across*(a*.088f);
            if(id==Garnet)pod(p.x,.088f,.124f);
            dial(p,.074f,a<0?TachFace:SpeedFace);
        }
    }
    if(id!=Seafoam){
        for(int i=-1;i<=1;i++){
            auto p=vec3(i*.092f,y+(id==Garnet?.077f:.025f),z+(id==Garnet?.078f:.039f));
            if(id==Garnet)b.rod(p-.149f*aft,p,.053f,.045f,Trim,hide,tess(24),true);
            dial(p,.039f,AuxFace);
        }
    }
    if(lite)return;
    pad(b,{-.369f,y-.035f,z+.003f},{.208f,.073f,.016f},material,tint*.91f,.267f,upright);
    bar({-.428f,y,z+.02f},{-.312f,y,z+.02f},.008f,wood?Bright:Alloy,chrome);
    for(float a:signs){
        for(int i=0;i<(id==Seafoam?2:1);++i){
            auto p=i==0?vec3(.589f*a,y+.006f,z+.025f):vec3(.064f*a,y+.047f,z+.028f);
            pad(b,p,{.058f,.033f,.012f},Trim,coal,.269f,upright);
            for(int j=-2;j<=2;j++){
                auto q=p+.014f*dashAxis+.011f*j*vertical;
                b.boxAxes(q,across*.096f,up*.002f,aft*.012f,Trim,rubber*1.57f);
            }
        }
        auto p=vec3(.119f*a,y-.063f,z+.081f);
        b.rod(p-aft*.023f,p,.024f,.021f,Alloy,chrome,22,true);
        b.rod(p,p+aft*.009f,.019f,.017f,Trim,rubber,22,true);
        b.rod(p+aft*.009f,p+aft*.009f+up*.014f,.001f,.001f,Leather,chrome,4);
    }
    // Receiver, tuning scale, push keys, ventilation and manual shifter.
    vec3 rc(0,y-.072f,z+.053f);
    pad(b,rc,{.154f,.051f,.026f},Trim,rubber,.277f);
    inlay(rc+aft*.027f+up*.009f,across,up,.179f,.027f,.004f,Trim,coal);
    for(int i=0;i<27;i++){
        auto p=rc+vec3((i-13)*.006f,.002f,.028f);
        b.rod(p,p+up*(i%5?.007f:.014f),.00079f,.00079f,Lumen,id==Seafoam?vec3(.17f,.676f,.537f):trimTan,4);
    }
    b.box(rc+vec3(.013f,.009f,.029f),{.002f,.021f,.001f},Lumen,{.808f,.135f,.019f});
    for(int i=-3;i<4;i++)
        pad(b,rc+vec3(.025f*i,-.023f,.028f),{.011f,.009f,.007f},i==3?Marker:Alloy,i==3?vec3(.701,.11,.062):chrome*.364f);
    pad(b,rc+vec3(0,-.102f,-.042f),{.131f,.088f,.061f},material,tint,.311f);
    for(int i=-1;i<=1;i++){
        auto q=rc+vec3(.074f*i,-.099f,.02f);
        arch(b,q,aft,.026f,.004f,Alloy,chrome,18);
        bar(q,q+aft*.018f,.022f,Trim,rubber,18);
        bar(q+aft*.019f,q+aft*.019f+up*.017f,.002f,Leather,chrome);
    }
    auto deck=car.eye+vec3(-car.eye.x,-.573f,-.171f);
    pad(b,deck-up*.069f,{.118f,.084f,.391f},Leather,s.interior,.328f);
    pad(b,deck+up*.018f,{.109f,.013f,.329f},material,tint,.356f);
    auto boot=deck+vec3(0,.034f,-.108f);
    arch(b,boot,up,.068f,.004f,Alloy,chrome,18);
    for(int i=0;i<4;i++)
        b.rod(boot+up*(.016f*i),boot+up*(.016f*(i+1)),.057f-.009f*i,.042f-.009f*i,Leather,rubber,14,true);
    auto knob=boot+vec3(0,.149f,.024f);
    bar(boot+up*.04f,knob,.008f);
    pad(b,knob,vec3(.033f,.039f,.033f),material,wood?nut:hide,.75f);
    for(int i=-1;i<=1;i++){
        auto p=knob+up*.039f+across*(.009f*i);
        bar(p-aft*.009f,p+aft*.009f,.0011f,Bright,chrome,4);
    }
    bar(knob+up*.039f-across*.009f,knob+up*.039f+across*.009f,.001f,Bright,chrome,4);
    auto brake=deck+vec3(.072f,.065f,.041f);
    bar(brake,brake+vec3(0,-.032f,.191f),.012f,Trim,coal);
    bar(brake-aft*.047f,brake+aft*.083f,.015f,Leather,hide);
    pad(b,deck+vec3(0,.061f,.287f),{.108f,.061f,.13f},Leather,s.interior,.511f);
    for(int i=0;i<3;i++){
        vec3 a=vec3(car.eye.x+(i-1)*.111f,s.belly+.142f,z+.044f);
        bar(a,a+vec3(0,.107f,-.037f),.007f,Alloy,rubber);
        pad(b,a,{i==2?.022f:.042f,.051f,.008f},Reed,rubber,.369f);
    }
}
void Heritage::pilot(){
    Batch& d=m.driver;
    auto skin=vec3(.628f,.409f,.309f),shirt=vec3(.251f,.311f,.313f);
    vec3 p=car.eye+vec3(0,-.216f,.026f);
    vec3 head=car.eye+vec3(0,-.007f,0);
    d.ellipsoid(p-.122f*up,{.182f,.245f,.115f},Weft,shirt,tess(24),tess(14),0,.171f);
    d.rod(p,p+up*.167f,.065f,.058f,Leather,skin,12,true);
    d.ellipsoid(head,{.082f,.115f,.102f},Leather,skin,tess(23),tess(13));
    d.ellipsoid(head+vec3(0,.047f,.018f),{.092f,.093f,.109f},Weft,{.151,.11,.088},tess(23),tess(14));
    d.ellipsoid(head+vec3(0,-.062f,.097f),{.081f,.141f,.068f},Weft,{.15,.112,.088},tess(16),tess(10),0,-.277f);
    for(float side:signs){
        vec3 a=p+across*.168f*side;
        vec3 e=a+vec3(.041f*side,-.206f,-.126f);
        vec3 g=m.pivot+across*.166f*side+tilt*.033f;
        d.rod(a,e,.061f,.046f,Weft,shirt,12,true);
        d.ellipsoid(a,vec3(.069f),Weft,shirt,tess(16),tess(10));
        d.rod(e,g,.046f,.027f,Leather,skin,12);
        d.ellipsoid(g,{.033f,.047f,.041f},Leather,skin);
        if(!lite){
            d.ellipsoid(head+vec3(.032f*side,.001f,-.095f),{.013f,.0045f,.006f},Leather,coal);
            d.ellipsoid(head+.082f*side*across,{.012f,.027f,.019f},Leather,skin);
            vec3 knee=p+vec3(side*.102f,-.293f,-.394f);
            d.rod(p+vec3(side*.078f,-.341f,.006f),knee,.083f,.067f,Weft,{.219,.208,.191},12,true);
            d.rod(knee,knee+vec3(0,-.148f,-.186f),.066f,.045f,Weft,{.207,.201,.169},12,true);
        }
    }
    if(id!=Mist)d.beam(p+vec3(.172f,.055f,-.094f),p+vec3(-.136f,-.322f,-.138f),.043f,.007f,Weft,coal);
}
void Heritage::cockpit(){
    float y=car.eye.y-.688f,z=car.eye.z+.374f;
    b.box({0,s.belly+.083f,.234f},{1.34f,.124f,1.921f},Weft,s.carpet);
    // Under the fastbacks a sloping parcel shelf takes the place of
    // the rear pair of seats in the two larger four-seat cars.
    if(id<2){
        pad(b,{0,y+.026f,z+.102f},{.609f,.084f,.215f},Reed,s.interior,.41f);
        pad(b,{0,y+.207f,z+.321f},{.597f,.213f,.067f},Leather,s.interior,.566f,upright);
        for(float side:signs)
            pad(b,{side*.329f,y+.222f,z+.264f},{.208f,.174f,.03f},Reed,s.interior*1.331f,.539f,upright);
    }
    pad(b,{0,.691f,s.backGlass-.197f},{.602f,.061f,.293f},Weft,s.carpet,.334f);
    for(float side:signs){
        float x=side*(id==PorcelainGT?.653f:.673f);
        float top=id==Mist?.826f:id==Seafoam?.812f:id==Garnet?.755f:.697f;
        pad(b,{x,top-.203f,.071f},{.032f,.203f,.713f},Leather,s.interior,.418f);
        pad(b,{x-side*.039f,.538f,.079f},{.043f,.036f,.205f},Leather,s.interior*.88f);
        if(!lite){
            pad(b,{x-side*.034f,top-.067f,.085f},{.016f,.019f,.499f},id==Mist||id==PorcelainGT?int(Walnut):Alloy,id==Seafoam||id==Garnet?rubber:nut);
            bar({side*.624f,.67f,-.091f},{side*.624f,.67f,.058f},.011f);
            bar({side*.624f,.581f,-.097f},{side*.604f,.631f,.041f},.017f,Leather,s.interior);
            if(id!=Seafoam){
                bar({side*.62f,.547f,-.23f},{side*.611f,.493f,-.32f},.009f);
                bar({side*.611f,.493f,-.32f},{side*.581f,.493f,-.32f},.019f,Trim,coal);
            }
            for(int i=0;i<8;i++)bar({side*.638f,.471f+i*.007f,-.212f},{side*.638f,.471f+i*.007f,-.062f},.0024f,Trim,coal,4);
            pad(b,{side*.294f,s.height-.064f,s.frontRail+.073f},{.171f,.012f,.077f},Weft,s.interior);
        }
        bucket(side);
    }
    vec3 p=screen(-1,0,.82f)+vec3(0,-.017f,.056f);
    bar(p,p+vec3(0,.044f,-.071f),.009f,Trim,coal);
    pad(b,p,{.116f,.036f,.016f},Trim,coal);
    inlay(p+aft*.017f,across,up,.219f,.061f,.014f,Mirror,chrome);
    wheel();cluster();pilot();
}
} // namespace isle::coach
