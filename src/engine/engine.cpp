#include "engine.hpp"

namespace singularity {

Engine::Engine() : scene(), commandBuffer() {}
Engine::~Engine() {}

bool Engine::init(const WindowOptions& windowOptions, const RendererOptions& rendererOptions) {
    is_running = true;
    return true;
}

void Engine::update() {
    scene.update(*this);
    do_commands();
}

void Engine::run() {
    scene.start(*this);

    while (is_running) {
        update();
    }

    scene.destroy(*this);
}

void Engine::destroy() {
    // Cleanup resources here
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

void Engine::exit() {
    is_running = false;
}

void Engine::do_commands() {
    while (!commandBuffer.empty()) {
        auto command = commandBuffer.pop();
        if (!command)
            continue;

        switch (command->type) {
            case CommandType::Exit:
                exit();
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

}