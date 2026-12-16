#include "tower.hpp"
namespace isle::yard {
void Tower::place(Unit type,float x,float z,float yaw,float rise){
    auto& model=room.pieces[type];
    auto& temp=objects[type];
    if(model.poses.empty()){
        temp.site={{0,0},true,0};
        Estate q(temp);
        catalogue(type,q);
        model.mesh=std::move(temp.geo.solid);
        model.glass=std::move(temp.glass);
        for(auto batch:{&model.mesh,&model.glass})
            for(auto& vert:batch->vertices)model.bounds=max(model.bounds,length(vert.p));
        model.bounds+=.02f;
        model.outdoor=type==Lounge||type==Fern||type==Patio||type==Citrus;
        require(!model.mesh.indices.empty(),"missing tower furniture");
    }
    vec3 base=origin+vec3(x,y+rise,z);
    mat3 rot(lateral(yaw),up,-forward(yaw));
    model.poses.emplace_back(base,yaw,vec3(1),.957f+.064f*fract(7.312f*x+z+.367f*y));
    for(auto v:temp.bunks)room.bunks.push_back(base+rot*v);
    for(auto v:temp.taps)room.taps.push_back(base+rot*v);
    for(auto& r:temp.walls){
        vec3 width=r.hi-r.lo;
        vec3 size=abs(rot[0])*width.x+up*width.y+abs(rot[2])*width.z;
        room.wall(base+rot*((r.lo+r.hi)*.5f),size,r.camera);
    }
    for(auto& r:temp.rails)
        room.rails.push_back({plane(base)+rotate2(r.start,yaw),rotate2(r.edge,yaw),base.y+r.y0,base.y+r.y1,r.width,r.camera});
}
void Tower::catalogue(Unit type,Estate& q){
    auto horizontal=[&](float h,float z,float w,float d,int mat,vec3 c){
        q.box({0,h,z},{w,.043f,d},mat,c);
    };
    if(type<=TeaBed){
        if(type==TeaBed){
            for(int k=0;k<3;k++){
                vec3 m((k-1)*.871f,.036f,0);
                q.box(m,{.868f,.074f,1.803f},Linen,{.711f,.719f,.478f});
                for(float s:signs)q.box(m+X*s*.417f+up*.036f,{.037f,.009f,1.796f},Linen,sage);
            }
            q.cushion({0,.135f,0},{1.12f,.131f,2.022f},cream,.062f);
            q.cushion({0,.234f,-.238f},{1.264f,.151f,1.607f},sage,.067f);
            q.cushion({0,.274f,.735f},{.634f,.141f,.323f},snow,.061f);
            q.barrier({0,.158f,0},{1.125f,.31f,1.996f});
            q.room.bunks.push_back({0,.283f,0});
            return;
        }
        float w=type==Single?1.19f:type==Daybed?1.38f:1.737f;
        vec3 duvet=type==Single?sage:type==DoublePine?plum:type==DoubleAsh?latte:type==Daybed?blue:flax;
        q.berth({},w,2.023f,type==DoubleCocoa?walnut:pine,duvet);
        q.rug({0,.004f,-.224f},w+.721f,2.16f,flax);
        if(type>DoubleAsh)return;
        for(float s:signs){
            vec3 p(s*1.127f,.219f,.753f);
            q.soft(p,{.384f,.441f,.5f},.04f,Walnut,walnut,true);
            q.box(p+Z*.251f+up*.067f,{.313f,.164f,.037f},finish(5,6),latte);
            q.line(p+up*.219f,p+up*.443f,.015f,Copper,bronze);
            q.line(p+up*.441f,p+up*.666f,.127f,Linen,flax,16,true);
            q.sphere(p+up*.447f,{.081f,.093f,.081f},Warm,amber,10,6);
        }
        q.box({0,.91f,1.113f},{2.706f,1.802f,.079f},type==DoublePine?finish(0,2):finish(1,7),white,true);
        q.box({0,1.741f,1.069f},{2.502f,.021f,.009f},Warm,amber);
        return;
    }
    if(type<=Loveseat){
        float w=type==Loveseat?1.687f:2.413f;
        q.sofa({},0,w,type==SofaEarth?latte:type==SofaLeaf?sage:type==Loveseat?clay:flax);
        q.rug({0,0,.656f},w+.264f,1.928f,type==SofaLeaf?latte:silk);
        q.soft({0,.349f,.872f},{w*.593f,.066f,.49f},.032f,finish(5,5),white);
        q.box({0,.165f,.871f},{w*.39f,.326f,.364f},Walnut,walnut,true);
        q.object({.238f,.383f,.824f},1,.632f);
        q.object({-.207f,.384f,.855f},2,.733f);
        return;
    }
    switch(type){
    case KitchenPale:case KitchenSmoked:case KitchenBar:{
        const float w=type==KitchenBar?3.036f:2.157f;
        q.counter(w,.671f,.884f,type==KitchenSmoked?walnut:pine,true,type!=KitchenBar);
        if(type!=KitchenBar){
            q.box({0,1.234f,-.307f},{w,.66f,.047f},finish(5,1),white);
            q.box({0,2.263f,-.145f},{w,.506f,.388f},finish(0,4),flax);
            q.box({.549f,1.517f,-.094f},{.668f,.085f,.57f},Satin,steel);
        }else for(int i=0;i<3;i++)q.shade({(i-1)*.79f,2.53f,0},.714f,.128f,true);
        break;
    }
    case Wetroom:
        q.bath({},1.74f,1.604f,2.5f,true,true);
        q.plate({0,1.741f,-.642f},X*.623f,up*.631f,Mirror,steel,Z);
        q.line({-.803f,.766f,-.612f},{-.803f,.766f,.069f},.018f);
        break;
    case WetVanity:
        q.bath({},1.586f,1.405f,2.512f,false,false);
        q.object({.551f,.839f,-.408f},1,.692f);
        break;
    case BathDeep:
        q.bathTub({},1.892f,.924f,true);
        horizontal(.874f,.235f,.224f,.508f,Walnut,pine);
        break;
    case Dresser:q.closet({},0,1.476f,2.439f,finish(0,3));break;
    case OpenShelf:q.bookshelf({},0,1.548f,2.38f,4);break;
    case Study:q.workstation({},0,1.763f);break;
    case RoundTable:q.dinner({},pi*.5f,.832f,1.363f,4,true,2.534f);break;
    case LongTable:q.dinner({},pi*.5f,.917f,2.323f,6,true,2.533f);break;
    case SoftChair:q.chair({},0,sage,true);break;
    case Patio:{
        for(float s:signs){
            vec3 p=X*(s*.674f);
            for(float j:signs)for(float k:signs){
                vec3 a=p+X*(j*.196f)+Z*(k*.197f);
                q.line(a,a+up*.399f,.017f,Titanium,steel,6);
            }
            q.soft(p+up*.398f,{.519f,.097f,.497f},.042f,Walnut,pine,true);
            q.cushion(p+up*.491f,{.513f,.124f,.488f},cream,.048f);
            q.soft(p+up*.682f+X*(.223f*s),{.12f,.478f,.512f},.052f,Linen,silk,true);
        }
        q.line({},up*.495f,.061f,Titanium,steel);
        q.line(up*.486f,up*.547f,.299f,StoneTop,snow,13,true);
        q.barrier(up*.256f,{.477f,.515f,.489f},false);
        q.object(up*.558f,1,.446f);
        break;
    }
    case Fern:q.plant({},1.041f);q.barrier(up*.244f,{.262f,.465f,.262f},false);break;
    case Citrus:{
        q.out->rod({},{0,.42f,0},.183f,.263f,finish(6,2),white,14,true);
        q.line(up*.412f,up*1.16f,.035f,Walnut,walnut,7);
        q.barrier(up*.224f,{.405f,.454f,.405f},false);
        for(int i=0;i<29;i++){
            float a=2.4f*i;
            vec3 tip=ray(a,1.049f+.481f*cos(i*.63f),.347f-.115f*cos(i*.617f));
            vec3 twig=mix(tip,up*.858f,.584f);
            q.line(up*.769f,twig,.009f,Walnut,walnut,4);
            vec3 r=ray(a+1.571f,.041f,.113f);
            vec3 m=mix(twig,tip,.547f);
            vec3 green=vec3(.174f,.351f,.145f)*(.796f+.298f*cos(i*.427f));
            q.face(twig,m-r,tip,m+r,Satin,green,safe(tip-up*.769f));
            if(i%7==0)q.sphere(twig,{.046f,.051f,.046f},Gel,clay,6,4);
        }
        break;
    }
    case Runner:q.rug({},2.207f,1.084f,latte);break;
    case Showcase:{
        for(float s:signs)q.box({s*.867f,1.165f,0},{.048f,2.33f,.404f},Walnut,walnut);
        for(int j=0;j<=5;j++){
            float h=.089f+j*.447f;
            horizontal(h,0,1.719f,.408f,Walnut,walnut);
            q.box({0,h-.017f,.18f},{1.701f,.009f,.014f},Warm,amber);
            if(j==5)break;
            for(int i=0;i<10;i++){
                vec3 p((i-4.5f)*.16f,h+.022f,0);
                q.line(p,p+up*.213f,.055f,Gel,(j+i)%4==0?plum:sage*.63f,8);
                q.line(p+up*.219f,p+up*.301f,.027f,Copper,bronze,6,true);
                q.line(p+up*.043f,p+up*.139f,.056f,Linen,cream,8);
            }
        }
        q.barrier(up*1.13f,{1.776f,2.226f,.417f});
        break;
    }
    case Gallery:q.picture({0,1.496f,0},Z,1.79f,1.161f,2);break;
    case ScreenSet:q.screenWall({},0,2.296f,2.513f);break;
    case Console:
        q.box({0,.424f,0},{1.674f,.802f,.446f},finish(0,4),white,true);
        horizontal(.849f,0,1.739f,.507f,finish(5,5),white);
        q.object({.434f,.875f,0},1,1.16f);q.object({-.32f,.874f,0},2,.972f);
        break;
    case Lounge:q.chair({},0,flax,false);break;
    case SpaBench:q.sauna({0,0,-1.016f});break;
    case Fitness:{
        q.box({0,.149f,0},{.794f,.274f,1.837f},Rubber,graf,true);
        q.box({0,.292f,0},{.684f,.036f,1.678f},finish(3,0),white);
        for(float s:signs){
            vec3 p=X*(s*.389f)-Z*.771f;
            q.line(p,p+up*1.342f+Z*.17f,.043f,Titanium,steel,10);
            q.line(p+up*1.156f+Z*.156f,p+up*1.121f+Z*.592f,.037f,Rubber,ink,10,true);
        }
        q.box({0,1.346f,-.591f},{.826f,.384f,.125f},Satin,coal);
        q.plate({0,1.357f,-.521f},X*.676f,up*.278f,Screen,ice,Z);
        break;
    }
    default:break;
    }
}
} // namespace isle::yard
