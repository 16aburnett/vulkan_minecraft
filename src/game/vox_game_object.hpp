#pragma once

#include "../engine/vox_model.hpp"
#include "../engine/vox_texture.hpp"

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

struct PointLightComponent {
    float intensity{1.0f};
};

class VoxGameObject {
public:
    using id_t = unsigned int;
    using Map = std::unordered_map<id_t, VoxGameObject>;

    static VoxGameObject createGameObject() {
        static id_t currentId = 0;
        return VoxGameObject{currentId++};
    }

    static VoxGameObject createPointLight(float intensity = 10.f, float radius = 0.1f, glm::vec3 color = glm::vec3(1.0f));

    VoxGameObject(const VoxGameObject&) = delete;
    VoxGameObject& operator=(const VoxGameObject&) = delete;
    VoxGameObject(VoxGameObject&&) = default;
    VoxGameObject& operator=(VoxGameObject&&) = default;

    id_t getId() const { return id; }

    glm::vec3 color;
    TransformComponent transform{};

    // Optional components (not all game objects will have these)
    std::shared_ptr<VoxModel> model;
    // Regular pointer since the texture is managed elsewhere (e.g., in a texture cache)
    VoxTexture* texture = nullptr;
    // Using pointer to nullptr to signify this instance is not a point light
    std::unique_ptr<PointLightComponent> pointLightComponent = nullptr;

private:
    VoxGameObject(id_t id) : id{id} {}
    id_t id;
};

} // namespace vox