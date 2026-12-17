#include "launch.hpp"

namespace isle::yard {
// Pearl: twin cockpits, a horseshoe sensor bench and specimen racks.
void Launch::lab(){
    constexpr vec3 white(.895f,.918f,.938f),cobalt(.069f,.243f,.395f);
    for(float s:signs){
        for(int j=0;j<8;j++){
            vec3 p(s*.784f,y+.013f,-4.318f+j*.85f);
            soft(p,{1.537f,.034f,.826f},.017f,Satin,white*.849f);
            box(p+X*(s*.677f)+up*.023f,{.043f,.009f,.743f},Marker,ice);
            for(float d:signs)line(p+vec3(s*.564f,.021f,d*.272f),p+vec3(s*.564f,.026f,d*.272f),
                                     .022f,Titanium,storm,6,true);
        }
        float x=.911f*s;
        seats({x,y,1.794f},.975f,cobalt,white);
        // Inlaid backrest medallion and a row of status indicators. Both
        // are recessed in the angled cover, facing the central airlock.
        vec3 pad(x,y+.99f,1.354f);
        soft(pad,{.488f,.213f,.067f},.032f,Carbon,cobalt);
        ring(pad-Z*.044f,Z,.059f,.009f,Cool,ice,16);
        for(int i=0;i<5;i++){
            vec3 q(x+(i-2)*.064f,y+.681f,1.387f);
            box(q,{.046f,.021f,.022f},i<3?Marker:Rubber,i<3?ice:storm);
        }
        soft({x,y+.465f,2.863f},{1.406f,.915f,.636f},.157f,Gel,white,true,2);
        soft({x,y+.919f,2.79f},{1.524f,.254f,.728f},.112f,Carbon,ink);
        monitor({x,y+1.116f,2.693f},1.008f,.409f,.403f,Flight,ice);
        monitor({x,y+.879f,2.326f},.527f,.213f,.887f,Screen,jade*1.523f);
        vec3 stick(x+s*.393f,y+.756f,2.195f);
        line(stick-up*.43f,stick,.053f,Satin,storm,9,true);
        line(stick,stick+up*.176f-Z*.048f,.041f,Rubber,ink,10,true);
        line(stick+up*.178f-Z*.048f,stick+up*.194f-Z*.05f,.031f,Marker,ice,12,true);
        strip({s*1.238f,roof-.196f,-4.703f},{s*1.238f,roof-.196f,1.311f},.136f,.186f,Gel,white);
        strip({s*1.214f,roof-.272f,-4.682f},{s*1.214f,roof-.272f,1.303f},.023f,.059f,Cool,ice);
    }
    // A scanning instrument stands between the two pilot stations.
    soft({0,y+.84f,2.815f},{.482f,1.193f,.714f},.09f,Satin,white,true);
    monitor({0,y+1.263f,2.401f},.374f,.374f,.237f,Dial,ice);
    for(float s:signs){
        box({s*1.56f,y+1.044f,-1.178f},{.5f,2.101f,.171f},Gel,white,true);
        strip({s*1.351f,y+1.817f,-1.184f},{s*.928f,roof-.215f,-1.184f},.281f,.184f,Carbon,storm,X);
        soft({s*1.399f,y+.436f,-2.873f},{.843f,.81f,2.854f},.091f,Gel,white,true);
        soft({s*1.327f,y+.891f,-2.881f},{.927f,.102f,2.918f},.05f,StoneTop,white);
        for(int i=0;i<4;i++){
            vec3 drawer(s*.954f,y+.481f,-3.862f+.611f*i);
            soft(drawer,{.093f,.538f,.569f},.038f,Satin,i%2?white:steel);
            box(drawer-X*(s*.048f)+up*.152f,{.042f,.047f,.344f},Carbon,storm);
            box(drawer-X*(s*.061f)-up*.136f,{.018f,.031f,.096f},Marker,ice);
        }
    }
    for(int i=0;i<6;i++){
        vec3 p(-1.24f,y+.991f,-3.947f+i*.398f);
        line(p,p+up*.073f,.148f,Chrome,steel,18,true);
        line(p+up*.077f,p+up*.581f,.118f,Gel,i%2?jade:cobalt,17,true);
        line(p+up*.536f,p+up*.598f,.128f,Titanium,storm,15,true);
        ring(p+up*.436f,up,.119f,.011f,Marker,i%2?ice:lamp,15);
        for(int j=0;j<5;j++)line(p+vec3(.119f,.153f+j*.043f,-.067f),p+vec3(.119f,.153f+j*.043f,.01f),.006f,Cool,ice,4);
    }
    // A circular sample carousel, seen edge-on when coming up the steps.
    vec3 carousel(-1.279f,y+.984f,-1.708f);
    line(carousel,carousel+up*.063f,.2f,Titanium,steel,24,true);
    for(int k=0;k<7;k++){
        float a=tau*k/7;
        vec3 p=carousel+vec3(.125f*cos(a),.051f,.125f*sin(a));
        line(p,p+up*.219f,.04f,Gel,vec3(.648f,.784f,.916f),10,true);
        line(p+up*.192f,p+up*.242f,.043f,Rubber,k%3?jade:cobalt,10,true);
    }
    // Articulated sample microscope over a cyan inspection platter.
    vec3 stage(1.212f,y+.947f,-2.583f);
    line(stage,stage+up*.059f,.262f,Titanium,steel,24,true);
    ring(stage+up*.061f,up,.217f,.023f,Cool,ice,24);
    line(stage+X*.236f,stage+X*.236f+up*.7f,.071f,Chrome,steel,12,true);
    line(stage+X*.237f+up*.651f,stage+up*.491f,.072f,Gel,white,12,true);
    line(stage+up*.537f,stage+up*.329f,.081f,Rubber,ink,12,true);
    sphere(stage+up*.124f,{.09f,.074f,.127f},StoneTop,amber*.58f);
    for(float s:signs){
        vec3 ocular=stage+vec3(-.19f,.725f,s*.067f);
        line(stage+up*.493f,ocular,.042f,Satin,storm,10,true);
        line(ocular,ocular+vec3(-.035f,.043f,0),.058f,Carbon,ink,12,true);
    }
    for(int j=0;j<3;j++){
        float z=-3.637f+.361f*j;
        box({1.358f,y+.959f,z},{.589f,.019f,.287f},Carbon,storm);
        for(int k=0;k<5;k++){
            vec3 q(.127f*k+1.116f,y+.981f,z);
            line(q,q+up*.144f,.039f,Satin,steel,9,true);
            line(q+up*.121f,q+up*.154f,.043f,Marker,k==j?amber:jade,10,true);
        }
    }
    // Twin overhead readouts of differing aspect, angled into the aisle.
    for(float s:signs){
        vec3 pivot(s*1.496f,y+1.855f,-2.858f);
        vec3 u=Z*s,n=-X*s;
        box(pivot,{.079f,.609f,1.434f},Rubber,ink);
        plate(pivot+n*.044f,u*1.351f,up*.526f,s<0?Dial:Screen,s<0?ice:jade*1.47f,n);
        line(pivot+up*.29f,pivot+up*.49f,.031f,Chrome,steel);
    }
    soft({0,y+1.209f,-4.652f},{2.933f,2.152f,.225f},.109f,Gel,white,true);
    plate({0,y+1.326f,-4.526f},X*2.604f,up*1.077f,Screen,ice,Z);
    for(int i=0;i<3;i++)ring({(i-1)*.832f,y+.476f,-4.509f},Z,.169f,.038f,Chrome,steel);
    fixture({0,roof-.217f,-.468f},1.498f,.238f,true);
    fixture({0,roof-.221f,-4.232f},1.37f,.147f,true);
}
// Alloy: one pilot within an instrument arch and a utility bay with
// strapped cases, ceiling hoist, exposed looms, cargo net and tool lockers.
void Launch::freighter(){
    constexpr vec3 orange(.971f,.332f,.073f),alum(.494f,.502f,.501f);
    box({0,y+.017f,-.693f},{3.297f,.035f,6.308f},Vent,storm);
    for(float s:signs){
        box({.691f*s,y+.043f,-1.667f},{.079f,.034f,4.253f},Titanium,steel);
        for(int i=0;i<24;i++)box({.69f*s,y+.066f,-3.652f+i*.172f},{.04f,.026f,.091f},Rubber,ink);
        for(int j=0;j<5;j++){
            vec3 p(s*(1.216f+j*.09f),roof-.213f-(j%2)*.069f,0);
            line(p-Z*4.071f,p+Z*1.223f,.043f,Carbon,j==2?orange:storm,8);
            for(int i=0;i<4;i++)line(p-Z*(i*1.222f),p-Z*(i*1.222f+.049f),.061f,Chrome,steel,10,true);
        }
        for(int j=0;j<3;j++){
            vec3 q(1.7f*s,y,-3.406f+j*1.081f);
            strip(q,q+up*1.973f,.147f,.139f,Titanium,steel);
            strip(q+up*1.964f,q+up*2.506f-X*(s*.664f),.149f,.166f,Satin,alum);
            box(q+up*1.864f-X*(s*.074f),{.037f,.169f,.032f},Warm,amber);
        }
        // Instrument arch leaves a clear opening overhead and by the doors.
        vec3 foot(1.326f*s,y,1.103f);
        strip(foot,foot+up*1.923f,.209f,.193f,Titanium,alum);
        barrier(foot+up*.97f,{.218f,1.941f,.218f});
        strip(foot+up*1.875f,foot+up*2.418f-X*(s*.596f),.206f,.216f,Titanium,alum);
        strip(foot+up*.105f-X*(s*.116f),foot+up*1.59f-X*(s*.116f),.042f,.074f,Warm,lum);
        soft({s*.962f,y+.456f,2.291f},{.582f,.797f,1.199f},.078f,Satin,storm,true);
        for(int j=0;j<5;j++){
            vec3 key(s*.968f,y+.884f,1.919f+j*.185f);
            box(key,{.426f,.092f,.124f},Rubber,ink);
            line(key+up*.043f,key+up*.138f-X*(.07f*s),.019f,Chrome,steel,7,true);
            line(key+up*.136f-X*(.139f*s),key+up*.136f,.032f,Satin,j%2?orange:cream,8,true);
        }
    }
    strip({-.758f,y+2.426f,1.103f},{.758f,y+2.426f,1.103f},.189f,.221f,Satin,alum);
    seats({0,y+.055f,1.596f},1.077f,storm,orange);
    // A visible harness frame, cylinder and two shoulder catches on the
    // suspended pilot seat. It can be seen from the side hatch.
    for(float s:signs){
        vec3 a(.269f*s,y+.46f,1.192f);
        line(a,a+up*.921f-Z*.145f,.032f,Chrome,steel,8,true);
        line(a+up*.644f-Z*.102f,a+up*.821f-Z*.133f,.046f,Rubber,ink,8,true);
        box(a+up*.536f-Z*.099f,{.106f,.092f,.086f},Titanium,steel);
    }
    vec3 back(0,y+.949f,1.061f);
    soft(back,{.426f,.517f,.086f},.041f,Carbon,storm);
    for(int j=0;j<5;j++)box(back+vec3(0,.186f-.051f*j,-.045f),{.343f,.02f,.027f},Vent,ink);
    line(back-up*.136f-X*.195f-Z*.061f,back-up*.136f+X*.195f-Z*.061f,.043f,Titanium,steel,12,true);
    soft({0,y+.684f,2.68f},{3.123f,1.263f,.639f},.128f,Carbon,ink,true);
    for(int j=-2;j<=2;j++)monitor({j*.592f,y+1.178f,2.307f},.517f,.457f,.25f,
        j==0?Flight:Dial,j==0?ice:lum);
    vec3 hub(0,y+1.026f,2.132f);
    line(hub,hub+Z*.438f,.047f,Titanium,steel,12,true);
    line(hub-X*.284f,hub+X*.284f,.032f,Chrome,steel);
    for(float s:signs){
        line(hub+X*(s*.282f)-up*.066f,hub+X*(s*.282f)+up*.183f,.04f,Leather,storm,10,true);
        sphere(hub+X*(s*.282f)+up*.187f,{.026f,.028f,.032f},Marker,orange);
    }
    // An overhead rail, carriage and tucked hook.
    box({0,roof-.208f,-1.98f},{.231f,.137f,3.875f},Titanium,steel);
    soft({0,roof-.328f,-3.198f},{.552f,.286f,.619f},.06f,Gel,orange);
    line({0,roof-.463f,-3.159f},{0,roof-.631f,-3.159f},.029f,Chrome,steel);
    ring({0,roof-.706f,-3.157f},Z,.081f,.023f,Chrome,chrome,16);
    for(int i=0;i<3;i++)for(int j=0;j<(i==1?1:2);j++){
        vec3 p(-1.199f,y+.403f+.751f*j,-3.524f+i*.851f);
        soft(p,{.932f,.732f,.792f},.067f,Satin,i==2?alum:orange*.779f,true);
        box(p+X*.474f,{.043f,.504f,.644f},Carbon,storm);
        box(p+X*.501f+up*.114f,{.034f,.137f,.309f},Satin,steel);
        for(float s:signs)box(p+Z*(s*.269f),{.989f,.766f,.07f},Rubber,ink);
    }
    // Ratchet buckles and diamond webbing on the ends of the two
    // transit cases. Leave the aisle between webbing and locker handles.
    for(int j=0;j<2;j++){
        vec3 f(-1.199f,y+.403f+.751f*j,-1.421f);
        for(float s:signs){
            strip(f+vec3(.387f*s,-.315f,0),f+vec3(-.387f*s,.315f,0),.042f,.026f,Rubber,ink);
            line(f+vec3(.388f*s,-.281f,.013f),f+vec3(.388f*s,.281f,.013f),.022f,Chrome,steel);
            box(f+vec3(.341f*s,.224f,.017f),{.089f,.064f,.052f},Titanium,steel);
        }
        box(f+Z*.018f,{.174f,.105f,.037f},Satin,orange);
        box(f+Z*.041f,{.112f,.024f,.02f},Vent,ink);
    }
    // Throw net over the strapped side of the rear cases, with real line
    // segments clipped at the edge, not an alpha plane across the aisle.
    for(float sign:signs)for(int i=-4;i<=5;++i){
        float offset=.32f*i;
        float a=max(-.367f,-.359f-offset),b=min(.367f,.359f-offset);
        if(a>=b)continue;
        vec3 base(-.665f,y+.405f,-3.525f);
        line(base+vec3(0,a+offset,a*sign),base+vec3(0,b+offset,b*sign),.009f,Rubber,ink,4);
    }
    for(int j=0;j<4;j++){
        vec3 p(1.456f,y+1.166f,-3.646f+j*.668f);
        box(p,{.586f,2.244f,.65f},Titanium,alum,true);
        box(p-X*.311f,{.049f,2.152f,.586f},Satin,j==1?orange:storm);
        box(p-X*.336f+up*.774f,{.027f,.288f,.436f},Vent,ink);
        line(p-X*.364f-up*.257f,p-X*.364f+up*.091f,.031f,Chrome,chrome,8,true);
    }
    for(int i=0;i<2;i++){
        vec3 p(.992f,y+2.423f,-2.795f+i*2.476f);
        fixture(p,.155f,1.229f);
    }
    soft({0,y+1.158f,-3.971f},{1.477f,1.984f,.263f},.114f,Titanium,storm,true);
    for(float s:signs)strip({s*.598f,y+.311f,-3.819f},{-s*.598f,y+1.997f,-3.819f},.077f,.036f,Satin,alum);
    ring({0,y+1.236f,-3.734f},Z,.256f,.034f,Gel,orange,24);
    for(float s:signs){
        vec3 rail(.626f*s,y+1.145f,-3.756f);
        box(rail,{.074f,1.619f,.043f},Rubber,ink);
        for(int i=0;i<15;i++){
            vec3 q=rail+vec3(0,i*.106f-.744f,.027f);
            plate(q,vec3(.07f,.036f*s,0),up*.047f,Gel,orange,Z);
        }
        for(int i=0;i<3;i++){
            vec3 a(.859f*s,y+.751f+i*.205f,-3.631f);
            line(a-X*.065f,a+X*.065f,.048f,Chrome,steel,9,true);
        }
    }
    for(int j=0;j<3;j++){
        vec3 light(0,y+2.055f,-3.805f);
        box(light+X*((j-1)*.114f),{.094f,.043f,.029f},Marker,j==0?amber:lum);
    }
}
// Azure: a port-side helm, reading chaise, compact pantry, dining nook and
// transverse double bunk below a skylight. No lab or industrial fitout.
void Launch::cabin(){
    constexpr vec3 white(.937f,.896f,.829f),night(.074f,.14f,.221f),honey(.842f,.56f,.266f);
    floor(-w+.132f,w-.132f,-5.014f,1.07f,y+.035f,.033f,Teak,ash);
    box({0,y+.049f,-1.428f},{1.279f,.021f,3.594f},Carpet,night);
    for(float s:signs){
        box({s*.597f,y+.064f,-1.413f},{.023f,.007f,3.388f},Linen,honey);
        box({s*1.722f,roof-.244f,-1.893f},{.225f,.239f,5.912f},Oak,walnut);
        box({s*1.59f,roof-.253f,-1.893f},{.043f,.044f,5.863f},Warm,amber);
        for(int i=0;i<5;i++){
            vec3 p(1.189f*s,roof-.129f,-4.224f+i*1.027f);
            line(p,p-up*.064f,.119f,Copper,bronze,16,true);
            line(p-up*.063f,p-up*.077f,.088f,Warm,amber,16,true);
        }
    }
    // Asymmetric helm leaves a lounge under the starboard windshield.
    seats({-.792f,y,1.664f},1.07f,white,night,false);
    soft({-.746f,y+.517f,2.847f},{1.799f,1.029f,.694f},.159f,Oak,walnut,true,2);
    soft({-.746f,y+.947f,2.851f},{1.929f,.256f,.871f},.111f,Leather,night);
    monitor({-.766f,y+1.147f,2.557f},1.548f,.467f,.414f,Flight,ice);
    vec3 hub(-.788f,y+1.017f,2.253f);
    line(hub,hub+Z*.301f,.068f,Chrome,chrome,12,true);
    ring(hub,Z,.21f,.028f,Leather,white,32);
    line(hub-X*.216f,hub+X*.216f,.021f,Copper,bronze,10,true);
    line(hub,hub-up*.214f,.021f,Copper,bronze);
    ring(hub-Z*.01f,Z,.088f,.014f,Marker,amber,24);
    soft({1.04f,y+.251f,2.031f},{1.168f,.453f,2.068f},.142f,Oak,walnut,true);
    cushion({1.042f,y+.517f,2.057f},{1.154f,.229f,2.099f},white);
    soft({1.042f,y+.836f,1.123f},{1.167f,.794f,.19f},.092f,Leather,white,true,2);
    cushion({1.062f,y+.786f,1.395f},{.554f,.369f,.191f},night);
    box({1.051f,y+.657f,2.614f},{1.156f,.054f,.52f},Linen,jade);
    // A soft reading light over the chaise, under the starboard
    // coaming. The polished shade follows the curve of the window post.
    vec3 mount(1.643f,y+1.222f,1.47f);
    line(mount,mount+X*.26f,.031f,Copper,bronze,9,true);
    line(mount,mount+up*.201f-X*.139f,.021f,Copper,bronze,10,true);
    vec3 shade=mount+up*.17f-X*.139f;
    line(shade,shade+up*.068f,.102f,Leather,night,17,true);
    line(shade-up*.017f,shade,.091f,Warm,amber,16,true);
    // Pantry with sink, cabinet doors and cups.
    soft({1.513f,y+.463f,-2.227f},{.729f,.851f,2.171f},.095f,Oak,walnut,true);
    soft({1.499f,y+.912f,-2.236f},{.799f,.101f,2.205f},.044f,StoneTop,white);
    for(int i=0;i<4;i++){
        vec3 p(1.13f,y+.46f,-2.971f+i*.512f);
        box(p,{.06f,.773f,.49f},Oak,honey);
        box(p-X*.043f+up*.198f,{.029f,.037f,.371f},Copper,bronze);
    }
    line({1.449f,y+.97f,-2.643f},{1.449f,y+.992f,-2.643f},.261f,Chrome,steel,24,true);
    ring({1.449f,y+.996f,-2.643f},up,.233f,.013f,Chrome,chrome,22);
    line({1.742f,y+.97f,-2.646f},{1.742f,y+1.249f,-2.646f},.019f);
    line({1.742f,y+1.249f,-2.646f},{1.48f,y+1.249f,-2.646f},.021f);
    for(int i=0;i<3;i++){
        vec3 p(1.511f,y+.967f,-1.524f-.194f*i);
        line(p,p+up*.143f,.061f,Gel,cream,14,true);
        ring(p+up*.083f-X*.065f,Z,.036f,.009f,Gel,cream,10);
    }
    plant({1.411f,y+.98f,-3.133f},.564f);
    soft({1.706f,y+1.862f,-2.266f},{.336f,.551f,1.998f},.047f,Oak,walnut);
    for(int i=0;i<3;i++){
        vec3 p(1.524f,y+1.867f,-2.915f+.651f*i);
        soft(p,{.052f,.511f,.619f},.021f,Leather,white);
        box(p-X*.036f-up*.19f,{.025f,.023f,.361f},Copper,bronze);
    }
    box({1.578f,y+1.578f,-2.256f},{.043f,.025f,1.848f},Warm,amber);
    // Spice rack and a short wave radio under the pantry lockers.
    for(int j=0;j<5;j++){
        vec3 q(1.782f,y+.963f,-2.163f+.142f*j);
        line(q,q+up*.209f,.055f,StoneTop,j%2?cream:walnut,10,true);
        line(q+up*.209f,q+up*.243f,.052f,Copper,bronze,10,true);
    }
    box({1.791f,y+1.389f,-1.803f},{.155f,.261f,.806f},Leather,night);
    box({1.708f,y+1.393f,-1.919f},{.019f,.169f,.476f},Vent,ink);
    for(int i=0;i<2;i++){
        vec3 p(1.71f,y+1.391f,-1.515f-i*.106f);
        line(p,p-X*.042f,.039f,Copper,bronze,10,true);
    }
    // Wall banquette and a pedestal table under the side window.
    soft({-1.413f,y+.263f,-1.596f},{.885f,.442f,3.273f},.118f,Oak,walnut,true);
    soft({-1.746f,y+.831f,-1.591f},{.204f,.892f,3.257f},.092f,Leather,night);
    for(int i=0;i<3;i++){
        vec3 q(-1.359f,y+.531f,-2.625f+i*1.059f);
        cushion(q,{.759f,.188f,1.043f},white);
        cushion(q+up*.285f-X*.232f,{.18f,.42f,.81f},i==1?jade:night);
    }
    vec3 table(-.779f,y,-1.437f);
    line(table,table+up*.744f,.071f,Chrome,chrome,13,true);
    line(table+up*.703f,table+up*.772f,.45f,StoneTop,cream,28,true);
    ring(table+up*.744f,up,.449f,.021f,Copper,bronze,28);
    barrier(table+up*.419f,{.853f,.761f,.849f});
    // Tangible signs of a life on board, scaled in metres.
    box(table+up*.782f-Z*.083f,{.252f,.018f,.336f},Leather,night);
    box(table+up*.808f-Z*.081f,{.237f,.036f,.32f},Linen,cream);
    box(table+up*.832f-Z*.083f,{.251f,.012f,.336f},Leather,night);
    box(table+up*.839f-Z*.146f,{.129f,.003f,.024f},Copper,bronze);
    vec3 cup=table+vec3(-.137f,.775f,.227f);
    line(cup,cup+up*.026f,.117f,Gel,cream,16,true);
    line(cup+up*.021f,cup+up*.126f,.062f,Gel,white,14,true);
    line(cup+up*.126f,cup+up*.128f,.054f,Leather,walnut*.51f,14,true);
    ring(cup+up*.082f-X*.067f,Z,.034f,.009f,Gel,cream,10);
    // Books sit above the banquette, clear of the side window.
    box({-1.698f,y+1.379f,-2.29f},{.382f,.057f,1.809f},Oak,honey);
    for(int j=0;j<14;j++){
        float height=.19f+.029f*((j*3)%5);
        vec3 q(-1.672f,y+1.411f+height*.5f,-3.063f+j*.048f);
        box(q,{.203f,height,.043f},Linen,j%4==0?night:j%3==0?white:j%2?jade:walnut);
        box(q+X*.104f+up*.043f,{.004f,.022f,.029f},Copper,bronze);
    }
    berth({-.055f,y+.036f,-4.152f},1.479f,2.691f,walnut,white,true);
    for(int i=0;i<25;i++)box({(i-12)*.129f,y+1.273f,-4.943f},{.072f,2.417f,.086f},Oak,honey);
    plate({0,y+1.485f,-4.879f},X*1.944f,up*.714f,Flight,jade*1.51f,Z);
    for(float s:signs){
        line({s*1.364f,y+1.067f,-4.862f},{s*1.364f,y+1.722f,-4.862f},.029f,Warm,amber);
        box({s*1.626f,y+1.117f,-3.355f},{.459f,2.153f,.155f},Oak,walnut,true);
    }
}
} // namespace isle::yard
