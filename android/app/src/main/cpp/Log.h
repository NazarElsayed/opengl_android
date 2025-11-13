#ifndef OPENGL_ANDROID_LOG_H
#define OPENGL_ANDROID_LOG_H

#include <android/log.h>
#include <android/native_window_jni.h>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO , "OpenGL_Native", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "OpenGL_Native", __VA_ARGS__)

#endif //OPENGL_ANDROID_LOG_H