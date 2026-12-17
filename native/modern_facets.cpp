#include "modern.hpp"

namespace isle::yard {
// MH-01. The local datum is the midpoint of the north gable at grade.
// The eave has a 900 mm reveal in front of the two glazed floors.
namespace {
constexpr float f=.45f,g=3.05f,ridge=5.80f,eave=8.40f,reveal=7.5f;
constexpr float elbow=2.76f,rim=2.34f,cap=1.30f,liner=.225f;
constexpr float doorN=2.665f,doorS=3.941f;
}
void Villa::facets(){
    box({0,.105f,4.281f},{3.931f,.211f,7.979f},Concrete,storm,true);
    floor(-rim,rim,0,eave,f,.25f,Planking,pine);
    floor(-2.30f,2.30f,eave,9.7f,f,.161f,Teak,pine);
    box({0,.346f,9.671f},{4.621f,.166f,.081f},Enamel,snow);
    for(float s:signs){
        box({2.283f*s,.334f,9.049f},{.071f,.171f,1.3f},Enamel,snow);
        stairGuard({2.264f*s,f,8.336f},{2.264f*s,f,9.638f},1);
    }
    stairGuard({-2.263f,f,9.639f},{2.263f,f,9.639f},3);
    // Leave the full stair opening in the slab, with a short top landing.
    floor(-2.564f,.121f,.058f,2.746f,g,.25f,Planking,pine);
    floor(1.245f,2.564f,.058f,2.746f,g,.25f,Planking,pine);
    floor(-2.564f,2.564f,2.746f,reveal,g,.25f,Planking,pine);
    box({0,g-.09f,reveal-.029f},{5.259f,.203f,.118f},Walnut,walnut);
    box({0,g-.221f,5.094f},{4.864f,.037f,4.887f},Plaster,porcelain);
    box({0,ridge-.127f,4.216f},{cap*2,.253f,8.43f},Enamel,snow,true);
    box({0,ridge-.261f,4.007f},{2.154f,.022f,7.77f},Plaster,ceramic);
    // The six-sided profile is a two-layer shell with a cedar-lined reveal.
    for(float s:signs){
        for(int part=0;part<2;++part){
            float low=part?g:.2f,high=part?ridge:g,x0=(part?elbow:rim)*s,x1=(part?cap:elbow)*s;
            vec3 normal=safe(vec3(s*(high-low),s*(x0-x1),0));
            auto at=[&](float t,float z){return vec3(mix(x0,x1,t),mix(low,high,t),z);};
            auto shift=vec3(s*liner,0,0);
            auto stripPane=[&](float from,float to){
                if(to<=from)return;
                int n=max(1,int(round((to-from)/1.33f)));
                for(int i=0;i<n;i++){
                    float a=mix(from,to,float(i)/n),b=mix(from,to,float(i+1)/n);
                    vec3 u=at(0,a),v=at(1,a),p=at(1,b),q=at(0,b);
                    vec3 shade=snow*(.979f+.019f*cos(float(i+part)));
                    face(u,v,p,q,Enamel,shade,normal);
                    line(u+normal*.002f,v+normal*.002f,.006f,Titanium,steel*.73f,6);
                    if((i+part)%3==1)line(at(.54f,a),at(.54f,b),.004f,Satin,steel,6);
                    face(u-shift,v-shift,p-shift,q-shift,Plaster,flax,-normal);
                    if(!i)face(u,v,v-shift,u-shift,Enamel,snow,-Z);
                    if(i+1==n)face(q,p,p-shift,q-shift,Enamel,snow,Z);
                }
                // Slice along height to preserve headroom below the slope.
                for(int j=0;j<24;++j){
                    vec3 o=at((j+.5f)/24.f,(from+to)*.5f);
                    barrier(o-.5f*shift,{liner+abs(x1-x0)/24.f,(high-low)/24.f+.002f,to-from});
                }
            };
            if(s>0&&!part){
                stripPane(0,doorN);stripPane(doorS,eave);
                for(float z:{doorN,doorS}){
                    face({1.169f,f,z},{1.169f,g-.167f,z},at(.939f,z),at(.088f,z),Walnut,walnut);
                    barrier({1.937f,1.628f,z},{1.498f,2.412f,.052f});
                }
                box({1.918f,g-.181f,3.302f},{1.511f,.119f,1.302f},Walnut,pine);
                box({1.862f,g-.251f,3.299f},{1.154f,.026f,.058f},Warm,amber);
                box({2.348f,.331f,3.305f},{.332f,.234f,1.28f},Walnut,pine);
                floor(2.325f,2.656f,doorN,doorS,f,.158f,Teak,pine);
                wallX(1.17f,doorN,2.806f,f,2.807f,.122f,Walnut,walnut);
                wallX(1.17f,3.717f,doorS,f,2.807f,.122f,Walnut,walnut);
                threshold({1.237f,f,3.261f},X,.934f,2.337f);
                stairX(3.804f,2.645f,3.292f,1.19f,0,f,3,Walnut,pine);
                pavement({4.296f,.013f,3.28f},{1.324f,1.923f});
            }else stripPane(0,eave);
            vec3 v0=at(0,reveal)-shift-X*(s*.01f),v1=at(1,reveal)-shift-X*(s*.01f);
            face(v0,v1,v1+Z*.902f,v0+Z*.902f,Sapele,pine,-normal);
            out->boxAxes(origin+at(.5f,eave),X*liner,at(1,eave)-at(0,eave),Z*.092f,Enamel,snow);
            strip(at(0,eave)+Z*.042f,at(1,eave)+Z*.042f,.01f,.029f,Satin,steel);
            if(s>0&&part){
                vec3 w=at(.841f,0)-at(.363f,0);
                for(int j=0;j<6;++j){
                    vec3 p=at(.602f,1.164f+j*1.14f);
                    line(p,p+normal*.094f,.033f,Satin,graf);
                    solarPanel(p+normal*.119f,w,Z*1.115f,normal,8,6);
                }
            }
        }
        line({s*rim,.218f,0},{s*rim,.218f,eave},.026f,Titanium,steel,8);
    }
    // Insulated back gable, slit window in the landing, and the two
    // full-height assemblies set back under the deep overhang.
    face({-2.332f,.205f,.035f},{2.332f,.205f,.035f},{2.746f,g,.035f},{-2.746f,g,.035f},Gel,snow,-Z);
    wallZ(.113f,-2.276f,2.276f,f,g-.169f,.221f);
    for(float s:signs){
        vec3 a{s*elbow,g,.037f},b{s*cap,ridge,.037f};
        face(a,b,{s*.421f,ridge,.037f},{s*.421f,g,.037f},Gel,snow,-Z);
        face(a+Z*.125f,b+Z*.125f,{s*.421f,ridge,.162f},{s*.421f,g,.162f},Plaster,flax,Z);
        barrier({s*1.463f,4.234f,.1f},{2.088f,2.942f,.166f});
        vec3 L{s*2.114f,f,reveal},U{s*2.532f,g,reveal};
        face(L,U,{L.x,g,reveal},L,Clear,glassBlue,Z);
        strip(L,U,.073f,.079f,Satin,ink);
        vec3 a0{s*2.501f,g,reveal},a1{s*1.039f,5.559f,reveal};
        face(a0,a1,{a1.x,g,reveal},a0,Clear,glassBlue,Z);
        strip(a0,a1,.068f,.091f,Satin,graf);
        rail({1.029f*s,reveal},{2.534f*s,reveal},g,5.561f,.091f);
        // Timber screens stack in the side pockets rather than over the doorway.
        for(int i=0;i<10;i++){
            float z=7.619f+i*.063f;
            strip({s*2.083f,f,z},{s*2.426f,g-.137f,z},.055f,.044f,Walnut,pine,Z);
        }
    }
    wallZ(.09f,-.447f,.447f,g,g+.849f,.16f);
    wallZ(.09f,-.447f,.447f,4.946f,ridge,.16f);
    window({-.44f,.099f},{.44f,.099f},3.899f,4.957f,.943f,.052f,ink,true,true);
    box({0,5.503f,7.939f},{2.253f,.087f,.932f},Walnut,walnut);
    window({-2.132f,reveal},{-.64f,reveal},f,g-.204f,1.54f,.052f,graf);
    window({.64f,reveal},{2.132f,reveal},f,g-.204f,1.54f,.052f,graf);
    window({-.727f,reveal+.095f},{-1.935f,reveal+.095f},f,g-.208f,1.23f,.036f,graf,true,true);
    handle({-.822f,1.515f,reveal+.134f},up,Z,.373f);
    window({-1.057f,reveal},{1.057f,reveal},g,5.545f,.912f,.053f,graf);
    shelter(-2.31f,2.31f,.011f,eave,f-.52f,ridge);
    facetedStair();facetsInside();
}
void Villa::facetedStair(){
    // 13 risers of 200 mm. The quarter turn takes the upper end away
    // from the low part of the inclined envelope. No ramp proxy is used.
    stairZ(2.707f,.923f,.762f,.866f,f,2.45f,10,Walnut,pine);
    floor(.329f,1.196f,.223f,.929f,2.45f,.074f,Walnut,pine);
    stairX(.695f,.121f,.577f,.691f,2.45f,g,3,Walnut,pine);
    stairGuard({.245f,g,1.052f},{.245f,g,2.731f},3);
    stairGuard({.245f,g,2.754f},{1.242f,g,2.754f},1);
    stairGuard({1.22f,g,.247f},{1.22f,g,2.743f},3);
    line({1.133f,1.488f,2.661f},{1.133f,3.293f,.947f},.025f,Walnut,walnut,12);
    wallX(.259f,.995f,2.499f,f,2.799f,.094f);
    wallX(1.228f,.272f,2.456f,f,2.799f,.097f);
}
void Villa::facetsInside(){
    interior(true);
    // Service strip along the north wall, concealed laundry and dry room.
    wallX(-.845f,.176f,2.414f,f,2.775f,.078f,Plaster,silk);
    window({-.873f,1.671f},{-.873f,2.433f},f,2.73f,.821f,.027f,steel,false);
    bath({-1.473f,f,1.26f},1.119f,1.823f,2.25f,true,false);
    soft({-1.536f,.737f,.894f},{1.019f,.548f,1.054f},.139f,Gel,porcelain,true,3);
    soft({-1.536f,1.011f,.894f},{.813f,.062f,.877f},.027f,Tile,steel);
    soft({-1.536f,1.046f,.894f},{.716f,.017f,.746f},.008f,Mirror,blue);
    bath({-.289f,f,.629f},.865f,.726f,2.294f,false,false);
    soft({-.593f,.866f,1.224f},{.427f,.831f,.607f},.064f,Enamel,snow,true);
    line({-.392f,.873f,1.227f},{-.369f,.873f,1.227f},.223f,Mirror,ink,26,true);
    ring({-.359f,.873f,1.227f},X,.219f,.019f,Chrome,steel,26);
    bath({1.702f,f,.846f},.756f,1.052f,2.269f,false);
    wallZ(2.418f,1.276f,1.467f,f,2.745f,.103f,Walnut,pine);
    for(float x:{-1.612f,-.333f,1.715f})fixture({x,2.712f,1.772f},.21f,.087f);
    install({-1.791f,f,3.484f},-.5f*pi,[](Fitter& q){q.counter(1.881f,.533f,.874f,pine,true,true);});
    soft({-1.793f,1.406f,4.779f},{.55f,1.89f,.583f},.056f,Satin,graf,true);
    box({-1.506f,1.426f,4.774f},{.046f,1.811f,.539f},Titanium,steel);
    handle({-1.474f,1.601f,4.932f},up,X,.486f);
    dinner({-.633f,f,3.478f},0,.532f,1.275f,4,true,2.762f);
    rug({-.081f,f,6.13f},2.533f,1.983f,flax);
    settee({1.579f,f,6.195f},pi*.5f,2.022f,latte,.82f);
    screenWall({-2.077f,f,6.256f},-pi*.5f,2.082f,2.31f);
    soft({-.103f,.837f,6.037f},{.699f,.071f,.967f},.034f,StoneTop,ceramic,true);
    for(float d:signs)box({-.103f,.626f,6.037f+.311f*d},{.476f,.363f,.061f},Walnut,walnut);
    object({-.071f,.875f,6.209f},2,.964f);object({-.198f,.877f,5.829f},1,.843f);
    plant({1.592f,f,4.527f},1.426f);
    for(float s:signs)for(int i=0;i<3;i++){
        vec3 p(s*1.267f,2.794f,4.961f+1.036f*i);
        line(p,p-up*.038f,.079f,Satin,flax,12,true);
        line(p-up*.041f,p-up*.046f,.059f,Warm,amber,12,true);
    }
    workstation({-1.047f,g,.562f},0,1.011f);
    bookshelf({-1.644f,g,2.835f},-.5f*pi,1.577f,1.346f,3);
    wallZ(3.714f,-2.172f,-1.099f,g,4.719f,.112f,Walnut,pine);
    wallZ(3.714f,-.231f,1.36f,g,5.549f,.105f);
    wallZ(3.714f,-1.113f,-.231f,5.186f,5.556f,.105f);
    wallX(1.275f,2.869f,3.711f,g,4.972f,.096f,Walnut,pine);
    // Under-eave storage remains below the sloping cladding.
    for(float s:signs){
        for(int j=0;j<3;j++){
            vec3 p(s*1.991f,g+.387f,4.387f+j*1.114f);
            box(p,{.632f,.771f,1.097f},Walnut,pine,true);
            handle(p-X*(s*.318f),Z,-s*X,.338f);
        }
        line({s*.927f,5.542f,.312f},{s*.927f,5.542f,7.347f},.023f,Satin,walnut);
        line({s*.927f,5.511f,3.848f},{s*.927f,5.511f,7.204f},.014f,Warm,amber);
    }
    install({.493f,g,4.944f},pi,[](Fitter& q){q.berth(vec3(0),1.536f,2.044f,walnut,flax);});
    picture({.344f,4.869f,3.777f},Z,.882f,.733f,0);
    rug({0,g,5.837f},2.421f,2.665f,latte);
    shade({-.452f,5.477f,4.118f},1.125f,.133f);
    shade({1.297f,5.14f,4.109f},.794f,.113f);
    fixture({-.473f,5.488f,2.371f},.369f,.089f);
    plant({-1.166f,g,6.843f},.86f);
    interior(false);
}
} // namespace isle::yard
