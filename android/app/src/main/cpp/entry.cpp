#include <jni.h>

#include <android/log.h>

extern "C"
JNIEXPORT void JNICALL
Java_com_example_opengl_1android_MainActivity_entry(JNIEnv* env, jclass) {
    __android_log_print(ANDROID_LOG_INFO, "TEST", "Log from native code");
}