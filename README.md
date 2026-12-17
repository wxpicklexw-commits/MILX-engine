# MILX Engine

A custom C++20 game engine project, developed independently from MILXROOMS.

**Current status:** early application-shell prototype. This is a foundation, not yet a complete editor or production-ready engine.

## Goals
- Native C++20 engine with an OpenGL renderer.
- GCC/MSYS2 UCRT64 as the first development toolchain.
- No CMake. Direct build scripts manage compiler invocation and diagnostics.
- Built-in editor and build manager to open, configure, build, and launch projects using a real compiler.
- Asset pipeline for meshes, UV-mapped textures, materials, audio, and scenes.
- Modular renderer, resources, input, audio, physics, animation, and editor.
- Preserve MILXROOMS gameplay, maps, monster behavior, and atmosphere as the first migration target.

## Current prototype
The first milestone creates a GLFW window, initializes GLEW/OpenGL, compiles shaders, and renders a rotating triangle. It verifies only the basic graphics application shell.

See engine/README.md for architecture and build details.

## Build
The initial build script targets MSYS2 UCRT64 on Windows. Install the dependencies listed in engine/README.md, open the UCRT64 terminal, and run:

    git clone https://github.com/wxpicklexw-commits/MILX-engine.git
    cd MILX-engine/engine
    bash build.sh

Linux and macOS support are planned and need platform-specific validation. No CMake is required.
