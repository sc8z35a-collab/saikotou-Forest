#include "render.hpp"
#include "research.hpp"
namespace isle {
namespace {
using namespace lab;
float waterHeight(vec2 p,float depth,const Frame& frame){
    // Same three orthogonal swells, including the distance attenuation
    // used on the displaced ocean patch. No random phase per buoy.
    float t=frame.time;
    float a=dot(p,vec2(.16f,.72f))+t*1.52f,b=dot(p,vec2(-.42f,.49f))+t*1.085f,
          c=dot(p,vec2(.26f,.145f))+t*.86f;
    float wave=(.41f*sin(a)+.31f*sin(b)+.69f*sin(c))*(1-ramp(34,190,distance(frame.view.eye,lift(p))));
    return wave*(.061f+.37f*ramp(.02f,4.f,depth))*(1.f+.58f*frame.storm);
}
void adjust(Scene kind,Instance& item,const Frame& frame,float& angle,const Island& world){
    auto& place=item.origin;
    auto& dim=item.size;
    auto& car=frame.lift;
    float y=car.position;
    using S=Scene;
    switch(kind){
    case S::Car:place.y+=y;break;
    case S::CarLeafTop:case S::CarLeafLower:
        place.y+=y;
        [[fallthrough]];
    case S::LeafTop:case S::LeafLower:
        place.x+=dim.w*1.237f*car.open(kind==S::LeafTop||kind==S::CarLeafTop);
        break;
    case S::Wheel:
        place.x+=1.416f;place.y+=60.453f;angle=-y/1.04f;break;
    case S::Counterweight:place.y+=travel-y;break;
    case S::CarRope:case S::ReturnRope:{
        float start=kind==S::CarRope?y+3.585f:travel-y+3.05f;
        place.y+=start;dim.y=60.453f-start;break;
    }
    case S::Float:{
        vec2 p(place.x,place.z);
        place.y=waterHeight(p,-world.land.at(p),frame);
        break;
    }
    case S::Helix:case S::Rotor:{
        float t=frame.time;
        float rate=kind==S::Helix?1.382f:dim.w<1.5f?1.24f:dim.w<2.5f?1.432f:.876f;
        float phase=t*rate+dim.w*.879f+.118f*sin(.762f*t+.741f*dim.w);
        if(kind==S::Helix)place.w+=phase;
        else angle=-phase;
        break;
    }
    default:break;
    }
}
} // namespace
void Renderer::loadFinishes(const Storage& fs,const char* path,Texture& base,Texture& detailed,
                            GLint* lookup,unsigned layers){
    // Only a single mip chain is expanded in RAM at a time. The RGB blocks
    // are uploaded without inflating texels to RGBA in the game process.
    auto bytes=fs.read(path);
    size_t position=0;
    auto word=[&]{
        require(bytes.size()-position>=4,"Truncated finish materials");
        uint32_t w=0;
        std::memcpy(&w,bytes.data()+position,4);position+=4;
        return w;
    };
    require(word()==0x3154464cu&&word()==layers,"Invalid finish material version");
    unsigned high=word(),low=word();
    require(high<layers&&low<layers&&high+low==layers,"Invalid finish layer count");
    constexpr GLenum target=GL_TEXTURE_2D_ARRAY,format=GL_COMPRESSED_RGB8_ETC2;
    auto init=[&](Texture& t,int stage,int levels,int edge,int depth){
        glActiveTexture(GL_TEXTURE0+stage);
        t.setup(target,true,true,true);
        glTexStorage3D(target,levels,format,edge,edge,depth);
    };
    init(base,10,9,256,low);
    init(detailed,11,10,512,high);
    Bytes scratch(175000);
    unsigned lo=0,hi=0;
    auto blocks=[](int side){int width=(side+3)/4;return width*width*8;};
    for(unsigned id=0;id<layers;++id){
        unsigned edge=word(),len=word(),crc=word();
        require((edge==512||edge==256)&&len>0&&len<=bytes.size()-position,"Invalid finish layer");
        bool fine=edge==512;
        unsigned index=fine?hi++:lo++;
        require(index<(fine?high:low),"Finish array overflow");
        lookup[id]=fine?int(index+1):-int(index+1);
        uLongf size=scratch.size();
        require(uncompress(scratch.data(),&size,&bytes[position],len)==Z_OK&&
                crc32(0,scratch.data(),size)==crc,"Finish layer checksum");
        position+=len;
        glActiveTexture(fine?GL_TEXTURE11:GL_TEXTURE10);
        size_t cursor=0;
        for(int level=0,side=edge;side>0;side/=2,++level){
            int n=blocks(side);
            require(cursor+n<=size,"Short finish mip chain");
            glCompressedTexSubImage3D(target,level,0,0,index,side,side,1,format,n,scratch.data()+cursor);
            cursor+=n;
        }
        require(cursor==size,"Long finish mip chain");
    }
    require(position==bytes.size(),"Trailing finish layer data");
    glCheck(path);
    glActiveTexture(GL_TEXTURE0);
}
void Renderer::loadMonitors(const Storage& files){
    constexpr int width=1280,height=720,layers=25,levels=11;
    constexpr auto target=GL_TEXTURE_2D_ARRAY,format=GL_COMPRESSED_RGB8_ETC2;
    auto blob=files.read("world/panels.bin");
    size_t pos=0;
    auto word=[&]{
        require(pos+4<=blob.size(),"Truncated display");
        uint32_t v=0;
        std::memcpy(&v,blob.data()+pos,4);pos+=4;
        return v;
    };
    require(word()==0x31524353,"Unrecognised screen atlas");
    studyScreens.setup(target,true,false,true);
    glTexStorage3D(target,levels,format,width,height,layers);
    Bytes buffer(655360);
    for(int i=0;i<layers;i++){
        uint32_t len=word(),check=word();
        require(pos+len<=blob.size(),"Invalid screen data length");
        uLongf total=buffer.size();
        require(uncompress(buffer.data(),&total,blob.data()+pos,len)==Z_OK&&
                crc32(0,buffer.data(),total)==check,"Damaged monitor image");
        pos+=len;
        size_t index=0;
        for(int j=0;j<levels;j++){
            int w=max(1,width>>j),h=max(1,height>>j);
            int n=((w+3)/4)*((h+3)/4)*8;
            require(index+n<=total,"Short monitor mip");
            glCompressedTexSubImage3D(target,j,0,0,i,w,h,1,format,n,buffer.data()+index);
            index+=n;
        }
        require(index==total,"Oversized display layer");
    }
    require(pos==blob.size(),"Trailing display data");glCheck("screen array");
}
void Renderer::reflectFloor(const Frame& f){
    const auto& eye=f.view.eye;
    // No reflection is ever reprojected across a storey, the moving
    // hoist, or a drop into the assembly pits.
    float y=lab::cabinDeck(plane(eye))?f.lift.floor():lab::datum.y;
    if(eye.y<y+.07f)y-=lab::drop;
    if(eye.y<y+.07f||eye.y>y+7.f||f.view.front.y>.72f)return;
    int w=min(624,max(144,scene.w/3)),h=max(96,int(w/f.view.aspect));
    glActiveTexture(GL_TEXTURE1);
    if(floorReflection.w!=w||floorReflection.h!=h||!floorReflection.fbo){
        floorReflection.init(w,h);
        floorReflection.color.bind(1);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
    }
    floorReflection.bind();
    glClearColor(.131f,.145f,.174f,1.f);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    Frame bounce=f;
    mat4 flip(1.f);flip[1].y=-1.f;flip[3].y=2.f*y;
    bounce.view.eye.y=2.f*y-eye.y;
    bounce.view.vp=f.view.vp*flip;
    reflection=vec4(1.f/scene.w,1.f/scene.h,y,-1.f);
    drawResearch(bounce,false,false);
    if(f.actor){send(solid,bounce);hero.solid.draw(stats);}
    glBindFramebuffer(GL_FRAMEBUFFER,0);
    floorReflection.color.bind(1);
    glGenerateMipmap(GL_TEXTURE_2D);
    reflection.w=1.f;
}
void Renderer::gatherLamps(){
    int w=max(16,scene.w/4),h=max(16,scene.h/4);
    glActiveTexture(GL_TEXTURE4);
    if(veilingLight.w!=w||veilingLight.h!=h||!veilingLight.fbo){
        veilingLight.init(w,h);
        veilingLight.color.bind(4);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
    }
    veilingLight.bind();
    scatter.use();scene.color.bind(10);
    scatter.set("uScene",10);
    scatter.set("uPitch",vec2(.25f/w,.25f/h));
    flat();
    glBindFramebuffer(GL_FRAMEBUFFER,0);
    veilingLight.color.bind(4);
    glGenerateMipmap(GL_TEXTURE_2D);
}
void Renderer::drawResearch(const Frame& f,bool depth,bool glass){
    const auto station=world().station.get();
    if(!station)return;
    using S=lab::Scene;
    auto eye=f.view.eye;
    auto point=plane(eye);
    float fromShaft=distance(point,lab::well);
    bool buried=lab::below(eye);
    bool inWell=lab::inHoist(point,.42f);
    Frustum fr(depth?shadowVP:f.view.vp);
    Program& shader=depth?labDepth:laboratory;
    bool started=false;
    bool mirror=reflection.w<0;
    const float reach=mirror?76.f:quality==0?109.f:145.f;
    for(size_t i=0;i<station->kits.size();++i){
        auto& k=station->kits[i];
        S kind=k.scene;
        if(glass&&k.glass.indices.empty())continue;
        bool shore=kind>=S::Offshore;
        if(shore&&buried)continue;
        if(kind==S::Floor){
            if(!buried||eye.y>lab::datum.y+15.f)continue;
        }else if(!shore){
            if(kind==S::Surface){
                if((buried&&eye.y<lab::lobby.y-10.f)||fromShaft>(f.aerial?1300.f:439.f))continue;
            }else if(fromShaft>(buried?reach:96.f))continue;
        }
        auto& gpu=facility[i];
        auto& visible=gpu.base;
        auto& near=gpu.details;
        visible.clear();near.clear();
        float roll=0;
        for(Instance item:k.poses){
            adjust(kind,item,f,roll,world());
            vec3 pos(item.origin);
            float r=k.radius*max(item.size.y,max(item.size.x,item.size.z));
            vec3 center=pos+yawed(k.center*vec3(item.size),item.origin.w);
            if(kind==S::Rotor||kind==S::Wheel||kind==S::Helix){
                r+=length(center-pos);center=pos;
            }
            float d=distance(eye,center)-r;
            if(!fr.visible(center,r))continue;
            if(kind==S::Floor){
                if(d>reach)continue;
                if(inWell&&eye.y>lab::datum.y+3.32f)continue;
                // Galleries can only see a neighbouring lab through its
                // glazed entrance. Cull hidden apparatus before submitting.
                if(k.lighting>=5&&k.lighting<=8){
                    vec3 delta=yawed(eye-pos,-item.origin.w);
                    float half=k.lighting==8?68.f:12.f;
                    if(delta.z< -18.f||abs(delta.x)>half+reach||
                      (delta.z>1.f&&(abs(delta.x)>half+.6f||delta.z>k.center.z*2+2.f)))continue;
                    if(d>2&&delta.z<0&&!fr.visible(pos+up*1.764f,half+.4f))continue;
                }
            }else if(shore&&d>(f.aerial?1800.f:kind==S::Float?259.f:778.f))continue;
            if(d>k.nearDistance&&glass)continue;
            visible.push_back(item);
            if(d<k.nearDistance&&(!depth||d<37.f)&&(!mirror||d<6.f))near.push_back(item);
        }
        if(visible.empty())continue;
        if(!gpu.ready){
            // Demand load the visible subset. Landing on the beach must
            // not allocate GPU memory for all the underground rooms.
            if(!k.floorField.empty()){
                glActiveTexture(GL_TEXTURE14);
                gpu.field.load(k.fieldSize.x,k.fieldSize.y,GL_R8,GL_RED,GL_UNSIGNED_BYTE,
                               k.floorField.data(),true,false,true);
            }
            gpu.solid.load(k.geo.solid);gpu.fine.load(k.cabin);gpu.pane.load(k.glass);
            if(!k.transport.empty()){
                glActiveTexture(GL_TEXTURE8);
                Bytes pixels(size_t(k.lightSize.x)*k.lightSize.y*2);
                uLongf size=pixels.size();
                require(uncompress(pixels.data(),&size,k.transport.data(),k.transport.size())==Z_OK&&
                        size==pixels.size(),"Corrupt research light packet");
                gpu.flux.load(k.lightSize.x,k.lightSize.y,GL_RG8,GL_RG,GL_UNSIGNED_BYTE,pixels.data(),true);
                vector<u16vec2> main(k.geo.solid.vertices.size(),u16vec2(0));
                vector<u16vec2> fine(k.cabin.vertices.size(),u16vec2(0));
                for(auto& p:k.patches){
                    auto* uv=p.first<main.size()?main.data()+p.first:fine.data()+(p.first-main.size());
                    uv[0]={p.x0,p.y0};uv[1]={p.x1,p.y0};uv[2]={p.x1,p.y1};uv[3]={p.x0,p.y1};
                }
                gpu.solid.lighting(main);gpu.fine.lighting(fine);
            }
            gpu.ready=true;
        }
        if(!started){
            send(shader,f,depth);
            if(!depth){
                studyScreens.bind(5);shader.set("uPanels",5);
                labBase.bind(10);labFine.bind(11);
                shader.set("uLabBase",10);shader.set("uLabFine",11);
                shader.setIntegers("uLabIndex[0]",43,labIndex.data());
                shader.set("uContact",14);plates.bind(12);shader.set("uAtlas",12);
                maritimeProbe.bind(15);shader.set("uProbe",15);
                shader.set("uCarTravel",vec2(lab::travel-f.lift.position,f.lift.velocity));
                shader.set("uRange",reach);
                (reflection.w>0?floorReflection.color:noise).bind(1);
                shader.set("uTransfer",8);shader.set("uMirror",1);
                shader.set("uReflection",reflection);
            }
            started=true;
        }
        shader.set("uRoll",roll);
        shader.set("uSway",kind==S::Float?1.f:0.f);
        if(!depth){
            (gpu.flux.id?gpu.flux:noise).bind(8);
            shader.set("uArea",k.lighting);
            shader.set("uField",k.fieldBounds);
            if(!k.floorField.empty())gpu.field.bind(14);
            else noise.bind(14);
            vec2 dim(4,8);
            if(k.lighting>=5&&k.lighting<=8){
                auto& cell=lab::rooms[int(visible[0].size.w)-1];
                auto spec=lab::fit[cell.kind];dim={spec.height,spec.depth};
            }
            shader.set("uDimensions",dim);
        }
        if(glass)gpu.pane.draw(stats,visible);
        else{
            gpu.solid.draw(stats,visible);gpu.fine.draw(stats,near);
        }
    }
    if(started){foam.bind(8);normals.bind(5);}
}
void Renderer::seaFeatures(const Frame& f){
    // Distance fields at the waterline, in metres. Each turbine uses its
    // own support pattern rather than a uniform ring around a central pole.
    int j=0;
    auto foot=[&](vec2 p,float r){
        if(distance(plane(f.view.eye),p)>128.f||!Frustum(f.view.vp).visible(lift(p),r+4))return;
        sea.set("uPosts["+std::to_string(j++)+"]",vec3(p,r));
    };
    for(int i=0;i<6;i++)foot(lab::buoys[i],i<3?1.449f:1.681f);
    for(int i=0;i<4;i++){
        vec2 hub=lab::turbines[i];
        if(i==2){foot(hub,1.529f);continue;}
        if(i==0){
            for(int k=0;k<4;k++)foot(hub+rotate2({4.098f,0},lab::farmYaw[i]+.239f+k*pi*.5f),.244f);
        }else for(int k=0;k<3;k++)foot(hub+rotate2({0,i==1?-10.f:-6.72f},lab::farmYaw[i]+k*tau/3),1.911f);
    }
    sea.set("uPostCount",j);
}
} // namespace isle
