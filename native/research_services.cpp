#include "research.hpp"

namespace isle {
using namespace lab;
using namespace yard;
void Research::networks(){
    // Five longitudinal utilities and five horizontal headers. The two
    // elevations keep unrelated services apart at every intersection.
    int main=make("wetline",Service,[](Builder& b){
        for(auto& pipe:lines){
            vec3 q(pipe.offset,pipe.y,0);
            b.line(q-Z*4.f,q+Z*4.f,pipe.radius,Titanium,pipe.color,10);
            b.line(q-Z*.119f,q+Z*.119f,pipe.radius+.008f,Paint,pipe.color*1.17f,10);
            b.interior(true);
            for(float s:signs){
                vec3 p=q+Z*(1.89f*s);
                b.line(p-Z*.048f,p+Z*.048f,pipe.radius+.019f,Chrome,steel,10,true);
            }
            b.interior(false);
        }
        for(float s:signs){
            b.box({0,3.373f,1.89f*s},{2.397f,.094f,.098f},Titanium,storm);
            for(float d:signs)b.line({1.107f*d,3.37f,1.89f*s},{1.107f*d,6.723f,1.89f*s},.016f,Chrome,chrome,6);
        }
    });
    for(int i=0;i<3;++i){
        float begin=i==2?0.f:11.f,end=i==2?750.f:i==1?733.2f:739.f;
        for(float z=begin;z<end-.01f;z+=8){
            float d=min(end-z,8.f);
            place(main,datum+vec3(runs[i].x,0,z+d*.5f),0,vec3(1,1,d/8));
        }
    }
    int connect=make("bridges",Service,[](Builder& b){
        for(const auto& p:lines){
            vec3 q(p.offset,p.y,p.offset);
            b.duct(q,q+up*.56f,p.radius,Titanium,p.color,10);
            b.ring(q+up*.269f,up,p.radius+.023f,.008f,Satin,steel,12,4);
        }
    });
    for(float z:links){
        for(auto r:runs)place(connect,datum+vec3(r.x,0,z));
        for(int j=0;j<44;++j)place(main,datum+vec3(-175.f+(j+.5f)*(350.f/44.f),.56f,z),
                                          pi*.5f,vec3(1,1,350.f/(44.f*8.f)));
    }
    // Branches drop below the trunks and enter directly through sleeved
    // penetrations in the lintel at each room. Routes do not stop at the
    // door: the run continues to the valve cabinet inside.
    for(auto& cell:rooms){
        int w=int(runs[cell.rail].width);int side=cell.side;
        int id=make("taps"+std::to_string(side*w),Service,[=](Builder& b){
            for(auto& p:lines){
                vec3 q(p.offset,3.103f,-w*.5f+side*p.offset);
                b.line(q,q+up*.417f,p.radius*.556f,Titanium,p.color,9);
                b.line(q,vec3(q.x,3.103f,.354f),p.radius*.556f,Titanium,p.color,9);
                b.line({q.x,3.103f,-.234f},{q.x,3.103f,.413f},p.radius*.824f,Satin,aluminium,8,true);
            }
        });
        place(id,cell.station(),cell.yaw());
    }
    // Fold the service bank round the shaft, on the outside of the car
    // and the inside of the lining. Separate return bends are modelled.
    int riser=make("riser",9,[](Builder& b){
        for(const auto& p:lines){
            // Neighbouring spools drop by 305 mm. The earliest branch is
            // highest, leaving the following four clear of its vertical leg.
            float u=p.offset,h=4.623f-.678f*u,z=-3.844f+u*.86f,x=-2.54f;
            vec3 a(u,p.y,z),turn(x,h,z),foot(x,h,u);
            b.line({u,p.y,-4.8f},a,p.radius,Titanium,p.color,10);
            b.ring({x,h,-2.797f},Z,p.radius+.029f,.017f,Chrome,steel,12,4);
            b.line(a,{u,h,z},p.radius,Titanium,p.color,10);
            b.line({u,h,z},turn,p.radius,Titanium,p.color,10);
            b.line(turn,foot,p.radius,Titanium,p.color,10);
            b.line(foot,{x,travel+3.454f,u},p.radius,Titanium,p.color,12);
            b.duct({x,travel+3.454f,u},{-4.79f,travel+3.454f,u},p.radius,Titanium,p.color,10);
            b.duct({-4.79f,travel+3.454f,u},{-4.79f,travel+1.249f,u},p.radius,Titanium,p.color,10);
            for(float y=5.58f;y<58;y+=3.6f)b.line({x,y-.048f,u},{x,y+.048f,u},
                                                p.radius+.021f,Chrome,steel,9,true);
        }
    },Scene::Shaft);
    place(riser,lobby-up*travel);
}

void Builder::services(Type type){
    float height=fit[type].height;
    for(auto& p:lines){
        vec3 start(p.offset,3.103f,.32f);
        float z=1.448f+.472f*p.offset;
        vec3 bend(p.offset,3.103f,z);
        float h=height>4.1f?4.193f:3.29f;
        // Stagger both legs. Coplanar pipes must never share a centreline.
        float x=10.731f-.552f*p.offset;
        vec3 end(x,h,z);
        vec3 feed(x,h,4.92f+p.offset);
        float r=p.radius*.556f;
        line(start,bend,r,Titanium,p.color,8);
        line(bend,{p.offset,h,z},r,Titanium,p.color,9);
        duct({p.offset,h,z},end,r,Titanium,p.color,8);
        line(end,feed,r,Titanium,p.color,9);
        duct(feed,{feed.x,1.217f,feed.z},r,Titanium,p.color,10);
        interior(true);
        if(p.offset<=0){
            vec3 hand(feed.x,1.689f,feed.z);
            line(hand,hand-X*.17f,.035f,Chrome,steel,10,true);
            ring(hand-X*.171f,X,.111f,.014f,Paint,lastRed,16,5);
            line(hand-X*.171f-Z*.109f,hand-X*.171f+Z*.109f,.01f,Paint,lastRed);
            line(hand-X*.171f-up*.11f,hand-X*.171f+up*.11f,.01f,Paint,lastRed);
            line(hand+up*.362f,hand+up*.362f-X*.114f,.068f,Satin,storm,14,true);
            gauge(hand+up*.362f-X*.112f,-X,.097f,.461f+1.84f*p.offset);
            for(float s:signs){
                vec3 base=hand+up*(.142f*s);
                line(base-up*.019f,base+up*.019f,r+.022f,Chrome,steel,9,true);
            }
        }
        interior(false);
    }
    box({11.508f,1.548f,4.913f},{.192f,2.879f,2.814f},Titanium,graphite);
    for(float s:signs){
        box({10.763f,2.976f,4.91f+s*1.384f},{1.621f,.108f,.09f},Satin,graphite);
        line({10.624f,1.336f,4.91f+s*1.237f},{10.624f,2.932f,4.91f+s*1.237f},.031f,Chrome,steel);
    }
    for(float y:{1.452f,2.636f}){
        box({11.365f,y,4.926f},{.127f,.085f,2.76f},Titanium,aluminium);
        for(auto& pipe:lines){
            vec3 valve(10.731f-.552f*pipe.offset,y,4.92f+pipe.offset);
            line(valve,vec3(11.392f,y,valve.z),.018f,Titanium,steel,7);
            line(valve-up*.024f,valve+up*.024f,pipe.radius*.556f+.016f,Chrome,steel,10,true);
        }
    }
    box({10.775f,.661f,4.913f},{1.371f,1.31f,2.496f},ServicePanel,industrial,true);
    box({10.064f,.867f,4.911f},{.056f,.429f,1.791f},Vent,storm);
    label({10.054f,1.224f,4.866f},Z*1.394f,up*.15f,76,-X);
    for(float k:{2.23f,5.604f,8.78f}){
        vec3 p(k,height>4.1f?4.108f:3.201f,1.448f);
        box(p,{.08f,.046f,1.221f},Titanium,steel);
        for(float s:signs)line(p+Z*(.556f*s),{p.x,height,p.z+.556f*s},.015f,Titanium,aluminium,6);
    }
    // Independent air and lighting runs above the occupied volume.
    if(height>4.1f){
        float z=fit[type].depth*.5f;
        for(float s:signs){
            box({s*7.144f,height-.496f,z},{.864f,.595f,2*z-.442f},Titanium,aluminium);
            for(float i=2.69f;i<2.f*z-1.f;i+=3.61f){
                box({s*7.144f,height-.622f,i},{.996f,.473f,.106f},Satin,storm);
                box({s*7.144f,height-.817f,i+.819f},{.617f,.064f,.986f},Slats,storm);
            }
        }
    }
}
} // namespace isle
