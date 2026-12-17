#include "yacht.hpp"

namespace isle::yard {
namespace {
constexpr vec3 tanLeather(.652f,.368f,.173f),reed(.643f,.574f,.434f),aqua(.07f,.342f,.439f);
}
void MotorYacht::bulkhead(float y,float z,float w,float x,float gap){
    for(float s:signs){
        float edge=x+s*.5f*gap;
        float width=w-s*edge;
        if(width<.01f)continue;
        float center=(edge+s*w)*.5f;
        vec3 p(center,y+1.30f,z);
        box(p,{width,2.60f,.132f},Oak,walnut,true);
        for(float side:signs){
            box(p+Z*(.071f*side),{width-.048f,2.408f,.023f},Linen,cream);
            box(p+Z*(.091f*side)-up*1.204f,{width,.159f,.046f},Oak,walnut);
        }
        box({edge,y+1.152f,z},{.088f,2.31f,.238f},Copper,bronze);
        box({edge+s*.149f,y+1.256f,z-.091f},{.113f,.171f,.027f},Titanium,steel);
        box({edge+s*.149f,y+1.267f,z-.109f},{.068f,.063f,.016f},Gel,porcelain);
    }
    box({x,y+2.458f,z},{gap+.013f,.307f,.153f},Oak,walnut,true);
    box({x,y+2.301f,z},{gap+.081f,.037f,.202f},Copper,bronze);
}
void MotorYacht::sofa(vec3 p,float l,vec3 back,vec3 color){
    vec3 n=abs(back),along=vec3(n.z,0,n.x);
    auto dim=[&](float w,float h,float d){return along*w+up*h+n*d;};
    barrier(p+up*.437f,dim(l,.864f,.897f));
    soft(p+up*.142f,dim(l-.063f,.284f,.891f),.084f,Oak,walnut);
    box(p+up*.114f-back*.454f,dim(l-.236f,.013f,.018f),Warm,amber);
    soft(p+up*.643f+back*.348f,dim(l,.727f,.207f),.089f,Leather,color);
    for(float s:signs)soft(p+along*((l*.5f-.099f)*s)+up*.437f,dim(.201f,.588f,.904f),.081f,Leather,color);
    int nPillows=max(1,int(round((l-.324f)/.823f)));
    float section=(l-.406f)/nPillows;
    for(int j=0;j<nPillows;++j){
        vec3 seat=p+along*((j+.5f-.5f*nPillows)*section);
        cushion(seat+up*.389f-back*.101f,dim(section-.016f,.204f,.716f),color,.075f);
        cushion(seat+up*.736f+back*.214f,dim(section-.019f,.502f,.189f),color*.984f,.079f);
        if(j==0||j==nPillows-1){
            mat3 rot=mat3(rotate(mat4(1),j?.17f:-.217f,back));
            soft(seat+up*.681f+back*.009f,dim(.408f,.414f,.17f),.072f,Linen,j?aqua:reed,false,2,rot);
        }
    }
}
void MotorYacht::table(vec3 p,float w,float d,float height,int tile,vec3 color){
    barrier(p+up*height*.5f,{w,height,d});
    for(float s:signs){
        vec3 q=p+(w>d?X*w:Z*d)*(.29f*s);
        line(q,q+up*height,.063f,Chrome,chrome,12);
        line(q,q+up*.035f,.138f,Chrome,steel,16,true);
    }
    soft(p+up*(height-.048f),{w,.096f,d},.041f,tile,color);
    soft(p+up*(height-.084f),{w+.007f,.014f,d+.007f},.006f,Copper,bronze);
    if(height>.65f)for(float s:signs){
        vec3 q=p+(w>d?X*w:Z*d)*(.314f*s)+up*height;
        line(q,q+up*.021f,.131f,Gel,cream,18,true);
        ring(q+up*.022f,up,.126f,.007f,Gel,porcelain,18);
        vec3 glass=q+(w>d?Z:X)*.149f+(w>d?X:Z)*.136f;
        line(glass,glass+up*.009f,.049f,Chrome,steel,12,true);
        line(glass,glass+up*.114f,.006f,Chrome,chrome);
        sphere(glass+up*.144f,{.041f,.068f,.041f},Gel,porcelain,10,6);
        line(q-X*.181f-Z*.079f,q-X*.181f+Z*.091f,.008f,Chrome,chrome,5,true);
    }
}
void MotorYacht::cabinets(vec3 p,float l,float height,vec3 direction,vec3 tone,bool marble){
    vec3 n=abs(direction),along=vec3(n.z,0,n.x);
    auto dim=[&](float w,float h,float d){return along*w+up*h+n*d;};
    box(p+up*(height*.5f),dim(l,height,.526f),Oak,walnut,true);
    int count=max(1,int(round(l/.579f)));
    float step=l/count;
    for(int j=0;j<count;j++){
        vec3 q=p+direction*.273f+along*(step*(j+.5f-count*.5f));
        box(q+up*(height*.514f),dim(step-.022f,height-.059f,.036f),Oak,tone);
        box(q+up*(height*.893f)+direction*.037f,dim(step*.69f,.031f,.031f),Copper,bronze);
        if(height>1.8f)box(q+up*(height*.53f)+direction*.041f,dim(.024f,.398f,.043f),Chrome,chrome);
    }
    soft(p+up*height,dim(l+.039f,.068f,.629f),.026f,marble?StoneTop:Oak,marble?cream:ash);
    line(p+direction*.30f+up*.066f-along*(l*.485f),p+direction*.30f+up*.066f+along*(l*.485f),.008f,Warm,amber,4);
}
void MotorYacht::engineRoom(){
    float y=aftDeck;
    // Two serviceable marine diesels flank a full height centre aisle.
    box({0,y+.009f,5.814f},{2.56f,.019f,5.29f},Vent,storm);
    for(float s:signs){
        vec3 engine(1.567f*s,y,5.06f);
        soft(engine+up*.197f,{1.031f,.37f,3.051f},.106f,Titanium,ink,true);
        soft(engine+up*.75f,{.895f,.928f,2.521f},.076f,Gel,porcelain,true);
        box(engine+up*.852f,{.947f,.141f,2.56f},Satin,aqua);
        for(int j=0;j<6;j++){
            vec3 head=engine+up*1.184f+Z*((j-2.5f)*.399f);
            soft(head,{.865f,.24f,.36f},.071f,Satin,steel);
            strip(head+up*.15f-X*(s*.136f),head+up*.15f+X*(s*.196f),.028f,.188f,Vent,storm);
            for(float t:signs){
                vec3 from=head+X*(t*.328f);
                line(from,from+X*(t*.13f)+up*.327f,.058f,Chrome,chrome);
                line(from+X*(t*.13f)+up*.327f,from+up*.462f,.054f);
            }
        }
        for(float t:signs)line(engine+vec3(.326f*t,1.657f,-1.19f),engine+vec3(.326f*t,1.657f,1.933f),
                                .088f,Titanium,steel,12,true);
        vec3 front=engine+up*.744f-Z*1.347f;
        line(front,front+Z*.132f,.386f,Vent,ink,25,true);
        ring(front,-Z,.371f,.024f,Chrome,chrome);
        for(float r:{.166f,.242f})ring(front-Z*.004f,-Z,r,.009f,Satin,steel);
        for(int i=0;i<9;i++){
            float a=tau*i/9;
            line(front-Z*.024f,front+vec3(.329f*cos(a),.329f*sin(a),-.024f),.012f,Satin,steel,4);
        }
        cabinets({s*3.85f,y,7.628f},1.913f,1.35f,-X*s,storm);
        soft({s*2.45f,y+1.14f,8.438f},{1.058f,1.836f,.295f},.076f,Satin,steel,true);
        monitor({2.45f*s,y+1.632f,8.263f},.796f,.422f,.01f);
        for(int i=0;i<7;i++){
            vec3 q(2.45f*s+(i-3)*.11f,y+1.228f,8.256f);
            line(q,q-Z*.042f,.032f,i==0?Marker:Chrome,i==0?amber:storm,8,true);
        }
        for(int i=0;i<3;i++)line({s*(1.89f-i*.134f),y+2.31f,2.87f},{s*(1.89f-i*.134f),y+2.31f,8.78f},
                                 .045f,i==1?Satin:Chrome,i==1?blue:steel,8);
    }
    fixture({0,y+2.501f,5.698f},.307f,3.244f,true);
    bulkhead(y,8.85f,4.409f,0,1.91f);
}
void MotorYacht::staterooms(){
    float y=aftDeck;
    for(float z:{12.71f,15.735f,26.692f,31.104f})bulkhead(y,z,4.449f,-.676f,1.784f);
    for(float s:signs){
        for(float z:{10.831f,14.279f,24.288f,28.921f}){
            // Separate cabins open off the longitudinal companionway.
            float x=s<0?-1.661f:.35f;
            float half=z>25?2.16f:1.755f;
            float g=.67f;
            float door=z>25?z-.566f:z-.372f;
            for(float d:signs){
                float a=door+d*g,b=z+half*d;
                if(z<16.f&&d>0)b=min(b,15.734f);
                box({x,y+1.3f,(a+b)*.5f},{.141f,2.611f,abs(a-b)},Oak,walnut,true);
                box({x,y+1.132f,a},{.187f,2.264f,.069f},Copper,bronze);
            }
            box({x,y+2.429f,door},{.162f,.34f,2*g},Oak,walnut,true);
            float bx=s*(s<0?3.16f:2.976f);
            if(z<16.f||z>25.f){
                berth({bx,y,z+.255f},s<0?1.374f:1.828f,2.155f,walnut,s<0?cream:silk);
                cabinets({bx,y,z-half+.279f},1.768f,.855f,Z,ash);
                for(float d:signs){
                    vec3 light(bx+d*.79f,y+1.376f,z+1.495f);
                    line(light,light+up*.19f,.061f,Warm,amber,12,true);
                    line(light+up*.201f,light+up*.334f,.074f,Copper,bronze,12,true);
                }
            }else{
                // Wet room and laundry, with a basin, taps and a wall mirror.
                cabinets({3.983f*s,y,z},2.634f,.829f,-s*X,cream);
                plate({3.666f*s,y+1.638f,z},Z*1.491f,up*1.022f,Mirror,chrome,-s*X);
                box({3.957f*s,y+1.627f,z},{.548f,1.329f,1.786f},Tile,silk);
                sphere({3.954f*s,y+.95f,z},{.302f,.168f,.411f},Gel,porcelain,18,9);
                line({3.868f*s,y+.87f,z+.372f},{3.868f*s,y+1.176f,z+.372f},.024f);
                line({3.868f*s,y+1.176f,z+.372f},{3.868f*s,y+1.176f,z+.11f},.026f);
                box({2.957f*s,y+.017f,z},{.965f,.034f,1.732f},Carpet,reed);
            }
            fixture({bx,y+2.521f,z},.147f,1.657f);
        }
    }
    cabinets({-4.03f,y,19.081f},5.321f,.998f,X,ash);
    cabinets({3.918f,y,19.111f},5.112f,2.34f,-X,walnut,false);
    for(int j=0;j<3;j++){
        vec3 p(-3.617f,y+1.027f,17.439f+j*1.267f);
        for(int i=0;i<=2;++i)soft(p+up*(.06f+.11f*i),{.293f,.113f,.611f},.047f,Linen,i%2?silk:cream);
    }
    box({0,y+1.287f,35.837f},{7.435f,2.623f,.131f},Oak,walnut,true);
    berth({0,y,34.393f},2.36f,2.476f,walnut,silk);
    for(float s:signs){
        cabinets({s*3.223f,y,33.201f},3.28f,.82f,-s*X,ash);
        plant({s*3.248f,y+.89f,34.21f},.63f);
        fixture({1.89f*s,y+2.497f,33.616f},.115f,2.901f);
    }
    for(int j=0;j<8;j++){
        float z=9.53f+j*2.958f;
        fixture({-.667f,y+2.527f,z},.317f,.329f);
        box({-.623f,y+.005f,z},{1.283f,.012f,2.93f},Carpet,reed);
    }
}
void MotorYacht::lounge(){
    float y=mainDeck;
    // Aft seating under the projecting boat deck.
    for(float s:signs){
        sofa({s*2.673f,y,8.623f},2.459f,s*X,cream);
        table({s*1.724f,y,8.623f},.711f,1.407f,.496f,Teak,ash);
        plant({s*3.547f,y,9.85f},1.38f);
        fixture({s*2.02f,y+2.514f,8.506f},.164f,2.296f);
    }
    sofa({0,y,3.464f},3.891f,-Z,cream);
    table({0,y,5.211f},2.62f,1.127f,.717f,Teak,ash);
    box({-1.454f,y+.012f,13.075f},{3.19f,.024f,4.981f},Carpet,reed);
    sofa({-2.552f,y,13.057f},4.436f,-X,cream);
    sofa({-1.764f,y,15.576f},2.198f,Z,silk);
    table({-1.224f,y,13.013f},1.102f,2.284f,.427f,StoneTop,cream);
    plant({-1.226f,y+.449f,13.444f},.546f);
    for(int i=0;i<3;i++)box({-1.136f,y+.453f+i*.037f,12.473f},{.337f,.036f,.467f},Linen,i%2?blue:walnut);
    cabinets({2.879f,y,12.841f},4.325f,.664f,-X,ash);
    box({3.079f,y+1.604f,12.802f},{.198f,1.887f,3.325f},Oak,walnut);
    box({2.952f,y+1.587f,12.802f},{.102f,1.509f,2.759f},Gel,seal);
    plate({2.899f,y+1.587f,12.802f},Z*2.689f,up*1.427f,Mirror,storm,-X);
    for(float d:signs){
        box({2.87f,y+1.051f,12.826f+d*1.772f},{.315f,.706f,.304f},Leather,ink);
        for(float h:{.941f,1.251f}){
            vec3 p(2.692f,y+h,12.826f+d*1.772f);
            line(p,p+X*.035f,.097f,Vent,ink,15,true);
            ring(p,X,.091f,.007f,Titanium,steel,16);
        }
    }
    // Open galley, a separate island and a full height refrigerator.
    cabinets({-2.846f,y,18.827f},5.362f,.896f,X,ash);
    cabinets({-1.293f,y,18.876f},3.565f,.894f,-X,walnut);
    soft({-2.767f,y+1.135f,21.824f},{.702f,2.247f,.93f},.058f,Titanium,steel,true);
    for(float z:{21.709f,21.889f})line({-2.389f,y+.632f,z},{-2.389f,y+1.79f,z},.02f,Chrome,chrome,7,true);
    box({-2.837f,y+.942f,18.366f},{.564f,.015f,1.081f},Gel,ink);
    for(int j=0;j<4;j++)ring({-2.837f+(j%2-.5f)*.25f,y+.952f,18.366f+(j/2-.5f)*.416f},
                            up,.11f,.006f,Chrome,steel,16);
    box({-2.826f,y+2.22f,18.396f},{.691f,.706f,1.19f},Titanium,steel);
    box({-2.827f,y+1.879f,18.396f},{.74f,.084f,1.282f},Vent,storm);
    fixture({-2.569f,y+1.801f,18.396f},.046f,.997f);
    box({-2.843f,y+.941f,20.113f},{.443f,.016f,.839f},Chrome,steel);
    box({-2.83f,y+.953f,20.13f},{.39f,.018f,.769f},Titanium,storm);
    auto tap=vec3(-3.073f,y+.949f,20.19f);
    line(tap,tap+up*.36f,.028f);
    line(tap+up*.358f,tap+up*.358f+X*.272f,.024f);
    line(tap+up*.358f+X*.272f,tap+up*.276f+X*.272f,.024f);
    for(int i=0;i<3;++i){
        vec3 p(-1.297f,y+2.55f,17.73f+1.128f*i);
        line(p,p-up*.593f,.011f,Titanium,ink);
        out->rod(origin+p-up*.478f,origin+p-up*.727f,.081f,.184f,Copper,bronze,18);
        line(p-up*.73f,p-up*.752f,.169f,Warm,amber,16,true);
    }
    // A clear aisle along x=0 leads into the owner's suite.
    table({1.472f,y,24.42f},1.018f,3.09f,.757f,Oak,ash);
    for(float s:signs)for(int i=0;i<3;i++){
        vec3 p(1.472f+s*.911f,y,23.472f+i*.936f);
        for(float a:signs)for(float b:signs)
            line(p+vec3(a*.206f,0,b*.234f),p+vec3(a*.183f,.47f,b*.19f),.024f,Copper,bronze,5);
        soft(p+up*.456f,{.514f,.135f,.586f},.066f,Leather,tanLeather,true);
        soft(p+up*.771f+s*.239f*X,{.094f,.637f,.587f},.044f,Leather,tanLeather,true);
    }
    cabinets({-2.856f,y,24.592f},3.697f,.93f,X,ash);
    bulkhead(y,26.778f,3.238f,-.554f,1.726f);
    berth({.629f,y,30.684f},2.207f,2.395f,walnut,porcelain);
    cabinets({-2.848f,y,29.027f},3.846f,.874f,X,walnut);
    sofa({2.596f,y,28.211f},1.989f,X,cream);
    for(float s:signs){
        fixture({s*2.171f,y+2.519f,12.925f},.063f,4.853f);
        fixture({s*1.798f,y+2.515f,24.165f},.086f,3.787f);
        fixture({s*1.753f,y+2.512f,29.513f},.099f,4.157f);
        box({s*2.947f,y+2.487f,21.036f},{.075f,.043f,20.519f},Warm,amber);
    }
    // Forward lounge follows the taper of the bow.
    for(float s:signs){
        vec3 p(s*1.588f,y,35.418f);
        soft(p+up*.294f,{1.578f,.579f,3.226f},.15f,Gel,porcelain,true);
        cushion(p+up*.652f,{1.544f,.151f,2.917f},cream);
        cushion(p+up*.789f-Z*1.084f,{1.237f,.133f,.478f},silk);
        line({s*1.464f,y,39.174f},{s*1.464f,y+.296f,39.174f},.195f,Titanium,steel,16,true);
    }
}
void MotorYacht::navigation(){
    float y=pilotDeck;
    for(float s:signs){
        sofa({s*3.511f,y,8.728f},3.796f,s*X,silk);
        table({s*2.02f,y,8.853f},1.085f,2.134f,.717f,Teak,ash);
        fixture({s*1.897f,y+2.517f,11.281f},.112f,3.496f);
    }
    sofa({-2.278f,y,17.167f},5.13f,-X,tanLeather);
    table({-1.374f,y,17.456f},.87f,1.734f,.531f,StoneTop,silk);
    cabinets({-2.581f,y,20.935f},2.074f,1.16f,X,walnut);
    for(float s:signs){
        cabinets({s*2.597f,y,23.452f},2.797f,.832f,-s*X,ash);
        seats({s*1.079f,y,24.523f},1.138f,tanLeather,steel,false);
        fixture({s*1.817f,y+2.514f,24.491f},.078f,3.425f,true);
        fixture({s*2.464f,y+2.513f,17.591f},.072f,6.09f);
    }
    soft({0,y+.424f,25.982f},{5.15f,.861f,.877f},.15f,Oak,walnut,true);
    soft({0,y+.855f,25.962f},{5.276f,.208f,1.157f},.084f,Leather,storm);
    soft({0,y+1.057f,26.107f},{5.188f,.493f,.559f},.087f,Titanium,ink);
    for(int i=-3;i<=3;i++){
        float x=i*.688f;
        monitor({x,y+1.157f,25.73f},.621f,.382f,.263f,i==0?Dial:i%2?Screen:Flight,i%2?ice:jade*1.52f);
        for(int k=0;k<6;k++){
            vec3 key(x+(k-2.5f)*.083f,y+.975f,25.59f);
            box(key,{.063f,.046f,.073f},Rubber,ink);
            box(key+up*.024f,{.041f,.009f,.016f},Marker,k%4==1?ice:amber);
        }
    }
    vec3 hub(-1.082f,y+1.012f,25.381f),axis=safe(vec3(0,.425f,-1));
    line(hub,hub-axis*.378f,.083f,Titanium,ink,16,true);
    ring(hub,axis,.262f,.022f,Leather,tanLeather,32);
    for(int i=0;i<6;++i){
        float a=tau*i/6;
        line(hub,hub+.25f*(cos(a)*X+sin(a)*safe(cross(X,axis))),.016f);
    }
    for(int i=0;i<2;i++){
        vec3 q(-.471f+.13f*i,y+.962f,25.508f);
        line(q,q+up*.211f+Z*.108f,.022f);
        sphere(q+up*.218f+Z*.108f,{.055f,.049f,.087f},Leather,ink);
    }
    for(float s:signs){
        vec3 p(s*1.921f,y+.286f,30.851f);
        soft(p,{1.607f,.588f,2.93f},.126f,Gel,porcelain,true);
        cushion(p+up*.327f,{1.503f,.162f,2.83f},silk);
        box(p+up*.418f+Z*.391f,{1.505f,.038f,.652f},Linen,aqua);
    }
}
void MotorYacht::terrace(){
    float y=sunDeck;
    // Raised spa, with a teak coping and tiled basin.
    vec3 p(0,y,10.514f);
    soft(p+up*.315f,{3.298f,.631f,2.782f},.168f,Gel,porcelain,true,2);
    soft(p+up*.652f,{3.331f,.154f,2.83f},.076f,Teak,ash);
    soft(p+up*.719f,{2.85f,.087f,2.318f},.043f,Tile,aqua);
    plate(p+up*.766f,X*2.657f,Z*2.128f,Pool,{.149f,.714f,.782f},up);
    for(float s:signs){
        for(int i=0;i<3;i++){
            vec3 q=p+vec3(s*(1.82f+.237f*i),.113f*(3-i),0);
            box(q,{.234f,.218f*(3-i),1.732f},Teak,ash,true);
        }
        sofa({s*2.77f,y,13.671f},2.968f,s*X,cream);
        table({s*1.519f,y,13.681f},.669f,1.498f,.487f,Teak,ash);
        sofa({s*2.452f,y,24.447f},3.545f,s*X,cream);
        cushion({s*1.914f,y+.134f,26.891f},{2.186f,.247f,1.016f},cream);
    }
    cabinets({-2.791f,y,18.737f},4.911f,1.049f,X,walnut);
    for(int i=0;i<4;i++){
        vec3 q(-1.728f,y,17.101f+i*1.018f);
        line(q,q+up*.758f,.059f,Chrome,chrome,10,true);
        ring(q+up*.224f,up,.213f,.018f,Chrome,chrome,18);
        line(q+up*.684f,q+up*.81f,.275f,Leather,cream,20,true);
        barrier(q+up*.397f,{.498f,.79f,.498f});
    }
}
} // namespace isle::yard
