#pragma once
#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif
#include <GLFW/glfw3.h>
#include <string>
#include <vector>

namespace milx {
class Renderer;

struct SceneObject {
    std::string name;
    float position[3] = {0.0f, 0.0f, 0.0f};
    float rotation[3] = {0.0f, 0.0f, 0.0f};
    float scale[3] = {1.0f, 1.0f, 1.0f};
    bool visible = true;
};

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
    void drawEditor();
    void addObject(const char* name);
    void saveScene();

    GLFWwindow* window_ = nullptr;
    Renderer* renderer_ = nullptr;
    bool initialized_ = false;
    bool playing_ = false;
    int selectedObject_ = 0;
    std::vector<SceneObject> sceneObjects_;
    std::vector<std::string> consoleLines_;
    std::string status_ = "Ready";
};
}
