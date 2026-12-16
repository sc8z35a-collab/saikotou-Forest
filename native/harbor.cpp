#include "habitat.hpp"

namespace isle::yard {
namespace {
const vec3 worn(.831f,.721f,.628f),cement(.884f,.812f,.729f),
    rust(.514f,.272f,.171f),oxidized(.313f,.248f,.201f),wet(.248f,.295f,.241f),
    orange(.926f,.285f,.049f);
constexpr int cast=finish(1,2),boards=finish(0,7),iron=finish(3,3),zinc=finish(3,4);
struct Quay: Fitter {
    using Fitter::Fitter;
    // Local x=0 is aligned with the access ramp, z=0 is the fairway.
    // Independent finger piers face each hatch, including the port hatch.
    void bollard(vec3 p,float k=1){
        box(p+up*(.026f*k),vec3(.427f,.052f,.367f)*k,iron,worn);
        for(float s:signs)for(float j:signs){
            vec3 h=p+vec3(.162f*s,.051f,.126f*j)*k;
            line(h,h+up*(.025f*k),.021f*k,Titanium,oxidized,6,true);
        }
        out->rod(origin+p+up*(.043f*k),origin+p+up*(.256f*k),.098f*k,.078f*k,iron,worn,12);
        line(p+up*(.247f*k),p+up*(.294f*k),.122f*k,iron,white,14,true);
        line(p+up*(.294f*k),p+up*(.303f*k),.102f*k,Satin,oxidized,12,true);
        barrier(p+up*(.148f*k),vec3(.211f,.296f,.21f)*k,false);
    }
    void hanging(vec3 p,float s){
        vec3 n=X*s;
        vec3 o=p+n*.128f-up*.641f;
        ring(o,n,.327f,.119f,Rubber,coal,19,7);
        for(int k=-1;k<=1;k++)ring(o+n*(.041f*k),n,.441f-.011f*abs(k),.011f,Rubber,graf,18,4);
        ring(o+n*.117f,n,.291f,.008f,Rubber,graf,18,4);
        for(float a:signs){
            vec3 h=p+Z*(a*.237f)-n*.115f;
            ring(h,vec3(0,0,1),.068f,.016f,iron,white,9,5);
            vec3 b=o+Z*(a*.188f)+up*.31f;
            vec3 c=p+Z*(a*.216f)+n*.063f+up*.021f;
            line(h+up*.053f,c,.017f,iron,white,6);
            line(c,b+n*.08f,.021f,iron,white,6);
            for(int i=0;i<5;i++)
                ring(mix(c,b+n*.08f,(i+.5f)/5),i%2?Z:n,.038f,.009f,iron,worn,7,4);
        }
    }
    void safety(vec3 p,vec3 n,float radius){
        vec3 axis=cross(up,n);
        ring(p,n,radius,.076f,Gel,orange,32,9);
        ring(p,n,radius+.117f,.011f,Linen,cream,32,5);
        for(int i=0;i<4;++i){
            vec3 a(0);
            for(int j=0;j<=4;++j){
                float t=pi*(.25f+i*.5f)+.111f*(j-2);
                vec3 b=p+radius*(axis*cos(t)+up*sin(t));
                if(j)line(a,b,.0779f,Gel,snow,10);
                if(j==2)line(p+(b-p)*1.19f,p+(b-p)*1.38f,.015f,Linen,cream,6);
                a=b;
            }
        }
    }
    void bench(vec3 p,float length){
        for(int j=-1;j<2;j++){
            vec3 c=p+Z*(length*.397f*j);
            box(c+up*.088f,{.446f,.064f,.088f},Satin,storm);
            box(c+up*.259f,{.068f,.425f,.072f},zinc,steel);
            box(c+up*.426f,{.534f,.075f,.069f},Satin,graf);
            strip(c+X*.187f+up*.416f,c+X*.268f+up*1.007f,.054f,.057f,iron,steel);
        }
        for(int j=0;j<5;j++){
            box(p+vec3(.103f*j-.224f,.483f,0),{.096f,.052f,length},boards,worn*.719f);
            if(j==4)break;
            vec3 t=p+vec3(.184f+.014f*j,.614f+.112f*j,0);
            box(t,{.041f,.103f,length},boards,worn*.872f);
            for(int k=-1;k<=1;k++){
                vec3 h=t+Z*(length*.397f*k);
                line(h-X*.027f,h-X*.015f,.01f,zinc,white,7,true);
            }
        }
        barrier(p+up*.462f,{.508f,.914f,length});
    }
    void shelterRoof(){
        // Four post pairs, through-bolted cross bracing, hip flashings,
        // saw-cut boards and drip edges. The historic sign faces both ways.
        const float y=pontoon,z=-19.87f;
        auto P=[&](float u,float h,float v){return vec3(u,y+h,z+v);};
        shelter(-2.42f,2.42f,z-3.71f,z+3.71f,y-.05f,y+3.38f);
        for(float s:signs){
            float x=s*1.938f;
            for(int j=0;j<=3;j++){
                float a=-3.f+2*j;
                auto foot=P(x,0,a);
                auto cap=P(x,2.675f,a);
                for(int k=0;k<4;k++){
                    float w=.321f-.016f*k;
                    box(foot+up*(.044f+.085f*k),{w,.086f,w},cast,cement);
                }
                box(foot+up*1.448f,{.171f,2.547f,.171f},boards,worn,true);
                box(foot+up*.351f,{.203f,.061f,.195f},iron,worn);
                for(float d:signs){
                    if(j==0&&d<0)continue;
                    if(j==3&&d>0)continue;
                    strip(cap-up*.812f,cap+Z*(.733f*d)-up*.044f,.106f,.094f,boards,worn);
                    vec3 at=cap-up*.661f+Z*(.142f*d);
                    line(at-X*.072f,at+X*.072f,.023f,zinc,steel,6,true);
                }
                strip(cap-up*.797f,cap-X*(s*.64f)-up*.046f,.103f,.086f,boards,cream);
                box(cap-up*.077f,{.242f,.345f,.053f},zinc,steel*.742f);
                for(float d:signs)line(cap-X*(s*.11f)+up*(d*.083f),cap+X*(s*.138f)+up*(d*.083f),.024f,iron,steel,6,true);
                if(s<0)box(P(0,2.623f,a),{4.464f,.14f,.162f},boards,worn,true);
                if(s<0)box(P(0,3.027f,a),{.122f,.756f,.123f},boards,cream);
                strip(P(0,3.411f,a),P(2.388f*s,2.526f,a),.171f,.131f,boards,worn);
            }
            box(P(x,2.656f,0),{.181f,.176f,7.12f},boards,worn);
            for(int j=0;j<9;j++){
                float q=(j+.41f)/9;
                box(P(2.484f*s*q,mix(3.449f,2.528f,q),0),{.079f,.078f,7.53f},boards,worn);
            }
            // Corrugations have actual depth, with narrow shadows in each joint.
            for(int j=0;j<61;++j){
                float a=-3.794f+.1244f*j;
                vec3 v=P(0,3.507f,a),w=P(2.58f*s,2.551f,a);
                vec3 n=safe(vec3(s*.371f,1,0));
                vec3 rise=n*.034f;
                face(v,w,w+Z*.045f+rise,v+Z*.045f+rise,finish(1,1),worn,n-Z*.47f);
                face(v+Z*.045f+rise,w+Z*.045f+rise,w+Z*.084f+rise,v+Z*.084f+rise,finish(1,1),cement,n);
                face(v+Z*.084f+rise,w+Z*.084f+rise,w+Z*.125f,v+Z*.125f,finish(1,1),worn,n+Z*.43f);
            }
            for(float a:signs){
                strip(P(0,3.498f,3.806f*a),P(s*2.605f,2.532f,3.806f*a),.184f,.066f,boards,cream);
                for(float r:{.1f,.9f}){
                    vec3 at=P(s*2.54f*r,mix(3.498f,2.532f,r),3.806f*a);
                    line(at,at+Z*(a*.045f),.018f,zinc,worn,6,true);
                }
            }
            line(P(s*2.538f,2.494f,-3.772f),P(s*2.538f,2.494f,3.779f),.068f,zinc,steel,12,true);
            vec3 a=P(2.534f*s,2.5f,3),b=P(2.076f*s,2.236f,3),c=P(2.076f*s,.238f,3);
            line(a,b,.05f,zinc,worn);
            line(b,c,.046f,zinc,worn);
            line(c,c+X*(s*.176f)-up*.124f,.056f,zinc,worn,9,true);
            for(int j=0;j<3;j++)ring(c+up*(.107f+.887f*j),up,.05f,.008f,iron,steel,10,4);
            box(P(0,2.931f,s*3.659f),{1.856f,.563f,.101f},boards,cream);
            plate(P(0,2.931f,s*3.739f),X*(1.778f*s),up*.503f,PierSign,white,s*Z);
            // Black iron bolts sit over the sign face.
            for(float u:signs)for(float v:signs){
                vec3 o=P(.842f*u,2.931f+.21f*v,s*3.74f);
                line(o,o+Z*(s*.021f),.018f,iron,oxidized,6,true);
            }
        }
        line(P(0,3.557f,-3.91f),P(0,3.557f,3.91f),.099f,zinc,worn,14,true);
        for(float a:{-2.f,2.f}){
            for(float s:signs)line(P(.476f*s,3.182f,a),P(.476f*s,2.51f,a),.014f,zinc,steel);
            fixture(P(0,2.494f,a),1.184f,.126f);
        }
        // Timetable, wooden backboard and a coil of rescue line.
        for(int i=0;i<17;i++)box(P(1.981f,1.584f,-1.522f+.184f*i),{.068f,2.023f,.18f},boards,worn*.844f);
        barrier(P(1.956f,1.48f,0),{.122f,2.23f,3.119f});
        box(P(1.892f,1.743f,.24f),{.116f,1.197f,1.009f},boards,worn*.49f);
        box(P(1.82f,1.743f,.24f),{.03f,1.083f,.914f},zinc,steel);
        plate(P(1.802f,1.742f,.24f),Z*.88f,up*1.023f,Departures,white,-X);
        safety(P(1.769f,1.816f,-.814f),-X,.296f);
        for(int j=0;j<6;j++)ring(P(1.79f-.011f*j,1.73f,1.291f),X,.223f+.004f*j,.013f,Linen,pine,19,6);
        bench(P(1.464f,0,0),3.34f);
    }

