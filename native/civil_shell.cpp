#include "civil.hpp"
namespace isle::yard {
void Civil::keel(){
    float begin=k==2?2.067f:k==7?1.622f:.173f;
    float finish=k==7?back-.041f:back;
    // The longitudinal strip under each cabin is flat, including the
    // enclosed vestibule. The portal and steps continue the same floor.
    float a=k==0?1.463f:k==3?.535f:k==7?1.93f:k==2?2.18f:.947f;
    float fw=k==2?.897f:k==0?.937f:k==7?.949f:clear*.671f;
    int deck=k==7?Teak:k==5||k==4||k==6?Planking:k==1?Carpet:Rubber;
    vec3 floorTone=k==7?pine:k==1?vec3(.461f,.416f,.339f):deck==Planking?pine:graf*1.57f;
    floor(-fw,fw,begin,a,y,.108f,deck,floorTone);
    floor(-clear,clear,a,finish,y,.104f,deck,floorTone);
    float lower=k==2?1.945f:k==7?1.66f:.122f;
    shelter(-clear,clear,lower,finish,y-.156f,h);
    if(k!=2&&k!=7){
        // Recessed skirting, with a separate shadow reveal at deck level.
        for(float s:signs){
            auto run=[&](float lo,float hi){
                if(hi<=lo)return;
                vec3 q{(clear-.021f)*s,y+.057f,(lo+hi)*.5f};
                box(q,{.046f,.124f,hi-lo},Satin,metal);
                box(q-X*(s*.027f)+up*.027f,{.008f,.011f,hi-lo-.019f},k==3?Cool:Warm,light*.918f);
            };
            if(s<0)run(front,back);
            else{run(front,door-.5f*c.gap);run(door+.5f*c.gap,back);}
        }
    }
    if(k!=7){
        float start=k==2?3.361f:front;
        box({0,e+.033f,.5f*(start+back)},{2*clear,.068f,back-start},Satin,lining,true);
        box({0,(y+e)*.5f,back+.037f},{2*clear+.042f,e-y+.08f,.092f},Satin,lining,true);
        if(k!=2){
            float start=k==0?1.05f:k==6?1.2f:k==1?.538f:.487f;
            for(float s:signs){
                vec3 a{s*clear*.75f,y+.027f,start},b{s*(clear-.029f),y+.027f,front};
                rail(plane(a),plane(b),y-.277f,y+.339f,.112f);
            }
        }
    }
}
void Civil::shell(float lowerCut,float cut,int div,float a,float b){
    float floorLine=y-.054f,roofLine=e-.032f;
    float low=y-(k==0?.341f:k==3?.263f:.239f);
    float peak=h-(k==0?.192f:k==1?.042f:k==3?.066f:k==6?.075f:.008f);
    vec3 bottom=k==3?paint:k==4?paint:k==0?metal:trim;
    float lowerTop=low+lowerCut;
    float upperBase=peak-cut;
    float lower=max(lowerTop,floorLine),upper=min(roofLine,upperBase);
    if(lower>y+.281f)lower=y+.281f;
    for(float s:signs){
        for(int j=0;j<div;++j){
            auto arc=[&](int t,bool above){
                float g=t*pi*.5f/div;
                float r=above?cut:lowerCut;
                float height=above?upperBase+r*sin(g):lowerTop-r*sin(g);
                return vec3(s*(w-r+r*cos(g)),height,a);
            };
            for(int part=0;part<2;++part){
                vec3 p=arc(j,part),q=arc(j+1,part);
                vec3 normal=safe(vec3(s*abs(q.y-p.y),(part?1.f:-1.f)*abs(q.x-p.x),0.f));
                face(p,q,q+Z*(b-a),p+Z*(b-a),outer,part?paint:bottom,normal);
                vec3 hinge{s*(w-(part?cut:lowerCut)),part?upperBase:lowerTop,a};
                for(float end:{0.f,b-a})face(p+Z*end,q+Z*end,hinge+Z*end,p+Z*end,outer,part?paint:bottom,end?Z:-Z);
            }
        }
    }
    box({0,low+.031f,(a+b)*.5f},{2*(w-lowerCut),.062f,b-a},Titanium,bottom);
    box({0,peak-.033f,(a+b)*.5f},{2*(w-cut),.066f,b-a},outer,paint);
    if(upperBase>roofLine)for(float s:signs)box({s*(w-.048f),(upperBase+roofLine)*.5f,(a+b)*.5f},
        {.096f,upperBase-roofLine+.003f,b-a},outer,paint);
    if(lowerTop<floorLine)for(float s:signs)box({s*(w-.043f),(lowerTop+floorLine)*.5f,(a+b)*.5f},
        {.086f,floorLine-lowerTop+.004f,b-a},outer,bottom);
    // Individual window bays. Leave a true, clear passage at the door.
    for(float s:signs){
        auto segment=[&](float start,float end){
            if(end<start+.001f)return;
            float z=(start+end)*.5f;
            float thickness=w-clear;
            float x=(w-.5f*thickness)*s;
            auto panel=[&](float base,float top,vec3 color,int mat){
                if(top>base)box({x,.5f*(base+top),z},{thickness,top-base,end-start},mat,color);
            };
            barrier({x,(y+e)*.5f,z},{thickness,e-y+.254f,end-start});
            if(k==1&&end-start>.894f){
                float middle=y+1.381f,r=.332f;
                panel(lower,y+.726f,trim,Enamel);
                panel(y+.726f,middle-.493f,paint,Gel);
                panel(middle+.493f,upper,paint,Gel);
                int n=max(1,int(round((end-start)/1.558f)));
                for(int j=0;j<n;j++)port({s*w,middle,mix(start,end,(j+.5f)/n)},r,(end-start)/n,.986f,paint);
                box({s*(w+.002f),y+.762f,z},{.014f,.056f,end-start},Enamel,metal);
                return;
            }
            bool glass=k==4||k==5;
            if(glass){
                float sill=y+(k==4?.816f:.837f),head=upper-.062f;
                panel(lower,sill,k==4?trim:pine,k==4?Enamel:Sapele);
                panel(head,upper,paint,outer);
                window({s*(w-.026f),start},{s*(w-.026f),end},sill,head,k==4?1.41f:1.77f,.052f,graf,false,s>0,k==4?vec3(.487f,.395f,.288f):glassBlue);
                for(float z:{start,end})box({x,(head+sill)*.5f,z},{thickness+.01f,head-sill+.037f,.095f},outer,k==4?paint:ink);
                if(k==4){
                    box({w*s,y+.066f,z},{.031f,.231f,end-start},outer,paint);
                    box({w*s,y+.208f,z},{.027f,.109f,end-start},Walnut,latte);
                }
                return;
            }
            panel(lower,upper,paint,outer);
            vec3 wallColor=k==3?flax:k==0?metal:lining;
            box({s*(clear-.004f),.5f*(y+e),z},{.01f,e-y,end-start},k==0?Satin:Plaster,wallColor);
        };
        float start=s>0?door-c.gap*.5f:b,stop=s>0?door+c.gap*.5f:b;
        segment(a,start);segment(stop,b);
        int breaks=max(1,int(ceil((b-a)/1.504f)));
        for(int j=0;j<=breaks;j++){
            float z=mix(a,b,float(j)/breaks);
            if(s>0&&abs(z-door)<c.gap*.5f+.123f)continue;
            if(k==4||k==5)continue;
            float d=k==1?.717f:upper-lower;
            box({s*(w+.001f),lower+d*.5f,z},{.009f,d,.013f},Rubber,graf);
        }
    }
    // Return plates at the pressure bulkhead and cockpit transition.
    box({0,(e+peak)*.5f,b-.014f},{2*(w-cut),peak-e,.032f},Titanium,metal);
    box({0,(e+peak)*.5f,a+.014f},{2*(w-cut),peak-e,.032f},outer,paint);
}
void Civil::doors(){
    float width=c.gap,base=y,top=e-.079f;
    float edge=k==7?1.267f:k==2?1.411f:w;
    float start=edge-.026f;
    int count=int(ceil(y/.187f));
    float run=k==7?2.971f:edge+.244f*count+.205f;
    if(k==7){
        stairX(run,1.567f,door,width-.036f,0,y,count,Teak,pine);
    }else{
        stairX(run,edge+.123f,door,width-.029f,0,y,count,Perforated,k==5?pine:metal);
    }
    float outX=k==7?1.57f:edge+.13f;
    floor(clear-.006f,outX,door-.5f*width,door+.5f*width,y,.068f,k==7?Teak:Rubber,k==7?pine:storm);
    if(k==2)top=e-.041f;
    for(float s:signs){
        float z=door+s*width*.5f;
        float x0=clear-.043f;
        box({.5f*(edge+x0),(base+top)*.5f,z},{edge-x0+.074f,top-base,.078f},Satin,metal,true);
        box({start+.068f,(base+top)*.5f,z},{.052f,top-base+.027f,.037f},Rubber,graf);
        box({x0,(base+top)*.5f,z},{.036f,top-base,.049f},Titanium,steel);
        for(int j=0;j<4;j++){
            float hh=mix(base+.153f,top-.156f,j/3.f);
            box({start+.094f,hh,z},{.027f,.086f,.067f},Titanium,graf);
            line({start+.104f,hh,z},{start+.115f,hh,z},.014f,Chrome,steel,6,true);
        }
    }
    box({edge-.088f,top+.029f,door},{.26f,.076f,width+.039f},Satin,metal,true);
    box({edge+.053f,top+.042f,door},{.029f,.025f,.721f*width},k==3?Cool:Warm,light);
    box({edge+.121f,y-.017f,door},{.029f,.041f,width*.727f},Marker,light);
    // Controls recessed in the forward jamb, with a lit latch and pull grip.
    float button=door-.5f*width-.127f;
    float bh=y+min(1.048f,c.head-.331f);
    soft({edge+.018f,bh,button},{.066f,.231f,.11f},.026f,Titanium,graf);
    plate({edge+.054f,bh+.047f,button},-Z*.076f,up*.078f,Dial,ice,X);
    for(int i=0;i<3;i++)box({edge+.055f,bh-.027f-.021f*i,button},{.019f,.012f,.046f},i==0?Marker:Satin,i==0?jade*1.57f:steel);
    if(k!=2)handle({edge+.072f,bh-.257f,button},up,X,.292f);
}
} // namespace isle::yard
