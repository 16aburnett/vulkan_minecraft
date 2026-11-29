cmake_minimum_required(VERSION 3.20)
project(cpp_minecraft LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Vulkan REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)

# ---- Sanity check ----

add_executable(sanity_check src/sanity_check.cpp)
target_link_libraries(sanity_check PRIVATE Vulkan::Vulkan glfw glm::glm)

# ---- First app ----

add_executable(first_app
    src/main.cpp
    src/first_app.cpp
    src/vox_window.cpp
    src/vox_pipeline.cpp
    src/vox_device.cpp
    src/vox_swap_chain.cpp
    src/vox_model.cpp
    src/vox_renderer.cpp
    src/simple_render_system.cpp
    src/vox_camera.cpp
    src/keyboard_movement_controller.cpp
)
target_link_libraries(first_app PRIVATE Vulkan::Vulkan glfw glm::glm)

# ---- Shader compilation (GLSL -> SPIR-V) ----
# find_package(Vulkan) locates glslc for us; Vulkan_GLSLC_EXECUTABLE is set
# by CMake's bundled FindVulkan module.
if (NOT Vulkan_GLSLC_EXECUTABLE)
    message(FATAL_ERROR "glslc not found - is the Vulkan SDK installed and on PATH?")
endif ()

file(GLOB SHADER_SOURCES
    "${CMAKE_SOURCE_DIR}/shaders/*.vert"
    "${CMAKE_SOURCE_DIR}/shaders/*.frag"
)

set(SPIRV_BINARY_FILES)
foreach (SHADER ${SHADER_SOURCES})
    get_filename_component(SHADER_NAME ${SHADER} NAME)
    set(SPIRV "${CMAKE_SOURCE_DIR}/shaders/${SHADER_NAME}.spv")
    add_custom_command(
        OUTPUT ${SPIRV}
        COMMAND ${Vulkan_GLSLC_EXECUTABLE} ${SHADER} -o ${SPIRV}
        DEPENDS ${SHADER}
        COMMENT "Compiling shader ${SHADER_NAME}"
        VERBATIM
    )
    list(APPEND SPIRV_BINARY_FILES ${SPIRV})
endforeach ()

add_custom_target(shaders DEPENDS ${SPIRV_BINARY_FILES})
add_dependencies(first_app shaders)
