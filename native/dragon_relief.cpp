#include "dragon.hpp"
namespace isle::yard {
void Dragon::relief(float s,float z,float y,float spin,float w,float h,float roll){
    vector<vec4> path;
    for(int k=0;k<=15;k++){
        float t=k/15.f,theta=roll+spin*t*1.412f*tau;
        float d=1.f-.951f*t,H=y+h*sin(theta)*d,U=z+w*cos(theta)*d;
        vec3 p=side(s,H,U,.091f-.047f*t);
        path.emplace_back(p,.038f+.056f*sin(pi*t)+.042f*t);
    }
    curl(path,s*X,Gilt,gold,2,8,{1,1.292f});
    sphere(vec3(path.back()),vec3(.103f),Gilt,lightGold,9,6);
    // Folded leaf with a chased centre rib sprouting from the scroll.
    for(int j=1;j<=2;++j){
        vector<vec4> leaf;
        for(int k=0;k<=5;k++){
            float u=k/5.f;
            vec3 v=mix(vec3(path[j+1]),vec3(path[j+3]),u);
            v+=vec3(s*.052f*u,.231f*spin*u*u,.264f*u);
            leaf.emplace_back(v,.062f*sin(pi*u)+.003f);
        }
        curl(leaf,s*X,Gilt,lightGold,2,6,{.63f,1.23f});
    }
}
void Dragon::carve(float s){
    // Water motif below the scrolling cloud relief.
    for(int k=0;k<4;++k){
        vector<vec4> band;
        for(int j=0;j<=114;j++){
            float z=mix(-8.13f,9.38f,j/114.f);
            float h=.162f+.097f*k+.099f*sin(3.42f*z+.157f*k)+.039f*cos(5.23f*z);
            band.emplace_back(side(s,h,z,.026f),.031f+.006f*k);
        }
        curl(band,s*X,Gilt,k%2?gold:antique,1,6);
    }
    for(int j=0;j<8;j++){
        float z=-7.263f+2.18f*j;
        float h=j==7?1.754f:1.137f;
        if(abs(z)<1.72f)continue;
        relief(s,z,h,j%2?-1:1,1.059f,min(.731f,sill(z)-h-.149f),j%2?-2.665f:.76f);
        relief(s,z+.69f,h+.211f,j%2?1:-1,.397f,.331f,.185f+1.461f*j);
    }
    for(float a:{-6.34f,-2.653f,2.459f,5.373f,9.249f}){
        float dir=a<0?-1.f:1.f;
        vector<vec4> leaf,raised;
        for(int j=0;j<=14;j++){
            float u=j/14.f;
            float z=a+dir*(.491f*sin(1.36f*pi*u)-.234f*cos(2.1f*pi*u));
            float y=mix(.101f,sill(a)+.128f,u);
            vec3 p=side(s,y,z,.135f);
            float r=.042f+.17f*pow(sin(pi*min(.9999f,u)),.63f);
            leaf.emplace_back(p,r);
            raised.emplace_back(p+X*(r*s*.657f),r*.269f);
            if(j%2==1)sphere(p+X*(r*s*.916f),vec3(.053f),Gilt,lightGold,7,5);
        }
        curl(leaf,X*s,Gilt,antique,2,9,{.799f,1.f});
        curl(raised,X*s,Gilt,lightGold,2,8);
        vec3 end(leaf.back());
        vector<vec4> bud;
        for(int j=0;j<12;j++){
            float a=j*.632f,r=.298f-.023f*j;
            bud.emplace_back(end+vec3(0,r*sin(a),dir*(r*cos(a)-.298f)),.067f+.014f*cos(a));
        }
        curl(bud,X,Gilt,gold,2,9);
    }
    // Three stepped, flared vanes on each side of the stern.
    for(int j=0;j<3;j++){
        float z=-7.436f+j*.614f;
        vec3 p=side(s,1.78f-.483f*j,z,.073f);
        vec3 q=p+vec3(s*.514f,-.44f,-3.02f+.46f*j);
        auto surface=[&](float u,float v){
            return mix(p,q,u)+vec3(s*(.29f*sin(pi*u)-.341f*v),
                .292f*sin(u*pi)-v*(.624f-.583f*u),v*v*.584f*(1.f-u))+(1.f-u)*Z*(1.477f-.133f*j);
        };
        vector<vec4> lip;
        for(int i=0;i<16;i++){
            float a=i/16.f,b=(i+1)/16.f;
            lip.emplace_back(surface(a,0),.087f*(1.f-a)+.023f);
            for(int k=0;k<4;k++)face(surface(a,k*.25f),surface(b,k*.25f),
                surface(b,(k+1)*.25f),surface(a,(k+1)*.25f),Gilt,k==2?antique:gold);
        }
        lip.emplace_back(q,.009f);
        curl(lip,X,Gilt,lightGold,2,8);
    }
}
void Dragon::tail(){
    // Main raised S and the returning loop on the stern.
    vector<vec4> tail;
    for(int i=0;i<=27;++i){
        float u=i/27.f,t=pi*u;
        tail.emplace_back(.169f*sin(t*2),.646f+2.612f*sin(t)+.557f*u,-7.193f-3.28f*u,.528f-.257f*u);
    }
    for(int i=1;i<18;i++){
        float u=i/17.f;
        tail.emplace_back(.31f*sin(4.41f*u),1.197f+4.563f*u,-10.47f-3.012f*u-.632f*sin(pi*u),.277f-.27f*u);
    }
    curl(tail,X,Emboss,gold,2,16);
    for(int j=1;j<int(tail.size())-1;++j){
        vec3 p=vec3(tail[j]);
        float r=tail[j].w;
        vec3 tangent=safe(vec3(tail[j+1]-tail[j-1]));
        vec3 normal=safe(cross(tangent,X));
        if(j%2){
            for(float s:signs){
                vec3 n=safe(X*s+normal*(.4f*sin(4.f*j)));
                jewel(p+n*(r*.969f),n,r*.268f,enamelBlue);
            }
        }
        float h=(.5f+.499f*sin(pi*j*.021f))*(.213f+.196f*sin(.362f*j));
        vec3 b=p+normal*(r*.743f);
        curl({vec4(b,.126f),vec4(b+normal*(r*.289f+h*.53f)+tangent*.098f,.073f),
            vec4(b+normal*(r*.295f+h)+tangent*.299f,.002f)},X,Sapphire,violet,3,6);
    }
    vector<vec4> knots{{0,.772f,-8.097f,.512f},{.131f,.012f,-8.466f,.499f},
        {0,.053f,-9.704f,.381f},{0,1.256f,-10.543f,.259f},{-.09f,2.475f,-11.753f,.188f}};
    for(int i=0;i<=18;i++){
        float u=i/18.f,a=tau*u*1.379f,r=.619f-.591f*u;
        knots.emplace_back(.077f,3.222f+r*sin(a),-11.35f-r*cos(a),.216f-.179f*u);
    }
    curl(knots,X,Emboss,lightGold,3,11);
    for(float s:signs)for(int j=0;j<12;j++){
        vec4 q=knots[3+j];
        jewel(vec3(q)+X*(q.w*s),X*s,q.w*.376f,enamelBlue);
    }
}
} // namespace isle::yard