    void handrail(vec3 a,vec3 b,float pitch=1.78f,float h=.981f){
        int count=max(1,int(ceil(distance(a,b)/pitch)));
        for(int j=0;j<=count;++j){
            vec3 p=mix(a,b,float(j)/count);
            line(p-up*.08f,p+up*h,.027f,zinc,white,8);
            line(p,p+up*.086f,.052f,iron,white,8,true);
        }
        for(float f:{.523f,1.f})line(a+up*(f*h),b+up*(f*h),.024f+.007f*f,zinc,white,8,true);
        rail(plane(a),plane(b),min(a.y,b.y)-.04f,max(a.y,b.y)+h,.061f,false);
    }
    void shore(){
        float a=-38.56f,b=-29.5f;
        const float grade=1.465f;
        floor(-3,3,-50.6f,a,grade,2.912f,cast,cement);
        for(float s:signs){
            float x=2.71f*s;
            handrail({x,grade,-48.75f},{x,grade,-38.76f});
            box({2.971f*s,.282f,-44.56f},{.091f,2.4f,11.94f},finish(1,4),cement);
            box({2.985f*s,.088f,-44.56f},{.091f,.28f,11.91f},cast,wet);
            x=1.312f*s;
            vec3 p(x,grade,a),q(x,pontoon,b);
            handrail(p,q);
            strip(p,q,.192f,.139f,iron,white);
            for(float t:{.014f,.982f}){
                vec3 f=mix(p,q,t);
                line(f-X*.129f,f+X*.129f,.098f,iron,worn,11,true);
                line(f-X*.155f,f+X*.155f,.048f,Titanium,chrome,9,true);
            }
            box({s*1.913f,.661f,-38.89f},{.63f,1.883f,.732f},Concrete,cement);
        }
        strip({0,grade-.112f,a},{0,pontoon-.112f,b},.184f,2.576f,iron,steel);
        for(int j=0;j<30;j++){
            float t=(j+.5f)/30;
            box({0,mix(grade,pontoon,t)-.019f,mix(a,b,t)},{2.548f,.04f,.298f},
                j%5?finish(3,7):iron,j%5?latte:cement);
        }
        ship.stair(plane(origin)+vec2(0,.5f*(a+b)),{2.624f,b-a},grade,pontoon);
        floor(-3.5f,3.5f,b,-2.5f,pontoon,1.451f,finish(1,3),cement);
        for(int j=0;j<8;++j)box({0,pontoon+.001f,b+j*3.375f},{6.95f,.002f,.009f},Rubber,oxidized);
        for(float s:signs){
            float x=s*3.491f;
            box({x,pontoon-.629f,-16.f},{.098f,1.137f,26.984f},cast,cement);
            box({x+s*.01f,.048f,-16.f},{.098f,.242f,26.98f},cast,wet);
            box({x,pontoon-.032f,-16.f},{.129f,.081f,26.971f},iron,white);
            for(int i=0;i<11;i++){
                vec3 p(x,pontoon,-28.51f+i*2.467f);
                box(p-up*.579f,{.171f,1.186f,.106f},iron,worn);
                if((s>0||i==0||i>=3)&&i%2==0)bollard(p-X*(s*.387f));
                if(s>0||i==0||i>=3)hanging(p+Z*.679f,s);
                if(i%3==0)line(p-up*.386f,p-up*7.86f,.153f,iron,steel,10);
            }
            for(float z:{-17.f,-9.f})handrail({x*.932f,pontoon,z},{x*.932f,pontoon,z+1.66f},2,.781f);
        }
        // Low tide boarding stair and two landings open to swimmers.
        for(int i=0;i<12;i++){
            float x=-6.98f+.29f*i,h=pontoon-.19f*(11-i);
            floor(x,x+.29f,-26.43f,-23.424f,h,.371f,cast,cement);
            box({x+.025f,h-.013f,-24.927f},{.05f,.04f,3.006f},cast,worn*.799f);
        }
        for(float z:{-26.44f,-23.41f})
            handrail({-6.88f,-1.206f,z},{-3.31f,pontoon,z});
        shelterRoof();
    }
    void causeway(){
        // Large expansion joints line up with the pile caps. Decks do not
        // share visible top faces, even where their walking bounds meet.
        float y=pontoon;
        floor(-52.f,40.f,-2.5f,2.5f,y,1.518f,finish(1,3),cement);
        for(float s:signs){
            float z=s*2.468f;
            box({-6,.068f,z},{91.93f,.308f,.118f},cast,wet);
            box({-6,y-.066f,z},{91.928f,.099f,.104f},iron,worn);
            for(int j=0;j<=16;j++){
                float u=-51.763f+j*5.697f;
                if(s<0)box({u,y+.001f,0},{.012f,.002f,4.976f},Rubber,oxidized);
                line({u,-10.622f,z*.947f},{u,y-.191f,z*.947f},.191f,cast,cement,9);
            }
        }
        for(int id=1;id<firstModern;id++){
            auto d=berthAt(id);
            float x=d.finger()-origin.x;
            float s=d.center.y>origin.z?1.f:-1.f;
            float a=s*2.5f,b=s*17.5f;
            float entry=d.center.y-origin.z+d.door;
            float left=x-d.side*(fingerHalf-.077f),right=x+d.side*(fingerHalf-.077f);
            floor(x-fingerHalf,x+fingerHalf,min(a,b),max(a,b),y,1.152f,finish(0,7),cream);
            for(float h:{left,right}){
                box({h,.065f,10*s},{.243f,.252f,14.93f},cast,wet);
                box({h,y-.063f,10*s},{.222f,.098f,15.f},zinc,steel);
                for(int j=0;j<4;++j){
                    vec3 p(h,y,s*(3.837f+j*4.23f));
                    line(p-up*10.76f,p-up*.041f,.109f,iron,white,7);
                    if(abs(p.z-entry)>1.78f){
                        line(p,p+up*.566f,.074f,iron,cream,8,true);
                        line(p+up*.438f,p+up*.547f,.079f,Warm,amber,8);
                    }
                }
            }
            handrail({right,y,s*3.06f},{right,y,s*16.913f},2.98f);
            for(float j:signs){
                float c=j<0?min(a,b)+.46f:max(a,b)-.46f;
                handrail({left,y,c},{left,y,entry+j*1.051f},2.84f);
            }
            // Leave the seaward ends open so one can jump into the water.
            bollard({left+.241f*d.side,y,s*17.f},.91f);
            for(float j:signs){
                vec3 p(left,y,entry+j*1.526f);
                vec3 q=p-X*(d.side*(fingerOffset-fingerHalf-.46f*d.beam))+vec3(0,-.355f,j*.827f);
                vec3 v=mix(p,q,.5f)-up*.173f;
                line(p,v,.023f,Linen,pine,7);
                line(v,q,.023f,Linen,pine,7);
                ring(p,Z,.07f,.017f,iron,white,11,6);
            }
        }
        // Fixed end of the dragon boat slip. No gangway travels through
        // the jetty while it departs. Stand clear of the 3.64 m gunwale.
        floor(40.f,41.42f,-.794f,.794f,y,.212f,boards,worn);
        for(float j:signs){
            handrail({39.72f,y,j*.801f},{41.274f,y,j*.801f});
            bollard({39.478f,y,1.773f*j});
            if(j>0)for(int k=0;k<6;k++)box({40.147f+.211f*k,y+.002f,0},{.017f,.004f,1.463f},iron,steel);
        }
        for(float x:{-50.f,-16.f,15.f,37.f}){
            float z=x<-46?-1.978f:2.092f;
            vec3 p(x,y,z);
            box(p+up*1.633f,{.104f,3.266f,.104f},zinc,steel,true);
            for(float s:signs){
                strip(p+up*2.657f,p+up*3.323f+X*(s*.701f),.046f,.041f,zinc,worn);
                fixture(p+up*3.25f+X*(s*.717f),.414f,.179f);
            }
            safety(p+up*1.257f-Z*(.152f*sign(z)),-sign(z)*Z,.283f);
        }
    }
};
}
void makePier(Vessel& ship){
    Quay q(ship);
    q.shore();
    q.causeway();
}
} // namespace isle::yard
