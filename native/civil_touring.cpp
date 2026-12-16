#include "civil.hpp"
namespace isle::yard {
void Civil::aero(){
    nose(k);shell(.243f,.251f,6,front,back);
    loft({{back-.031f,1.406f,.273f,2.667f,.431f},{7.461f,1.366f,.293f,2.609f,.467f},
          {7.861f,1.156f,.563f,2.391f,.451f}},Enamel,paint,0.f,6);
    barrier({0,1.47f,7.069f},{2.734f,2.124f,1.567f});
    for(float s:signs){
        vec3 low{s*(w+.018f),y+.236f,front-.165f};
        strip(low,low+Z*.284f-up*.12f,.072f,.058f,Walnut,pine);
        soft({s*.758f,h-.034f,4.413f},{.154f,.067f,2.688f},.031f,Enamel,paint);
        for(float z:{3.212f,5.143f})soft({s*.54f,h-.005f,z},{.848f,.016f,1.418f},.007f,Mirror,storm);
        line({s*.918f,h,front+.238f},{s*.918f,h,back-.299f},.012f,Titanium,steel);
        lens({s*.542f,1.619f,7.883f},Z,.376f,.052f,true);
        for(int j=0;j<9;j++){
            vec3 q{s*.438f,1.04f+j*.087f,7.877f};
            box(q,{.443f,.036f,.047f},Titanium,graf);
        }
    }
    nacelles();
}
void Civil::nordic(){
    nose(k);shell(.191f,.265f,6,front,back);
    loft({{back-.069f,1.225f,.248f,h-.014f,.356f},{5.986f,1.223f,.259f,h-.017f,.334f},
          {6.191f,1.097f,.354f,h-.106f,.312f},{6.27f,.996f,.398f,h-.213f,.27f}},
          Gel,paint,0.f,6);
    barrier({0,1.409f,5.753f},{2.301f,2.111f,.961f});
    for(float s:signs){
        for(int j=0;j<10;j++){
            float a=j*pi*.05f,b=(j+1)*pi*.05f;
            auto edge=[&](float angle){
                return vec3(s*(w-.265f+.267f*cos(angle)),h-.273f+.267f*sin(angle),front);
            };
            vec3 u=edge(a),v=edge(b);
            face(u,v,v+Z*(back-front-.171f),u+Z*(back-front-.171f),Sapele,pine);
        }
        float start=s<0?front:door+c.gap*.5f;
        line({s*w,y+.81f,start},{s*w,y+.81f,back-.18f},.018f,Satin,ink);
        line({s*w,y+.84f,start},{s*w,y+.84f,back-.182f},.013f,Chrome,steel);
        for(float z:{front+.071f,back-.176f})
            box({s*(w+.003f),1.246f,z},{.018f,1.987f,.04f},Titanium,steel);
        lens({s*.663f,1.984f,6.257f},Z,.449f,.079f,true);
        for(int j=0;j<3;++j)box({s*1.222f,1.927f,5.636f+j*.074f},{.02f,.31f,.024f},Satin,storm);
    }
    box({0,h-.003f,(back+front-.171f)*.5f},{1.923f,.011f,back-front-.171f},Sapele,pine);
    nacelles();
}
void Civil::helios(){
    nose(k);shell(.248f,.265f,6,front,back);
    loft({{back-.131f,1.626f,.302f,h-.077f,.339f},{8.637f,1.632f,.326f,h-.082f,.417f},
          {9.286f,1.581f,.388f,h-.151f,.402f},{9.503f,1.42f,.486f,h-.316f,.379f}},Enamel,trim,0,5);
    barrier({0,1.508f,8.388f},{3.112f,2.344f,2.326f});
    for(float s:signs){
        soft({s*1.536f,1.517f,3.79f},{.495f,1.092f,1.132f},.163f,Enamel,paint,true,3);
        grille({s*1.524f,1.532f,3.196f},-Z,.314f,.694f,trim);
        if(s<0)box({s*1.655f,y+.051f,(front+back)*.5f},{.028f,.151f,back-front},Titanium,trim);
        line({s*1.396f,h-.093f,3.383f},{s*1.396f,h-.093f,8.852f},.023f,Copper,bronze);
        box({s*1.661f,2.232f,4.7f},{.023f,.101f,.297f},Satin,trim);
        lens({s*.413f,1.749f,9.524f},Z,.42f,.084f,true);
        lens({s*.687f,1.038f,.003f},-Z,.311f,.087f);
    }
    // The roof drawing calls out a 5.40 by 2.10 m flush PV array.
    for(int i=0;i<3;++i)for(float s:signs)
        solarPanel({s*.525f,h-.013f,4.333f+1.8f*i},X*1.039f,Z*1.788f,up,6,10);
    grille({0,1.213f,9.512f},Z,.897f,.563f,metal);
    nacelles();
}
// The sport model is a separate tub, not a compressed version of the RV.
// The real four metre cabin starts behind a sealed luggage compartment.
void Civil::stratos(){
    constexpr float bow=2.067f,deck=.758f;
    loft({{.009f,.967f,.377f,.699f,.129f},{.299f,1.319f,.248f,.788f,.13f},
          {bow,1.495f,.201f,1.009f,.172f}},Enamel,paint,0.f,1);
    barrier({0,.571f,1.042f},{2.362f,.927f,2.091f});
    loft({{bow,1.489f,.196f,y,.07f},{back,1.501f,.192f,y,.066f},
          {8.321f,1.43f,.264f,y+.002f,.058f}},Carbon,ink,.3f,2);
    loft({{back,1.501f,.241f,1.557f,.172f},{7.643f,1.536f,.268f,1.461f,.16f},
          {8.222f,1.396f,.301f,1.34f,.129f},{8.482f,1.094f,.421f,1.199f,.101f}},Enamel,paint,0,1);
    barrier({0,.924f,7.164f},{2.923f,1.329f,2.45f});
    face({-.613f,.72f,.016f},{.613f,.72f,.016f},{.759f,1.032f,bow},{-.759f,1.032f,bow},Carbon,coal,up);
    face({-.713f,1.008f,bow},{.713f,1.008f,bow},{.873f,h-.096f,3.493f},{-.873f,h-.096f,3.493f},Clear,{.676f,.337f,.113f},safe(up-Z*.565f));
    for(int j=0;j<10;++j){
        float a=bow+(3.493f-bow)*(j+.5f)/10;
        float height=1.009f+.748f*(j+.5f)/10;
        barrier({0,height,a},{1.729f,.099f,.154f});
    }
    barrier({0,.799f,bow},{1.971f,.817f,.152f});
    loft({{3.474f,.898f,h-.122f,h-.054f,.031f},{4.763f,1.113f,h-.125f,h,.056f},
        {5.511f,1.224f,h-.119f,h-.018f,.041f},{back,1.25f,h-.136f,h-.095f,.017f}},
        Enamel,paint,0,1);
    face({-.639f,h-.044f,3.511f},{.639f,h-.044f,3.511f},{.733f,h+.005f,4.763f},{-.733f,h+.005f,4.763f},Carbon,storm,up);
    for(float s:signs){
        vec3 a{s*.713f,1.008f,bow},b{s*.873f,h-.096f,3.493f},d{s*1.109f,h-.056f,4.209f};
        vec3 p{s*1.264f,1.023f,2.623f},q{s*1.316f,1.093f,4.231f};
        face(a,b,d,p,Clear,{.614f,.334f,.121f},safe(X*s+up*.38f));
        face(p,d,q,p,Clear,{.614f,.334f,.121f},X*s);
        face(a,p,{s*1.491f,1.0f,2.38f},{s*1.487f,.93f,bow},Enamel,paint);
        face(p,q,{s*1.495f,.995f,4.236f},{s*1.491f,1.f,2.38f},Enamel,paint);
        strip(a,b,.081f,.082f,Enamel,paint);strip(b,d,.078f,.111f,Enamel,paint);
        strip(d,q,.117f,.104f,Carbon,storm);strip(q,p,.061f,.122f,Enamel,paint);
        strip(a,p,.071f,.065f,Satin,graf);
        strip({s*.581f,.741f,.176f},{s*.654f,1.046f,2.069f},.01f,.079f,Enamel,porcelain);
        float stop=s<0?back:door-.5f*c.gap;
        loft({{bow, .129f,.29f,.967f,.061f,1.366f*s},
              {stop,.156f,.278f,1.095f,.088f,1.343f*s}},Enamel,paint,0,1);
        spar(bow,stop,s*1.347f,y-.115f,.84f,paint);
        barrier({s*1.312f,1.165f,.5f*(bow+stop)},{.154f,1.071f,stop-bow});
        float start=s>0?door+.5f*c.gap:4.18f;
        loft({{start,.127f,y-.033f,h-.076f,.093f,1.305f*s},
              {back,.126f,y-.045f,h-.102f,.097f,1.312f*s}},Enamel,paint,0,1);
        barrier({s*1.306f,1.04f,(start+back)*.5f},{.216f,1.236f,back-start});
        if(s<0)markings({s*1.437f,1.359f,4.8f},s*X,.948f,.466f,true);
        for(float z:{5.472f,5.708f})box({s*1.441f,1.105f,z},{.018f,1.11f,z>5.6f?.054f:.126f},Enamel,cream);
        // Forward side duct and separated aft winglet.
        loft({{2.186f,.186f,.437f,.957f,.085f,s*1.346f},{2.686f,.183f,.372f,1.011f,.102f,s*1.481f},
              {3.742f,.098f,.402f,.831f,.072f,s*1.477f}},Enamel,paint,0,1);
        grille({s*1.371f,.673f,2.152f},-Z,.251f,.375f,steel);
        loft({{6.132f,.411f,.894f,1.621f,.137f,1.333f*s},{6.461f,.445f,.854f,h-.098f,.134f,1.341f*s},
              {7.857f,.463f,.798f,1.692f,.136f,s*1.337f},{8.224f,.37f,.779f,1.482f,.119f,1.312f*s}},
              Enamel,paint,0,2);
        grille({s*1.341f,1.26f,6.11f},-Z,.621f,.444f,steel);
        nozzle({s*1.307f,1.129f,8.521f},.384f);
        lens({s*.587f,.911f,8.503f},Z,.471f,.065f,true);
        vec3 u{s*1.463f,deck*.86f,5.517f},v{s*1.82f,.573f,6.663f},
             r{s*1.815f,.629f,8.447f},t{s*1.392f,.66f,8.187f};
        face(u,v,r,t,Enamel,paint,up);
        face(v,r,{s*1.812f,1.206f,8.573f},{s*1.816f,.94f,7.553f},Enamel,paint,X*s);
        strip(v,r,.053f,.045f,Carbon,ink);
        strip(u,v,.048f,.041f,Satin,steel);
        grille({s*.758f,.527f,.006f},-Z,.286f,.144f,graf);
        barrier({s*1.562f,.872f,7.233f},{.49f,1.194f,2.322f});
    }
    box({0,1.563f,6.942f},{1.324f,.082f,1.816f},Carbon,graf);
    for(int i=0;i<14;i++)box({0,1.627f-.009f*i,6.168f+.119f*i},{1.307f,.061f,.061f},Vent,ink);
}
} // namespace isle::yard
