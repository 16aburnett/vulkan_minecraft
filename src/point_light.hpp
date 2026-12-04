#pragma once

#include <glm/gtc/matrix_transform.hpp>

namespace vox {

class PointLight {
public:
    glm::vec4 position; // w is unused, using vec4 for alignment
    glm::vec4 color;    // w is intensity
};

} // namespace vox
