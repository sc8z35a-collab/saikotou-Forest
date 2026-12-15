#include "yacht.hpp"

namespace isle::yard {
float MotorYacht::beam(float z){
    float stern=1.f-sat(z/10.f);
    float bow=sat((z-25.18f)/(length-25.18f));
    return 4.605f-1.177f*stern*stern-.142f*square((z-19)/21.f)-
           2.088f*bow*bow-2.195f*pow(bow,5.f);
}
void MotorYacht::rail(vec3 a,vec3 b,bool collision,float h,bool screen){
    vec3 q=b-a,n=safe(cross(up,q));
    int steps=max(1,int(ceil(glm::length(q)/1.58f)));
    for(int j=0;j<=steps;j++){
        vec3 p=mix(a,b,float(j)/steps);
        line(p,p+up*h,.023f);
        line(p,p+up*.053f,.061f,Titanium,steel,10,true);
    }
    line(a+up*h,b+up*h,.037f,Chrome,chrome,9,true);
    if(screen){
        face(a+up*.08f,b+up*.08f,b+up*(h-.04f),a+up*(h-.04f),Clear,vec3(.29f,.49f,.54f),n);
    }else for(int i=1;i<=2;i++)line(a+up*(h*.316f*i),b+up*(h*.316f*i),.009f,Titanium,steel,5);
    if(collision){
        vec3 delta=q/float(steps);
        for(int j=0;j<steps;j++)
            barrier(a+delta*(.5f+j)+up*(h*.5f),abs(delta)+vec3(.064f,h,.064f),false);
    }
}
void MotorYacht::moor(){
    // The fixed pier meets the beach where the sand lies level with the planks.
    // A short hinged gangway spans the final gap to the teak transom.
    constexpr float y=.868f;
    for(int j=0;j<122;++j){
        float z=-31.28f+(j+.5f)*.24f;
        box({0,y-.081f,z},{2.96f,.162f,.232f},Teak,ash*(.847f+.126f*cos(1.83f*j)));
        if(j%2==0)for(float s:signs)line({s*1.24f,y,z},{s*1.24f,y+.003f,z},.013f,Satin,storm,6,true);
    }
    ship.floor(mooring-vec2(0,16.64f),{2.96f,29.31f},y);
    for(float s:signs){
        box({1.22f*s,.586f,-16.652f},{.228f,.39f,29.42f},Oak,walnut);
        for(int i=0;i<=9;++i){
            vec3 p(s*1.396f,0,-29.3f+i*3.f);
            line(p-up*4.54f,p+up*1.46f,.151f,Oak,walnut,11,true);
            line(p+up*1.464f,p+up*1.52f,.162f,Titanium,storm,14,true);
            for(int n=0;n<4;n++)ring(p+up*(1.17f+n*.043f),up,.16f,.023f,Linen,ash,11,4);
            barrier(p-up*1.43f,{.297f,5.84f,.297f});
            if(i%2==1){
                line(p+up*1.527f,p+up*1.69f,.088f,Warm,amber,10,true);
                line(p+up*1.69f,p+up*1.735f,.123f,Satin,storm,10,true);
            }
            if(i<9)for(int j=0;j<8;j++){
                auto strand=[&](float t){return p+vec3(0,1.312f-.181f*sin(pi*t),3*t);};
                line(strand(j/8.f),strand((j+1)/8.f),.022f,Linen,ash,5);
            }
        }
        barrier({1.417f*s,1.11f,-15.9f},{.085f,.541f,27.41f},false);
        // Mooring ropes and double-horn cleats at each corner.
        vec3 tie(s*2.71f,aftDeck,1.12f);
        for(int i=0;i<10;i++){
            auto rope=[&](float t){return mix(tie+up*.181f,vec3(1.396f*s,1.234f,-2.3f),t)-up*(.323f*sin(pi*t));};
            line(rope(i*.1f),rope((i+1)*.1f),.037f,Linen,cream,6);
        }
        for(float d:signs)line(tie+Z*(d*.137f),tie+Z*(d*.137f)+up*.233f,.054f);
        line(tie-Z*.329f+up*.231f,tie+Z*.329f+up*.231f,.053f,Chrome,chrome,10,true);
        rail({s*.994f,y,-2.2f},{s*.994f,aftDeck,.49f});
    }
    floor(-1.045f,1.045f,-2.206f,.486f,.862f,.109f,Titanium,steel);
    for(int j=0;j<13;j++)box({0,.866f,-2.11f+.196f*j},{1.837f,.013f,.157f},Rubber,storm);
}
void MotorYacht::hull(){
    // Loft from the chine through the sheer. The lower passenger window
    // band is a gap in the shell, with actual glazing and narrow mullions.
    const vec3 navy(.073f,.108f,.156f);
    auto deckPoint=[&](float s,float z,float h){return vec3(s*beam(z),h,z);};
    auto plate=[&](float a,float b,float y,float top,float wa,float wb,int mat,vec3 shade){
        for(float s:signs){
            vec3 p=deckPoint(s,a,0),q=deckPoint(s,b,0);
            vec3 n=safe(vec3(s,0,(beam(a)-beam(b))/(b-a)));
            face(p+up*y+X*(wa*s),q+up*y+X*(wa*s),q+up*top+X*(wb*s),p+up*top+X*(wb*s),
                 mat,shade,n,{b-a,top-y});
        }
    };
    auto slice=[&](float a,float b,float y,float w,float t,bool central){
        float l=beam(a)-w,r=beam(b)-w;
        auto slab=[&](float x0,float x1,float z0,float z1){
            vec3 p(x0,y,a),q(x1,y,a),u(z1,y,b),v(z0,y,b);
            face(p,q,u,v,Teak,ash,up);
            face(p-up*t,v-up*t,u-up*t,q-up*t,Gel,porcelain,-up);
            face(p,v,v-up*t,p-up*t,Gel,porcelain,-X);
            face(q,u,u-up*t,q-up*t,Gel,porcelain,X);
            float x=(x0+x1+z0+z1)*.25f;
            ship.floor(mooring+vec2(x,(a+b)*.5f),{.5f*(x1-x0+z1-z0),b-a},y);
        };
        if(central){slab(-l,left,-r,left);slab(right,l,right,r);}
        else slab(-l,l,-r,r);
    };
    const float keys[]={0,1.54f,2.872f,6.61f,7.36f,start,finish,33.43f,35.88f,39.52f,42.4f,length};
    for(int section=0;section<11;++section){
        int count=int(ceil((keys[section+1]-keys[section])/.516f));
        for(int j=0;j<count;++j){
            float a=mix(keys[section],keys[section+1],float(j)/count);
            float b=mix(keys[section],keys[section+1],float(j+1)/count);
            float mid=(a+b)*.5f,w=beam(mid);
            float l=beam(a),r=beam(b);
            float keel=.27f+1.545f*ramp(0,8,mid)*(1.f-.74f*ramp(36.f,44.f,mid));
            for(float s:signs){
                vec3 n=safe(vec3(s,-.221f,(l-r)/(b-a)));
                vec3 p(l*s*.876f,-.492f,a),q(r*s*.876f,-.492f,b);
                face(p,q,{0,-keel,b},{0,-keel,a},Hull,navy,safe(n-up*.982f));
                face(p,q,{r*s,.369f,b},{l*s,.369f,a},Hull,navy,n);
            }
            plate(a,b,.369f,.605f,0,.012f,Hull,navy);
            plate(a,b,.605f,.711f,.012f,.018f,Chrome,steel);
            plate(a,b,.711f,aftDeck,.018f,0,Gel,porcelain);
            barrier({0,-.793f,mid},{2*w,3.113f,b-a+.018f});
            if(mid<35.88f)slice(a,b,aftDeck,.004f,.194f,false);
            if(mid<6.61f){
                if(mid>1.54f)for(float s:signs){
                    auto point=[&](float z){return deckPoint(s,z,mix(aftDeck+.42f,mainDeck+.19f,sat((z-1.54f)/5.07f)));};
                    auto p=point(a),q=point(b);
                    face(deckPoint(s,a,aftDeck),deckPoint(s,b,aftDeck),q,p,Gel,porcelain,X*s);
                    strip(p,q,.094f,.186f,Titanium,steel);
                    if(j%2==0)line(p,p+up*.475f,.018f);
                    line(p+up*.474f,q+up*.474f,.028f);
                }
                continue;
            }
            slice(a,b,mainDeck,.018f,.218f,section==5);
            bool glass=mid>7.36f&&mid<33.43f;
            plate(a,b,aftDeck,1.088f,0,.009f,Hull,navy);
            plate(a,b,1.088f,1.153f,.009f,.013f,Chrome,chrome);
            plate(a,b,1.153f,1.72f,.013f,.026f,Gel,porcelain);
            plate(a,b,1.72f,1.84f,.026f,.033f,Titanium,storm);
            plate(a,b,1.84f,2.739f,.034f,.034f,glass?Clear:Gel,glass?blue:porcelain);
            plate(a,b,2.739f,2.812f,.034f,.035f,Titanium,storm);
            plate(a,b,2.812f,mainDeck,.035f,.006f,Gel,porcelain);
            plate(a,b,mainDeck-.17f,mainDeck-.073f,.049f,.032f,Chrome,chrome);
            float front=.26f+.327f*ramp(31,42,b);
            plate(a,b,mainDeck,mainDeck+front,.006f,-.046f,Gel,porcelain);
            for(float s:signs){
                auto q=deckPoint(s,mid,0);
                if(glass&&j%4==0)box(q+up*2.29f,{.135f,.946f,.088f},Titanium,storm);
                barrier(q+up*2.253f,{.107f+abs(l-r),2.792f,b-a+.02f});
                barrier(q+up*(mainDeck+.513f),{.098f+abs(l-r),1.029f,b-a+.016f},false);
                auto p1=deckPoint(s,a,mainDeck+.979f),p2=deckPoint(s,b,mainDeck+.979f);
                line(p1,p2,.031f,Chrome,chrome);
                line(p1-up*.231f,p2-up*.231f,.011f);
                if(j%3==0)line(p1,p1-up*.866f,.026f);
                line(p1-up*(.977f-front),p2-up*(.977f-front),.038f);
            }
        }
    }
    soft({0,.367f,-.008f},{6.69f,.949f,.232f},.102f,Hull,navy);
    box({0,1.764f,43.795f},{.354f,4.285f,.164f},Gel,porcelain,true);
    for(float s:signs){
        box({s*3.391f,2.134f,6.614f},{1.971f,2.869f,.126f},Gel,porcelain);
        for(int j=0;j<6;j++){
            float z=10.21f+j*4.01f;
            vec3 f(s*(beam(z)+.208f),1.19f,z);
            line(f-up*.413f,f+up*.418f,.179f,Rubber,blue,14,true);
            for(float side:signs)sphere(f+side*up*.412f,{.18f,.176f,.175f},Rubber,blue,12,7);
            line(f+up*.557f,{beam(z)*s,mainDeck+.953f,z},.013f,Linen,cream,5);
        }
        for(float z:{34.9f,38.17f,40.44f}){
            vec3 p((beam(z)-.22f)*s,mainDeck+.321f,z);
            line(p,p+up*.192f,.049f);
            line(p+up*.192f-Z*.213f,p+up*.192f+Z*.213f,.047f,Chrome,chrome,8,true);
        }
    }
    // Recessed scuppers, portlights and polished bow stem.
    for(float s:signs){
        for(float z:{7.014f,11.33f,27.238f,34.429f,36.744f}){
            vec3 p(s*(beam(z)+.054f),3.054f,z);
            soft(p,{.051f,.169f,.688f},.022f,Titanium,steel);
            soft(p+X*(s*.032f),{.019f,.131f,.62f},.009f,Vent,ink);
        }
        for(float z:{34.486f,36.519f,38.63f}){
            vec3 p(s*(beam(z)+.038f),2.27f,z);
            vec3 n=safe(vec3(s,0,(beam(z-.096f)-beam(z+.096f))/.192f));
            ring(p,n,.254f,.038f,Chrome,chrome,23);
            line(p-n*.023f,p+n*.022f,.231f,Mirror,ink,22,true);
        }
        for(float z:{10.491f,28.037f}){
            vec3 a(beam(z)*s,mainDeck+.472f,z);
            line(a,a+Z*.72f,.021f,Chrome,chrome);
        }
    }
    line({0,.431f,43.867f},{0,mainDeck+.63f,43.969f},.121f,Chrome,chrome,12,true);
    // The lower deck ceiling and side decks are physically joined.
    shelter(-4.38f,4.38f,6.58f,33.63f,aftDeck-.173f,mainDeck-.147f);
    shelter(-2.34f,2.34f,2.77f,6.62f,aftDeck-.17f,mainDeck-.15f);
    shelter(-3.763f,3.763f,33.61f,35.86f,aftDeck-.17f,mainDeck-.154f);
}
void MotorYacht::stair(float x,float a,float b,float y,float half,bool outside){
    constexpr int n=16;
    float dz=(b-a)/n,h=deckPitch/n;
    ship.stair(mooring+vec2(x,(a+b)*.5f),{2*half,b-a},y,y+deckPitch);
    for(int i=0;i<n;i++){
        vec3 p(x,y+(i+1)*h,a+(i+.5f)*dz);
        box(p-up*.109f,{2*half,.217f,dz+.003f},outside?Gel:Oak,outside?porcelain:walnut);
        box(p-up*.009f,{2*half-.042f,.026f,dz-.01f},Teak,ash);
        box(p-up*.026f-Z*(.502f*dz),{2*half-.033f,.022f,.022f},Chrome,steel);
        if(i%2==1)box(p-up*.066f-Z*(.503f*dz),{.756f*half,.023f,.008f},Warm,amber);
    }
    for(float s:signs){
        float u=x+s*half;
        bool wall=outside&&u*x>0;
        if(!wall){
            vec3 first(u,y,a),last(u,y+deckPitch,b);
            rail(first,last,false,.98f,!outside);
            strip(first-up*.046f,last-up*.046f,.447f,.09f,outside?Gel:Oak,outside?porcelain:walnut);
        }
        // Only the sides are solid. Headroom between stacked flights stays
        // constant through the deck cutout at every station, not just the ends.
        if(outside){
            for(int j=0;j<8;j++){
                float t=(j+.5f)/8.f;
                barrier({u,y+t*deckPitch+.376f,mix(a,b,t)},{.081f,1.23f,(b-a)/8},false);
            }
        }else{
            barrier({u,y+deckPitch*.5f+.52f,(a+b)*.5f},{.097f,deckPitch+1.041f,b-a},false);
            box({u,y+deckPitch-.101f,(a+b)*.5f},{.107f,.216f,b-a},Gel,porcelain);
        }
    }
    if(!outside){
        vec3 q(x,y+deckPitch,a);
        // Intermediate flights begin exactly here. A guard spanning this
        // edge would fence off the next stair from the landing.
        if(y==pilotDeck)rail(q-X*half,q+X*half,true,.978f,true);
        box(q-up*.107f,{2*half,.212f,.081f},Oak,walnut);
    }
}
void MotorYacht::salonShell(float y,float w,float a,float b,bool helm){
    const float roof=y+deckPitch-.22f;
    float slope=helm?1.331f:1.065f;
    for(float s:signs){
        float x=w*s,l=b-a;
        auto run=[&](float h,float height,float deep,int tile,vec3 color){
            box({x,y+h+height*.5f,(a+b)*.5f},{deep,height,l},tile,color);
        };
        run(0,.653f,.112f,Gel,porcelain);
        run(.559f,.185f,.15f,Titanium,ink);
        run(2.237f,.163f,.145f,Titanium,ink);
        run(2.374f,.276f,.173f,Gel,porcelain);
        run(2.537f,.025f,.219f,Chrome,chrome);
        barrier({x,y+1.33f,(a+b)*.5f},{.14f,2.65f,l});
        vec3 p(x,y+.735f,a);
        face(p,p+Z*l,p+Z*l+up*1.509f,p+up*1.509f,Clear,blue,X*s);
        int panels=helm?6:9;
        for(int j=0;j<=panels;j++){
            float z=mix(a,b,float(j)/panels),lean=(j>0&&j<panels?.38f:0);
            vec3 pillar(x,y+.724f,z);
            strip(pillar,pillar+up*1.553f-Z*lean,.129f,j%3?.082f:.199f,Titanium,ink,X);
            if(j%3==0)strip(pillar+X*(.088f*s),pillar+up*1.559f-Z*lean+X*(.088f*s),.057f,.113f,Gel,porcelain,X);
        }
        // Swept bow glazing with trapezoidal corner lights.
        vec3 p1(x,y+.713f,b),p2(0,y+.713f,b+slope+.388f);
        vec3 q1=p1+up*1.622f,q2=p2+up*1.622f-Z*slope;
        float m=2.85f/w;
        vec3 outer(s*w*m,p2.y,p2.z-.228f),upper=outer+up*1.622f-Z*slope;
        for(int j=0;j<2;++j){
            vec3 A=j?outer:p1,B=j?p2:outer,C=j?q2:upper,D=j?upper:q1;
            face(A,B,C,D,Clear,blue,safe(cross(B-A,D-A)*(-s)));
            strip(A,B,.141f,.141f,Titanium,storm);
            strip(C,D,.126f,.13f,Titanium,storm);
            strip(A,D,.147f,.134f,Titanium,storm,X);
            face(A,B,B-up*.723f,A-up*.723f,Gel,porcelain,safe(cross(up,B-A)*s));
            strip(A-up*.364f,B-up*.364f,.711f,.095f,Gel,porcelain);
            strip(C+up*.187f,D+up*.187f,.255f,.124f,Gel,porcelain);
            int divisions=j?6:4;
            for(int k=0;k<divisions;++k){
                vec3 q=mix(A,B,(k+.5f)/divisions);
                barrier({q.x,y+1.29f,q.z-.294f},{abs(B.x-A.x)/divisions+.107f,2.58f,abs(B.z-A.z)/divisions+.681f});
            }
        }
        strip(p2,q2,.109f,.088f,Chrome,steel,X);
        strip(mix(p2,outer,.48f),mix(q2,upper,.48f),.049f,.078f,Titanium,ink,X);
        // Aft glazed sliding doors stand open around the central passage.
        float lo=.967f;
        vec3 center((lo+w)*.5f*s,y+1.18f,a);
        plate(center,X*(w-lo),up*2.267f,Clear,blue,-Z);
        barrier(center,{w-lo,2.39f,.109f});
        for(float u:{lo,w,(lo+w)*.5f})
            box({s*u,y+1.14f,a},{.086f,2.31f,.135f},Titanium,steel);
        line({s*(lo+.087f),y+.761f,a-.111f},{s*(lo+.087f),y+1.434f,a-.111f},.029f,Chrome,chrome,9,true);
        box(center-up*1.082f,{w-lo,.175f,.156f},Oak,walnut);
    }
    // Swept white buttresses behind the continuous smoked window band.
    for(float s:signs){
        vec3 foot(s*(w+.115f),y+.01f,a+.048f);
        vec3 crown=foot+up*2.577f+Z*2.289f;
        vec3 foot2=foot+Z*1.292f,crown2=crown+Z*.541f;
        face(foot,foot2,crown2,crown,Gel,porcelain,X*s);
        strip(foot,crown,.104f,.217f,Gel,porcelain,X);
        strip(foot2,crown2,.073f,.144f,Chrome,steel,X);
        vec3 nose(s*(w+.089f),y+.642f,b-.304f);
        strip(nose,nose+up*1.702f-Z*1.079f,.157f,.39f,Gel,porcelain,X);
    }
    box({0,y+2.457f,a},{2*w,.373f,.166f},Gel,porcelain,true);
    shelter(-w,w,a,b+.474f,y-.132f,roof+.06f);
}
void MotorYacht::access(){
    // An inner transom and two exterior stairs flanking the workshop.
    for(float s:signs){
        box({s*2.284f,aftDeck+1.302f,4.68f},{.158f,2.635f,3.823f},Gel,porcelain,true);
        box({s*1.629f,aftDeck+1.291f,2.814f},{1.409f,2.645f,.175f},Gel,porcelain,true);
        box({s*1.081f,aftDeck+1.22f,2.65f},{.057f,1.191f,.11f},Chrome,steel);
        box({s*1.653f,aftDeck+2.31f,2.703f},{.734f,.045f,.051f},Warm,amber);
        stair(s*3.111f,1.61f,6.61f,aftDeck,.738f,true);
    }
    box({0,mainDeck-.423f,2.817f},{2.04f,.494f,.228f},Titanium,storm,true);
    floor(-2.366f,2.366f,2.756f,6.611f,mainDeck,.207f,Teak,ash);
    rail({-2.341f,mainDeck,2.793f},{2.341f,mainDeck,2.793f});
    for(float s:signs)rail({s*2.341f,mainDeck,2.793f},{s*2.341f,mainDeck,6.576f});
    auto bridgeDeck=[&](float y,float w,float a,float b){
        floor(-w,w,a,start,y,.221f,Teak,ash);
        floor(-w,left,start,finish,y,.221f,Teak,ash);
        floor(right,w,start,finish,y,.221f,Teak,ash);
        floor(-w,w,finish,b,y,.221f,Teak,ash);
        // A white soffit under each plate, leaving the stair well clear.
        for(auto& d:ship.floors)if(d.a==y&&d.b==y){
            vec3 q=lift(d.center-mooring,y-.221f);
            plate(q-up*.005f,X*d.size.x,Z*d.size.y,Gel,porcelain,-up);
        }
        for(float s:signs){
            soft({s*w,y-.084f,.5f*(a+b)},{.219f,.311f,b-a+.119f},.096f,Gel,porcelain);
            line({s*(w+.111f),y-.048f,a},{s*(w+.111f),y-.048f,b},.017f,Chrome,chrome);
            rail({s*w,y,a},{s*w,y,b},true,.94f,true);
        }
        rail({-w,y,a},{w,y,a},true,.95f,true);
        rail({-w,y,b},{w,y,b},true,.95f,true);
        for(float z:{a,b})soft({0,y-.081f,z},{2*w+.143f,.318f,.28f},.124f,Gel,porcelain);
    };
    bridgeDeck(pilotDeck,4.298f,6.191f,33.612f);
    bridgeDeck(sunDeck,3.767f,8.421f,27.69f);
    for(float y:{aftDeck,mainDeck,pilotDeck})stair((left+right)*.5f,start,finish,y,(right-left)*.5f,false);
    // Guard the last open stair on the sun deck.
    for(float x:{left,right})rail({x,sunDeck,start},{x,sunDeck,finish},true,.95f,true);
    for(float s:signs){
        vec3 a(s*3.957f,mainDeck,7.013f),b(s*3.883f,pilotDeck-.227f,8.016f);
        strip(a,b,.187f,.25f,Gel,porcelain,X);
        barrier((a+b)*.5f,{.32f,2.71f,.861f});
        vec3 c(s*2.984f,pilotDeck,10.362f);
        strip(c,c+up*2.638f+Z*.978f,.169f,.338f,Gel,porcelain,X);
        barrier(c+up*1.32f+Z*.52f,{.21f,2.65f,1.054f});
    }
    salonShell(mainDeck,3.245f,10.147f,31.249f,false);
    salonShell(pilotDeck,2.977f,13.621f,26.55f,true);
    shelter(-4.188f,4.188f,6.244f,33.581f,mainDeck-.023f,pilotDeck-.216f);
    shelter(-3.704f,3.704f,8.583f,27.615f,pilotDeck-.023f,sunDeck-.217f);
}
void MotorYacht::flybridge(){
    // Curved radar arch, sunshade, navigation lamps and communications mast.
    const float y=sunDeck;
    for(float s:signs){
        for(float z:{14.71f,21.714f}){
            vec3 a(3.223f*s,y,z),b(2.313f*s,y+2.665f,z+.797f);
            strip(a,b,.232f,.431f,Gel,porcelain,X);
            strip(a+X*(s*.126f),b+X*(s*.126f),.028f,.214f,Titanium,steel,X);
            barrier((a+b)*.5f,{.745f,2.618f,.68f});
        }
    }
    float top=y+2.749f;
    soft({0,top,17.456f},{6.978f,.291f,12.039f},.131f,Gel,porcelain,false,2);
    soft({0,top+.128f,17.456f},{6.77f,.1f,11.747f},.042f,Chrome,steel);
    for(float s:signs){
        for(int j=0;j<3;j++){
            float f=14.242f+3.104f*j;
            box({s*1.754f,top+.19f,f},{2.882f,.022f,2.526f},Carbon,blue);
            for(int i=0;i<10;i++)box({s*1.754f,top+.207f,f-1.139f+i*.253f},{2.834f,.007f,.009f},Satin,steel);
        }
        vec3 p(1.896f*s,top+.241f,18.766f);
        line(p,p+up*.37f,.211f,Gel,porcelain,14);
        sphere(p+up*.591f,{.48f,.518f,.48f},Gel,porcelain,20,12);
        ring(p+up*.548f,up,.481f,.017f,Chrome,steel,20);
        line({s*2.634f,top,15.41f},{s*3.251f,top+2.187f,15.013f},.027f);
        line({s*2.993f,top+.184f,22.32f},{s*2.993f,top+.304f,22.32f},.073f,Marker,
            s<0?vec3(.023f,1.22f,.464f):vec3(1.47f,.026f,.024f),10,true);
        box({s*2.665f,top-.157f,17.272f},{.048f,.033f,9.57f},Warm,amber);
    }
    vec3 base(0,top+.21f,16.118f);
    out->rod(origin+base,origin+base+up*3.463f,.182f,.066f,Gel,porcelain,14,true);
    for(int j=0;j<3;j++){
        float w=1.72f-.412f*j;
        vec3 c=base+up*(1.057f+j*.951f);
        strip(c-X*w,c+X*w,.101f,.141f,Gel,porcelain);
        for(float s:signs)line(c-up*.464f,c+X*(s*w*.68f),.024f);
    }
    sphere(base+up*3.532f,{.102f,.163f,.102f},Cool,lamp);
    line(base+up*3.645f,base+up*4.791f,.017f);
    shelter(-3.41f,3.41f,11.501f,23.45f,y-.057f,top-.127f);
}
void makeYacht(Vessel& yacht){
    MotorYacht m(yacht);
    m.moor();m.hull();m.access();m.flybridge();
    m.interior(true);
    m.engineRoom();m.staterooms();m.lounge();m.navigation();
    m.terrace();
}
} // namespace isle::yard
