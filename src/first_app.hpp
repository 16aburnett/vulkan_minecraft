#pragma once

#include "vox_window.hpp"
#include "vox_device.hpp"
#include "vox_game_object.hpp"
#include "vox_renderer.hpp"

#include <vector>

namespace vox {

class FirstApp {
public:
    static constexpr int WIDTH = 800;
    static constexpr int HEIGHT = 600;

    FirstApp();
    ~FirstApp();

    FirstApp(const FirstApp &) = delete;
    FirstApp &operator=(const FirstApp &) = delete;

    void run();

private:
    void loadGameObjects();

    VoxWindow window{WIDTH, HEIGHT, "Vox Window"};
    VoxDevice device{window};
    VoxRenderer renderer{window, device};
    std::vector<VoxGameObject> gameObjects;
};

} // namespace vox