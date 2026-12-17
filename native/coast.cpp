#include "world.hpp"
namespace isle {
namespace {
float waviness(vec2 p){
    return .57f*sin(p.x*.283f+p.y*.407f)+.31f*cos(.89f*p.y-.699f*p.x)+.12f*sin(p.x*2.6f+p.y*1.49f);
}
float course(float x){
    return 5.f*sin(x*.056f)+3.3f*sin(x*.092f);
}
bool region(vec2 p){
    vec2 d=abs(p-headland);
    return (d.x<61&&d.y<59)||(p.x>191&&p.x<390&&abs(p.y-ravine.y)<87);
}
bool closed(vec2 p){
    vec2 k=p-headland;
    vec2 q=p-ravine;
    float bed=abs(q.y-course(q.x));
    return (abs(k.x)<20&&k.y<11.3f&&k.y>-14.8f)||
        (abs(k.x)<5.7f&&k.y<0&&k.y>-30)||
        (abs(q.x)<5.75f&&abs(q.y)<58.f)||
        (abs(q.x)<23&&q.y< -42&&q.y> -60)||
        (bed<16.f&&q.x> -36.f);
}
float cutBank(vec2 p,float old){
    vec2 k=p-headland;
    vec2 q=p-ravine;
    if(abs(k.x)<61&&abs(k.y)<59){
        // A broad stone apron, with a lower landing north of the stair.
        float jitter=waviness(k);
        float outer=length(k*vec2(.86f,1));
        float front=1-ramp(-16.9f,-11.83f,k.y);
        float target=keepFloor-.155f-2.564f*front+.093f*jitter;
        float a=1-ramp(14.61f,34.f,abs(k.x));
        float b=ramp(-46.f,-21.8f,k.y);
        float approach=1-ramp(5.5f,15.8f,abs(k.x-6.f));
        float mixIn=max(a*b,approach*ramp(-51.f,-34.f,k.y));
        mixIn=max(mixIn,1-ramp(19.5f,36.f,outer));
        // Fade the apron behind the sea wall too. Without the south
        // falloff a raised strip of terrain reappears offshore.
        float top=mix(old,target,mixIn*(1-ramp(14.f,29.f,k.y)));
        float edge=k.y+.065f*abs(k.x)+.018f*square(k.x)+1.63f*jitter;
        float cliff=ramp(15.1f,31.7f,edge);
        float falloff=(1-ramp(22.f,55.f,abs(k.x)))*(1-ramp(41.f,58.f,k.y));
        float shelf=mix(keepFloor-.945f,-2.075f,cliff)+jitter*(.372f+1.23f*sin(pi*cliff));
        float bluff=mix(top,min(top,shelf),falloff*ramp(12.f,16.6f,edge));
        if(abs(k.x)<18.8f&&k.y>-11.8f&&k.y<10.6f){
            bluff=min(bluff,keepFloor-.184f);
        }
        if(k.y>=-19&&k.y<=-10&&abs(k.x)<=3.1f){
            float step=keepFloor-3.002f+2.68f*sat((k.y+17.34f)/6.83f);
            bluff=min(bluff,step);
        }
        return bluff;
    }
    // A salt-water gorge open to the eastern coast. A taper keeps the
    // island's original ridge and the woodland track above the western end.
    float x=q.x,d=abs(q.y-course(x));
    float ripple=waviness(q);
    float banks=d+.56f*ripple+1.79f*sin(x*.215f+q.y*.053f);
    float wave=ramp(-46.f,-18.f,x)*(1-ramp(96.f,139.f,x));
    float water=-3.86f+.86f*ripple+1.38f*sin(x*.253f+.97f);
    float shelf=mix(bridgeTop-.27f,13.51f,ramp(8,52,abs(x)));
    float wall=mix(water,.645f,ramp(6.4f,12.4f,banks));
    float up=ramp(22.5f,46.5f,banks);
    wall=mix(wall,shelf+1.04f*ripple,up);
    wall+=.83f*sin(.98f*banks+sin(x*.621f))*sin(pi*up);
    float shape=mix(old,wall,wave*(1-ramp(39,72,d)));
    float inlet=(1-ramp(6.7f,19.77f,banks))*ramp(-48.f,-24.f,x)*(1-ramp(104.f,133.f,x));
    shape=mix(shape,min(shape,water+1.87f),inlet);
    // The deck abuts level ground at either end. The surrounding bluff
    // rolls down into the existing forest without a vertical terrain seam.
    float dock=(1-ramp(5.f,24.5f,abs(x)))*ramp(29.5f,44.6f,abs(q.y))*(1-ramp(53.f,82.5f,abs(q.y)));
    shape=mix(shape,bridgeTop-.058f+.033f*ripple,dock);
    float bay=(1-ramp(6.f,22.f,length((q-vec2(-18,-57))*vec2(1,.94f))));
    return mix(shape,19.82f+.094f*ripple,bay);
}
}
void Island::coastline(){
    // Grow first so seeded gathers retain their old save slot. Restore the
    // original vertical offset after cutting the gorge and the headland.
    vector<Prop> tokens;
    for(Cell& c:cells){
        auto& list=c.props;
        list.erase(std::remove_if(list.begin(),list.end(),[&](const Prop& src){
            vec2 p=plane(src.pos());if(!region(p))return false;
            Prop a=src;
            a.model.origin.y-=land.at(p);
            tokens.push_back(a);return true;
        }),list.end());
    }
    auto adjust=[&](int x,int z){
        vec2 p(x,z);
        if(!region(p))return;
        float height=cutBank(p,land.vertex(x,z));
        land.elevation[(z+Relief::cz)*Relief::width+x+Relief::cx]=uint16_t(round((height+64.f)*200.f));
        if((x&1)||(z&1))return;
        auto& soil=land.soilMap[((z+Relief::cz)/2)*Relief::sw+(x+Relief::cx)/2];
        float salt=1-ramp(.51f,3.42f,height);
        float bank=1-ramp(25.f,48.f,abs(p.y-ravine.y-course(p.x-ravine.x)));
        float rock=bank*.79f;
        if(height>2.f)soil.x=min(soil.x,uint8_t(18));
        else soil.x=uint8_t(147.f*salt);
        soil.y=uint8_t(closed(p)&&height>1.2f?187:12);
        soil.z=uint8_t(212*(1-salt)*(1-rock)*(closed(p)?.18f:1.f));
    };
    for(int z=1264;z<1382;++z)for(int x=-230;x<-107;++x)adjust(x,z);
    for(int z=1001;z<1176;++z)for(int x=191;x<390;++x)adjust(x,z);
    Random r(547281);
    for(auto a:tokens){
        vec2 p=plane(a.pos());float h=land.at(p);
        bool tree=a.type<treeCount;
        bool wet=h<.42f;
        if(a.id<0){
            if(closed(p)||((tree||a.type>=Log)&&(wet||land.normal(p).y<.76f)))continue;
            if(tree&&abs(p.x-ravine.x)<17.f&&abs(p.y-ravine.y)<49.f)continue;
            if(tree&&abs(p.x-headland.x)<24.f&&abs(p.y-headland.y)<19.f)continue;
            if(tree&&p.y<headland.y&&p.y>headland.y-39.f&&abs(p.x-headland.x)<17.6f)continue;
            if(tree&&p.x<ravine.x&&p.x>ravine.x-49.f&&abs(p.y-ravine.y)<19.f)continue;
        }else if(closed(p)||wet||land.normal(p).y<.81f){
            // Keep every gatherable reachable on a dry bank.
            for(int i=1;i<=600;++i){
                float angle=float(i)*2.399963f;
                vec2 q=p+vec2(cos(angle),sin(angle))*(sqrt(float(i))*2.55f);
                if(closed(q)||land.at(q)<.61f||land.normal(q).y<.872f)continue;
                p=q;break;
            }
            if(a.type==Berries)a.model.origin.y=.23f;
        }
        a.model.origin=vec4(lift(p,land.at(p)+a.model.origin.y),a.model.origin.w);
        if(a.id>=0)items[a.id].pos=a.pos();
        plant(a.type,a.pos(),a.model.origin.w,vec3(a.model.size),a.model.size.w,a.radius,a.id);
    }
    // Exposed rock shoulders break up the slopes at multiple scales. Keep
    // a clear landing either side of the stair and a channel down the middle.
    auto crag=[&](vec2 q,float size){
        float y=land.at(q);
        if(y<-2.4f||y>bridgeTop-.7f)return;
        vec3 dims(size*r(.67f,1.31f),size*r(.71f,1.26f),size*r(.69f,1.5f));
        plant(Form(Rock+r.index(3)),lift(q,y-.36f*dims.y),r(0,tau),dims,r(.63f,1.06f),max(dims.x,dims.z));
    };
    for(int i=0;i<426;++i){
        float x=r(-35.f,96.f);
        float d=r(7.75f,37.3f);
        vec2 p=ravine+vec2(x,(i%2?1.f:-1.f)*d+course(x));
        float size=r(.48f,3.37f);
        if(abs(x)>4.5f+size||(d<37&&d>16.8f))crag(p,size);
    }
    // Rock ledges and pockets of greenery on the seaward face of the
    // gorge head. Use short plants on ledges too steep for rooted trees.
    for(int j=0;j<292;++j){
        vec2 p=ravine+vec2(r(-49.f,-29.f),r(-32.f,28.f));
        float y=land.at(p);
        if(y>1.031f&&y<31.f){
            if(j%3==0)crag(p,r(1.073f,3.73f));
            else plant(j%4?Thorn:Young,land.point(p,-.15f),r(0,tau),
                vec3(r(.714f,1.72f)),r(.715f,.95f));
        }
    }
    for(float s:{-1.f,1.f}){
        for(int j=0;j<172;++j){
            float x=r(-39.f,67.3f);
            if(abs(x)<4.19f)continue;
            vec2 p=ravine+vec2(x,s*r(12.f,38.2f)+course(x));
            if(land.at(p)<.695f)continue;
            bool palm=j%19==0&&land.normal(p).y>.673f;
            float size=r(.76f,1.423f);
            plant(palm?Coconut:j%3?Thorn:Fan,land.point(p,-.133f),r(0,tau),vec3(size),
                r(.671f,1.012f),palm?.27f*size:0.f);
        }
        for(int j=0;j<75;++j){
            vec2 p=headland+vec2(s*r(3.94f,21.f),r(-14.98f,-11.79f));
            if(j%4==0)crag(p,r(.416f,.83f));
            else plant(j%2?Thorn:BrackenFan,land.point(p,-.051f),r(0,tau),vec3(r(.537f,1.153f)),r(.703f,1.f));
        }
    }
    for(int i=0;i<93;++i)
        crag(headland+vec2(r(-28.f,28.f),r(17.7f,34.5f)),r(.76f,3.25f));
}
} // namespace isle
