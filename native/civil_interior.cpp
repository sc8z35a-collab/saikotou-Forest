#include "civil.hpp"

namespace isle::yard {
void Civil::pilot(vec3 p,float size,bool belts){
    install(p,pi,[&](Fitter& f){f.seats(vec3(0),size,seat,k==0||k==2?storm:metal,belts);});
    // Swivel pedestal stops and adjustable foot rests.
    for(float s:signs){
        vec3 q=p+vec3(.128f*s,.087f,-.532f)*size;
        strip(q+Z*.059f,q-Z*.072f+up*.095f,.029f,.129f,Rubber,ink);
        for(int i=0;i<3;i++)box(q+up*(.027f+.023f*i)-Z*(.038f*i-.049f),{.108f,.016f,.011f},Titanium,metal);
    }
}
void Civil::console(vec3 p,float breadth,float depth,float height,int screens){
    int top=k==5||k==7?Walnut:k==2?Carbon:k==0?Titanium:Leather;
    vec3 desk=k==5||k==7?walnut:k==2?graf:k==0?metal:seat;
    soft(p+up*(.39f*height),{breadth*.817f,.753f*height,depth*.737f},.095f,top,desk*.76f,true);
    soft(p+up*(height*.704f),{breadth*.947f,.274f*height,depth*.94f},.065f,Satin,k==3?ceramic:ink);
    soft(p+up*(height*.921f),{breadth,.153f*height,depth},.054f,top,desk);
    float width=breadth*.853f/screens,high=min(width*.676f,.452f*height);
    for(int i=0;i<screens;i++){
        vec3 m=p+vec3((i+.5f-screens*.5f)*width,height*.84f,.491f*depth);
        install(m,pi,[&](Fitter& f){
            f.monitor(vec3(0),width-.077f,high,.387f,i==screens/2?Flight:i%2?Screen:Dial,k==2?light:ice);
        });
        for(int j=0;j<5;j++){
            vec3 r=m+vec3((j-2)*.134f*width,-high*.577f,.097f);
            box(r,{.067f*width,.021f,.068f},Rubber,ink);
            box(r+up*.012f,{.044f*width,.006f,.029f},j==0||j==3?Marker:Titanium,j<2?steel:light);
        }
        if(screens==1||screens==3||i==1){
            vec3 o=m+vec3(-.31f*width,-high*.365f,.147f);
            line(o,o+Z*.133f,.021f,Titanium,storm,9,true);
            line(o+Z*.133f,o+Z*.194f+up*.133f,.025f,Carbon,ink,10,true);
            line(o+Z*.196f+up*.131f,o+Z*.2f+up*.144f,.019f,Marker,light,9,true);
        }
    }
    for(float s:signs){
        vec3 j=p+vec3(s*.451f*breadth,.762f*height,depth*.47f);
        for(int i=0;i<3;i++){
            vec3 a=j+up*(i*.054f);
            line(a,a+Z*.041f,.022f,Titanium,metal,9,true);
            line(a+Z*.042f,a+Z*.053f,.015f,Carbon,ink,8,true);
        }
    }
}
void Civil::locker(vec3 p,vec3 size,vec3 n,vec3 color,int count){
    vec3 across=abs(cross(n,up));
    float width=dot(across,size)/count;
    soft(p+up*(size.y*.5f),size,.044f,Satin,storm,true);
    int mat=k==0?Titanium:k==3?Gel:k==2?Carbon:Walnut;
    for(int j=0;j<count;j++){
        vec3 face=p+up*(.505f*size.y)+n*(dot(size,abs(n))*.5f)+across*(width*(j+.5f-count*.5f));
        box(face,up*(size.y-.042f)+across*(width-.022f)+abs(n)*.027f,mat,color);
        vec3 r=face+up*(.117f*size.y)+n*.019f-across*(width*.304f);
        if(width>.331f)handle(r,up,n,min(.163f,size.y*.28f));
        box(face+up*(size.y*.271f)+n*.015f,across*(width*.252f)+up*.058f+abs(n)*.011f,Slats,metal*.68f);
        if(k==0||k==3||k==2)box(face+up*(size.y*.31f)+n*.025f,across*.065f+up*.015f+abs(n)*.017f,Marker,light);
    }
}
void Civil::ribbed(float a,float b,float pitch){
    int frames=max(2,int(round((b-a)/pitch))+1);
    for(int i=0;i<frames;i++){
        float z=mix(a,b,float(i)/(frames-1));
        bool doorBay=abs(z-door)<c.gap*.5f+.112f;
        box({0,e-.021f,z},{2*clear,.061f,.089f},Satin,metal);
        for(float s:signs){
            if(s>0&&doorBay)continue;
            strip({s*(clear-.039f),y,z},{s*(clear-.039f),e-.163f,z},.071f,.077f,Titanium,metal);
            strip({s*(clear-.039f),e-.163f,z},{s*(clear-.25f),e-.04f,z},.067f,.08f,Satin,metal);
            for(float a:{.14f,.786f})box({s*(clear-.065f),mix(y,e,a),z},{.049f,.097f,.143f},Carbon,storm);
        }
    }
}
void Civil::desertInterior(){
    // Tandem crew pit, distributed utility galley, separate sleeper berths.
    console({0,y,.709f},1.382f,.493f,.727f,3);
    pilot({0,y,1.481f},.785f);
    pilot({0,y,2.801f},.875f);
    console({0,y,2.162f},.788f,.273f,.964f,1);
    for(float s:signs){
        box({s*.904f,y+.092f,2.363f},{.066f,.146f,2.178f},Perforated,storm);
        box({s*1.49f,y+.76f,3.109f},{.278f,1.46f,.539f},Satin,metal,true);
        auto screen=vec3(s*1.329f,y+1.172f,3.133f);
        plate(screen,Z*(s*.366f),up*.331f,Screen,ice,-X*s);
        for(int j=0;j<4;++j){
            vec3 p{s*(1.017f+.101f*j),e-.113f,3.744f};
            line(p,p+Z*4.735f,.033f,j==2?Copper:Titanium,j==2?bronze:graf,8);
        }
    }
    ribbed(front+.081f,back-.16f,1.671f);
    install({-1.391f,y,4.489f},-pi*.5f,[&](Fitter& f){f.counter(1.511f,.599f,.897f,metal,true,true);});
    // Folded work bench below the tool wall and its stowable stool.
    locker({-1.486f,y,5.926f},{.387f,.704f,1.161f},X,seat,3);
    box({-1.279f,y+.746f,5.919f},{.819f,.051f,1.11f},Titanium,metal,true);
    install({-1.599f,y+1.287f,5.918f},.5f*pi,[&](Fitter& f){f.monitor(vec3(0),.812f,.446f,.034f,Screen);});
    line({-.698f,y,5.883f},{-.698f,y+.497f,5.883f},.042f,Titanium,steel,12);
    line({-.698f,y+.461f,5.883f},{-.698f,y+.519f,5.883f},.221f,Leather,ink,16,true);
    barrier({-.698f,y+.242f,5.883f},{.401f,.51f,.416f});
    bath({1.138f,y,5.891f},1.084f,1.248f,c.head-.109f,true);
    spar(6.146f,6.561f,.589f,y,c.head,metal);
    box({1.118f,y+c.head*.5f,6.547f},{1.218f,c.head,.061f},Titanium,metal,true);
    for(float s:signs){
        float x=s*1.115f;
        berth({x,y,7.569f},1.022f,1.966f,metal,s<0?sage:latte);
        box({s*.573f,y+1.871f,7.578f},{.039f,.632f,1.997f},Linen,seat);
        sconce({s*.501f,y+1.401f,8.489f},-Z,false,.207f);
        locker({x,y+1.573f,7.562f},{.935f,.462f,1.969f},-X*s,metal,3);
    }
    box({0,y+.94f,back-.104f},{.889f,1.841f,.145f},Titanium,storm,true);
    plate({0,y+1.269f,back-.18f},-X*.506f,up*.284f,Screen,ice,-Z);
    for(float z:{3.883f,5.687f,7.861f})fixture({0,e-.074f,z},.46f,.736f,k==0&&z<6);
}
void Civil::touringInterior(){
    console({0,y,.689f},2.392f,.536f,.864f,3);
    for(float s:signs){
        pilot({s*.752f,y,1.691f},.912f,false);
        sconce({s*1.466f,y+1.449f,2.332f},-s*X,false);
    }
    install({-1.185f,y,3.209f},-pi*.5f,[&](Fitter& f){f.counter(1.434f,.505f,.853f,walnut,true,false);});
    bath({-.884f,y,4.673f},1.081f,1.135f,c.head-.133f,true);
    box({-.881f,y+1.038f,5.266f},{1.161f,2.065f,.058f},Gel,porcelain,true);
    window({-.332f,4.146f},{-.332f,4.526f},y,e-.062f,.65f,.034f,steel);
    // Pair of opposing fixed seats with a real 700 mm round table.
    settee({.929f,y,3.994f},0,.931f,seat,.618f);
    settee({.929f,y,5.273f},pi,.931f,seat,.609f);
    vec3 p(.926f,y,4.634f);
    line(p,p+up*.746f,.061f,Chrome,steel,12,true);
    line(p+up*.721f,p+up*.779f,.35f,Walnut,pine,32,true);
    ring(p+up*.747f,up,.349f,.013f,Copper,bronze,30);
    object(p+up*.779f,0,.697f);
    barrier(p+up*.393f,{.651f,.781f,.642f});
    shade({p.x,e,p.z},.511f,.137f);
    berth({0,y,6.519f},1.388f,2.273f,walnut,vec3(.365f,.438f,.532f),true);
    locker({-1.322f,y,6.196f},{.303f,1.127f,1.531f},X,pine,2);
    for(float s:signs){
        box({s*.768f,e-.121f,6.564f},{1.357f,.194f,1.507f},Linen,flax,true);
        sconce({s*.637f,y+1.351f,7.298f},-Z);
    }
    for(float z:{2.761f,4.348f,5.636f})fixture({-.052f,e-.034f,z},.637f,.193f);
    for(float s:signs)box({s*1.165f,e-.053f,4.097f},{.081f,.041f,3.529f},Walnut,pine);
}
void Civil::gtInterior(){
    // Two recessed bucket seats under the sports canopy. The rear console
    // folds a small washbasin and two storage drawers into the aft bulkhead.
    console({0,y,2.462f},2.025f,.353f,.674f,3);
    for(float s:signs){
        pilot({s*.621f,y,3.47f},.817f);
        vec3 wheel(s*.621f,y+.692f,2.877f);
        ring(wheel,safe(Z+up*.31f),.159f,.017f,Leather,ink,22);
        for(int i=0;i<3;++i){
            vec3 v=X*cos(i*tau/3.f+.59f)+safe(up-Z*.31f)*sin(i*tau/3.f+.59f);
            strip(wheel,wheel+v*.151f,.016f,.024f,Titanium,metal);
        }
        line(wheel-Z*.177f,wheel+Z*.035f,.043f,Carbon,graf,10,true);
        box({s*.608f,y+.462f,3.858f},{.397f,.083f,.039f},Carbon,metal);
        box({s*.906f,e-.047f,4.683f},{.031f,.021f,1.739f},Warm,light);
    }
    soft({0,y+.206f,2.823f},{.213f,.411f,.883f},.059f,Carbon,storm,true);
    plate({0,y+.418f,3.026f},X*.134f,-Z*.306f,Dial,light,up);
    for(int i=0;i<6;i++)box({0,y+.421f,2.782f-i*.069f},{.087f,.022f,.026f},i==1?Marker:Satin,i==1?light:steel);
    settee({-.951f,y,4.659f},-pi*.5f,1.156f,graf,.456f);
    install({-.589f,y,5.664f},pi,[&](Fitter& f){f.counter(1.064f,.416f,.647f,storm,false,false);});
    locker({.573f,y,5.631f},{1.034f,.724f,.469f},-Z,metal,2);
    monitor({.263f,y+1.018f,5.858f},.821f,.264f,.079f,Screen,light);
    fixture({0,e-.032f,4.797f},.544f,.057f);
}
void Civil::moduleInterior(){
    console({0,y,.744f},2.514f,.722f,1.031f,3);
    for(float s:signs)pilot({s*.753f,y,1.541f},.918f);
    install({-1.196f,y,2.966f},-pi*.5f,[&](Fitter& f){f.counter(1.522f,.509f,.914f,trim,true,true);});
    locker({1.263f,y,2.236f},{.461f,1.473f,.479f},-X,flax);
    locker({1.25f,y,3.74f},{.53f,1.864f,.314f},-X,trim);
    // Twin pressure collars, with a continuous one metre path between
    // the sleeping chamber and the front. The seals are separate rings.
    for(float z:{3.927f,4.219f}){
        for(float s:signs){
            box({s*(clear+.496f)*.5f,y+1.113f,z},{clear-.496f,2.226f,.108f},Satin,ceramic,true);
            box({s*.524f,y+1.115f,z},{.059f,2.211f,.133f},Rubber,graf);
            strip({s*.535f,y+1.799f,z},{s*.349f,y+2.114f,z},.079f,.111f,Titanium,steel);
            box({s*.567f,y+1.36f,z},{.019f,.487f,.139f},Cool,ice);
        }
        box({0,e-.087f,z},{2.f*clear,.174f,.122f},Satin,metal,true);
    }
    berth({-.844f,y,5.406f},1.17f,1.984f,storm,sage);
    bath({.964f,y,5.183f},1.048f,1.412f,c.head-.161f,true);
    locker({.983f,y,6.203f},{1.101f,1.672f,.461f},-Z,ceramic,2);
    for(float s:signs){
        box({s*1.136f,e-.068f,2.429f},{.077f,.027f,2.193f},Cool,ice);
        strip({s*(clear-.119f),y+.194f,1.278f},{s*(clear-.119f),e-.074f,1.278f},.057f,.083f,Titanium,trim);
    }
    sconce({-.151f,y+1.479f,6.486f},-Z);
    for(float z:{1.173f,2.93f,5.872f}){
        vec3 q(0,e-.041f,z);
        line(q,q-up*.027f,.229f,Titanium,graf,20,true);
        line(q-up*.028f,q-up*.043f,.19f,Cool,lamp,20,true);
    }
}
void Civil::loungeInterior(){
    console({0,y,.983f},1.569f,.537f,.719f,2);
    for(float s:signs)pilot({s*.599f,y,1.972f},.897f,false);
    settee({-.948f,y,3.829f},-pi*.5f,2.084f,seat,.632f);
    room.bunks.push_back(origin+vec3(-.883f,y+.508f,3.876f));
    settee({.962f,y,3.003f},pi*.5f,.665f,latte,.557f);
    vec3 q(-.404f,y,3.377f);
    line(q,q+up*.591f,.047f,Chrome,chrome,12,true);
    soft(q+up*.612f,{.472f,.062f,.867f},.031f,StoneTop,snow);
    object(q+up*.644f,1,.643f);
    barrier(q+up*.303f,{.423f,.612f,.753f});
    bath({-.713f,y,5.611f},.973f,1.297f,c.head-.031f,true);
    window({-.17f,5.074f},{-.17f,5.464f},y,e-.058f,.976f,.034f,walnut,true);
    install({.936f,y,5.491f},pi*.5f,[&](Fitter& f){f.counter(1.422f,.521f,.853f,latte,true,false);});
    monitor({.222f,y+1.271f,6.263f},.569f,.381f,.036f);
    // Latte leather, curved trim and pivoting reading lights.
    for(float s:signs){
        vec3 a(s*.854f,e-.064f,2.918f),b(s*.854f,e-.064f,5.669f);
        strip(a,b,.066f,.124f,Walnut,walnut);
        strip(a-up*.04f,b-up*.04f,.019f,.047f,Warm,amber);
        for(float z:{3.167f,4.66f})sconce({s*1.218f,y+.634f,z},-s*X,false,.146f);
    }
    box({0,e-.082f,4.263f},{1.252f,.052f,.602f},Leather,latte);
    box({0,e-.115f,4.263f},{1.114f,.022f,.467f},Warm,amber);
}
void Civil::nordicInterior(){
    console({0,y,.447f},1.83f,.49f,.849f,2);
    for(float s:signs)pilot({s*.492f,y,1.312f},.829f,false);
    chair({-.779f,y,2.344f},-.47f*pi,latte,false);
    install({-.785f,y,3.777f},-pi*.5f,[&](Fitter& f){f.counter(1.777f,.455f,.807f,pine,true,false);});
    bath({-.662f,y,4.909f},.723f,.681f,c.head-.036f,false);
    window({-.304f,4.624f},{-.304f,4.97f},y,e-.091f,.66f,.022f,graf);
    settee({.751f,y,4.041f},pi*.5f,1.958f,flax,.564f);
    room.bunks.push_back(origin+vec3(.723f,y+.542f,4.09f));
    box({-.407f,y+.761f,2.254f},{.452f,.036f,.364f},Walnut,pine,true);
    line({-.439f,y,2.328f},{-.439f,y+.747f,2.328f},.021f,Titanium,steel,9,true);
    object({-.412f,y+.779f,2.239f},1,.635f);
    locker({.374f,y+1.28f,5.157f},{1.347f,.461f,.263f},-Z,walnut,3);
    for(int j=0;j<15;j++){
        float z=1.841f+.226f*j;
        box({0,e-.027f,z},{2.04f,.054f,.046f},Walnut,pine);
    }
    for(float s:signs)box({s*.844f,e-.062f,3.537f},{.033f,.017f,3.317f},Warm,amber);
    sconce({.799f,y+.991f,5.218f},-Z);
}
void Civil::solarInterior(){
    console({0,y,1.299f},2.013f,.496f,.831f,3);
    for(float s:signs)pilot({s*.661f,y,2.364f},.924f,false);
    settee({1.051f,y,3.823f},pi*.5f,1.648f,trim,.681f);
    install({-1.089f,y,3.66f},-pi*.5f,[&](Fitter& f){f.counter(1.366f,.547f,.823f,latte,true,true);});
    vec3 leaf(.401f,y+.729f,3.501f);
    soft(leaf,{.49f,.061f,.723f},.026f,StoneTop,snow);
    object(leaf+up*.031f,3,.877f);
    line(leaf,leaf-up*.729f,.057f,Titanium,metal,12);
    barrier({leaf.x,y+.372f,leaf.z},{.475f,.763f,.701f});
    bath({-.838f,y,5.203f},1.04f,.973f,c.head-.067f,true);
    window({-.289f,4.72f},{-.289f,5.104f},y,e-.03f,1,.032f,bronze,true);
    berth({0,y,6.476f},1.297f,2.231f,trim,flax,true);
    locker({-1.286f,y,6.527f},{.219f,1.702f,1.181f},X,walnut,2);
    for(float s:signs){
        sconce({s*.61f,y+1.254f,7.201f},-Z);
        line({s*.987f,e-.063f,3.299f},{s*.987f,e-.063f,7.161f},.037f,Copper,bronze,8);
    }
    fixture({0,e-.032f,3.851f},.232f,1.315f);
    fixture({0,e-.032f,6.404f},.596f,.15f);
}
void Civil::marineInterior(){
    console({0,y,2.236f},1.918f,.472f,.784f,2);
    for(float s:signs)pilot({s*.527f,y,3.011f},.824f,false);
    install({-.838f,y,4.167f},-pi*.5f,[&](Fitter& f){f.counter(1.259f,.452f,.849f,walnut,true,false);});
    bath({-.644f,y,5.272f},.852f,.939f,c.head-.072f,false);
    locker({.886f,y,5.361f},{.429f,.799f,.976f},-X,walnut,2);
    object({.838f,y+.819f,5.361f},2,.83f);
    fixture({0,e-.038f,3.765f},.214f,1.462f);
    for(float s:signs){
        sconce({s*1.169f,y+1.529f,5.801f},-Z);
        box({s*.964f,e-.078f,7.066f},{.056f,.033f,1.944f},Warm,amber);
        line({s*1.324f,y+.419f,8.451f},{s*1.324f,y+.733f,8.451f},.024f,Chrome,steel);
    }
    settee({0,y,8.02f},pi,2.446f,flax,.712f);
    settee({-.928f,y,6.393f},0,.725f,latte,.562f);
    settee({.985f,y,6.349f},0,.66f,latte,.562f);
    room.bunks.push_back(origin+vec3(.081f,y+.516f,7.953f));
    vec3 table{-.574f,y+.573f,7.229f};
    line(table-up*.57f,table,.041f,Titanium,steel,12,true);
    soft(table,{.811f,.064f,.423f},.032f,Teak,pine);
    object(table+up*.032f,0,.716f);
    barrier({table.x,y+.294f,table.z},{.796f,.598f,.416f});
}
void Civil::fit(){
    interior(true);
    switch(k){
        case 0:desertInterior();break;
        case 1:touringInterior();break;
        case 2:gtInterior();break;
        case 3:moduleInterior();break;
        case 4:loungeInterior();break;
        case 5:nordicInterior();break;
        case 6:solarInterior();break;
        case 7:marineInterior();break;
    }
    interior(false);
}
} // namespace isle::yard
