#include "estate.hpp"
namespace isle::yard {
void Estate::sauna(vec3 p){
    install(p,0,[](Fitter& a){
        for(int i=0;i<5;++i){
            a.box({0,.483f,.114f*i},{2.118f,.063f,.105f},Walnut,pine);
            a.box({0,.296f,.529f+.094f*i},{2.118f,.051f,.086f},Walnut,pine);
        }
        for(int k=-1;k<=1;k++){
            a.box({k*.846f,.218f,.236f},{.076f,.481f,.459f},Oak,walnut);
            a.box({k*.847f,.132f,.712f},{.054f,.29f,.388f},Oak,walnut);
        }
        a.barrier({0,.218f,.354f},{2.064f,.452f,.953f});
        for(int i=0;i<15;i++)a.box({0,.741f+.147f*i,-.086f},{2.239f,.139f,.046f},Walnut,pine);
        a.box({0,2.922f,.016f},{2.148f,.031f,.114f},Warm,amber);
        a.box({-.748f,.368f,1.719f},{.514f,.736f,.551f},finish(3,1),white,true);
        for(int i=0;i<18;i++){
            float a0=i*2.4f,r=.189f*sqrt((i+.5f)/18);
            a.sphere({-.748f+r*cos(a0),.743f+.044f*sin(i*3.73f),1.719f+r*sin(a0)},
                {.079f,.06f,.088f},StoneTop,graf,7,5);
        }
        a.box({-.748f,.516f,1.41f},{.524f,.046f,.06f},Walnut,pine);
        a.line({-.773f,.004f,1.117f},{-.773f,.261f,1.117f},.138f,Oak,walnut,14,true);
        a.line({-.811f,.217f,1.117f},{-.563f,.476f,1.116f},.021f,Walnut,pine);
    });
}
void Estate::lowerEast(){
    sauna({31.104f,GF,1.254f});
    bathTub({33.817f,GF,1.889f},2.072f,1.383f,true);
    bath({30.999f,GF,4.689f},2.214f,2.336f,2.639f,false,true);
    glazing({33.343f,3.417f},{33.343f,4.784f},GF,3.341f);
    vec3 c(34.829f,GF,3.984f);
    line(c+up*.692f,c+up*2.347f,.022f);
    line(c+up*2.347f,c+up*2.347f-X*.539f,.024f);
    line(c+up*2.307f-X*.54f,c+up*2.347f-X*.54f,.184f,Chrome,chrome,15,true);
    box({34.039f,GF+.023f,4.077f},{1.27f,.036f,1.681f},finish(4,5),white);
    // Battery packs and isolated switch cabinet behind the training room.
    for(float x:{38.094f,39.079f,39.869f}){
        soft({x,GF+.953f,1.516f},{.659f,1.902f,.646f},.069f,Enamel,snow,true);
        box({x,GF+1.312f,1.839f},{.541f,.186f,.016f},Rubber,graf);
        for(int i=-3;i<=3;i++){
            box({x+i*.06f,GF+1.312f,1.851f},{.037f,.083f,.008f},Marker,ice);
            box({x+i*.069f,GF+.276f,1.836f},{.028f,.087f,.014f},Perforated,graf);
        }
    }
    // Rubber base on the running machine and a vertical weight rack.
    box({38.348f,GF+.118f,4.099f},{.845f,.231f,2.087f},Rubber,graf,true);
    box({38.348f,GF+.24f,4.227f},{.701f,.021f,1.691f},finish(3,0),white);
    for(float s:signs){
        vec3 p(38.349f+s*.412f,GF+.073f,3.223f);
        line(p,p+up*1.147f+Z*.254f,.038f,Chrome,steel,11,true);
        line(p+up*1.147f+Z*.25f,p+up*1.126f+Z*.723f,.049f,Rubber,ink);
    }
    box({38.349f,GF+1.277f,3.491f},{.929f,.337f,.172f},Rubber,graf);
    plate({38.349f,GF+1.288f,3.584f},X*.59f,up*.219f,Screen,jade,Z);
    box({39.831f,GF+.446f,4.37f},{.493f,.923f,2.111f},Satin,storm,true);
    for(int i=0;i<7;i++)for(int j=0;j<2;j++){
        vec3 p(39.59f,GF+.524f+j*.354f,3.643f+i*.237f);
        line(p-X*.156f,p+X*.156f,.031f,Chrome,chrome);
        for(float s:signs)line(p+X*(s*.079f),p+X*(s*.149f),.08f+.005f*i,Rubber,ink,10,true);
    }
    // East bar, linen lounge, coffee service and limestone hearth.
    kitchen({31.125f,GF,6.743f},0,2.166f,walnut,false,false);
    for(float x:{30.49f,31.211f,31.917f}){
        line({x,GF,7.564f},{x,GF+.696f,7.564f},.052f,Copper,bronze,10);
        line({x,GF+.66f,7.564f},{x,GF+.743f,7.564f},.197f,Leather,cognac,12,true);
        barrier({x,GF+.35f,7.564f},{.364f,.69f,.372f});
    }
    sofa({32.432f,GF,9.927f},pi,2.66f,flax);
    sofa({37.746f,GF,9.892f},pi,3.12f,silk);
    soft({32.411f,GF+.291f,8.897f},{1.33f,.552f,.677f},.083f,finish(2,4),white,true);
    object({32.716f,GF+.57f,8.86f},1,.849f);
    soft({37.677f,GF+.291f,8.779f},{1.647f,.492f,.681f},.078f,finish(5,5),white,true);
    gasFire({39.543f,GF,6.564f},0,1.284f,3.2f);
    floorLamp({39.566f,GF,10.75f});
    lights(29.74f,40.195f,6.251f,11.391f,CL,5,3);
    lights(29.941f,34.827f,1.279f,6.217f,CL,3,3);
    lights(37.539f,40.148f,1.236f,6.152f,CL,2,3);
}
void Estate::suites(){
    auto sleep=[&](float x,float z,float w,float a,vec3 cover){
        install({x,UF,z},a,[&](Fitter& f){
            f.berth({0,0,0},w,2.082f,walnut,cover);
            for(float s:signs){
                vec3 c((w*.5f+.428f)*s,.257f,.707f);
                f.soft(c,{.61f,.505f,.684f},.042f,finish(5,7),white,true);
                f.line(c+up*.267f,c+up*.526f,.028f,Copper,bronze);
                f.line(c+up*.468f,c+up*.689f,.153f,Linen,cream,14);
                f.sphere(c+up*.488f,{.089f,.08f,.089f},Warm,amber);
            }
            f.box({0,1.316f,1.142f},{w+1.846f,2.59f,.071f},finish(0,2),white,true);
            f.box({0,1.648f,1.071f},{w+1.653f,.021f,.033f},Warm,amber);
        });
    };
    // Master suite, dressing and glazed bath overlooking the east garden.
    sleep(39.047f,9.031f,1.961f,-pi*.5f,latte);
    rug({38.518f,UF,9.037f},2.975f,3.892f,flax);
    picture({35.036f,UF+1.539f,10.253f},X,1.139f,1.359f,1);
    closet({39.718f,UF,3.559f},pi*.5f,4.581f,2.702f);
    closet({37.933f,UF,3.005f},-.5f*pi,3.497f,2.711f);
    soft({38.841f,UF+.279f,1.494f},{1.017f,.509f,.573f},.088f,Leather,sage,true);
    bathTub({31.59f,UF,2.203f},2.148f,1.197f,true);
    bath({33.897f,UF,2.446f},1.849f,2.583f,2.513f,true,true);
    kitchen({31.201f,UF,5.744f},pi,2.334f,flax,false,false);
    plate({31.12f,UF+1.684f,6.142f},-X*1.951f,up*1.207f,Mirror,steel,-Z);
    sofa({31.292f,UF,7.184f},0,2.084f,cream);
    soft({31.788f,UF+.231f,9.122f},{1.493f,.409f,.757f},.04f,finish(6,4),white,true);
    object({31.53f,UF+.441f,9.127f},0,.941f);
    floorLamp({30.377f,UF,10.438f});
    // Corner guest suite with west storage, adjacent south and north rooms.
    sleep(4.328f,11.463f,1.906f,pi,sage);
    rug({4.198f,UF,13.041f},3.263f,3.921f,silk);
    closet({1.676f,UF,14.047f},-.5f*pi,2.281f,2.748f,finish(0,0));
    chair({6.901f,UF,13.894f},.77f,flax);
    picture({8.268f,UF+1.632f,14.199f},-X,1.592f,1.147f,3);
    closet({9.194f,UF,10.711f},0,1.356f,2.721f,finish(0,4));
    closet({8.769f,UF,14.146f},-.5f*pi,2.419f,2.811f,finish(0,4));
    closet({9.759f,UF,14.156f},pi*.5f,2.462f,2.811f,finish(0,4));
    install({11.584f,UF,12.63f},pi,[](Fitter& f){f.berth({0,0,0},1.665f,2.066f,walnut,blue);});
    picture({11.687f,UF+2.131f,11.496f},Z,1.393f,.693f,2);
    floorLamp({10.759f,UF,14.861f});
    install({2.519f,UF,7.339f},pi*.5f,[](Fitter& f){f.berth({0,0,0},1.47f,2.046f,pine,plum);});
    closet({4.641f,UF,6.549f},0,1.368f,2.743f);
    bathTub({6.574f,UF,7.059f},1.637f,1.223f,false);
    bath({8.266f,UF,7.366f},1.464f,2.259f,2.431f,false,true);
    bath({10.306f,UF,7.369f},1.926f,2.358f,2.475f,true,true);
}
void Estate::upstairs(){
    kitchen({17.831f,UF,6.576f},0,2.79f,pine,false,true);
    workstation({20.913f,UF,6.581f},0,2.48f);
    bath({23.471f,UF,7.42f},1.748f,2.19f,2.389f,false,true);
    dinner({18.238f,UF,13.775f},pi*.5f,.96f,2.244f,6,true,2.976f);
    sofa({22.096f,UF,11.961f},0,3.443f,flax);
    sofa({20.812f,UF,13.619f},-pi*.5f,2.174f,sage);
    soft({22.794f,UF+.317f,13.725f},{1.46f,.418f,.926f},.064f,finish(4,4),white,true);
    object({22.524f,UF+.535f,13.824f},2,.795f);
    screenWall({25.401f,UF,13.76f},pi*.5f,2.431f,2.731f);
    plant({24.825f,UF,15.171f},1.76f);
    bookshelf({27.585f,UF,5.397f},0,3.486f,2.347f,6);
    lights(1.212f,11.261f,6.078f,9.997f,UC,6,2);
    lights(1.256f,25.398f,10.269f,15.719f,UC,11,3);
    lights(16.262f,25.524f,6.04f,9.94f,UC,6,2);
    lights(25.848f,29.577f,5.29f,8.861f,UC,2,2);
    lights(29.798f,40.194f,1.091f,6.119f,UC,5,3);
    lights(29.798f,40.196f,6.278f,11.458f,UC,5,3);
}
} // namespace isle::yard
