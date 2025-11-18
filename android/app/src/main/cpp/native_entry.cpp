#include <jni.h>

#include "log.h"
#include "renderer.h"

extern "C"
JNIEXPORT void JNICALL
Java_com_example_opengl_1android_MainActivity_onSurfaceCreated(JNIEnv *env, jobject, jobject surface) {
    Renderer::GetInstance().SetupSurface(env, surface);
    LOGI("Renderer Created");
}

extern "C"
JNIEXPORT void JNICALL
Java_com_example_opengl_1android_MainActivity_onSurfaceDestroyed(JNIEnv *env, jobject) {
    Renderer::GetInstance().CleanUp();
    LOGI("Renderer Destroyed");
}

extern "C"
JNIEXPORT void JNICALL
Java_com_example_opengl_1android_MainActivity_onSurfaceUpdate(JNIEnv *env, jobject) {
    Renderer::GetInstance().TestContext();
    LOGI("Surface Updated");
}