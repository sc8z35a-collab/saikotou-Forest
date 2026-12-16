#include "civil.hpp"
namespace isle::yard {
void Civil::fairings(){
    // Maintenance cut lines and inspection covers are different on each
    // product line. All fasteners use the panel's normal rather than world up.
    auto seam=[&](vec3 a,vec3 b,vec3 n,int fix,float scale=1.f){
        vec3 along=safe(b-a),side=safe(cross(n,along));
        strip(a,b,.009f*scale,.015f*scale,Rubber,graf,n);
        for(int i=0;i<fix;i++){
            vec3 q=mix(a,b,(i+.5f)/fix)+side*(.031f*scale);
            line(q,q+n*(.01f*scale),.013f*scale,Titanium,metal,7,true);
            strip(q+n*.011f-along*.008f,q+n*.011f+along*.008f,.003f,.005f,Rubber,graf,n);
        }
    };
    for(float s:signs){
        vec3 n=s*X;
        if(k==0){
            vec3 a{s*1.651f,1.151f,1.238f},b{s*1.967f,1.078f,3.463f};
            seam(a,b,n,7);seam(a+up*.845f,b+up*1.23f,n,7);
            for(float z:{1.083f,2.91f,3.561f}){
                float f=(z-1.012f)/2.436f;
                float x=mix(1.611f,1.937f,f);
                seam({x*s,.753f,z},{x*s,1.938f+.226f*f,z},n,5);
            }
            seam({s*1.201f,2.154f,1.267f},{s*1.687f,2.424f,3.474f},up,6);
            strip({s*.919f,1.997f,.21f},{s*.935f,2.222f,2.237f},.157f,.147f,Titanium,metal);
            for(int j=0;j<4;j++){
                float z=3.047f+.083f*j;
                box({s*1.413f,2.346f,z},{.414f,.052f,.044f},Vent,graf);
            }
            markings({s*2.003f,y+1.641f,4.962f},n,.313f,.241f,true);
            for(int i=0;i<4;++i)box({s*2.014f,.814f+i*.168f,3.71f},{.041f,.047f,.131f},Titanium,storm);
            // Vision sensor above the windshield with a separate gasket.
            soft({s*.337f,h-.269f,3.158f},{.328f,.098f,.44f},.033f,Titanium,graf);
            lens({s*.337f,h-.272f,2.921f},-Z,.182f,.064f);
            for(float z:{4.863f,7.422f,9.087f})
                seam({s*.102f,h-.183f,z},{s*1.373f,h-.183f,z},up,5);
        }else if(k==1){
            seam({s*1.698f,.623f,.619f},{s*1.698f,.623f,2.307f},n,4);
            markings({s*1.706f,.891f,1.609f},n,.727f,.393f,false);
            lens({s*1.704f,1.186f,1.011f},n,.216f,.067f);
            // Smoked skylight strip and demister vents, beside the racks.
            box({s*.557f,h-.115f,1.889f},{.793f,.039f,.406f},Mirror,storm);
            for(float z:{3.978f,5.927f})seam({s*.067f,h-.034f,z},{s*1.223f,h-.034f,z},up,6);
        }else if(k==2){
            // High-contrast duct edges and a two-step carbon side blade.
            vec3 f{s*1.358f,.964f,2.231f},u{s*1.663f,1.027f,2.707f};
            seam({s*1.327f,.621f,.341f},{s*1.498f,.728f,2.083f},n,6,.79f);
            seam({s*1.405f,.438f,.771f},{s*1.453f,.409f,1.712f},n,4,.69f);
            strip(f,u,.048f,.067f,Titanium,steel);
            strip(u,u-up*.659f+Z*.16f,.111f,.081f,Carbon,storm,X);
            grille({s*1.696f,.668f,2.871f},n,.466f,.391f,graf);
            face({s*1.664f,.303f,2.862f},{s*1.576f,.309f,3.62f},{s*1.524f,.857f,3.611f},
                {s*1.679f,.906f,3.076f},Carbon,ink,n);
            strip({s*1.572f,.866f,3.611f},{s*1.702f,1.026f,2.728f},.051f,.109f,Enamel,paint);
            box({s*1.506f,.663f,3.808f},{.017f,.458f,.027f},Rubber,storm);
            box({s*1.485f,.35f,3.315f},{.169f,.088f,1.862f},Carbon,ink);
            lens({s*1.418f,.607f,1.131f},n,.316f,.041f);
            seam({s*1.083f,.826f,.621f},{s*1.288f,1.021f,2.101f},up,5,.619f);
            box({s*1.801f,1.249f,7.04f},{.031f,.048f,1.139f},Satin,metal);
            for(int i=0;i<5;i++)box({s*1.794f,1.429f,7.582f+.047f*i},{.028f,.174f,.019f},Vent,coal);
            strip({s*1.566f,.742f,5.837f},{s*1.813f,.831f,7.149f},.063f,.081f,Titanium,steel);
        }else if(k==3){
            for(float z:{1.049f,2.271f,4.446f,6.26f})
                seam({s*1.657f,.968f,z},{s*1.657f,2.743f,z},n,7);
            seam({s*1.656f,1.954f,4.706f},{s*1.657f,2.39f,6.323f},n,6);
            seam({s*1.656f,.984f,4.706f},{s*1.657f,1.146f,6.323f},n,6);
            for(int i=0;i<2;i++)markings({s*1.662f,1.214f+.459f*i,2.016f},n,.193f,.261f,true);
            box({s*.852f,h-.062f,2.216f},{.475f,.038f,1.866f},Titanium,trim);
            box({s*.817f,h-.023f,2.303f},{.337f,.063f,.795f},Vent,metal);
        }else if(k==4){
            seam({s*1.449f,.716f,4.564f},{s*1.449f,.716f,6.016f},n,3,.53f);
            lens({s*1.451f,1.048f,5.463f},n,.207f,.059f);
            strip({s*1.313f,.566f,1.663f},{s*1.483f,.683f,2.951f},.065f,.053f,Walnut,pine);
        }else if(k==5){
            markings({s*1.227f,.912f,4.296f},n,.521f,.205f,false);
            line({s*1.226f,.349f,2.967f},{s*1.226f,.349f,4.911f},.017f,Satin,graf);
            lens({s*1.224f,.691f,1.271f},n,.175f,.048f);
        }else if(k==6){
            grille({s*1.792f,1.519f,3.583f},n,.308f,.636f,trim);
            for(int j=0;j<3;j++){
                float z=4.352f+j*.082f;
                box({s*1.653f,1.964f,z},{.031f,.287f,.027f},Slats,trim);
            }
            seam({s*1.656f,.731f,5.967f},{s*1.655f,2.484f,5.967f},n,5,.71f);
            lens({s*1.665f,1.113f,2.079f},n,.254f,.047f);
        }else if(k==7){
            for(float z:{.868f,5.141f})lens({s*1.558f,.399f,z},n,.227f,.059f);
            seam({s*1.546f,.39f,3.27f},{s*1.546f,.39f,4.927f},n,4,.617f);
        }
    }
}
} // namespace isle::yard
