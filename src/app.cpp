#include "ox/app.hpp"
#include "ox/window.hpp"

namespace ox {

App::App(const char *name) : _gpuInstance{name}, _gpuDevice{_gpuInstance} {}

App::~App() {}

void App::run() {
    _isRunning = true;

    while (_isRunning) {
        Window::pollEvents();
    }
}

void App::quit() { _isRunning = false; }

} // namespace ox
