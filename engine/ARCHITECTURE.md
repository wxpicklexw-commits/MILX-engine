# Engine Architecture

MILX Engine is built as a native C++20 application. The first implementation is intentionally small and dependency-light.

## Runtime layers

- **Core**: application lifecycle, logging, timing, configuration and platform services.
- **Platform**: window creation, input devices, filesystem and operating-system integration.
- **Renderer**: OpenGL device setup, shaders, buffers, textures, materials, cameras and render passes.
- **Resources**: asset discovery, loading, caching and lifetime management.
- **Scene**: entities, transforms, components, serialization and scene hierarchy.
- **Audio**: device/output management, playback, mixing and spatial audio.
- **Physics**: collision queries, rigid bodies and character movement.
- **Editor**: project browser, scene viewport, hierarchy, inspector, asset browser, console and build controls.

## Current implementation

The application lifecycle, logger, GLFW window/context setup and a small OpenGL renderer are implemented. The renderer draws a rotating triangle as a graphics smoke test. This is not yet a scene renderer.

## Engineering rules

1. Keep engine code separate from game/project content.
2. Prefer small modules with explicit ownership and cleanup.
3. Keep project data outside compiled engine source.
4. Use direct compiler scripts; do not introduce CMake.
5. Add third-party dependencies only when a concrete subsystem needs them.
6. Keep diagnostics visible and actionable.
