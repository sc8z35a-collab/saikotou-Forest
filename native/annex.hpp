#pragma once
#include "sites.hpp"

namespace isle {
// Coordinates are from the supplied PV series drawings. Local -Z is the
// bow, the +X side opens towards the gangway. Nominal dimensions exclude the marine floats.
struct CraftSpec {
    const char* name;
    float length,beam,body,width,inner,height,head,floor,entry,gap;
};
inline constexpr std::array<CraftSpec,8> civil{{
    {"Desert Nomad",11.20f,7.36f,10.20f,4.00f,3.50f,3.72f,2.25f,.78f,4.43f,1.02f},
    {"Voyager Van",9.20f,4.96f,8.85f,3.40f,3.00f,2.95f,2.15f,.51f,3.06f,1.00f},
    {"Stratos GT",8.60f,3.64f,4.00f,3.00f,2.48f,1.85f,1.32f,.40f,4.80f,1.04f},
    {"Module C",8.20f,3.60f,6.55f,3.30f,3.16f,3.45f,2.25f,.69f,3.03f,.97f},
    {"Aero Lounge",8.00f,3.12f,6.35f,2.90f,2.58f,2.70f,1.92f,.52f,3.82f,1.08f},
    {"Nordic Cabin",6.40f,2.45f,5.30f,2.45f,2.16f,2.55f,1.88f,.49f,2.37f,.90f},
    {"Helios Cruiser",9.80f,3.76f,7.25f,3.30f,2.90f,2.85f,1.95f,.56f,5.33f,1.04f},
    {"Marina Yacht",9.00f,4.40f,4.45f,3.10f,2.24f,2.50f,1.88f,.53f,4.23f,1.02f}
}};
// Stationary models use their physical chart position and a local datum.
inline constexpr int firstCivil=4,firstModern=firstCivil+int(civil.size()),quayId=15,
    dragonId=16,estateId=17,towerId=18,arcId=19,fleetSize=20;
inline constexpr std::array<vec2,11> precincts{{
    {225,1374},{238,1374},{251,1374},{184,1353},{197,1353},{210,1353},
    {235,1353},{249,1353}, {109,1158},{164,875},{72,1227}
}};
inline constexpr vec2 estateCenter(195,1256),towerCenter(-204,482);
struct Berth {
    vec2 center;
    float side,door,beam,length;
    float finger()const{return center.x+side*fingerOffset;}
};
inline Berth berthAt(int id){
    if(id<firstCivil){
        int k=id-1;
        return {landings[k],launchSide(k),launchDoor(k),5.27f,launchLength[k]};
    }
    int k=id-firstCivil;
    auto& c=civil[k];
    return {precincts[k],1.f,c.entry-.5f*c.length,c.width,c.length};
}
inline constexpr vec2 clearanceSize(int k){
    return k==10?vec2(14,11):k==9?vec2(9,7):k==8?vec2(6,7):vec2(6,7);
}
inline constexpr vec2 anchorOffset(int k){
    return k==10?vec2(-2,0):k==9?vec2(-5,-3.6f):k==8?vec2(0,-4.85f):vec2(0,-.5f*civil[k].length);
}
} // namespace isle
