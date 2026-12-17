#include "audio.hpp"
#include <android/asset_manager_jni.h>
#include <android/bitmap.h>
#include <android/imagedecoder.h>
#include "../android/FrameBudget.hpp"
#include <android/log.h>
#include <aaudio/AAudio.h>
#include <jni.h>
#include <cstdarg>

namespace isle {
void logMessage(const char* pattern,...){
    va_list args;va_start(args,pattern);
    __android_log_vprint(ANDROID_LOG_INFO,"Saikotou",pattern,args);
    va_end(args);
}

struct Phone {
    jobject assets=nullptr;
    AAssetManager* manager=nullptr;
    Storage fs;
    Island map;
    Simulation sim;
    std::unique_ptr<Renderer> graphics;
    bool ready=false,failed=false;
    Mixer mixer;
    AAudioStream* output=nullptr;
    std::atomic<bool> reconnect{false};
    bool soundTried=false;
    int w=0,h=0;
    int64_t lastTime=0;
    FrameBudget budget;
    bool fast=false,software=false,recovery=false;
    char error[512]={};
    void fail(const char* message){
        failed=true;
        snprintf(error,sizeof(error),"%s",message);
        for(char& c:error)if(static_cast<unsigned char>(c)>126)c='?';
        logMessage("Engine error: %s",error);
    }
    void stopSound(){
        if(output){AAudioStream_requestStop(output);AAudioStream_close(output);output=nullptr;}
        soundTried=false;reconnect.store(false);
    }
    void sound(){
        if(reconnect.exchange(false))stopSound();
        if(soundTried)return;
        soundTried=true;
        AAudioStreamBuilder* builder=nullptr;
        if(AAudio_createStreamBuilder(&builder)!=AAUDIO_OK)return;
        AAudioStreamBuilder_setDirection(builder,AAUDIO_DIRECTION_OUTPUT);
        AAudioStreamBuilder_setUsage(builder,AAUDIO_USAGE_GAME);
        AAudioStreamBuilder_setFormat(builder,AAUDIO_FORMAT_PCM_FLOAT);
        AAudioStreamBuilder_setChannelCount(builder,2);
        // Environmental sound tolerates a longer buffer. Keep the number of
        // callback wakes low when Android is mixing more than one source.
        AAudioStreamBuilder_setPerformanceMode(builder,AAUDIO_PERFORMANCE_MODE_POWER_SAVING);
        AAudioStreamBuilder_setFramesPerDataCallback(builder,1024);
        AAudioStreamBuilder_setDataCallback(builder,[](AAudioStream*,void* ptr,void* data,int32_t n)->aaudio_data_callback_result_t{
            static_cast<Phone*>(ptr)->mixer.mix(static_cast<float*>(data),n);
            return AAUDIO_CALLBACK_RESULT_CONTINUE;
        },this);
        AAudioStreamBuilder_setErrorCallback(builder,[](AAudioStream*,void* ptr,aaudio_result_t){
            static_cast<Phone*>(ptr)->reconnect.store(true);
        },this);
        auto result=AAudioStreamBuilder_openStream(builder,&output);
        AAudioStreamBuilder_delete(builder);
        if(result!=AAUDIO_OK){output=nullptr;logMessage("Audio unavailable (%d)",result);return;}
        mixer.format(float(AAudioStream_getSampleRate(output)));
        if(AAudioStream_requestStart(output)!=AAUDIO_OK){
            AAudioStream_close(output);output=nullptr;
            logMessage("Sound could not start");
        }
    }
    void init(JNIEnv* env,jobject a,jstring path){
        assets=env->NewGlobalRef(a);
        require(assets!=nullptr,"Asset reference");
        manager=AAssetManager_fromJava(env,a);
        require(manager!=nullptr,"Asset manager");
        auto dir=env->GetStringUTFChars(path,nullptr);
        require(dir!=nullptr,"Save path");
        try { fs.saveDir=dir; }
        catch(...){env->ReleaseStringUTFChars(path,dir);throw;}
        env->ReleaseStringUTFChars(path,dir);
        fs.read=[this](const string& name){
            auto f=asset(name);
            Bytes bytes(AAsset_getLength64(f.get()));
            size_t n=0;
            while(n<bytes.size()){
                int len=AAsset_read(f.get(),bytes.data()+n,bytes.size()-n);
                if(len<=0)break;
                n+=len;
            }
            require(n==bytes.size(),"Incomplete asset "+name);return bytes;
        };
        fs.image=[this](const string& name){return decode(name);};
    }
    using Asset=std::unique_ptr<AAsset,decltype(&AAsset_close)>;
    Asset asset(const string& file){
        Asset f(AAssetManager_open(manager,file.c_str(),AASSET_MODE_RANDOM),AAsset_close);
        require(f!=nullptr,"Missing asset "+file);
        return f;
    }
    // Decode into the final premultiplied texture buffer. No Bitmap, locked
    // Java pixel storage or second large copy survives an upload.
    Image decode(const string& file){
        auto f=asset(file);
        AImageDecoder* raw=nullptr;
        int status=AImageDecoder_createFromAAsset(f.get(),&raw);
        std::unique_ptr<AImageDecoder,decltype(&AImageDecoder_delete)> image(raw,AImageDecoder_delete);
        require(status==ANDROID_IMAGE_DECODER_SUCCESS&&raw,"Image header "+file);
        const auto* info=AImageDecoder_getHeaderInfo(raw);
        Image img;
        img.w=AImageDecoderHeaderInfo_getWidth(info);
        img.h=AImageDecoderHeaderInfo_getHeight(info);
        require(img.w>0&&img.h>0&&img.w<=8192&&img.h<=8192,"Image size "+file);
        require(AImageDecoder_setAndroidBitmapFormat(raw,ANDROID_BITMAP_FORMAT_RGBA_8888)==0,"Image format "+file);
        img.rgba.resize(size_t(img.w)*img.h*4);
        status=AImageDecoder_decodeImage(raw,img.rgba.data(),img.w*4,img.rgba.size());
        require(status==ANDROID_IMAGE_DECODER_SUCCESS,"Decode "+file+" ("+std::to_string(status)+")");
        return img;
    }
    void setup(bool safe,bool poco){
        recovery=safe;
        const auto* renderer=glGetString(GL_RENDERER);
        require(renderer!=nullptr,"No EGL context");
        const string driver(reinterpret_cast<const char*>(renderer));
        software=driver.find("SwiftShader")!=string::npos||driver.find("Emulator")!=string::npos||driver.find("llvmpipe")!=string::npos;
        fast=!software&&(poco||(driver.find("Adreno")!=string::npos&&driver.find("825")!=string::npos));
        logMessage("GPU %s, F7 profile %d, recovery %d",driver.c_str(),fast,recovery);
        if(!ready){
            map.build(fs);sim.init(map,fs);
            sim.sound=[this](Sound s){if(output)mixer.play(s);};
            ready=true;
        }
        // Called for a new EGL context, including after an Android context loss.
        graphics=std::make_unique<Renderer>();
        graphics->create(fs,map,(software||recovery)?0:2);
        lastTime=0;
    }
    void viewport(int width,int height){
        if(!graphics||width<=0||height<=0)return;
        w=width;h=height;
        sim.aspect=float(w)/h;
        GLint limit=0;glGetIntegerv(GL_MAX_TEXTURE_SIZE,&limit);
        require(limit>0,"Texture size query");
        budget.reset(w,h,limit,fast,recovery,software);
        graphics->resize(w,h,budget.scale);
        glCheck("viewport");
        logMessage("Ready %dx%d, render %.2f, intro %.2f",w,h,budget.scale,sim.intro);
    }
    void frame(int64_t now,bool audible,int heat){
        if(!graphics||!w||!h)return;
        if(audible&&graphics->serial>=3&&!recovery)sound();
        else if(soundTried)stopSound();
        float dt=lastTime?(now-lastTime)*1e-9f:1.f/60;
        lastTime=now;
        if(graphics->serial>6&&budget.update(dt,heat))
            graphics->resize(w,h,budget.scale);
        graphics->quality=budget.quality;
        sim.advance(min(dt,sim.intro<Simulation::duration?(software?.50f:.22f):.092f));
        sim.makeFrame();mixer.update(sim);graphics->render(sim.frame);
    }
};
} // namespace isle
using namespace isle;
#define NATIVE(NAME) Java_jp_saikotou_forest_IslandActivity_##NAME
template<class Action> static void guarded(Phone* p,Action run) noexcept {
    if(!p||p->failed)return;
    try {run();}
    catch(const std::exception& e){p->fail(e.what());}
    catch(...){p->fail("Unknown native error");}
}
extern "C" JNIEXPORT jlong JNICALL NATIVE(open)(JNIEnv* env,jclass,jobject assets,jstring path){
    std::unique_ptr<Phone> phone;
    try {
        phone=std::make_unique<Phone>();
        phone->init(env,assets,path);
        return reinterpret_cast<jlong>(phone.release());
    }catch(...){
        if(phone&&phone->assets)env->DeleteGlobalRef(phone->assets);
        logMessage("Native initialization failed");
        return 0;
    }
}
extern "C" JNIEXPORT void JNICALL NATIVE(surface)(JNIEnv*,jclass,jlong ptr,jboolean safe,jboolean poco){
    auto* p=reinterpret_cast<Phone*>(ptr);
    guarded(p,[&]{p->setup(safe==JNI_TRUE,poco==JNI_TRUE);});
}
extern "C" JNIEXPORT void JNICALL NATIVE(resize)(JNIEnv*,jclass,jlong ptr,jint w,jint h){
    auto* p=reinterpret_cast<Phone*>(ptr);
    guarded(p,[&]{p->viewport(w,h);});
}
extern "C" JNIEXPORT jint JNICALL NATIVE(render)(JNIEnv*,jclass,jlong ptr,jlong time,jboolean audible,jint heat){
    auto* p=reinterpret_cast<Phone*>(ptr);
    guarded(p,[&]{p->frame(time,audible==JNI_TRUE,heat);});
    return !p||p->failed?-1:(p->sim.inventory?1:0);
}
extern "C" JNIEXPORT jstring JNICALL NATIVE(failure)(JNIEnv* env,jclass,jlong ptr){
    auto* p=reinterpret_cast<Phone*>(ptr);
    return env->NewStringUTF(p?p->error:"No engine");
}
extern "C" JNIEXPORT void JNICALL NATIVE(touch)(JNIEnv*,jclass,jlong ptr,jint action,jint id,jfloat x,jfloat y){
    auto* p=reinterpret_cast<Phone*>(ptr);
    guarded(p,[&]{
        if(!p->ready)return;
        if(action==4){if(p->sim.inventory)p->sim.togglePack();}
        else p->sim.touch(action,id,x,y);
    });
}
extern "C" JNIEXPORT void JNICALL NATIVE(pause)(JNIEnv*,jclass,jlong ptr){
    auto* p=reinterpret_cast<Phone*>(ptr);if(!p)return;
    p->stopSound();
    guarded(p,[&]{
        if(p->ready){p->sim.store();p->sim.clearTouches();}
        p->lastTime=0;p->budget.clear();
    });
}
extern "C" JNIEXPORT void JNICALL NATIVE(close)(JNIEnv* env,jclass,jlong ptr){
    std::unique_ptr<Phone> p(reinterpret_cast<Phone*>(ptr));if(!p)return;
    p->stopSound();env->DeleteGlobalRef(p->assets);
}
