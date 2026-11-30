#ifndef SINGULARITY_ENGINE_HPP
#define SINGULARITY_ENGINE_HPP

#include <engine/scene.hpp>
#include <engine/cmdbuffer.hpp>
#include <event/eventbus.hpp>
#include <window/window.hpp>
#include <window/input.hpp>
#include <window/events.hpp>

namespace singularity {

struct WindowOptions {
    int width = 1280;
    int height = 720;
    const char* title = "Singularity Engine";
    bool fullscreen = false;
};

enum class RendererType {
    OpenGL,
    Vulkan
};

struct RendererOptions {
    RendererType type = RendererType::Vulkan;
};

class Engine {
public:
    Engine();
    ~Engine();

    bool init(const WindowOptions& windowOptions, const RendererOptions& rendererOptions);

    void update();
    void run();

    void destroy();

    Scene& get_scene();
    CommandBuffer& get_command_buffer();
    EventBus& get_event_bus();
    Window& get_window();
    Input& get_input();

    bool is_running = false;
    bool exit_on_close = true;

private:
    void do_commands();

    void on_close(const WindowCloseEvent& e);

    Scene scene;
    CommandBuffer commandBuffer;
    EventBus eventBus;
    Window window;
    Input input;
};

}

#endif // SINGULARITY_ENGINE_HPP