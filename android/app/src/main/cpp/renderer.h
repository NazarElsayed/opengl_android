#ifndef OPENGL_ANDROID_RENDERER_H
#define OPENGL_ANDROID_RENDERER_H

#include <memory>
#include <jni.h>

#include "opengl_context.h"

class Renderer {

public:

    static Renderer& GetInstance();

    void SetupSurface(JNIEnv *env, jobject &surface);
    void CleanUp();
    void TestContext();

private:

    std::unique_ptr<OpenGLContext> m_context;

    Renderer();
    ~Renderer();

    void OnDrawFrame();
};


#endif //OPENGL_ANDROID_RENDERER_H
