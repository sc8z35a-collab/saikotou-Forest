#pragma once
#include "render.hpp"
#include <fstream>
#include <iterator>
#include <cstdarg>
#include <chrono>
#include <EGL/egl.h>
#include <EGL/eglext.h>
extern "C" uint8_t* WebPDecodeRGBA(const uint8_t*,size_t,int*,int*);
extern "C" void WebPFree(void*);
namespace isle {
void logMessage(const char* pat,...){
    va_list args;va_start(args,pat);vfprintf(stderr,pat,args);va_end(args);fprintf(stderr,"\n");fflush(stderr);
}
inline double now(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
inline Bytes readAsset(const string& path){
    std::ifstream in("assets/"+path,std::ios::binary);
    require(bool(in),"Cannot access "+path);
    return Bytes(std::istreambuf_iterator<char>(in),{});
}
inline Storage localDisk(const string& root=".build"){
    Storage s;
    s.saveDir=root;
    s.read=readAsset;
    s.image=[](const string& path){
        auto data=readAsset(path);
        Image img;
        auto pixels=WebPDecodeRGBA(data.data(),data.size(),&img.w,&img.h);
        require(pixels,"WebP decode "+path);
        // Android premultiplies bitmap data. Use the same layout in visual tests.
        img.rgba.assign(pixels,pixels+img.w*img.h*4);WebPFree(pixels);
        for(size_t j=0;j<img.rgba.size();j+=4)if(img.rgba[j+3]!=255)
            for(int k=0;k<3;k++)img.rgba[j+k]=uint8_t((img.rgba[j+k]*img.rgba[j+3]+127)/255);
        return img;
    };
    return s;
}
struct Session{
    EGLDisplay display;
    EGLSurface window;
    EGLContext context;
    int w,h;
    Session(int width,int height):w(width),h(height){
        display=eglGetDisplay(EGL_DEFAULT_DISPLAY);
        require(eglInitialize(display,nullptr,nullptr),"Run with EGL_PLATFORM=surfaceless");
        require(eglBindAPI(EGL_OPENGL_ES_API),"ES API");
        EGLConfig config;
        EGLint count;
        EGLint attribs[]={EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,EGL_BLUE_SIZE,8,
            EGL_ALPHA_SIZE,8,EGL_DEPTH_SIZE,24,EGL_RENDERABLE_TYPE,EGL_OPENGL_ES3_BIT,EGL_NONE};
        require(eglChooseConfig(display,attribs,&config,1,&count)&&count,"No EGL ES3 config");
        EGLint size[]={EGL_WIDTH,w,EGL_HEIGHT,h,EGL_NONE};
        window=eglCreatePbufferSurface(display,config,size);
        EGLint version[]={EGL_CONTEXT_CLIENT_VERSION,3,EGL_NONE};
        context=eglCreateContext(display,config,EGL_NO_CONTEXT,version);
        require(eglMakeCurrent(display,window,window,context),"Context setup");
    }
    void save(const string& path){
        Bytes raw(w*h*4);glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,raw.data());
        glCheck("capture");
        std::ofstream f(path,std::ios::binary);require(bool(f),"Output "+path);
        f<<"P6\n"<<w<<" "<<h<<"\n255\n";
        for(int y=h-1;y>=0;y--)for(int x=0;x<w;x++)f.write((char*)&raw[(y*w+x)*4],3);
    }
    ~Session(){
        eglMakeCurrent(display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
        eglDestroyContext(display,context);eglDestroySurface(display,window);eglTerminate(display);
    }
};
} // namespace isle
