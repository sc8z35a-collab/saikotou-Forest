#include "host.hpp"
#include "solarium.hpp"
#include "simulation.hpp"
#include <filesystem>
using namespace isle;
namespace fs=std::filesystem;
int main(int argc,char** argv)try{
    require(argc==2,"residences OUTPUT");
    auto path=fs::path(argv[1])/"residential";
    fs::create_directories(path);
    auto disk=localDisk(path.string());
    Island map;map.build(disk);
    Simulation sim;sim.init(map,disk,false);
    int steps=0,bad=0,passed=0;
    require(map.initialItems==7995||map.itemCount==7995,"save ids changed");
    for(auto& item:map.items){
        require(item.id>=0&&map.items[item.id].id==item.id,"misnumbered item");
    }
    for(int k=0;k<11;++k)try{
        auto& v=map.fleet[firstCivil+k];

        vec3 origin=lift(v.site.center,v.base);
        sim.restart(false);sim.overlay=0;
        int beginStep=steps;
        auto start=[&](float x,float z){
            sim.save.position=map.land.point(plane(origin)+vec2(x,z));
            if(k<8)sim.save.position.y=pontoon;
            sim.camBase=sim.player().y;
        };
        auto go=[&](float x,float z,float y=-100.f){
            vec2 aim=plane(origin)+vec2(x,z);
            int n=192+int((k==2?273:95)*distance(plane(sim.player()),aim));
            while(n-->0){
                vec3 old=sim.player();
                auto dir=aim-plane(old);
                if(length(dir)<.041f)break;
                sim.save.yaw=atan(dir.x,-dir.y);
                sim.moveAxis=vec2(0,-clamp(length(dir)*1.87f,.21f,.54f));
                sim.walkStep(1.f/60.f);steps++;
                if(distance(old,sim.player())>.392f||sim.inWater){
                    vec3 p=sim.player()-origin;
                    logMessage("Discontinuity %.3f at %.3f %.3f %.3f",distance(old,sim.player()),p.x,p.y,p.z);
                    throw std::runtime_error("discontinuous walk");
                }
                if(steps%15==0){
                    auto view=sim.follow();
                    require(std::isfinite(length(view.eye))&&distance(view.eye,sim.player())<4.8f,"invalid follow camera");
                    if(k==2&&map.lowHeadroom(plane(sim.player()),sim.player().y)>.94f)
                        require(view.eye.y<origin.y+civil[k].height+.167f,"GT camera above roof");
                }
            }
            vec3 p=sim.player()-origin;
            if(n<0||(y>-99&&abs(p.y-y)>.091f)){
                logMessage("Position (%.3f, %.3f, %.3f) goal (%.3f, %.3f, %.3f)",p.x,p.y,p.z,x,y,z);
                vec2 probe=plane(sim.player())+.037f*safe2(aim-plane(sim.player()));
                float bottom=map.ground(probe,sim.player().y)+.024f,hh=1.707f-.524f*map.lowHeadroom(probe,bottom);
                for(auto& r:v.walls)if(r.intersects(probe,bottom,hh,.268f)){
                    auto c=.5f*(r.hi+r.lo)-origin,d=r.hi-r.lo;
                    logMessage("Contact wall (%.3f %.3f %.3f) size %.3f %.3f %.3f",c.x,c.y,c.z,d.x,d.y,d.z);
                }
                for(auto& r:v.rails)if(r.blocks(probe,bottom,hh,.268f)){
                    auto c=r.start-plane(origin);
                    logMessage("Contact rail start %.3f %.3f edge %.3f %.3f",c.x,c.y,r.edge.x,r.edge.y);
                }
                throw std::runtime_error("incomplete walk");
            }
        };
        auto settle=[&](){
            sim.moveAxis=vec2(0);
            for(int i=0;i<40;i++)sim.walkStep(1.f/60.f);
            sim.makeFrame();
        };
        auto resume=[&](){
            settle();
            require(sim.beneathRoof()&&sim.inCover,"missing shelter");
            sim.storm=.966f;sim.makeFrame();
            require(sim.frame.shelterCount>0&&sim.frame.shelterCount<=Frame::maxRoofs,"rain under cover");
            require(sim.store(),"could not save");
            Simulation other;other.init(map,disk);
            require(other.inCover&&!other.inWater&&other.ready()&&other.player()==sim.player(),"position changed on resume");
        };
        auto tapUse=[&](bool sleep){
            settle();
            auto& points=sleep?v.bunks:v.taps;
            vec3 origin0=sim.player(),goal{};
            float best=7;
            for(auto p:points){
                float d=distance(sim.player()+up*.795f,p);
                if(d<best){goal=p;best=d;}
            }
            require(best<2.15f,"fixture not reachable");
            vec3 d=goal-origin0;
            sim.save.yaw=atan(d.x,-d.z);sim.save.pitch=sleep?-.293f:-.177f;
            sim.save.vitals.drinking=.532f;sim.makeFrame();
            auto q=sim.frame.view.screen(goal);
            require(q.z>.005f&&q.x>.005f&&q.y>.005f&&q.x<.995f&&q.y<.995f,"fixture not on screen");
            sim.touch(0,1,q.x,q.y);sim.touch(1,1,q.x,q.y);
            if(sleep)require(sim.rest>2.5f,"bunk touch failed");
            else require(sim.save.vitals.drinking>.995f,"tap touch failed");
            for(int i=0;i<164;i++)sim.advance(1.f/60.f);
            require(distance(sim.player(),origin0)<.081f,"fixture moved player");
        };
        vec3 lo(100),hi(-100),inner(0);
        size_t tri=0;
        for(auto g:{&v.geo.solid,&v.cabin,&v.glass}){
            require(!g->vertices.empty()&&!g->indices.empty(),"missing exterior, interior or glazing");
            tri+=g->indices.size()/3;
            for(auto& x:g->vertices){
                vec3 p=x.p-origin;
                require(std::isfinite(length(p))&&std::isfinite(length(x.uv))&&abs(length(x.n)-1)<.0015f,"invalid vertex");
                lo=min(lo,p);hi=max(hi,p);
                if(g==&v.cabin)inner=max(inner,abs(p));
            }
            for(auto i:g->indices)require(i<g->vertices.size(),"index overflow");
        }
        auto size=hi-lo;
        logMessage("Site %d: %zu triangles; dimensions %.3f x %.3f x %.3f m incl steps, %zu decks %zu walls %zu rails",
           k+1,tri,size.z,size.x,size.y,v.floors.size(),v.walls.size(),v.rails.size());
        if(k<8){
            auto& c=civil[k];
            logMessage("  extrema x %.3f .. %.3f, y %.3f .. %.3f, z %.3f .. %.3f. Inside %.3f %.3f %.3f",
                lo.x,hi.x,lo.y,hi.y,lo.z,hi.z,inner.x,inner.y,inner.z);
            require(abs(size.z-c.length)<.066f&&abs(hi.y-c.height)<.026f,"hull length or height");
            require(abs(lo.y+v.base+.39f)<.021f,"submerged draft");
            require(abs(-lo.x-.5f*c.beam)<.046f,"breadth at widest fitting");
            require(inner.x<=.5f*c.width+.064f&&inner.y<=c.height+.02f&&inner.z<c.length,"interior outside hull");
            float y=c.floor,z=c.entry;
            start(4.32f,z);go(.167f,z,y);resume();
            switch(k){
                case 0:go(-.684f,3.66f);go(-.662f,4.481f);tapUse(false);go(-.049f,4.677f);go(0,7.136f,y);tapUse(true);break;
                case 1:go(.031f,1.462f);go(.017f,3.086f);go(-.44f,3.097f);tapUse(false);go(.039f,3.461f);go(.034f,5.397f,y);tapUse(true);break;
                case 2:go(.02f,3.783f,y);go(0,4.79f);go(-.381f,4.812f);tapUse(false);go(.042f,z);break;
                case 3:go(0,1.637f);go(0,3.036f);go(-.509f,3.053f);tapUse(false);go(0,3.236f);go(.054f,5.186f,y);tapUse(true);break;
                case 4:go(.334f,3.007f);go(.438f,z);go(.159f,4.851f);go(.181f,5.366f,y);tapUse(false);go(.262f,4.612f);tapUse(true);break;
                case 5:go(.421f,z);go(.114f,2.924f);go(.006f,3.933f);tapUse(false);tapUse(true);break;
                case 6:go(.137f,5.396f,y);tapUse(true);go(.023f,4.298f);go(-.389f,4.291f);go(-.411f,3.607f);tapUse(false);go(-.386f,4.27f);go(.068f,4.283f);break;
                case 7:go(.045f,3.834f);go(-.121f,4.162f);tapUse(false);go(.151f,4.634f);go(.106f,6.327f,y);go(.229f,6.921f);go(.595f,7.172f);go(.712f,7.398f,y);tapUse(true);go(.232f,7.016f);go(.187f,6.541f);go(.081f,5.111f);break;
            }
            if(k==4)go(.358f,4.166f);
            if(k==5)go(.139f,2.907f);
            go(.126f,z,y);go(4.157f,z,y);
            require(!sim.beneathRoof(),"shelter outside cabin");
        }
        if(k==8){
            start(4.869f,3.276f);go(.719f,3.276f,.45f);resume();
            go(.765f,2.825f,.45f);go(.771f,.597f,2.45f);go(-.218f,.603f,3.05f);
            go(-.104f,2.727f,3.05f);go(-.647f,3.322f);go(-.654f,5.263f,3.05f);
            resume();tapUse(true);
            go(-.655f,3.321f);go(-.11f,2.741f);go(-.11f,.598f,3.05f);
            go(.783f,.59f,2.45f);go(.769f,3.172f,.45f);
            go(.781f,4.617f);go(.691f,6.954f,.45f);go(.068f,7.149f);go(0,9.103f,.45f);
            go(0,7.071f);go(.683f,6.921f);go(.785f,3.29f);go(4.696f,3.276f,0);
        }
        if(k==9){
            start(7.333f,9.167f);go(7.341f,5.143f,.45f);go(7.624f,3.432f,.45f);resume();
            go(7.62f,.672f,1.997f);go(6.512f,.675f,1.997f);go(6.513f,3.413f,3.35f);resume();
            go(6.507f,6.325f,3.35f);go(9.164f,6.21f,3.35f);go(6.487f,6.25f);go(6.489f,3.452f);
            go(5.498f,3.415f);go(5.546f,5.108f);tapUse(true);go(5.488f,3.348f);
            go(2.432f,3.385f);go(2.43f,2.398f);go(1.926f,2.415f);go(1.93f,1.31f);go(1.914f,2.409f);go(2.424f,2.435f);go(2.421f,3.364f);
            go(6.482f,3.418f);go(6.512f,.666f,1.997f);go(7.621f,.676f,1.997f);go(7.616f,3.584f,.45f);
            go(4.063f,3.627f);go(4.027f,2.526f);go(2.331f,2.562f);go(4.028f,2.546f);go(4.067f,3.585f);
            go(7.345f,3.593f);go(7.346f,8.786f,0);
        }
        if(k==10){
            using namespace yard::court;
            start(5.321f,6.957f);go(4.906f,6.026f);go(4.024f,4.031f,low);go(3.606f,2.853f,low);
            go(3.223f,2.017f,low);resume();
            auto flight=[&](bool climb){
                for(int i=0;i<count;++i){
                    int j=climb?i:count-i-1;
                    vec3 p=stair((j+.5f)/count);
                    go(p.x,p.z,mix(low,high,(j+1.f)/count));
                }
            };
            flight(true);
            go(3.303f,-2.377f,high);go(3.318f,-3.034f,high);resume();
            go(4.575f,-3.016f);go(5.412f,-2.161f);go(5.464f,-.244f);go(8.858f,-.161f);tapUse(true);
            go(11.971f,-.17f,high);go(8.426f,-.154f);go(5.444f,-.223f);go(5.437f,-2.321f);go(4.508f,-3.109f);go(3.343f,-3.11f);
            go(1.084f,-2.66f,high);go(.992f,-3.836f,high);tapUse(true);
            go(1.037f,-2.696f);go(3.318f,-2.624f);go(3.376f,-2.314f);
            flight(false);
            go(3.123f,2.181f,low);go(1.846f,2.247f);go(-2.71f,1.781f,low);
            go(.679f,2.184f);go(3.173f,2.136f);go(3.614f,2.881f);go(4.044f,4.172f);go(5.228f,6.806f,0);
        }
        passed++;
        logMessage("  Passed continuous journey in %d walking steps",steps-beginStep);
    }catch(const std::exception& e){
        logMessage("FAILED site %d: %s",k+1,e.what());bad++;
    }
    logMessage("%d sites passed, %d failures; %d simulation steps",passed,bad,steps);
    return bad?1:0;
}catch(const std::exception& e){logMessage("%s",e.what());return 1;}
