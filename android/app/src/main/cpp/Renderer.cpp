#include "Renderer.h"

#include "jni.h"

#include "Log.h"

Renderer:: Renderer() = default;
Renderer::~Renderer() = default;

void Renderer::OnDrawFrame() {

    glClearColor(1.0f, 0.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    m_context->SwapBuffers();
}

Renderer &Renderer::GetInstance() {
    static Renderer instance;
    return instance;
}

void Renderer::SetupSurface(JNIEnv *env, jobject &surface) {
    m_context = std::make_unique<OpenGLContext>(env, surface);
    TestContext();
}

void Renderer::TestContext() {

    if (!m_context->isValid()) {
        LOGI("OpenGLContext is not valid");
        return;
    }

    const GLubyte* version  = glGetString(GL_VERSION );
    const GLubyte* renderer = glGetString(GL_RENDERER);

    LOGI("OpenGL ES Version: %s", version);
    LOGI("OpenGL ES Renderer: %s", renderer);

    OnDrawFrame();
}