#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
ROOT="$(pwd)"
OUT="$ROOT/bin/MILXEngine"
CXX="${CXX:-g++}"
mkdir -p "$ROOT/bin"

if [[ ! -f third_party/imgui/imgui.cpp ]]; then
  echo "[MILX Engine] Initializing Dear ImGui submodule..."
  git submodule update --init --recursive
fi

command -v "$CXX" >/dev/null 2>&1 || { echo "ERROR: GCC (g++) was not found. Open MSYS2 UCRT64."; exit 1; }
command -v pkg-config >/dev/null 2>&1 || { echo "ERROR: pkg-config was not found."; exit 1; }
for pkg in glfw3 glew; do
  pkg-config --exists "$pkg" || { echo "ERROR: Missing '$pkg'. Install its development package."; exit 1; }
done

CXXFLAGS=(-std=c++20 -O2 -Wall -Wextra -Wpedantic -Isrc -Ithird_party/imgui)
PKG_CFLAGS=($(pkg-config --cflags glfw3 glew))
CXXFLAGS+=("${PKG_CFLAGS[@]}")
if [[ -n "${MSYSTEM:-}" ]]; then CXXFLAGS+=(-DGLEW_STATIC); fi
SOURCES=(
  src/main.cpp
  src/core/log.cpp
  src/core/application.cpp
  src/renderer/renderer.cpp
  src/kernel/runtime/kernel.cpp
  third_party/imgui/imgui.cpp
  third_party/imgui/imgui_draw.cpp
  third_party/imgui/imgui_tables.cpp
  third_party/imgui/imgui_widgets.cpp
  third_party/imgui/backends/imgui_impl_glfw.cpp
  third_party/imgui/backends/imgui_impl_opengl3.cpp
)
LIBS=($(pkg-config --libs glfw3 glew))
if [[ "${OS:-}" == "Windows_NT" || -n "${MSYSTEM:-}" ]]; then
  LIBS+=(-lopengl32 -lgdi32 -luser32)
elif [[ "$(uname -s)" == "Darwin" ]]; then
  LIBS+=(-framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo)
else
  LIBS+=(-lGL -ldl -pthread)
fi

echo "[MILX Engine] Compiling editor and Dear ImGui..."
"$CXX" "${CXXFLAGS[@]}" "${SOURCES[@]}" -o "$OUT" "${LIBS[@]}"
echo "[MILX Engine] Build successful: $OUT"
TEST_OUT="$ROOT/bin/MILXKernelTests"
echo "[MILX Engine] Building kernel tests..."
"$CXX" -std=c++20 -O2 -Wall -Wextra -Wpedantic -Isrc tests/kernel_tests.cpp src/kernel/runtime/kernel.cpp -o "$TEST_OUT"
echo "[MILX Engine] Running kernel tests..."
"$TEST_OUT"
if [[ "${BUILD_ONLY:-0}" == "1" ]]; then
  echo "[MILX Engine] BUILD_ONLY=1; skipping launch."
  exit 0
fi
echo "[MILX Engine] Launching editor..."
"$OUT"
