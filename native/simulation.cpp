#include "simulation.hpp"
#include "research.hpp"
#include <fstream>
#include <iterator>

namespace isle {
namespace {
constexpr float hourLength=116.f; // A full day spans 46 minutes and 24 seconds.
float dist2(vec3 a,vec3 b){return dot(a-b,a-b);}
int pocket(Form type){
    switch(type){
        case Flask:return Water;
        case Nut:case Berries:case Fungus:return Fruit;
        case Kindling:return Wood;
        case Flint:return Rocks;
        case Ration:return Meal;
        case Shellfish:return Clams;
        default:return -1;
    }
}
}
void Simulation::init(const Island& map,const Storage& fs,bool useSave){
    island=&map;disk=fs;actor.create();fireProto=makeGoods(FireRing);shelterProto=makeShelter();
    restart();
    if(useSave&&restore()){
        intro=duration;settled=true;camBase=player().y;overlay=1;
        inCover=driving()||beneathRoof();
        vec2 p=plane(player());
        float water=world().surfaceWater(p);
        inWater=!driving()&&!save.navigation.dryDeck(player())&&!lab::enclosed(p,player().y)&&player().y<water-.52f&&water-world().ground(p,player().y,jumpStep,&save.lift,&save.navigation)>1.24f;
        contact=!inWater;
        swimming=inWater?1.f:0.f;
        climate(0);
    }
    makeFrame();
}
void Simulation::restart(bool initial){
    save=Expedition{};drive=Drive{};flight=Flight{};
    save.position=world().land.point(strand);
    gone.assign(world().itemCount,0);
    for(int k=0;k<ringo::Count;k++)patrols[k].start(*this,k);
    intro=initial?0:duration;clock=0;saveInterval=0;
    settled=!initial;contact=true;
    speed=walk=vertical=gait=swimming=airborne=rest=0;
    grabbing=drinking=0;velocity=vec3(0);
    inventory=inWater=inCover=false;
    bagOpen=0;camBase=player().y;camLength=2.31f;camFov=57;
    overlay=initial?0.f:1.f;
    clearTouches();
    for(auto& m:frame.trace)m=vec4(0);
    for(auto& m:frame.ripples)m=vec4(0);
    ringIndex=rippleIndex=0;previousStep=-1;
    climate(0);
}
void Simulation::clearTouches(){
    stick=look=Finger{};moveAxis=vec2(0);lastTap=-10;
}
void Simulation::hold(Finger& finger){
    if(finger.id<0||finger.consumed||finger.travel>=.025f||!ready()||inventory)return;
    if(flight.pilot){
        if(&finger!=&look)return;
        finger.consumed=true;
        flight.home=!flight.home;
        if(flight.home){flight.height=116;flight.air=true;}
        event(Chime);
    }else if(driving()){
        if(&finger!=&look)return;
        finger.consumed=true;
        drive.cockpit=!drive.cockpit;
        save.yaw=save.heading;save.pitch=drive.cockpit?-.189f:-.245f;
        drive.orbit=0;
    }else togglePack();
}
void Simulation::touch(int action,int id,float x,float y){
    vec2 p(x,y);
    if(action==3){clearTouches();return;}
    if(action==0){
        bool left=x<.44f&&!inventory&&ready();
        Finger& f=left?stick:look;
        if(f.id!=-1||id<0)return;
        f={id,p,p,clock,0,false};return;
    }
    Finger* f=stick.id==id?&stick:look.id==id?&look:nullptr;
    if(!f)return;
    vec2 metric(aspect,1.f);
    vec2 delta=(p-f->p)*metric,shift=(p-f->start)*metric;
    f->p=p;f->travel=max(f->travel,length(shift));
    if(ready()&&!inventory&&!f->consumed){
        if(f==&stick){
            float d=length(shift);
            moveAxis=safe2(shift)*sat((d-.016f)/.155f);
        }else if(f->travel>.008f){
            if(flight.pilot){
                flight.orbit=std::remainder(flight.orbit+delta.x*2.94f,tau);
                flight.tilt=clamp(flight.tilt-delta.y*2.37f,-1.21f,-.059f);
                return;
            }
            save.yaw=std::remainder(save.yaw+delta.x*2.96f,tau);
            save.pitch=clamp(save.pitch-delta.y*2.43f,-1.13f,.84f);
            if(driving()){
                if(drive.cockpit){
                    save.yaw=save.heading+clamp(angleDiff(save.heading,save.yaw),-1.39f,1.39f);
                    save.pitch=clamp(save.pitch,-.92f,.56f);
                }else save.pitch=clamp(save.pitch,-.91f,.02f);
                drive.orbit=1.8f;
            }
        }
    }
    if(action==5)hold(*f);
    if(action==1||action==5){
        bool tapOK=(action==1&&!f->consumed&&f->travel<.043f&&clock-f->since<.47f);
        if(f==&stick)moveAxis=vec2(0);
        *f=Finger{};
        if(tapOK)tap(p);
    }
}
void Simulation::tap(vec2 p){
    if(respawn>0||rest>0)return;
    if(intro<duration){
        if(intro>1.18f&&clock-lastTap<.38f){
            intro=duration;settled=true;clock=duration;overlay=.45f;clearTouches();store();
        }else lastTap=clock;
        return;
    }
    if(inventory){
        int best=-1;
        for(int k=0;k<SlotCount;k++){
            vec2 d=(p-slotCenter(k,aspect))*vec2(aspect,1);
            if(max(abs(d.x),abs(d.y))<.089f){best=k;break;}
        }
        if(best==-1)togglePack();
        else useSlot(best);
        return;
    }
    if(flight.pilot){helmTap(p);return;}
    if(driving()){
        if(abs(drive.speed)<.52f)leaveCar();
        else drive.brake=1.65f;
        return;
    }
    if(clock-lastTap<.32f&&length(p-lastPoint)<.114f){
        jump();lastTap=-4;return;
    }
    lastTap=clock;lastPoint=p;
    useWorld(p);
}
void Simulation::togglePack(){
    if(!ready()||driving()||flight.pilot)return;
    inventory=!inventory;
    event(Satchel);clearTouches();
}
int Simulation::nearestFire(float maxDistance,bool lit)const{
    float best=maxDistance*maxDistance;
    int result=-1;
    for(size_t i=0;i<save.camps.size();i++){
        auto& fire=save.camps[i];
        if(!fire.built||(lit&&fire.fuel<=0))continue;
        float d=dist2(player(),fire.place);
        if(d<best){result=int(i);best=d;}
    }
    return result;
}
void Simulation::replenish(){
    auto& v=save.vitals;
    v.drinking=1.f;
    if(save.hasFlask)save.stock[Water]=stockLimit(Water);
    drinking=1;event(Drink);
}
void Simulation::pick(const Item& item){
    if(item.id<0||gone[item.id]>save.elapsed)return;
    if(item.type==WovenBed){restAtBed();return;}
    if(item.type==PalmBundle){
        if(save.fronds>=stockLimit(Thatch))return;
        save.fronds=min(stockLimit(Thatch),save.fronds+2);
        gone[item.id]=save.elapsed+hourLength*14;
        grabbing=1;event(Take);return;
    }
    int slot=pocket(item.type);
    if(slot<0)return;
    int& n=save.stock[slot];
    if(n>=stockLimit(slot)){
        if(slot==Fruit||slot==Meal||slot==Water)useSlot(slot);
        else return;
    }
    int yield=item.type==Flask?3:item.type==Kindling?2:1;
    if(item.type==Flask)save.hasFlask=1;
    if(slot==Fruit){
        unsigned food=item.type==Nut?1u:item.type==Berries?2u:0u;
        save.gathered=((save.gathered<<2u)|food)&65535u;
    }
    if(slot==Meal)save.meals=(save.meals<<1u)&63u;
    n=min(n+yield,stockLimit(slot));
    gone[item.id]=save.elapsed+(item.type==Ration||item.type==Flask?hourLength*42.f:hourLength*18.f);
    grabbing=1;event(Take);
}
void Simulation::restAtBed(){
    if(inWater||!beneathRoof())return;
    rest=2.65f;velocity=vec3(0);clearTouches();event(Exhale);
}
bool Simulation::useFire(int i){
    if(i<0)return false;
    auto& c=save.camps[i];
    if(!c.built)return false;
    if(c.fuel>0&&save.stock[Clams]&&save.stock[Meal]<stockLimit(Meal)){
        --save.stock[Clams];++save.stock[Meal];c.fuel=max(0.f,c.fuel-9.f);
        save.meals=((save.meals<<1u)|1u)&63u;
        grabbing=1;event(Match);return true;
    }
    if(save.stock[Wood]&&c.fuel<570){
        --save.stock[Wood];c.fuel=min(600.f,c.fuel+138.f);grabbing=1;event(Match);return true;
    }
    return false;
}
bool Simulation::buildFire(){
    int nearby=nearestFire(3.25f);
    if(nearby>=0)return useFire(nearby);
    if(save.stock[Wood]<2||!save.stock[Rocks]||inWater||!contact||inCover)return false;
    vec2 p=plane(player()+forward(save.yaw)*1.51f);
    float y=world().land.at(p);
    for(auto& hut:save.huts)if(hut.built&&length(hut.center-lift(p,y))<3.31f)return false;
    if(world().surfaceWater(p)>y-.27f||world().land.normal(p).y<.89f||abs(player().y-y)>.65f||
       world().blocked(p,y,1.25f,.42f)||carBlocks(p,y,1.25f,.49f)||world().inside(lift(p,y+.5f)))return false;
    auto it=std::find_if(save.camps.begin(),save.camps.end(),[](const Camp& c){return !c.built;});
    if(it==save.camps.end())it=std::min_element(save.camps.begin(),save.camps.end(),[](const Camp& a,const Camp& b){return a.fuel<b.fuel;});
    *it=Camp{lift(p,y+.028f),296,1};
    save.stock[Wood]-=2;--save.stock[Rocks];event(Match);grabbing=1;return true;
}
void Simulation::useSlot(int k){
    if(k<0||k>=SlotCount)return;
    if(k<6&&!save.stock[k])return;
    auto& v=save.vitals;
    bool success=true;
    if(k==Water){--save.stock[k];v.drinking=min(1.f,v.drinking+.48f);drinking=1;event(Drink);}
    if(k==Fruit||k==Meal){
        --save.stock[k];
        v.eating=min(1.f,v.eating+(k==Meal?.57f:.234f));
        if(k==Fruit){
            unsigned kind=save.gathered&3u;
            float moisture=kind==1?.184f:kind==2?.091f:.044f;
            v.drinking=min(1.f,v.drinking+moisture);
            save.gathered>>=2u;
        }else{
            if(save.meals&1u)v.temperature=min(1.f,v.temperature+.049f);
            save.meals>>=1u;
        }
        v.health=min(1.f,v.health+.063f);
        event(Chew);drinking=1;
    }
    if(k==Clams)success=save.stock[Meal]<stockLimit(Meal)&&useFire(nearestFire(3.25f,true));
    if(k==Wood||k==Rocks||k==Heat)success=buildFire();
    if(k==Hut)success=manageShelter();
    if(k==Thatch)success=currentShelter()<0&&manageShelter();
    if(k==Lantern){
        success=!inWater;
        if(success){save.lantern=!save.lantern;event(Chime);}
    }
    if(success){inventory=false;clearTouches();}
}
void Simulation::useWorld(vec2 p){
    if(grabbing>.43f||drinking>.33f)return;
    if(callLift(p)||boardDragon(p))return;
    if(!lab::below(player())&&touchCar(p))return;
    float best=.153f;
    int selected=-1;
    const View& v=frame.view;
    auto score=[&](vec3 target){
        vec3 sp=v.screen(target);
        if(sp.z<.01)return 100.f;
        return length((vec2(sp)-p)*vec2(aspect,1.f));
    };
    if(lab::enclosed(plane(player()),player().y)&&world().station){
        if(lab::cabinDeck(plane(player()))&&save.lift.stage==0&&abs(player().y-save.lift.floor())<.14f){
            save.lift.armed=1;return;
        }
        auto visible=[&](vec3 goal){
            return distance(world().camera(player()+up*1.33f,goal,.048f,&save.lift,&save.navigation),goal)<.115f;
        };
        for(auto bed:world().station->bunks)if(distance(bed,player()+up*.58f)<2.27f&&
                score(bed)<.214f&&visible(bed+up*.173f)){restAtBed();return;}
        for(auto tap:world().station->fountains)if(distance(tap,player()+up)<2.433f&&
                score(tap)<.212f&&visible(tap)){
            save.vitals.drinking=1.f;drinking=1;event(Drink);
            if(save.hasFlask)save.stock[Water]=stockLimit(Water);
            return;
        }
    }
    int site=currentShelter();
    if(site>=0&&score(save.huts[site].bed())<.256f){restAtBed();return;}
    for(const auto& vessel:world().fleet){
        auto offset=save.navigation.offset(vessel.site.variant);
        if(!vessel.near(offset.local(plane(player()))))continue;
        for(auto local:vessel.taps)if(auto tap=offset.global(local);distance(player()+up,tap)<2.02f&&score(tap)<.153f&&
                distance(world().camera(player()+up*(1.37f-.45f*world().lowHeadroom(plane(player()),player().y)),tap,.04f,&save.lift,&save.navigation),tap)<.102f){
            save.vitals.drinking=1.f;drinking=1;event(Drink);
            if(save.hasFlask)save.stock[Water]=stockLimit(Water);
            return;
        }
        for(auto local:vessel.bunks)if(auto bed=offset.global(local);distance(player()+up*.58f,bed)<2.28f&&score(bed)<.213f&&
             distance(world().camera(player()+up*1.25f,bed+up*.184f,.05f,&save.lift,&save.navigation),bed+up*.184f)<.12f){
            restAtBed();return;
        }
    }
    int index=nearestFire(3.36f);
    if(index>=0&&score(save.camps[index].place+up*.28f)<.21f){
        useFire(index);return;
    }
    int spring=world().land.spring(plane(player()));
    if(spring>=0&&world().land.depth(plane(player()))>-.46f&&p.y>.28f){
        replenish();return;
    }
    world().around(plane(player()),4.3f,[&](const Prop& o){
        if(o.id<0||gone[o.id]>save.elapsed)return;
        float d=length(o.pos()-player()-up*.79f);
        bool bed=o.type==WovenBed;
        if(d>(bed?3.51f:3.69f))return;
        float w=score(o.pos()+up*.095f);
        if(bed)w*=.53f;
        if(w>best)return;
        vec3 from=player()+up*1.32f;
        vec3 to=o.pos()+up*.12f;
        for(auto& h:world().houses){
            if(!h.near(plane(player())))continue;
            for(int n=1;n<10;n++){
                vec3 q=mix(from,to,n*.091f);
                for(auto& wall:h.walls)
                    if(wall.hi.y-wall.lo.y>1.65f&&wall.intersects(plane(q),q.y,.015f,0))return;
            }
        }
        best=w;selected=o.id;
    });
    if(selected>=0){pick(world().items[size_t(selected)]);lastTap=-5;return;}
    vec3 torso=v.screen(player()+up*1.17f);
    vec2 click=(p-vec2(torso))*vec2(aspect,1);
    if(abs(click.x)<.146f&&abs(click.y)<.239f&&torso.z>0)togglePack();
}
void Simulation::jump(){
    if(world().lowHeadroom(plane(player()),player().y)>.01f)return;
    if(!contact||inWater||save.vitals.stamina<.15f||grabbing>0)return;
    vertical=4.64f;contact=false;save.vitals.stamina-=.109f;event(Exhale);
}
void Simulation::touchdown(){
    if(vertical<-8.6f)save.vitals.health-=min(.96f,(-vertical-8.6f)*.068f);
    if(vertical<-3.25f)event(Landing);
    contact=true;vertical=0;
}
void Simulation::walkStep(float dt){
    auto& s=save;auto& v=s.vitals;
    vec2 axis=inventory?vec2(0):moveAxis;
    float lengthAxis=length(axis);
    vec3 wish=forward(s.yaw)*(-axis.y)+lateral(s.yaw)*axis.x;
    float pace=inWater?1.74f:2.67f+3.96f*ramp(.65f,1,lengthAxis)*ramp(.024,.179,v.stamina);
    pace*=1.f-.748f*world().lowHeadroom(plane(player()),player().y);
    if(v.health<.19f)pace*=.61f;
    if(grabbing>.35f)pace*=.26f;
    vec3 desired=wish*pace;
    velocity=mix(velocity,desired,1.f-exp(-dt*(inWater?5.f:12.f)));
    if(lengthAxis>.11f){
        float heading=atan(wish.x,-wish.z);
        s.heading+=angleDiff(s.heading,heading)*(1.f-exp(-dt*13.f));
        s.heading=std::remainder(s.heading,tau);
    }
    vec2 start=plane(player());
    vec2 move=plane(velocity)*dt;
    float belt=0;
    if(contact&&harukas::foundation(start)){
        using namespace harukas;
        for(int i=0;i<rises;++i){
            int f=stepLevel(i);
            vec2 d=start-centre-stepCentre(i);
            float along=.5f*run-d.y,dh=rise(f);
            if(abs(abs(d.x)-.814f)>.694f||along<-.17f||along>run+.17f)continue;
            float expected=world().fleet[arcId].base+fl(f)+dh*sat(along/run);
            if(abs(expected-player().y)>.122f)continue;
            belt=(d.x>0?-1.f:1.f)*travelSpeed*run/sqrt(run*run+dh*dh);
            move.y+=belt*dt;
            break;
        }
    }
    auto floorY=[&](vec2 q,float step){
        float y=world().ground(q,player().y,step,&save.lift,&save.navigation);
        for(auto& hut:s.huts)if(hut.built){
            float board=hut.deck(q);
            if(board<=player().y+step)y=max(y,board);
        }
        return y;
    };
    auto attempt=[&](vec2 q){
        float y=floorY(q,contact?jumpStep:.164f);
        float base=contact?max(y,player().y-.26f):player().y;
        if(y>player().y+(contact?jumpStep:.177f))return false;
        // The GT is a 1320 mm high seated cabin. Bend knees and spine as
        // the sill approaches, using the same continuous factor as the lens.
        float height=1.707f-.524f*world().lowHeadroom(q,base);
        if(world().blocked(q,base+.024f,height,.268f,false,&save.lift,&save.navigation)||carBlocks(q,base+.024f,1.707f,.268f))return false;
        for(auto& hut:s.huts)if(hut.blocks(lift(q,base+.024f),1.707f,.268f))return false;
        for(int k=0;k<ringo::Count;k++){
            vec3 feet=save.people[k].feet;
            vec2 walker=plane(feet);
            if(base<feet.y+1.59f*ringo::stature[k]&&base+height>feet.y&&
               distance(q,walker)<.255f+ringo::span[k]&&distance(q,walker)<distance(plane(player()),walker))
                return false;
        }
        s.position.x=q.x;s.position.z=q.y;
        return true;
    };
    if(length(move)>.00001f&&!attempt(start+move)){
        if(abs(move.x)>.00001f)attempt(start+vec2(move.x,0));
        if(abs(move.y)>.00001f)attempt(plane(player())+vec2(0,move.y));
    }
    vec2 q=plane(player());
    float actual=length(q-start-vec2(0,belt*dt))/max(dt,.00001f);
    speed=approach(speed,actual,13,dt);
    float ground=floorY(q,contact?jumpStep:.173f);
    float water=(save.navigation.dryDeck(player())||lab::enclosed(q,player().y))?-200.f:world().surfaceWater(q);
    bool swim=water-ground>1.24f&&player().y<water-.52f;
    if(swim){
        s.position.y=water-1.28f+.054f*sin(clock*3.18f);
        s.position.y=max(s.position.y,ground);
        vertical=0;contact=false;
        if(!inWater){event(StepWater);wetLens=.9f;}
    }else if(contact&&player().y-ground<=.43f){
        s.position.y=ground;
    }else{
        contact=false;
        vertical-=12.6f*dt;
        s.position.y+=vertical*dt;
        if(vertical>0&&world().blocked(q,s.position.y+1.56f,.225f,.19f,false,&save.lift,&save.navigation))vertical=0;
        if(vertical>0)for(auto& hut:s.huts)
            if(hut.blocks(s.position+up*1.56f,.225f,.19f))vertical=0;
        if(s.position.y<=ground){s.position.y=ground;touchdown();}
    }
    inWater=swim;
    inCover=beneathRoof();
    swimming=approach(swimming,inWater?1.f:0.f,6.19f,dt);
    if(inWater&&save.lantern)save.lantern=0;
    airborne=approach(airborne,(!swim&&!contact)?1.f:0.f,13.f,dt);
    float cadence=speed/(1.45f+1.29f*ramp(2.3f,6.19f,speed));
    gait=fmod(gait+dt*tau*cadence,tau);
    int phase=int(gait/pi);
    if(phase!=previousStep&&speed>.48f&&(swim||contact)){
        bool waterStep=water>player().y-.048f;
        vec3 pt=player()+lateral(s.heading)*(.099f*(phase?1:-1))+forward(s.heading)*.14f;
        if(waterStep){
            if(swim)pt+=lateral(s.heading)*(.26f*(phase?1:-1))+forward(s.heading)*.39f;
            frame.ripples[rippleIndex++%6]=vec4(pt.x,pt.z,swim?1.f:.62f,1.f);
        }else if(!inCover&&pt.y<2.3f){
            frame.trace[ringIndex++%12]=vec4(pt.x,pt.z,s.heading,1.f);
        }
        bool machinery=lab::enclosed(plane(player()),player().y)||lab::inCanopy(player());
        event(waterStep?StepWater:machinery?StepMetal:inCover?StepPlank:pt.y<2.22f?StepSand:StepDirt);
    }
    previousStep=phase;
    for(auto& mark:frame.trace)mark.w=max(0.f,mark.w-dt*.091f);
    for(auto& age:frame.ripples)age.w=max(0.f,age.w-dt*.525f);
    float base=s.position.y+(swim?.112f:0.f);
    camBase=approach(camBase,base,!contact?16.f:10.f,dt);
    camFov=approach(camFov,(inCover?64.f:57.f)+ramp(3.5,6.4,speed)*4.28f,3.71f,dt);
}
void Simulation::climate(float dt){
    auto& v=save.vitals;
    float hour=fmod(save.solar,24.f);
    float temp=.5f+.5f*sin((hour-8)*tau/24);
    float wave=sin(save.solar*1.043f+2.4f)*.64f+.34f*sin(save.solar*2.13f+4.05f)+.12f*sin(save.solar*6.f);
    storm=.043f+.93f*ramp(.098f,.85f,wave);
    if(save.elapsed<90)storm=mix(.07f,storm,ramp(30,90,save.elapsed));
    if(player().y>65)storm=mix(storm,.79f,ramp(65,132,player().y)*.61f);
    for(auto& camp:save.camps)camp.fuel=max(0.f,camp.fuel-dt*(1.f+2.78f*storm));
    int near=nearestFire(5.17f,true);
    float effort=speed/6.f;
    float stamina=inWater?-.026f-.011f*effort:speed>4.25f?-.0168f:speed<.43f?.069f:.028f;
    v.stamina=sat(v.stamina+dt*stamina);
    float sea=(save.navigation.dryDeck(player())||lab::enclosed(plane(player()),player().y))?-200.f:world().surfaceWater(plane(player()));
    float wet=inWater?.77f:player().y<sea-.12f?.044f:(!inCover&&storm>.5)?storm*.017f:-.0046f;
    v.soaked=sat(v.soaked+dt*(wet-(near>=0?.045f:0.f)));
    if(!inCover&&storm>.77f&&save.hasFlask&&int(save.elapsed/118.f)!=int((save.elapsed-dt)/118.f))
        save.stock[Water]=min(stockLimit(Water),save.stock[Water]+1);
    v.eating=sat(v.eating-(.00055f+.00052f*effort)*dt);
    v.drinking=sat(v.drinking-(.00092f+.00074f*effort+.00023f*temp)*dt);
    float target=.62f+.34f*temp-.38f*storm-.28f*sat(player().y/144.f)-.46f*v.soaked;
    if(inCover)target=max(.56f,target+.27f);
    if(near>=0)target=.996f;
    v.temperature=approach(v.temperature,sat(target),near>=0?.095f:.0098f,dt);
    float damage=(v.drinking<=0?.0078f:0.f)+(v.eating<=0?.0039f:0.f)+(v.temperature<.19f?.0034f:0.f)
        +(inWater&&v.stamina<.01f?.078f:0.f);
    float heal=(v.drinking>.38f&&v.eating>.36f&&v.temperature>.47f&&damage==0)?.00168f:0;
    v.health=sat(v.health+(heal-damage)*dt);
    if(v.health<=0&&respawn<=0){respawn=3.8f;inventory=false;clearTouches();event(Exhale);}
}
View Simulation::follow()const{
    const auto& s=save;
    float run=ramp(3,6.65,speed);
    float a=s.yaw;
    vec3 dir=forward(a)*cos(s.pitch)+up*sin(s.pitch);
    vec3 right=lateral(a);
    float bob=.021f*run*sin(gait*2.f-.39f)+.011f*sin(clock*1.97f);
    float duck=world().lowHeadroom(plane(player()),player().y);
    vec3 center=lift(plane(player()),camBase+1.357f+bob-.24f*swimming-.458f*duck);
    float distance=(inCover?1.94f:2.38f)+.43f*run;
    float offset=(inCover?.477f:.647f)*shoulder;
    if(world().blocked(plane(center),center.y-.205f,.41f,.205f,true,&save.lift,&save.navigation)){
        // Recover from geometry close to the head after a tight turn.
        for(float side:{-1.f,1.f}){
            vec3 shifted=center+right*(side*.23f);
            if(!world().blocked(plane(shifted),shifted.y-.205f,.41f,.205f,true,&save.lift,&save.navigation)){
                center=shifted;offset=side*.31f;break;
            }
        }
    }
    auto camera=[&](vec3 from,vec3 to,float radius=.14f){
        vec3 end=world().camera(from,to,radius,&save.lift,&save.navigation);
        for(auto& car:save.motors){
            if(length(plane(from)-car.center)>5.5f)continue;
            vec3 arm=end-from;
            int count=1+int(length(arm)/.084f);
            for(int i=1;i<=count;i++){
                vec3 q=from+arm*(float(i)/count);
                if(carBlocks(plane(q),q.y-radius,radius*2,radius)){
                    end=from+arm*(float(i-1)/count);break;
                }
            }
            break;
        }
        for(auto& hut:save.huts){
            if(!hut.built||length(hut.center-from)>7)continue;
            vec3 arm=end-from;
            int n=1+int(length(arm)/.08f);
            for(int j=1;j<=n;j++){
                if(hut.blocks(from+arm*(float(j)/n)-up*radius,2.f*radius,radius)){
                    end=from+arm*(float(j-1)/n);break;
                }
            }
        }
        return end;
    };
    vec3 behind=center-dir*distance+up*.122f;
    vec3 ideal=behind+right*offset;
    vec3 eye=camera(center,ideal,.205f);
    if(length(eye-ideal)>.053f){
        // Shoulder against a wall. Keep useful distance down the corridor by
        // moving the lens towards the spine before pulling it into the actor.
        vec3 mid=camera(center,behind,.205f);
        vec3 candidate=camera(mid,mid+right*offset,.205f);
        candidate=camera(center,candidate,.205f);
        if(length(candidate-center)>length(eye-center)+.064f){
            eye=candidate;
            offset=dot(eye-center,right);
        }
    }
    float d=length(eye-center);
    if(d<.68f){
        vec3 upCenter=center+up*(.232f-.193f*duck);
        vec3 second=camera(upCenter,upCenter+right*(offset*.77f)-dir*.87f);
        if(length(second-upCenter)>d)eye=second;
    }
    float water=world().surfaceWater(plane(eye));
    if(!lab::enclosed(plane(player()),player().y)&&!save.navigation.dryDeck(player()))eye.y=max(eye.y,water+.198f);
    float fade=ramp(.2f,1.49f,length(eye-center));
    vec3 aim=center+dir*5.65f+right*(offset*fade);
    View v;
    v.set(eye,aim,camFov,aspect,run*.0055f*sin(gait)+.001f*sin(clock*1.44f));
    return v;
}
View Simulation::prologue()const{
    const float t=intro;
    View v;
    vec3 p=save.position;
    float bar=clamp(1.89f/aspect,.89f,1.34f);
    if(t<5.72f){
        float k=t/5.72f;
        vec3 eye=mix(vec3(-738,453,2364),vec3(-505,354,2060),k);
        vec3 aim=mix(vec3(131,73,434),vec3(184,58,589),k);
        v.set(eye,aim,40.3f*bar,aspect,-.009f+.014f*k,32000);
    }else if(t<11.2f){
        float k=sat((t-5.72f)/5.48f);
        vec3 eye=mix(vec3(41.88,1.45,1263.6),vec3(31.69,1.63,1261),k);
        eye.y+=.087f*sin(t*1.96f);
        vec3 aim=mix(vec3(32.46,1.17,1254.7),vec3(29.64,.77,1253.47),k);
        v.set(eye,aim,46.2f*bar,aspect,.023f*sin(t*1.31f));
    }else if(t<15.18f){
        float k=(t-11.2f)/3.98f;
        vec3 e=mix(vec3(-4.59,2.63,-2.42),vec3(-2.27,1.21,-1.31),k);
        v.set(p+e,p+vec3(1.1f-.98f*k,.35,-.12),42.6f*bar,aspect,-.055f+.046f*k);
    }else{
        float k=sat((t-15.18f)/(duration-15.18f));
        float u=ease(k);
        float lift=ramp(15.4f,20.35f,t);
        float azimuth=mix(2.513f,-.38f,u);
        vec3 eye=p+vec3(-sin(azimuth),0,cos(azimuth))*(2.48f+.47f*sin(pi*u))+up*(.86f+.99f*lift);
        vec3 aim=p+up*(.39f+.98f*lift);
        View game=follow();
        float align=ramp(.56f,1.f,k);
        v.set(mix(eye,game.eye,align),mix(aim,game.aim,align),mix(48.5f*bar,game.fov,align),aspect,.009f*sin(k*tau));
    }
    return v;
}
void Simulation::step(float dt){
    clock+=dt;
    if(intro<duration){
        intro=min(duration,intro+dt);
        if(intro>=duration){settled=true;clearTouches();store();}
        return;
    }
    overlay=max(0.f,overlay-dt*1.21f);
    if(respawn>0){
        respawn-=dt;
        if(respawn<=0){respawn=0;restart(false);store();}
        return;
    }
    if(rest>0){
        float old=rest;rest=max(0.f,rest-dt);
        if(old>1.31f&&rest<=1.31f){
            save.solar+=5.5f;save.elapsed+=5.5f*hourLength;
            auto& v=save.vitals;
            v.stamina=1.f;v.soaked=0;v.temperature=.89f;
            v.health=min(1.f,v.health+.32f);
            v.drinking=sat(v.drinking-.155f);v.eating=sat(v.eating-.083f);
            for(auto& c:save.camps)c.fuel=0;
            climate(0);store();
        }
        return;
    }
    for(Finger* p:{&look,&stick})if(clock-p->since>.536f)hold(*p);
    bagOpen=approach(bagOpen,inventory?1.f:0.f,15.1f,dt);
    wetLens=max(0.f,wetLens-.38f*dt);
    drinking=max(0.f,drinking-dt*.921f);
    grabbing=max(0.f,grabbing-dt*1.61f);
    save.elapsed+=dt;
    save.solar+=dt/hourLength;
    liftStep(dt);
    residenceStep(dt);
    navigate(dt);
    for(auto& route:patrols)route.tick(*this,dt);
    if(driving())driveStep(dt);
    else if(!flight.pilot)walkStep(dt);
    climate(dt);
    saveInterval+=dt;
    if(saveInterval>12.f){
        if(contact||inWater){store();saveInterval=0;}
    }
}
void Simulation::advance(float dt){
    if(!std::isfinite(dt)||dt<=0)return;
    dt=min(dt,1.f);
    int steps=max(1,int(ceil(dt*72)));
    for(int i=0;i<steps;i++)step(dt/steps);
}
void Simulation::dynamicProps(){
    auto& b=details.solid;
    b.clear();details.leaf.clear();
    frame.fire=vec4(0,-99,0,0);
    frame.shelterCount=0;
    vec3 eye=frame.view.eye;
    // Clip physical rain under eaves. A window still shows the rain outside.
    if(frame.storm>.32f&&length(eye-lab::lobby)<24.f)
        frame.shelterMask[frame.shelterCount++]={{lab::lobby.x,lab::lobby.y+4.67f,lab::lobby.z+2.f,0},{1,0,6.16f,6.2f}};
    if(frame.storm>.32f)for(const auto& h:world().houses){
        if(length(h.site.center-plane(eye))>45.f)continue;
        const Rect& r=h.roof.front();
        vec3 c=(r.lo+r.hi)*.5f;
        vec2 d=plane(r.hi-r.lo)*.5f;
        frame.shelterMask[frame.shelterCount++]={{c.x,r.hi.y,c.z,0.f},{1.f,0.f,d.x+.29f,d.y+.22f}};
        break;
    }
    if(frame.storm>.32f)for(const auto& vessel:world().fleet){
        auto offset=save.navigation.offset(vessel.site.variant);
        if(distance(vessel.site.center,offset.local(plane(eye)))>74.f)continue;
        if(vessel.site.variant==14){
            // The ring has an open courtyard. Keep rain in the opening.
            vec2 o=vessel.site.center;
            frame.shelterMask[frame.shelterCount++]={{o.x,vessel.base+7.179f,o.y,-2.f},{1.f,0,10.8f,6.6f}};
            continue;
        }
        for(auto& r:vessel.roof){
            vec3 c=offset.global((r.lo+r.hi)*.5f);
            vec2 d=plane(r.hi-r.lo)*.5f;
            // The rain emitter spans 32 m. Distant decks must not consume
            // the limited mask slots near a hut or an unrelated roof.
            vec2 margin=abs(plane(c-eye))-d;
            if(max(margin.x,margin.y)>16.45f)continue;
            if(frame.shelterCount>=Frame::maxRoofs-6)break;
            frame.shelterMask[frame.shelterCount++]={{c.x,r.hi.y+offset.delta.y,c.z,0},{cos(offset.yaw),sin(offset.yaw),d.x+.045f,d.y+.02f}};
        }
    }
    for(auto& hut:save.huts){
        if(!hut.built||dist2(hut.center,frame.view.eye)>square(167.f))continue;
        if(frame.storm>.32f&&dist2(eye,hut.center)<square(33.f)){
            vec3 p=hut.center+up*2.58f;
            frame.shelterMask[frame.shelterCount++]={vec4(p,.16f),{cos(hut.yaw),sin(hut.yaw),2.14f,1.88f}};
        }
        mat3 orientation=mat3(rotate(mat4(1),-hut.yaw,up));
        b.append(shelterProto.solid,hut.center,orientation);
        details.leaf.append(shelterProto.leaf,hut.center,orientation);
    }
    float closest=1e9f;
    for(auto& c:save.camps){
        if(!c.built||dist2(c.place,frame.view.eye)>square(74.f))continue;
        b.append(fireProto.solid,c.place);
        if(c.fuel<=0)continue;
        float power=ramp(0,9,c.fuel);
        float d=dist2(c.place,frame.view.eye);
        if(d<closest){
            closest=d;
            frame.fire=vec4(c.place+up*.56f,power);
        }
        for(int i=0;i<14;i++){
            float t=clock*5.73f+i*1.93f;
            vec3 p=c.place+ray(i*2.4f,.08f,.17f*abs(sin(float(i))));
            vec3 q=p+vec3(.078f*sin(t),(.24f+.13f*cos(t*1.11f))*power,.057f*cos(t));
            b.rod(p,q,.115,.005,Emission,{1.38,.48f+.24f*sin(t),.053},5);
            b.rod(p,mix(p,q,.52f),.123,.024,Emission,{1.45f,.99f,.37f},5);
            float f=fract(clock*.651f+i*.639f);
            auto e=c.place+up*(.51f+1.6f*f)+ray(t*.2f,0,.26f*f);
            b.rod(e,e+up*.042f,.009f*(1-f),.003f,Emission,{1.37,.741,.24},4);
        }
    }
    // A few distant gulls circle the coves. Their wing beat is independent.
    if(player().y<35&&!frame.aerial){
        for(int i=0;i<7;++i){
            float a=clock*(.095f+i*.006f)+i*1.86f;
            vec3 p=lift(strand)+ray(a,18.f+2.07f*i+1.55f*sin(a*.37f),39.f+3.4f*i);
            float flap=sin(clock*5.4f+i*2.46f)*(.12f+.53f*ramp(.44,.83,cos(a*1.833f)));
            vec3 f=ray(a+pi*.5f,0,1),r=ray(a,0,1);
            b.rod(p-.39f*f,p+.226f*f,.021f,.092f,Pale,vec3(1.46),6);
            for(float s:{-1.f,1.f}){
                vec3 q=p+r*(s*.51f)+up*(.16f+.28f*flap);
                vec3 end=p+r*(s*.943f)-f*.145f+up*(flap*.81f);
                b.quad(p-f*.14f,p+f*.19f,q+f*.093f,q-f*.122f,Pale,vec3(1.2),vec2(1),vec2(0),up);
                b.quad(q-f*.122f,q+f*.093f,end,end-f*.042f,Metal,vec3(.73f),vec2(1),vec2(0),up);
            }
        }
    }
    frame.effects=&details;
}
void Simulation::makeFrame(){
    auto& f=frame;
    bool opening=intro<duration;
    f.navigation=save.navigation;
    f.wake=flight.thrust;
    f.view=opening?prologue():driving()?chase():flight.pilot?sailing():follow();
    f.time=clock;f.elapsed=save.elapsed;
    f.hour=fmod(save.solar,24.f);
    f.aerial=intro<5.72f||player().y>94.f;f.cinema=1.f-ramp(18.48f,duration,intro);
    f.storm=storm;f.fade=overlay;
    if(opening){
        f.fade=1.f-ramp(0,1.18f,intro);
        for(float mark:{5.72f,11.2f,15.18f})f.fade=max(f.fade,(1-ramp(0,.26f,abs(intro-mark)))*.974f);
    }
    if(respawn>0)f.fade=ramp(3.78f,.89f,respawn);
    if(rest>0)f.fade=ramp(1.32f,.41f,abs(rest-1.32f));
    auto& v=save.vitals;
    f.inside=inCover&&!driving();f.lift=save.lift;
    showVehicles();
    for(int k=0;k<ringo::Count;k++){
        auto& pose=f.people[k];
        pose.visible=!opening&&distance(f.view.eye,save.people[k].feet)<99.f&&!lab::below(f.view.eye);
        if(pose.visible)ringo::articulate(pose,save.people[k],world(),clock,storm,k);
    }
    f.player=player();
    f.collected=&gone;
    f.wet=max(wetLens,inWater?.62f:0.f);
    f.cold=ramp(.5f,.115f,v.temperature);
    f.distress=max(ramp(.51,.075,v.health),ramp(.14,.0,min(v.eating,v.drinking))*.51f);
    Pose po;
    po.feet=player();po.yaw=save.heading;po.speed=speed;po.cycle=gait;po.clock=clock;
    po.headTurn=clamp(angleDiff(save.heading,save.yaw),-.77f,.77f)*.64f;
    po.torsoTurn=po.headTurn*.49f;po.headTilt=save.pitch*.366f;
    po.air=airborne;po.swim=swimming;po.crouch=world().lowHeadroom(plane(player()),player().y);
    po.reach=sin(pi*grabbing);po.sip=sin(pi*drinking);
    po.sick=f.distress;
    po.prone=opening?1.f-ramp(15.33f,20.27f,intro):respawn>0?ramp(3.7,1.94,respawn):0.f;
    po.lantern=save.lantern&&!driving();
    if(contact&&!opening){
        for(int i=0;i<2;i++){
            vec3 offset=lateral(save.heading)*((i?1.f:-1.f)*.113f)
                      +forward(save.heading)*(cos(gait+i*pi)*.31f*ramp(0,1,speed));
            po.stepY[i]=clamp(world().ground(plane(player()+offset),player().y,jumpStep,&save.lift,&save.navigation)-player().y,-.078f,.239f);
        }
    }
    f.actor=nullptr;f.lamp=vec4(0,-90,0,0);
    bool tooNear=length(f.view.eye-player()-up*(1.39f-.469f*po.crouch))<.655f;
    if(!driving()&&!tooNear&&length(f.view.eye-player())<48){
        vec3 light=actor.draw(po,person);
        f.actor=&person;
        if(po.lantern)f.lamp=vec4(light,1);
    }else if(po.lantern)f.lamp=vec4(player()+up*1.27f,1);
    dynamicProps();
    f.pack.open=bagOpen;
    f.pack.status[0]=v.health;f.pack.status[1]=v.drinking;f.pack.status[2]=v.eating;
    f.pack.status[3]=v.temperature;f.pack.status[4]=v.stamina;
    for(int i=0;i<6;i++)f.pack.stock[i]=save.stock[i];
    f.pack.stock[6]=1;f.pack.stock[7]=save.lantern;
    f.pack.stock[Thatch]=save.fronds;
    f.pack.stock[Hut]=currentShelter()>=0?2:(save.stock[Wood]>=4&&save.fronds>=3&&!inWater&&!inCover);
    int kind=save.stock[Fruit]?int(save.gathered&3u):0;
    f.pack.foodIcon=kind==1?8:kind==2?9:1;
    f.pack.mealIcon=save.stock[Meal]&&(save.meals&1u)?10:2;
    f.pack.withBottle=save.hasFlask;
    f.pack.nearHeat=nearestFire(3.4,true)>=0;
    f.pack.canLight=save.stock[Wood]>=2&&save.stock[Rocks]&&!inWater&&!inCover;
    f.pack.stick=stick.id!=-1&&length(moveAxis)>.034f?stick.start:vec2(-1);
    f.pack.axis=moveAxis;
}

namespace {
struct Header {
    uint32_t magic=0x54534f46U, version=8, size=0, count=0,checksum=0;
};
}
bool Simulation::store()const{
    if(!settled||disk.saveDir.empty()||respawn>0)return false;
    static_assert(std::is_trivially_copyable<Expedition>::value);
    Header h;
    h.size=sizeof(save);h.count=uint32_t(gone.size());
    Bytes bytes(sizeof(save)+gone.size()*sizeof(float));
    std::memcpy(bytes.data(),&save,sizeof(save));
    std::memcpy(bytes.data()+sizeof(save),gone.data(),gone.size()*sizeof(float));
    h.checksum=uint32_t(crc32(0,bytes.data(),uInt(bytes.size())));
    string path=disk.saveDir+"/strand.sav",tmp=path+".tmp";
    std::ofstream out(tmp,std::ios::binary|std::ios::trunc);
    if(!out)return false;
    out.write(reinterpret_cast<char*>(&h),sizeof(h));
    out.write(reinterpret_cast<char*>(bytes.data()),bytes.size());out.close();
    if(!out)return false;
    return std::rename(tmp.c_str(),path.c_str())==0;
}
bool Simulation::restore(){
    if(disk.saveDir.empty())return false;
    std::ifstream in(disk.saveDir+"/strand.sav",std::ios::binary);
    if(!in)return false;
    Header h;
    in.read(reinterpret_cast<char*>(&h),sizeof(h));
    if(!in||h.magic!=Header{}.magic)return false;
    // Version 6/7 had four 12-byte parking records immediately followed
    // by the driver index, then in version 7 the laboratory car state.
    // The extra slots must start with their actual parking coordinates.
    constexpr size_t oldSeat=offsetof(Expedition,motors)+sizeof(Parking)*4;
    constexpr size_t oldLift=oldSeat+sizeof(int);
    static_assert(oldLift==432 && sizeof(lab::LiftState)==32);
    bool fromSeven=h.version==7&&h.size==oldLift+sizeof(lab::LiftState)&&h.count==gone.size();
    bool previous=h.version==6&&h.size==oldLift&&h.count==gone.size();
    bool legacy=(h.version==5&&h.size==offsetof(Expedition,motors)&&h.count==gone.size())||
        (h.count==uint32_t(world().initialItems)&&
        ((h.version==3&&h.size==offsetof(Expedition,gathered))||
         (h.version==4&&h.size==offsetof(Expedition,fronds))));
    if(!fromSeven&&!previous&&!legacy&&(h.version!=Header{}.version||h.size!=sizeof(save)||h.count!=gone.size()))return false;
    Bytes raw(h.size+sizeof(float)*h.count);
    if(!in.read(reinterpret_cast<char*>(raw.data()),raw.size())||h.checksum!=crc32(0,raw.data(),uInt(raw.size())))return false;
    Expedition state;
    if(fromSeven||previous){
        std::memcpy(static_cast<void*>(&state),raw.data(),oldSeat);
        std::memcpy(&state.seat,raw.data()+oldSeat,sizeof(state.seat));
        if(fromSeven)std::memcpy(&state.lift,raw.data()+oldLift,sizeof(state.lift));
        if(state.seat>=4)return false;
    }else std::memcpy(&state,raw.data(),h.size);
    if(!std::isfinite(state.elapsed)||!std::isfinite(state.solar)||!std::isfinite(length(state.position))||
       abs(state.position.x)>1370||abs(state.position.z)>2290||abs(state.position.y)>396||state.vitals.health<=0)return false;
    for(int i=0;i<6;i++)if(state.stock[i]<0||state.stock[i]>stockLimit(i))return false;
    if(state.fronds<0||state.fronds>stockLimit(Thatch))return false;
    for(auto& camp:state.camps)if(!std::isfinite(length(camp.place))||!std::isfinite(camp.fuel))return false;
    for(auto& hut:state.huts)if(!std::isfinite(length(hut.center))||!std::isfinite(hut.yaw))return false;
    std::fill(gone.begin(),gone.end(),0);
    std::memcpy(gone.data(),raw.data()+h.size,sizeof(float)*h.count);
    if(state.seat< -1||state.seat>=int(cars.size()))return false;
    for(auto& car:state.motors)if(!std::isfinite(length(car.center))||!std::isfinite(car.yaw)||
            abs(car.center.x)>576||abs(car.center.y)>1472)return false;
    if(!state.lift.valid()||!state.navigation.valid())return false;
    if(!fromSeven&&!previous&&!legacy)for(auto& person:state.people)if(!person.valid())return false;
    save=state;
    for(int k=0;k<ringo::Count;k++){
        patrols[k]=ringo::Walk{};patrols[k].actor=k;
        if(legacy||previous||fromSeven)patrols[k].start(*this,k);
    }
    if(legacy||previous||fromSeven){
        if(!driving()&&!lab::enclosed(plane(player()),player().y))adaptToTerrain();
        if(legacy)migrateParking();
        else migrateParking(4);
    }
    if(driving())save.position=world().land.point(save.motors[save.seat].center);
    return true;
}
} // namespace isle
