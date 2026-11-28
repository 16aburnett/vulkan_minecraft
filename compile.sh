#!/usr/bin/env bash
# Compiles all GLSL shaders in this directory's shaders/ folder to SPIR-V.
# Works from the MSYS2 UCRT64 bash terminal (glslc is on PATH via ~/.bashrc,
# added when the Vulkan SDK was installed).
set -euo pipefail

cd "$(dirname "$0")"

for file in shaders/*.vert shaders/*.frag; do
    echo "Compiling $file..."
    glslc "$file" -o "$file.spv"
done

echo "Done."