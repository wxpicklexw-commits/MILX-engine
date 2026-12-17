#include "core/application.hpp"
#include "core/log.hpp"
#include "renderer/renderer.hpp"
#include <GL/glew.h>
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>
#include <algorithm>
#include <filesystem>
#include <fstream>

namespace milx {
namespace {
constexpr int WINDOW_WIDTH = 1440;
constexpr int WINDOW_HEIGHT = 900;

void onFramebufferResize(GLFWwindow*, int width, int height) {
    glViewport(0, 0, width, height);
}

void applyEditorTheme() {
    ImGui::StyleColorsDark();
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding = 4.0f;
    s.ChildRounding = 3.0f;
    s.FrameRounding = 3.0f;
    s.GrabRounding = 3.0f;
    s.PopupRounding = 3.0f;
    s.ScrollbarRounding = 3.0f;
    s.WindowBorderSize = 1.0f;
    s.FrameBorderSize = 0.0f;
    s.ItemSpacing = ImVec2(8.0f, 6.0f);
    s.WindowPadding = ImVec2(9.0f, 8.0f);
    ImVec4* c = s.Colors;
    c[ImGuiCol_WindowBg] = ImVec4(0.075f, 0.083f, 0.100f, 0.98f);
    c[ImGuiCol_ChildBg] = ImVec4(0.055f, 0.062f, 0.075f, 1.0f);
    c[ImGuiCol_Border] = ImVec4(0.17f, 0.19f, 0.23f, 1.0f);
    c[ImGuiCol_FrameBg] = ImVec4(0.12f, 0.14f, 0.17f, 1.0f);
    c[ImGuiCol_FrameBgHovered] = ImVec4(0.18f, 0.24f, 0.29f, 1.0f);
    c[ImGuiCol_FrameBgActive] = ImVec4(0.13f, 0.31f, 0.38f, 1.0f);
    c[ImGuiCol_TitleBg] = ImVec4(0.055f, 0.061f, 0.073f, 1.0f);
    c[ImGuiCol_TitleBgActive] = ImVec4(0.085f, 0.105f, 0.13f, 1.0f);
    c[ImGuiCol_MenuBarBg] = ImVec4(0.055f, 0.061f, 0.073f, 1.0f);
    c[ImGuiCol_Header] = ImVec4(0.10f, 0.30f, 0.36f, 0.75f);
    c[ImGuiCol_HeaderHovered] = ImVec4(0.12f, 0.39f, 0.47f, 0.85f);
    c[ImGuiCol_HeaderActive] = ImVec4(0.12f, 0.43f, 0.52f, 1.0f);
    c[ImGuiCol_Button] = ImVec4(0.11f, 0.27f, 0.33f, 1.0f);
    c[ImGuiCol_ButtonHovered] = ImVec4(0.14f, 0.38f, 0.46f, 1.0f);
    c[ImGuiCol_ButtonActive] = ImVec4(0.10f, 0.32f, 0.39f, 1.0f);
    c[ImGuiCol_CheckMark] = ImVec4(0.30f, 0.78f, 0.88f, 1.0f);
    c[ImGuiCol_SliderGrab] = ImVec4(0.22f, 0.65f, 0.75f, 1.0f);
    c[ImGuiCol_SliderGrabActive] = ImVec4(0.30f, 0.78f, 0.88f, 1.0f);
}
}

Application::~Application() { shutdown(); }

bool Application::initialize() {
    if (!glfwInit()) {
        Log::error("GLFW initialization failed.");
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

    window_ = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT,
                               "MILX Engine | Editor", nullptr, nullptr);
    if (!window_) {
        Log::error("Could not create an OpenGL 3.3 editor window.");
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(window_);
    glfwSwapInterval(1);
    glfwSetFramebufferSizeCallback(window_, onFramebufferResize);
    int fw = 0, fh = 0;
    glfwGetFramebufferSize(window_, &fw, &fh);
    onFramebufferResize(window_, fw, fh);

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

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    applyEditorTheme();
    if (!ImGui_ImplGlfw_InitForOpenGL(window_, true) ||
        !ImGui_ImplOpenGL3_Init("#version 330")) {
        Log::error("Dear ImGui backend initialization failed.");
        shutdown();
        return false;
    }

    sceneObjects_.push_back({"Camera"});
    sceneObjects_.push_back({"Directional Light"});
    sceneObjects_.push_back({"Cube"});
    selectedObject_ = 2;
    consoleLines_.push_back("MILX Editor initialized.");
    consoleLines_.push_back("Scene: Sandbox");
    consoleLines_.push_back("Renderer: OpenGL 3.3");
    Log::info("MILX Editor initialized with Dear ImGui.");
    Log::info(reinterpret_cast<const char*>(glGetString(GL_RENDERER)));
    initialized_ = true;
    return true;
}

void Application::addObject(const char* name) {
    sceneObjects_.push_back({name});
    selectedObject_ = static_cast<int>(sceneObjects_.size()) - 1;
    consoleLines_.push_back(std::string("Created scene object: ") + name);
    status_ = std::string("Created ") + name;
}

void Application::saveScene() {
    std::filesystem::create_directories("projects/Sandbox");
    std::ofstream file("projects/Sandbox/scene.milxscene");
    if (!file) {
        consoleLines_.push_back("[Error] Could not write projects/Sandbox/scene.milxscene");
        status_ = "Save failed";
        return;
    }
    file << "MILXSCENE 1\n";
    for (const SceneObject& o : sceneObjects_) {
        file << "object " << o.name << "\n";
        file << "position " << o.position[0] << " " << o.position[1] << " " << o.position[2] << "\n";
        file << "rotation " << o.rotation[0] << " " << o.rotation[1] << " " << o.rotation[2] << "\n";
        file << "scale " << o.scale[0] << " " << o.scale[1] << " " << o.scale[2] << "\n";
    }
    consoleLines_.push_back("Saved scene to projects/Sandbox/scene.milxscene");
    status_ = "Scene saved";
}

void Application::drawEditor() {
    if (ImGui::GetIO().KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_S))
        saveScene();
    if (ImGui::IsKeyPressed(ImGuiKey_Delete) && selectedObject_ >= 0 &&
        selectedObject_ < static_cast<int>(sceneObjects_.size())) {
        sceneObjects_.erase(sceneObjects_.begin() + selectedObject_);
        selectedObject_ = sceneObjects_.empty() ? -1 : 0;
        consoleLines_.push_back("Deleted selected entity.");
    }

    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("New Scene")) {
                sceneObjects_.clear();
                sceneObjects_.push_back({"Camera"});
                selectedObject_ = 0;
                consoleLines_.push_back("Created new scene.");
                status_ = "New scene";
            }
            if (ImGui::MenuItem("Save Scene", "Ctrl+S")) saveScene();
            ImGui::Separator();
            if (ImGui::MenuItem("Exit")) glfwSetWindowShouldClose(window_, GLFW_TRUE);
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Edit")) {
            if (ImGui::MenuItem("Delete Selected", "Delete", false, selectedObject_ >= 0 &&
                                selectedObject_ < static_cast<int>(sceneObjects_.size()))) {
                sceneObjects_.erase(sceneObjects_.begin() + selectedObject_);
                selectedObject_ = sceneObjects_.empty() ? -1 : 0;
                consoleLines_.push_back("Deleted selected object.");
            }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Scene")) {
            if (ImGui::MenuItem("Add Cube")) addObject("Cube");
            if (ImGui::MenuItem("Add Empty")) addObject("Empty");
            if (ImGui::MenuItem("Add Light")) addObject("Point Light");
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Game")) {
            if (ImGui::MenuItem(playing_ ? "Stop Preview" : "Play Preview")) {
                playing_ = !playing_;
                status_ = playing_ ? "Preview mode (runtime hookup pending)" : "Preview stopped";
                consoleLines_.push_back(status_);
            }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Build")) {
            ImGui::MenuItem("Build pipeline: not connected yet", nullptr, false, false);
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Help")) {
            ImGui::MenuItem("MILX Engine Editor");
            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }

    ImGui::SetNextWindowPos(ImVec2(0, 24), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(250, 500), ImGuiCond_FirstUseEver);
    if (ImGui::Begin("Hierarchy")) {
        ImGui::TextDisabled("SANDBOX SCENE");
        ImGui::Separator();
        if (ImGui::Button("+ Cube")) addObject("Cube");
        ImGui::SameLine();
        if (ImGui::Button("+ Empty")) addObject("Empty");
        ImGui::SameLine();
        if (ImGui::Button("+ Light")) addObject("Point Light");
        ImGui::Separator();
        for (int i = 0; i < static_cast<int>(sceneObjects_.size()); ++i) {
            const std::string label = sceneObjects_[i].name + "##" + std::to_string(i);
            if (ImGui::Selectable(label.c_str(), selectedObject_ == i))
                selectedObject_ = i;
        }
        if (sceneObjects_.empty()) ImGui::TextDisabled("Scene is empty.");
    }
    ImGui::End();

    ImGui::SetNextWindowPos(ImVec2(1190, 24), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(250, 500), ImGuiCond_FirstUseEver);
    if (ImGui::Begin("Inspector")) {
        if (selectedObject_ >= 0 && selectedObject_ < static_cast<int>(sceneObjects_.size())) {
            SceneObject& o = sceneObjects_[selectedObject_];
            ImGui::Text("%s", o.name.c_str());
            ImGui::SameLine();
            ImGui::TextDisabled("Entity");
            ImGui::Separator();
            ImGui::Checkbox("Visible", &o.visible);
            ImGui::Spacing();
            if (ImGui::CollapsingHeader("Transform", ImGuiTreeNodeFlags_DefaultOpen)) {
                ImGui::DragFloat3("Position", o.position, 0.05f);
                ImGui::DragFloat3("Rotation", o.rotation, 0.5f);
                ImGui::DragFloat3("Scale", o.scale, 0.05f, 0.01f, 100.0f);
            }
            if (ImGui::CollapsingHeader("Components")) {
                ImGui::TextDisabled("Transform");
                ImGui::TextDisabled("Mesh Renderer (planned)");
                ImGui::TextDisabled("Physics Body (planned)");
            }
            ImGui::Spacing();
            if (ImGui::Button("Delete Entity", ImVec2(-1, 0))) {
                sceneObjects_.erase(sceneObjects_.begin() + selectedObject_);
                selectedObject_ = sceneObjects_.empty() ? -1 : 0;
                consoleLines_.push_back("Deleted selected entity.");
            }
        } else {
            ImGui::TextDisabled("Select an object in the Hierarchy.");
        }
    }
    ImGui::End();

    ImGui::SetNextWindowPos(ImVec2(250, 24), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(940, 500), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowBgAlpha(0.0f);
    if (ImGui::Begin("Viewport", nullptr, ImGuiWindowFlags_NoBackground)) {
        ImGui::TextDisabled("SCENE VIEW  |  OpenGL 3.3");
        ImGui::SameLine();
        ImGui::TextDisabled("|  WASD camera controls: coming next");
        if (playing_) {
            ImGui::SameLine();
            ImGui::TextColored(ImVec4(0.3f, 0.9f, 0.5f, 1.0f), "PREVIEW");
        }
    }
    ImGui::End();

    ImGui::SetNextWindowPos(ImVec2(0, 526), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(720, 350), ImGuiCond_FirstUseEver);
    if (ImGui::Begin("Asset Browser")) {
        ImGui::TextDisabled("PROJECT / ASSETS");
        ImGui::Separator();
        ImGui::TextDisabled("Folders");
        ImGui::SameLine(100);
        ImGui::TextDisabled("Files");
        ImGui::Separator();
        ImGui::Text("assets/");
        std::error_code ec;
        if (std::filesystem::exists("assets", ec)) {
            for (const auto& entry : std::filesystem::directory_iterator("assets", ec)) {
                const std::string name = entry.path().filename().string();
                if (entry.is_directory(ec)) ImGui::BulletText("[Folder] %s", name.c_str());
                else ImGui::BulletText("%s", name.c_str());
            }
        }
        ImGui::TextDisabled("Drop-in asset import is not wired yet.");
    }
    ImGui::End();

    ImGui::SetNextWindowPos(ImVec2(730, 526), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(710, 350), ImGuiCond_FirstUseEver);
    if (ImGui::Begin("Console")) {
        if (ImGui::Button("Clear")) consoleLines_.clear();
        ImGui::SameLine();
        ImGui::TextDisabled("ENGINE OUTPUT");
        ImGui::Separator();
        ImGui::BeginChild("ConsoleScroll", ImVec2(0, 0), false);
        for (const std::string& line : consoleLines_) ImGui::TextUnformatted(line.c_str());
        if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) ImGui::SetScrollHereY(1.0f);
        ImGui::EndChild();
    }
    ImGui::End();

    ImGui::SetNextWindowPos(ImVec2(0, ImGui::GetIO().DisplaySize.y - 22.0f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(ImGui::GetIO().DisplaySize.x, 22), ImGuiCond_Always);
    if (ImGui::Begin("StatusBar", nullptr, ImGuiWindowFlags_NoDecoration |
                     ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
                     ImGuiWindowFlags_NoBringToFrontOnFocus)) {
        ImGui::TextUnformatted(status_.c_str());
        ImGui::SameLine(ImGui::GetWindowWidth() - 170);
        ImGui::TextDisabled("MILX Engine | Editor");
    }
    ImGui::End();
}

void Application::run() {
    if (!initialized_) return;
    while (!glfwWindowShouldClose(window_)) {
        renderer_->render(static_cast<float>(glfwGetTime()));

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        drawEditor();
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window_);
        glfwPollEvents();
    }
}

void Application::shutdown() {
    if (ImGui::GetCurrentContext()) {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
    }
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
