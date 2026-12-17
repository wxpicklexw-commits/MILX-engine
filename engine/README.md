# MILX Engine

A custom C++20 engine developed independently from MILXROOMS. The existing game repository remains separate while the engine is built and validated.

## Current implementation

- Application startup, main loop and shutdown lifecycle.
- Console logger with info, warning and error levels.
- GLFW window and OpenGL 3.3 context initialization.
- GLEW loader initialization and shader diagnostics.
- A renderer module drawing a rotating triangle as a graphics smoke test.
- A starter Sandbox project descriptor at `projects/Sandbox/project.milx`.

This is an early foundation, not a finished editor or production-ready engine. Project loading, scene serialization, asset import, materials, audio, physics and editor UI are still future work.

## Design goals

- C++20 and OpenGL 3.3 core baseline.
- GLFW, GLEW and GLM where needed.
- No CMake. GCC/MSYS2 UCRT64 is the first supported development toolchain.
- Data-driven projects and assets, separate from engine source.
- An editor-managed build pipeline that invokes a real compiler, captures output and reports errors. It cannot guarantee arbitrary project code is error-free.
- Modular platform, renderer, resources, scene, input, audio, physics, animation and editor systems.
- MILXROOMS is the first planned game migration target, not a dependency of the engine.

## Windows build

Open the MSYS2 UCRT64 terminal and install:

    pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-glfw mingw-w64-ucrt-x86_64-glew mingw-w64-ucrt-x86_64-glm mingw-w64-ucrt-x86_64-pkgconf

Then run:

    bash build.sh

The script compiles the modular source files directly with GCC and launches the result. No CMake is used.
