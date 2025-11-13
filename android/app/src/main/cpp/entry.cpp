#include <jni.h>

#include <android/log.h>
#include <android/native_window_jni.h>

#include <EGL/egl.h>
#include <GLES3/gl3.h>

#include "OpenGLContext.h"

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO , "OpenGL_Native", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "OpenGL_Native", __VA_ARGS__)

void TestContext(OpenGLContext &context) {
    const GLubyte* version  = glGetString(GL_VERSION);
    const GLubyte* renderer = glGetString(GL_RENDERER);
    LOGI("OpenGL ES Version: %s", version);
    LOGI("OpenGL ES Renderer: %s", renderer);

    glClearColor(1.0f, 0.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    context.SwapBuffers();
}

extern "C"
JNIEXPORT void JNICALL
Java_com_example_opengl_1android_MainActivity_setupSurface(JNIEnv *env, jclass, jobject surface) {
    OpenGLContext context(env, surface);

    if (context.isValid()) {
        TestContext(context);
    } else {
        LOGI("OpenGLContext is not valid");
    }
}