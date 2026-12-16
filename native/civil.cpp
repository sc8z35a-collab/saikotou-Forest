#include "civil.hpp"

namespace isle::yard {
Civil::Civil(Vessel& v,int i):Fitter(v),k(i),c(civil[k]),
    w(c.width*.5f),clear(c.inner*.5f),y(c.floor),e(y+c.head),h(c.height),door(c.entry){
    static constexpr float noseEnds[]={3.594f,2.315f,3.842f,.833f,2.716f,1.811f,3.053f,3.441f};
    static constexpr float tailEnds[]={8.683f,7.368f,5.953f,6.55f,6.35f,5.30f,7.25f,5.99f};
    front=noseEnds[k];back=tailEnds[k];
    struct Look{vec3 body,lower,detail,walls,chairs,led;int mat;};
    static constexpr Look palette[]={
        {{.735f,.614f,.461f},{.363f,.326f,.272f},{.486f,.445f,.374f},latte,{.289f,.259f,.194f},amber,Satin},
        {cream,{.155f,.283f,.428f},{.787f,.29f,.113f},porcelain,{.243f,.389f,.51f},amber,Enamel},
        {{.821f,.051f,.069f},graf,{.406f,.044f,.047f},storm,coal,{1.467f,.175f,.046f},Enamel},
        {silk,{.56f,.293f,.194f},{.501f,.486f,.457f},porcelain,storm,ice,Satin},
        {{.692f,.864f,.837f},ceramic,latte,snow,{.534f,.392f,.295f},amber,Enamel},
        {porcelain,pine,steel,pine,latte,amber,Gel},
        {{.959f,.926f,.84f},{.738f,.644f,.501f},bronze,cream,walnut,amber,Enamel},
        {snow,pine,bronze,cream,latte,amber,Gel}
    };
    auto m=palette[k];paint=m.body;trim=m.lower;metal=m.detail;lining=m.walls;
    seat=m.chairs;light=m.led;outer=m.mat;
}
void Civil::loft(std::initializer_list<Rib> stations,int mat,vec3 color,float fillet,int div,bool start,bool end,bool openTray){
    auto station=[&](const Rib& r,float a,float sx,float sy){
        float cut=min(r.bevel,min(r.w*.99f,(r.top-r.base)*.499f));
        float t=sin(a),u=cos(a);
        float mid=(r.base+r.top)*.5f,height=(r.top-r.base)*.5f;
        float dx=mix(abs(u),sqrt(abs(u)),fillet),dy=mix(abs(t),sqrt(abs(t)),fillet);
        return vec3(r.center+sx*(r.w-cut+cut*dx),mid+sy*(height-cut+cut*dy),r.z);
    };
    auto generate=[&](const Rib& r){
        vector<vec3> ring;
        for(int i=0;i<4;++i){
            float sx=(i==0||i==3)?1.f:-1.f,sy=i<2?1.f:-1.f;
            for(int j=0;j<=div;++j){
                float a=pi*.5f*(i%2?1.f-float(j)/div:float(j)/div);
                ring.push_back(station(r,a,sx,sy));
            }
        }
        return ring;
    };
    vector<vec3> previous;
    int count=0;
    for(auto r:stations){
        auto rim=generate(r);
        int n=int(rim.size());
        if((!count&&start)||(count+1==int(stations.size())&&end)){
            vec3 hub{r.center,(r.base+r.top)*.5f,r.z};
            for(int j=0;j<n;j++)face(hub,rim[j],rim[(j+1)%n],hub,mat,color,count?Z:-Z);
        }
        if(count>0){
            for(int j=0;j<n;++j){
                // The canopy sill is open above. Thin colour stripes also
                // leave the underside open where the seats pass through.
                if(openTray&&(j==div||(!end&&j==3*div+2)))continue;
                int v=(j+1)%n;
                vec3 normal=safe(cross(previous[v]-previous[j],rim[j]-previous[j]));
                face(previous[j],previous[v],rim[v],rim[j],mat,color,normal);
            }
        }
        previous=std::move(rim);count++;
    }
}
void Civil::cut(vec3 p,vec3 u,vec3 v,vec3 n,float width,float height,float corner,
                int tile,vec3 col,float border,vec3 edge,int count){
    float r=min(.499f*min(width,height),corner);
    vec2 half=vec2(width,height)*.5f-r;
    vec3 a(0),b(0);
    for(int i=0;i<=4*(count+1);++i){
        int j=(i/(count+1))%4;
        float t=pi*.5f*(j+float(i%(count+1))/count);
        vec3 off=p+u*(j==0||j==3?half.x:-half.x)+v*(j<2?half.y:-half.y);
        vec3 dir=u*cos(t)+v*sin(t);
        vec3 q=off+dir*r,s=q+dir*border;
        if(i){
            if(tile>=0)face(p,a,q,p,tile,col,n);
            if(border>.0001f){
                face(a,b,s,q,Titanium,edge,n);
                face(b,s,s-n*.018f,b-n*.018f,Rubber,edge*.658f);
            }
        }
        a=q;b=s;
    }
}
void Civil::grille(vec3 p,vec3 n,float width,float height,vec3 rim){
    vec3 u=safe(cross(up,n));
    float cutout=min(width,height)*.178f;
    cut(p,u,up,n,width,height,cutout,Perforated,seal,.063f,rim,2);
    cut(p+n*.007f,u,up,n,width-.061f,height-.061f,cutout,-1,seal,.017f,graf,2);
    int blades=max(3,int(round(height/.117f)));
    for(int j=0;j<blades;++j){
        float f=(j+.5f)/blades-.5f;
        float l=width-.124f-.121f*ramp(.31f,.51f,abs(f));
        vec3 q=p+n*.028f+up*(f*(height-.042f));
        if(l>.028f)out->boxAxes(origin+q,u*l,up*.028f-n*.009f,n*.051f+up*.019f,Satin,storm*.81f);
    }
}
void Civil::lens(vec3 p,vec3 n,float length,float height,bool tail){
    vec3 u=safe(cross(up,n));
    cut(p,u,up,n,length,height,height*.38f,Titanium,graf,.015f,steel);
    cut(p+n*.012f,u,up,n,length-.061f,height*.546f,height*.19f,Marker,tail?vec3(1.44f,.099f,.033f):lamp,.006f,coal);
}
void Civil::nozzle(vec3 p,float r,bool twin){
    for(int i=0;i<(twin?2:1);i++){
        vec3 q=p+up*(twin?(i?1.032f:-1.032f)*r:0.f);
        line(q-Z*.237f,q,r,Titanium,storm,20,true);
        ring(q,Z,.906f*r,.079f*r,Chrome,steel,24,5);
        line(q,q+Z*.005f,r*.81f,Perforated,coal,24,true);
        ring(q+Z*.012f,Z,.627f*r,.034f*r,Satin,steel,18,6);
        for(int j=0;j<13;++j){
            vec3 v=X*cos(j*tau/13)+up*sin(j*tau/13);
            vec3 t=cross(v,Z);
            face(q+v*(.27f*r)+Z*.018f,q+v*(.8f*r)+Z*.013f,
                 q+v*(.74f*r)+t*(.216f*r)+Z*.027f,q+v*(.229f*r)+t*(.089f*r)+Z*.029f,Satin,ink*1.61f);
        }
        sphere(q+Z*.014f,vec3(.272f,.272f,.155f)*r,Titanium,storm,12,6);
    }
}
void Civil::markings(vec3 p,vec3 n,float width,float height,bool vent){
    vec3 u=safe(cross(up,n));
    cut(p,u,up,n,width,height,.058f,vent?Vent:outer,vent?storm:paint*.912f,.012f,metal*.721f,1);
    for(float a:signs)for(float b:signs){
        vec3 q=p+u*(a*(width*.5f-.038f))+up*(b*(height*.5f-.035f));
        line(q,q+n*.008f,.011f,Chrome,steel,6,true);
    }
    if(!vent){
        vec3 a=p+u*(width*.23f)+up*(height*.17f)+n*.006f;
        out->boxAxes(origin+a,u*(width*.226f),up*.024f,n*.01f,Carbon,ink);
        out->boxAxes(origin+a+up*.024f,u*(width*.144f),up*.009f,n*.012f,Marker,light*.704f);
    }
}
void Civil::spar(float a,float b,float x,float base,float height,vec3 tone,int material){
    if(b-a>.001f)box({x,base+.5f*height,.5f*(a+b)},{.048f,height,b-a},material,tone,true);
}
void Civil::skids(){
    float frontLeg[]={1.93f,1.76f,2.54f,1.54f,1.92f,1.31f,2.756f,1.99f};
    float rearLeg[]={8.83f,7.58f,6.845f,6.58f,5.884f,4.885f,7.9f,7.08f};
    for(int i=0;i<2;i++)for(float s:signs){
        float z=i?rearLeg[k]:frontLeg[k];
        float x=(i&&k==0?2.54f:w*.626f)*s;
        float top=(k==0?.899f:k==2?.367f:y-.058f),len=k==0?1.185f:k==2?.735f:.961f;
        vec3 base{x,0,z};
        soft(base+up*.034f,{.347f,.068f,len},.031f,Rubber,coal);
        soft(base+up*.083f,{.34f,.052f,len*.884f},.023f,Titanium,metal);
        for(float a:signs){
            vec3 foot=base+up*.112f+Z*(a*len*.306f);
            vec3 root=base+up*top+Z*(a*len*.082f)-X*(s*.153f);
            strip(foot,root,.087f,.073f,Titanium,steel,X);
            vec3 ram=foot+X*(s*.081f);
            line(ram,root+X*(s*.081f),.028f,Chrome,chrome,9);
            line(mix(ram,root,.542f),root,.047f,Satin,storm,9,true);
            line(foot-X*.059f,foot+X*.059f,.051f,Titanium,metal,10,true);
        }
        barrier(base+up*(top*.5f),{.347f,top,len});
    }
}
} // namespace isle::yard
