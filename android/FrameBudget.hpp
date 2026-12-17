#pragma once
#include <algorithm>
#include <cmath>

namespace isle {
// Use actual frame intervals (including swap) rather than submission time.
// The display may be limited to 60 Hz by Android's game or battery policy.
struct FrameBudget {
    float ceiling=1,scale=1,mean=0;
    int count=0,cool=0,quality=2;
    bool recovery=false,software=false;
    void clear(){mean=0;count=cool=0;}
    void reset(int width,int height,int maxEdge,bool fast,bool safe,bool sw){
        recovery=safe;software=sw;
        const float pixels=fast?2772.f*1280:2400000.f;
        ceiling=std::min({1.f,float(maxEdge)/std::max(width,height),
                         std::sqrt(pixels/(float(width)*height))});
        if(sw||safe)ceiling=std::min(ceiling,safe?.61f:.76f);
        scale=ceiling;quality=sw||safe?0:2;clear();
    }
    // 2 = moderate, 3 = severe in PowerManager. Never assume a thermal
    // forecast is available, and do not suppress the OS's thermal controls.
    bool update(float dt,int heat){
        if(software||recovery||dt<=0||dt>.35f)return false;
        mean+=std::min(.125f,dt);
        if(++count<30)return false;
        float average=mean/count;count=0;mean=0;
        float previous=scale;
        const float cap=std::min(ceiling,heat>=3?.63f:heat>=2?.82f:1.f);
        scale=std::min(scale,cap);
        if(average>.020f){
            scale=std::max(std::min(cap,.52f),scale-(average>.0335f?.110f:.052f));
            cool=0;
        }else if(average<.0177f){
            // Require sustained headroom to avoid oscillating on a 60 Hz panel.
            if(++cool>=3){scale=std::min(cap,scale+.042f);cool=0;}
        }else cool=0;
        if(heat>=3||(average>.026f&&scale<.67f))quality=1;
        else if(heat<2&&scale>=.78f&&average<.018f)quality=2;
        return scale!=previous;
    }
};
}
