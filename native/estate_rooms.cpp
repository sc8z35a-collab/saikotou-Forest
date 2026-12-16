#include "estate.hpp"
namespace isle::yard {
void Estate::partitions(){
    // Service strip across the rear of the ground floor. Short sliders
    // into each room leave a clear circulation band at the stair foot.
    for(float x:{4.371f,7.531f,9.531f,16.218f,21.47f})wallX(x,6.096f,10.094f,GF,CL);
    for(auto p:{vec4(2.441f,4.371f,3.132f,4.146f),vec4(4.371f,7.531f,5.244f,6.277f),
                vec4(7.531f,9.531f,8.058f,9.078f),vec4(9.531f,11.425f,10.057f,11.024f),
                vec4(16.226f,21.474f,18.308f,19.578f)})
        gapZ(10.081f,p.x,p.y,p.z,p.w,GF,3.2f);
    for(float x:{11.356f,13.167f,14.619f,16.172f}){
        if(x==13.167f)gapX(x,11.927f,15.74f,13.129f,14.272f,GF,3.2f);
        else if(x==14.619f)gapX(x,12.778f,15.62f,13.553f,14.537f,GF,3.2f);
        else wallX(x,11.938f,15.683f,GF,CL);
    }
    wallZ(11.927f,11.332f,13.17f,GF,CL);
    wallZ(12.794f,14.592f,16.217f,GF,CL);
    // East core, sauna and spa.
    for(int k=0;k<2;k++){
        float y=k?UF:GF;
        gapZ(6.224f,29.742f,34.967f,32.48f,33.585f,y,k?3.f:3.2f);
        gapZ(6.224f,37.467f,40.246f,37.672f,38.779f,y,k?3.f:3.2f);
    }
    wallZ(3.397f,29.821f,32.36f,GF,CL,.123f,finish(0,4),white);
    gapX(32.357f,1.073f,3.397f,2.124f,3.283f,GF,3.2f,finish(0,0));
    gapZ(2.709f,37.427f,40.282f,38.658f,39.748f,GF,3.2f);
    // Upper floor gallery. Three guest suites, walk-in wardrobes,
    // bathrooms, an office, a wet bar and the duplex owner's salon.
    for(float x:{5.544f,9.219f,16.213f,19.462f,22.437f})wallX(x,6.072f,8.718f,UF,UC);
    for(auto p:{vec4(1.241f,5.544f,4.218f,5.248f),vec4(5.544f,9.219f,6.897f,7.937f),
                vec4(9.219f,11.466f,9.775f,10.766f),vec4(16.212f,19.458f,17.292f,18.346f),
                vec4(19.462f,22.434f,20.446f,21.467f),vec4(22.437f,24.478f,22.957f,24.014f)})
        gapZ(8.712f,p.x,p.y,p.z,p.w,UF,3);
    gapZ(10.174f,1.241f,8.371f,6.778f,7.861f,UF,3.f);
    gapX(10.162f,10.164f,15.689f,11.528f,12.559f,UF,3.f);
    gapX(8.357f,10.211f,15.721f,11.528f,12.559f,UF,3.f);
    wallZ(10.168f,8.355f,10.164f,UF,UC);
    gapZ(11.428f,10.159f,13.884f,12.696f,13.68f,UF,3.f);
    wallX(13.892f,11.418f,15.657f,UF,UC);
    wallX(16.199f,11.641f,15.709f,UF,UC,.103f,finish(1,6),white);
    gapX(34.926f,6.269f,11.452f,8.022f,9.278f,UF,3.f,finish(0,3));
    wallX(24.432f,6.072f,8.713f,UF,UC,.1f,pale,white);
    // Trim the opening in the dressing room, reached from the bedroom.
    for(float c:{6.084f,9.13f})sconce({25.69f,UF+1.71f,c},-X,false,.361f);
}
void Estate::closet(vec3 p,float yaw,float w,float h,int mat){
    install(p,yaw,[&](Fitter& a){
        a.box(up*(h*.5f),{w,h,.574f},Walnut,walnut,true);
        float pitch=w/max(2.f,round(w/.568f));
        for(float u=-w*.5f+.5f*pitch;u<w*.5f;u+=pitch){
            a.box({u,h*.5f,.311f},{pitch-.009f,h-.018f,.049f},mat,white);
            a.handle({u+pitch*.339f,1.142f,.342f},up,Z,.387f);
            a.box({u,.071f,.337f},{pitch-.041f,.036f,.008f},Satin,basalt);
        }
        a.box({0,h-.115f,.342f},{w,.014f,.034f},Warm,amber);
    });
}
void Estate::lights(float l,float r,float a,float b,float y,int nx,int nz){
    for(int j=0;j<nz;++j)for(int i=0;i<nx;++i){
        vec3 p(mix(l,r,(i+.5f)/nx),y-.027f,mix(a,b,(j+.5f)/nz));
        line(p,p+up*.021f,.095f,Satin,graf,12,true);
        line(p-up*.007f,p+up*.003f,.074f,Warm,amber,12,true);
    }
}
void Estate::sofa(vec3 p,float a,float w,vec3 c){
    settee(p,a,w,c,.898f);
    for(float s:signs){
        vec3 q=p+yawed({(w*.5f-.381f)*s,.688f,-.207f},a);
        out->ellipsoid(origin+q,{.241f,.209f,.092f},Linen,s>0?latte:sage,12,7,a,.19f,s*.234f);
    }
}
void Estate::floorLamp(vec3 p){
    line(p,p+up*.057f,.185f,Copper,bronze,21,true);
    line(p,p+up*1.439f,.021f,Titanium,steel);
    out->rod(origin+p+up*1.271f,origin+p+up*1.644f,.256f,.163f,Linen,cream,20);
    sphere(p+up*1.273f,vec3(.09f),Warm,amber);
}
void Estate::gasFire(vec3 p,float a,float w,float h){
    install(p,a,[&](Fitter& b){
        b.box({0,h*.5f,0},{w,h,.413f},finish(5,5),white,true);
        b.box({0,.682f,.212f},{w-.231f,.726f,.042f},Carbon,ink);
        b.box({0,.246f,.329f},{w+.294f,.097f,.644f},finish(6,3),white,true);
        b.box({0,1.156f,.276f},{w+.146f,.073f,.401f},finish(0,3),white);
        b.plate({0,.627f,.254f},X*(w-.324f),up*.541f,Incandescent,cognac,Z);
        for(int i=0;i<14;i++){
            float x=(w-.517f)*((i+.5f)/14-.5f);
            b.sphere({x,.381f,.295f},{.088f,.057f,.064f},StoneTop,i%2?basalt:graf,8,5);
        }
        b.line({-.341f*w,.398f,.265f},{.341f*w,.398f,.265f},.019f,Warm,amber,7);
    });
}
void Estate::kitchen(vec3 p,float a,float w,vec3 tint,bool hob,bool upper){
    install(p,a,[&](Fitter& b){
        b.counter(w,.725f,.921f,tint,hob,upper);
        if(upper){
            b.box({0,1.231f,-.302f},{w,.617f,.072f},finish(2,7),white);
            b.box({0,2.32f,-.122f},{w,.487f,.456f},finish(0,0),white);
        }
        for(int k=0;k<3;k++)b.object({w*.381f,.927f,(k-1)*.126f},k%2+1,.578f);
    });
}
void Estate::bathTub(vec3 p,float w,float d,bool jets){
    soft(p+up*.253f,{w,.482f,d},.138f,finish(5,6),white,true,2);
    vec3 top=p+up*.667f;
    for(float s:signs){
        soft(top+X*(s*(w*.5f-.061f)),{.128f,.393f,d},.062f,Gel,snow,false,2);
        soft(top+Z*(s*(d*.5f-.074f)),{w-.147f,.393f,.153f},.072f,Gel,snow,false,2);
    }
    plate(p+up*.742f,X*(w-.185f),Z*(d-.241f),Pool,{.334f,.677f,.681f},up);
    for(int i=0;i<(jets?8:2);++i){
        float u=-.354f*w+.708f*w*(i%4)/3;
        vec3 a=p+vec3(u,.809f,i<4?-.5f*d+.15f:.5f*d-.15f);
        line(a-Z*.016f,a+Z*.016f,.036f,Chrome,steel,12,true);
    }
    faucet(p+vec3(.23f*w,.841f,-.36f*d),.436f,.298f);
}
void Estate::lowerWest(){
    // Laundry, service kitchen, pantry and bottle cellar.
    for(float x:{2.912f,3.83f}){
        vec3 c(x,GF+.482f,6.701f);
        soft(c,{.749f,.957f,.777f},.054f,Enamel,snow,true,2);
        ring(c+Z*.398f-up*.072f,Z,.251f,.032f,Chrome,chrome,22,8);
        line(c+Z*.389f-up*.073f,c+Z*.41f-up*.073f,.234f,Mirror,blue,22,true);
        box(c+Z*.404f+up*.324f,{.477f,.088f,.026f},Perforated,ink);
        line(c+vec3(.214f,.338f,.379f),c+vec3(.214f,.338f,.423f),.062f,Titanium,steel,10,true);
    }
    closet({2.806f,GF,8.608f},-.5f*pi,1.92f,2.683f,finish(8,1));
    kitchen({5.937f,GF,6.542f},0,2.704f,snow,true,true);
    closet({4.82f,GF,8.472f},-pi*.5f,1.956f,2.649f,finish(0,0));
    bookshelf({9.273f,GF,8.04f},pi*.5f,3.49f,2.182f,4);
    closet({8.183f,GF,6.487f},0,1.118f,2.332f);
    // Bottle racks use miniature glass bodies, corks and paper labels.
    for(float s:signs){
        float x=10.453f+.694f*s;
        box({x,GF+1.17f,8.062f},{.344f,2.331f,3.725f},finish(0,3),white,true);
        for(int j=0;j<6;j++){
            vec3 c(x-s*.132f,GF+.161f+j*.359f,8.063f);
            box(c,{.268f,.043f,3.665f},Oak,walnut);
            for(int i=0;i<15;i++){
                vec3 p=c+vec3(-s*.102f,.044f,(i-7)*.234f);
                line(p,p+up*.185f,.051f,Gel,i%3?vec3(.064f,.187f,.083f):plum,7);
                line(p+up*.026f,p+up*.104f,.052f,Linen,i%4?cream:cognac,7);
                line(p+up*.184f,p+up*.274f,.027f,Satin,bronze,6,true);
            }
        }
    }
    // Show kitchen and dining room. Island sink faces the terrace.
    kitchen({5.554f,GF,12.041f},0,3.378f,flax);
    for(int i=0;i<4;i++){
        vec3 p(4.184f+.833f*i,GF,12.738f);
        line(p,p+up*.048f,.188f,Satin,ink,13,true);
        line(p,p+up*.646f,.041f,Titanium,steel,9);
        line(p+up*.637f,p+up*.719f,.219f,Leather,cognac,16,true);
        barrier(p+up*.329f,{.373f,.66f,.373f});
    }
    closet({2.787f,GF,12.103f},-pi*.5f,3.44f,2.917f,finish(5,0));
    dinner({7.059f,GF,14.386f},pi*.5f,1.051f,2.973f,6,true,3.137f);
    dinner({18.193f,GF,14.131f},pi*.5f,1.022f,2.449f,6,true,3.172f);
    closet({11.823f,GF,13.839f},-pi*.5f,3.39f,2.786f,finish(0,2));
    bath({15.385f,GF,14.23f},1.337f,2.569f,2.447f,false,true);
    // Six seat projection room with absorptive wall ribs and toe lights.
    box({18.877f,GF+.014f,8.021f},{5.071f,.025f,3.814f},Carpet,storm);
    box({18.823f,GF+1.794f,6.16f},{4.136f,2.308f,.089f},Rubber,ink);
    plate({18.823f,GF+1.794f,6.212f},X*3.922f,up*2.138f,Mirror,{.127f,.149f,.178f},Z);
    for(float s:signs){
        for(int i=0;i<21;i++)
            box({18.844f+s*2.457f,GF+1.558f,6.233f+.179f*i},{.179f,3.043f,.109f},Linen,storm);
        box({18.844f+s*2.369f,GF+.166f,7.982f},{.036f,.014f,3.74f},Warm,amber);
    }
    for(int i=-1;i<=1;i++)for(int j=0;j<2;j++){
        vec3 p(18.821f+1.204f*i,GF+.023f,7.766f+1.245f*j);
        install(p,pi,[](Fitter& f){f.seats({},.886f,plum,graf,false);});
    }
    sofa({22.214f,GF,11.991f},0,3.613f,flax);
    sofa({20.744f,GF,14.081f},-pi*.5f,2.281f,cream);
    sofa({23.832f,GF,14.071f},pi*.5f,2.147f,ceramic);
    rug({22.35f,GF,13.872f},3.186f,2.411f,latte);
    line({22.278f,GF,13.873f},{22.278f,GF+.415f,13.873f},.347f,Walnut,walnut,18);
    line({22.278f,GF+.394f,13.873f},{22.278f,GF+.463f,13.873f},.529f,StoneTop,silk,27,true);
    barrier({22.278f,GF+.234f,13.873f},{1,.472f,1});
    object({22.233f,GF+.469f,13.86f},1,.774f);
    gasFire({25.238f,GF,13.496f},pi*.5f,2.318f,3.201f);
    picture({24.272f,2.539f,6.153f},Z,1.925f,1.326f,2);
    floorLamp({24.801f,GF,11.343f});
    lights(2.483f,11.331f,6.109f,10.097f,CL,5,2);
    lights(2.448f,11.42f,10.123f,15.677f,CL,4,3);
    lights(11.59f,25.613f,10.246f,15.76f,CL,6,3);
    lights(21.53f,29.29f,5.974f,9.084f,CL,4,2);
}
} // namespace isle::yard
