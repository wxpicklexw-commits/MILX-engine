# Engine Architecture

MILX Engine is built as a native C++20 application. The implementation is intentionally modular and dependency-light.

## Runtime layers

- **Core**: application lifecycle, logging, timing, configuration and platform services.
- **Platform**: window creation, input devices, filesystem and operating-system integration.
- **Renderer**: OpenGL device setup, shaders, buffers, textures, materials, cameras and render passes.
- **Resources**: asset discovery, loading, caching and lifetime management.
- **Scene**: entities, transforms, components, serialization and scene hierarchy.
- **Audio**: device/output management, playback, mixing and spatial audio.
- **Physics**: collision queries, rigid bodies and character movement.
- **Editor**: project browser, scene viewport, hierarchy, inspector, asset browser, console and build controls.

## Implemented foundation

- Application lifecycle and console logger.
- GLFW window/context creation and GLEW initialization.
- OpenGL shader compilation/link diagnostics.
- A 3D cube mesh rendered with perspective projection and depth testing.
- Framebuffer resize handling and aspect-ratio-aware projection.

## Next implementation layers

1. Scene/entity data and transform components.
2. Camera controls and mesh/material resources.
3. Project and scene serialization.
4. Editor shell and scene hierarchy/inspector.
5. Asset import, audio, physics and integrated build tools.

## Engineering rules

1. Keep engine code separate from game/project content.
2. Prefer small modules with explicit ownership and cleanup.
3. Keep project data outside compiled engine source.
4. Use direct compiler scripts; do not introduce CMake.
5. Add third-party dependencies only when a concrete subsystem needs them.
6. Keep diagnostics visible and actionable.
