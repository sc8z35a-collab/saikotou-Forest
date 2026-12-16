#include "estate.hpp"
namespace isle::yard {
void Estate::baffle(float a,float b,float z,float y,float h,float d){
    wallZ(z,a,b,y,y+h,d,concrete,whitish);
    float mid=(a+b)*.5f;
    for(float s:signs)for(int i=1;i<5;i++){
        float u=y+i*h*.2f;
        box({mid,u,z+s*d*.5f},{b-a,.007f,.009f},Satin,flax);
    }
}
void Estate::fin(float x,float a,float b,float y,float h,float d){
    wallX(x,a,b,y,y+h,d,concrete,whitish);
    for(int i=1;i<5;i++)
        box({x,y+i*h*.2f,(a+b)*.5f},{d+.006f,.007f,b-a},Satin,flax);
}
void Estate::leaf(float x,float z,float width,float h,float y,bool cross,int mat){
    vec3 c(x,y+.5f*h,z),e=cross?Z:X,n=cross?-X:Z;
    vec3 w=e*width,depth=n*.107f;
    out->boxAxes(origin+c,w,up*h,depth,mat,white);
    barrier(c,abs(w)+up*h+abs(depth));
    for(float a:signs){
        auto p=c+e*(a*(width*.5f+.023f));
        out->boxAxes(origin+p,e*.066f,up*h,n*.147f,Titanium,graf);
    }
    handle(c+e*(width*.5f-.109f)+n*.066f-up*.173f,up,n,.434f);
}
void Estate::gapZ(float z,float l,float r,float a,float b,float y,float h,int mat){
    wallZ(z,l,a,y,y+h,.121f,mat,white);
    wallZ(z,b,r,y,y+h,.121f,mat,white);
    wallZ(z,a,b,y+2.374f,y+h,.121f,mat,white);
    for(float x:{a,b})box({x,y+1.188f,z},{.068f,2.376f,.159f},Walnut,walnut);
    box({.5f*(a+b),y+2.381f,z},{b-a,.071f,.16f},Walnut,walnut);
    // Open pocket leaf, recessed into the long jamb.
    float x=(a-l>r-b)?a-.111f:b+.111f;
    box({x,y+1.166f,z},{.209f,2.331f,.153f},finish(0,2),white);
    handle({x,y+1.023f,z+.085f},up,Z,.155f);
}
void Estate::gapX(float x,float l,float r,float a,float b,float y,float h,int mat){
    wallX(x,l,a,y,y+h,.121f,mat,white);
    wallX(x,b,r,y,y+h,.121f,mat,white);
    wallX(x,a,b,y+2.374f,y+h,.121f,mat,white);
    for(float z:{a,b})box({x,y+1.188f,z},{.161f,2.376f,.068f},Walnut,walnut);
    box({x,y+2.381f,(a+b)*.5f},{.16f,.071f,b-a},Walnut,walnut);
    float z=(a-l>r-b)?a-.111f:b+.111f;
    box({x,y+1.17f,z},{.154f,2.334f,.206f},finish(0,2),white);
    handle({x+.088f,y+1.023f,z},up,X,.146f);
}
void Estate::shutters(){
    // Vertical timber brise-soleil are outside the two bedroom windows.
    for(auto uv:{vec3(8.31f,10.21f,15.776f),vec3(12.46f,13.94f,15.776f),
                  vec3(29.6f,31.226f,11.589f),vec3(32.232f,33.761f,11.589f)}){
        float w=uv.y-uv.x,x=(uv.x+uv.y)*.5f,z=uv.z;
        wallZ(z-.047f,uv.x,uv.y,UF,UC,.179f,finish(0,2),white);
        int n=int(w/.121f);
        for(int i=0;i<n;i++){
            float p=uv.x+w*(i+.5f)/n;
            out->box(origin+vec3(p,(UF+UC)*.5f,z+.108f),{.084f,UC-UF,.161f},Walnut,pine*.821f,1,.181f);
        }
        for(float h:{UF+.035f,UC-.032f})box({x,h,z+.054f},{w,.063f,.217f},Titanium,graf);
    }
}
void Estate::envelope(){
    auto south=[&](float z,float a,float b,float y,float u){
        glazing({a,z},{b,z},y,u,1.378f);
    };
    auto east=[&](float x,float a,float b,float y,float u){
        glazing({x,a},{x,b},y,u,1.414f);
    };
    auto opening=[&](float x,float z,float w,float y,float top){
        float h=top-y;
        for(float s:signs){
            vec3 p(x+s*w*.5f,y+h*.5f,z);
            box(p,{.067f,h,.161f},Satin,graf,true);
            line(p-up*.641f+Z*.11f,p+up*.336f+Z*.11f,.018f,Chrome,chrome);
        }
        box({x,y+.015f,z},{w,.031f,.198f},Titanium,steel);
        box({x,top-.056f,z},{w,.112f,.154f},Satin,graf);
    };
    // West wing, main entry and two sets of large pocket sliders.
    fin(2.323f,5.8f,14.166f,GF,3.2f,.248f);
    fin(2.323f,15.243f,15.795f,GF,3.2f,.248f);
    baffle(2.2f,3.986f,15.673f,GF,3.2f,.254f);
    south(15.724f,3.986f,8.919f,GF,CL);
    opening(9.684f,15.719f,1.53f,GF,CL);
    south(15.724f,10.449f,11.4f,GF,CL);
    baffle(11.4f,13.227f,15.671f,GF,3.2f,.258f);
    opening(13.919f,15.723f,1.384f,GF,CL);
    leaf(15.365f,15.73f,1.479f,3.194f,GF,false,finish(0,0));
    south(15.724f,16.148f,19.168f,GF,CL);
    opening(19.972f,15.724f,1.608f,GF,CL);
    south(15.724f,20.776f,24.536f,GF,CL);
    baffle(24.536f,25.8f,15.657f,GF,3.2f,.286f);
    for(int k=0;k<2;k++){
        float y=k?UF:GF,h=k?UC:CL;
        float left=k?1.f:2.2f;
        // North ribbon windows reset above worktops and bathrooms.
        for(auto v:{vec2(left,4.86f),vec2(6.985f,11.944f),vec2(14.108f,25.8f)})
            wallZ(5.956f,v.x,v.y,y,h,.312f,pale,whitish);
        for(auto v:{vec2(4.86f,6.985f),vec2(11.944f,14.108f)}){
            wallZ(5.956f,v.x,v.y,y,y+1.712f,.312f,pale,white);
            south(5.891f,v.x,v.y,y+1.712f,h);
        }
        fin(25.658f,9.164f,k?11.249f:15.79f,y,h-y,.284f);
        if(k){
            east(25.773f,11.249f,12.177f,y,h);
            east(25.773f,13.467f,15.76f,y,h);
        }
        // Four-metre-deep link, open from both homes.
        south(5.151f,25.737f,29.668f,y,h);
        south(9.051f,25.75f,29.673f,y,h);
        for(float x:{25.768f,29.632f})for(float z:{5.2f,9.f})
            box({x,(y+h)*.5f,z},{.133f,h-y,.183f},finish(8,5),white,true);
        wallX(29.734f,.8f,5.18f,y,h,.268f,concrete,whitish);
        for(auto v:{vec2(29.6f,30.667f),vec2(34.21f,40.4f)})
            wallZ(.951f,v.x,v.y,y,h,.302f,pale,whitish);
        wallZ(.951f,30.667f,34.21f,y,y+1.783f,.302f,pale,whitish);
        south(.892f,30.667f,34.21f,y+1.783f,h);
        fin(40.272f,.852f,6.301f,y,h-y,.256f);
        east(40.294f,6.301f,11.545f,y,h);
        if(k){
            fin(29.743f,9.09f,11.6f,y,h-y,.286f);
            south(11.525f,31.226f,32.232f,y,h);
            south(11.523f,33.761f,35.918f,y,h);
            opening(36.682f,11.527f,1.528f,y,h);
            south(11.523f,37.446f,40.396f,y,h);
        }else{
            fin(29.742f,9.071f,9.952f,y,h-y,.284f);
            fin(29.742f,11.129f,11.54f,y,h-y,.284f);
            baffle(29.6f,32.617f,11.465f,y,h-y,.27f);
            south(11.528f,32.617f,35.151f,y,h);
            opening(36.032f,11.53f,1.762f,y,h);
            south(11.529f,36.913f,40.329f,y,h);
        }
        for(float z:{15.741f,11.526f}){
            for(float x:z>12?std::array<float,3>{6.565f,16.212f,20.982f}:std::array<float,3>{35.f,38.748f,40.271f})
                box({x,(h+y)*.5f,z},{.15f,h-y,.186f},Satin,graf,true);
        }
        shelter(left,25.8f,5.8f,15.8f,y-.13f,h+.149f);
        shelter(25.8f,29.6f,5.097f,9.109f,y-.139f,h+.149f);
        shelter(29.6f,40.4f,.8f,11.6f,y-.109f,h+.131f);
    }
    shelter(1,27.2f,15.8f,17.2f,GF-.15f,CL);
    shelter(29.6f,42.f,11.6f,13.2f,GF-.13f,CL);
    wallX(1.129f,5.8f,15.79f,UF,UC,.258f,pale,white);
    baffle(1,2.463f,15.677f,UF,3,.246f);
    south(15.72f,2.463f,6.619f,UF,UC);
    opening(7.464f,15.721f,1.69f,UF,UC);
    south(15.722f,10.21f,12.46f,UF,UC);
    south(15.722f,13.94f,14.676f,UF,UC);
    opening(15.283f,15.719f,1.214f,UF,UC);
    south(15.72f,15.891f,19.116f,UF,UC);
    opening(19.915f,15.718f,1.598f,UF,UC);
    south(15.721f,20.716f,25.723f,UF,UC);
    shutters();
}
void Estate::roof(){
    auto cap=[&](float x0,float x1,float z0,float z1){
        float x=.5f*(x0+x1),z=.5f*(z0+z1);
        float w=x1-x0,d=z1-z0;
        floor(x0,x1,z0,z1,PV,PV-UC,pale,whitish);
        box({x,PV+.007f,z},{w-.221f,.016f,d-.217f},finish(6,2),ceramic);
        for(float s:signs){
            float u=x+s*(w*.5f-.079f),v=z+s*(d*.5f-.078f);
            box({u,PV+.151f,z},{.161f,.306f,d},pale,whitish,true);
            box({x,PV+.151f,v},{w,.309f,.161f},pale,whitish,true);
            box({u,PV+.323f,z},{.182f,.042f,d},finish(8,0),white);
            box({x,PV+.323f,v},{w,.042f,.182f},finish(8,0),white);
        }
    };
    cap(.79f,26.149f,5.39f,16.322f);
    cap(29.386f,41.155f,.392f,12.228f);
    floor(26.149f,29.386f,4.926f,9.338f,PV-.022f,PV-UC-.022f,pale,white);
    auto row=[&](int count,float x,float z,float width,float depth,int unit){
        vec3 dz(0,-.258819f,.965926f),n(0,.965926f,.258819f);
        float pitch=width/count;
        for(int j=0;j<count;j++){
            float u=x+pitch*(j+.5f);
            vec3 c(u,PV+.139f+depth*.12941f,z);
            solarPanel(c,X*(pitch-.048f),dz*depth,n,unit==1?9:6,10);
            // Individual module, weather seal and support brackets.
            for(float s:signs){
                vec3 p=c+.314f*pitch*s*X;
                strip({p.x,PV+.014f,z-.464f*depth},p-dz*(depth*.46f),.048f,.048f,finish(3,4),white,X);
                strip({p.x,PV+.014f,z+.447f*depth},p+dz*(depth*.456f),.044f,.044f,finish(3,4),white,X);
            }
        }
        for(float s:signs){
            vec3 p(x,PV+.03f,z+.371f*s*depth);
            strip(p,p+X*width,.048f,.081f,finish(3,4),white);
        }
    };
    for(int i=0;i<4;i++){
        row(5,2.04f,8.51f+1.971f*i,8.12f,1.62f,1);
        row(7,16.027f,8.51f+1.971f*i,9.467f,1.62f,2);
        row(i==3?6:10,i==3?33.722f:30.092f,3.721f+2.082f*i,i==3?6.507f:10.138f,1.763f,3);
    }
    for(vec4 r:{vec4(13.98f,7.739f,2.59f,3.186f),vec4(32.174f,10.129f,1.749f,1.399f)}){
        float h=r.x<20?1.316f:.685f;
        box({r.x,PV+h*.5f,r.y},{r.z,h,r.w},finish(1,8),white,true);
        box({r.x,PV+h,r.y},{r.z+.138f,.068f,r.w+.094f},finish(8,3),white);
        box({r.x,PV+.372f,r.y+r.w*.51f},{r.z*.809f,.408f,.059f},finish(3,7),steel);
        for(int i=0;i<7;i++)box({r.x,PV+.216f+.051f*i,r.y+r.w*.52f},{r.z*.839f,.022f,.062f},Satin,graf);
    }
}
} // namespace isle::yard
