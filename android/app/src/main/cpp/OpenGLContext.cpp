#include "OpenGLContext.h"

#include "jni.h"

#include <android/log.h>
#include "android/native_window_jni.h"

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO , "OpenGL_Native", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "OpenGL_Native", __VA_ARGS__)

OpenGLContext:: OpenGLContext(JNIEnv *env, jobject &surface) {
    Initialise(env, surface);
}

OpenGLContext::~OpenGLContext() {
    Cleanup();
}

void OpenGLContext::Initialise(JNIEnv *env, jobject &surface) {

    if (m_initialised) { return; }

    m_window = ANativeWindow_fromSurface(env, surface);
    if (!m_window) {
        LOGE("ERROR: ANativeWindow_fromSurface returned NULL");
        return;
    }

    m_display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (m_display == EGL_NO_DISPLAY) {
        LOGE("ERROR: eglGetDisplay failed - error 0x%x", eglGetError());
        return;
    }

    EGLint major, minor;
    if (!eglInitialize(m_display, &major, &minor)) {
        LOGE("ERROR: eglInitialize failed - error 0x%x", eglGetError());
        return;
    }

    const EGLint attribs[] = {
        EGL_SURFACE_TYPE   , EGL_WINDOW_BIT    ,    // Window surface
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,    // OpenGL ES 3.0 support
        EGL_RED_SIZE  , 8,                          // 8bit red channel
        EGL_GREEN_SIZE, 8,                          // 8bit green channel
        EGL_BLUE_SIZE , 8,                          // 8bit blue channel
        EGL_ALPHA_SIZE, 8,                          // 8bit alpha channel
        EGL_NONE                                    // Terminate attribute list
    };

    EGLConfig config;
    EGLint num_configs;
    if (!eglChooseConfig(m_display, attribs, &config, 1, &num_configs) || num_configs < 1) {
        LOGE("ERROR: eglChooseConfig failed - error 0x%x, numConfigs=%d",
             eglGetError(), num_configs);
        return;
    }

    m_surface = eglCreateWindowSurface(m_display, config, m_window, nullptr);
    if (m_surface == EGL_NO_SURFACE) {
        LOGE("ERROR: eglCreateWindowSurface failed - error 0x%x", eglGetError());
        return;
    }

    EGLint  contextAttribs[] {
        EGL_CONTEXT_CLIENT_VERSION, 3,              // Request OpenGL ES 3.0
        EGL_NONE
    };

    m_context = eglCreateContext(m_display, config, EGL_NO_CONTEXT, contextAttribs);
    if (m_context == EGL_NO_CONTEXT) {
        LOGE("ERROR: eglCreateContext failed - error 0x%x", eglGetError());
        return;
    }

    if(!eglMakeCurrent(m_display, m_surface, m_surface, m_context)) {
        LOGE("ERROR: eglMakeCurrent failed - error 0x%x", eglGetError());
        return;
    }

    m_initialised = true;
}

void OpenGLContext::SwapBuffers() {
    if (!eglSwapBuffers(m_display, m_surface)) {
        LOGE("ERROR: eglSwapBuffers failed - error 0x%x", eglGetError());
    } else {
        LOGI("SUCCESS: Red frame rendered!");
    }
}

void OpenGLContext::Cleanup() {

    if (m_display != EGL_NO_DISPLAY) {
        eglMakeCurrent(m_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    }

    if (m_display != EGL_NO_DISPLAY && m_context != EGL_NO_CONTEXT) {
        eglDestroyContext(m_display, m_context);
    }

    if (m_display != EGL_NO_DISPLAY && m_surface != EGL_NO_SURFACE) {
        eglDestroySurface(m_display, m_surface);
    }

    if (m_display != EGL_NO_DISPLAY) {
        eglTerminate(m_display);
    }

    if (m_window != nullptr) {
        ANativeWindow_release(m_window);
    }

    m_display = EGL_NO_DISPLAY;
    m_surface = EGL_NO_SURFACE;
    m_context = EGL_NO_CONTEXT;
    m_window = nullptr;

    m_initialised = false;
}