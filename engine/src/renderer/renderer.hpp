#pragma once
#include <GL/glew.h>

namespace milx {
class Renderer {
public:
    Renderer() = default;
    ~Renderer();
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    bool initialize();
    void render(float elapsedSeconds);

private:
    GLuint program_ = 0;
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLint aspectLocation_ = -1;
    GLint timeLocation_ = -1;
};
}
