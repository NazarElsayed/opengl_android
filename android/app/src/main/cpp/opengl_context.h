#ifndef OPENGL_ANDROID_OPENGL_CONTEXT_H
#define OPENGL_ANDROID_OPENGL_CONTEXT_H

#include <jni.h>

#include <EGL/egl.h>
#include <GLES3/gl3.h>

class OpenGLContext {

public:

    OpenGLContext(JNIEnv *env, jobject &surface);
    ~OpenGLContext();

    OpenGLContext(const OpenGLContext&) = delete;
    OpenGLContext& operator=(const OpenGLContext&) = delete;

    [[nodiscard]]
    bool isValid() const { return m_initialised; };

    void SwapBuffers();

private:

    bool m_initialised = false;

    ANativeWindow* m_window  {     nullptr    };
    EGLDisplay     m_display { EGL_NO_DISPLAY };
    EGLSurface     m_surface { EGL_NO_SURFACE };
    EGLContext     m_context { EGL_NO_CONTEXT };

    void Initialise(JNIEnv* env, jobject &surface);
    void Cleanup();
};

#endif //OPENGL_ANDROID_OPENGL_CONTEXT_H
