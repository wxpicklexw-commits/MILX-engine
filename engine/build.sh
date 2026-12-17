#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
ROOT="$(pwd)"
OUT="$ROOT/bin/MILXEngine"
CXX="${CXX:-g++}"
mkdir -p "$ROOT/bin"

command -v "$CXX" >/dev/null 2>&1 || {
  echo "ERROR: GCC (g++) was not found. Open MSYS2 UCRT64 and install the listed packages."
  exit 1
}
command -v pkg-config >/dev/null 2>&1 || {
  echo "ERROR: pkg-config was not found. Install mingw-w64-ucrt-x86_64-pkgconf."
  exit 1
}
for pkg in glfw3 glew; do
  pkg-config --exists "$pkg" || {
    echo "ERROR: Missing '$pkg'. Install its development package."
    exit 1
  }
done

CXXFLAGS=(-std=c++20 -O2 -Wall -Wextra -Wpedantic -Isrc)
if [[ -n "${MSYSTEM:-}" ]]; then CXXFLAGS+=(-DGLEW_STATIC); fi
SOURCES=(
  src/main.cpp
  src/core/log.cpp
  src/core/application.cpp
  src/renderer/renderer.cpp
)
LIBS=($(pkg-config --libs glfw3 glew))
if [[ "${OS:-}" == "Windows_NT" || -n "${MSYSTEM:-}" ]]; then
  LIBS+=(-lopengl32 -lgdi32 -luser32)
elif [[ "$(uname -s)" == "Darwin" ]]; then
  LIBS+=(-framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo)
else
  LIBS+=(-lGL -ldl -pthread)
fi

echo "[MILX Engine] Compiling ${#SOURCES[@]} translation units..."
"$CXX" "${CXXFLAGS[@]}" "${SOURCES[@]}" -o "$OUT" "${LIBS[@]}"
echo "[MILX Engine] Build successful: $OUT"
if [[ "${BUILD_ONLY:-0}" == "1" ]]; then
  echo "[MILX Engine] BUILD_ONLY=1; skipping launch."
  exit 0
fi
echo "[MILX Engine] Launching..."
"$OUT"
