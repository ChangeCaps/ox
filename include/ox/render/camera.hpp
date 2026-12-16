#pragma once

#include <cmath>
#include <glm/glm.hpp>

namespace ox {
namespace render {

struct Camera {
    glm::mat4    matrix = glm::mat4{1.0f};
    std::float_t fov    = 90.0f;
    std::float_t near   = 0.01f;
    std::float_t far    = 1000.0f;
};

} // namespace render
} // namespace ox
