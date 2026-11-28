# Notes

Following tutorial from: https://www.youtube.com/watch?v=lr93-_cC8v4&list=PL8327DO66nu9qYVKLDmdLW_84-yE4auCR&index=2



File layout:
```
my-3d-game/
├── assets/                 # Raw and compiled game assets
│   ├── models/             # .gltf, .obj, .fbx
│   ├── textures/           # .png, .ktx2, .dds
│   ├── audio/              # .wav, .ogg
│   └── levels/             # World data, chunk presets, configs
├── shaders/                # GPU shader source & compiled binaries
│   ├── src/                # .vert, .frag, .comp, .rgen, .rchit (GLSL/HLSL)
│   └── spv/                # Compiled SPIR-V (.spv) or DXIL binaries (gitignored)
├── src/                    # C++ implementation files (.cpp)
│   ├── core/               # Engine loop, logging, memory allocators, math, job system
│   ├── platform/           # Windowing (GLFW/SDL), OS file I/O, input handling
│   ├── renderer/           # Graphics API abstraction (Vulkan/DX12), pipelines, swapchain
│   ├── world/              # Scene graph, ECS, or voxel chunk/octree management
│   ├── physics/            # Collision detection, raycasting, rigid bodies
│   └── main.cpp            # Entry point
├── include/                # Public headers (.hpp / .h) mirroring src/ (optional)
│   └── engine/             # Keeps #include <engine/renderer/device.hpp> clean
├── external/               # Third-party dependencies (git submodules or FetchContent)
│   ├── glfw/
│   ├── glm/
│   ├── vk-bootstrap/
│   └── vma/                # Vulkan Memory Allocator
├── scripts/                # Build helpers, shader compilation scripts (glslc)
├── tests/                  # Unit tests (Catch2, GoogleTest) for math/chunks
├── build/                  # Out-of-source CMake build artifacts (gitignored)
├── CMakeLists.txt          # Root build configuration
└── .gitignore

```