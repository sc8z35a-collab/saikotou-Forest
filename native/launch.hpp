#pragma once
#include "marine.hpp"
namespace isle::yard {
struct Launch : Yard {
    int kind;
    const float w,half,door,side,y,roof;
    vec3 color,accent,edge,deck,lum;
    static constexpr float windshield=1.076f,opening=1.576f;
    explicit Launch(Vessel& v,int id)
       :Yard(v),kind(id),w(id==1?1.969f:id==2?2.017f:1.888f),half(launchLength[id]*.5f),
        door(launchDoor(id)),side(launchSide(id)),
        y(launchDeck(id)),roof(id==1?3.456f:3.299f),
        color(id==1?vec3(.614f,.604f,.578f):porcelain),
        accent(id==0?storm:id==1?vec3(.344f,.294f,.254f):blue),
        edge(id==0?steel:id==1?vec3(.746f,.652f,.552f):bronze),
        deck(id==0?vec3(.318f,.362f,.411f):id==1?storm:ash),
        lum(id==0?ice:id==1?vec3(1.317f,.533f,.127f):amber){}
    void hull();
    void sidePanel(float s);
    void canopy();
    void pod(float s);
    void hatch();
    void floats();
    void lab();
    void freighter();
    void cabin();
};
} // namespace isle::yard
