#include <jni.h>

#include <android/log.h>
#include <android/native_window_jni.h>

#include <EGL/egl.h>
#include <GLES3/gl3.h>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO , "OpenGL_Native", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "OpenGL_Native", __VA_ARGS__)

extern "C"
JNIEXPORT void JNICALL
Java_com_example_opengl_1android_MainActivity_setupSurface(JNIEnv* env, jclass, jobject surface) {
    LOGI("=== Starting OpenGL setup ===");

    // Step 1: Convert Surface to ANativeWindow
    LOGI("Step 1: Getting native window from surface...");
    ANativeWindow* window = ANativeWindow_fromSurface(env, surface);
    if (!window) {
        LOGE("ERROR: ANativeWindow_fromSurface returned NULL");
        return;
    }
    LOGI("SUCCESS: Got native window %p", window);

    // Step 2: Get EGL display
    LOGI("Step 2: Getting EGL display...");
    EGLDisplay display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (display == EGL_NO_DISPLAY) {
        LOGE("ERROR: eglGetDisplay failed - error 0x%x", eglGetError());
        ANativeWindow_release(window);
        return;
    }
    LOGI("SUCCESS: Got EGL display");

    // Step 3: Initialize EGL
    LOGI("Step 3: Initializing EGL...");
    EGLint major, minor;
    if (!eglInitialize(display, &major, &minor)) {
        LOGE("ERROR: eglInitialize failed - error 0x%x", eglGetError());
        ANativeWindow_release(window);
        return;
    }
    LOGI("SUCCESS: EGL initialized - version %d.%d", major, minor);

    // Step 4: Choose EGL config
    LOGI("Step 4: Choosing EGL config...");
    const EGLint attribs[] = {
            EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
            EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
            EGL_RED_SIZE, 8,
            EGL_GREEN_SIZE, 8,
            EGL_BLUE_SIZE, 8,
            EGL_ALPHA_SIZE, 8,
            EGL_NONE
    };

    EGLConfig config;
    EGLint numConfigs;
    if (!eglChooseConfig(display, attribs, &config, 1, &numConfigs) || numConfigs < 1) {
        LOGE("ERROR: eglChooseConfig failed - error 0x%x, numConfigs=%d", eglGetError(), numConfigs);
        eglTerminate(display);
        ANativeWindow_release(window);
        return;
    }
    LOGI("SUCCESS: EGL config chosen (numConfigs=%d)", numConfigs);

    // Step 5: Create EGL surface
    LOGI("Step 5: Creating EGL window surface...");
    EGLSurface eglSurface = eglCreateWindowSurface(display, config, window, nullptr);
    if (eglSurface == EGL_NO_SURFACE) {
        EGLint error = eglGetError();
        LOGE("ERROR: eglCreateWindowSurface failed - error 0x%x", error);
        eglTerminate(display);
        ANativeWindow_release(window);
        return;
    }
    LOGI("SUCCESS: EGL surface created");

    // Step 6: Create OpenGL ES 3.0 context
    LOGI("Step 6: Creating OpenGL ES 3.0 context...");
    const EGLint contextAttribs[] = {
        EGL_CONTEXT_CLIENT_VERSION, 3,
        EGL_NONE
    };

    EGLContext context = eglCreateContext(display, config, EGL_NO_CONTEXT, contextAttribs);
    if (context == EGL_NO_CONTEXT) {
        LOGE("ERROR: eglCreateContext failed - error 0x%x", eglGetError());
        eglDestroySurface(display, eglSurface);
        eglTerminate(display);
        ANativeWindow_release(window);
        return;
    }
    LOGI("SUCCESS: OpenGL ES context created");

    // Step 7: Make the context current
    LOGI("Step 7: Making context current...");
    if (!eglMakeCurrent(display, eglSurface, eglSurface, context)) {
        LOGE("ERROR: eglMakeCurrent failed - error 0x%x", eglGetError());
        eglDestroyContext(display, context);
        eglDestroySurface(display, eglSurface);
        eglTerminate(display);
        ANativeWindow_release(window);
        return;
    }
    LOGI("SUCCESS: Context is now current");

    // Step 8: Test OpenGL
    LOGI("Step 8: Testing OpenGL...");
    const GLubyte* version  = glGetString(GL_VERSION);
    const GLubyte* renderer = glGetString(GL_RENDERER);
    LOGI("OpenGL ES Version: %s", version);
    LOGI("OpenGL ES Renderer: %s", renderer);

    // Step 9: Draw red screen
    LOGI("Step 9: Drawing red color...");
    glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    if (!eglSwapBuffers(display, eglSurface)) {
        LOGE("ERROR: eglSwapBuffers failed - error 0x%x", eglGetError());
    } else {
        LOGI("SUCCESS: Red frame rendered!");
    }

    LOGI("=== OpenGL setup complete ===");
}
