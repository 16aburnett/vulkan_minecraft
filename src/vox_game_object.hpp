#pragma once

#include "vox_model.hpp"

#include <memory>

namespace vox {

struct Transform2dComponent {
    glm::vec2 translation{};
    glm::vec2 scale{1.0f, 1.0f};
    float rotation{0.0f};
    glm::mat2 mat2() { 
        float s = glm::sin(rotation);
        float c = glm::cos(rotation);
        // NOTEL: GLM Matrices are column-major, so the order of elements is transposed compared to row-major matrices.
        glm::mat2 rotationMatrix{{c, s}, {-s, c}};
        glm::mat2 scaleMatrix{{scale.x, 0.0f}, {0.0f, scale.y}};
        return rotationMatrix * scaleMatrix;
     }
};

class VoxGameObject {
public:
    using id_t = unsigned int;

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
    Transform2dComponent transform2d{};

private:
    VoxGameObject(id_t id) : id{id} {}
    id_t id;
};

} // namespace vox