#include "renderer/renderer.hpp"
#include "core/log.hpp"

namespace milx {
namespace {
constexpr const char* VERTEX_SHADER = R"GLSL(#version 330 core
layout(location=0) in vec3 aPosition;
uniform float uAspect;
uniform float uTime;
out vec3 vColor;

void main() {
    float cx = cos(uTime * 0.55);
    float sx = sin(uTime * 0.55);
    float cy = cos(uTime * 0.8);
    float sy = sin(uTime * 0.8);

    mat3 rotateX = mat3(
        1.0, 0.0, 0.0,
        0.0, cx, sx,
        0.0, -sx, cx
    );
    mat3 rotateY = mat3(
        cy, 0.0, -sy,
        0.0, 1.0, 0.0,
        sy, 0.0, cy
    );

    vec3 viewPosition = rotateY * rotateX * aPosition;
    viewPosition.z -= 4.2;

    const float focalLength = 1.55;
    const float nearPlane = 0.1;
    const float farPlane = 100.0;
    float depthA = -(farPlane + nearPlane) / (farPlane - nearPlane);
    float depthB = -(2.0 * farPlane * nearPlane) / (farPlane - nearPlane);

    gl_Position = vec4(
        viewPosition.x * focalLength / max(uAspect, 0.001),
        viewPosition.y * focalLength,
        viewPosition.z * depthA + depthB,
        -viewPosition.z
    );

    vec3 tint = abs(aPosition) * 0.18;
    vColor = vec3(0.16, 0.48, 0.62) + tint;
}
)GLSL";

constexpr const char* FRAGMENT_SHADER = R"GLSL(#version 330 core
in vec3 vColor;
out vec4 color;
void main() {
    color = vec4(vColor, 1.0);
}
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

    // Twelve triangles form a complete cube. Each face is duplicated so
    // the renderer can grow into per-face normals and material attributes.
    constexpr float vertices[] = {
        // Front
        -1,-1, 1,  1,-1, 1,  1, 1, 1,  -1,-1, 1,  1, 1, 1, -1, 1, 1,
        // Back
         1,-1,-1, -1,-1,-1, -1, 1,-1,   1,-1,-1, -1, 1,-1,  1, 1,-1,
        // Left
        -1,-1,-1, -1,-1, 1, -1, 1, 1,  -1,-1,-1, -1, 1, 1, -1, 1,-1,
        // Right
         1,-1, 1,  1,-1,-1,  1, 1,-1,   1,-1, 1,  1, 1,-1,  1, 1, 1,
        // Top
        -1, 1, 1,  1, 1, 1,  1, 1,-1,  -1, 1, 1,  1, 1,-1, -1, 1,-1,
        // Bottom
        -1,-1,-1, 1,-1,-1, 1,-1, 1,  -1,-1,-1, 1,-1, 1, -1,-1, 1
    };

    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    aspectLocation_ = glGetUniformLocation(program_, "uAspect");
    timeLocation_ = glGetUniformLocation(program_, "uTime");
    glEnable(GL_DEPTH_TEST);

    Log::info("3D renderer initialized (OpenGL depth testing enabled).");
    return true;
}

void Renderer::render(float elapsedSeconds) {
    GLint viewport[4]{};
    glGetIntegerv(GL_VIEWPORT, viewport);

    glClearColor(0.018f, 0.023f, 0.032f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (viewport[3] <= 0) return;

    glUseProgram(program_);
    const float aspect = static_cast<float>(viewport[2]) /
                         static_cast<float>(viewport[3]);
    glUniform1f(aspectLocation_, aspect);
    glUniform1f(timeLocation_, elapsedSeconds);

    glBindVertexArray(vao_);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);
}
}
