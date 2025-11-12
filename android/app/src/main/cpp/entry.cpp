#include <jni.h>
#include <android/log.h>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "OpenGL_Native", __VA_ARGS__)

extern "C"
JNIEXPORT void JNICALL
Java_com_example_opengl_1android_MainActivity_setupSurface(JNIEnv* env, jclass, jobject surface) {

    if (surface != nullptr) {
        LOGI("Surface received in C++!");
        LOGI("Surface object type: %p", surface);
    }
    else {
        LOGI("Surface failed to pass through to C++");
    }
}
