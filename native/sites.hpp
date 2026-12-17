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
// Individual coconut trees near openings in the canopy. Heights and lean
// directions vary independently. Keep the wreck and the entrances visible.
struct PalmSite {vec2 foot; float lean, spread, height, shade;};
inline constexpr std::array<PalmSite,20> palms {{
    {{14,1241}, .43f, 1.08f, .88f, 1.05f},
    {{9,1248}, 1.86f, .79f, .62f, .94f},
    {{37,1239}, 2.31f, 1.13f, 1.01f, 1.06f},
    {{48,1241}, 1.86f, .81f, .73f, 1.09f},
    {{6,1207}, .12f, .92f, .94f, .95f},
    {{7,1186}, -.53f, 1.07f, 1.13f, 1.10f},
    {{23.8f,1187}, 2.65f, 1.13f, 1.17f, 1.06f},
    {{25,1203}, .82f, .74f, .75f, .93f},
    {{65,1174}, 2.59f, .8f, .86f, 1.08f},
    {{216,888}, 2.53f, 1.04f, 1.14f, 1.07f},
    {{242,878}, .91f, .91f, .76f, .92f},
    {{230,863}, -1.18f, 1.20f, 1.29f, 1.f},
    {{-274,592}, -2.84f, 1.02f, 1.14f, .94f},
    {{-253,576}, -.53f, 1.13f, 1.17f, 1.11f},
    {{203,946}, -.41f, .93f, .79f, 1.05f},
    {{216,941}, 2.38f, .80f, .91f, 1.12f},
    {{259,114}, -.58f, 1.02f, 1.16f, .93f},
    {{252,125}, 2.19f, .81f, .79f, 1.13f},
    {{-271,652}, -1.12f, .93f, .93f, 1.f},
    {{-260,655}, .84f, 1.03f, .87f, 1.16f},
}};
// Outer headland and the axis of the tidal ravine. Forward at the keep
// entrance is due south, the viaduct runs north/south.
inline constexpr vec2 headland(-169,1323),ravine(246,1088);
inline constexpr float keepFloor=24.08f,bridgeTop=22.6f;
// The yacht origin is at its stern, +Z points out to sea. The launch
// origins lie below the cabin centre. +X on all but the second berth.
inline constexpr vec2 mooring(91.f,1280.f);
inline constexpr std::array<vec2,3> landings{{{196,1374},{181,1374},{210,1374}}};
inline constexpr float pontoon=.84f;
inline constexpr vec2 quayCenter(225,1363.5f),dragonPier(270,1363.5f);
inline constexpr float fingerOffset=5.2f,fingerHalf=1.18f;
inline constexpr float launchDeck(int k){return k==1?.719f:.674f;}
inline constexpr float launchDoor(int k){return k==1?.044f:k==2?-.219f:-.137f;}
inline constexpr float launchSide(int k){return k==1?-1.f:1.f;}
inline constexpr std::array<float,3> launchLength{{10.64f,9.32f,11.16f}};
inline constexpr float aftDeck=.84f,deckPitch=2.81f;
inline constexpr float mainDeck=aftDeck+deckPitch,pilotDeck=mainDeck+deckPitch,sunDeck=pilotDeck+deckPitch;
inline constexpr vec2 wreck(33.4f,1255.5f);
inline constexpr float wreckYaw=.41f;
inline constexpr vec2 crateOffset(int i){return {-3.88f-i*.76f,-.32f+i*.51f};}
inline constexpr float crateYaw(int i){return .31f-.53f*i;}
} // namespace isle
