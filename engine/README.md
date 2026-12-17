# MILX Engine

A custom C++20 engine developed independently from MILXROOMS. The existing game repository remains separate while the engine is built and validated.

## Current implementation

- Application startup, main loop and shutdown lifecycle.
- Console logger with info, warning and error levels.
- GLFW window and OpenGL 3.3 core context initialization.
- GLEW loader initialization and shader diagnostics.
- A native OpenGL 3D renderer drawing a continuously rotating cube.
- Perspective projection, aspect-ratio handling and depth-buffer testing.
- A starter Sandbox project descriptor at `projects/Sandbox/project.milx`.

This is an actively developed foundation, not yet a finished editor or production-ready engine. Scene objects, camera controls, scene serialization, asset import, materials, audio, physics and editor UI are planned next.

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

The script compiles the modular source files directly with GCC and launches the result. Use `BUILD_ONLY=1 bash build.sh` to compile without launching. No CMake is used.
