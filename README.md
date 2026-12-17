# MILX Engine

A custom C++20 game engine project, developed independently from MILXROOMS.

**Current status:** modular native application foundation.

## Implemented
- C++20 application lifecycle and console logging.
- GLFW window and OpenGL 3.3 context.
- GLEW initialization and shader compile/link diagnostics.
- A separate renderer module with a rotating-triangle graphics smoke test.
- Direct GCC build script for MSYS2 UCRT64. No CMake.
- Starter Sandbox project descriptor.

## Planned
- Project loading and scene serialization.
- Entity/component scene model and transform hierarchy.
- Asset browser and import pipeline for meshes and UV-mapped textures.
- Materials, cameras, lighting and render passes.
- Editor UI with viewport, hierarchy, inspector, console and integrated build/run.
- Audio, physics, animation and MILXROOMS gameplay migration.

See [engine/README.md](engine/README.md) and [engine/ARCHITECTURE.md](engine/ARCHITECTURE.md).

## Build on Windows

In MSYS2 UCRT64:

    git clone https://github.com/wxpicklexw-commits/MILX-engine.git
    cd MILX-engine/engine
    pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-glfw mingw-w64-ucrt-x86_64-glew mingw-w64-ucrt-x86_64-glm mingw-w64-ucrt-x86_64-pkgconf
    bash build.sh

The engine is an active foundation, not yet a complete editor or game engine.
