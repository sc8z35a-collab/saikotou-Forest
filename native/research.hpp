#pragma once
#include "marine.hpp"
#include <map>

namespace isle {
namespace lab {
inline constexpr vec2 buoys[]={{57,1282},{71,1321},{-35,1317},{115,1309},{23,1304},{135,1332}};
inline constexpr vec2 turbines[]={{-64,1384},{23,1363},{177,1411},{126,1366}};
inline constexpr float rotorHeight[]={38.f,24.f,53.f,17.5f};
inline constexpr float rotorRadius[]={17.2f,11.71f,24.4f,11.f};
inline constexpr float farmYaw[]={2.828f,3.641f,3.553f,2.432f};
bool seaObstacle(vec2 p,float y,float r);
enum class Scene { Floor, Surface, Shaft, Car, LeafTop, LeafLower, CarLeafTop, CarLeafLower,
                   Counterweight, Wheel, CarRope, ReturnRope, Offshore, Float, Rotor, Helix };
// Coordinates of the four light-map texel centres in 16 bit UNORM.
// The index is relative to the kit, with the near stream after the shell.
struct LightPatch {
    uint32_t first;
    uint16_t x0,y0,x1,y1;
};
static_assert(sizeof(LightPatch)==12);
struct Kit : FittedSpace {
    Scene scene=Scene::Floor;
    // 0..4 corridor, 5..7 workrooms, 8 dock, 9 hoist, 10 exterior
    int lighting=0;
    float nearDistance=52.f;
    float radius=0;
    vec3 center{0};
    // Baked sky exposure lives in the otherwise unused vertex alpha.
    // The floor receives an additional high resolution contact shadow.
    vec4 fieldBounds{0};
    ivec2 fieldSize{0};
    Bytes floorField;
    ivec2 lightSize{0};
    vector<LightPatch> patches;
    Bytes transport; // compressed until the module is first visible
    vector<Instance> poses;
    vector<vec3> fountains;
    void bounds();
};
enum FinishExtra {
    Concrete=26, Bedrock, Epoxy, ServicePanel, Frosted, Insulation, Safety,
    Grate, MonitorBank, Lens, Aqua, Globe, Harness, SteelFloor, Cushion,
    Plant, Aperture, Cable, Paint, Backlight, Graphic, Slope, RubberFloor,
    Solar, Stripe, AmberSignal, Calm, Basin, Belt, Coating, ElevatorDisplay,
    LampGrille, Cove, Viscous, Fibre, MeshVent, Buffer,
    EnamelPanel, AlloyPanel, LivePanel, Diffuser, PadPanel
};
// The two lower digits describe the finish, the high digits select the
// board cell, 1-based. Large world surfaces instead use metre-space UVs.
constexpr int finish(int sheet,int cell,int material=AlloyPanel){
    return 100*(9*sheet+cell+1)+material;
}
static_assert(EnamelPanel==63&&PadPanel==67);
constexpr vec3 yellow(.976f,.622f,.05f),lastRed(.784f,.082f,.052f),
    industrial(.608f,.584f,.524f),cement(.585f,.558f,.512f),
    pale(.882f,.866f,.825f),graphite(.139f,.148f,.161f),aluminium(.63f,.669f,.689f),
    alabaster(.913f,.928f,.937f),seaGreen(.122f,.367f,.381f);
enum Style { Mine, CleanWing, Berths, Rail, Service };
struct Builder : yard::Yard {
    Kit& kit;
    explicit Builder(Kit& piece):Yard(piece),kit(piece){}
    void duct(vec3 a,vec3 b,float r,int mat,vec3 tone,int n=10,bool bands=true);
    void elbow(vec3 c,vec3 u,vec3 v,float r,vec3 color,int mat=yard::Titanium);
    void stripe(vec3 a,vec3 b,float w,float h,vec3 tone);
    void label(vec3 c,vec3 u,vec3 v,int sprite,vec3 n,vec3 color=vec3(1));
    void bulkhead(int style,bool portal);
    void inset(vec3 p,vec3 n,float w,float h,int art,float depth=.052f,vec3 surround=graphite);
    void fastener(vec3 center,vec3 n,float r=.023f);
    void grill(vec3 p,vec3 n,float w,float h,int art,int slats);
    void gauge(vec3 p,vec3 n,float r,float angle);
    void splice(vec3 p,vec3 n,int kind);
    void bayDetail(bool orbital);
    void cabinetDetail(vec3 c,vec3 n,int kind);
    void liningDetail(int style,bool portal);
    void roomDetail(Type type);
    void carDetail();
    void shaftDetail();
    void run(int style);
    void lining(int style);
    void crossing(float width);
    void room(Type type);
    void shell(Type type);
    void services(Type type);
    void benches(Type type);
    void bay(Type type);
    void orbiter(bool orbital);
    void turntable(vec3 center,float radius);
    void dish(vec3 p,float radius);
    void capsule(vec3 at,float size);
    void tank(vec3 p,float r,float height,vec3 tone);
    void casework(vec3 p,float w,float h,float d,vec3 tone);
    void desk(vec3 p,float direction,int screens=1,bool chair=true);
    void chair(vec3 p,float direction,vec3 tone=graphite);
    void rack(vec3 p,float a,int type);
    void cart(vec3 p,float w);
    void girder(vec3 a,vec3 b,float h,float d,vec3 tone);
    void rail(vec3 a,vec3 b,float h=1.18f);
    void headhouse();
    void shaft();
    void cab();
    void door(bool outer);
    void balance();
    void traction();
    void buoy(int variant);
    void wind(int variant);
    void blades(int variant);
    void collector(vec3 c,vec3 u,vec3 v);
};
} // namespace lab

struct Research {
    // World-space collision at 16 m resolution, shared by all three passages,
    // both hangars, the four principal zones, and the entrance building.
    struct Block {vector<int> walls,floors;};
    static constexpr int nx=24,nz=49;
    std::array<Block,nx*nz> index;
    vector<Rect> walls;
    vector<Deck> floors;
    vector<vec3> bunks,fountains;
    vector<lab::Kit> kits;
    std::map<string,int> names;
    void build();
    void applyLighting(const Storage& files);
    void offshore();
    void erect();
    void networks();
    void finalize();
    int indexOf(vec2 p)const;
    bool hits(vec2 p,float bottom,float h,float r,bool camera,const lab::LiftState& lift)const;
    float ground(vec2 p,float before,float step,const lab::LiftState& lift)const;
    int make(string key,int lighting,std::function<void(lab::Builder&)> draw,
             lab::Scene scene=lab::Scene::Floor,float near=52.f);
    void place(int id,vec3 p,float angle=0,vec3 scale=vec3(1),float code=1);
    void wall(vec3 center,vec3 size,bool cam=true);
    void floor(vec2 center,vec2 size,float y);
};
} // namespace isle
