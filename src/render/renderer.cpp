#include "renderer.hpp"

namespace singularity {

Renderer::Renderer(RendererType type) : type(type) {}
Renderer::~Renderer() {}

bool Renderer::init(Window* window) {
    this->window = window;

    if (type == RendererType::Vulkan) {
        return vk.init(window);
    }

    return true;
}

void Renderer::destroy() {
    if (type == RendererType::Vulkan) {
        vk.destroy();
    }
}

}