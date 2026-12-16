#include "research.hpp"
namespace isle::lab {
using namespace yard;
void Builder::label(vec3 c,vec3 u,vec3 v,int id,vec3 n,vec3 color){
    // id < 0 indexes the room schedule through the instance attribute.
    plate(c,u,v,Graphic+(id+1)*100,color,n);
}
void Builder::duct(vec3 a,vec3 b,float r,int mat,vec3 color,int n,bool bands){
    line(a,b,r,mat,color,n);
    if(bands){
        vec3 d=safe(b-a)*min(.033f,.24f*length(b-a));
        for(float s:signs){
            vec3 p=s<0?a:b;
            line(p-s*d*2.f,p-s*d,r*1.23f,Chrome,steel,n,true);
        }
    }
}
void Builder::elbow(vec3 c,vec3 u,vec3 v,float r,vec3 color,int mat){
    vec3 a=c+u;
    for(int j=1;j<=6;j++){
        float t=j*pi/12;
        vec3 b=c+u*cos(t)+v*sin(t);
        line(a,b,r,mat,color,9);
        a=b;
    }
}
void Builder::stripe(vec3 a,vec3 b,float w,float h,vec3 tone){
    strip(a,b,h,w,Paint,tone);
}
void Builder::rail(vec3 a,vec3 b,float h){
    int n=max(1,int(ceil(length(a-b)/2.1f)));
    for(int j=0;j<=n;j++){
        vec3 base=mix(a,b,float(j)/n);
        line(base,base+up*h,.032f,Titanium,aluminium,7);
        box(base+up*.033f,{.12f,.066f,.12f},Carbon,storm);
    }
    for(float z:{.42f,.72f,1.f})line(a+up*(h*z),b+up*(h*z),z==1.f?.043f:.025f,Chrome,steel,8);
    strip(a+up*.069f,b+up*.069f,.132f,.041f,Satin,graphite);
}
void Builder::girder(vec3 a,vec3 b,float h,float d,vec3 tone){
    strip(a,b,h*.92f,d*.144f,Paint,tone);
    vec3 cut=abs(dot(safe(b-a),up))>.93f?X:up;
    for(float s:signs)strip(a+cut*(h*.458f*s),b+cut*(h*.458f*s),h*.091f,d,Titanium,tone);
}
void Builder::run(int style){
    bool railLine=style==Rail,rocky=style==Mine||style==Service;
    float w=railLine?6.f:4.f;
    floor(-w,w,-4,4,0,.29f,railLine?Concrete:style==Berths?RubberFloor:Epoxy,
        rocky?vec3(.727f,.713f,.674f):railLine?cement:alabaster);
    bool vault=rocky||railLine;
    float wall=vault?3.09f:3.02f,ceiling=railLine?7.94f:6.72f;
    if(vault){
        auto at=[&](int i,float z,float off){
            float a=i*pi/20;
            return vec3((w+.28f-off)*cos(a),wall+(ceiling-wall-off)*sin(a),z);
        };
        for(int i=0;i<20;i++){
            vec3 a=at(i,-4,0),b=at(i+1,-4,0);
            int mat=style==Mine&&(i>=6&&i<14)?Bedrock:Concrete;
            face(a,b,b+Z*8.f,a+Z*8.f,mat,mat==Bedrock?vec3(.61f,.591f,.558f):cement,
                 safe(cross(b-a,-Z)));
            for(float k:{-3.868f,.066f}){
                vec3 p=at(i,k,.246f),q=at(i+1,k,.246f);
                strip(p,q,.171f,.226f,style==Mine?int(Titanium):int(Concrete),style==Mine?storm:industrial,Z);
                if(k<0)strip(at(i,k,.135f),at(i+1,k,.135f),.254f,.29f,Paint,graphite,Z);
            }
        }
    }else{
        box({0,4.191f,0},{8.35f,.161f,8},Insulation,pale);
        box({0,3.128f,0},{7.992f,.207f,7.984f},Cove,style==Berths?cream:alabaster);
        for(float s:signs){
            strip({s*3.174f,3.004f,-4},{s*3.174f,3.004f,4},.067f,.111f,
                style==Berths?Warm:Cool,style==Berths?amber:ice);
            for(int j=0;j<4;j++){
                box({s*3.827f,2.881f,j*2.f-3.f},{.377f,.509f,1.984f},
                    ServicePanel,style==Berths?cream:pale);
                box({s*3.784f,.246f,j*2.f-3.f},{.441f,.493f,1.992f},Satin,aluminium);
            }
        }
        box({0,3.03f,0},{.874f,.042f,1.077f},Slats,graphite);
    }
    for(float s:signs){
        box({(w-.513f)*s,.014f,0},{.176f,.037f,8},Grate,graphite);
        stripe({s*(w-.852f),.006f,-4},{s*(w-.852f),.006f,4},.09f,.01f,rocky||railLine?yellow:steel);
        if(vault){
            // Structural rib, cable tray, threaded drop rods and luminaire.
            // The ring continues past the spring line down to a splayed
            // foot. Keep the lower part entirely off the door centreline.
            vec3 rib[]={{s*(w-.611f),0,-3.868f},{s*(w-.274f),.75f,-3.868f},
                        {s*(w-.102f),1.481f,-3.868f},{s*(w-.072f),2.218f,-3.868f},
                        {s*(w-.118f),2.831f,-3.868f},{s*(w-.041f),3.128f,-3.868f}};
            for(int k=0;k<5;k++){
                vec3 a=rib[k],b=rib[k+1];
                strip(a,b,.174f,.134f,Carbon,graphite,Z);
                for(float d:signs)strip(a+Z*(d*.111f),b+Z*(d*.111f),.047f,.247f,Titanium,steel,Z);
                vec3 mid=mix(a,b,.58f);
                barrier(mid,{abs(a.x-b.x)+.196f,abs(a.y-b.y)+.047f,.271f});
                interior(true);
                box(a,{.197f,.041f,.228f},Satin,steel);
                line(a-X*(.093f*s),a-X*(.137f*s),.043f,Chrome,aluminium,6,true);
                interior(false);
            }
            box(rib[0]+up*.048f,{.593f,.093f,.418f},Satin,steel,true);
            vec3 a(s*(w-.41f),4.023f,0);
            box(a,{.641f,.097f,8},Grate,storm);
            for(int j=0;j<5;j++){
                vec3 p=a+vec3(s*(.24f-j*.116f),.109f,0);
                line(p-Z*4.f,p+Z*4.f,.049f,j==2?Paint:Cable,j==2?lastRed:graphite,7);
                if(j<3&&style==Mine){
                    vec3 start=p-X*(.21f*s)-Z*4.f;
                    vec3 from=start;
                    for(int k=1;k<=8;k++){
                        float t=k*.125f;
                        vec3 to=start+Z*(8.f*t)-up*((.39f+j*.129f)*sin(pi*t));
                        line(from,to,.053f+j*.006f,Cable,j==1?steel*.57f:graphite,7);
                        if(k==4)line(to-Z*.071f,to+Z*.071f,.081f,Chrome,steel,8);
                        from=to;
                    }
                }
            }
            for(float d:signs){
                vec3 q(s*(w-.88f),3.96f,d*2.076f);
                box(q,{.326f,.156f,2.505f},Satin,graphite);
                for(float k:signs)box(q+vec3(.078f*k,-.089f,0),{.087f,.039f,2.375f},Cool,
                    style==Mine?vec3(.813f,1.101f,1.33f):lamp);
                line(q+Z*.989f,q+Z*.989f+up*.93f,.022f,Titanium,steel);
                line(q-Z*.989f,q-Z*.989f+up*.93f,.022f,Titanium,steel);
            }
        }else{
            for(float d:signs){
                vec3 c(s*1.774f,3.006f,d*1.995f);
                box(c,{.719f,.07f,1.578f},Titanium,steel);
                box(c-up*.044f,{.643f,.032f,1.507f},style==Berths?Warm:Cool,
                    style==Berths?vec3(1.24f,1.112f,.892f):lamp);
            }
        }
        if(railLine){
            // Recessed track and fasteners. The heads of both rails sit
            // 24 mm above the walking surface, inside the yellow lines.
            float x=s*.7175f;
            box({x,.008f,0},{.251f,.016f,8},Rubber,ink);
            box({x,.019f,0},{.074f,.011f,8},Chrome,chrome);
            stripe({s*1.635f,.007f,-4},{s*1.635f,.007f,4},.093f,.009f,yellow);
            interior(true);
            for(int i=0;i<10;i++){
                vec3 p(x+s*.109f,.021f,i*.8f-3.694f);
                box(p,{.083f,.042f,.121f},Titanium,steel);
                line(p+up*.02f,p+up*.043f,.024f,Satin,graphite,6,true);
            }
            interior(false);
        }
    }
}
void Builder::lining(int style){
    liningDetail(style,false);
    // Local +Z runs away from the corridor. Door bays and glazed fronts
    // replace full panels, so no wall spans a traversable opening.
    bool rock=style==Mine||style==Service||style==Rail;
    box({0,1.633f,.195f},{8.f,3.266f,.391f},rock?Concrete:ServicePanel,
        rock?industrial:style==Berths?cream:pale,true);
    if(rock){
        box({0,.104f,-.219f},{8,.213f,.462f},Concrete,industrial,true);
        face({-4,.206f,-.451f},{4,.206f,-.451f},{4,.86f,-.109f},{-4,.86f,-.109f},Concrete,cement,-Z);
        box({0,.868f,-.079f},{8,.086f,.194f},Satin,steel);
        face({-4,.42f,-.012f},{4,.42f,-.012f},{4,3.08f,-.012f},{-4,3.08f,-.012f},Bedrock,cement,-Z);
        for(int i=0;i<3;i++){
            vec3 c(0,1.108f+.482f*i,-.224f);
            duct(c-X*4.f,c+X*4.f,.141f,Titanium,steel*.747f,12);
            line(c-X*3.75f,c-X*3.61f,.145f,Paint,i==1?lastRed:yellow,12);
        }
        for(int i=-1;i<=1;i++){
            vec3 p(i*2.975f,1.689f,-.406f);
            box(p,{.105f,1.988f,.079f},Satin,graphite);
            for(float t:signs)box(p+Z*.175f+up*(.912f*t),{.16f,.105f,.422f},Satin,graphite);
        }
        barrier({0,1.35f,-.313f},{8,2.337f,.357f});
    }else{
        for(int i=-1;i<=1;i++)
            box({i*2.f,1.52f,-.011f},{.017f,3.f,.026f},Rubber,graphite);
        if(style==Berths){
            // Rounded panel reveals, asymmetric wall station and bulletin.
            for(float side:signs){
                vec3 edge(side*3.577f,1.586f,-.133f);
                box(edge,{.256f,3.071f,.237f},Titanium,industrial);
                for(float k:signs)
                    strip(edge-X*(side*.146f)+up*(1.066f*k),edge-X*(side*.55f)+up*(1.431f*k),
                          .202f,.216f,ServicePanel,industrial,Z);
                box(edge-X*(.281f*side)+up*.349f,{.084f,.547f,.141f},Warm,cream*1.23f);
            }
            box({0,.356f,-.563f},{3.916f,.119f,.65f},Satin,aluminium,true);
            for(int i=-2;i<=2;i++){
                soft({i*.781f,.454f,-.584f},{.737f,.129f,.594f},.064f,Leather,storm);
                soft({i*.781f,.779f,-.285f},{.725f,.681f,.144f},.065f,Leather,storm);
            }
            box({0,.214f,-.821f},{3.712f,.057f,.034f},Warm,amber);
            label({0,1.781f,-.025f},-X*1.543f,up*.763f,72,-Z);
            for(float s:signs)box({s*1.53f,.171f,-.521f},{.094f,.349f,.43f},Titanium,steel);
        }
    }
}
void Builder::crossing(float width){
    floor(-width*.5f,width*.5f,-4,4,0,.288f,Epoxy,industrial);
    box({0,8.052f,0},{width+.6f,.418f,8.51f},Concrete,cement);
    for(float s:signs)for(float d:signs){
        vec3 root(s*(width*.5f-.147f),0,d*3.847f);
        box(root+up*3.875f,{.563f,7.75f,.563f},Concrete,industrial,true);
        box(root+up*.683f,{.622f,1.366f,.622f},Safety,yellow);
        vec3 c(root.x*.72f,4.392f,root.z*.72f);
        line(c,c+up*3.61f,.032f,Chrome,steel);
        box(c,{.655f,.207f,.647f},Titanium,storm);
        box(c-up*.12f,{.601f,.039f,.598f},Cool,lamp);
        if(width>10){
            box({s*.7175f,.014f,0},{.251f,.024f,8},Rubber,seal);
            box({s*.7175f,.027f,0},{.075f,.012f,8},Chrome,chrome);
        }
    }
    for(float s:signs){
        box({s*width*.5f,6.514f,0},{.484f,2.832f,8.401f},Concrete,industrial);
        box({0,6.514f,s*3.96f},{width,2.832f,.415f},Concrete,cement);
        for(float d:signs){
            vec3 c(s*(width*.5f-.551f),4.312f,d*3.579f);
            box(c,{.874f,1.673f,.817f},Titanium,graphite);
        }
        girder({-width*.5f,5.074f,s*3.98f},{width*.5f,5.074f,s*3.98f},.447f,.33f,yellow);
        for(int j=0;j<9;j++)
            box({s*2.871f,.009f,(j-4)*.659f},{.113f,.016f,.356f},Paint,yellow);
    }
}
void Builder::bulkhead(int style,bool portal){
    // Sliding halves are parked in their wall pockets. A full 4.5 m
    // central aisle remains after the protective end caps.
    if(portal)liningDetail(style,true);
    bool railLine=style==Rail;
    float w=railLine?6.f:4.f;
    float edge=railLine?2.991f:2.241f;
    if(!portal){
        box({0,3.953f,0},{w*2,7.974f,.429f},Concrete,industrial,true);
        for(float s:signs){
            box({s*1.11f,1.771f,0},{2.182f,3.54f,.529f},Titanium,graphite);
            for(float d:signs){
                inset({s*1.094f,1.728f,d*.268f},Z*d,1.969f,3.124f,
                      finish(12,s*d<0?8:0),.059f,graphite);
            }
            box({s*2.257f,1.786f,0},{.276f,3.573f,.61f},Safety,yellow);
        }
        return;
    }
    for(float s:signs){
        float h=3.31f;
        vec3 post(s*(edge+.151f),h*.5f,0);
        box(post,{.302f,h,.68f},Satin,yellow,true);
        box({s*(w+edge+.3f)*.5f,h*.5f,0},{w-edge-.3f,h,.439f},Paint,yellow,true);
        for(float d:signs){
            vec3 a=post+Z*(.352f*d);
            box(a,{.311f,h-.05f,.036f},Safety,yellow);
            box({s*(w+edge)*.5f,.37f,d*.229f},{w-edge-.73f,.33f,.062f},Safety,yellow);
            for(int j=0;j<4;j++){
                vec3 p((edge+.431f+.303f*j)*s,2.887f,.236f*d);
                box(p,{.183f,.433f,.044f},Vent,ink);
            }
            line(a+X*(s*.668f)-up*.31f,a+X*(s*.668f)+up*.33f,.037f,Chrome,chrome,8,true);
            line(a+up*1.714f,a+up*1.917f,.104f,AmberSignal,lastRed,11,true);
        }
        line(post+up*1.701f,post+up*2.786f,.09f,Chrome,steel,11);
    }
    box({0,3.244f,0},{edge*2,.201f,.627f},Titanium,storm,true);
    box({0,3.118f,0},{1.92f,.043f,.156f},Cool,lamp);
    for(float d:signs){
        for(float s:signs){
            vec3 q(s*(edge+.292f),2.437f,d*.361f);
            box(q,{.323f,.438f,.112f},Carbon,steel);
            line(q-Z*(d*.113f),q+Z*(d*.128f),.112f,Warm,amber,12,true);
            for(float z:signs)box(q+X*(z*.139f),{.043f,.373f,.219f},Titanium,graphite);
        }
        box({0,3.251f,d*.341f},{1.491f,.316f,.084f},Satin,graphite);
        box({0,3.269f,d*.399f},{1.29f,.078f,.049f},Marker,vec3(.239f,1.38f,.787f));
    }
}
} // namespace isle::lab
namespace isle {
using namespace lab;
using namespace yard;
void Research::erect(){
    auto kit=[&](int style,int part){
        return make("link"+std::to_string(style)+"-"+std::to_string(part),style,[&](Builder& b){
            if(part==0)b.run(style);
            else if(part==1)b.lining(style);
            else b.bulkhead(style,part==2);
        });
    };
    for(int i=0;i<3;i++){
        float x=runs[i].x,w=runs[i].width*.5f;
        for(int j=0;j<6;++j){
            float start=j==0?(i==2?0.f:11.f):links[j-1]+4.f;
            float end=j==5?(i==2?750.f:i==0?739.f:735.6f):links[j]-4.f;
            int style=i==2?Rail:i==0?(j==2||j==5||j==4?Berths:CleanWing):j==2?CleanWing:Mine;
            for(float z=start;z<end-.01f;){
                float span=min(8.f,end-z);
                // Anchor the 8 m module pitch to the cross passage.
                if(z==0)span=3.f;
                vec3 p=datum+vec3(x,0,z+span*.5f);
                place(kit(style,0),p,0,vec3(1,1,span/8));
                for(float s:signs){
                    bool open=false;
                    for(auto& room:rooms)if(room.rail==i&&room.side==s&&
                        abs(room.z-z-span*.5f)<room.breadth()*.5f-.01f){open=true;break;}
                    if(!open)place(kit(style,1),p+X*(s*w),-s*pi*.5f,vec3(span/8,1,1));
                }
                z+=span;
            }
            if(!j)place(kit(style,3),datum+vec3(x,0,start+.223f));
            if(j==5&&i!=1)place(kit(style,3),datum+vec3(x,0,end-.223f));
            if(i!=0&&j<=4&&j>0)
                place(kit(style,2),datum+vec3(x,0,start+8.f));
            if(i==1&&j==5)place(kit(style,2),datum+vec3(x,0,start+5.693f));
        }
    }
    for(float z:links){
        float start=-175;
        for(int j=0;j<=3;j++){
            float end=j==3?175.f:runs[j].x-runs[j].width*.5f;
            int n=int(ceil((end-start)/8));
            float span=(end-start)/n;
            for(int k=0;k<n;k++){
                vec3 p=datum+vec3(start+(k+.5f)*span,0,z);
                place(kit(Service,0),p,-pi*.5f,vec3(1,1,span/8));
                for(float s:signs)place(kit(Service,1),p+Z*(4.f*s),s<0?pi:0.f,vec3(span/8,1,1));
            }
            if(j<3){
                float w=runs[j].width;
                int id=make(w<10?"joint8":"joint12",Service,[&](Builder& b){b.crossing(w);});
                place(id,datum+vec3(runs[j].x,0,z));start=end+w;
            }
        }
        for(float s:signs)place(kit(Service,3),datum+vec3(174.777f*s,0,z),pi*.5f);
    }
    size_t sequence=0;
    for(const auto& cell:rooms){
        Type t=cell.kind;
        int ambience=cell.bay()?8:t==Quarters||t==Commons?6:t==Clean||t==Care||t==Garden?7:5;
        int id=make("room"+std::to_string(t),ambience,[&](Builder& b){
            if(cell.bay())b.bay(t);else b.room(t);
        },Scene::Floor,cell.bay()?122.f:50.f);
        place(id,cell.station(),cell.yaw(),vec3(1),float(sequence+1));
        sequence++;
    }
    // Surface portal, real shaft and reversible double-entry lift car.
    auto cab=[&](const char *name,Scene scene,int source,auto fn){
        int id=make(name,source,fn,scene,81);
        place(id,lobby-up*travel);
    };
    cab("lobby",Scene::Surface,10,[](Builder& b){b.headhouse();});
    cab("shaft",Scene::Shaft,9,[](Builder& b){b.shaft();});
    cab("car",Scene::Car,9,[](Builder& b){b.cab();});
    cab("counterweight",Scene::Counterweight,9,[](Builder& b){b.balance();});
    cab("sheave",Scene::Wheel,9,[](Builder& b){b.traction();});
    for(auto motion:{Scene::CarRope,Scene::ReturnRope}){
        bool balance=motion==Scene::ReturnRope;
        cab(balance?"return":"hoist",motion,9,[=](Builder& b){
            for(int j=-2;j<=2;j++){
                vec3 q(balance?2.456f:.376f,0,j*.103f);
                b.line(q,q+up,.021f,Chrome,steel,8);
            }
        });
    }
    for(auto scene:{Scene::LeafTop,Scene::LeafLower,Scene::CarLeafTop,Scene::CarLeafLower}){
        bool outer=scene==Scene::LeafTop||scene==Scene::LeafLower;
        bool south=scene==Scene::LeafTop||scene==Scene::CarLeafTop;
        int id=make("gate"+std::to_string(int(scene)),9,[&](Builder& b){b.door(outer);},scene);
        for(float s:signs)place(id,lobby+vec3(s*.601f,scene==Scene::LeafTop?0:-travel,
                                    (south?1.f:-1.f)*(outer?2.371f:2.2f)),0,vec3(1),s);
    }
    int stock=make("carrier",Rail,[](Builder& b){b.cart(vec3(0),2.37f);});
    for(float z:{108.f,271.f,434.f,630.f})place(stock,datum+vec3(runs[2].x,0,z));
}
} // namespace isle
