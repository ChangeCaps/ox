#pragma once

#include "ox/render/camera.hpp"

#include <cstdint>
#include <glm/glm.hpp>
#include <unordered_map>

namespace ox {
namespace render {

struct Node {
    glm::mat4 matrix;
};

class NodeId {
  private:
    friend class Scene;

    NodeId(std::uint32_t id) : _id{id} {}

    std::uint32_t _id;
};

class Scene {
  public:
    Scene();

    Camera camera;

    NodeId addNode(Node node);
    Node  *getNode(NodeId id);

    const std::unordered_map<std::uint32_t, Node> &nodes() const {
        return _nodes;
    }

  private:
    std::uint32_t _nextNodId;

    std::unordered_map<std::uint32_t, Node> _nodes;
};

} // namespace render
} // namespace ox
