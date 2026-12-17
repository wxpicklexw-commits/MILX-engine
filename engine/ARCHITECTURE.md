# MILX Engine Architecture

## Application layer
Owns GLFW startup, the OpenGL context, the main loop and orderly shutdown. Dear ImGui is integrated as the first editor UI layer.

## Editor layer
The current editor shell contains:
- Hierarchy: scene entity selection and creation.
- Inspector: editable transform and visibility data.
- Viewport: OpenGL render surface with editor overlay.
- Asset Browser: filesystem view of the project's assets directory.
- Console: editor messages and scene operations.
- Main menu and status bar.

The current scene model is intentionally small and stored in memory. Save Scene serializes entity names and transforms to the Sandbox scene file.

## Renderer
OpenGL 3.3 core renderer. The current render content is a temporary cube demonstration and is not yet connected to SceneObject data.

## Third-party
Dear ImGui is tracked as a Git submodule at `engine/third_party/imgui`, pinned to a docking-branch commit. Its upstream MIT license is retained in the submodule.

## Planned systems
Scene graph and serialization, camera controls, mesh/material components, asset import and resource cache, render graph, input, audio, physics, animation, scripting/compiler integration, build and debugging tools.
