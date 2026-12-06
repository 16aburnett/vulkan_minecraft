#pragma once

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include <string>

namespace vox {

class VoxWindow {
public:
    VoxWindow(int w, int h, const std::string& name);
    ~VoxWindow();

    // Deleted copy constructor and assignment operator to prevent copying
    VoxWindow(const VoxWindow&) = delete;
    VoxWindow& operator=(const VoxWindow&) = delete;

    bool shouldClose() { return glfwWindowShouldClose(window); }

    VkExtent2D getExtent() { return {static_cast<uint32_t>(width), static_cast<uint32_t>(height)}; }
    bool wasResized() const { return wasFrameBufferResized; }
    void resetResizeFlag() { wasFrameBufferResized = false; }
    GLFWwindow* getGLFWwindow() const { return window; }

    void createWindowSurface(VkInstance instance, VkSurfaceKHR* surface);

private:
    static void framebufferResizeCallback(GLFWwindow* window, int width, int height);
    void initWindow();

    int width;
    int height;
    bool wasFrameBufferResized = false;

    std::string windowName;
    GLFWwindow* window;
};

} // namespace vox