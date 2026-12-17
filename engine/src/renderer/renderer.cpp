#include "milx/renderer/renderer.hpp"
#include "milx/core/log.hpp"
#include <cstdio>

namespace milx {
namespace {
constexpr const char* VERTEX_SHADER = R"GLSL(#version 330 core
layout(location=0) in vec3 aPosition;
uniform float uAspect;
uniform float uTime;
out vec3 vColor;
void main() {
    float c = cos(uTime * 0.35), s = sin(uTime * 0.35);
    mat2 rotation = mat2(c, -s, s, c);
    vec2 position = rotation * aPosition.xy;
    position.x /= max(uAspect, 0.001);
    gl_Position = vec4(position, aPosition.z, 1.0);
    vColor = vec3(0.18 + aPosition.y * 0.12, 0.68 + aPosition.x * 0.08, 0.78);
}
)GLSL";

constexpr const char* FRAGMENT_SHADER = R"GLSL(#version 330 core
in vec3 vColor;
out vec4 color;
void main() { color = vec4(vColor, 1.0); }
)GLSL";

GLuint compileShader(GLenum type, const char* source) {
    const GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char log[4096]{};
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        Log::error("Shader compilation failed:");
        Log::error(log);
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

GLuint createProgram() {
    const GLuint vertex = compileShader(GL_VERTEX_SHADER, VERTEX_SHADER);
    const GLuint fragment = compileShader(GL_FRAGMENT_SHADER, FRAGMENT_SHADER);
    if (!vertex || !fragment) {
        if (vertex) glDeleteShader(vertex);
        if (fragment) glDeleteShader(fragment);
        return 0;
    }

    const GLuint program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    GLint success = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        char log[4096]{};
        glGetProgramInfoLog(program, sizeof(log), nullptr, log);
        Log::error("Shader program link failed:");
        Log::error(log);
        glDeleteProgram(program);
        return 0;
    }
    return program;
}
}

Renderer::~Renderer() {
    if (vbo_) glDeleteBuffers(1, &vbo_);
    if (vao_) glDeleteVertexArrays(1, &vao_);
    if (program_) glDeleteProgram(program_);
}

bool Renderer::initialize() {
    program_ = createProgram();
    if (!program_) return false;

    constexpr float vertices[] = {
         0.0f,  0.62f, 0.0f,
        -0.52f, -0.38f, 0.0f,
         0.52f, -0.38f, 0.0f
    };

    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);

    aspectLocation_ = glGetUniformLocation(program_, "uAspect");
    timeLocation_ = glGetUniformLocation(program_, "uTime");
    Log::info("Renderer initialized.");
    return true;
}

void Renderer::render(float elapsedSeconds) {
    int width = 0, height = 0;
    // The active GLFW context supplies the current framebuffer dimensions through the viewport.
    GLint viewport[4]{};
    glGetIntegerv(GL_VIEWPORT, viewport);
    width = viewport[2];
    height = viewport[3];

    glClearColor(0.018f, 0.023f, 0.032f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glUseProgram(program_);
    glUniform1f(aspectLocation_, height > 0 ? static_cast<float>(width) / height : 1.0f);
    glUniform1f(timeLocation_, elapsedSeconds);
    glBindVertexArray(vao_);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}
}
