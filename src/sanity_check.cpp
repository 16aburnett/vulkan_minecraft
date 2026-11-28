// Environment sanity check — confirms GLFW windowing, GLM math, and the
// Vulkan instance/driver/device detection all work together before diving
// into the real tutorial-driven renderer code.
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <cstdint>
#include <cstring>
#include <iostream>
#include <vector>

int main ()
{
    // ---- GLFW + window ----
    if (!glfwInit ())
    {
        std::cerr << "Failed to initialize GLFW\n";
        return 1;
    }
    if (!glfwVulkanSupported ())
    {
        std::cerr << "GLFW reports Vulkan is NOT supported on this system\n";
        glfwTerminate ();
        return 1;
    }

    glfwWindowHint (GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint (GLFW_RESIZABLE, GLFW_FALSE);
    GLFWwindow* window = glfwCreateWindow (
        640, 480, "cpp_minecraft - sanity check", nullptr, nullptr);
    if (!window)
    {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate ();
        return 1;
    }

    // ---- GLM quick check ----
    glm::vec3 v (1.0f, 2.0f, 3.0f);
    std::cout << "GLM OK - test vec3 length: " << glm::length (v) << "\n";

    // ---- Vulkan instance ----
    uint32_t glfwExtensionCount = 0;
    const char** glfwExtensions =
        glfwGetRequiredInstanceExtensions (&glfwExtensionCount);

    VkApplicationInfo appInfo {};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName = "cpp_minecraft sanity check";
    appInfo.applicationVersion = VK_MAKE_VERSION (0, 1, 0);
    appInfo.pEngineName = "No Engine";
    appInfo.engineVersion = VK_MAKE_VERSION (0, 1, 0);
    appInfo.apiVersion = VK_API_VERSION_1_3;

    VkInstanceCreateInfo createInfo {};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &appInfo;
    createInfo.enabledExtensionCount = glfwExtensionCount;
    createInfo.ppEnabledExtensionNames = glfwExtensions;
    createInfo.enabledLayerCount = 0;

    VkInstance instance;
    VkResult result = vkCreateInstance (&createInfo, nullptr, &instance);
    if (result != VK_SUCCESS)
    {
        std::cerr << "vkCreateInstance failed with code " << result << "\n";
        glfwDestroyWindow (window);
        glfwTerminate ();
        return 1;
    }
    std::cout << "Vulkan instance created successfully\n";

    // ---- Enumerate physical devices (this is where you'll see your RTX GPU) ----
    uint32_t deviceCount = 0;
    vkEnumeratePhysicalDevices (instance, &deviceCount, nullptr);
    if (deviceCount == 0)
    {
        std::cerr << "No Vulkan-capable GPUs found!\n";
    }
    else
    {
        std::vector<VkPhysicalDevice> devices (deviceCount);
        vkEnumeratePhysicalDevices (instance, &deviceCount, devices.data ());
        std::cout << "Found " << deviceCount << " Vulkan-capable device(s):\n";
        for (const auto& device : devices)
        {
            VkPhysicalDeviceProperties props;
            vkGetPhysicalDeviceProperties (device, &props);
            std::cout << "  - " << props.deviceName
                       << " (driver API version "
                       << VK_API_VERSION_MAJOR (props.apiVersion) << "."
                       << VK_API_VERSION_MINOR (props.apiVersion) << "."
                       << VK_API_VERSION_PATCH (props.apiVersion) << ")\n";
        }
    }

    // ---- Cleanup ----
    vkDestroyInstance (instance, nullptr);
    glfwDestroyWindow (window);
    glfwTerminate ();

    std::cout << "\nAll systems go - window, GLM, and Vulkan all working.\n";
    return 0;
}
