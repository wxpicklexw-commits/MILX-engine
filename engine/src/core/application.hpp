#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>

namespace milx {
class Renderer;

class Application {
public:
    Application() = default;
    ~Application();
    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    bool initialize();
    void run();
    void shutdown();

private:
    GLFWwindow* window_ = nullptr;
    Renderer* renderer_ = nullptr;
    bool initialized_ = false;
};
}
