# MILX Engine

MILX Engine is a custom C++20 engine project, independent from MILXROOMS. The editor is now the primary application.

## Editor foundation

- Dear ImGui editor interface with a dark theme.
- Hierarchy panel with selectable scene entities.
- Inspector with editable position, rotation, scale and visibility values.
- Add Cube, Empty and Light scene entries; delete selected entities.
- Asset Browser listing files and folders in the project's assets directory.
- Console panel with editor and scene messages.
- New Scene and Save Scene commands. Scene data is written to `projects/Sandbox/scene.milxscene`.
- OpenGL viewport background and status bar.
- Dear ImGui is included as a Git submodule under `third_party/imgui` (MIT license).

## Current limitations

This is the first usable editor-shell milestone, not a finished production engine. The viewport renderer is still the earlier renderer demonstration and is not yet drawing the editable scene entities. Camera navigation, true mesh components, asset importing, shader/material editing, runtime play mode, compiler integration, physics and audio are not implemented yet. The UI labels these gaps instead of pretending they work.

## Build on Windows

Open the MSYS2 UCRT64 terminal:

```bash
pacman -S --needed git mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-glfw mingw-w64-ucrt-x86_64-glew mingw-w64-ucrt-x86_64-pkgconf
cd ~/MILX-engine/engine
bash build.sh
```

The build script initializes the Dear ImGui submodule automatically. To compile without launching:

```bash
BUILD_ONLY=1 bash build.sh
```

No CMake is used.
