#include "audio.hpp"
#include <android/asset_manager_jni.h>
#include <android/bitmap.h>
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
    jclass activity=nullptr;
    jmethodID decoder=nullptr,recycle=nullptr;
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
    float avg=1.f/40.f,cap=1.f;
    bool software=false;
    int frames=0;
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
    void init(JNIEnv* env,jclass cls,jobject a,jstring path){
        assets=env->NewGlobalRef(a);activity=(jclass)env->NewGlobalRef(cls);
        manager=AAssetManager_fromJava(env,a);
        decoder=env->GetStaticMethodID(activity,"decode","(Landroid/content/res/AssetManager;Ljava/lang/String;)Landroid/graphics/Bitmap;");
        jclass bitmap=env->FindClass("android/graphics/Bitmap");
        recycle=env->GetMethodID(bitmap,"recycle","()V");
        env->DeleteLocalRef(bitmap);
        auto dir=env->GetStringUTFChars(path,nullptr);fs.saveDir=dir;env->ReleaseStringUTFChars(path,dir);
        fs.read=[this](const string& name){
            AAsset* f=AAssetManager_open(manager,name.c_str(),AASSET_MODE_STREAMING);
            require(f!=nullptr,"Missing asset "+name);
            Bytes bytes(AAsset_getLength(f));
            size_t n=0;
            while(n<bytes.size()){
                int len=AAsset_read(f,bytes.data()+n,bytes.size()-n);
                if(len<=0)break;
                n+=len;
            }
            AAsset_close(f);require(n==bytes.size(),"Incomplete asset "+name);return bytes;
        };
    }
    Image decode(JNIEnv* env,const string& file){
        jstring name=env->NewStringUTF(file.c_str());
        jobject bitmap=env->CallStaticObjectMethod(activity,decoder,assets,name);
        env->DeleteLocalRef(name);
        if(env->ExceptionCheck()){env->ExceptionClear();throw std::runtime_error("Decode exception "+file);}
        require(bitmap,"Decode "+file);
        AndroidBitmapInfo info{};
        void* pixels=nullptr;
        require(AndroidBitmap_getInfo(env,bitmap,&info)==ANDROID_BITMAP_RESULT_SUCCESS&&info.format==ANDROID_BITMAP_FORMAT_RGBA_8888,"Bitmap format "+file);
        Image img;img.w=info.width;img.h=info.height;img.rgba.resize(img.w*img.h*4);
        require(AndroidBitmap_lockPixels(env,bitmap,&pixels)==ANDROID_BITMAP_RESULT_SUCCESS,"Bitmap lock "+file);
        for(int j=0;j<img.h;j++)
            std::memcpy(img.rgba.data()+j*img.w*4,static_cast<uint8_t*>(pixels)+j*info.stride,img.w*4);
        AndroidBitmap_unlockPixels(env,bitmap);
        env->CallVoidMethod(bitmap,recycle);env->DeleteLocalRef(bitmap);
        return img;
    }
    void setup(JNIEnv* env){
        if(!ready){
            map.build(fs);sim.init(map,fs);
            sim.sound=[this](Sound s){if(output)mixer.play(s);};
            ready=true;
        }
        // Called for a new EGL context, including after an Android context loss.
        graphics=std::make_unique<Renderer>();
        Storage loading=fs;
        loading.image=[this,env](const string& name){return decode(env,name);};
        const string driver=(const char*)glGetString(GL_RENDERER);
        software=driver.find("SwiftShader")!=string::npos||driver.find("Emulator")!=string::npos||driver.find("llvmpipe")!=string::npos;
        graphics->create(loading,map,software?0:2);
        lastTime=0;
    }
    void viewport(int width,int height){
        if(!graphics||width<=0||height<=0)return;
        w=width;h=height;
        sim.aspect=float(w)/h;
        GLint limit;glGetIntegerv(GL_MAX_TEXTURE_SIZE,&limit);
        cap=min(1.f,min(float(limit)/max(w,h),sqrt(2400000.f/float(w*h))));
        if(software)cap=min(cap,.76f);
        avg=1.f/40.f;frames=0;
        graphics->resize(w,h,cap);
        glCheck("viewport");
        logMessage("Ready %dx%d, render %.2f, intro %.2f",w,h,cap,sim.intro);
    }
    void frame(int64_t now,bool audible){
        if(!graphics||!w||!h)return;
        if(audible)sound();
        else if(soundTried)stopSound();
        float dt=lastTime?(now-lastTime)*1e-9f:1.f/60;
        lastTime=now;
        if(dt>.0f&&!software){
            // Include sustained slow frames, but never treat an app resume as
            // a hardware measurement. Leave the overlay at native resolution.
            avg=mix(avg,min(dt,.115f),.061f);
            if(++frames%45==0){
                float scale=graphics->scale;
                if(avg>.037f)scale=max(min(cap,.52f),scale-(avg>.057f?.124f:.064f));
                else if(avg<.024f)scale=min(cap,scale+.037f);
                if(graphics->quality==2&&avg>.048f&&scale<.61f)graphics->quality=1;
                else if(graphics->quality==1&&avg<.026f&&scale>=min(.82f,cap))graphics->quality=2;
                if(abs(scale-graphics->scale)>.02f)graphics->resize(w,h,scale);
            }
        }
        sim.advance(min(dt,sim.intro<Simulation::duration?(software?.50f:.22f):.092f));
        sim.makeFrame();mixer.update(sim);graphics->render(sim.frame);
    }
};
} // namespace isle
using namespace isle;
#define NATIVE(NAME) Java_jp_saikotou_forest_IslandActivity_##NAME
#define TRY_CALL(CALL) Phone* p=reinterpret_cast<Phone*>(ptr); if(!p||p->failed)return; try { CALL; } catch(const std::exception& e){p->failed=true;logMessage("Error: %s",e.what());}
extern "C" JNIEXPORT jlong JNICALL NATIVE(open)(JNIEnv* env,jclass cls,jobject assets,jstring path){
    auto phone=std::make_unique<Phone>();phone->init(env,cls,assets,path);return reinterpret_cast<jlong>(phone.release());
}
extern "C" JNIEXPORT void JNICALL NATIVE(surface)(JNIEnv* env,jclass,jlong ptr){
    TRY_CALL(p->setup(env))
}
extern "C" JNIEXPORT void JNICALL NATIVE(resize)(JNIEnv*,jclass,jlong ptr,jint w,jint h){
    TRY_CALL(p->viewport(w,h))
}
extern "C" JNIEXPORT jint JNICALL NATIVE(render)(JNIEnv*,jclass,jlong ptr,jlong time,jboolean audible){
    auto* p=reinterpret_cast<Phone*>(ptr);
    if(!p||p->failed)return -1;
    try{p->frame(time,audible==JNI_TRUE);return p->sim.inventory?1:0;}
    catch(const std::exception& e){p->failed=true;logMessage("Frame failed: %s",e.what());return -1;}
}
extern "C" JNIEXPORT void JNICALL NATIVE(touch)(JNIEnv*,jclass,jlong ptr,jint action,jint id,jfloat x,jfloat y){
    TRY_CALL(if(!p->ready)return; if(action==4){if(p->sim.inventory)p->sim.togglePack();}else p->sim.touch(action,id,x,y))
}
extern "C" JNIEXPORT void JNICALL NATIVE(pause)(JNIEnv*,jclass,jlong ptr){
    auto* p=reinterpret_cast<Phone*>(ptr);if(!p)return;
    p->stopSound();
    if(p->ready){p->sim.store();p->sim.clearTouches();}
    p->lastTime=0;
}
extern "C" JNIEXPORT void JNICALL NATIVE(close)(JNIEnv* env,jclass,jlong ptr){
    std::unique_ptr<Phone> p(reinterpret_cast<Phone*>(ptr));if(!p)return;
    p->stopSound();env->DeleteGlobalRef(p->activity);env->DeleteGlobalRef(p->assets);
}
