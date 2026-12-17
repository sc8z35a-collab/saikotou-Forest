#pragma once
#include "world.hpp"

namespace isle {
// A scalar visibility field around each building. The shader offsets the
// lookup along the surface normal to sample the air in front of the mesh.
struct Interior {
    static constexpr int width=160,height=66,depth=144,volume=width*height*depth;
    static constexpr float step=.22f;
    static constexpr vec3 meters(){return vec3(width,height,depth)*step;}
    static vec3 start(const Building& h){
        return lift(h.site.center,h.base)-vec3(width*step*.5f,1.9f,depth*step*.5f);
    }
    static string asset(int n){return "world/room"+std::to_string(n)+".bin";}
};
}
