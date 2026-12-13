#include "ox/window.hpp"
#include "ox/app.hpp"
#include "ox/gpu/instance.hpp"

class App : public ox::App {
  public:
    App() : ox::App{"hello"}, _window{gpuInstance(), gpuDevice()} {}

  private:
    ox::Window _window;
};

int main() {
    App app{};
    app.run();
}
