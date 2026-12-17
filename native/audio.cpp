#include "audio.hpp"

namespace isle {
void Mixer::play(Sound s){
    unsigned h=in.load(std::memory_order_relaxed);
    if(h-out.load(std::memory_order_acquire)<commands.size()){
        commands[h%commands.size()]=s;
        in.store(h+1,std::memory_order_release);
    }
}
void Mixer::dispatch(Sound s){
    auto& v=voices[next++%voices.size()];
    v={s,0.f,1.f+noise()*.103f,noise()*.31f,0};
}
void Mixer::update(const Simulation& s){
    float y=s.player().y;
    bool carriage=lab::cabinDeck(plane(s.player()))&&abs(y-s.save.lift.floor())<1.85f;
    float station=lab::below(s.player())?1.f:carriage?.84f-.293f*s.save.lift.aperture:
                  lab::inCanopy(s.player())?.31f:0.f;
    const auto& car=s.save.lift;
    float attenuation=1-ramp(2.58f,12.f,distance(s.player(),lift(lab::well,car.floor())));
    plant.store(station,std::memory_order_relaxed);
    hoist.store(attenuation*abs(car.velocity)/lab::LiftState::rate,std::memory_order_relaxed);
    door.store((car.stage==1||car.stage==3)?attenuation:0.f,std::memory_order_relaxed);
    float outside=(s.inCover?.42f:1.f)*(1.f-station);
    float dist=1.f-ramp(1.3f,15.f,y);
    float t=s.intro;
    float shore=t<5.72f?.34f:t<11.2f?1.23f:dist;
    float forest=1.f-.78f*dist;
    auto& f=s.frame;
    surf.store(shore*outside,std::memory_order_relaxed);
    woods.store(forest*outside,std::memory_order_relaxed);
    rain.store(ramp(.39f,.9f,s.storm)*(.53f+.47f*outside)*(1.f-station),std::memory_order_relaxed);
    wind.store((.22f+s.storm*.68f+(f.aerial?.53f:0.f))*outside,std::memory_order_relaxed);
    fire.store((1.f-ramp(1,9,length(s.player()-vec3(f.fire))))*f.fire.w,std::memory_order_relaxed);
    float tired=ramp(.32f,.043f,s.save.vitals.stamina);
    float waking=ramp(14.f,19.f,t)*ramp(24,20,t+s.save.elapsed);
    breath.store(.29f*ramp(3,6,s.speed)+tired*.53f+f.distress*.32f+waking*.79f,std::memory_order_relaxed);
    distress.store(max(f.distress,tired*.39f),std::memory_order_relaxed);
    night.store(1.f-ramp(-.06f,.16f,sin((f.hour-6)*tau/24)),std::memory_order_relaxed);
    float pace=abs(s.drive.speed);
    float ratio=pace<4.7f?1.f:pace<8.7f?.668f:.485f;
    float revs=min(5200.f,820.f+pace*ratio*591.f+abs(s.moveAxis.y)*617.f);
    int engine=s.save.seat;
    bool electric=engine==2||engine==3;
    if(engine>=4)revs*=engine==4?.816f:engine==5?1.04f:engine==6?.947f:1.112f;
    float pulses=engine==1||engine==4||engine==5?2.f:3.f; // four or six cylinders, four-stroke
    seat.store(s.save.seat,std::memory_order_relaxed);
    motor.store(s.driving()?(electric?.65f:1.f):0.f,std::memory_order_relaxed);
    rev.store(electric?(105.f+pace*24.f):revs*pulses/60.f,std::memory_order_relaxed);
    road.store(s.driving()?sat(pace*.079f):0.f,std::memory_order_relaxed);
    local.store(s.inWater?1.f:0.f,std::memory_order_relaxed);
}
void Mixer::mix(float* samples,int count){
    unsigned head=in.load(std::memory_order_acquire);
    unsigned tail=out.load(std::memory_order_relaxed);
    while(head!=tail)dispatch(commands[tail++%commands.size()]);
    out.store(tail,std::memory_order_release);
    Env target={surf.load(),woods.load(),rain.load(),fire.load(),breath.load(),distress.load(),local.load(),night.load(),wind.load(),motor.load(),rev.load(),road.load(),plant.load(),hoist.load(),door.load()};
    // Preserve this powertrain through its release envelope when the driver gets out.
    int current=seat.load(std::memory_order_relaxed);
    if(current>=0)lastSeat=current;
    float k=min(.12f,count*dt*3.2f);
    low(env.surf,target.surf,k);low(env.woods,target.woods,k);low(env.rain,target.rain,k);low(env.wind,target.wind,k);
    low(env.fire,target.fire,k);low(env.breath,target.breath,k);low(env.distress,target.distress,k);
    low(env.night,target.night,k);low(env.local,target.local,k);
    low(env.road,target.road,k);
    low(env.plant,target.plant,k);
    for(int i=0;i<count;i++){
        master=min(1.f,master+dt*.77f);timeline+=dt;
        if(timeline>4096.)timeline-=4096.;
        float time=float(timeline);
        cricketPhase+=25134.f*dt;
        if(cricketPhase>=tau)cricketPhase-=tau;
        float left=0,right=0;
        float swell=.54f+.246f*sin(time*1.09f+.78f*sin(time*.27f))+.106f*sin(time*2.13f)+.114f*sin(time*.41f);
        float breathMod=.5f+.5f*sin(time*3.47f+.54f*sin(time*.82f));
        float windMod=.65f+.175f*sin(time*.74f)+.074f*sin(time*1.66f);
        float rough=noise();
        spark-=dt;
        if(spark<=0){
            spark=.009f+.119f*square(noise());crackle=env.fire*(.05f+.113f*noise());
        }
        crackle*=.981f;
        for(int channel=0;channel<2;channel++){
            float n=noise();
            float* v=filtered[channel];
            float rumble=low(v[0],n+.64f*rough,.009f);
            float middle=low(v[1],n,.052f);
            float upper=low(v[2],n,.46f);
            float sea=env.surf*((.45f+.394f*swell)*rumble+(.049f+.18f*swell)*middle+.088f*upper*swell*swell);
            float breeze=env.wind*windMod*(rumble*.53f+(middle-rumble)*.098f);
            float leaves=env.woods*windMod*(middle*.062f+upper*.015f);
            float rainNoise=env.rain*(.143f*middle+.074f*upper+.039f*n);
            float air=env.breath*breathMod*breathMod*(.091f*upper+.22f*middle);
            float pops=env.fire*(.21f*rumble+.074f*middle)+crackle*n;
            float total=sea+breeze+leaves+rainNoise+air+pops;
            total+=env.local*(.096f*upper+.16f*middle)*(.6f+.4f*sin(time*3.91f));
            if(channel)right=total;else left=total;
        }
        low(env.motor,target.motor,min(1.f,dt*9.5f));
        low(env.rev,target.rev,min(1.f,dt*11.5f));
        if(env.motor>.001f){
            motorPhase+=dt*tau*abs(env.rev)*(1+.0038f*sin(time*16.24f));
            if(motorPhase>=2*tau)motorPhase-=2*tau;
            float phase=motorPhase;
            float pulses=.082f*sin(phase)+.054f*sin(2*phase+.3f)+.031f*sin(3*phase+.59f)
                         +.018f*sin(5*phase)+.035f*sin(.5f*phase);
            float exhaust=env.motor*(pulses*(.55f+sat(env.rev/250.f))+.21f*filtered[0][0]);
            if(lastSeat==2||lastSeat==3){
                float spin=sin(phase)+.293f*sin(phase*2.0f)+.13f*sin(phase*5.f);
                float glide=sin(phase*.5f+.71f*sin(time*3.6f));
                exhaust=env.motor*((.023f+.073f*env.road)*spin+.041f*glide);
                if(lastSeat==3)exhaust+=env.motor*.041f*sin(phase*1.5f+.31f*sin(time*9.2f));
            }
            left+=exhaust+env.road*filtered[0][1]*.305f;
            right+=exhaust*.965f+env.road*filtered[1][1]*.305f;
        }
        low(env.door,target.door,min(1.f,dt*14.f));
        low(env.hoist,target.hoist,min(1.f,dt*12.f));
        if(env.plant>.002f||env.hoist>.002f||env.door>.002f){
            hoistPhase+=tau*dt*(34.f+57.f*env.hoist);
            fanPhase+=tau*dt*(49.92f+.126f*sin(time*1.7f));
            if(hoistPhase>tau)hoistPhase-=tau;
            if(fanPhase>tau)fanPhase-=tau;
            float hum=env.plant*(.008f*sin(fanPhase)+.007f*sin(2.f*fanPhase+.529f)
                       +.062f*filtered[0][0]+.013f*filtered[0][1]);
            float motion=env.hoist*(.033f*sin(hoistPhase)+.017f*sin(hoistPhase*3.f+.15f)
                         +.007f*sin(hoistPhase*9.f)+.127f*filtered[1][0]);
            float slide=env.door*(.113f*filtered[0][1]+.016f*sin(5.f*fanPhase)+.038f*filtered[1][2]);
            left+=hum+motion+slide;
            right+=hum*.848f+.86f*motion+slide+.079f*filtered[1][0]*env.plant;
        }
        if(env.distress>.065f){
            float phase=fract(time*1.34f);
            float pulse=exp(-phase*31.f)+.56f*exp(-abs(phase-.22f)*56.f);
            float beat=sin(tau*phase*52.f)*.20f*pulse*env.distress;
            left+=beat;right+=beat;
        }
        birdAt-=dt;birdTime+=dt;
        if(birdAt<=0.f){
            birdAt=1.7f+5.4f*square(noise());birdTime=0;birdPitch=1.f+.24f*noise();birdPan=.83f*noise();
            call=env.surf>.76f&&noise()>.03f?1:0;
        }
        if(birdTime<1.74f){
            float p=birdTime*birdPitch;
            float chirp=0;
            if(call==0){
                float t=fract(p*4.91f);
                float envelope=square(max(0.f,sin(4.72f*t)))*exp(-1.32f*p);
                chirp=sin((2380.f+490.f*t-5.f*floor(p*4.91f))*tau*t/4.91f)*envelope*.045f*(.23f+env.woods);
            }else{
                float t=fract(p*1.23f);
                float wave=sin(47.f*t);
                float phase=tau*672.f*t+sin(4.f*t)*164.f+.74f*wave;
                chirp=(sin(phase)+.45f*sin(phase*2.03f))*.031f*square(max(0.f,sin(t*3.92f)))*exp(-.99f*p)*env.surf;
            }
            chirp*=(1.f-env.night)*(1.f-env.rain)*(1.f-env.plant);
            left+=chirp*(1-birdPan);right+=chirp*(1+birdPan);
        }
        float cricket=env.night*env.woods*.010f*max(0.f,sin(13.f*time))*max(0.f,sin(76.f*time))*sin(cricketPhase);
        left+=cricket;right+=cricket*.67f;
        for(auto& v:voices){
            if(v.age>=.971f)continue;
            float t=v.age;
            v.age+=dt*v.pitch;
            float hit=min(1.f,t*470.f)*exp(-t*22.f);
            float rasp=min(1.f,t*81.f)*exp(-t*12.f);
            float a=0;
            switch(v.sound){
            case StepSand:case StepDirt:case StepPlank:case StepWater:case Landing:{
                float wet=v.sound==StepWater;
                float wood=v.sound==StepPlank;
                float leaf=v.sound==StepDirt;
                a=(sin(tau*t*(89.f-36.f*t))*.125f+filtered[0][1]*.48f)*hit;
                a+=rough*(.082f+.15f*leaf+.18f*wet)*rasp*(.76f+.23f*sin(t*148.f));
                if(wet)a+=sin(tau*t*(635.f+1250.f*t))*.059f*rasp;
                if(wood)a+=sin(tau*t*176.f)*.135f*hit+sin(tau*t*362.f)*.055f*rasp;
                if(v.sound==Landing)a*=1.52f;
                break;
            }
            case StepMetal:
                a=(.178f*sin(tau*t*107.f)+.35f*filtered[0][1]+rough*.059f)*hit;
                a+=(.051f*sin(tau*t*444.f)+.034f*sin(tau*t*728.f)+.017f*sin(tau*t*1207.f))*rasp;
                break;
            case Satchel:case Take:
                a=filtered[0][2]*.33f*rasp;
                if(v.sound==Satchel)a+=rough*(.058f+.025f*sin(t*1401.f))*exp(-square((t-.16f)/.12f));
                break;
            case Drink:case Chew:{
                float u=fract(t*4.9f);
                a=(v.sound==Drink?sin(u*tau*(59.f+51.f*u))*.093f:rough*.15f)*exp(-u*7)*min(1.f,u*42.f)*exp(-t*2.36f);
                break;
            }
            case TyreBump:
                a=(sin(t*327.f)*.3f+filtered[0][2]*.38f)*hit;break;
            case EngineStart:case DoorLatch:{
                float snap=max(0.f,t-.063f);
                a=rough*.139f*hit+exp(-snap*23.f)*min(1.f,snap*281.f)*
                    (.21f*sin(snap*504.f)+.106f*sin(snap*977.f)+filtered[0][1]*.29f);
                if(v.sound==EngineStart)
                    a+=.095f*sin(tau*(t*30.f+t*t*29.f))*(.63f+.24f*sin(t*61.f))*exp(-t*2.3f);
                break;
            }
            case Match:a=rough*.17f*hit+filtered[0][1]*.43f*exp(-square((t-.16f)/.15f));break;
            case Chime:a=sin(t*4523.f)*.056f*rasp+rough*hit*.074f;break;
            case Exhale:a=filtered[0][1]*.22f*exp(-square((t-.178f)/.163f));break;
            }
            left+=a*(1-v.panning);right+=a*(1+v.panning);
        }
        float echoL=decay[(sample+delay-2557)%delay],echoR=decay[(sample+delay-3583)%delay];
        decay[sample]=(.5f*(left+right)+.24f*echoL+.31f*echoR)*env.plant;
        sample=(sample+1)%delay;
        left+=.262f*echoL;right+=.276f*echoR;
        samples[i*2]=clamp(left*master,-.89f,.89f);
        samples[i*2+1]=clamp(right*master,-.89f,.89f);
    }
}
} // namespace isle
