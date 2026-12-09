#ifndef SINGULARITY_RENDERER_HPP
#define SINGULARITY_RENDERER_HPP

#include <window/window.hpp>
#include <render/vulkan/vkrenderer.hpp>

namespace singularity {

enum class RendererType {
    Vulkan
};

class Renderer {
public:
    Renderer(RendererType type = RendererType::Vulkan);
    ~Renderer();

    bool init(Window* window);
    void destroy();

private:
    RendererType type;
    Window* window;

    VkRenderer vk;
};

}

#endif // SINGULARITY_RENDERER_HPP