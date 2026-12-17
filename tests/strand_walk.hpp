#pragma once
#include "simulation.hpp"

// Replay two fingers on the normal touch interface. This file is compiled
// only by the host tests. There is no scripted movement in the Android game.
namespace isle {
struct StrandWalk {
    void start(Simulation& g, int fps) const {
        for (int i=0;i<24*fps;i++) g.advance(1.f/fps);
        require(g.ready() && length(plane(g.player())-strand)<.01f, "walk start");
        g.touch(0,1,.69f,.56f);
    }
    void input(Simulation& g, float t) const {
        vec2 pos=plane(g.player());
        float z=pos.y;
        // Glance up through the beach canopy, then look along the porch
        // and into a side room. Treat all offsets as screen coordinates.
        float palms=ramp(0.f,2.12f,t)*(1.f-ramp(3.22f,6.46f,t));
        float turn=ramp(1232.f,1222.f,z)*(1.f-ramp(1221.f,1209.f,z));
        float stairs=ramp(1219.f,1208.f,z);
        float inside=ramp(1206.f,1199.f,z);
        float glance=ramp(19.22f,22.84f,t);
        float yaw=-.183f-.54f*palms-.204f*turn+.183f*stairs+.92f*glance;
        float pitch=-.142f+.177f*ramp(.1f,2.92f,t)+.286f*palms
                    +.088f*turn+.036f*stairs-.173f*inside;
        vec2 pointer=g.look.p+vec2((yaw-g.save.yaw)/(2.96f*g.aspect),(g.save.pitch-pitch)/2.43f);
        require(!g.inventory && g.look.id==1,"look gesture interrupted");
        require(pointer.x>.44f && pointer.x<1.f && pointer.y>0.f && pointer.y<1.f, "offscreen drag");
        g.touch(2,1,pointer.x,pointer.y);
        if (t<.63f) return;
        if (z<=1196.14f) {
            if (g.stick.id>=0) g.touch(1,0,g.stick.p.x,g.stick.p.y);
            return;
        }
        if (g.stick.id<0) g.touch(0,0,.163f,.802f);
        float ahead=z-1.84f;
        float x=25.f-4.f*clamp((1249.5f-ahead)/23.5f,0.f,1.f)-7.f*ramp(1229.f,1210.f,ahead);
        vec2 direction=normalize(vec2(x,ahead)-pos);
        vec2 drag=vec2(dot(direction,plane(lateral(g.save.yaw))),
                       -dot(direction,plane(forward(g.save.yaw))));
        float strength=.682f+.203f*ramp(1.88f,4.71f,t)-.189f*ramp(1219.f,1208.f,z)
                       -.078f*ramp(1200.f,1196.f,z);
        drag*=.016f+.155f*strength;
        g.touch(2,0,g.stick.start.x+drag.x/g.aspect,g.stick.start.y+drag.y);
    }
    void finish(Simulation& g) const {
        g.touch(1,1,g.look.p.x,g.look.p.y);
        require(g.inCover && g.stick.id<0 && !g.inventory &&
                length(plane(g.player())-vec2(14,1196))<.3f, "walk did not reach the cabin");
    }
};
} // namespace isle
