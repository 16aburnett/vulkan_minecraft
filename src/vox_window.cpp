#include "vox_window.hpp"

#include <stdexcept>

namespace vox {
    VoxWindow::VoxWindow(int w, int h, const std::string& name)
        : width(w), height(h), windowName(name) {
        initWindow();
    }

    VoxWindow::~VoxWindow() {
        if (window) {
            glfwDestroyWindow(window);
            glfwTerminate();
        }
    }

    void VoxWindow::initWindow() {
        if (!glfwInit()) {
            throw std::runtime_error("Failed to initialize GLFW");
        }

        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

        window = glfwCreateWindow(width, height, windowName.c_str(), nullptr, nullptr);
        if (!window) {
            throw std::runtime_error("Failed to create GLFW window");
        }
    }

    void VoxWindow::createWindowSurface(VkInstance instance, VkSurfaceKHR* surface) {
        if (glfwCreateWindowSurface(instance, window, nullptr, surface) != VK_SUCCESS) {
            throw std::runtime_error("Failed to create window surface");
        }
    }
}