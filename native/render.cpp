#include "render.hpp"
#include "marine.hpp"
#include "interior.hpp"
#include "research.hpp"

namespace isle {
namespace {
Batch makeGrid(int n,float extent,bool skirt,bool sea=false){
    Batch g;
    int count=n+1;
    for(int j=0;j<=n;j++)for(int i=0;i<=n;i++){
        vec2 p(i,j);
        float y=0;
        if(skirt){
            vec2 clipped=clamp(p-1.f,vec2(0),vec2(n-2));
            y=(i*j==0||i==n||j==n)?-1.45f:0;
            p=clipped*(extent/(n-2));
        }else{
            p=(p*(2.f/n)-1.f);
            if(sea){
                float t=max(abs(p.x),abs(p.y));
                p*=45.f+70.f*pow(t,3.f)+460.f*pow(t,9.f)+2750.f*pow(t,27.f);
            }else p*=extent;
        }
        uint32_t k=g.put(lift(p,y),up,vec2(0),0);
        if(i&&j){g.tri(k-count-1,k-1,k-count);g.tri(k-1,k,k-count);}
    }
    return g;
}
void field(const Storage& fs,Texture& tex,const char* name){
    auto data=fs.read(name);
    Bytes image(512*512*4);uLongf n=image.size();
    require(uncompress(image.data(),&n,data.data(),data.size())==Z_OK && n==image.size(),name);
    tex.load(512,512,GL_RGBA8,GL_RGBA,GL_UNSIGNED_BYTE,image.data(),true,true,true);
}
}
void Lighting::set(float hour,float clouds){
    float a=tau*(hour-6.f)/24.f;
    float elev=sin(a);
    storm=sat(clouds);day=ramp(-.18f,.17f,elev);
    dusk=1.f-ramp(.01f,.47f,elev);
    sun=safe(vec3(-cos(a),max(.12f,abs(elev)*1.13f),.43f+.24f*elev));
    light=mix(vec3(.068,.089,.136),mix(vec3(1.42f,1.24f,1.02f),vec3(1.55,.72,.36),dusk),day);
    light*=1.f-.88f*storm;
    sky=mix(vec3(.045f,.062f,.104f),mix(vec3(.49,.553,.596),vec3(.38,.36,.49),dusk),day);
    sky*=1.f-.22f*storm;
    fog=mix(vec3(.126,.174,.245),mix(vec3(.749,.827,.887),vec3(.893,.69,.554),dusk),day);
    fog=mix(fog,vec3(.57,.639,.68)*(.28f+.72f*day),storm);
    density=.00193f+.0042f*storm+.0015f*dusk;
}
void Renderer::create(const Storage& files,const Island& map,int q){
    island=&map;quality=q;readAsset=files.read;
    logMessage("Driver %s / %s",glGetString(GL_VERSION),glGetString(GL_RENDERER));
    glPixelStorei(GL_UNPACK_ALIGNMENT,1);
    glGenVertexArrays(1,&empty);
    solid.create(files,"mesh.vert","mesh.frag");
    leaves.create(files,"mesh.vert","mesh.frag","#define CUT");
    shadow.create(files,"mesh.vert","depth.frag");
    shadowCut.create(files,"mesh.vert","depth.frag","#define CUT");
    terrain.create(files,"ground.vert","ground.frag");
    sky.create(files,"screen.vert","sky.frag");
    sea.create(files,"sea.vert","sea.frag");
    rain.create(files,"rain.vert","rain.frag");
    haze.create(files,"haze.vert","haze.frag");
    finish.create(files,"screen.vert","post.frag");
    scatter.create(files,"screen.vert","scatter.frag");
    pack.create(files,"screen.vert","pack.frag");
    enamel.create(files,"car.vert","car.frag");
    carDepth.create(files,"car.vert","depth.frag");
    appleCoat.create(files,"ringo.vert","ringo.frag");
    appleDepth.create(files,"ringo.vert","depth.frag");

    {
        auto people=files.image("world/michael.webp");
        traveller.load(people.w,people.h,GL_RGBA8,GL_RGBA,GL_UNSIGNED_BYTE,people.rgba.data(),true,false,true);
    }
    finishCoat.create(files,"mesh.vert","vessel.frag");
    laboratory.create(files,"research.vert","research.frag");
    labDepth.create(files,"research.vert","depth.frag");
    if(map.station){
        facility.resize(map.station->kits.size());
        loadMonitors(files);
        loadFinishes(files,"world/labtiles.bin",labBase,labFine,labIndex.data(),171);
    }
    {
        loadFinishes(files,"world/finishes.bin",modernBase,modernFine,modernIndex.data(),81);
        Image names=files.image("world/quay.webp");
        dockLetters.load(names.w,names.h,GL_RGBA8,GL_RGBA,GL_UNSIGNED_BYTE,names.rgba.data(),true,false,true);
        auto signs=files.image("world/arcade.webp");
        require(signs.w==2048&&signs.h==1560,"High-rise signage atlas");
        Bytes lettering(signs.w*signs.h);
        for(size_t i=0;i<lettering.size();i++)lettering[i]=signs.rgba[i*4];
        arcLetters.load(signs.w,signs.h,GL_R8,GL_RED,GL_UNSIGNED_BYTE,lettering.data(),true,false,true);
        auto data=files.read("world/arc-contact.bin");
        Bytes shadows(harukas::contactBytes);
        uLongf length=shadows.size();
        require(uncompress(shadows.data(),&length,data.data(),data.size())==Z_OK&&length==shadows.size(),"Arcade contact layer");
        arcShade.setup(GL_TEXTURE_2D_ARRAY,true,false,true);
        glTexImage3D(GL_TEXTURE_2D_ARRAY,0,GL_R8,harukas::mapW,harukas::mapD,harukas::levels,0,GL_RED,GL_UNSIGNED_BYTE,shadows.data());
        glGenerateMipmap(GL_TEXTURE_2D_ARRAY);
        auto img=files.image("world/plates.webp");
        require(img.w==2048&&img.h==800,"Invalid research sign atlas");
        plates.load(img.w,img.h,GL_RGBA8,GL_RGBA,GL_UNSIGNED_BYTE,img.rgba.data(),true,false,true);
    }
    glCheck("programs");
    auto sheet=[&](Texture& tex,const string& name){
        Image img=files.image("cars/"+name+".webp");
        require(img.w==(name=="light"?2048:1024)&&img.h==img.w,"Invalid car atlas");
        tex.load(img.w,img.h,GL_RGBA8,GL_RGBA,GL_UNSIGNED_BYTE,img.rgba.data(),true,false,true);
    };
    sheet(detail,"detail");sheet(conceptDetails,"concept");sheet(probe,"light");
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
    {
        auto image=files.image("world/marine.webp");
        require(image.w==1024&&image.h==2048,"Bad reflection map for vessels");
        maritimeProbe.load(image.w,image.h,GL_RGBA8,GL_RGBA,GL_UNSIGNED_BYTE,image.rgba.data(),true,false,true);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
    }
    {
        auto image=files.image("world/precincts.webp");
        require(image.w==2688&&image.h==1344,"Bad panoramas for civil spacecraft and houses");
        residentialProbe.load(image.w,image.h,GL_RGBA8,GL_RGBA,GL_UNSIGNED_BYTE,image.rgba.data(),true,false,true);
    }
    mats.loadArray(files,"surf/%02d.webp",512,512,SurfaceCount);
    kit.loadArray(files,"kit/%d.webp",256,256,13,false);
    normals.loadArray(files,"surf/n%d.webp",512,512,6);
    foliage.loadArray(files,"flora/%02d.webp",512,512,16+treeCount,false);
    skies.loadArray(files,"world/sky%d.webp",2048,512,4,false,false);
    glTexParameteri(GL_TEXTURE_2D_ARRAY,GL_TEXTURE_WRAP_S,GL_REPEAT);
    constexpr int stride=2048,samples=Relief::width*Relief::height,rows=samples/stride;
    heights.setup(GL_TEXTURE_2D,false);
    glTexStorage2D(GL_TEXTURE_2D,1,GL_R16UI,stride,rows+1);
    glTexSubImage2D(GL_TEXTURE_2D,0,0,0,stride,rows,GL_RED_INTEGER,GL_UNSIGNED_SHORT,map.land.elevation.data());
    glTexSubImage2D(GL_TEXTURE_2D,0,0,rows,samples%stride,1,GL_RED_INTEGER,GL_UNSIGNED_SHORT,
                    map.land.elevation.data()+rows*stride);
    soil.load(Relief::sw,Relief::sh,GL_RGBA8,GL_RGBA,GL_UNSIGNED_BYTE,map.land.soilMap.data(),true,false,true);
    GLint limit=0;glGetIntegerv(GL_MAX_TEXTURE_SIZE,&limit);
    if(limit>=Relief::height){
        ao.load(Relief::width,Relief::height,GL_R8,GL_RED,GL_UNSIGNED_BYTE,map.occlusion.data(),true,false,true);
    }else{
        Bytes half(Relief::width*Relief::sh);
        for(int y=0;y<Relief::sh;y++)for(int x=0;x<Relief::width;x++){
            int i=y*2*Relief::width+x;
            int j=min(y*2+1,Relief::height-1)*Relief::width+x;
            half[y*Relief::width+x]=uint8_t((map.occlusion[i]+map.occlusion[j])/2);
        }
        ao.load(Relief::width,Relief::sh,GL_R8,GL_RED,GL_UNSIGNED_BYTE,half.data(),true,false,true);
    }
    field(files,noise,"world/noise.bin");field(files,foam,"world/surf.bin");
    Bytes ambient(Interior::volume);
    for(size_t i=0;i<sites.size();i++){
        auto data=files.read(Interior::asset(i));uLongf len=ambient.size();
        require(uncompress(ambient.data(),&len,data.data(),data.size())==Z_OK&&len==ambient.size(),"Room light");
        visibility[i].setup(GL_TEXTURE_3D);
        glTexParameteri(GL_TEXTURE_3D,GL_TEXTURE_WRAP_R,GL_CLAMP_TO_EDGE);
        glTexImage3D(GL_TEXTURE_3D,0,GL_R8,Interior::width,Interior::height,Interior::depth,0,GL_RED,GL_UNSIGNED_BYTE,ambient.data());
    }
    patch.load(makeGrid(34,32,true));
    // Cache the real relief range of each drawable patch, including the
    // skirt. Only the elevations actually used on its grid can be extrema.
    for(int lod=0;lod<4;++lod){
        int step=1<<lod;
        auto& range=altitude[lod];
        range.resize(cellsX*cellsZ);
        for(int z=0;z<cellsZ;z+=step)for(int x=0;x<cellsX;x+=step){
            float low=1000.f,high=-1000.f;
            int cx=x*32-Relief::cx,cz=z*32-Relief::cz;
            for(int j=0;j<=32;j++)for(int i=0;i<=32;i++){
                float y=map.land.vertex(cx+step*i,cz+step*j);
                low=min(low,y);high=max(high,y);
            }
            range[z*cellsX+x]=vec2(low-1.45f*step,high);
        }
    }
    ocean.load(makeGrid(q==0?106:178,1,false,true));
    pond.load(makeGrid(20,1,false));
    ship.load(makeShip());
    for(int i=0;i<FormCount;i++){
        if(i<=LeafFall){
            objects[0][i].load(makeNatural(Form(i),0));
            objects[1][i].load(makeNatural(Form(i),1));
            if(i<treeCount){
                Batch b;b.card(vec3(0,-.575f,0),vec3(0,22.425f,0),vec3(20,0,0),vec3(0,0,1),16+i,vec3(1.05f),.3f);
                objects[2][i].leaf.load(b);
            }
        }else if(i>=BrackenFan||i==Fungus||i==Berries){
            for(int level=0;level<=1;level++)objects[level][i].load(makeUnderstory(Form(i),level));
        }else if(i!=Ferry){
            objects[0][i].load(makeGoods(Form(i)));
        }
    }
    for(size_t i=0;i<map.houses.size();i++)homes[i].load(map.houses[i].geo);
    for(size_t i=0;i<map.ruins.size();++i)ruins[i].load(map.ruins[i].geo);
    for(int id=0;id<int(map.fleet.size());id++){
        const auto& v=map.fleet[id];
        if(id!=v.site.variant)continue;
        auto& gpu=vessels[id];
        gpu.levels.resize(v.storeys.size());
        gpu.pieces.resize(v.pieces.size());
    }
    int pixels=q==2?2048:q==1?1536:768;
    shade.init(pixels,pixels,true);
    glCheck("model buffers");
}
// Bind on the first visible pass. The asset reader owns no JNI local
// references, so restored contexts can reload only the volumes they need.
void Renderer::bindCabinLight(int id){
    auto& light=vessels[id].light;
    if(light.id){light.bind(13);return;}
    auto field=world().fleet[id].grid();
    auto bytes=readAsset(Vessel::lightFile(id));
    Bytes ambient(field.count()*3);
    uLongf len=ambient.size();
    require(uncompress(ambient.data(),&len,bytes.data(),bytes.size())==Z_OK&&len==ambient.size(),"Vessel lighting");
    glActiveTexture(GL_TEXTURE13);
    light.setup(GL_TEXTURE_3D);
    glTexParameteri(GL_TEXTURE_3D,GL_TEXTURE_WRAP_R,GL_CLAMP_TO_EDGE);
    glTexImage3D(GL_TEXTURE_3D,0,GL_RGB8,field.size.x,field.size.y,field.size.z,0,GL_RGB,GL_UNSIGNED_BYTE,ambient.data());
    glCheck("cabin light");
}
void Renderer::resize(int w,int h,float resolution){
    if(!w||!h)return;
    width=w;height=h;scale=clamp(resolution,.20f,1.f);
    int x=int(w*scale+.5f),y=int(h*scale+.5f);
    if(scene.w!=x||scene.h!=y)scene.init(x,y);
}
void Renderer::destroy(){
    for(auto p:{&solid,&leaves,&shadow,&shadowCut,&terrain,&sky,&sea,&finish,&pack,&rain,&haze})p->destroy();
    scene.destroy();shade.destroy();floorReflection.destroy();veilingLight.destroy();scatter.destroy();
    for(auto p:{&mats,&normals,&foliage,&skies,&heights,&soil,&ao,&noise,&foam,&kit})p->destroy();
    for(auto& row:objects)for(auto& ob:row)ob.destroy();
    for(auto& h:homes)h.destroy();
    for(auto& h:ruins)h.destroy();
    for(auto& h:vessels)h.destroy();
    appleCoat.destroy();appleDepth.destroy();traveller.destroy();
    for(auto& actor:walkers)for(auto& b:actor)b.destroy();
    modernBase.destroy();modernFine.destroy();dockLetters.destroy();arcLetters.destroy();arcShade.destroy();
    finishCoat.destroy();maritimeProbe.destroy();residentialProbe.destroy();
    for(auto& batch:facility)batch.destroy();
    for(auto& cab:vertical)cab.destroy();
    boardingSteps.destroy();seaGates.destroy();
    facility.clear();
    studyScreens.destroy();
    laboratory.destroy();labDepth.destroy();plates.destroy();labBase.destroy();labFine.destroy();
    for(auto& tex:visibility)tex.destroy();
    patch.destroy();ocean.destroy();pond.destroy();
    hero.destroy();effects.destroy();ship.destroy();
    for(auto& car:motors)for(auto& lod:car)lod.destroy();
    enamel.destroy();carDepth.destroy();detail.destroy();conceptDetails.destroy();probe.destroy();
    if(empty)glDeleteVertexArrays(1,&empty);
    empty=0;
}
void Renderer::send(Program& p,const Frame& f,bool depth){
    p.use();
    // Avoid cancellation of kilometre-scale translations in the depth
    // component. Preserve the original projection, including mirror views.
    mat4 clip=depth?shadowVP:f.view.vp;
    if(!depth)clip[3]=vec4(0,0,-2.f*f.view.nearZ*f.view.farZ/(f.view.farZ-f.view.nearZ),0);
    p.set("uVP",clip);
    p.set("uClipAnchor",depth?vec3(0):f.view.eye);
    p.set("uNow",f.time);
    p.set("uStorm",light.storm);
    p.set("uEye",f.view.eye);
    p.set("uLeaves",1);
    if(depth)return;
    p.set("uShadow",shadowVP);
    p.set("uTexel",1.f/shade.w);
    p.set("uAmbient",light.sky);p.set("uDirect",light.light);
    p.set("uSun",light.sun);p.set("uFog",light.fog);
    p.set("uDensity",light.density);p.set("uAerial",f.aerial?1.f:0.f);
    p.set("uDay",light.day);p.set("uDusk",light.dusk);
    p.set("uHero",f.player);p.set("uUnderground",lab::below(f.view.eye)?1.f:0.f);
    p.set("uHeadlamp",f.headlamp);p.set("uBeam",f.beam);
    p.set("uLamp",f.lamp);p.set("uFire",f.fire);
    p.set("uInside",f.inside?1.f:0.f);
    p.set("uRoomAxis",roomAxis);
    p.set("uRoom",13);p.set("uRoomOrigin",roomStart);p.set("uRoomScale",roomScale);
    p.set("uAboard",interiorVessel<0?0.f:1.f);
    p.set("uTiles",0);p.set("uSky",2);p.set("uHeight",3);p.set("uSoil",4);
    p.set("uNormal",5);p.set("uDepthMap",6);p.set("uNoise",7);p.set("uWaves",8);p.set("uOcclusion",9);
}
void Renderer::gatherGround(const Frame& f){
    for(auto& g:ground)g.clear();
    // Aligned, nested rings of 1, 2, 4 and 8 metre patches. Skirts close transitions.
    Frustum fr(f.view.vp);
    vec2 pivot=plane(f.view.eye);
    float alt=max(0.f,f.view.eye.y-world().land.at(pivot));
    std::function<void(int,int,int)> add=[&](int x,int z,int lod){
        if(x>=576||z>=1472||x+(32<<lod)<=-576||z+(32<<lod)<=-1472)return;
        int s=1<<lod,h=s*16;
        vec2 c(float(x+h),float(z+h));
        float r=length(pivot-c);
        float trigger=(lod==3?585.f:lod==2?209.f:85.f)*mix(.62f,1.f,ramp(.53f,.95f,scale));
        if(lod>0 && r< trigger+h*.62f && alt<trigger*1.6f){
            for(int i:{0,h})for(int j:{0,h})add(x+i,z+j,lod-1);
            return;
        }
        vec2 bounds=altitude[lod][((z+Relief::cz)/32)*cellsX+(x+Relief::cx)/32];
        if(bounds.y<-5.f)return; // Water is fully opaque at this depth.
        float halfY=(bounds.y-bounds.x)*.5f;
        if(!fr.box(lift(c,bounds.x+halfY),vec3(h,halfY,h)))return;
        if(r>f.view.farZ+h*2.f)return;
        ground[lod].emplace_back(vec3(float(x),0,float(z)),0,vec3(float(s)));
    };
    for(int z=-1472;z<1472;z+=256)for(int x=-576;x<576;x+=256)add(x,z,3);
}
void Renderer::collect(const Frame& f,bool depth){
    for(auto& row:draws)for(auto& d:row)d.clear();
    Frustum fr(depth?shadowVP:f.view.vp);
    vec3 eye=f.view.eye;
    float q=quality==2?mix(.69f,1.f,ramp(.53f,.95f,scale)):quality==1?.78f:.58f;
    float farTree=f.aerial?4450.f:720.f*q;
    auto push=[&](const Prop& o){
        vec3 p=o.pos();
        float rr=dot(p-eye,p-eye);
        int type=o.type,level=0;
        if(!depth&&rr>square(farTree))return;
        if(type<treeCount){
            float scale=o.model.size.x;
            bool palm=type==Coconut;
            float height=(palm?7.75f:type==Canopy?7.f:11.f)*o.model.size.y;
            float radius=(palm?8.7f:10.7f)*scale;
            if(!fr.box(p+up*height,vec3(radius,height+1.9f*scale,radius)))return;
            float nearLimit=(palm?18.f:30.f)*q;
            // Keep leaf axes for shadows. Sub-texel pinnae and bark ridges
            // are only needed in the immediate vicinity.
            if(depth)nearLimit=(palm?8.f:16.f)*q;
            level=rr<square(nearLimit)?0:(depth||rr<square(82.f*q)?1:2);
            if(level==2){
                Instance v=o.model;
                vec2 d=plane(eye-p);
                v.origin.w=atan(-d.x,d.y);
                v.size.x*=sin(o.model.origin.w)>0?1:-1;
                draws[level][type].push_back(v);return;
            }
        }else if(type<=Log){
            bool skerry=f.aerial&&type<=Shale&&o.radius>1.38f&&p.y<16.f&&p.y+o.model.size.y>.01f;
            if((!skerry&&rr>square(285.f*q+o.radius*90))||!fr.visible(p,1.f+o.radius*1.4f))return;
            level=rr<square(29*q)?0:1;
        }else if(type<=LeafFall){
            if(rr>square((type<=Young?92.f:type<=Weed?48.f:32.f)*q)||!fr.visible(p,type<=Young?5.f:2.1f))return;
            if(f.showCars&&type<Branch&&rr<square(57.f)){
                // Flatten low plants under a moving chassis.
                float amount=1;
                for(const auto& car:f.vehicles){
                    vec2 d=plane(p-car.center());
                    if(dot(d,d)>16.f)continue;
                    vec2 right(car.model[0].x,car.model[0].z);
                    vec2 q=abs(vec2(dot(d,right),dot(d,vec2(-right.y,right.x))));
                    amount=min(amount,ramp(.02f,1.18f,max(q.x-1.04f,q.y-2.16f)));
                }
                if(amount<.04f)return;
                if(amount<1){
                    Instance bent=o.model;bent.size.y*=amount;
                    draws[rr<square(15.f*q)?0:1][type].push_back(bent);return;
                }
            }
            level=rr<square(15.f*q)?0:1;
            if(depth&&rr>square(20.f*q)&&type>Young)return;
        }else{
            if(rr>square(52.f*q)||!fr.visible(p,1.8f))return;
            if(depth&&rr>square(15.f*q)&&type!=WovenBed)return;
            if(type==Fungus||type==Berries||type>=BrackenFan){
                float range=type==BrackenFan?31.f:type==DriftRoot?39.f:type==Berries?23.f:13.f;
                if(rr>square(range*q))return;
                if(rr>square((type==DriftRoot?9.f:type==BrackenFan?5.7f:4.2f)*q)||depth)level=1;
            }
            if(f.collected&&o.id>=0&&size_t(o.id)<f.collected->size()&&(*f.collected)[o.id]>f.elapsed)return;
        }
        draws[level][type].push_back(o.model);
    };
    for(const auto& cell:world().cells){
        if(cell.props.empty()||!fr.visible(cell.center,cell.radius))continue;
        vec3 d=cell.center-eye;
        if(dot(d,d)>square(farTree+cell.radius))continue;
        for(auto& o:cell.props)push(o);
    }
    if(f.aerial&&eye.y>65&&!depth)return;
    int px=int(floor(eye.x/12.f)),pz=int(floor(eye.z/12.f));
    int rad=quality==0?2:4;
    for(auto it=plants.begin();it!=plants.end();){
        if(abs(it->first.first-px)>rad+1||abs(it->first.second-pz)>rad+1)it=plants.erase(it);
        else ++it;
    }
    for(int z=pz-rad;z<=pz+rad;z++)for(int x=px-rad;x<=px+rad;x++){
        vec2 p=vec2(x,z)*12.f+6.f;
        vec3 c=world().land.point(p);
        vec3 d=eye-c;
        if(dot(d,d)>square(43.f*q+7.f)||!fr.visible(c,14.f))continue;
        auto k=std::make_pair(x,z);
        auto a=plants.try_emplace(k);
        if(a.second)world().detail(a.first->second,x,z);
        for(auto& o:a.first->second.props)if(!lab::inHoist(plane(o.pos())-vec2(0,2.7f),5.1f))push(o);
    }
}
void Renderer::drawWorld(const Frame& f,bool depth,bool alpha){
    Program& program=depth?(alpha?shadowCut:shadow):(alpha?leaves:solid);
    send(program,f,depth);
    auto part=[&](GpuModel& m)->GpuBatch&{return alpha?m.leaf:m.solid;};
    const auto& map=world();
    Frustum fr(depth?shadowVP:f.view.vp);
    if(f.actor)part(hero).draw(stats);
    if(f.effects)part(effects).draw(stats);
    if(fr.visible(map.land.point(wreck),10))part(ship).draw(stats);
    for(int i=0;i<int(sites.size());i++){
        const auto& h=map.houses[i];
        vec3 p=lift(h.site.center,h.base+4);
        if(length(p-f.view.eye)<(f.aerial?1500.f:456.f)&&fr.visible(p,27))part(homes[i]).draw(stats);
    }
    for(size_t i=0;i<map.ruins.size();i++){
        const auto& site=map.ruins[i];
        vec3 p=lift(site.site.center,site.base+(i?-10.f:6.f));
        if(length(p-f.view.eye)<(f.aerial?1500.f:535.f)&&fr.visible(p,i?56.f:30.f))
            part(ruins[i]).draw(stats);
    }
    for(int l=0;l<levels;l++)for(int t=0;t<FormCount;++t)
        if(!draws[l][t].empty())part(objects[l][t]).draw(stats,draws[l][t]);
}
void Renderer::drawWalkers(const Frame& f,bool depth){
    Frustum fr(depth?shadowVP:f.view.vp);
    Program& p=depth?appleDepth:appleCoat;
    bool ready=false;
    for(int k=0;k<ringo::Count;k++){
        auto& pose=f.people[k];if(!pose.visible)continue;
        float range=distance(pose.center,f.view.eye);
        if(range>96.f||!fr.visible(pose.center,1.26f))continue;
        if(!ready){
            send(p,f,depth);
            if(!depth){
                probe.bind(15);p.set("uOrchard",15);
                traveller.bind(12);p.set("uCanvas",12);
            }
            ready=true;
        }
        p.matrices("uJoints[0]",ringo::JointCount,pose.joint.data());
        if(!depth)p.set("uWalker",k);
        bool distant=range>(quality==0?6.5f:13.f)*ringo::stature[k];
        auto& body=walkers[k][distant];
        if(!body.resident())body.load(ringo::body(distant,k));
        body.draw(stats);
    }
}
void Renderer::drawVessels(const Frame& f,bool depth,bool glass){
    Frustum fr(depth?shadowVP:f.view.vp);
    Program& p=depth?shadow:finishCoat;
    bool started=false;
    for(int id=0;id<int(world().fleet.size());++id){
        if(id==f.hiddenVessel)continue;
        auto& v=world().fleet[id];
        auto& g=vessels[id];
        if(v.site.variant!=id)continue;
        auto offset=f.navigation.offset(id);
        Instance transform(offset.delta,offset.yaw);
        auto origin=offset.global(lift(v.site.center,v.base));
        vec3 center=offset.global(v.center());
        float d=distance(f.view.eye,center);
        float range=id==arcId?1630.f:id==towerId?1150.f:id==dragonId||id==quayId?582.f:id==0?675.f:293.f;
        if(d>(f.aerial?max(870.f,range*1.79f):range)||!fr.visible(center,v.radius()))continue;
        if(!started){
            send(p,f,depth);
            if(!depth){
                maritimeProbe.bind(15);p.set("uProbe",15);
                modernBase.bind(10);modernFine.bind(11);
                p.set("uFinishBase",10);p.set("uFinishFine",11);
                p.setIntegers("uFinishIndex[0]",21,modernIndex.data());
                dockLetters.bind(12);p.set("uPier",12);
                arcShade.bind(14);p.set("uContact",14);
                p.scalars("uStoreys[0]",harukas::levels+1,harukas::benchmark);
                p.set("uMapRect",vec4(harukas::gridStart,harukas::pitchMetres*vec2(harukas::mapW,harukas::mapD)));
            }
            started=true;
        }
        if(!depth){
            (id==arcId?arcLetters:dockLetters).bind(12);
            (id>=firstCivil?residentialProbe:maritimeProbe).bind(15);
            Vessel::Grid grid=v.grid();
            p.set("uHull",vec4(origin,float(id)));
            p.set("uRoomScale",vec3(1)/grid.meters());p.set("uRoomOrigin",offset.global(grid.origin));
            p.set("uRoomAxis",vec2(cos(offset.yaw),sin(offset.yaw)));
            p.set("uAboard",1.f);bindCabinLight(id);
        }
        if(!v.cabins.empty()||!v.storeys.empty())drawLevels(v,g,f,glass,depth);
        if(glass){
            if(!g.glass.resident())g.glass.load(v.glass);
            g.glass.draw(stats,transform);continue;
        }
        float switchover=(id==quayId||id==0?93.f:id==arcId?189.f:id==towerId?109.f:id>=firstModern?67.f:37.f);
        if(depth)switchover*=.663f;
        if(quality==0)switchover*=.772f;
        if(v.geo.solid.indices.size()>14500&&d>switchover){
            if(!g.distant.resident())g.distant.load(yard::skyline(v.geo.solid,id));
            g.distant.draw(stats,transform);
        }else{
            if(!g.outside.resident())g.outside.load(v.geo.solid);
            g.outside.draw(stats,transform);
        }
        if(id==dragonId){
            bool closeGates=f.navigation.altitude>.31f||abs(f.wake)>.31f;
            auto& gate=closeGates?seaGates:boardingSteps;
            if(!gate.resident())gate.load(closeGates?v.gates:v.geo.leaf);
            gate.draw(stats,transform);
        }
        float close=id==0||id==quayId?111.f:id<firstModern?29.f:65.f;
        if(d<close&&(id||fr.visible(origin+vec3(0,5.7f,20.248f),22.57f))){
            if(!g.cabin.resident())g.cabin.load(v.cabin);
            g.cabin.draw(stats,transform);
        }
    }
    if(!depth&&started){
        if(interiorVessel>=0)vessels[interiorVessel].light.bind(13);
        else{
            int nearest=0;
            for(int n=1;n<int(sites.size());++n)
                if(distance(plane(f.view.eye),sites[n].center)<distance(plane(f.view.eye),sites[nearest].center))nearest=n;
            visibility[nearest].bind(13);
        }
    }
}
void Renderer::drawCars(const Frame& f,bool depth,bool glass){
    if(!f.showCars||f.aerial)return;
    Frustum fr(depth?shadowVP:f.view.vp);
    Program& p=depth?carDepth:enamel;
    bool started=false;
    for(int id=0;id<int(cars.size());id++){
        auto& pose=f.vehicles[id];
        auto& spec=cars[id];
        vec3 center=pose.center();
        float d=length(f.view.eye-center);
        if(d>205.f||!fr.visible(center+up*.72f,2.68f))continue;
        if(!started){
            send(p,f,depth);
            if(!depth){
                probe.bind(15);p.set("uDetail",14);p.set("uProbe",15);
            }
            started=true;
        }
        bool distant=d>(quality==0?14.f:27.f);
        auto& g=motors[id][distant];
        if(!g.ready){
            auto a=makeCar(id,distant);
            g.coach.load(a.coach);g.windows.load(a.windows);g.wheel.load(a.wheel);
            g.lamps.load(a.lamps);g.driver.load(a.driver);
            g.helm.load(a.helm);g.pivot=a.pivot;g.ready=true;
        }
        if(!depth){
            ((id==2||id==3)?conceptDetails:detail).bind(14);
            p.set("uVehicle",vec4(id,pose.lights?1:0,pose.braking?1:0,pose.reversing?1:0));
            p.set("uCarFloor",center.y);
            p.set("uMotion",vec2(pose.kmh,pose.running?1:0));
        }
        auto draw=[&](GpuBatch& batch,const mat4& transform){
            p.set("uModel",transform);batch.draw(stats);
        };
        if(glass){
            draw(g.windows,pose.model);
            continue;
        }
        draw(g.coach,pose.model);
        if(pose.running&&(!pose.cockpit||depth))draw(g.driver,pose.model);
        if(d<23.f){
            auto base=translate(pose.model,g.pivot);
            draw(g.helm,translate(rotate(base,-pose.steering*2.4f,safe(vec3(0,.389f,1))),-g.pivot));
        }
        if(id==0){
            vec3 pivot(0,.818f,-1.66f);
            draw(g.lamps,translate(rotate(translate(pose.model,pivot),pose.pods*.511f,vec3(1,0,0)),-pivot));
        }
        for(int i=0;i<4;i++){
            mat4 wheel=translate(pose.model,lift(spec.hub(i),spec.radius+pose.travel[i]));
            if(i<2)wheel=rotate(wheel,-pose.steering,up);
            wheel=rotate(wheel,-pose.spin,vec3(1,0,0));
            if(!(i&1))wheel=glm::scale(wheel,vec3(-1,1,1));
            draw(g.wheel,wheel);
        }
    }
}
void Renderer::atmosphere(const Frame& f){
    bool smoke=f.fire.w>0&&length(f.view.eye-vec3(f.fire))<42.f;
    float drops=ramp(.28f,1.f,f.storm);
    if(!smoke&&drops<=0)return;
    // Transparent particles read the opaque geometry and the water surface
    // in the depth buffer. A closed wall blocks the rain automatically.
    glDepthMask(GL_FALSE);
    glBlendFunc(GL_ONE,GL_ONE_MINUS_SRC_ALPHA);
    glBindVertexArray(empty);
    if(smoke){
        send(haze,f);
        haze.set("uRight",f.view.right);
        glDrawArraysInstanced(GL_TRIANGLES,0,6,16);
        stats.draws++;stats.triangles+=32;
    }
    if(f.storm>.32f&&!f.aerial){
        send(rain,f);
        rain.set("uRight",f.view.right);
        rain.set("uPixel",2.f*tan(radians(f.view.fov)*.5f)/scene.h);
        rain.set("uCount",f.shelterCount);
        for(int i=0;i<f.shelterCount;i++){
            auto& mask=f.shelterMask[i];
            rain.set("uRoof["+std::to_string(i)+"]",mask.center);
            rain.set("uAxes["+std::to_string(i)+"]",mask.axes);
        }
        int count=int(drops*(quality==2?5880:2850));
        glDrawArraysInstanced(GL_TRIANGLES,0,6,count);
        stats.draws++;stats.triangles+=count*2;
    }
    glDepthMask(GL_TRUE);
}
void Renderer::render(const Frame& f){
    if(!scene.fbo)return;
    stats={};serial++;
    // Release distant districts even when frustum culling skips drawLevels.
    // Leave enough hysteresis to turn around without re-uploading everything.
    if(serial%120==0){
        for(int i=0;i<int(world().fleet.size());++i){
            auto& v=world().fleet[i];auto& g=vessels[i];
            if(i!=v.site.variant)continue;
            float d=distance(f.view.eye,f.navigation.offset(i).global(v.center()));
            if(d>v.radius()+160.f){
                g.cabin.destroy();g.outside.destroy();
                for(auto& b:g.levels)if(b.active)b.destroy();
                for(auto& b:g.pieces)if(b.active)b.destroy();
                for(auto& c:v.cabins)vertical[c.serial].destroy();
            }
            if(d>v.radius()+2000.f){g.light.destroy();g.distant.destroy();g.glass.destroy();}
        }
        for(int i=0;i<int(cars.size());++i)
            if(f.showCars&&distance(f.view.eye,f.vehicles[i].center())>74.f)motors[i][0].destroy();
    }
    light.set(f.hour,f.storm);
    if(f.inside){
        // Interior exposure adapts to shade without brightening the actual sky.
        light.sky*=1.38f;
        light.light*=1.11f;
    }
    const View& v=f.view;
    bool buried=lab::below(v.eye);
    float t=tan(radians(v.fov)*.5f);
    if(buried)light.fog=vec3(.093f,.119f,.135f);
    if(f.aerial)light.density*=.081f;
    if(f.actor)hero.load(*f.actor,true);
    if(f.effects)effects.load(*f.effects,true);
    float extent=f.aerial?145.f:quality==0?22.f:33.f;
    vec3 center=v.eye+lift(plane(v.front))*extent*.46f;
    center.y=world().land.at(plane(center))+5.f;
    if(!f.aerial&&distance(plane(v.eye),harukas::centre)<96.f)
        center.y=v.eye.y+v.front.y*extent*.36f;
    float snap=extent*2.f/shade.w;
    center=round(center/snap)*snap;
    shadowCenter=center;
    shadowVP=ortho(-extent,extent,-extent,extent,.1f,550.f)*lookAt(center+light.sun*275.f,center,up);
    mats.bind(0);foliage.bind(1);skies.bind(2);heights.bind(3);soil.bind(4);
    normals.bind(5);noise.bind(7);foam.bind(8);ao.bind(9);
    size_t nearest=0;
    for(size_t i=1;i<sites.size();i++){
        if(length(sites[i].center-plane(v.eye))<length(sites[nearest].center-plane(v.eye)))nearest=i;
    }
    roomStart=Interior::start(world().houses[nearest]);
    roomScale=vec3(1)/Interior::meters();
    visibility[nearest].bind(13);interiorVessel=-1;roomAxis={1,0};
    float bestAmbient=6.01f;
    for(int i=0;i<int(world().fleet.size());++i){
        auto& vessel=world().fleet[i];
        if(i==f.hiddenVessel||i!=vessel.site.variant)continue;
        auto grid=vessel.grid();
        auto offset=f.navigation.offset(i);
        auto delta=abs(offset.local(v.eye)-grid.origin-grid.meters()*.5f)-grid.meters()*.5f;
        float rank=length(max(delta,vec3(0)))+(i==quayId?1.f:0.f);
        if(rank<bestAmbient){
            bestAmbient=rank;
            roomStart=offset.global(grid.origin);roomScale=vec3(1)/grid.meters();
            roomAxis={cos(offset.yaw),sin(offset.yaw)};
            interiorVessel=i;
        }
    }
    if(interiorVessel>=0)bindCabinLight(interiorVessel);
    glDisable(GL_BLEND);glDisable(GL_CULL_FACE);glEnable(GL_DEPTH_TEST);glDepthMask(GL_TRUE);glDepthFunc(GL_LESS);
    shade.bind();
    glClear(GL_DEPTH_BUFFER_BIT);
    glEnable(GL_POLYGON_OFFSET_FILL);glPolygonOffset(1.25f,1.8f);
    if(!buried&&(!f.aerial||v.eye.y<190.f)){
        collect(f,true);drawWorld(f,true,false);drawCars(f,true,false);drawWalkers(f,true);drawVessels(f,true,false);drawResearch(f,true,false);drawWorld(f,true,true);
    }
    glDisable(GL_POLYGON_OFFSET_FILL);
    reflection=vec4(0);
    shade.depth.bind(6);
    if(buried&&quality==2&&scale>.604f)reflectFloor(f);
    scene.bind();
    glClearColor(light.fog.x,light.fog.y,light.fog.z,1);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    if(buried){
        drawResearch(f,false,false);
        send(solid,f);
        if(f.actor)hero.solid.draw(stats);
        if(f.effects)effects.solid.draw(stats);
        glDepthMask(GL_FALSE);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
        drawResearch(f,false,true);
    }else{
    gatherGround(f);
    send(terrain,f);
    terrain.set("uArcade",harukas::centre);terrain.set("uShaft",lab::well);terrain.set("uInfinity",basin);
    for(int i=0;i<12;++i)terrain.set("uTrace["+std::to_string(i)+"]",f.trace[i]);
    for(int i=0;i<int(cars.size());++i){
        const auto& car=f.vehicles[i];
        auto center=f.showCars?plane(car.center()):vec2(3000);
        terrain.set("uCarGround["+std::to_string(i)+"]",vec4(center,car.model[0].x,car.model[0].z));
    }
    // Small occluders fall below one sun-shadow texel. Reconstruct their
    // contact patch on the actual ground, including after a pickup.
    int litter=0;
    if(!f.aerial&&quality>0)world().around(plane(v.eye),5.2f,[&](const Prop& o){
        if(litter>=7||o.type<Nut||distance(v.eye,o.pos())>=5.21f)return;
        if(f.collected&&o.id>=0&&size_t(o.id)<f.collected->size()&&(*f.collected)[o.id]>f.elapsed)return;
        float r=o.type==WoodCone?.184f:o.type==Fungus?.156f:o.type==Acorns?.114f:o.type==Berries?.321f:
                o.type==BrackenFan?.433f:o.type==Nut?.186f:o.type==DriftRoot?.574f:0;
        if(!r)return;
        vec2 q=plane(o.pos());
        if(o.type==WoodCone)q+=rotate2(vec2(.082f,.048f)*o.model.size.x,o.model.origin.w);
        terrain.set("uSprig["+std::to_string(litter++)+"]",vec4(q,r*o.model.size.x,o.type==BrackenFan?.36f:.616f));
    });
    terrain.set("uSprigs",litter);
    for(auto& d:ground)patch.draw(stats,d);
    collect(f,false);
    drawWorld(f,false,false);drawCars(f,false,false);drawWalkers(f,false);drawVessels(f,false,false);drawResearch(f,false,false);drawWorld(f,false,true);
    glDepthFunc(GL_LEQUAL);
    send(sky,f);
    sky.set("uFront",v.front);sky.set("uRight",v.right*(t*v.aspect));sky.set("uTop",v.top*t);flat();
    glDepthFunc(GL_LESS);
    glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    send(sea,f);sea.set("uArcade",harukas::centre);sea.set("uMooring",f.hiddenVessel==0?vec2(-5000):mooring);
    for(int i=1;i<firstModern;i++){
        auto dock=berthAt(i);
        sea.set("uMarina["+std::to_string(i-1)+"]",vec4(f.hiddenVessel==i?vec2(5000):dock.center,
            dock.beam*.437f,dock.length*.447f));
    }
    auto& nav=f.navigation;
    sea.set("uDragon",vec4(f.hiddenVessel==dragonId?vec2(5000):nav.center,cos(nav.yaw),sin(nav.yaw)));
    sea.set("uKeel",vec2(nav.altitude,f.wake));
    for(int i=0;i<6;i++)sea.set("uRipples["+std::to_string(i)+"]",f.ripples[i]);
    seaFeatures(f);
    vec2 p=plane(v.eye);
    float a=f.aerial?10.f:1.f;
    ocean.draw(stats,Instance(lift(floor(p*.5f)*2.f),0,vec3(a),0.f));
    for(size_t i=0;i<springs.size();i++){
        vec3 pos=lift(springs[i],world().land.levels[i]);
        if(length(pos-v.eye)<500.f&&Frustum(v.vp).visible(pos,10))pond.draw(stats,Instance(pos,0,vec3(7.12f,1.f,5.23f),1.f));
    }
    drawCars(f,false,true);
    glDepthMask(GL_FALSE);
    drawVessels(f,false,true);
    drawResearch(f,false,true);
    atmosphere(f);
    }
    glDisable(GL_BLEND);glDisable(GL_DEPTH_TEST);
    bool glare=buried&&quality>0;
    if(glare)gatherLamps();
    glBindFramebuffer(GL_FRAMEBUFFER,0);glViewport(0,0,width,height);
    finish.use();scene.color.bind(10);scene.depth.bind(11);
    (glare?veilingLight.color:noise).bind(4);
    finish.set("uGlare",4);finish.set("uInterior",glare?1.f:0.f);
    finish.set("uScene",10);finish.set("uSceneDepth",11);finish.set("uNoise",7);finish.set("uNow",f.time);
    finish.set("uPixel",vec2(1.f/scene.w,1.f/scene.h));
    finish.set("uDepth",vec2(v.nearZ,1.f-v.nearZ/v.farZ));
    finish.set("uEye",v.eye);finish.set("uFront",v.front);
    finish.set("uRight",v.right*(t*v.aspect));finish.set("uTop",v.top*t);
    float focus=(f.aerial||!quality)?0.f:f.cinema*length(v.aim-v.eye);
    finish.set("uLens",vec3(f.aerial?1.f:0.f,focus,f.cinema));
    finish.set("uQuality",quality);
    finish.set("uStatus",vec4(f.fade,f.wet,f.cold,f.distress));
    finish.set("uLetter",.069f*f.cinema);
    vec3 sunPt=v.screen(v.eye+light.sun*100.f);
    finish.set("uSunScreen",vec3(sunPt.x,1.f-sunPt.y,buried?0.f:ramp(0,94,sunPt.z)*light.day*(1.f-f.storm)));
    flat();
    const auto& ui=f.pack;
    if(ui.open>.006f||ui.stick.x>=0){
        glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
        pack.use();kit.bind(12);pack.set("uKit",12);pack.set("uTiles",0);
        pack.set("uAspect",v.aspect);pack.set("uOpen",ui.open);pack.set("uPx",1.f/height);
        pack.set("uStick",ui.stick);pack.set("uAxis",ui.axis);
        pack.set("uFoods",vec2(ui.foodIcon,ui.mealIcon));
        pack.set("uFlags",vec3(ui.canLight,ui.nearHeat,ui.withBottle));
        for(int i=0;i<5;i++)pack.set("uStatus["+std::to_string(i)+"]",ui.status[i]);
        for(int i=0;i<10;i++)pack.set("uStock["+std::to_string(i)+"]",ui.stock[i]);
        flat();glDisable(GL_BLEND);
    }
    glCheck("frame");
}
} // namespace isle
