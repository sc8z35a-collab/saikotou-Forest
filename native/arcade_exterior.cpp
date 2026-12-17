#include "arcade.hpp"
namespace isle::yard {
namespace {
using namespace harukas;
const vec3 mullion(.367f,.429f,.469f),aluminium(.826f,.858f,.862f),cap(.631f,.683f,.706f);
}
// Reconstruct the perimeter of the union of all primary floor plates,
// avoiding any internal curtain wall between the contiguous wings.
void Arcade::casing(){
    for(auto zone:shell){
        auto edge=[&](vec2 start,vec2 end,vec3 normal){
            vec2 axis=safe2(end-start);
            float w=distance(start,end);
            vector<float> split{0,w};
            for(auto& q:shell){
                for(auto p:{vec2(q.l,q.n),vec2(q.r,q.s)}){
                    float delta=dot(p-start,axis);
                    if(delta>.001f&&delta<w-.001f)split.push_back(delta);
                }
            }
            std::sort(split.begin(),split.end());
            float begin=-1;
            for(size_t i=1;i<split.size();++i){
                float u=split[i-1],v=split[i];
                if(v-u<.0001f)continue;
                bool internal=false;
                vec2 probe=start+axis*((u+v)*.5f)+plane(normal)*.053f;
                for(auto& z:shell)if(z.covers(probe)){internal=true;break;}
                if(!internal&&begin<0)begin=u;
                if((internal||v>=w-.001f)&&begin>=0){
                    vec2 a=start+axis*begin,b=start+axis*(internal?u:v);
                    if(f==1&&normal.z>.5f&&a.y>35.99f){
                        float x=a.x;
                        for(float center:{-32.f,0.f,35.f}){
                            exteriorWall({x,a.y},{center-3.32f,a.y},normal);
                            x=center+3.32f;
                        }
                        exteriorWall({x,a.y},b,normal);
                    }else if((f==16&&normal.z<-.5f&&a.y==back)||(f==38&&normal.z>.5f&&a.y==terrace)){
                        float centre=f==16?-2.121f:7.325f;
                        float width=4.346f;
                        exteriorWall(a,{centre-.5f*width,a.y},normal);
                        exteriorWall({centre+.5f*width,a.y},b,normal);
                        float high=upper-y-2.688f;
                        box({centre,upper-.5f*high,a.y},{width,high,.179f},spandrel,storm,true);
                        stripSign({centre,y+3.02f,a.y-.131f*normal.z},X*(-normal.z),3.154f,.5f,f==16?GardenSign:PublicLounge);
                        for(float s:signs)
                            box({centre+.5f*width*s,y+1.354f,a.y},{.112f,2.707f,.199f},Titanium,bronze,true);
                    }else{
                        bool office=f>=17&&f<37;
                        bool outer=office&&abs(normal.z)>.5f;
                        exteriorWall(a,b,normal,outer);
                    }
                    begin=-1;
                }
            }
        };
        edge({zone.l,zone.n},{zone.r,zone.n},-Z);
        edge({zone.l,zone.s},{zone.r,zone.s},Z);
        edge({zone.l,zone.n},{zone.l,zone.s},-X);
        edge({zone.r,zone.n},{zone.r,zone.s},X);
    }
}
void Arcade::exteriorWall(vec2 start,vec2 end,vec3 normal,bool doubleSkin){
    float width=distance(start,end);
    if(width<.027f)return;
    vec3 a=lift(start),b=lift(end),axis=(b-a)/width;
    float h=upper-y;
    if(f<0){
        strip(a+up*(y+h*.5f),b+up*(y+h*.5f),h,.882f,finish(1,2),white);
        rail(start,end,y-.17f,upper,.881f);
        return;
    }
    rail(start,end,y-.274f,upper+.061f,.196f);
    bool tall=f>=38;
    bool blind=(f>=2&&f<=12&&normal.x>.5f)||(f>=2&&f<=14&&normal.z<-.5f&&start.y<=north);
    bool truss=f==15||f==16||f==25||f==26||f==31||f==32||f==37||f==56;
    bool clear=f==1||f>=58||f==37||f==16;
    float sill=clear?.105f:truss?.176f:tall?.294f:.291f;
    float crown=clear?.276f:truss?.352f:tall?.564f:.79f;
    float capY=upper-crown;
    vec3 tint=tall?vec3(.119f,.259f,.359f):f>=17?vec3(.197f,.343f,.414f):vec3(.147f,.297f,.354f);
    if(f==37||f>=58)tint={.216f,.398f,.458f};
    vec3 coat=truss?storm:tall?vec3(.172f,.271f,.318f):vec3(.243f,.349f,.391f);
    int n=max(1,int(round(width/(f==1?1.544f:1.347f))));
    float spacing=width/n;
    auto band=[&](float low,float high,float outset,float thickness,int material,vec3 color){
        auto c=up*((low+high)*.5f)+normal*outset;
        strip(a+c,b+c,high-low,thickness,material,color);
    };
    auto pane=[&](float low,float high,float offset,int mat,vec3 c,float count){
        vec3 l=origin+a+normal*offset,r=origin+b+normal*offset;
        room.glass.quad(l+up*low,r+up*low,r+up*high,l+up*high,mat,c,{count,1},vec2(0),normal);
    };
    if(blind){
        band(y,upper,.016f,.221f,Satin,aluminium);
        float lo=y+max(.732f,h*.307f),hi=lo+h*.311f;
        band(lo,hi,.147f,.101f,parapetGrid,storm);
        for(int j=0;j<6;++j){
            float k=mix(lo,hi,(j+.33f)/6.f);
            band(k,k+.061f,.225f,.168f,Titanium,cap);
        }
        band(y,y+.088f,.226f,.117f,Satin,mullion);
        return;
    }
    // Full-height bays have a ceramic frit along the opaque edge and a
    // lighter anodised pressure plate. Actual glass is rendered last.
    band(y,y+sill,.016f,.243f,spandrel,coat);
    band(capY,upper,.016f,.243f,spandrel,coat);
    band(y,y+.086f,.142f,.084f,Titanium,cap);
    band(capY-.038f,capY+.042f,.137f,.086f,Titanium,mullion);
    pane(y+sill-.002f,capY+.002f,.083f,flutedGlass,tint,float(n));
    if(doubleSkin){
        pane(y+.044f,upper-.088f,.347f,prism,tint*1.081f,float(n));
        band(y,y+.096f,.242f,.414f,Satin,aluminium);
    }
    for(int i=0;i<=n;i++){
        bool heavy=i==0||i==n||i%8==0;
        float w=heavy?.124f:(f==1?.085f:.044f);
        vec3 p=a+spacing*i*axis+normal*(doubleSkin?.252f:.111f);
        if(!heavy)interior(true);
        strip(p+up*y,p+up*upper,w,doubleSkin?.286f:.135f,Titanium,heavy?cap:mullion,axis);
        if(!heavy)interior(false);
    }
    if(h>6.9f){
        int m=int(ceil(h/3.61f));
        for(int i=1;i<m;i++)band(y+h*i/m-.052f,y+h*i/m+.052f,.116f,.18f,Titanium,cap);
    }
    // Internal transfer columns are pressed up to the perimeter to keep
    // every circulation corridor free, especially around the two stairs.
    if(!tall&&f!=1)for(int i=4;i<n;i+=8){
        vec3 c=a+spacing*i*axis-normal*.357f;
        if(abs(c.x)>24.f&&abs(c.z-stairAxis)<5.17f)continue;
        box(c+up*(y+h*.5f),{.706f,h,.706f},Satin,silk,true);
        box(c+up*(y+.137f),{.759f,.274f,.759f},Titanium,mullion);
    }
}
void Arcade::groundApron(){
    float h=9.274f;
    auto c=vec3(0,0,south);
    floor(west-3,east+3,south,south+10.97f,.021f,.267f,polishedFloor,ceramic);
    floor(west-3,west,back,south,.021f,.267f,polishedFloor,ceramic);
    for(float z:{37.f,42.f,45.7f})
        box({0,.026f,z},{96.f,.02f,.157f},Titanium,steel);
    for(int i=-9;i<=9;i++)
        box({i*5.05f,.025f,41.47f},{.034f,.012f,10.856f},Titanium,mullion);
    for(float x:{-32.f,0.f,35.f}){
        float l=x-3.32f,r=x+3.32f;
        for(float k:{l,r}){
            box({k,2.38f,south+.16f},{.33f,4.76f,.47f},Satin,cap,true);
            box({k,1.937f,south+.411f},{.094f,3.73f,.044f},Warm,cream);
            for(int j=0;j<3;j++){
                auto p=vec3(k+.339f*(k==l?1.f:-1.f),1.79f,south-.131f*j);
                box(p,{.091f,3.529f,.047f},Titanium,chrome);
                if(j==0)barrier(p,{.119f,3.591f,.307f});
            }
        }
        box({x,4.621f,south},{6.64f,2.371f,.313f},spandrel,storm,true);
        stripSign({x,3.989f,south+.266f},X,4.379f,.807f,x<0?Market:x>1?Platform:Building);
        stripSign({x,3.93f,south-.238f},-X,2.89f,.586f,Way);
        for(float a:{-1.f,1.f}){
            auto near=vec3(x+a*3.15f,0,south+2.1f);
            line(near,near+up*1.1f,.108f,Titanium,steel,12,true);
            line(near+up*.901f,near+up*.923f,.114f,Warm,cream,12);
            barrier(near+up*.547f,{.219f,1.1f,.219f});
        }
    }
    // South entrance: low colonnade, suspended canopy, then the offset
    // east fan roof. The resulting silhouette follows the A-02 elevation.
    for(int k=0;k<=10;++k){
        float x=-43.849f+6.826f*k;
        vec3 foot(x,0,south+7.124f),top=foot+up*h;
        line(foot,top,.176f,Titanium,steel,12);
        barrier(foot+up*(h*.5f),{.363f,h,.363f});
        for(float d:signs){
            auto anchor=top+vec3(2.686f*d,0,1.252f);
            line(foot+up*6.883f,anchor,.083f,Satin,cap,6);
        }
        strip(top-Z*7.125f,top+Z*1.438f,.366f,.213f,Titanium,steel);
        box(foot+up*.282f,vec3(.659f,.564f,.659f),concrete,white);
        if(k<10)for(int r=0;r<3;r++){
            float z=south+1.57f+r*2.695f;
            box({x+3.413f,h-.134f,z},{5.756f,.034f,.083f},Warm,cream);
        }
    }
    box({-10.32f,h+.088f,40.2f},{72.481f,.246f,8.886f},Titanium,steel);
    for(int i=0;i<=39;++i)
        strip(c+vec3(-46.3f+1.84f*i,h-.146f,0),c+vec3(-46.3f+1.84f*i,h-.146f,8.611f),.137f,.083f,Satin,cap);
    stripSign({-6.441f,h-.545f,44.734f},X,12.132f,1.883f,Building);
    vec3 peak(35.511f,14.2f,south+5.116f);
    for(int i=0;i<2;i++){
        vec3 front(i?45.8f:20.4f,9.531f,south+10.5f),rear=front-Z*10.322f;
        vec3 crown(peak.x,peak.y,front.z);
        face(front,rear,crown-Z*10.322f,crown,Clear,glassBlue,up);
        for(int j=0;j<8;j++){
            vec3 a=mix(front,crown,j/7.f);
            strip(a,a-Z*10.322f,.188f,.143f,Titanium,steel);
        }
        for(int k=0;k<=6;k++){
            vec3 q=Z*(k*1.7195f);
            strip(front-q,crown-q,.238f,.194f,Titanium,steel);
        }
        line(front-up*9.531f,front,.201f,Titanium,cap,12);
        barrier(front-up*4.77f,{.418f,9.55f,.418f});
        for(int j=0;j<3;++j){
            vec3 q=Z*(j*5.161f);
            line(front-q,crown-q-up*.737f,.056f,Chrome,chrome,7);
        }
    }
    // Slim secondary porch on the west side.
    box({-40.663f,5.333f,44.17f},{18.81f,.273f,3.934f},Satin,silk);
    for(float x:{-48.691f,-42.513f,-36.212f})
        box({x,2.631f,45.627f},{.243f,5.261f,.247f},Titanium,cap,true);
}
void Arcade::frameTruss(){
    // Truss planes are outside the unitised glazing. Flanges, web,
    // gusset and each diagonal have independent geometric sections.
    float high=f==15?fl(17):f==25?fl(27):f==31?fl(33):upper;
    auto span=[&](vec2 a,vec2 b,vec3 n,int count,float w,bool crossBraced){
        auto node=[&](int i,bool top){
            return lift(mix(a,b,float(i)/count),top?high-.369f:y+.357f)+n*(w+.398f);
        };
        for(int j=0;j<=count;j++){
            bool raised=j%2;
            vec3 p=node(j,raised),q=node(j,!raised);
            if(j<count){
                vec3 next=node(j+1,!raised);
                strip(p,next,w,w*.682f,Satin,mullion);
                if(crossBraced)strip(q,node(j+1,raised),w*.691f,w*.464f,Satin,cap);
                auto d=safe(next-p);
                auto flange=safe(cross(d,n));
                for(float dir:signs){
                    strip(p+dir*.45f*w*flange,next+dir*.45f*w*flange,w*.109f,w,Titanium,cap);
                    bool head=dir>0;
                    strip(node(j,head),node(j+1,head),w*1.027f,w*.941f,Titanium,mullion);
                }
            }
            strip(p,q,.139f,.215f,Titanium,cap);
            auto half=safe(cross(n,up));
            auto outside=p+n*(w*.406f);
            plate(outside,half*(w*2.573f),up*(w*1.932f),Titanium,steel,n);
            for(float k:signs)for(float s:signs){
                auto rivet=outside+half*(k*w*.85f)+up*(s*w*.58f);
                line(rivet,rivet+n*.057f,.047f,Chrome,chrome,6,true);
            }
        }
    };
    if(f==15){
        span({cantilever,south},{12.6f,south},Z,8,.618f,true);
        span({cantilever,terrace},{cantilever,south},-X,4,.614f,true);
        span({cantilever,terrace},{middle,terrace},-Z,4,.618f,true);
    }else if(f==25){
        span({middle,south},{east,south},Z,14,.483f,false);
        span({middle,2.5f},{middle,south},-X,4,.418f,false);
        span({east,2.5f},{east,south},X,4,.418f,false);
    }else if(f==31){
        span({hotel,-21.4f},{east,-21.4f},-Z,12,.509f,false);
        span({east,-21.4f},{east,2.5f},X,4,.42f,false);
    }else if(f==37){
        span({middle,south},{east,south},Z,7,.22f,true);
        span({hotel,back},{east,back},-Z,7,.22f,true);
        span({east,back},{east,south},X,6,.19f,true);
    }else{
        for(float s:signs)span({hotel,s>0?terrace:back},{east,s>0?terrace:back},Z*s,12,.487f,false);
        for(float x:{hotel,east})span({x,back},{x,terrace},x<0?-X:X,4,.421f,false);
    }
}
void Arcade::canopyRoof(){
    auto soffit=[&](Zone q){
        box(lift(q.center(),299.572f),{q.w(),.69f,q.d()},Satin,steel,true);
    };
    soffit({hotel,east,back,-18.515f});
    soffit({hotel,east,-2.948f,terrace});
    soffit({hotel,1.74f,-18.515f,-2.948f});
    soffit({25.346f,east,-18.515f,-2.948f});
    // The visitor roof wraps a clear atrium above the sky garden.
    plate({13.543f,299.836f,-10.7315f},X*23.606f,Z*15.567f,Clear,glassBlue,up);
    for(float x:{hotel,east})for(float z:{back,terrace}){
        line({x,299.64f,z},{x,299.966f,z},.139f,Marker,{1.418f,.156f,.076f},10,true);
    }
    for(int i=0;i<7;i++){
        float x=hotel+1+i*11.888f;
        box({x,299.938f,stairAxis},{.229f,.124f,27.829f},Titanium,cap);
    }
    for(float z:{back,terrace})
        box({9.05f,299.933f,z},{73.522f,.134f,.221f},Titanium,chrome);
    for(int i=0;i<21;i++)
        box({hotel+1.75f+i*3.5f,298.898f,stairAxis},{.13f,.952f,28.55f},Satin,steel);
}
} // namespace isle::yard
