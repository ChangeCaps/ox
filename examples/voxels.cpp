#include "ox/app.hpp"
#include "ox/input.hpp"
#include "ox/render/renderer.hpp"

#include <cmath>

#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/vector_float3.hpp>
#include <random>

class App : public ox::App {
  public:
    App() :
        ox::App{"hello"},
        _window{gpuInstance(), gpuDevice()},
        _renderer{gpuDevice()},
        _scene{} {

        std::mt19937                                 engine{0};
        std::uniform_real_distribution<std::float_t> dist(-10.0, 10.0);

        for (std::uint32_t i = 0; i < 1000; i++) {
            _scene.addNode({
                .matrix = glm::translate(
                    glm::mat4{1.0},
                    glm::vec3{dist(engine), dist(engine), dist(engine)}
                ),
            });
        }
    }

    void update(float delta) override {
        moveCamera(delta);
        updateCamera();

        _renderer.render(_scene, _window);

        if (_window.shouldClose()) {
            quit();
        }

        _window.updateInput();
    }

    void moveCamera(float delta) {
        glm::vec3 movement{0.0};

        glm::vec3 forward{_scene.camera.matrix * glm::vec4{0.0, 0.0, 1.0, 0.0}};
        glm::vec3 right{_scene.camera.matrix * glm::vec4{1.0, 0.0, 0.0, 0.0}};

        glm::vec3 up{0.0, 1.0, 0.0};

        if (_window.keys().held(ox::Key::W)) {
            movement += forward;
        }

        if (_window.keys().held(ox::Key::S)) {
            movement -= forward;
        }

        if (_window.keys().held(ox::Key::D)) {
            movement += right;
        }

        if (_window.keys().held(ox::Key::A)) {
            movement -= right;
        }

        if (_window.keys().held(ox::Key::Space)) {
            movement += up;
        }

        if (_window.keys().held(ox::Key::LeftShift)) {
            movement -= up;
        }

        if (glm::length(movement) > 0.0f) {
            _cameraPosition += glm::normalize(movement) * delta * 5.0f;
        }

        if (_window.mouse().held(ox::Button::Middle)) {
            _cameraYaw += _window.mouseDelta().x * 0.001;
            _cameraPitch += _window.mouseDelta().y * 0.001;
        }
    }

    void updateCamera() {
        _scene.camera.matrix = glm::mat4{1.0f};
        _scene.camera.matrix = glm::translate(
            _scene.camera.matrix,
            _cameraPosition
        );
        _scene.camera.matrix = glm::rotate(
            _scene.camera.matrix,
            _cameraYaw,
            glm::vec3{0.0, 1.0, 0.0}
        );
        _scene.camera.matrix = glm::rotate(
            _scene.camera.matrix,
            _cameraPitch,
            glm::vec3{1.0, 0.0, 0.0}
        );
    }

  private:
    ox::Window           _window;
    ox::render::Renderer _renderer;
    ox::render::Scene    _scene;

    glm::vec3    _cameraPosition = glm::vec3{0.0, 0.0, -20.0};
    std::float_t _cameraPitch    = 0.0f;
    std::float_t _cameraYaw      = 0.0f;
};

int main() {
    App app{};
    app.run();
}
