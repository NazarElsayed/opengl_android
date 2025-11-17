#include <jni.h>

#include "Log.h"
#include "Renderer.h"

extern "C"
JNIEXPORT void JNICALL
Java_com_example_opengl_1android_MainActivity_setupSurface(JNIEnv *env, jclass, jobject surface) {
    Renderer::GetInstance().SetupSurface(env, surface);
    LOGI("Renderer Created");
}