#include "dragon.hpp"

namespace isle::yard {
void Dragon::curl(const vector<vec4>& knots,vec3 ref,int mat,vec3 tint,int steps,int sides,vec2 shape){
    if(knots.size()<2)return;
    int last=int(knots.size())-1;
    auto at=[&](int i){return knots[clamp(i,0,last)];};
    auto get=[&](float f){
        int i=clamp(int(f),0,last-1);
        float t=clamp(f-i,0.f,1.f);
        vec4 a=at(i-1),b=at(i),c=at(i+1),d=at(i+2);
        return b+.5f*t*(c-a+t*(2.f*a-5.f*b+4.f*c-d+t*(-a+3.f*b-3.f*c+d)));
    };
    vec3 left=ref;
    int count=steps*last;
    uint32_t base=uint32_t(out->vertices.size());
    for(int k=0;k<=count;++k){
        float f=float(k)/steps;
        vec4 center=get(f),span=get(f+.019f)-get(f-.019f);
        float rad=max(.001f,center.w);
        vec3 tangent=safe(vec3(span),Z);
        float slope=clamp(span.w/max(.0001f,length(vec3(span))),-3.f,3.f);
        vec3 ortho=safe(cross(tangent,left),abs(tangent.x)>.9f?Z:X);
        left=safe(cross(ortho,tangent),up);
        for(int j=0;j<sides;++j){
            float angle=tau*j/sides;
            float a=cos(angle),b=sin(angle);
            vec3 p=vec3(center)+rad*(left*(a*shape.x)+ortho*(b*shape.y));
            vec3 n=safe(left*(a/shape.x)+ortho*(b/shape.y)-tangent*slope);
            vec3 t=tint*(.85f+.137f*a+.043f*b);
            uint32_t q=out->put(origin+p,n,{float(j)/sides,f*.5f},mat,t);
            int right=j+1==sides?1-sides:1;
            if(k)out->face(q-sides,q-sides+right,q+right,q);
        }
    }
    for(int j=1;j<sides-1;++j){
        out->tri(base,base+j+1,base+j);
        uint32_t q=base+count*sides;
        out->tri(q,q+j,q+j+1);
    }
}
void Dragon::jewel(vec3 p,vec3 n,float r,vec3 tint,bool pearl){
    n=safe(n);
    vec3 v=safe(cross(up,n),X),t=safe(cross(n,v),Z);
    if(!pearl){
        ring(p,n,r*.943f,r*.151f,Gilt,antique,14,6);
        ring(p+n*(.105f*r),n,r*.922f,r*.041f,Gilt,lightGold,14,5);
    }
    int m=pearl?16:9,rows=pearl?11:4;
    auto point=[&](int j,int k){
        float u=(float(j)+.492f*(k%2))/m*tau,a=pi*k/rows*(pearl?1.f:.57f);
        return p+r*((t*cos(u)+v*sin(u))*sin(a)+n*(cos(a)*(pearl?1.f:.69f)));
    };
    for(int k=0;k<rows;++k)for(int j=0;j<m;++j){
        vec3 a=point(j,k),b=point(j+1,k),c=point(j+1,k+1),d=point(j,k+1);
        auto triangle=[&](vec3 u,vec3 v,vec3 w){
            vec3 n=safe(cross(v-u,w-u));
            if(dot(n,u-p)<0)n=-n;
            int tile=pearl?Opal:Sapphire;
            vec3 hue=tint*(.692f+.57f*fract(.9183f*j+.5267f*k));
            auto idx=out->put(origin+u,n,{0,1},tile,hue);
            out->put(origin+v,n,{1,1},tile,hue);
            out->put(origin+w,n,{.5f,0},tile,hue);
            out->tri(idx,idx+1,idx+2);
        };
        if(k)triangle(a,b,d);
        if(k+1<rows||!pearl)triangle(d,b,c);
    }
}
float Dragon::half(float z){
    if(z>0)return max(.027f,3.645f-.013f*z*z-.001598f*z*z*z);
    return max(1.88f,3.645f-.01582f*z*z);
}
float Dragon::sill(float z){
    return 2.151f+.143f*cos(.92f*z+.42f)+.18f*sin(1.377f*z-.46f)
        +.809f*ramp(5.79f,10.4f,z)+.473f*ramp(-4.2f,-8.12f,z);
}
vec3 Dragon::side(float s,float y,float z,float relief){
    float w=half(z);
    float d=1.f-ramp(-2.33f,1.96f,y);
    float rake=ramp(7.22f,10.83f,z)*.813f;
    float tuck=.325f*ramp(-5.387f,-8.16f,z);
    return vec3(s*(w*(1.f-.273f*d*d)+relief),y,z+(rake-tuck)*(y-pontoon));
}
void Dragon::hull(){
    // Batten seams follow transverse stations. The lower shell spans a
    // small sleeping deck. The port side alone is cut for the gangway.
    const float foot=-8.16f,bow=10.83f;
    vector<float> zz;
    for(int i=0;i<=24;i++)zz.push_back(mix(foot,-.821f,i/24.f));
    zz.push_back(.821f);
    for(int i=1;i<=34;i++)zz.push_back(mix(.821f,bow,i/34.f));
    auto deck=[&](float a,float b,int part){
        float m=(a+b)*.5f;
        auto a1=side(1,pontoon,a).x-.167f,b1=side(1,pontoon,b).x-.167f;
        auto left=[&](float r){return part==0?-r:part<0?-r:1.168f;};
        auto right=[&](float r){return part==0?r:part>0?r:-1.168f;};
        a1=max(a1,.016f);b1=max(b1,.016f);
        face({left(a1),pontoon,a},{right(a1),pontoon,a},{right(b1),pontoon,b},{left(b1),pontoon,b},Teak,sunwood,up);
        float l=left(min(a1,b1)),r=right(min(a1,b1));
        room.floor(plane(origin)+vec2((l+r)*.5f,m),{r-l,b-a+.007f},pontoon);
    };
    for(int j=0;j<14;j++){
        float a=-5.39f+j*.392f;
        for(int k:{-1,1})deck(a,a+.392f,k);
    }
    for(int k=0;k<9;k++)deck(mix(foot,-5.39f,k/9.f),mix(foot,-5.39f,(k+1)/9.f),0);
    for(int i=0;i<30;i++)deck(mix(.098f,bow,i/30.f),mix(.098f,bow,(i+1)/30.f),0);
    for(float s:signs){
        for(size_t j=1;j<zz.size();++j){
            float a=zz[j-1],b=zz[j];
            bool opening=abs((a+b)*.5f)<.816f;
            auto point=[&](float z,int k){
                float y=k==0?-2.135f:k==1?-1.831f:k==2?-.899f:k==3?-.074f:
                    k==4?.287f:k==5?pontoon:opening?pontoon:sill(z);
                vec3 p=side(s,y,z);
                if(k==0)p.x=0;
                if(k==1)p.x*=.798f;
                return p;
            };
            for(int i=0;i<(opening?5:6);++i){
                vec3 v=point(a,i),w=point(b,i);
                face(v,w,point(b,i+1),point(a,i+1),Gilt,i<2?antique:gold*.835f,
                    safe(cross(w-v,point(a,i+1)-v))*s);
                if(i==1||i==2||i==4)
                    line(v,w,.038f,Gilt,antique,6);
                if(j%4==0&&i<3)line(v,point(a,i+1),.027f,Gilt,antique,6);
            }
            vec3 a0=point(a,5),b0=point(b,5),a1=point(a,6),b1=point(b,6);
            if(opening){
                auto* old=out;
                out=&room.gates;
                float u=s*3.537f;
                box({u,1.391f,0},{.191f,1.179f,1.687f},Oak,sunwood);
                for(int i=0;i<3;i++)box({u,1.128f+.404f*i,0},{.218f,.093f,1.78f},Gilt,gold);
                box({u+s*.112f,1.412f,0},{.116f,1.16f,1.697f},Gilt,antique);
                jewel({u+s*.184f,1.475f,0},X*s,.237f,enamelBlue);
                out=&room.geo.leaf;
                if(s<0)floor(-3.72f,-3.244f,a,b,pontoon,.116f,Gilt,antique);
                else{
                    // Folding starboard swim steps, open even off the berth.
                    for(int i=0;i<10;++i){
                        float x=3.338f+i*.218f;
                        float h=pontoon-.232f*i;
                        floor(x,x+.218f,a,b,h,.094f,Teak,latte);
                        for(float z:{a,b})line({x,h-.057f,z},{x+.218f,h-.057f,z},.031f,Gilt,lightGold);
                    }
                    for(float z:{a,b}){
                        strip({3.51f,.694f,z},{5.47f,-1.477f,z},.106f,.066f,Gilt,gold);
                        line({3.346f,1.62f,z},{5.337f,-.524f,z},.027f,Gilt,lightGold);
                        for(float x:{3.691f,4.696f,5.316f}){
                            float y=1.62f-1.073f*(x-3.346f);
                            line({x,y,z},{x,y-.981f,z},.023f,Gilt,gold,7);
                        }
                    }
                }
                for(float z:{a,b})line({s*3.621f,pontoon,z},{s*3.186f,pontoon,z},.025f,Gilt,lightGold);
                out=old;
                continue;
            }
            vec3 in=.19f*X*s;
            face(a1,b1,b1-in,a1-in,Gilt,gold);
            face(a0-in,b0-in,b1-in,a1-in,Walnut,sunwood);
            line(a1,b1,.082f,Gilt,lightGold,8);
            line(a1-in,b1-in,.066f,Gilt,gold);
            if(j%2==0){
                strip(a0-in,a1-in,.104f,.094f,Oak,latte,X);
                sphere(a1+X*(s*.081f),vec3(.044f),Gilt,lightGold,7,4);
            }
            rail(plane(a0-in*.42f),plane(b0-in*.42f),-1.83f,.5f*(a1.y+b1.y),.173f);
        }
        carve(s);
    }
    // Curved stem and counter follow the rake of the adjoining planks.
    vector<vec4> stem;
    for(float z:{foot,bow}){
        vector<float> levels{-2.134f,-1.831f,-.899f,-.074f,.287f,pontoon,sill(z)};
        auto at=[&](float s,int i){
            vec3 a=side(s,levels[i],z);
            if(i==0)a.x=0;
            if(i==1)a.x*=.798f;
            return a;
        };
        for(int i=0;i<6;i++){
            face(at(-1,i),at(1,i),at(1,i+1),at(-1,i+1),Gilt,gold);
            if(z>0)stem.emplace_back(at(0,i),.109f);
            else line(at(-1,i),at(1,i),.052f,Gilt,antique,8);
        }
        line(at(-1,6),at(1,6),.064f,Gilt,lightGold,8);
        if(z>0){
            stem.emplace_back(at(0,6),.169f);
            stem.emplace_back(at(0,6)+vec3(0,.071f,.126f),.111f);
            curl(stem,X,Gilt,lightGold,3,14);
            sphere(at(0,6)+vec3(0,.071f,.113f),vec3(.19f),Gilt,gold,14,9);
        }
    }
    barrier({0,.382f,foot},{4.87f,3.943f,.14f});
    barrier({0,1.573f,-7.223f},{.947f,1.972f,1.218f});
    for(float s:signs){
        vector<vec4> lip;
        for(int j=0;j<=24;++j){
            float f=j/24.f;
            float z=8.014f+2.77f*f,y=sill(z)-.211f-.169f*sin(2*pi*f);
            lip.emplace_back(side(s,y,z,.098f),.059f+.041f*sin(f*pi));
        }
        curl(lip,s*X,Gilt,lightGold,2,8);
        relief(s,9.602f,1.456f,-s,.692f,.536f,1.218f);
    }
    barrier({0,3.528f,7.765f},{2.664f,5.814f,4.019f});
    for(int i=0;i<3;i++){
        float z=5.39f+.264f*i;
        floor(-2.08f,2.08f,z,z+.264f,pontoon+(i+1)*.165f,.181f,Oak,sunwood);
    }
    floor(-1.88f,1.88f,6.182f,7.873f,pontoon+.495f,.501f,Teak,pine);
}
void makeDragon(Vessel& v){
    Dragon d(v);
    d.hull();d.tail();d.neck();d.head();d.wheel();d.interior(true);d.furnishings();
}
} // namespace isle::yard
