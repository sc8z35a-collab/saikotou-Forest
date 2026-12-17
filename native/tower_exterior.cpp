#include "tower.hpp"

namespace isle::yard {
// 0 glazed bay, 1 lower pod, 2 wide pod, 3 open terrace on top of a pod.
// There are 4 axes on each long face, 3 on each return. The first three
// storeys step around the double-height foyer and its glazed canopy.
int balcony(int floor,int side,int k){
    if(floor<2)return 0;
    if(floor==2){
        if(side==0)return k==0||k==3;
        if(side==1)return (k%2)==0;
        return k==1;
    }
    if(floor==3){
        if(side==0)return k==0||k==3?2:k==2?1:0;
        if(side==1)return (k%2)==0?2:0;
        if(side==2)return k==1?2:1;
        return k==1?2:0;
    }
    if(floor==4&&side==0&&k==2)return 2;
    if(floor==4&&side==2&&k!=1)return 2;
    if(floor==19&&side==2&&k==2)return 0;
    const int parity=((floor/2+1)&1)^(side==3);
    if((k&1)==parity)return floor%2?2:1;
    return floor%2?0:3;
}
void Tower::handrail(vec3 p,vec3 u,vec3 n,float length,float h){
    int count=max(1,int(ceil(length/1.365f)));
    auto q=p-u*(length*.5f);
    for(int i=0;i<count;i++){
        auto a=q+u*(length*i/count+.006f),b=q+u*(length*(i+1)/count-.006f);
        face(a,b,b+up*h,a+up*h,Clear,{.469f,.546f,.608f},n);
        strip(a,a+up*h,.014f,.022f,Titanium,steel,u);
    }
    strip(q,q+u*length,.077f,.061f,Titanium,steel);
    strip(q+up*h,q+u*length+up*h,.026f,.029f,Chrome,steel);
    rail(plane(q),plane(q+u*length),p.y-.128f,p.y+h,.039f,false);
}
void Tower::pods(vec3 p,vec3 n,bool deep){
    // Transverse section (mm) 3900 -> 6500 -> 3900. A 300 mm tapered
    // lining and a separate cedar return share the same 1850 mm reveal.
    vec3 u=cross(up,n);
    auto point=[&](float s,float h,float z){return p+u*s+up*h+n*z;};
    float a=deep?3.25f:1.95f,b=deep?1.95f:3.25f;
    for(float s:signs){
        float x0=a*s,x1=b*s;
        vec3 edge=point(x0,-.144f,1.85f),high=point(x1,2.956f,1.85f);
        vec3 r=edge-u*(s*.30f),t=high-u*(s*.30f);
        vec3 outN=safe(u*s+up*((a-b)/3.1f));
        vec3 v=n*1.847f;
        face(edge-v,edge,high,high-v,ivory,ivoryTone,outN);
        face(r-v,t-v,t,r,finish(0,4),cream,-outN);
        face(edge,r,t,high,ivory,ivoryTone,n);
        for(float d:{.147f,1.667f})strip(r-n*d+outN*.003f,t-n*d+outN*.003f,.014f,.018f,Satin,walnut,n);
        strip(edge,high,.014f,.027f,Satin,snow,n);
        // Person clearance follows the narrowest section of each half.
        float clear=deep?2.177f:1.661f;
        rail(plane(point(clear*s,0,.051f)),plane(point(clear*s,0,1.83f)),y-.063f,y+2.94f,.098f);
    }
    if(!deep){
        out->boxAxes(origin+point(0,-.147f,.924f),u*3.914f,up*.294f,n*1.851f,ivory,ivoryTone);
        strip(point(-1.547f,-.298f,1.732f),point(1.547f,-.298f,1.732f),.019f,.033f,finish(3,2),white);
    }else{
        out->boxAxes(origin+point(0,-.10f,.921f),u*5.939f,up*.20f,n*1.845f,cedar,white);
        out->boxAxes(origin+point(0,-.109f,1.841f),u*5.822f,up*.229f,n*.045f,Walnut,pine);
        out->boxAxes(origin+point(0,2.931f,.924f),u*3.903f,up*.326f,n*1.851f,ivory,ivoryTone);
        out->boxAxes(origin+point(0,2.765f,.913f),u*3.397f,up*.046f,n*1.816f,cedar,white);
    }
    // Side return of the timber cladding and the recessed ceiling lights.
    for(float s:signs){
        auto l=point(1.546f*s,.013f,.069f),r=point((a-.3f)*s,.013f,.069f);
        auto m=point((b-.3f)*s,2.79f,.069f),t=point(1.546f*s,2.79f,.069f);
        face(l,r,m,t,cedar,white,n);
        vec3 spot=point(s*1.171f,deep?2.731f:2.876f,1.419f);
        box(spot,vec3(.109f,.016f,.109f),Warm,amber);
    }
}
void Tower::bay(vec3 p,vec3 n,int state){
    vec3 u=cross(up,n);
    auto at=[&](float s,float h=0,float depth=0){return p+u*s+up*h+n*depth;};
    auto mass=[&](float x,float h,float w,float height,float d=.275f,float inset=-.1375f,int mat=ivory){
        if(w<.001f||height<.001f)return;
        out->boxAxes(origin+at(x,h,inset),u*w,up*height,n*d,mat,ivoryTone);
    };
    float ceiling=head-y;
    float high=f==1?3.361f:2.384f;
    float width=f==1?3.76f:state?3.08f:3.137f;
    float left=width*.5f;
    for(float s:signs){
        float x=(2.7f+left)*.5f*s;
        mass(x,ceiling*.5f,2.7f-left,ceiling);
        rail(plane(at(left*s,0,-.132f)),plane(at(2.7f*s,0,-.132f)),y,head,.264f);
        mass(s*(left+.061f),high*.5f,.111f,high,.316f,-.155f,finish(1,3));
    }
    mass(0,(ceiling+high)*.5f,width,ceiling-high);
    if(!state){
        float sill=f==1?.039f:.293f;
        mass(0,sill*.5f,width,sill);
        window(plane(at(-left,0,-.127f)),plane(at(left,0,-.127f)),y+sill,y+high,
               1.094f,.049f,coal,true,false,{.246f,.318f,.357f});
        mass(0,sill,width+.058f,.059f,.325f,-.101f,finish(8,3));
        if(f>1)rail(plane(at(-left,0,-.136f)),plane(at(left,0,-.136f)),y-.04f,y+sill,.276f);
        return;
    }
    for(float s:signs){
        vec2 a=plane(at(.907f*s,0,-.119f)),b=plane(at(left*s,0,-.119f));
        window(a,b,y+.038f,y+high,1.3f,.053f,coal,true,s<0,{.318f,.402f,.426f});
        mass(.906f*s,1.077f,.036f,.392f,.094f,-.032f,finish(2,0));
    }
    mass(0,.014f,width,.028f,.309f,-.124f,finish(3,0));
    if(state!=3)pods(p,n,state==2);
    float usable=state==2?5.884f:state==1?3.32f:3.512f;
    vec3 ctr=at(0,-.027f,.917f);
    out->boxAxes(origin+ctr,u*usable,up*.046f,n*1.829f,finish(0,1),white);
    room.floor(plane(origin+ctr),abs(plane(u))*usable+abs(plane(n))*1.861f,origin.y+y-.004f);
    handrail(at(0,0,1.762f),u,n,state==2?4.839f:usable,1.19f);
    if(state==3){
        for(float s:signs)handrail(at(s*1.745f,0,.894f),n,u*s,1.756f);
    }else if(state==2){
        for(float s:signs){
            vec3 top=at(s*2.412f,1.19f,1.762f);
            face(at(s*2.412f,0,1.762f),at(s*2.874f,0,1.762f),top,top,Clear,glassBlue,n);
        }
    }
    float yaw=atan(-n.x,n.z);
    vec3 shrub=at(-1.147f,0,1.077f);
    if(state==2){
        vec3 pos=at(1.564f,0,.951f);
        place(Patio,pos.x,pos.z,yaw);
        shrub=at(-1.879f,0,1.177f);
    }else if((f+int(abs(p.x)*10))%3==0){
        vec3 pos=at(1.019f,0,.94f);
        place(Lounge,pos.x,pos.z,yaw+pi);
    }
    place((f%4==0||f>=18)?Citrus:Fern,shrub.x,shrub.z,yaw);
}
void Tower::skin(){
    for(int side=0;side<4;side++){
        vec3 n=side==0?Z:side==1?-Z:side==2?X:-X;
        int count=side<2?4:3;
        for(int k=0;k<count;k++){
            if(side==0&&f==1&&(k==1||k==2))continue;
            if(side==0&&f==2&&(k==1||k==2)){
                vec2 a(k==1?-5.006f:.411f,8.339f),b(k==1?-.419f:5.006f,8.339f);
                window(a,b,y+.03f,head-.07f,1.17f,.056f,graf,true);
                continue;
            }
            float h=(k-(count-1)*.5f)*5.4f;
            vec3 center=n*(side<2?8.5f:11.2f)+(side<2?X:Z)*h+up*y;
            bay(center,n,balcony(f,side,k));
        }
    }
}
} // namespace isle::yard
