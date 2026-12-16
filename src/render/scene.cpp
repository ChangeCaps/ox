#include "ox/render/scene.hpp"

namespace ox {
namespace render {

Scene::Scene() {}

NodeId Scene::addNode(Node node) {
    std::uint32_t id = _nextNodId++;
    _nodes.emplace(id, node);
    return NodeId{id};
}

Node *Scene::getNode(NodeId id) {
    auto it = _nodes.find(id._id);

    if (it != _nodes.end()) {
        return &it->second;
    } else {
        return nullptr;
    }
}

} // namespace render
} // namespace ox
