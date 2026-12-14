#include "render.hpp"
#include "interior.hpp"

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
    island=&map;quality=q;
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
    pack.create(files,"screen.vert","pack.frag");
    glCheck("programs");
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
        }else if(i!=Ferry){
            objects[0][i].load(makeGoods(Form(i)));
            if(i==Berries)objects[1][i].load(makeGoods(Berries,1));
        }
    }
    for(size_t i=0;i<map.houses.size();i++)homes[i].load(map.houses[i].geo);
    int pixels=q==2?2048:q==1?1536:768;
    shade.init(pixels,pixels,true);
    glCheck("model buffers");
}
void Renderer::resize(int w,int h,float resolution){
    if(!w||!h)return;
    width=w;height=h;scale=clamp(resolution,.20f,1.f);
    int x=int(w*scale+.5f),y=int(h*scale+.5f);
    if(scene.w!=x||scene.h!=y)scene.init(x,y);
}
void Renderer::destroy(){
    for(auto p:{&solid,&leaves,&shadow,&shadowCut,&terrain,&sky,&sea,&finish,&pack,&rain,&haze})p->destroy();
    scene.destroy();shade.destroy();
    for(auto p:{&mats,&normals,&foliage,&skies,&heights,&soil,&ao,&noise,&foam,&kit})p->destroy();
    for(auto& row:objects)for(auto& ob:row)ob.destroy();
    for(auto& h:homes)h.destroy();
    for(auto& tex:visibility)tex.destroy();
    patch.destroy();ocean.destroy();pond.destroy();
    hero.destroy();effects.destroy();ship.destroy();
    if(empty)glDeleteVertexArrays(1,&empty);
    empty=0;
}
void Renderer::send(Program& p,const Frame& f,bool depth){
    p.use();
    p.set("uVP",depth?shadowVP:f.view.vp);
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
    p.set("uHero",f.player);
    p.set("uLamp",f.lamp);p.set("uFire",f.fire);
    p.set("uInside",f.inside?1.f:0.f);
    p.set("uRoom",13);p.set("uRoomOrigin",roomStart);p.set("uRoomScale",vec3(1.f)/Interior::meters());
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
            level=rr<square(15.f*q)?0:1;
            if(depth&&rr>square(20.f*q)&&type>Young)return;
        }else{
            if(rr>square(52.f*q)||!fr.visible(p,1.8f))return;
            if(depth&&rr>square(15.f*q)&&type!=WovenBed)return;
            if(type==Berries&&rr>square(10.f*q))level=1;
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
        for(auto& o:a.first->second.props)push(o);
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
    for(int l=0;l<levels;l++)for(int t=0;t<FormCount;++t)
        if(!draws[l][t].empty())part(objects[l][t]).draw(stats,draws[l][t]);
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
    light.set(f.hour,f.storm);
    if(f.inside){
        // Interior exposure adapts to shade without brightening the actual sky.
        light.sky*=1.38f;
        light.light*=1.11f;
    }
    const View& v=f.view;
    if(f.aerial)light.density*=.081f;
    if(f.actor)hero.load(*f.actor,true);
    if(f.effects)effects.load(*f.effects,true);
    float extent=f.aerial?145.f:quality==0?22.f:33.f;
    vec3 center=v.eye+lift(plane(v.front))*extent*.46f;
    center.y=world().land.at(plane(center))+5.f;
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
    visibility[nearest].bind(13);
    glDisable(GL_BLEND);glDisable(GL_CULL_FACE);glEnable(GL_DEPTH_TEST);glDepthMask(GL_TRUE);glDepthFunc(GL_LESS);
    shade.bind();
    glClear(GL_DEPTH_BUFFER_BIT);
    glEnable(GL_POLYGON_OFFSET_FILL);glPolygonOffset(1.25f,1.8f);
    if(!f.aerial||v.eye.y<190.f){
        collect(f,true);drawWorld(f,true,false);drawWorld(f,true,true);
    }
    glDisable(GL_POLYGON_OFFSET_FILL);
    scene.bind();shade.depth.bind(6);
    glClearColor(light.fog.x,light.fog.y,light.fog.z,1);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    gatherGround(f);
    send(terrain,f);
    for(int i=0;i<12;++i)terrain.set("uTrace["+std::to_string(i)+"]",f.trace[i]);
    for(auto& d:ground)patch.draw(stats,d);
    collect(f,false);
    drawWorld(f,false,false);drawWorld(f,false,true);
    glDepthFunc(GL_LEQUAL);
    send(sky,f);
    float t=tan(radians(v.fov)*.5f);
    sky.set("uFront",v.front);sky.set("uRight",v.right*(t*v.aspect));sky.set("uTop",v.top*t);flat();
    glDepthFunc(GL_LESS);
    glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    send(sea,f);
    for(int i=0;i<6;i++)sea.set("uRipples["+std::to_string(i)+"]",f.ripples[i]);
    vec2 p=plane(v.eye);
    float a=f.aerial?10.f:1.f;
    ocean.draw(stats,Instance(lift(floor(p*.5f)*2.f),0,vec3(a),0.f));
    for(size_t i=0;i<springs.size();i++){
        vec3 pos=lift(springs[i],world().land.levels[i]);
        if(length(pos-v.eye)<500.f&&Frustum(v.vp).visible(pos,10))pond.draw(stats,Instance(pos,0,vec3(7.12f,1.f,5.23f),1.f));
    }
    atmosphere(f);
    glDisable(GL_BLEND);glDisable(GL_DEPTH_TEST);glBindFramebuffer(GL_FRAMEBUFFER,0);glViewport(0,0,width,height);
    finish.use();scene.color.bind(10);scene.depth.bind(11);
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
    finish.set("uSunScreen",vec3(sunPt.x,1.f-sunPt.y,ramp(0,94,sunPt.z)*light.day*(1.f-f.storm)));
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
