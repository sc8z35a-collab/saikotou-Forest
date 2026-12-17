// Stress the same offscreen targets and final native-resolution pass used
// by the phone. The game state outlives each newly created EGL context.
#include "host.hpp"
#include "simulation.hpp"

using namespace isle;

namespace {
struct Screen {
    int width, height;
    float scale;
};

void checkImage(int w,int h) {
    GLint viewport[4]={};
    glGetIntegerv(GL_VIEWPORT,viewport);
    require(viewport[0]==0 && viewport[1]==0 && viewport[2]==w && viewport[3]==h,
            "final pass did not restore the whole phone viewport");
    Bytes pixels(size_t(w)*h*4);
    glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
    glCheck("read display");
    // Check every quadrant so a valid corner of a stale, smaller target
    // cannot hide an otherwise black or unrendered frame.
    for (int row=0;row<2;row++) for (int col=0;col<2;col++) {
        int dark=765,bright=0,valid=0,total=0;
        for (int y=h*row/2;y<h*(row+1)/2;y+=9)
            for (int x=w*col/2;x<w*(col+1)/2;x+=9) {
                size_t i=4*(size_t(y)*w+x);
                int value=pixels[i]+pixels[i+1]+pixels[i+2];
                dark=min(dark,value);bright=max(bright,value);
                if (value>9) ++valid;
                ++total;
            }
        require(bright-dark>45 && valid>.9f*total,"blank display quadrant");
    }
}
}

int main() try {
    Storage fs=localDisk("");
    Island map;map.build(fs);
    Simulation g;g.init(map,fs,false);
    for (int i=0;i<24;i++) g.advance(1);
    const vec3 start=g.player();
    for (int quality:{0,1,2}) {
        Session context(2520,1080);
        Renderer renderer;renderer.create(fs,map,quality);
        for (const auto screen:std::array<Screen,6>{{
                {960,480,.76f},{1280,960,1.f},{2400,1080,.52f},
                {2520,1080,.74f},{1919,899,.89f},{1920,1080,1.f}}}) {
            int w=screen.width,h=screen.height;
            // Recover quality as the Android frame timer would after a slow interval.
            if (quality==2) renderer.quality=screen.scale<.61f?1:2;
            renderer.resize(w,h,screen.scale);
            require(renderer.scene.w==int(w*screen.scale+.5f) &&
                    renderer.scene.h==int(h*screen.scale+.5f),"stale scene size");
            g.aspect=float(w)/h;
            if (g.inventory!=(screen.scale<.7f)) g.togglePack();
            g.advance(.65f);g.makeFrame();
            require(length(g.player()-start)<.01f && g.ready(),"state lost on resume");
            require(g.frame.pack.open>.9f || g.frame.pack.open<.01f,"pack did not settle");
            renderer.render(g.frame);
            checkImage(w,h);
            logMessage("EGL %d display %dx%d internal %dx%d draws %d triangles %d",quality,w,h,
                       renderer.scene.w,renderer.scene.h,renderer.stats.draws,renderer.stats.triangles);
        }
        renderer.destroy();
        glCheck("release display");
    }
    return 0;
} catch (const std::exception& e) {
    logMessage("Display test failed: %s",e.what());
    return 1;
}
