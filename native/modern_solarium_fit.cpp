#include "solarium.hpp"
namespace isle::yard {
void Villa::solariumInside(){
    using namespace court;
    interior(true);
    // Downstairs. The island, central lounge and dining table lie below
    // the oval daylight opening. The RC core follows the east arc.
    auto westBar=[&](vec3 p,float yaw,float width,float depth,bool cook){
        install(p,yaw,[&](Fitter& q){q.counter(width,depth,.901f,walnut,cook,false);});
    };
    westBar({-3.119f,low,-1.648f},0,2.913f,.592f,false);
    westBar({-3.068f,low,-.179f},pi,2.532f,.838f,true);
    for(int i=0;i<3;++i){
        float x=-3.912f+i*.836f;
        vec3 q{x,low,.524f};
        line(q,q+up*.118f,.178f,Titanium,graf,16,true);
        line(q,q+up*.572f,.044f,Chrome,chrome,10);
        line(q+up*.562f,q+up*.673f,.201f,Leather,latte,16,true);
        ring(q+up*.329f,up,.137f,.014f,Chrome,steel,16);
        barrier(q+up*.327f,{.382f,.661f,.382f});
    }
    soft({-2.069f,1.826f,-2.681f},{.635f,1.871f,.737f},.042f,Titanium,storm,true);
    handle({-1.927f,1.971f,-2.293f},up,Z,.599f);
    // Recessed continuous lighting keeps the centre clear of the sky well.
    shade({-3.983f,soffit,-1.365f},1.065f,.138f);
    vec3 table(.643f,low,-2.608f);
    line(table,table+up*.719f,.169f,Walnut,walnut,16,true);
    sphere(table+up*.746f,{1.203f,.062f,.552f},StoneTop,flax,28,10);
    barrier(table+up*.384f,{2.267f,.779f,1.051f});
    for(float s:signs)for(int j=0;j<3;++j){
        float x=table.x+.681f*(j-1);
        chair({x,low,table.z+s*.784f},s<0?0:pi,latte,false);
        object({x,low+.808f,table.z+.257f*s},0,.786f);
    }
    object(table+up*.811f,1,1.127f);
    rug({.648f,low,.337f},3.616f,2.788f,flax);
    settee({.469f,low,-.614f},0,3.196f,ceramic,.84f);
    settee({2.103f,low,.648f},.5f*pi,1.803f,latte,.852f);
    vec3 coffee(.222f,low+.411f,.703f);
    soft(coffee,{1.629f,.084f,.897f},.036f,Walnut,walnut,true);
    for(float s:signs)box(coffee+vec3(s*.541f,-.224f,0),{.096f,.397f,.671f},Satin,storm);
    object(coffee+vec3(.329f,.043f,.078f),2);object(coffee+vec3(-.368f,.043f,-.097f),1);
    wallX(5.185f,-2.54f,-1.48f,low,soffit,.197f,Concrete,silk);
    wallX(5.185f,-.532f,1.863f,low,soffit,.197f,Concrete,silk);
    wallZ(-.119f,5.252f,6.637f,low,soffit,.204f,Concrete,silk);
    install({5.911f,low,-1.094f},.5f*pi,[](Fitter& q){q.bath(vec3(0),1.013f,.996f,2.665f,false);});
    // Services on the return of the core, behind slatted oak panels.
    planks({5.059f,low,-.478f},{5.059f,soffit,1.772f},.05f,.056f,.072f,walnut);
    for(int i=0;i<3;i++){
        vec3 p{5.942f,low,.309f+i*.414f};
        box(p+up*.761f,{.958f,1.512f,.404f},Satin,storm,true);
        box(p+vec3(0,1.394f,.206f),{.867f,.147f,.014f},Slats,steel);
        box(p+vec3(.138f,1.112f,.218f),{.536f,.019f,.009f},Cool,ice);
    }
    settee({-6.412f,low,1.013f},pi,1.819f,flax,.628f);
    soft({-6.423f,low+.411f,.071f},{1.036f,.078f,.58f},.034f,Teak,pine,true);
    line({-6.423f,low,.071f},{-6.423f,low+.411f,.071f},.089f,Satin,graf,12,true);
    object({-6.271f,low+.453f,.071f},1,.858f);
    plant({-6.789f,low,-1.227f},1.491f);
    for(int i=0;i<32;++i){
        float a=i*tau/32;
        auto p=living.point(a,soffit-.019f)-living.normal(a)*.341f;
        if(p.x>2.412f&&p.x<5.461f&&p.z<2.049f&&p.z>-2.413f)continue;
        line(p,p-up*.024f,.084f,Walnut,walnut,12,true);
        line(p-up*.027f,p-up*.034f,.062f,Warm,amber,12,true);
    }

    // Upstairs. The master suite occupies the east cantilever. A wide
    // centred route through the wardrobe core reaches the sliding glass.
    wallX(5.802f,-4.881f,-1.087f,high,7.084f,.169f,Walnut,walnut);
    wallX(5.809f,.443f,2.467f,high,7.084f,.171f,Walnut,walnut);
    wallX(7.286f,-4.594f,-.944f,high,7.129f,.138f,Plaster,flax);
    wallX(7.286f,.509f,2.477f,high,7.167f,.138f,Plaster,flax);
    wallZ(-1.046f,5.739f,5.986f,high,7.066f,.118f,Walnut,pine);
    wallZ(-1.046f,6.774f,7.325f,high,7.066f,.118f,Walnut,pine);
    wallZ(.506f,5.756f,5.986f,high,7.144f,.118f,Walnut,pine);
    wallZ(.506f,6.812f,7.321f,high,7.144f,.118f,Walnut,pine);
    // Freestanding elliptical bath and twin sinks.
    sphere({6.527f,high+.393f,-3.242f},{.611f,.402f,.706f},Gel,porcelain,32,13);
    sphere({6.527f,high+.729f,-3.242f},{.489f,.126f,.574f},Tile,glassBlue,32,9);
    barrier({6.527f,high+.411f,-3.242f},{1.202f,.845f,1.316f});
    install({6.083f,high,-1.807f},-.5f*pi,[](Fitter& q){q.counter(1.242f,.353f,.84f,pine,false,false);});
    box({5.891f,5.839f,-1.853f},{.027f,.874f,1.216f},Mirror,steel);
    bookshelf({6.51f,high,2.147f},pi,1.217f,2.27f,4);
    bookshelf({6.08f,high,1.261f},-pi*.5f,1.072f,2.238f,2);
    rug({8.633f,high,1.495f},2.773f,3.316f,flax);
    install({8.567f,high,1.683f},pi*.5f,[](Fitter& q){q.berth(vec3(0),1.922f,2.094f,walnut,sage);});
    for(float s:signs){
        vec3 p{7.879f,high,1.328f*s+1.683f};
        soft(p+up*.311f,{.487f,.616f,.412f},.039f,Walnut,walnut,true);
        shade({p.x,7.17f,p.z},1.599f,.134f);
    }
    chair({9.981f,high,-1.036f},.26f*pi,latte);
    plant({9.763f,high,2.697f},1.249f);
    // Guest suite and west study. Keep a clear arc along the inner glass.
    wallX(2.118f,-5.388f,-3.043f,high,7.032f,.112f,Walnut,pine);
    wallZ(-3.054f,1.443f,2.126f,high,7.083f,.113f);
    install({-.411f,high,-4.065f},pi,[](Fitter& q){q.berth(vec3(0),1.787f,2.061f,pine,latte);});
    wallX(-2.634f,-4.633f,-1.869f,high,7.037f,.121f,Walnut,pine);
    wallX(-4.414f,-3.781f,-1.79f,high,7.029f,.129f);
    wallZ(-1.81f,-4.406f,-3.844f,high,7.036f,.111f);
    bath({-3.546f,high,-2.917f},1.496f,1.513f,2.491f,true);
    for(float s:signs){
        sconce({-.278f+s*1.135f,5.446f,-4.888f},Z);
        fixture({-.241f+s*1.402f,6.951f,-3.799f},.383f,.077f);
    }
    workstation({-5.731f,high,-.171f},-pi*.5f,1.599f);
    settee({-5.344f,high,1.743f},pi,1.526f,flax,.699f);
    plant({-6.115f,high,-1.587f},1.282f);
    // Indirect light in the gallery follows the exact radius of the well.
    for(int j=0;j<64;j++){
        float a=j*tau/64,b=(j+1)*tau/64;
        vec3 start=well.point(a,head(a)-.032f)+well.normal(a)*.224f;
        vec3 end=well.point(b,head(b)-.032f)+well.normal(b)*.224f;
        strip(start,end,.044f,.096f,Copper,bronze);
        strip(start-up*.027f,end-up*.027f,.016f,.043f,Warm,amber);
        if(j%3==0){
            vec3 q=suite.point(a,head(a)-.021f)-suite.normal(a)*.679f;
            line(q,q-up*.047f,.074f,Satin,steel,10,true);
            line(q-up*.048f,q-up*.056f,.054f,Warm,amber,10,true);
        }
    }
    interior(false);
}
} // namespace isle::yard
