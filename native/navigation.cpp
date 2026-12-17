#include "simulation.hpp"
#include "research.hpp"
namespace isle {
namespace {
float surface(vec2 p,float t){
    return .41f*sin(.16f*p.x+.72f*p.y+1.52f*t)+.31f*sin(-.42f*p.x+.49f*p.y+1.085f*t)
        +.69f*sin(.26f*p.x+.145f*p.y+.86f*t);
}
bool harbor(vec2 p){return abs(p.x-dragonPier.x)<1.71f&&p.y>=dragonPier.y-.06f&&p.y<1399.f;}
float clearance(const Island& map,vec2 p){
    if(harbor(p))return 0;
    // Follow the actual ridge under the footprint plus room for the
    // tallest crowns. Never permit a touchdown atop dry land or a pier.
    float high=-100;
    if(abs(p.x)<586.f&&abs(p.y)<1482.f){
        for(int i=-2;i<=2;i++)for(int j=-2;j<=2;j++)
            high=max(high,map.land.at(p+vec2(i,j)*7.f));
    }
    float y=high> -2.81f?max(31.f,high+38.f):0.f;
    if(length(max(abs(p-harukas::centre+vec2(10.4f,0))-vec2(56.2f,36.f),vec2(0)))<22.f)
        y=max(y,map.fleet[arcId].base+319.f);
    if(distance(p,towerCenter)<35.f)y=max(y,map.land.at(towerCenter)+84.f);
    for(int i=0;i<4;i++)if(distance(p,lab::turbines[i])<lab::rotorRadius[i]+17.f)
        y=max(y,lab::rotorHeight[i]+lab::rotorRadius[i]+8.f);
    if(p.y>1240&&p.y<1450){
        for(auto c:lab::buoys)if(distance(p,c)<16.f)y=max(y,8.f);
        if(abs(p.x-mooring.x)<21&&abs(p.y-mooring.y-9)<53)y=max(y,25.f);
        if(p.x>155.8f&&p.x<280.f&&p.y>1297.f&&p.y<1398.f)y=max(y,19.f);
    }
    return y;
}
}
bool Simulation::boardDragon(vec2 touch){
    if(driving()||inWater||!contact||flight.pilot)return false;
    auto& nav=save.navigation;
    auto t=nav.offset(dragonId);
    vec3 local=t.local(player())-lift(dragonPier);
    vec3 wheel=t.global(lift(dragonPier)+helm);
    if(distance(player()+up*1.1f,wheel)>1.99f||abs(local.y-pontoon)>.23f)return false;
    vec3 p=frame.view.screen(wheel);
    if(p.z<.01f||length((touch-vec2(p))*vec2(aspect,1.f))>.225f)return false;
    if(distance(world().camera(player()+up*1.33f,wheel,.04f,&save.lift,&nav),wheel)>.162f)return false;
    flight=Flight{};
    flight.rider=local;
    flight.pilot=true;
    flight.air=nav.altitude>.19f;
    flight.height=nav.altitude;
    flight.tilt=-.329f;
    flight.orbit=-.283f;
    clearTouches();velocity=vec3(0);speed=0;
    save.heading=std::remainder(nav.yaw+pi,tau);save.yaw=save.heading;
    inWater=false;inCover=false;
    event(Chime);
    return true;
}
void Simulation::helmTap(vec2 touch){
    if(!flight.pilot)return;
    auto& c=flight;
    c.home=false;
    if(touch.y<.36f){
        c.air=true;c.height=clamp(c.height+42.f,42.f,350.f);
        event(Chime);
    }else if(touch.y>.64f){
        c.height=max(0.f,c.height-42.f);
        c.air=c.height>.1f;
    }else if(abs(c.thrust)<.6f&&abs(c.heave)<.66f){
        c=Flight{};
        save.yaw=save.heading;save.pitch=-.139f;camBase=player().y;
        clearTouches();event(DoorLatch);
        if(contact)store();
    }else{
        c.thrust=0;clearTouches();
    }
}
void Simulation::navigate(float dt){
    auto& c=flight;
    auto& n=save.navigation;
    for(int i=1;i<firstModern;i++)n.heave[i]=.026f*surface(berthAt(i).center,clock);
    if(c.pilot){
        // Returning to port is also a physical flight. Turn toward the
        // destination, gain safe altitude, travel there and lower to sea level.
        float target=0,turn=0,wanted=c.height,dist=distance(n.center,dragonPier);
        float yaw0=n.yaw;
        if(c.home){
            vec2 dir=dragonPier-n.center;
            float course=dist>1.07f?atan(-dir.x,dir.y):0.f;
            n.yaw+=clamp(angleDiff(n.yaw,course),-1.14f*dt,1.14f*dt);
            // The mountain canopy clears at 212 m. Use a higher
            // cruise level only if the return leg crosses the tower.
            vec2 toSky=harukas::centre-n.center;
            float crossTrack=length(toSky-dir*sat(dot(toSky,dir)/max(.001f,dot(dir,dir))));
            wanted=crossTrack<114.f?350.f:212.f;
            c.thrust=0;
            if(dist>.012f&&n.altitude>wanted-5.f&&abs(angleDiff(n.yaw,course))<.178f){
                float rate=clamp(2.f*dist,.067f,45.f);
                n.center+=safe2(dir)*min(rate*dt,dist);
                c.thrust=rate;
            }
            if(dist<=.012f&&abs(n.yaw)<.025f){
                n.center=dragonPier;
                n.yaw=0;c.thrust=0;c.air=false;c.height=0;wanted=0;
                if(n.altitude<.011f){c.home=false;event(Chime);}
            }
        }else{
            // Retain a straight departure slot until the long tail and the
            // starboard steps are clear. Blend into the turn off the jetty.
            float air=ramp(1.4f,23.7f,n.altitude);
            bool slot=harbor(n.center)&&air<.97f;
            float maxSpeed=mix(12.6f,42.f,air);
            target=-moveAxis.y*maxSpeed*(moveAxis.y>0?.532f:1.f);
            turn=slot?0.f:moveAxis.x*mix(.917f,.687f,air);
            c.rudder=approach(c.rudder,turn,5.7f,dt);
            if(slot){
                n.yaw+=clamp(angleDiff(n.yaw,0),-dt,dt);
                c.rudder=0;
            }else n.yaw+=c.rudder*dt;
            c.thrust=approach(c.thrust,target,abs(target)>.5f?1.36f:2.1f,dt);
            vec2 dir=rotate2({0,1},n.yaw);
            vec2 next=n.center+dir*(c.thrust*dt);
            if(slot)next.y=max(next.y,dragonPier.y);
            if(abs(next.x)>1100.f||abs(next.y)>1880.f){c.thrust=0;next=n.center;}
            float obstacle=clearance(world(),next);
            if(c.air||n.altitude>1.58f){
                // Scan a short distance ahead. If required climb is faster
                // than the lift rate, hold translation until the hull clears.
                wanted=max(wanted,obstacle>0?obstacle+3.f:0.f);
                for(int j=1;j<=6;++j)
                    wanted=max(wanted,clearance(world(),next+dir*(target*.374f*j))-2.f*j);
            }
            if(obstacle>n.altitude+.021f)c.thrust*=.17f;
            else n.center=next;
            if(n.altitude>0){
                float safe=clearance(world(),n.center);
                if(safe>0)wanted=max(wanted,safe+3.f);
            }
        }
        n.yaw=std::remainder(n.yaw,tau);
        wanted=clamp(wanted,0.f,364.f);
        float rate=clamp((wanted-n.altitude)*1.624f,-13.f,16.f);
        c.heave=approach(c.heave,rate,5.1f,dt);
        float travel=c.heave*dt;
        if(abs(wanted-n.altitude)<.008f||(wanted-n.altitude)*(wanted-n.altitude-travel)<=0){
            n.altitude=wanted;c.heave=0;
        }else n.altitude=clamp(n.altitude+travel,0.f,364.f);
        save.yaw=std::remainder(save.yaw+angleDiff(yaw0,n.yaw),tau);
        save.heading=std::remainder(n.yaw+pi,tau);
    }
    float offshore=ramp(16.f,56.f,distance(n.center,dragonPier));
    float bob=mix(.026f,.107f,offshore)*surface(n.center,clock);
    n.swell=bob*(1.f-ramp(0,1.37f,n.altitude));
    if(c.pilot){
        save.position=lift(n.center,n.altitude+n.swell)+yawed(c.rider,n.yaw);
        camBase=player().y;
    }
}
View Simulation::sailing()const{
    auto& n=save.navigation;
    auto& c=flight;
    vec3 center=lift(n.center,n.altitude+n.swell);
    vec3 direction=forward(n.yaw+pi+c.orbit)*cos(c.tilt)+up*sin(c.tilt);
    float arm=23.2f+3.35f*ramp(7.f,39.f,abs(c.thrust));
    vec3 focus=center+up*3.3f;
    vec3 eye=focus-arm*direction;
    eye.y=max(eye.y,world().land.at(plane(eye))+2.73f);
    View view;
    view.set(eye,focus+forward(n.yaw+pi)*1.03f,50.7f,aspect,-.026f*c.rudder);
    return view;
}
} // namespace isle
