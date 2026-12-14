// Decode the top hemisphere of a Radiance sky and compress its dynamic range.
#include <glm/glm.hpp>
#include <fstream>
#include <string>
#include <vector>
#include <iostream>
#include <cassert>
using namespace glm;
int main(int argc,char**argv) {
    std::ifstream in(argv[1],std::ios::binary);
    std::string line;
    int h=0,w=0;
    while(std::getline(in,line))if(sscanf(line.c_str(),"-Y %d +X %d",&h,&w)==2)break;
    assert(h==1024 && w==2048);
    std::vector<unsigned char> row(4*w);
    std::vector<vec3> image;
    vec3 sum(0);float hi=0;vec2 sun;
    for(int y=0;y<h/2;y++){
        int a=in.get(),b=in.get(),c=in.get(),d=in.get();
        if(a!=2||b!=2||(c*256+d)!=w)return 2;
        for(int i=0;i<4*w;){
            int n=in.get();if(n<1)return 3;
            if(n>128){int v=in.get();for(int j=0;j<n-128;++j)row[i++]=v;}
            else while(n--)row[i++]=in.get();
        }
        for(int x=0;x<w;x++){
            vec3 v=vec3(row[x],row[x+w],row[x+2*w])*std::ldexp(1.f,int(row[x+3*w])-136);
            image.push_back(v);
            if(v.g>hi){hi=v.g;sun=vec2(x,y)/vec2(w,h/2);}
            sum+=min(v,vec3(4.f));
        }
    }
    sum/=float(image.size());
    std::cerr<<argv[1]<<" average "<<sum.r<<" "<<sum.g<<" "<<sum.b<<" max "<<hi<<" center "<<sun.x<<","<<sun.y<<"\n";
    float exposure=std::stof(argv[2]);
    std::ofstream out(argv[3],std::ios::binary);
    out<<"P6\n"<<w<<" "<<h/2<<"\n255\n";
    for(auto c:image) {
        c=c*(exposure/max(.000001f,sum.g));
        c=sqrt(c/(c+vec3(1)));
        for(int i=0;i<3;i++)out.put(static_cast<unsigned char>(clamp(c[i]*255.f,0.f,255.f)));
    }
}
