// One full island day from a fresh start. All supplies and rest must be
// obtained through the touch interface. No writes to the player or inventory.
#include "host.hpp"
#include "strand_walk.hpp"
using namespace isle;

int main() try {
    Island world;
    auto disk=localDisk("");
    world.build(disk);
    Simulation g;
    g.init(world,disk,false);
    const float morning=g.save.solar;
    StrandWalk walk;
    walk.start(g,30);
    for (int i=0;i<720;i++) {
        walk.input(g,float(i)/30);
        g.advance(1.f/30);
    }
    walk.finish(g);

    auto moveTo=[&](vec2 destination) {
        const vec2 origin(.17f,.71f);
        g.touch(0,0,origin.x,origin.y);
        for (int i=0;i<230;i++) {
            vec2 d=destination-plane(g.player());
            if (length(d)<.12f) break;
            vec2 unit=normalize(d);
            vec2 slide(dot(unit,plane(lateral(g.save.yaw)))/g.aspect,
                       -dot(unit,plane(forward(g.save.yaw))));
            vec2 p=origin+.106f*slide;
            g.touch(2,0,p.x,p.y);
            g.advance(1.f/30);
        }
        g.touch(1,0,g.stick.p.x,g.stick.p.y);
        g.advance(.55f);
        logMessage("Room walk %.2f %.2f",g.player().x,g.player().z);
        require(length(destination-plane(g.player()))<.18f && g.inCover,"indoor movement");
    };
    auto tap=[&](vec2 p) {
        require(p.x>0 && p.y>0 && p.x<1 && p.y<1,"object outside screen");
        g.touch(0,3,p.x,p.y);g.touch(1,3,p.x,p.y);
    };
    auto useNearest=[&](Form type) {
        const Item* target=nullptr;
        for (const auto& item:world.items) {
            if (item.type!=type) continue;
            if (!target || length(item.pos-g.player())<length(target->pos-g.player()))
                target=&item;
        }
        require(target!=nullptr,"missing item");
        vec2 d=plane(target->pos-g.player());
        float yaw=angleDiff(g.save.yaw,atan(d.x,-d.y));
        float x=yaw>0?.46f:.985f;
        float dest=x+yaw/(2.96f*g.aspect);
        require(dest>.44f && dest<1.f,"right drag too long");
        g.touch(0,1,x,.49f);
        g.touch(2,1,dest,.49f+(.184f+g.save.pitch)/2.43f);
        g.touch(3,1,0,0);
        g.advance(.49f);
        g.makeFrame();
        vec3 screen=g.frame.view.screen(target->pos+up*.095f);
        require(screen.z>0,"target behind player");
        tap(vec2(screen));
        if (type==WovenBed) {
            require(g.rest>0,"cannot use bed");
            g.advance(1);g.advance(1);g.advance(1);
        } else {
            require(g.gone[target->id]>g.save.elapsed,"failed to collect table supplies");
            g.advance(.8f);
        }
    };
    auto consume=[&](Slot slot) {
        int n=g.save.stock[slot];
        require(n>0,"out of supplies");
        g.touch(0,1,.73f,.62f);g.advance(.77f);g.touch(1,1,.73f,.62f);
        require(g.inventory,"bag did not open");
        tap(slotCenter(slot,g.aspect));
        require(!g.inventory && g.save.stock[slot]==n-1,"supply use");
        g.advance(1);
    };

    moveTo({14,1194.65f});
    useNearest(Flask);useNearest(Ration);
    require(g.save.stock[Water]==3 && g.save.stock[Meal]==1,"table stock");
    moveTo({20,1194.65f});
    int restCount=0;
    bool night=false,rain=false;
    for (int i=0;i<2000 && g.save.solar<morning+24;i++) {
        g.advance(1);
        float hour=fmod(g.save.solar,24.f);
        night|=hour<5.5f || hour>18.5f;
        rain|=g.storm>.8f;
        if (g.save.vitals.eating<.4f) consume(Meal);
        if (g.save.vitals.drinking<.43f) consume(Water);
        if ((restCount==0 && g.save.solar>=20.f) || (restCount==1 && g.save.solar>=26.f)) {
            useNearest(WovenBed);
            ++restCount;
        }
        require(g.save.vitals.health>.98f && g.respawn==0 && g.inCover,"failed to stay well");
    }
    require(g.save.solar>=morning+24 && restCount==2 && night && rain,"day not completed");
    require(!g.save.stock[Meal] && g.save.stock[Water]<3,"unused supplies");
    logMessage("A full day via touch: %.2f hours, %d rests, health %.2f, food %.2f, water %.2f",
               g.save.solar-morning,restCount,g.save.vitals.health,
               g.save.vitals.eating,g.save.vitals.drinking);
    return 0;
} catch (const std::exception& e) {
    logMessage("Day test failed: %s",e.what());
    return 1;
}
