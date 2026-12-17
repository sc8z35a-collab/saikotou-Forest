#include "modern.hpp"
namespace isle::yard {
namespace {
constexpr float f=.45f,g=3.35f,r=6.25f,head1=3.05f,head2=5.92f;
const vec3 blades(.636f,.369f,.229f);
}
void Villa::overlook(){
    // MH-02. A 900 mm structural cantilever to the west and an east
    // terrace under the freestanding photovoltaic pergola.
    box({5.584f,.119f,3.518f},{10.373f,.236f,6.285f},Concrete,graf,true);
    floor(0,11,0,7.2f,f,.242f,Planking,pine);
    pavement({7.134f,f+.013f,6.479f},{2.061f,1.396f});
    for(float s:signs){
        box({5.5f,.317f,3.581f+s*3.595f},{11.007f,.229f,.045f},Enamel,porcelain);
        box({5.494f+s*5.491f,.317f,3.58f},{.049f,.231f,7.203f},Enamel,snow);
    }
    box({1.905f,f+.013f,6.153f},{3.748f,.021f,1.937f},Teak,ash);
    stairZ(8.386f,7.191f,7.097f,2.171f,0,f,3,Concrete,silk);
    pavement({7.121f,.009f,8.944f},{2.668f,1.113f});
    wallZ(.102f,0,1.382f,f,head1,.204f);
    wallZ(.102f,3.776f,11,f,head1,.204f);
    wallZ(.102f,1.382f,3.776f,f,1.578f,.204f);
    wallZ(.102f,1.382f,3.776f,2.593f,head1,.204f);
    window({1.369f,.082f},{3.788f,.082f},1.57f,2.586f,1.213f,.049f,graf,true,true);
    wallX(.1f,.136f,5.158f,f,head1,.2f);
    wallZ(5.111f,0,.853f,f,head1,.184f,Walnut,pine);
    wallZ(5.111f,2.645f,3.853f,f,head1,.184f,Walnut,pine);
    window({.828f,5.138f},{1.742f,5.138f},f,head1,.965f,.057f,graf);
    window({.859f,5.047f},{1.707f,5.047f},f,head1,.93f,.044f,graf);
    handle({1.617f,1.512f,5.079f},up,Z,.389f);
    window({3.784f,5.157f},{3.784f,7.144f},f,head1,1.95f,.044f,graf,true,true);
    window({3.784f,7.144f},{5.876f,7.144f},f,head1,1.064f,.047f,graf);
    wallX(5.952f,5.504f,7.191f,f,head1,.163f,Walnut,walnut);
    // The door is recessed behind a covered porch. A sliding screen on
    // its west side leaves the sill clear, including its collision span.
    wallZ(5.713f,6.002f,6.824f,f,head1,.144f,Walnut,walnut);
    wallZ(5.713f,7.883f,8.279f,f,head1,.144f,Walnut,walnut);
    wallZ(5.713f,6.815f,7.896f,f+2.25f,head1,.144f,Walnut,walnut);
    threshold({7.363f,f,5.775f},Z,1.067f,2.237f);
    window({6.108f,5.816f},{6.765f,5.816f},f,2.631f,.64f,.037f,graf);
    sconce({8.032f,2.214f,5.823f},Z,false,.229f);
    sconce({6.201f,2.408f,5.866f},Z,false,.207f);
    wallZ(7.103f,8.133f,11,f,head1,.192f);
    wallX(10.904f,.147f,2.286f,f,head1,.193f);
    wallX(10.904f,3.147f,7.144f,f,head1,.193f);
    wallX(10.904f,2.286f,3.147f,f,1.619f,.193f);
    wallX(10.904f,2.286f,3.147f,2.68f,head1,.193f);
    window({10.916f,2.287f},{10.916f,3.147f},1.615f,2.681f,.92f,.048f,graf,true,true);
    for(int j=1;j<5;j++){
        float z=1.411f*j;
        if(j!=2)box({11.006f,1.71f,z},{.013f,2.527f,.014f},Titanium,steel);
    }
    // 45 x 90 mm western red cedar louvres on a 115 mm pitch.
    stairGuard({.062f,f,5.17f},{.062f,f,7.139f},2);
    stairGuard({.062f,f,7.139f},{3.762f,f,7.139f},3);
    planks({.072f,f,5.161f},{.072f,head1,5.966f},.09f,.045f,.115f,blades);
    planks({2.529f,f,7.084f},{3.794f,head1,7.084f},.09f,.045f,.115f,blades);
    rail({.072f,5.161f},{.072f,5.966f},f,head1,.09f);
    rail({2.529f,7.084f},{3.794f,7.084f},f,head1,.09f);
    floor(-.9f,6.012f,0,7.2f,g,.294f,Planking,pine);
    floor(6.012f,8.201f,2.921f,7.2f,g,.294f,Planking,pine);
    floor(8.201f,11,0,7.2f,g,.294f,Teak,pine);
    box({7.09f,g+.014f,6.463f},{2.236f,.025f,1.433f},Teak,pine);
    // Two soffit materials, aligned to the recessed glass and fascia.
    box({1.441f,head1,6.164f},{4.712f,.061f,2.093f},Walnut,latte);
    box({7.13f,head1,6.452f},{2.186f,.055f,1.496f},Walnut,latte);
    box({5.05f,g-.141f,7.204f},{11.93f,.293f,.066f},Enamel,snow);
    for(float x:{-.878f,10.992f})
        box({x,g-.139f,3.59f},{.084f,.296f,7.219f},Enamel,snow);
    wallZ(.101f,-.9f,.201f,g,head2,.199f);
    wallZ(.101f,2.537f,8.214f,g,head2,.199f);
    wallZ(.101f,.201f,2.537f,g,4.287f,.199f);
    wallZ(.101f,.201f,2.537f,5.583f,head2,.199f);
    window({.201f,.089f},{2.537f,.089f},4.283f,5.571f,1.17f,.048f,graf,true,true);
    wallX(-.807f,.151f,3.961f,g,head2,.195f);
    window({-.803f,3.959f},{-.803f,7.094f},g,head2,1.579f,.061f,graf);
    window({-.803f,7.094f},{2.893f,7.094f},g,head2,1.233f,.062f,graf);
    box({-.787f,4.627f,7.092f},{.123f,2.574f,.136f},Satin,graf,true);
    window({2.892f,7.094f},{5.912f,7.094f},g,head2,1.507f,.056f,graf);
    planks({1.637f,g,7.203f},{2.902f,head2,7.203f},.09f,.045f,.115f,blades);
    planks({-.889f,g,3.976f},{-.889f,head2,4.781f},.09f,.045f,.115f,blades);
    wallX(5.937f,5.508f,7.194f,g,head2,.144f,Walnut,pine);
    wallX(8.113f,.086f,4.183f,g,head2,.189f);
    window({8.113f,4.183f},{8.113f,5.681f},g,head2,1.474f,.058f,graf,true,true);
    window({7.023f,5.686f},{8.107f,5.686f},g,head2,1.03f,.044f,graf);
    window({7.105f,5.624f},{8.083f,5.624f},g,head2,1.012f,.043f,graf);
    handle({7.163f,4.393f,5.585f},up,-Z,.31f);
    stairGuard({6.058f,g,7.133f},{10.903f,g,7.133f},4);
    stairGuard({10.903f,g,7.133f},{10.903f,g,.097f},5);
    stairGuard({10.903f,g,.097f},{8.159f,g,.097f},2);
    box({2.557f,6.083f,3.611f},{6.941f,.323f,7.26f},Enamel,snow,true);
    box({7.054f,6.083f,2.889f},{2.16f,.323f,5.804f},Enamel,snow,true);
    box({2.556f,5.911f,7.123f},{6.954f,.02f,.242f},Walnut,walnut);
    box({2.554f,6.25f,7.174f},{6.978f,.055f,.061f},Titanium,steel);
    for(float z:{2.304f,6.781f}){
        box({10.808f,4.689f,z},{.1f,2.689f,.1f},Titanium,graf,true);
        box({9.466f,6.041f,z},{3.001f,.119f,.124f},Satin,graf);
        line({10.808f,4.938f,z},{10.2f,5.992f,z},.024f,Titanium,storm,10);
    }
    for(int i=0;i<6;i++)for(float s:signs){
        float z=2.106f+.912f*i;
        solarPanel({9.469f+s*.745f,6.196f+.036f*s,z},X*1.458f+up*.071f,Z*.899f,safe(up-X*.048f),9,6);
    }
    for(float x:{7.977f,9.466f,10.96f})
        box({x,6.089f,4.397f},{.066f,.103f,5.484f},Titanium,steel);
    shelter(0,11,.018f,7.19f,.08f,g);
    shelter(-.89f,6.03f,0,7.211f,g-.03f,r);
    shelter(6.03f,8.16f,0,5.737f,g-.03f,r);
    shelter(8.16f,10.948f,1.653f,7.111f,g-.046f,6.194f);
    switchStair();overlookInside();
}
void Villa::switchStair(){
    constexpr float mid=f+(g-f)*(8.f/15.f);
    // 15 equal rises of 193.33 mm on two strings around a metre landing.
    stairZ(2.944f,1.125f,7.626f,.931f,f,mid,8,Walnut,pine);
    floor(6.051f,8.144f,.164f,1.13f,mid,.103f,Planking,pine);
    stairZ(1.125f,2.956f,6.518f,.931f,mid,g,7,Walnut,pine);
    stairGuard({7.087f,f+.213f,2.809f},{7.087f,mid,1.155f},4,graf);
    stairGuard({7.054f,mid+.131f,1.168f},{7.054f,g,2.901f},4,graf);
    stairGuard({7.059f,g,2.955f},{8.029f,g,2.955f},1,graf);
    stairGuard({8.04f,g,2.912f},{8.04f,g,.156f},3,graf);
    stairGuard({6.021f,g,1.101f},{6.021f,g,2.865f},2,graf);
    wallX(5.955f,.128f,3.148f,f,head1,.114f,Walnut,pine);
    wallX(8.178f,.119f,2.934f,f,head1,.112f);
    wallX(5.942f,.145f,1.34f,g,head2,.116f,Walnut,pine);
    picture({7.077f,3.629f,.213f},Z,1.144f,1.107f,1);
    for(float z:{.761f,2.26f})fixture({7.16f,5.884f,z},.647f,.084f);
}
void Villa::overlookInside(){
    interior(true);
    // Ground floor. Pantry, large kitchen island, living room and dining bay.
    install({2.642f,f,.546f},0,[](Fitter& q){q.counter(3.378f,.625f,.892f,walnut,false,false);});
    soft({.576f,1.452f,.526f},{.679f,2.006f,.652f},.047f,Titanium,steel,true);
    for(float x:{.521f,.632f})handle({x,1.609f,.855f},up,Z,.561f);
    install({2.444f,f,1.814f},pi,[](Fitter& q){q.counter(2.63f,.755f,.921f,latte,true,false);});
    for(float x:{1.565f,3.435f})shade({x,head1,1.805f},.755f,.136f);
    wallX(4.489f,.202f,1.831f,f,head1,.113f);
    wallZ(1.805f,4.446f,4.717f,f,head1,.111f);
    wallZ(1.805f,5.557f,5.916f,f,head1,.111f);
    bookshelf({5.186f,f,.399f},0,1.122f,2.102f,2);
    rug({1.989f,f,4.16f},2.678f,1.536f,ceramic);
    settee({2.073f,f,3.339f},0,2.281f,flax,.776f);
    settee({2.979f,f,3.971f},pi*.5f,.982f,latte,.812f);
    screenWall({.241f,f,3.83f},-.5f*pi,1.946f,2.366f);
    soft({1.969f,.892f,4.188f},{1.116f,.068f,.618f},.027f,Walnut,walnut,true);
    for(float s:signs)line({1.968f+s*.404f,f,4.188f},{1.968f+s*.404f,.866f,4.188f},.061f,Titanium,graf,10,true);
    object({2.211f,.931f,4.176f},1,.934f);object({1.668f,.932f,4.137f},2,.829f);
    dinner({4.862f,f,5.347f},.5f*pi,.789f,1.409f,4,true,head1);
    plant({4.379f,f,6.549f},1.354f);
    wallX(5.952f,4.096f,5.736f,f,head1,.112f);
    wallX(5.952f,3.114f,4.127f,2.696f,head1,.121f);
    wallX(8.183f,3.583f,3.788f,f,head1,.113f);
    wallX(8.183f,4.557f,5.034f,f,head1,.113f);
    wallX(8.183f,5.926f,7.186f,f,head1,.113f);
    wallZ(4.711f,8.114f,10.923f,f,head1,.108f);
    wallZ(3.668f,8.511f,10.873f,f,head1,.108f);
    wallZ(1.961f,8.169f,8.921f,f,head1,.114f);
    wallZ(1.961f,9.713f,10.813f,f,head1,.114f);
    // A glazed shower room, bathtub, vanity, separate WC and walk-in closet.
    bath({8.844f,f,.867f},1.008f,1.241f,2.411f,true,false);
    window({9.366f,.266f},{9.366f,1.077f},f,2.746f,.92f,.027f,steel);
    soft({10.13f,.744f,1.083f},{1.151f,.571f,1.603f},.219f,Gel,snow,true,3);
    soft({10.13f,1.037f,1.083f},{.937f,.039f,1.391f},.019f,Tile,silk);
    soft({10.13f,1.058f,1.083f},{.853f,.017f,1.292f},.008f,Mirror,glassBlue);
    faucet({10.196f,1.07f,.511f},.326f,.206f);
    for(float x:{9.309f,10.086f}){
        install({x,f,3.321f},pi,[](Fitter& q){q.counter(.771f,.546f,.849f,walnut,false,false);});
        box({x,2.021f,3.575f},{.744f,1.004f,.019f},Mirror,steel);
        sconce({x-.316f,2.371f,3.551f},-Z,false,.604f);
    }
    install({10.164f,f,4.196f},pi*.5f,[](Fitter& q){q.bath(vec3(0),.888f,1.058f,2.437f,false);});
    bookshelf({9.542f,f,6.798f},pi,2.301f,2.15f,4);
    bookshelf({10.531f,f,5.546f},pi*.5f,1.246f,2.164f,2);
    picture({8.036f,1.951f,4.785f},-X,.413f,.528f,0);
    for(float x:{.913f,4.191f,6.857f,9.574f})for(float z:{2.751f,4.628f,6.441f}){
        if((x>6&&x<9&&z<3)||(x<1.f&&z>6.f))continue;
        vec3 q{x,3.029f,z};
        line(q,q-up*.038f,.083f,Satin,flax,12,true);
        line(q-up*.037f,q-up*.046f,.061f,Warm,amber,12,true);
    }
    // Upper floor guest suite with a north window, wardrobe wall and study.
    wallZ(2.851f,-.78f,1.994f,g,head2,.119f);
    wallZ(2.851f,2.844f,5.016f,g,head2,.119f);
    wallZ(2.851f,1.949f,2.885f,5.584f,head2,.117f);
    wallZ(2.107f,-.744f,1.479f,g,head2,.113f);
    wallZ(1.912f,2.361f,4.315f,g,head2,.113f);
    wallZ(1.912f,5.087f,5.877f,g,head2,.113f);
    wallX(3.449f,.132f,1.965f,g,head2,.111f);
    install({.416f,g,1.228f},pi*.5f,[](Fitter& q){q.berth(vec3(0),1.339f,1.924f,pine,sage);});
    bookshelf({2.713f,g,.372f},0,1.225f,2.218f,2);
    for(float x:{3.731f,5.603f})bookshelf({x,g,1.016f},x<4?-pi*.5f:pi*.5f,1.396f,2.199f,2);
    wallX(2.887f,3.821f,7.112f,g,head2,.122f,Walnut,walnut);
    wallX(2.887f,2.92f,3.848f,5.571f,head2,.122f);
    workstation({.621f,g,3.288f},0,2.061f);
    settee({-.238f,g,5.739f},-.5f*pi,1.846f,latte,.732f);
    bookshelf({2.547f,g,5.664f},pi*.5f,2.798f,2.236f,5);
    rug({1.079f,g,5.759f},1.703f,1.711f,flax);
    vec3 tea={.749f,g,5.699f};
    line(tea,tea+up*.397f,.071f,Copper,bronze,12,true);
    line(tea+up*.384f,tea+up*.438f,.41f,StoneTop,silk,30,true);
    barrier(tea+up*.222f,{.694f,.424f,.694f});
    object(tea+up*.444f,1);
    wallX(5.916f,3.815f,5.726f,g,head2,.126f);
    wallX(5.916f,2.881f,3.827f,5.556f,head2,.126f);
    rug({4.372f,g,5.161f},2.509f,2.753f,latte);
    install({4.154f,g,5.048f},pi*.5f,[](Fitter& q){q.berth(vec3(0),1.814f,2.068f,walnut,flax);});
    picture({2.962f,5.148f,5.094f},X,1.064f,.613f,1);
    for(float z:{3.932f,6.162f})shade({3.452f,head2,z},1.107f,.155f);
    plant({5.27f,g,6.516f},1.217f);
    // WC on the service side, open passage between it and the master suite.
    wallX(6.976f,2.997f,3.276f,g,head2,.117f);
    wallX(6.976f,4.134f,4.365f,g,head2,.117f);
    wallZ(4.284f,6.941f,8.118f,g,head2,.111f);
    bath({7.49f,g,3.617f},.913f,1.118f,2.312f,false);
    for(float x:{1.432f,4.609f,7.437f})for(float z:{1.214f,3.731f,5.357f}){
        if(x>6&&z<4.f)continue;
        fixture({x,head2-.055f,z},.221f,.095f);
    }
    settee({9.483f,g,1.237f},0,1.963f,flax,.792f);
    plant({8.664f,g,2.988f},1.256f);
    chair({9.166f,g,4.671f},-.611f,latte);
    chair({10.235f,g,4.214f},.306f,pine);
    plant({10.219f,g,6.217f},1.633f);
    interior(false);
}
} // namespace isle::yard
