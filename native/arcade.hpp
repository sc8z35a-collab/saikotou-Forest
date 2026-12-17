#pragma once
#include "tower.hpp"

namespace isle::yard {
// A section of a storey is represented by an occupied planar rectangle.
// Openings are subtracted in plan before drawing and before collision.
struct Zone {
    float l,r,n,s;
    vec2 center()const{return {(l+r)*.5f,(n+s)*.5f};}
    bool covers(vec2 p,float margin=0)const{
        return p.x>=l-margin&&p.x<=r+margin&&p.y>=n-margin&&p.y<=s+margin;
    }
    float w()const{return r-l;}
    float d()const{return s-n;}
};
inline constexpr Zone rectangle(vec2 p,float w,float d){
    return {p.x-w*.5f,p.x+w*.5f,p.y-d*.5f,p.y+d*.5f};
}
inline constexpr int flutedGlass=215,escalatorTread=216,prism=217,spandrel=218,
    polishedFloor=219,parapetGrid=220,artPanel=221,arcLabel=300;
enum Display {
    RailTrain=KitCount,Turnstile,CityClock,Locker,Planter,Fountain,Pedestal,Wing,
    SalesGlass,Perfume,Coats,ShoeShelf,DisplayBags,Jewels,Produce,Bread,ColdCase,
    HotBar,Liquor,Crockery,TableFour,Banquette,ChefStation,Stool,TeaTable,
    Reception,Cashier,Brochures,InfoKiosk,MapCase,CommRack,
    HotelKing,HotelTwin,HotelSpa,HotelCoffee,Sideboard,Desk,Armoire,BellCart,IceBox,
    Pedicure,Massage,Machine,Gurney,MedicalBench,Pharmacy,
    OfficeIsland,OfficePair,MeetingTable,Conference,CopyRoom,Stack,Podium,
    Suspension,Tripod,Crystal,Shuttle,Globe,Marble,PalmTub,RoofTree,Binoculars,ViewingBench,
    GeneratorSet,GlassVat,BluePump,RedPump,PipeStack,Chiller,Battery,Panel,Transformer,
    IceBin,Pallet,Loader,VanCart,CompactCar,Saloon,ParkingRack,Mobile,AxialFan,Switch,
    ModelCount
};
enum Letter {
    Building,Platform,Market,Boutique,Way,ReceptionSign,Security,Cafe,GallerySign,
    NorthHall,Restaurant,KitchenSign,GardenSign,HotelSign,OfficeSign,AtriumSign,SalonSign,
    ClinicSign,LibrarySign,PublicLounge,Amphitheatre,ClubSign,Observatory,RoofSign,Power,
    Loading,Parking,PlantRoom,Escalators,LiftDirectory,WaterSign,Ladies,Gents,
    LeftWing,RightWing,ShortLine,HarbourGifts,Rice,Parfums,OceanSilk,Travel,Artwork,
    Atelier,FirstAid,Lavatory,CarbonSign,CoolingSign,SpaSign,Lobby,Egress,
    NameCount
};
struct Arcade : Tower {
    using Tower::Tower;
    // Separate high detail prototypes from the floor batches. Placement
    // always copies collision, rest points and drinkable water into the world.
    vector<Vessel> fittings;
    vector<Zone> shell,cuts;
    int rooms=0,sweeps=0,escalators=0;
    void assemble();
    void outline();
    void plateFloor();
    void casing();
    void exteriorWall(vec2 from,vec2 to,vec3 normal,bool doubleSkin=false);
    void canopyRoof();
    void groundApron();
    void frameTruss();
    void outriggers();
    void shaftAndStairs();
    void flight(float x);
    void stairPair(float x,float low,float high,int steps);
    void movingWalk(vec2 axis,float h0,float h1,bool ascending);
    void trim();
    void dress();
    void placeKit(int type,float x,float z,float yaw=0,float offset=0,vec3 scale=vec3(1));
    void makeKit(int type,Estate& q);
    void furnishings(int type,Estate& q);
    void commerce(int type,Estate& q);
    void mechanical(int type,Estate& q);
    void lowerService();
    void concourse();
    void emporium();
    void diningHall();
    void galleryFloor();
    void skylineLobby();
    void offices();
    void clinic();
    void guestLevel();
    void suiteRoom(Zone area,int row,float side,int category);
    void damper();
    void lookout();
    void mezzanineWalk();
    void powerGarden();
    void technicians();
    void ceiling();
    void fireExit(float x,float z);
    void lights(float x,float z,float length,float width=.163f,bool cool=false);
    void partition(vec2 a,vec2 b,int mat,float depth=.146f,bool lite=false);
    void opening(vec2 a,vec2 b,float center,float gap,int mat,float ht=2.362f);
    void inscription(vec3 p,vec3 right,float width,int key,vec3 color=cream,float height=0);
    void railTop(vec2 a,vec2 b,float base,float h=1.32f);
    void signStand(float x,float z,float width,int label);
    void duct(vec3 low,vec3 high,float radius,int mat,vec3 color);
    void tube(vec3 low,vec3 high,float radius,vec3 color);
    void stripSign(vec3 p,vec3 r,float width,float height,int label);
};
} // namespace isle::yard
