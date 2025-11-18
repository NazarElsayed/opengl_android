#include "renderer.h"

#include <jni.h>
#include <cstdlib>

#include "log.h"


Renderer:: Renderer() = default;
Renderer::~Renderer() = default;

void Renderer::OnDrawFrame() {
    glClear(GL_COLOR_BUFFER_BIT);
    m_context->SwapBuffers();
}

Renderer &Renderer::GetInstance() {
    static Renderer instance;
    return instance;
}

void Renderer::SetupSurface(JNIEnv *env, jobject &surface) {
    if (m_context) {
        LOGI("Renderer::CleanUp() called from SetupSurface to clean up old context.");
        CleanUp();
    }
    m_context = std::make_unique<OpenGLContext>(env, surface);

    const GLubyte* version  = glGetString(GL_VERSION );
    const GLubyte* renderer = glGetString(GL_RENDERER);

    LOGI("OpenGL ES Version: %s" ,  version);
    LOGI("OpenGL ES Renderer: %s", renderer);

    glClearColor(1.0f, 0.0f, 1.0f, 1.0f);
    OnDrawFrame();
}

void Renderer::CleanUp() {
    if (m_context) {
        m_context.reset();
        LOGI("Renderer cleaned up successfully.");
    } else {
        LOGI("Renderer::CleanUp() called but no context was active.");
    }
}


void Renderer::TestContext() {

    if (!m_context->isValid()) {
        LOGI("OpenGLContext is not valid");
        return;
    }

    float r = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
    float g = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
    float b = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);

    glClearColor(r, g, b, 1.0f);

    OnDrawFrame();
}