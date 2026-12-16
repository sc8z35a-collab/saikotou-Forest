#include "civil.hpp"

namespace isle::yard {
void Civil::marina(){
    // Open perimeter deck. Aft furniture, bridge and companionway are all
    // above the common hull and independently accessible from the deck.
    loft({{0,1.229f,.218f,y-.013f,.106f},{.293f,1.544f,.145f,y-.027f,.146f},
          {7.963f,1.547f,.149f,y-.027f,.151f},{8.613f,1.543f,.166f,y-.025f,.148f},
          {8.982f,1.378f,.223f,y-.022f,.137f}},Gel,paint,0,4);
    floor(-1.263f,1.263f,.036f,1.535f,y,.041f,Teak,pine);
    floor(-1.451f,1.451f,5.948f,8.923f,y,.046f,Teak,pine);
    box({0,.213f,4.32f},{1.944f,.426f,6.163f},Titanium,graf);
    // Inclined amber windshield with compound side faces. Leave the back
    // of the canopy open at the covered passenger salon.
    vec3 pane(.748f,.496f,.237f);
    vec3 a{.859f,y+.187f,1.537f},b{.905f,e-.026f,2.206f};
    face({-a.x,a.y,a.z},a,b,{-b.x,b.y,b.z},Clear,pane,safe(-Z+up*.412f));
    strip({-a.x,a.y,a.z},a,.067f,.06f,Copper,bronze);
    strip({-b.x,b.y,b.z},b,.067f,.062f,Copper,bronze);
    box({0,y+.091f,a.z},{1.724f,.198f,.096f},Gel,paint,true);
    for(int j=0;j<10;++j){
        vec3 q=mix(a,b,(j+.5f)/10.f);
        barrier({0,q.y,q.z},{q.x*2.f,.173f,.092f});
    }
    box({0,e+.033f,4.076f},{1.835f,.066f,3.74f},Gel,snow,true);
    box({0,e+.069f,4.122f},{1.751f,.013f,3.549f},Teak,pine);
    // Companionway lintel over the access to the teak terrace.
    box({0,e-.028f,5.93f},{2.451f,.107f,.162f},Gel,snow,true);
    for(float s:signs){
        vec3 q(s*a.x,a.y,a.z),r(s*b.x,b.y,b.z),
             u(s*1.236f,y+.195f,1.867f),v(s*1.226f,e-.021f,2.465f),
             m(s*1.232f,y+.188f,front),t(s*1.235f,e-.023f,front);
        face(q,u,v,r,Clear,pane,safe(X*s-Z));
        face(u,m,t,v,Clear,pane,s*X);
        strip(q,r,.074f,.081f,Copper,bronze);
        strip(q,u,.078f,.094f,Enamel,paint);strip(u,m,.081f,.087f,Enamel,paint);
        strip(m,t,.119f,.083f,Satin,paint,X);
        strip(r,v,.073f,.086f,Copper,bronze);strip(v,t,.072f,.086f,Copper,bronze);
        face(r,v,t,{r.x,r.y,front},Gel,paint,up);
        face(q,u,u-up*.217f,q-up*.217f,Gel,paint);
        face(u,m,m-up*.206f,u-up*.217f,Gel,paint);
        rail(plane(q),plane(u),y-.081f,e,.106f);rail(plane(u),plane(m),y-.081f,e,.106f);
        floor(s>0?clear:-1.505f,s>0?1.505f:-clear,1.463f,5.946f,y,.048f,Teak,pine);
        float x=s*1.21f;
        auto bay=[&](float start,float end){
            float d=end-start,z=(start+end)*.5f;
            if(d<.003f)return;
            float half=.324f;
            barrier({x,.5f*(e+y),z},{.146f,e-y,d});
            if(d<.84f){box({x,.5f*(e+y),z},{.161f,e-y,d},Gel,snow);return;}
            box({x,.5f*(y+1.49f-half),z},{.163f,1.49f-half-y,d},Gel,snow);
            box({x,.5f*(e+1.49f+half),z},{.163f,e-1.49f-half,d},Gel,snow);
            int n=d>1.86f?2:1;
            for(int i=0;i<n;i++)port({s*1.292f,1.49f,start+d*((i+.5f)/n)},.221f,d/n,.648f,snow);
        };
        if(s>0){bay(front,door-c.gap*.5f);bay(door+c.gap*.5f,back);}
        else bay(front,back);
        box({s*1.103f,e+.021f,(front+back)*.5f},{.38f,.059f,back-front+.02f},Gel,paint);
        box({s*1.302f,(y+e)*.5f,5.872f},{.106f,e-y,.211f},Gel,paint,true);
        box({s*1.301f,.991f,5.651f},{.087f,.834f,.132f},Vent,graf);
        // Open deck guard, fairleads and recessed stern navigation lights.
        box({s*1.523f,y+.033f,4.369f},{.064f,.066f,8.139f},Gel,snow);
        for(float z:{.65f,5.664f,8.419f}){
            vec3 cleat(s*1.373f,y+.082f,z);
            line(cleat-Z*.137f,cleat+Z*.137f,.016f,Chrome,chrome,10,true);
            for(float j:signs)line(cleat+Z*(j*.057f),cleat+Z*(j*.057f)-up*.078f,.017f);
        }
        strip({s*1.315f,y,5.962f},{s*1.197f,h-.052f,6.304f},.246f,.159f,Enamel,paint);
        strip({s*1.338f,y,8.238f},{s*1.181f,h-.069f,7.873f},.161f,.143f,Enamel,paint);
        line({s*1.384f,y+.538f,6.107f},{s*1.371f,y+.538f,8.263f},.019f);
        rail({s*1.315f,5.957f},{s*1.339f,8.364f},y,y+.824f,.13f);
        lens({s*.843f,y-.148f,-.005f},-Z,.289f,.105f);
        lens({s*.844f,y-.137f,8.986f},Z,.371f,.091f,true);
        float x0=s*1.752f;
        soft({x0,.577f,7.262f},{.895f,.987f,2.093f},.184f,Gel,paint,true,3);
        grille({x0,.584f,6.192f},-Z,.487f,.586f,steel);
        for(float j:signs)box({s*2.197f,.579f,7.251f+j*.53f},{.018f,.658f,.042f},Titanium,steel);
        nozzle({s*1.734f,.578f,8.404f},.414f);
    }
    box({0,h-.052f,7.079f},{2.732f,.101f,2.571f},Gel,snow,true);
    box({0,h+.002f,7.088f},{2.431f,.011f,2.339f},Teak,pine);
    shelter(-1.28f,1.28f,5.87f,8.35f,y-.135f,h);
    box({0,y+.115f,8.934f},{2.754f,.243f,.088f},Gel,snow,true);
    barrier({0,y*.5f,4.477f},{2.956f,y-.019f,8.79f});
    keel();
}
void civilShip(Vessel& ship,int k){
    Civil s(ship,k);
    if(k!=7)s.keel();
    // Reference hull above the waterline, sealed twin sponsons below.
    s.floats(.5f*civil[k].width,.17f,civil[k].length-.18f,civil[k].floor,s.metal);
    switch(k){
        case 0:s.desert();break;
        case 1:s.voyager();break;
        case 2:s.stratos();break;
        case 3:s.module();break;
        case 4:s.aero();break;
        case 5:s.nordic();break;
        case 6:s.helios();break;
        case 7:s.marina();break;
    }
    s.fairings();
    s.doors();
    s.fit();
}
} // namespace isle::yard
