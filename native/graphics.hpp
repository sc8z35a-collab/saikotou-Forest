#pragma once
#include "geometry.hpp"
#include <unordered_map>

namespace isle {
struct Counters {
    int draws=0,instances=0,triangles=0;
};
inline void glCheck(const char *label){
    GLenum err=glGetError();if(err)throw std::runtime_error(string(label)+" GL error "+std::to_string(err));
}
class Program {
    GLuint name=0;
    std::unordered_map<string,GLint> locations;
    static GLuint compile(GLenum type,const string& code,const string& path){
        GLuint s=glCreateShader(type);
        const char* src=code.c_str();
        glShaderSource(s,1,&src,nullptr);glCompileShader(s);
        GLint ok=0;glGetShaderiv(s,GL_COMPILE_STATUS,&ok);
        if(!ok){
            char err[4096]={};glGetShaderInfoLog(s,sizeof(err),nullptr,err);
            glDeleteShader(s);throw std::runtime_error("Shader "+path+"\n"+err);
        }
        return s;
    }
    GLint var(const string& n){
        auto it=locations.find(n);if(it!=locations.end())return it->second;
        GLint v=glGetUniformLocation(name,n.c_str());locations.emplace(n,v);return v;
    }
public:
    void create(const Storage& fs,const string& vert,const string& frag,const string& defs=""){
        const string head="#version 300 es\nprecision highp float;\nprecision highp int;\nprecision highp sampler2D;\nprecision highp sampler2DArray;\nprecision highp usampler2D;\nprecision highp sampler2DShadow;\n"+defs+"\n";
        auto load=[&](string path){
            string src=fs.text("glsl/"+path);
            auto pos=src.find("// COMMON");
            if(pos!=string::npos)src.replace(pos,9,fs.text("glsl/shared.glsl"));
            pos=src.find("// RELIEF");
            if(pos!=string::npos)src.replace(pos,9,fs.text("glsl/height.glsl"));
            const string panel="// INSTRUMENTS";
            pos=src.find(panel);
            if(pos!=string::npos)src.replace(pos,panel.size(),fs.text("glsl/instruments.glsl"));
            return head+src;
        };
        GLuint v=compile(GL_VERTEX_SHADER,load(vert),vert);
        GLuint f=compile(GL_FRAGMENT_SHADER,load(frag),frag);
        name=glCreateProgram();glAttachShader(name,v);glAttachShader(name,f);
        glLinkProgram(name);glDeleteShader(v);glDeleteShader(f);
        GLint ok;glGetProgramiv(name,GL_LINK_STATUS,&ok);
        if(!ok){
            char err[4096]={};glGetProgramInfoLog(name,sizeof(err),nullptr,err);
            throw std::runtime_error("Link "+vert+" "+frag+"\n"+err);
        }
        locations.clear();
    }
    void use()const{glUseProgram(name);}
    void scalars(const string& n,int count,const float* values){glUniform1fv(var(n),count,values);}
    void matrices(const string& n,int count,const mat4* m){glUniformMatrix4fv(var(n),count,GL_FALSE,value_ptr(m[0]));}
    void setIntegers(const string& n,int groups,const GLint* data){glUniform4iv(var(n),groups,data);}
    void set(const string& n,int p){glUniform1i(var(n),p);}
    void set(const string& n,float p){glUniform1f(var(n),p);}
    void set(const string& n,vec2 p){glUniform2fv(var(n),1,value_ptr(p));}
    void set(const string& n,vec3 p){glUniform3fv(var(n),1,value_ptr(p));}
    void set(const string& n,vec4 p){glUniform4fv(var(n),1,value_ptr(p));}
    void set(const string& n,const mat4& p){glUniformMatrix4fv(var(n),1,GL_FALSE,value_ptr(p));}
    void destroy(){if(name)glDeleteProgram(name);name=0;}
};
class GpuBatch{
    GLuint vao=0,vbo=0,ibo=0,inst=0,lightmap=0;
    GLsizei count=0;
    mutable Instance previous;
    mutable bool single=false;
    void allocate(){
        glGenVertexArrays(1,&vao);glBindVertexArray(vao);
        glGenBuffers(1,&vbo);glBindBuffer(GL_ARRAY_BUFFER,vbo);
        auto attr=[](int n,int size,int type,int stride,size_t offset,int div=0){
            glEnableVertexAttribArray(n);
            glVertexAttribPointer(n,size,type,type==GL_UNSIGNED_BYTE, stride,reinterpret_cast<void*>(offset));
            if(div)glVertexAttribDivisor(n,1);
        };
        attr(0,3,GL_FLOAT,sizeof(Vertex),offsetof(Vertex,p));
        attr(1,3,GL_FLOAT,sizeof(Vertex),offsetof(Vertex,n));
        attr(2,3,GL_FLOAT,sizeof(Vertex),offsetof(Vertex,uv));
        attr(3,4,GL_UNSIGNED_BYTE,sizeof(Vertex),offsetof(Vertex,tint));
        glGenBuffers(1,&ibo);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ibo);
        glGenBuffers(1,&inst);glBindBuffer(GL_ARRAY_BUFFER,inst);
        attr(4,4,GL_FLOAT,sizeof(Instance),offsetof(Instance,origin),1);
        attr(5,4,GL_FLOAT,sizeof(Instance),offsetof(Instance,size),1);
    }
public:
    bool resident()const{return vao!=0;}
    void load(const Batch& g,bool stream=false){
        count=GLsizei(g.indices.size());if(!count)return;
        if(!vao)allocate();
        glBindVertexArray(vao);glBindBuffer(GL_ARRAY_BUFFER,vbo);
        GLenum hint=stream?GL_STREAM_DRAW:GL_STATIC_DRAW;
        glBufferData(GL_ARRAY_BUFFER,sizeof(Vertex)*g.vertices.size(),g.vertices.data(),hint);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(uint32_t)*g.indices.size(),g.indices.data(),hint);
    }
    void lighting(const vector<u16vec2>& coords){
        if(!vao||coords.empty())return;
        glBindVertexArray(vao);
        if(!lightmap)glGenBuffers(1,&lightmap);
        glBindBuffer(GL_ARRAY_BUFFER,lightmap);
        glBufferData(GL_ARRAY_BUFFER,sizeof(u16vec2)*coords.size(),coords.data(),GL_STATIC_DRAW);
        glEnableVertexAttribArray(6);
        glVertexAttribPointer(6,2,GL_UNSIGNED_SHORT,GL_TRUE,sizeof(u16vec2),nullptr);
    }
    void draw(Counters& stat,const Instance* m,int n)const{
        if(!count||!n)return;
        glBindVertexArray(vao);
        // A fixed house, a parked vessel or an articulated mesh normally uses
        // the same transform for both passes and across subsequent frames.
        if(!single||n!=1||previous.origin!=m->origin||previous.size!=m->size){
            glBindBuffer(GL_ARRAY_BUFFER,inst);
            glBufferData(GL_ARRAY_BUFFER,sizeof(Instance)*n,m,GL_STREAM_DRAW);
            single=n==1;
            if(single)previous=*m;
        }
        glDrawElementsInstanced(GL_TRIANGLES,count,GL_UNSIGNED_INT,nullptr,n);
        stat.draws++;stat.instances+=n;stat.triangles+=n*(count/3);
    }
    void draw(Counters& stat,const vector<Instance>& m)const{draw(stat,m.data(),int(m.size()));}
    void draw(Counters& stat,Instance m=Instance())const{draw(stat,&m,1);}
    void destroy(){
        if(vao){glDeleteVertexArrays(1,&vao);GLuint v[]={vbo,ibo,inst,lightmap};glDeleteBuffers(4,v);}
        vao=vbo=ibo=inst=lightmap=0;count=0;single=false;
    }
};
struct GpuModel{
    GpuBatch solid,leaf;
    void load(const Model& m,bool stream=false){solid.load(m.solid,stream);leaf.load(m.leaf,stream);}
    void destroy(){solid.destroy();leaf.destroy();}
};
struct Texture {
    GLuint id=0;
    GLenum target=GL_TEXTURE_2D;
    void bind(int stage)const{glActiveTexture(GL_TEXTURE0+stage);glBindTexture(target,id);}
    void setup(GLenum t=GL_TEXTURE_2D,bool smooth=true,bool repeat=false,bool mip=false){
        target=t;
        glGenTextures(1,&id);
        glBindTexture(t,id);
        glTexParameteri(t,GL_TEXTURE_MIN_FILTER,mip?GL_LINEAR_MIPMAP_LINEAR:smooth?GL_LINEAR:GL_NEAREST);
        glTexParameteri(t,GL_TEXTURE_MAG_FILTER,smooth?GL_LINEAR:GL_NEAREST);
        glTexParameteri(t,GL_TEXTURE_WRAP_S,repeat?GL_REPEAT:GL_CLAMP_TO_EDGE);
        glTexParameteri(t,GL_TEXTURE_WRAP_T,repeat?GL_REPEAT:GL_CLAMP_TO_EDGE);
    }
    void load(int w,int h,GLenum fmt,GLenum channels,GLenum type,const void *data,bool linear=true,bool tile=false,bool mip=false){
        setup(GL_TEXTURE_2D,linear,tile,mip);
        glTexImage2D(target,0,fmt,w,h,0,channels,type,data);
        if(mip)glGenerateMipmap(target);
    }
    void loadArray(const Storage& fs,const char* pattern,int w,int h,int count,bool tile=true,bool mip=true){
        setup(GL_TEXTURE_2D_ARRAY,true,tile,mip);
        glTexStorage3D(target,mip?1+int(std::log2(max(w,h))):1,GL_RGBA8,w,h,count);
        for(int i=0;i<count;i++){
            char path[128];snprintf(path,sizeof(path),pattern,i);
            Image img=fs.image(path);
            require(img.w==w&&img.h==h&&img.rgba.size()==size_t(w*h*4),string("Invalid texture ")+path);
            glTexSubImage3D(target,0,0,0,i,w,h,1,GL_RGBA,GL_UNSIGNED_BYTE,img.rgba.data());
        }
        if(mip)glGenerateMipmap(target);
        glCheck(pattern);
    }
    void destroy(){if(id)glDeleteTextures(1,&id);id=0;}
};
struct Target {
    GLuint fbo=0;
    Texture color,depth;
    int w=0,h=0;
    void bind()const{glBindFramebuffer(GL_FRAMEBUFFER,fbo);glViewport(0,0,w,h);}
    void init(int width,int height,bool shadow=false){
        if(fbo)destroy();
        w=width;h=height;
        glGenFramebuffers(1,&fbo);bind();
        depth.load(w,h,GL_DEPTH_COMPONENT24,GL_DEPTH_COMPONENT,GL_UNSIGNED_INT,nullptr,shadow);
        glFramebufferTexture2D(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_TEXTURE_2D,depth.id,0);
        if(shadow){
            glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_COMPARE_MODE,GL_COMPARE_REF_TO_TEXTURE);
            glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_COMPARE_FUNC,GL_LEQUAL);
            GLenum none=GL_NONE;glDrawBuffers(1,&none);glReadBuffer(GL_NONE);
        }else{
            color.load(w,h,GL_RGBA8,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);
            glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,color.id,0);
        }
        require(glCheckFramebufferStatus(GL_FRAMEBUFFER)==GL_FRAMEBUFFER_COMPLETE,"Framebuffer unavailable");
        glBindFramebuffer(GL_FRAMEBUFFER,0);
    }
    void destroy(){if(fbo)glDeleteFramebuffers(1,&fbo);color.destroy();depth.destroy();fbo=0;}
};
} // namespace isle
