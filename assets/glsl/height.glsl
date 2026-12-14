// One linear metre per sample, packed into 2048-wide rows to stay within
// the guaranteed GL ES 3.0 texture dimensions even on a 2.8 km island.
uniform highp usampler2D uHeight;
float heightSample(ivec2 q){
    q=clamp(q,ivec2(0),ivec2(1152,2944));
    int k=q.y*1153+q.x;
    return float(texelFetch(uHeight,ivec2(k&2047,k>>11),0).r)*.005-64.;
}
float floorAt(vec2 world){
    vec2 v=world+vec2(576.,1472.);
    ivec2 q=ivec2(floor(v));vec2 k=fract(v);
    return mix(mix(heightSample(q),heightSample(q+ivec2(1,0)),k.x),
               mix(heightSample(q+ivec2(0,1)),heightSample(q+ivec2(1,1)),k.x),k.y);
}
