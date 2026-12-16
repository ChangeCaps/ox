#include "ox/app.hpp"
#include "ox/window.hpp"

#include <chrono>
#include <cmath>

namespace ox {

App::App(const char *name) : _gpuInstance{name}, _gpuDevice{_gpuInstance} {}

App::~App() {}

void App::run() {
    _startTime     = std::chrono::steady_clock::now();
    _previousFrame = _startTime;
    _isRunning     = true;

    while (_isRunning) {
        auto now   = std::chrono::steady_clock::now();
        auto delta = std::chrono::duration<std::float_t>(now - _previousFrame);
        _previousFrame = now;

        Window::pollEvents();
        update(delta.count());
    }
}

void App::quit() { _isRunning = false; }

} // namespace ox
