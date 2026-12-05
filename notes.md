# Notes

Following tutorial from: https://www.youtube.com/watch?v=lr93-_cC8v4&list=PL8327DO66nu9qYVKLDmdLW_84-yE4auCR&index=2


# Planned file layout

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

# Push constants

- A way to send static data to the shader per draw call
- this is typically a very limited amount of memory (128 bytes for some GPUs) so you cannot send a whole lot
    - for sending more data, use UBOs
- But this is a very fast way to send constants to the shader/GPU

# Uniform Buffer Objects (UBOs)

a read-only GPU memory buffer used to pass global, uniform data (such as transformation matrices, camera positions, or lighting parameters) from your CPU code to your shaders.

- Fast, read-only access
- Size limits: minimum maximum size of 16KB per bound UBO (but desktop GPUs allow around 64KB)
    - small, but much larger than push constants
- Strict memory alignment: https://docs.vulkan.org/guide/latest/shader_memory_layout.html
- Cannot be bound directly, must use descriptor sets. This is to force an optimization

# Descriptor sets

Sets of buffer descriptors

```
    Descriptor  ------->  | Uniform buffers |

```

1. Descriptors point to a resource (Example: Image descriptor -> Image)
2. Group descriptors into sets to bind
3. DescriptorSetLayouts need to be provided at pipeline creation
4. Bind descriptor sets before draw call
5. Descriptor sets can only be created using a descriptor pool object

- descriptors cannot be bound individually and must be bound in a set, this is for performance reasons
- descriptors should be grouped into sets based on their binding frequency
- possible layout:
    - set 0: global UBOs - projection + view matrix UBO & point light UBO, other lights, etc
        - bind only once since it does not change depending on object
    - set 1: resources that change per object - textures 
        - bind once per object before each draw

# Billboards

A flat 2D object embedded in the 3D world that is always facing the camera.

- Health bars, player/character nameplates
- Clouds, grass, smoke, particles
- We needed to create a new render system and shaders to implement these

# Specialization Constant

- Tutorial mentioned this is a way to pass constants like MAX_NUM_POINT_LIGHTS to a shader
- this might be worth exploring

# Specular lighting

Diffuse lighting scatters light in all directions. This leads to a matte appearance.

Specular lighting (specifically Blinn-Phong Model) reflects the light more strongly in a direction opposite to the angle of incidence (opposite would be the ray of reflection). This follows a spectrum from matte diffuse materials (matte paint, chalk, plaster) to fully specular materials (mirror, still water).

For the Blinn-Phong model, the shininess is controlled by an arbitrary exponent value. There is also a color component and typically you want this to be a neutral color, but for metals like gold it makes sense to change this.

According to Gemini, Blinn Phong is not a Phyisically Based Rendering model since it can ignore the energy conservation law.

Cook-Torrance BRDF is a modern Physically based rendering model for specular lighting that uses continuous texture maps. This might be something to explore on my own if the tutorial doesnt go into it.
