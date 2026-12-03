#pragma once

#include "vox_model.hpp"

#include <glm/gtc/matrix_transform.hpp>

#include <memory>
#include <unordered_map>

namespace vox {

struct TransformComponent {
    glm::vec3 translation{};
    glm::vec3 scale{1.0f, 1.0f, 1.0f};
    glm::vec3 rotation{0.0f, 0.0f, 0.0f};
    glm::mat4 mat4();
    glm::mat3 normalMatrix();
};

class VoxGameObject {
public:
    using id_t = unsigned int;
    using Map = std::unordered_map<id_t, VoxGameObject>;

    static VoxGameObject createGameObject() {
        static id_t currentId = 0;
        return VoxGameObject{currentId++};
    }

    VoxGameObject(const VoxGameObject&) = delete;
    VoxGameObject& operator=(const VoxGameObject&) = delete;
    VoxGameObject(VoxGameObject&&) = default;
    VoxGameObject& operator=(VoxGameObject&&) = default;

    id_t getId() const { return id; }

    std::shared_ptr<VoxModel> model;
    glm::vec3 color;
    TransformComponent transform{};

private:
    VoxGameObject(id_t id) : id{id} {}
    id_t id;
};

} // namespace vox