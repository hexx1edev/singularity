#include "engine.hpp"
#include "window/input.hpp"

namespace singularity {

Engine::Engine() : scene(), commandBuffer() {}
Engine::~Engine() {}

bool Engine::init(const WindowOptions& windowOptions, const RendererOptions& rendererOptions) {
    if (!window.init(windowOptions.title, windowOptions.width, windowOptions.height, windowOptions.fullscreen))
        return false;

    if (!input.init(window, eventBus))
        return false;

    eventBus.subscribe(this, &Engine::on_close);

    is_running = true;
    return true;
}

void Engine::update() {
    input.pre_update();

    scene.update(*this);
    do_commands();

    window.swap_buffers();
    input.update();
}

void Engine::run() {
    scene.start(*this);

    while (is_running) {
        update();
    }
}

void Engine::destroy() {
    scene.destroy(*this);
    window.destroy();
}

Scene& Engine::get_scene() {
    return scene;
}

CommandBuffer& Engine::get_command_buffer() {
    return commandBuffer;
}

EventBus& Engine::get_event_bus() {
    return eventBus;
}

Window& Engine::get_window() {
    return window;
}

Input& Engine::get_input() {
    return input;
}

void Engine::do_commands() {
    while (!commandBuffer.empty()) {
        auto command = commandBuffer.pop();
        if (!command)
            continue;

        switch (command->type) {
            case CommandType::Exit:
                is_running = false;
                break;
            case CommandType::SpawnObject: {
                auto* spawnCommand = static_cast<SpawnObjectCommand*>(command.get());
                scene.add_object(std::move(spawnCommand->object));
                break;
            }
            case CommandType::DestroyObject: {
                auto* destroyCommand = static_cast<DestroyObjectCommand*>(command.get());
                scene.destroy_object(destroyCommand->view);
                break;
            }
            default:
                break;
        }
    }
}

void Engine::on_close(const WindowCloseEvent& e) {
    if (exit_on_close) is_running = false;
}

}