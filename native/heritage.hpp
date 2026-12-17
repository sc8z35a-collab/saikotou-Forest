#pragma once
#include "coachwork.hpp"

namespace isle::coach {
// Four low-slung Japanese grand touring bodies. Coordinates are in metres;
// the axle line, glazing belt, cowl and eye point are different on each one.
enum Series { Mist,Seafoam,Garnet,PorcelainGT };
enum InteriorMaterial { SpeedFace=28,TachFace,AuxFace,Walnut,Reed,Number,Stitch,SilkGlass,HeadLens,BrakeLens };
struct Shell {
    vec3 paint,lower,interior,carpet;
    float height,frontGlass,frontRail,rearRail,backGlass,roofRadius,belly;
};
inline constexpr Shell chassis[4]={
    {{.671f,.792f,.858f},{.565f,.664f,.721f},{.341f,.232f,.174f},{.181f,.132f,.098f},
        1.369f,-.637f,-.242f,.772f,1.188f,.568f,.213f},
    {{.592f,.786f,.719f},{.321f,.358f,.367f},{.19f,.209f,.219f},{.098f,.109f,.117f},
        1.297f,-.829f,-.116f,.751f,1.489f,.587f,.148f},
    {{.398f,.128f,.121f},{.139f,.119f,.13f},{.089f,.084f,.091f},{.122f,.063f,.053f},
        1.247f,-.469f,.106f,.773f,1.728f,.562f,.192f},
    {{.946f,.899f,.819f},{.857f,.796f,.751f},{.216f,.138f,.106f},{.139f,.116f,.097f},
        1.177f,-.41f,.137f,.768f,1.644f,.536f,.164f}
};
struct Heritage {
    int id;
    bool lite;
    const CarSpec& car;
    const Shell& s;
    const vec3 paint;
    Automobile m;
    Batch& b=m.coach;
    explicit Heritage(int index,bool distant):id(index-4),lite(distant),car(cars[index]),s(chassis[id]),paint(s.paint){}
    int tess(int n)const{return lite?max(2,n/4):n;}
    float wheelArch(float z)const;
    float belt(float z)const;
    float beam(float z)const;
    float endZ(float dir,float u,float y)const;
    float extremity(float z,float u,float y)const;
    float wing(float z,float u)const;
    vec3 flank(float sign,float y,float z,float offset=0)const;
    vec3 panel(float t,float z)const;
    vec3 canopy(float t,float z)const;
    vec3 screen(float dir,float u,float t)const;
    vec3 window(float side,float u,float v)const;
    void body();
    void greenhouse();
    void details();
    void mirror(float side);
    void ends();
    void coolBlue();
    void jade();
    void port();
    void ivory();
    void rear();
    void shoes();
    void cockpit();
    void bucket(float side);
    void cluster();
    void wheel();
    void pilot();
    void dial(vec3 p,float radius,int mat);
    void lamp(vec3 p,vec3 normal,float r,float ratio,int mat,vec3 glass,bool frame=true);
    void bar(vec3 p,vec3 q,float r,int mat=Bright,vec3 color=chrome,int n=8);
    void arch(Batch& batch,vec3 p,vec3 axis,float r,float gauge,int material,vec3 c,int n=28,int sides=6,float oval=1);
    void pad(Batch& batch,vec3 p,vec3 half,int mat,vec3 color,float exponent=.443f,mat3 basis=mat3(1));
    void inlay(vec3 c,vec3 h,vec3 v,float w,float d,float r,int mat,vec3 color);
};
} // namespace isle::coach
