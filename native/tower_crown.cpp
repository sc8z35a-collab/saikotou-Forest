#include "tower.hpp"
namespace isle::yard {
void Tower::crown(){
    bool royal=f==19;
    // Owners' gallery to the south, bedrooms along the north wall.
    front(4.083f,-7.476f,5.965f,.867f,1.567f,finish(0,3));
    unitDoor(.867f,4.083f,-Z);
    for(float s:signs){
        side(s*7.434f,-2.814f,2.712f,-1.312f,1.043f,finish(1,2));
        front(-2.743f,s*5.661f,s*10.972f,s*6.792f);
        light(s*6.741f,-.445f);
        light(s*6.561f,2.936f);
    }
    front(-4.121f,-3.712f,6.133f,royal?.775f:3.63f,1.125f);
    side(-3.726f,-8.22f,-4.116f);
    side(6.133f,-8.22f,-4.119f,-5.189f);
    place(DoubleAsh,-9.01f,-5.889f,.5f*pi);
    place(Dresser,-4.533f,-7.056f,.5f*pi);
    place(Loveseat,-5.949f,-7.39f);
    if(royal){
        place(DoublePine,3.759f,-6.349f,pi);
        place(SofaEarth,-1.433f,-7.342f);
        place(Loveseat,8.584f,-7.39f);
        place(Study,9.946f,-4.587f,.5f*pi);
        place(OpenShelf,6.624f,-6.918f,-.5f*pi);
    }else{
        side(1.303f,-8.222f,-4.146f,-5.12f);
        place(Single,-1.041f,-6.831f,pi);
        place(Daybed,3.712f,-6.871f,pi);
        place(DoubleCocoa,9.007f,-5.886f,-.5f*pi);
        place(OpenShelf,6.701f,-6.964f,-.5f*pi);
    }
    for(float x:{-8.437f,-4.941f,.358f,3.487f,7.991f})light(x,-5.794f);
    // Deep soaking bath and fitted shower opposite his/her vanity.
    place(BathDeep,-9.935f,-.767f,pi*.5f);
    place(WetVanity,-8.534f,-1.769f);
    place(Wetroom,-8.989f,.691f,pi);
    front(1.81f,-10.911f,-7.354f);
    side(-7.425f,1.838f,4.09f,3.394f);
    front(4.078f,-10.948f,-7.433f);
    if(royal){
        place(Dresser,-9.996f,2.273f);
        place(Dresser,-9.988f,3.679f,pi);
        place(Dresser,-8.415f,2.273f);
    }else{
        place(SpaBench,-9.679f,2.964f);
        place(Fern,-8.169f,2.491f);
    }
    place(Wetroom,9.834f,-1.704f);
    place(WetVanity,8.444f,-1.926f);
    front(-.07f,7.449f,10.928f,8.512f);
    place(WetVanity,9.432f,1.905f,pi);
    place(Dresser,10.404f,.931f,pi*.5f);
    front(2.664f,7.415f,10.935f);
    if(royal){
        // 3100 mm climb. 18 risers, 4091 mm run in a real cut-out of
        // the roof terrace, open at the kitchen gallery and eastern end.
        stairX(5.943f,10.034f,3.412f,1.272f,y,upper,18,Walnut,pine);
        for(float z:{2.818f,4.008f}){
            vec3 a(5.938f,y+.959f,z),b(10.029f,upper+.959f,z);
            line(a,b,.034f,Walnut,walnut,9,true);
            for(int j=0;j<7;j++){
                vec3 p=mix(a,b,j/6.f);
                line(p,p-up*.957f,.019f,Chrome,steel);
            }
        }
        front(4.076f,5.956f,10.951f);
        barrier({7.986f,y+1.312f,2.754f},{4.125f,2.624f,.077f});
        place(KitchenBar,8.274f,4.587f);
        place(Showcase,-4.764f,4.397f);
        place(SofaMist,-8.232f,7.03f,pi);
        place(Loveseat,-4.748f,7.034f,pi);
        place(OpenShelf,-10.544f,5.469f,-pi*.5f);
    }else{
        side(6.103f,2.723f,4.437f,3.46f);
        front(4.419f,6.102f,10.966f,8.391f);
        place(KitchenPale,8.697f,3.103f);
        side(-5.697f,4.102f,8.221f,5.975f,1.446f,finish(0,2));
        place(Study,-8.974f,4.581f);
        place(Loveseat,-8.422f,7.017f,pi);
        place(KitchenBar,8.774f,5.939f);
        place(Showcase,-3.247f,4.446f);
    }
    place(SofaLeaf,-1.868f,7.017f,pi);
    place(LongTable,3.346f,6.594f);
    place(Console,9.719f,7.303f,pi);
    place(OpenShelf,-4.984f,-3.051f,pi);
    for(float x:{-8.226f,-4.027f,1.045f,5.016f,8.717f})light(x,6.119f);
}
} // namespace isle::yard
