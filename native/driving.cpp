#include "simulation.hpp"

namespace isle {
namespace {
vec2 toLocal(vec2 p,Parking car){return rotate2(p-car.center,-car.yaw);}
vec2 toWorld(vec2 p,Parking car){return car.center+rotate2(p,car.yaw);}
float clearance(vec2 p,Parking spot,const CarSpec& car){
    vec2 delta=abs(toLocal(p,spot))-vec2(car.halfWidth,car.halfLength);
    return length(max(delta,vec2(0)));
}
bool throughBox(vec3 o,vec3 ray,vec3 center,vec3 halfSize){
    float near=0,rayEnd=9.5f;
    for(int i=0;i<3;i++){
        float d=center[i]-o[i];
        if(abs(ray[i])<.00001f){
            if(abs(d)>halfSize[i])return false;
            continue;
        }
        float left=(d-halfSize[i])/ray[i],right=(d+halfSize[i])/ray[i];
        near=max(near,min(left,right));rayEnd=min(rayEnd,max(left,right));
    }
    return near<=rayEnd;
}
}
bool Simulation::carBlocks(vec2 p,float y,float h,float radius,int skip)const{
    for(int i=0;i<int(cars.size());++i){
        if(skip==i)continue;
        Parking spot=save.motors[i];
        vec2 d=p-spot.center;
        if(dot(d,d)>square(2.76f+radius))continue;
        if(clearance(p,spot,cars[i])>radius)continue;
        float local=toLocal(p,spot).y;
        float floor=world().land.at(p);
        float height=local<-.76f?.93f:local>1.23f?1.09f:1.36f;
        if(y<floor+height&&y+h>floor+.056f)return true;
    }
    return false;
}
bool Simulation::canPark(int id,Parking spot)const{
    auto& map=world();
    auto& ground=map.land;
    auto& car=cars[id];
    vec4 y;
    for(int i=0;i<4;i++)y[i]=ground.at(toWorld(car.hub(i),spot));
    float slope=(y.z+y.w-y.x-y.y)*.5f/(car.rear-car.front);
    float bank=(y.y+y.w-y.x-y.z)*.25f/car.track;
    if(abs(slope)>.57f||abs(bank)>.41f||abs((y.z-y.w)-(y.x-y.y))>.56f)return false;
    float center=(y.x+y.y+y.z+y.w)*.25f-slope*(car.rear+car.front)*.5f;
    // Two rows of overlapping contact circles along each sill. One simulation
    // substep moves < 18 cm at top speed, so a narrow trunk cannot be skipped.
    for(float x:{-.49f*car.halfWidth,.49f*car.halfWidth})for(int i=-2;i<=2;i++){
        float z=(car.halfLength-.48f)*.5f*i;
        vec2 p=toWorld({x,z},spot);
        float h=ground.at(p);
        if(h<ground.water(p)+.08f||abs(h-center-slope*z-bank*x)>.238f)return false;
        if(map.blocked(p,h+.042f,1.38f,.551f)||carBlocks(p,h,1.44f,.55f,id))return false;
        for(auto& house:map.houses)if(house.near(p))
            for(auto& deck:house.floors)if(deck.contains(p,.55f))return false;
        for(auto& site:map.ruins)if(site.near(p)){
            for(auto& floor:site.floors)if(floor.contains(p,.6f))return false;
        }
        for(auto& vessel:map.fleet)if(vessel.near(p)){
            for(auto& floor:vessel.floors)if(floor.contains(p,.6f))return false;
        }
        for(auto& hut:save.huts)if(hut.built&&hut.blocks(lift(p,h),1.44f,.55f))return false;
        for(auto& fire:save.camps)if(fire.built&&distance(plane(fire.place),p)<1.04f)return false;
    }
    return true;
}
void Simulation::migrateParking(int first){
    // A player or a shelter in an older save may already occupy a pull-off.
    // Move the new car locally, never the existing player or their belongings.
    for(int id=first;id<int(cars.size());id++){
        auto& spot=save.motors[id];
        auto valid=[&](Parking p){
            return clearance(plane(player()),p,cars[id])>.51f&&canPark(id,p);
        };
        if(valid(spot))continue;
        for(int k=1;k<=700;++k){
            float a=k*2.39996323f;
            Parking alt=spot;
            alt.center+=vec2(cos(a),sin(a))*(.846f*sqrt(float(k)));
            if(valid(alt)){spot=alt;break;}
        }
    }
}
bool Simulation::touchCar(vec2 tap){
    if(driving()||!contact||inWater||inCover)return false;
    const View& view=frame.view;
    for(int id=0;id<int(cars.size());++id){
        auto spot=save.motors[id];
        if(clearance(plane(player()),spot,cars[id])>2.1f)continue;
        auto pose=carPose(world().land,id,spot);
        mat3 axes=transpose(mat3(pose.model));
        vec3 o=axes*(view.eye-pose.center()),r=axes*view.direction(tap);
        if(!throughBox(o,r,{0,.498f,0},{cars[id].halfWidth+.087f,.452f,cars[id].halfLength})&&
           !throughBox(o,r,{0,1.06f,.187f},{.804f,.338f,1.29f}))continue;
        vec3 door=pose.point({0,.823f,-.02f});
        if(length(world().camera(player()+up*1.247f,door,.066f)-door)>.2f)continue;
        save.seat=id;save.position=world().land.point(spot.center);
        save.heading=save.yaw=spot.yaw;save.pitch=-.246f;
        inCover=true;inventory=false;contact=true;bagOpen=0;
        velocity=vec3(0);vertical=speed=walk=grabbing=drinking=0;
        camBase=player().y;camFov=52.f;drive=Drive{};
        clearTouches();event(EngineStart);store();return true;
    }
    return false;
}
bool Simulation::leaveCar(){
    if(!driving()||abs(drive.speed)>.53f)return false;
    const auto& spot=save.motors[save.seat];
    auto enter=[&](vec2 delta){
        auto q=toWorld(delta,spot);
        float y=world().land.at(q);
        if(abs(y-player().y)>.82f||y<world().land.water(q)+.039f)return false;
        if(world().blocked(q,y+.02f,1.77f,.286f)||carBlocks(q,y,1.76f,.323f))return false;
        for(auto& hut:save.huts)if(hut.built&&hut.blocks(lift(q,y),1.8f,.30f))return false;
        for(auto& fire:save.camps)if(fire.built&&distance(q,plane(fire.place))<.85f)return false;
        vec3 dest=lift(q,y+1.1f);
        if(distance(world().camera(player()+up*1.1f,dest,.151f),dest)>.048f)return false;
        save.position=lift(q,y);save.seat=-1;
        save.heading=save.yaw=spot.yaw;
        save.pitch=-.155f;camBase=y;camFov=57.f;
        inCover=beneathRoof();drive=Drive{};
        clearTouches();event(DoorLatch);store();return true;
    };
    // Prefer a clear door. Keep an escape route when parked against a wall.
    float preferred=cars[save.seat].eye.x>0?1.f:-1.f;
    for(float z:{-.177f,.389f,-.85f,1.14f,-1.56f,1.926f}){
        for(float s:{-1.f,1.f})if(enter({s*-preferred*1.447f,z}))return true;
    }
    for(float s:{1.f,-1.f})for(float x:{0.f,-.73f,.73f})if(enter({x,s*2.69f}))return true;
    return false;
}
void Simulation::driveStep(float dt){
    int id=save.seat;
    auto& pose=save.motors[id];
    auto& car=cars[id];
    auto& d=drive;
    d.brake=max(0.f,d.brake-dt);d.impact=max(0.f,d.impact-dt);
    float throttle=d.brake>0?0.f:-moveAxis.y;
    if(abs(throttle)<.061f)throttle=0;
    float top=car.topSpeed;
    float target=throttle*(throttle<0?4.46f:top);
    bool stopping=d.brake>0||target*d.speed<0;
    float before=d.speed;
    float accel=stopping?12.9f:abs(target)<abs(d.speed)?6.71f:id==2?6.34f:id==3?7.25f:id==4?4.1f:id==6?5.96f:id==7?5.64f:4.95f;
    d.speed+=clamp(target-d.speed,-accel*dt,accel*dt);
    d.steer=approach(d.steer,moveAxis.x*mix(.62f,.31f,ramp(3.f,top,abs(d.speed))),8.6f,dt);
    float delta=d.speed*dt;
    if(abs(delta)>.000001f){
        float turn=delta*tan(d.steer)/(car.rear-car.front);
        Parking next=pose;
        next.yaw=std::remainder(next.yaw+turn,tau);
        // Integrate the rear axle, then recover the body centre (bicycle model).
        vec2 rear=toWorld({0,car.rear},pose)+plane(forward(pose.yaw+turn*.5f))*delta;
        next.center=rear+plane(forward(next.yaw))*car.rear;
        if(canPark(id,next)){
            if(d.cockpit)save.yaw=std::remainder(save.yaw+turn,tau);
            pose=next;
            d.spin=std::remainder(d.spin+delta/car.radius,tau);
        }else{
            if(abs(d.speed)>1.7f&&d.impact<=0){event(TyreBump);d.impact=.39f;}
            d.speed=0;
        }
    }
    d.lean=approach(d.lean,-.053f*d.steer*min(1.f,abs(d.speed)*.17f),5.41f,dt);
    d.squat=approach(d.squat,clamp((d.speed-before)/dt,-10.f,6.f)*.0028f,5.13f,dt);
    d.orbit=max(0.f,d.orbit-dt);
    save.position=world().land.point(pose.center);
    save.heading=pose.yaw;
    if(look.id<0&&d.orbit<=0&&abs(d.speed)>.32f){
        save.yaw=std::remainder(save.yaw+angleDiff(save.yaw,pose.yaw)*(1.f-exp(-dt*4.6f)),tau);
        save.pitch=approach(save.pitch,d.cockpit?-.189f:-.245f,2.25f,dt);
    }
    bool headlights=fmod(save.solar,24.f)<6.7f||fmod(save.solar,24.f)>17.42f||storm>.5f;
    d.pods=clamp(d.pods+(headlights?1.f:-1.f)*dt*1.84f,0.f,1.f);
    camBase=approach(camBase,save.position.y,11.f,dt);
    camFov=approach(camFov,51.f+6.f*ramp(1,top,abs(d.speed)),5.7f,dt);
}
View Simulation::chase()const{
    if(drive.cockpit){
        int id=save.seat;
        auto& parked=save.motors[id];
        auto pose=carPose(world().land,id,parked);
        pose.model=rotate(rotate(pose.model,drive.squat,vec3(1,0,0)),drive.lean,vec3(0,0,1));
        vec3 eye=pose.point(cars[id].eye);
        float theta=angleDiff(parked.yaw,save.yaw);
        vec3 f=mat3(pose.model)*(forward(theta)*cos(save.pitch)+up*sin(save.pitch));
        vec3 r=safe(cross(f,up));
        View cabin;
        cabin.set(eye,eye+f*12.f,69.f,aspect,asin(clamp(dot(r,vec3(pose.model[1])),-.65f,.65f)));
        return cabin;
    }
    auto front=forward(save.yaw);
    vec3 aim=lift(plane(player()),camBase+1.11f);
    float arm=5.52f+abs(drive.speed)*.055f;
    vec3 eye;
    float best=-1;
    for(float extra:{0.f,.274f,.56f,.868f}){
        float angle=min(1.171f,-save.pitch+extra);
        vec3 ideal=aim+up*(.293f+arm*sin(angle))-front*(arm*cos(angle));
        vec3 end=world().camera(aim+up*.41f,ideal,.18f);
        float lengthArm=length(end-aim);
        if(lengthArm>best){eye=end;best=lengthArm;}
        if(best>=min(arm-.38f,3.72f))break;
    }
    View out;
    out.set(eye,aim+front*.475f,camFov,aspect,.23f*drive.lean);
    return out;
}
void Simulation::showVehicles(){
    frame.showCars=true;frame.headlamp=vec4(0);
    for(int i=0;i<int(cars.size());i++){
        auto& p=frame.vehicles[i];
        p=carPose(world().land,i,save.motors[i]);
        if(i!=save.seat)continue;
        p.running=true;p.cockpit=drive.cockpit;
        p.kmh=abs(drive.speed)*3.6f;p.steering=drive.steer;p.spin=drive.spin;p.pods=drive.pods;
        p.lights=(frame.hour<6.7f||frame.hour>17.42f||frame.storm>.5f)&&(i!=0||p.pods>.86f);
        p.braking=drive.brake>0||moveAxis.y>.086f||abs(drive.speed)<.24f;
        p.reversing=drive.speed<-.12f;
        p.model=rotate(rotate(p.model,drive.squat,vec3(1,0,0)),drive.lean,vec3(0,0,1));
        if(p.lights){
            vec3 lens=p.point({0,i==0?.878f:.649f,-cars[i].halfLength+.045f});
            vec3 beam=safe(mat3(p.model)*vec3(0,-.045f,-1));
            // Limit throw at walls, the hillside and tree trunks.
            vec3 hit=world().camera(lens,lens+beam*25.f,.043f);
            frame.headlamp=vec4(lens,length(hit-lens)+1.1f);
            frame.beam=vec4(beam,(i==2||i==3)?1.f:0.f);
        }
        for(int k=0;k<4;k++){
            vec2 hub=cars[i].hub(k);
            p.travel[k]+=drive.squat*hub.y-drive.lean*hub.x;
        }
    }
}
} // namespace isle
