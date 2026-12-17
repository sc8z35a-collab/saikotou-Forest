#include "arcade.hpp"
namespace isle::yard {
void Arcade::dress(){
    if(f<=-3){lowerService();return;}
    if(f==-1||f==1){concourse();return;}
    if(f==-2||f<=11){emporium();return;}
    if(f<=14||f==20||f==57){diningHall();return;}
    if(f==15||f==37){powerGarden();return;}
    if(f==16){galleryFloor();return;}
    if(f<=19||f==38){skylineLobby();return;}
    if(f<=22){clinic();return;}
    if(f<37){offices();return;}
    if(f<=55){guestLevel();return;}
    if(f==56){damper();return;}
    lookout();
}
void Arcade::lights(float x,float z,float len,float width,bool cool){
    float ceiling=head;
    box({x,ceiling-.019f,z},{len+.083f,.042f,width+.052f},Titanium,steel);
    box({x,ceiling-.047f,z},{len,.024f,width},cool?Cool:Warm,cool?lamp:mix(amber,lamp,.473f));
}
void Arcade::ceiling(){
    using namespace harukas;
    if(f>=39&&f<=55)return;
    for(float x=f<15?-41.85f:-22.765f;x<east-1.8f;x+=5.013f)for(float z=f<17?-32.1f:-22.f;z<south;z+=4.151f){
        bool in=false;
        for(auto q:shell)if(q.covers({x,z},-.92f))in=true;
        if(!in)continue;
        for(auto cut:cuts)if(cut.covers({x,z},1.717f))in=false;
        if(!in)continue;
        if(f==1&&x>14&&z<0)continue;
        if(f==16&&z<-2)continue;
        lights(x,z,f<0||f<=11?2.733f:1.311f,f>=17?.108f:.212f,f<0||f==21||f==22||(f>=23&&f<=36));
        int i=int(round(x+z+f*2));
        if((i%3)==0)box({x,head-.029f,z+.479f},{1.27f,.051f,.234f},Vent,steel);
        if((i%5)==0){
            line({x+.31f,head,z-.714f},{x+.31f,head-.094f,z-.714f},.047f,Titanium,chrome,7,true);
        }
    }
}
} // namespace isle::yard
