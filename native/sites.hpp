#pragma once
#include <array>
#include <glm/glm.hpp>

namespace isle {
using namespace glm;
struct Site { vec2 center; bool villa; int variant; };
inline constexpr std::array<Site,6> sites {{
    {{14,1195},false,0}, {{226,876},true,0}, {{-261,586},false,1},
    {{-227,-309},true,1}, {{225,-775},false,2}, {{30,-1208},false,3}
}};
inline constexpr std::array<vec2,9> springs {{
    {66,1168},{211,946},{-264,649},{-184,344},{254,119},{-182,-249},{190,-688},{-147,-885},{-11,-1184}
}};
inline constexpr vec2 strand(25.0f,1249.5f);
inline constexpr vec2 wreck(33.4f,1255.5f);
inline constexpr float wreckYaw=.41f;
inline constexpr vec2 crateOffset(int i){return {-3.88f-i*.76f,-.32f+i*.51f};}
inline constexpr float crateYaw(int i){return .31f-.53f*i;}
} // namespace isle
