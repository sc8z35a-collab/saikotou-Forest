#include "simulation.hpp"
namespace isle {
namespace lab {
bool LiftState::valid()const{
    if(!std::isfinite(position+phase+aperture+velocity+dwell)||phase<0||phase>cycle||
       position<0||position>travel||aperture<0||aperture>1||abs(velocity)>rate+.001f||
       stage<0||stage>3||dwell<0||dwell>5||(direction!=1&&direction!=-1)||
       (armed!=0&&armed!=1))return false;
    return stage==2?aperture==0:(top()||bottom());
}
bool LiftState::collide(vec2 q,float y,float h,float r)const{
    // Always keep a landing door across a vacant shaft. In transit both
    // car doors are closed and follow the platform in the same space.
    float x=abs(q.x),z=abs(q.y);
    if(x>3.13f+r||z>2.59f+r)return false;
    bool landing=q.y>0?y>lobby.y-1.59f:y<datum.y+3.72f;
    if(x+r>cabinX&&z<2.37f+r)return true;
    if(z>cabinZ-r&&z<2.49f+r){
        if(!landing||x+r>gap*open(q.y>0))return true;
    }
    if(x<cabinX+r&&z<cabinZ+r){
        if(y+h>floor()+3.21f||y<floor()-.22f)return true;
    }
    return false;
}
}
// A 55 metre stroke with three seconds of acceleration, thirteen seconds
// at constant speed, and three seconds of deceleration. Integrate distance
// analytically to make the landing level independent of display frame rate.
void Simulation::liftStep(float dt){
    using namespace lab;
    auto& l=save.lift;
    vec2 a=plane(player())-well;
    bool close=abs(a.x)<1.95f&&abs(a.y)<6.92f&&!driving();
    bool onCar=cabinDeck(plane(player()))&&abs(player().y-l.floor())<1.8f&&!driving();
    // Only the open end has a sill to clear. A player holding the
    // stick against the opposite (closed) door must still be carried.
    float towardEntrance=l.top()?a.y:-a.y;
    bool clear=towardEntrance<LiftState::cabinZ-.428f;
    bool crossing=abs(a.x)<1.85f&&abs(towardEntrance-2.287f)<.54f;
    bool upper=player().y>lobby.y-1.41f;
    bool lower=player().y<datum.y+2.01f;
    bool here=upper?l.top():lower&&l.bottom();
    bool outside=abs(a.y)>2.91f;
    bool waiting=close&&outside&&((a.y>0&&upper)||(a.y<0&&lower));
    if(l.stage==0){
        if(outside||!close)l.armed=1;
        bool emptyCall=waiting&&!here;
        bool depart=onCar&&clear&&l.armed&&contact;
        l.dwell=(depart||emptyCall)?l.dwell+dt:0.f;
        if(l.dwell>(emptyCall?.27f:.73f)){
            l.stage=1;l.direction=l.top()?-1:1;l.dwell=0;
            if(depart)event(DoorLatch);
        }
    }else if(l.stage==1){
        if(here&&crossing){
            l.stage=3;l.dwell=0;
        }else{
            l.aperture=max(0.f,l.aperture-dt/1.283f);
            if(l.aperture==0){l.stage=2;l.phase=0;}
        }
    }else if(l.stage==2){
        float old=l.position;
        l.phase=min(LiftState::cycle,l.phase+dt);
        float t=l.phase,k=LiftState::cycle-t,v=LiftState::rate,b=LiftState::accel;
        float meters=t<b?.5f*v*t*t/b:k<b?travel-.5f*v*k*k/b:v*(t-.5f*b);
        l.velocity=l.direction*v*min(1.f,min(t,k)/b);
        l.position=clamp(l.direction>0?meters:travel-meters,0.f,travel);
        // Apply only this physics step's displacement. Jumping inside a
        // moving car preserves height relative to the moving floor.
        if(onCar){
            save.position.y+=l.position-old;
            camBase+=l.position-old;
        }
        if(t==LiftState::cycle){
            if(onCar||waiting)event(Chime);
            l.stage=3;l.armed=onCar?0:1;l.dwell=0;l.velocity=0;
        }
    }else{
        l.aperture=min(1.f,l.aperture+dt/1.422f);
        if(l.aperture==1.f){l.stage=0;l.phase=0;}
    }
}
} // namespace isle
