#include "milx/core/application.hpp"
#include "milx/core/log.hpp"
#include "milx/renderer/renderer.hpp"
#include <GL/glew.h>

namespace milx {
namespace {
constexpr int WINDOW_WIDTH = 1280;
constexpr int WINDOW_HEIGHT = 720;

void onFramebufferResize(GLFWwindow*, int width, int height) {
    glViewport(0, 0, width, height);
}
}

Application::~Application() {
    shutdown();
}

bool Application::initialize() {
    if (!glfwInit()) {
        Log::error("GLFW initialization failed. Check the graphics driver and GLFW installation.");
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

    window_ = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT,
                               "MILX Engine | Runtime", nullptr, nullptr);
    if (!window_) {
        Log::error("Could not create an OpenGL 3.3 window.");
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(window_);
    glfwSwapInterval(1);
    glfwSetFramebufferSizeCallback(window_, onFramebufferResize);
    int framebufferWidth = 0;
    int framebufferHeight = 0;
    glfwGetFramebufferSize(window_, &framebufferWidth, &framebufferHeight);
    onFramebufferResize(window_, framebufferWidth, framebufferHeight);

    glewExperimental = GL_TRUE;
    const GLenum glewStatus = glewInit();
    if (glewStatus != GLEW_OK) {
        Log::error(reinterpret_cast<const char*>(glewGetErrorString(glewStatus)));
        shutdown();
        return false;
    }
    glGetError();

    renderer_ = new Renderer();
    if (!renderer_->initialize()) {
        Log::error("Renderer initialization failed.");
        shutdown();
        return false;
    }

    initialized_ = true;
    Log::info("OpenGL application initialized.");
    Log::info(reinterpret_cast<const char*>(glGetString(GL_RENDERER)));
    return true;
}

void Application::run() {
    if (!initialized_) return;

    while (!glfwWindowShouldClose(window_)) {
        if (glfwGetKey(window_, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window_, GLFW_TRUE);

        renderer_->render(static_cast<float>(glfwGetTime()));
        glfwSwapBuffers(window_);
        glfwPollEvents();
    }
}

void Application::shutdown() {
    delete renderer_;
    renderer_ = nullptr;

    if (window_) {
        glfwDestroyWindow(window_);
        window_ = nullptr;
        glfwTerminate();
    }
    initialized_ = false;
}
}
