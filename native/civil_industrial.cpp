#include "civil.hpp"
namespace isle::yard {
void Civil::nacelles(){
    // Port and starboard engines have separate intakes, cowl flanges,
    // thermal seams and turbine exits. Keep them outside the pressure cell.
    for(float s:signs){
        vec3 n=X*s;
        if(k==0){
            float x=s*3.008f,z=7.988f;
            loft({{z, .533f,1.213f,3.095f,.174f,x},{z+.237f,.672f,1.101f,3.249f,.306f,x},
                  {10.645f,.672f,1.101f,3.249f,.306f,x},{10.814f,.572f,1.238f,3.107f,.237f,x}},Satin,paint,0,1);
            barrier({x,2.165f,9.411f},{1.31f,2.121f,2.884f});
            loft({{7.923f,.533f,1.207f,3.121f,.147f,x},{8.169f,.659f,1.129f,3.221f,.217f,x},
                {8.297f,.665f,1.121f,3.242f,.236f,x}},Titanium,metal,0,1);
            grille({x,2.119f,7.897f},-Z,.874f,1.481f,storm);
            for(float j:{8.34f,9.64f,10.33f}){
                box({x,3.252f,j},{.792f,.014f,.027f},Rubber,graf);
                box({x+s*.674f,2.18f,j},{.008f,1.582f,.027f},Rubber,graf);
            }
            for(int i=0;i<2;i++){
                markings({s*3.687f,2.227f-i*.58f,9.042f+i*1.08f},n,.943f,.433f,i==1);
                nozzle({x,1.69f+i*.971f,11.118f},.471f);
            }
            soft({s*2.221f,2.105f,8.504f},{.647f,1.339f,2.373f},.137f,Titanium,metal);
            box({s*2.282f,1.953f,7.483f},{.217f,1.15f,1.359f},Vent,graf);
            for(int i=0;i<5;i++)
                line({s*2.015f,1.43f+.244f*i,7.231f},{s*2.416f,1.43f+.244f*i,7.94f},.039f,Titanium,steel,8);
        }else if(k==1){
            float x=s*2.038f,z=6.862f;
            soft({x,1.62f,z+.871f},{.873f,1.494f,1.944f},.244f,Enamel,paint,true,3);
            soft({x,1.611f,8.731f},{.821f,1.411f,.724f},.173f,Enamel,trim,true,3);
            grille({x,1.639f,z-.121f},-Z,.539f,1.032f,cream);
            for(int i=0;i<3;i++)box({s*2.466f,1.629f,7.588f+.137f*i},{.025f,.621f,.069f},Satin,trim);
            nozzle({x,1.624f,9.133f},.331f);
            box({x,2.367f,7.866f},{.404f,.012f,.409f},Slats,storm);
        }else if(k==3){
            float x=s*1.167f;
            for(int j=0;j<2;j++){
                float level=.416f+1.463f*j;
                loft({{6.538f,.557f,level+.013f,level+1.324f,.224f,x},
                      {6.838f,.633f,level,level+1.429f,.296f,x},{7.677f,.633f,level,level+1.429f,.296f,x},
                      {7.96f,.572f,level+.043f,level+1.343f,.23f,x}},Satin,paint,0,1);
                grille({x,level+.711f,6.508f},-Z,.806f,.902f,metal);
                lens({s*1.726f,level+.703f,7.926f},Z,.166f,.106f,true);
                nozzle({x,level+.721f,8.12f},.483f);
                box({s*1.796f,level+.724f,7.427f},{.016f,.786f,.221f},Enamel,trim);
                for(int i=0;i<5;++i)box({s*1.807f,level+.506f+i*.105f,7.011f},{.019f,.051f,.146f},Vent,graf);
            }
        }else if(k==4){
            float x=s*1.17f;
            for(int j=0;j<2;++j){
                float level=.311f+1.113f*j;
                soft({x,level+.531f,6.943f},{.78f,1.051f,1.664f},.227f,Enamel,paint,true,3);
                soft({x,level+.533f,7.655f},{.763f,1.002f,.36f},.132f,Titanium,trim);
                grille({x,level+.521f,6.071f},-Z,.388f,.57f,steel);
                nozzle({x,level+.539f,7.921f},.306f);
                box({s*1.554f,level+.517f,7.202f},{.019f,.162f,.344f},Slats,metal);
            }
        }else if(k==5){
            float x=s*1.051f;
            soft({x,.831f,5.492f},{.348f,.987f,1.314f},.139f,Gel,paint,true,2);
            grille({x,.831f,4.809f},-Z,.185f,.641f,steel);
            nozzle({s*.635f,1.251f,6.308f},.365f,true);
        }else if(k==6){
            float x=s*1.46f;
            loft({{6.193f,.269f,1.113f,2.023f,.136f,x},{6.43f,.42f,.879f,2.316f,.258f,x},
                  {8.681f,.42f,.879f,2.316f,.258f,x},{8.984f,.271f,1.11f,2.113f,.21f,x}},Enamel,paint,0,4);
            grille({x,1.568f,6.171f},-Z,.401f,.831f,trim);
            barrier({x,1.52f,7.65f},{.813f,1.453f,2.947f});
            for(float q:{6.642f,8.03f,8.484f}){
                box({s*1.877f,1.601f,q},{.012f,.939f,.015f},Satin,trim);
                box({x,2.32f,q},{.346f,.009f,.017f},Satin,trim);
            }
            markings({s*1.88f,1.63f,8.27f},n,.337f,.284f,false);
            nozzle({s*1.054f,1.52f,9.731f},.382f,true);
        }
    }
}
void Civil::desert(){
    nose(k);shell(.217f,.372f,1,front,back);
    loft({{back-.012f,1.99f,.504f,h-.25f,.425f},{9.903f,1.992f,.581f,h-.26f,.402f},
          {10.2f,1.644f,.842f,h-.507f,.22f}},Satin,paint,0,1);
    barrier({0,1.877f,9.39f},{3.872f,2.886f,1.487f});
    for(float s:signs){
        float x=1.204f*s;
        // Projected cheek armour, paired optical sensors, and an external
        // cargo stack attached to its own rack aft of the hatch.
        loft({{.133f,.342f,.743f,1.957f,.127f,x},{1.012f,.404f,.578f,2.043f,.156f,x},
              {3.448f,.541f,.473f,2.337f,.162f,s*1.384f},{front,.496f,.472f,2.402f,.152f,s*1.496f}},Satin,paint,0,1);
        barrier({s*1.297f,1.368f,1.714f},{.706f,1.62f,3.121f});
        cut({x,1.359f,.087f},X,up,-Z,.577f,1.095f,.076f,Rubber,ink,.043f,metal,1);
        for(float j:signs){
            vec3 q(x,1.352f+j*.261f,.062f);
            line(q,q-Z*.052f,.197f,Titanium,graf,16,true);
            ring(q-Z*.051f,Z,.147f,.021f,Chrome,steel,20);
            line(q-Z*.052f,q-Z*.056f,.114f,Mirror,blue,16,true);
        }
        soft({s*1.835f,1.477f,2.456f},{.503f,.673f,1.262f},.112f,Satin,paint);
        for(float d:signs){
            line({s*1.901f,1.476f+.142f*d,1.691f},{s*1.901f,1.476f+.142f*d,1.88f},.114f,Titanium,metal,14,true);
            lens({s*1.901f,1.476f+.142f*d,1.684f},-Z,.145f,.091f);
        }
        for(int j=0;j<2;j++){
            float level=1.268f+j*.904f;
            soft({s*2.482f,level,6.266f},{1.071f,.873f,1.962f},.091f,Carbon,ink,true);
            soft({s*2.494f,level,6.243f},{1.078f,.86f,1.913f},.125f,Satin,metal);
            cut({s*2.494f,level,5.269f},X,up,-Z,.821f,.624f,.117f,Satin,metal*.781f,.037f,ink,1);
            handle({s*2.494f,level,5.26f},X,-Z,.325f);
            for(float d:signs)box({s*3.032f,level,6.243f+d*.617f},{.033f,.836f,.089f},Carbon,storm);
            markings({s*3.046f,level,6.236f},X*s,1.063f,.642f,false);
        }
        soft({s*1.206f,3.409f,6.123f},{1.54f,.386f,2.214f},.141f,Titanium,metal);
        box({s*1.199f,3.607f,6.18f},{.886f,.025f,1.317f},Slats,storm);
        soft({s*.827f,3.496f,8.696f},{.932f,.448f,2.026f},.11f,Gel,paint);
        grille({s*.827f,3.526f,7.631f},-Z,.678f,.234f,metal);
        for(int j=0;j<4;j++){
            float z=3.676f+1.371f*j;
            box({s*.768f,h-.184f,z},{1.42f,.025f,.023f},Rubber,ink);
        }
        nozzle({s*.752f,1.915f,10.41f},.521f,true);
        lens({s*1.414f,1.133f,10.235f},Z,.343f,.117f,true);
    }
    soft({0,1.831f,10.362f},{.476f,1.758f,.587f},.128f,Titanium,storm);
    grille({0,1.818f,10.662f},Z,.31f,1.362f,metal);
    nacelles();
}
void Civil::voyager(){
    nose(k);shell(.306f,.313f,5,front,back);
    loft({{back,1.703f,.287f,h-.07f,.359f},{8.717f,1.698f,.318f,h-.118f,.309f},
          {8.91f,1.517f,.479f,h-.29f,.247f}},Enamel,trim,0,5);
    barrier({0,1.585f,8.136f},{3.296f,2.584f,1.609f});
    for(float s:signs){
        box({s*.819f,h-.034f,4.196f},{.547f,.017f,2.504f},Vent,ceramic);
        for(int j=0;j<17;j++)
            box({s*.819f,h-.018f,3.057f+.141f*j},{.577f,.021f,.021f},Titanium,metal*.667f);
        for(float z:{2.315f,3.732f,5.225f,6.78f}){
            strip({-1.351f,h-.038f,z},{1.351f,h-.038f,z},.012f,.018f,Rubber,latte);
            if(s<0||z>3.4f)markings({s*1.701f,y+.355f,z+.629f},s*X,.916f,.483f,false);
        }
        lens({s*.633f,1.473f,8.945f},Z,.559f,.163f,true);
        grille({s*.766f,2.21f,8.961f},Z,.739f,.442f,steel);
        nozzle({s*.747f,.853f,9.101f},.311f);
        for(int j=0;j<4;j++){
            float x=.718f*s+.081f*j;
            box({x,y+.274f,.029f},{.039f,.213f,.047f},Vent,storm);
        }
    }
    box({0,h-.033f,6.316f},{1.342f,.017f,.78f},Titanium,steel);
    box({0,h-.019f,6.316f},{1.243f,.019f,.696f},Mirror,ink);
    nacelles();
}
void Civil::module(){
    nose(k);shell(.393f,.468f,1,front,back);
    for(float s:signs){
        for(float z:{1.469f,5.38f}){
            float reach=z<2?1.223f:1.812f;
            for(float v:signs){
                float y0=v>0?2.86f:.97f;
                vec3 a{s*1.656f,y0,z-reach*.5f},b{s*1.656f,y0,z+reach*.5f};
                face(a,b,b-up*(v*.439f)+Z*(v*.126f),a-up*(v*.806f)+Z*(v*.196f),Satin,trim,X*s);
            }
            markings({s*1.661f,1.813f,z},X*s,.783f,.343f,z>2);
        }
        for(int j=0;j<3;j++){
            float z=3.806f+j*.171f;
            box({s*1.674f,1.87f,z},{.053f,2.18f,.141f},Titanium,j==1?graf:metal);
            strip({s*1.684f,2.946f,z},{s*1.25f,3.397f,z},.057f,.141f,Titanium,j==1?graf:metal);
            strip({s*1.684f,.801f,z},{s*1.243f,.344f,z},.057f,.141f,Titanium,j==1?graf:metal);
            box({0,3.418f,z},{2.544f,.055f,.146f},Titanium,j==1?graf:metal);
        }
        lens({s*1.096f,1.187f,.014f},-Z,.134f,.262f);
        box({s*.921f,3.388f,5.262f},{.423f,.029f,1.787f},Enamel,trim);
    }
    soft({0,1.92f,7.243f},{1.302f,2.73f,1.397f},.206f,Satin,metal,true);
    grille({0,1.875f,7.963f},Z,.823f,1.923f,storm);
    nacelles();
}
} // namespace isle::yard
