#include <util/logger.hpp>
#include <window/window.hpp>
#include <render/renderer.hpp>

using namespace singularity;

int main() {
    Window window;
    Renderer render;

    if (!window.init("Demo", 1280, 720, false))
        return 1;

    if (!Window::is_vk_supported()) {
        Log::error() << "Vulkan is not supported!";
        return 1;
    }

    if (!render.init(&window))
        return 1;

    render.destroy();
    window.destroy();

    return 0;
}