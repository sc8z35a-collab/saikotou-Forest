#include "dragon.hpp"
namespace isle::yard {
void Dragon::neck(){
    // Lay overlapping metal scales over the curved chine. Keep the throat
    // smooth and leave each row's lower lip catching the sky.
    auto mid=[](float u){return vec3(0,1.223f+5.911f*u,7.143f+.476f*sin(4.834f*u)-.18f*u);};
    auto rad=[](float u){return 1.14f-.326f*u+.171f*exp(-u*u*57.f);};
    auto at=[&](float u,float a,float r){
        return mid(u)+vec3(sin(a)*(rad(u)+r),0,cos(a)*(rad(u)*1.091f+r));
    };
    auto normal=[](float a){return vec3(sin(a),0,cos(a));};
    vector<vec4> body;
    for(int i=0;i<=16;i++)body.emplace_back(mid(i/16.f),rad(i/16.f));
    curl(body,X,Emboss,gold,2,29,{1.f,1.078f});
    for(int j=0;j<17;j++)for(int k=-8;k<=8;k++){
        float u=j/17.f;
        float a=(k+.5f*(j%2))*.326f;
        if(abs(a)<.67f)continue;
        uint32_t start=uint32_t(out->vertices.size());
        for(int i=0;i<=4;i++)for(int l=0;l<4;l++){
            float f=(i-2)*.5f,g=l/3.f;
            float b=a+.184f*f,v=u+.084f*g-.021f*(1-f*f);
            vec3 n=safe(normal(b)+.32f*f*normal(b+pi*.5f)+up*(g*.34f-.315f));
            vec3 p=at(v,b,.044f+.055f*(1.f-g)-.028f*f*f);
            out->put(origin+p,n,{v*7,b*2},Emboss,
                gold*(.799f+.14f*g+.128f*fract(7.65f*k+j*.344f)));
            if(i&&l){auto id=start+i*4+l;out->face(id-5,id-1,id,id-4);}
        }
    }
    for(int j=0;j<8;j++){
        for(int a=-6;a<6;a++)for(int k=0;k<5;k++){
            auto q=[&](int i,int l){
                vec3 p=at((j+.213f*l)/8.f,i*.127f,.067f+.112f*sin(l*.617f));
                p.y+=.004f*i*i;
                return p;
            };
            face(q(a,k),q(a+1,k),q(a+1,k+1),q(a,k+1),Gilt,lightGold,
                 safe(normal((a+.5f)*.127f)-up*(.392f*cos(.618f*(k+.5f)))));
        }
    }
    for(float s:signs){
        for(int i=0;i<13;i++){
            float u=(i+.24f)/13;
            float a=s*(pi-.309f);
            float length=.953f+.74f*u+.379f*sin(pi*u);
            vec3 p=at(u,a,-.167f);
            vec3 d=vec3(s*.147f,sin(u*5.f)*.054f,-1);
            curl({vec4(p,.209f),vec4(p+d*.449f,.168f),vec4(p+d*(length*.743f)+up*.103f,.089f),
                vec4(p+d*length+up*.081f,.003f)},X,Sapphire,violet,4,8,{.859f,1.037f});
        }
        for(int j=0;j<6;++j)for(int k=0;k<2;k++){
            float u=(j+.446f+.492f*k)/6.f;
            float a=s*(1.026f+.655f*k+.123f*sin(j*.77f));
            jewel(at(u,a,.114f),normal(a),.202f-.047f*u,enamelBlue);
        }
        vector<vec4> rope;
        for(int j=0;j<20;j++)rope.emplace_back(at(j/19.f,s*.736f,.103f),.031f);
        curl(rope,X,Gilt,lightGold,2,7);
    }
}
void Dragon::head(){
    // Separate brow, upper jaw, hollow mouth and chin. A faceted pearl
    // is physically enclosed by the front teeth in the open mouth.
    vec3 eye(.918f,8.184f,7.556f);
    curl({{0,7.785f,5.314f,.069f},{0,7.81f,5.886f,.87f},{0,7.781f,6.62f,1.211f},
        {0,7.895f,7.359f,1.146f},{0,7.998f,8.14f,.782f},{0,7.961f,9.327f,.66f},
        {0,8.005f,9.696f,.739f},{0,7.863f,10.057f,.463f},{0,7.834f,10.162f,.062f}},
        X,Gilt,gold,7,29,{1,.845f});
    curl({{0,7.32f,6.004f,.23f},{0,7.217f,6.93f,1.124f},{0,7.381f,7.975f,.814f},
        {0,7.466f,9.103f,.84f},{0,7.541f,9.782f,.932f},{0,7.597f,10.233f,.091f}},
        X,Gilt,gold,5,22,{1,.344f});
    curl({{0,7.042f,6.493f,.64f},{0,6.957f,7.286f,1.033f},{0,6.729f,8.088f,.797f},
        {0,6.513f,9.199f,.667f},{0,6.312f,9.737f,.752f},{0,6.304f,10.114f,.07f}},
        X,Gilt,gold,6,24,{1,.452f});
    curl({{0,7.078f,7.008f,.66f},{0,7.041f,7.642f,.809f},
        {0,6.917f,8.143f,.627f},{0,6.848f,8.97f,.17f}},X,Leather,{.217f,.039f,.034f},5,14,{1,.391f});
    curl({{0,7.289f,7.596f,.319f},{0,7.355f,8.183f,.661f},
        {0,7.429f,9.223f,.702f},{0,7.394f,9.949f,.297f}},X,Leather,smoked*.639f,4,14,{1,.212f});
    jewel({0,6.971f,9.507f},Z,.423f,{1.014f,1.07f,1.112f},true);
    for(int k=-4;k<=4;k++){
        float f=k/4.f;
        vec3 p(f*.56f,6.435f,9.918f-.172f*f*f);
        curl({vec4(p,.093f),vec4(p+vec3(.031f,-.294f,.029f),.106f),
            vec4(p+vec3(.032f,-.499f+.116f*f*f,-.183f),.019f)},Z,Gilt,lightGold,3,9);
        p+=vec3(0,1.169f,.119f);
        curl({vec4(p,.095f),vec4(p+vec3(.015f,-.202f,.072f),.083f),
            vec4(p+vec3(-.008f,-.294f,-.015f),.016f)},Z,Gilt,lightGold,3,8);
    }
    for(float s:signs){
        vec3 n=vec3(s,0,0);
        // Swept antlers with their own forward tines and an inlaid ear.
        curl({{s*.619f,8.345f,6.716f,.368f},{s*.991f,8.967f,6.194f,.221f},
            {s*1.193f,9.568f,5.263f,.126f},{s*1.27f,10.06f,4.924f,.006f}},n,Gilt,lightGold,8,12);
        curl({{s*.94f,8.767f,6.384f,.194f},{s*1.014f,9.242f,6.351f,.117f},
            {s*1.029f,9.55f,6.47f,.006f}},n,Gilt,gold,6,10);
        curl({{s*.917f,8.154f,6.631f,.423f},{s*1.247f,8.599f,6.117f,.48f},
            {s*1.619f,8.706f,5.184f,.39f},{s*1.825f,9.171f,4.676f,.012f}},up,Gilt,gold,8,14,{1,.638f});
        for(int j=0;j<5;j++)
            curl({{s*1.142f,8.554f-.113f*j,6.224f,.123f},
                {s*1.582f,8.472f-.124f*j,5.527f+.043f*j,.104f},
                {s*1.826f,9.129f-.233f*j,4.681f+.165f*j,.009f}},up,Gilt,lightGold,5,9);
        // Fan-shaped cheek plates and a second layer of narrow ridges.
        for(int j=0;j<11;j++){
            float u=j/10.f;
            vec3 p(s*1.032f,6.866f+u*1.39f,6.986f+.291f*sin(pi*u));
            vec3 q(s*(1.42f+.363f*sin(pi*u)),p.y+.104f,6.001f);
            vec3 r(s*(1.41f+.454f*sin(pi*u)),6.221f+u*2.33f,5.148f-.427f*sin(pi*u));
            curl({vec4(p,.089f),vec4(q,.221f),vec4(r,.007f)},n,Gilt,j%2?gold:antique,5,8,{.69f,1.18f});
            curl({vec4(p,.011f),vec4(q+n*.129f,.06f),vec4(r,.002f)},n,Gilt,lightGold,4,6);
        }
        for(int j=0;j<4;j++){
            float z=8.171f+j*.287f;
            curl({{.449f*s,8.392f,z,.071f},{.677f*s,8.026f,z-.158f,.088f},
                {.793f*s,7.747f,z-.421f,.016f}},n,Gilt,lightGold,4,8);
        }
        vec3 snout(s*.42f,8.272f,9.795f);
        sphere(snout,{.376f,.433f,.38f},Gilt,gold,21,14);
        vec3 nostril=safe(n+Z*.852f+up*.061f);
        vec3 hole=snout+nostril*.346f;
        line(hole-nostril*.053f,hole+nostril*.019f,.148f,Leather,smoked*.37f,17,true);
        ring(hole,nostril,.158f,.046f,Gilt,lightGold,19,8);
        // More than one catch light, but no artificial emission in daylight.
        vec3 o=vec3(s,1,1)*eye,view=safe(n+Z*.69f-up*.094f);
        sphere(o,{.297f,.33f,.396f},Gilt,antique,19,13);
        sphere(o+view*.143f,vec3(.255f),Gilt,{1.18f,.77f,.213f},19,13);
        sphere(o+view*.286f,vec3(.189f),Sapphire,{.034f,.035f,.052f},21,14);
        sphere(o+view*.457f+up*.057f,vec3(.044f),Opal,cream,12,7);
        curl({{s*.614f,8.227f,8.137f,.074f},{s*.974f,8.561f,7.738f,.221f},
             {s*1.284f,8.548f,7.346f,.19f},{s*1.298f,8.518f,6.757f,.009f}},up,Gilt,lightGold,6,11);
        for(int j=0;j<3;j++)
            curl({{s*.629f,7.876f-.084f*j,8.142f,.066f},{s*1.132f,7.83f-.132f*j,7.597f,.102f},
                 {s*(1.321f+j*.078f),8.246f-.216f*j,6.671f-.349f*j,.012f}},up,Gilt,gold,5,9);
        for(float z:{8.083f,9.132f}){
            vec3 fang(.646f*s,7.362f,z);
            curl({vec4(fang,.116f),vec4(fang-up*.216f,.084f),
                  vec4(fang-up*(z>9?.474f:.316f)-Z*.114f,.001f)},n,Gilt,lightGold,5,11);
        }
        // Long whisker spirals sweep clear of the eyes and muzzle.
        curl({{s*.651f,7.709f,9.01f,.061f},{s*1.211f,7.894f,9.147f,.091f},
              {s*1.377f,7.785f,8.354f,.053f},{s*1.743f,7.437f,7.081f,.067f},
              {s*2.069f,7.46f,6.441f,.054f},{s*2.313f,7.757f,6.152f,.007f}},up,Gilt,lightGold,6,11);
        for(int j=0;j<4;j++){
            vec3 a(.722f*s,6.723f-.053f*j,8.644f+.268f*j);
            curl({vec4(a,.021f),vec4(a+vec3(.113f*s,-.121f,-.309f),.093f),
                vec4(a+vec3(.072f*s,-.23f,-.577f),.008f)},n,Gilt,gold,4,8);
        }
    }
    for(int i=0;i<4;i++){
        vec3 p(0,8.637f,7.86f-.459f*i);
        curl({vec4(p,.251f),vec4(p+up*.269f,.139f),vec4(p+up*(.469f+.139f*i)-Z*.253f,.008f)},X,Gilt,lightGold,5,10);
    }
}
} // namespace isle::yard
