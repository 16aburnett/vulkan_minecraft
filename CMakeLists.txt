cmake_minimum_required(VERSION 3.20)
project(cpp_minecraft LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---- Dependencies ----

find_package(Vulkan REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)

# Tinyobjloader
add_library(tinyobjloader INTERFACE)
# SYSTEM marks this as a system include dir (-isystem instead of -I), which
# suppresses compiler warnings originating from this third-party header while
# still warning normally on our own code that includes it.
target_include_directories(tinyobjloader SYSTEM INTERFACE "${CMAKE_SOURCE_DIR}/external/tinyobjloader")

# ---- Main source code ----

file(GLOB_RECURSE SOURCES ${PROJECT_SOURCE_DIR}/src/*.cpp)
add_executable(first_app ${SOURCES})
target_link_libraries(first_app PRIVATE Vulkan::Vulkan glfw glm::glm tinyobjloader)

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
