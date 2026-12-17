#include "simulation.hpp"
#include "habitat.hpp"

namespace isle {
namespace yard {
void buildHoist(Vessel& house,int serial){
    auto& h=passenger[serial];
    const vec3 center=lift(h.at);
    float x=h.x,z=h.z,w=h.gap;
    float lower=h.level(0),upper=h.level(h.stops-1)+2.63f,mid=(lower+upper)*.5f;
    Fitter a(house);
    bool tall=h.site==arcId;
    // Landing screens run the full shaft height; stop only at real doors.
    a.box(center+vec3(0,mid,-z-.044f),{x*2+.286f,upper-lower,.119f},finish(3,1),white,true);
    for(float s:signs){
        a.box(center+vec3(s*(x+.061f),mid,0),{.122f,upper-lower,z*2+.329f},finish(1,0),white,true);
        a.box(center+vec3(s*(x*.5f+w*.5f+.036f),mid,z+.054f),{x-w+.071f,upper-lower,.139f},finish(8,3),white,true);
        a.box(center+vec3(s*(x+.016f),mid,-.22f),{.063f,upper-lower,.135f},Titanium,steel);
        a.box(center+vec3(s*(x-.052f),mid,-z+.151f),{.031f,upper-lower,.043f},Carbon,graf);
        a.box(center+vec3(s*(w+.018f),mid,z+.136f),{.064f,upper-lower,.052f},finish(2,0),white);
        for(int i=-1;i<=1;i++)
            a.line(center+vec3(.081f*i,lower,-z+.028f*s),center+vec3(.081f*i,upper,-z+.028f*s),.012f,Carbon,graf,6);
    }
    for(int k=0;k<h.stops;k++){
        float y=h.level(k);
        float head=k+1==h.stops?upper:h.level(k+1);
        auto door=center+vec3(0,y,z+.106f);
        a.box(door+up*((2.323f+head-y)*.5f),{2*w,head-y-2.323f,.096f},finish(8,3),white);
        // Tiny landing fittings travel with the storey, leaving just
        // shaft panels and real openings in the permanent shell.
        if(tall)a.out=&house.storeys[harukas::index(harukas::banks[h.bank].floor(k))].interior;
        a.box(door+up*2.344f,{2*w+.023f,.072f,.061f},finish(2,0),white);
        a.box(door-up*.02f,{2*w,.04f,.231f},Titanium,steel);
        a.box(door+up*2.283f,{w*1.867f,.016f,.065f},Warm,amber);
        vec3 call=door+vec3(w+.129f,1.17f,.067f);
        a.box(call,{.131f,.312f,.031f},Rubber,ink);
        for(float s:signs){
            vec3 p=call+up*(s*.066f);
            a.line(p,p+Z*.029f,.037f,Titanium,steel,10,true);
            a.ring(p+Z*.033f,Z,.029f,.0043f,Warm,amber,10,4);
        }
        a.plate(door+vec3(-w-.167f,1.68f,.072f),X*.212f,up*.186f,h.display(k),white,Z);
        if(tall)a.interior(false);
    }
    house.cabins.push_back({serial,{},{}});
    auto& c=house.cabins.back();
    a.out=&c.car;
    a.box(center-up*.091f,{x*2,.182f,z*2+.039f},finish(6,5),white);
    a.box(center+up*2.421f,{x*2,.12f,z*2},finish(2,2),white);
    for(int i=-1;i<2;i++)a.fixture(center+vec3(.438f*i,2.346f,0),.296f,z*1.658f);
    a.box(center+vec3(0,1.161f,-z+.039f),{2*x,2.32f,.078f},finish(5,6),latte);
    for(float s:signs){
        a.box(center+vec3(s*(x-.034f),1.17f,0),{.068f,2.37f,z*2},finish(0,0),latte);
        for(float y:{.137f,.895f,2.163f})
            a.line(center+vec3(s*(x-.131f),y,-z+.096f),center+vec3(s*(x-.131f),y,z-.09f),
                .026f,Chrome,chrome,10,true);
        for(float j:signs)a.line(center+vec3(s*(x-.128f),.894f,j*z*.83f),
            center+vec3(s*(x-.044f),.894f,j*z*.83f),.017f,Titanium,steel,7);
        a.box(center+vec3(s*(x-.08f),1.194f,-z+.091f),{.032f,2.31f,.019f},Warm,amber);
        a.box(center+vec3(s*.588f,.012f,0),{.011f,.018f,z*1.876f},finish(2,0),white);
    }
    int columns=harukas::buttonColumns(h.stops);
    float height=tall?.21f*((h.stops+columns-1)/columns)+.089f:h.stops==2?.437f:1.36f;
    a.box(center+vec3(0,1.30f,-z+.086f),{tall?1.74f:h.stops==2?.794f:1.14f,height,.049f},finish(3,0),white);
    for(int i=0;i<h.stops;i++){
        vec3 p=center+h.button(i);
        a.box(p-Z*.013f,{tall?.179f:.218f,tall?.166f:.201f,.019f},finish(2,0),white);
        a.plate(p,X*(tall?.156f:.202f),up*(tall?.151f:.181f),h.display(i),white,Z);
    }
    for(int i=0;i<2;i++){
        auto d=center+vec3((i?1.f:-1.f)*w*.5f,1.153f,z+.027f);
        a.out=&c.leaves[i];
        a.box(d,{w-.006f,2.306f,.065f},finish(3,2),white);
        for(float j:signs){
            a.box(d+vec3((i?1.f:-1.f)*.071f,0,j*.034f),{.013f,2.306f,.009f},finish(2,0),white);
            a.box(d+vec3(0,.511f,j*.035f),{w-.109f,.006f,.011f},Carbon,ink);
        }
    }
}
}
bool Simulation::callLift(vec2 point){
    if(driving()||flight.pilot||!contact)return false;
    for(int k=0;k<liftCount;k++){
        auto& h=passenger[k];
        vec2 d=plane(player())-location(h);
        if(abs(d.x)>1.48f||abs(d.y)>3.635f)continue;
        auto& liftCar=save.navigation.lifts[k];
        auto& site=world().fleet[h.site];
        if(site.cabins.empty())continue;
        float y=player().y-site.base;
        bool inside=h.inCar(d)&&abs(liftCar.y-y)<.27f;
        if(!inside)continue;
        if(liftCar.phase)return false;
        int selected=-1;
        float best=.126f;
        for(int i=0;i<h.stops;i++){
            vec3 p=lift(location(h),site.base+liftCar.y)+h.button(i);
            vec3 display=frame.view.screen(p);
            if(display.z<=0)continue;
            float distance=length((point-vec2(display))*vec2(aspect,1));
            if(distance<best){selected=i;best=distance;}
        }
        if(selected<0)return false;
        if(selected!=liftCar.source){
            liftCar.target=selected;liftCar.phase=1;
            liftCar.clock=0;liftCar.dwell=0;
            event(DoorLatch);
        }
        return true;
    }
    return false;
}
void Simulation::residenceStep(float dt){
    for(int i=0;i<liftCount;i++){
        auto& h=passenger[i];
        auto& site=world().fleet[h.site];
        if(site.cabins.empty())continue;
        auto& car=save.navigation.lifts[i];
        vec2 d=plane(player())-location(h);
        float y=player().y-site.base;
        bool carried=h.inCar(d)&&abs(car.y-y)<1.63f&&!driving();
        bool crossing=abs(d.x)<h.gap+.322f&&abs(d.y-h.z)<.429f&&abs(car.y-y)<1.77f;
        int landing=h.nearest(y);
        bool waiting=!driving()&&d.y>=h.z+.328f&&d.y<h.z+1.508f&&
            abs(d.x)<.747f&&abs(y-h.level(landing))<.135f;
        if(car.phase==0){
            if(!carried)car.armed=1;
            bool summon=waiting&&car.source!=landing;
            bool autoStart=h.site==estateId&&carried&&contact&&car.armed&&!crossing;
            car.dwell=summon||autoStart?car.dwell+dt:0.f;
            if(car.dwell>(summon?.417f:1.18f)){
                car.target=summon?landing:1-car.source;
                car.dwell=0;car.clock=0;car.phase=1;
                event(DoorLatch);
            }
        }else if(car.phase==1){
            if(crossing){car.phase=3;car.clock=0;continue;}
            car.gap=max(0.f,car.gap-dt/.86f);
            if(car.gap<=0)car.phase=2;
        }else if(car.phase==2){
            float start=h.level(car.source),end=h.level(car.target),meters=abs(start-end);
            float vmax=h.bank>=0?harukas::banks[h.bank].mpm/60.f:h.stops==2?1.55f:3.26f;
            float acceleration=h.bank>=0?min(2.44f,.823f*sqrt(meters)):.89f;
            float cycle=max(meters/vmax,acceleration)+acceleration;
            float before=car.y;
            car.clock=min(car.clock+dt,cycle);
            float t=car.clock,k=cycle-t;
            float speed=(end-start)/(cycle-acceleration);
            car.y=t<acceleration?start+.5f*speed*t*t/acceleration:
                k<acceleration?end-.5f*speed*k*k/acceleration:start+speed*(t-.5f*acceleration);
            if(car.clock>=cycle){
                car.source=car.target;car.phase=3;car.y=end;car.clock=0;car.armed=carried?0:1;
                if(carried||waiting)event(Chime);
            }
            if(carried){
                save.position.y+=car.y-before;camBase+=car.y-before;
            }
        }else{
            car.gap=min(1.f,car.gap+dt/.871f);
            if(car.gap>=1)car.phase=0;
        }
    }
}
} // namespace isle
