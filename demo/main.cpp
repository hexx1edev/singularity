#include <engine/engine.hpp>
#include <engine/component.hpp>
#include <iostream>

struct MyEvent {
    int value;
};

class MyComponent : public singularity::Component {
public:
    singularity::Engine* engine;

    void on_start(singularity::Engine& engine) override {
        this->engine = &engine;

        std::cout << "MyComponent started on object " << object->id << std::endl;

        engine.get_event_bus().subscribe<MyEvent>(this, &MyComponent::on_event);
    }

    void on_destroy(singularity::Engine& engine) override {
        std::cout << "MyComponent destroyed on object " << object->id << std::endl;
    }

    void on_pre_update(singularity::Engine& engine) override {
        std::cout << "MyComponent pre-update on object " << object->id << std::endl;
    }

    void on_update(singularity::Engine& engine) override {
        std::cout << "MyComponent update on object " << object->id << std::endl;

        MyEvent event{42};
        engine.get_event_bus().post(event);
    }

    void on_post_update(singularity::Engine& engine) override {
        std::cout << "MyComponent post-update on object " << object->id << std::endl;
    }

    void on_pre_render(singularity::Engine& engine) override {
        std::cout << "MyComponent pre-render on object " << object->id << std::endl;
    }

    void on_render(singularity::Engine& engine) override {
        std::cout << "MyComponent render on object " << object->id << std::endl;
    }

    void on_post_render(singularity::Engine& engine) override {
        std::cout << "MyComponent post-render on object " << object->id << std::endl;
    }

    void on_event(const MyEvent& event) {
        std::cout << "value: " << event.value << std::endl;

        engine->get_command_buffer().push(std::make_unique<singularity::ExitCommand>());
    }
}; 

int main() {
    singularity::Engine engine;

    engine.init(singularity::WindowOptions {}, singularity::RendererOptions {});

    auto obj = std::make_unique<singularity::Object>();
    auto comp =obj->add_component<MyComponent>();

    engine.get_scene().add_object(std::move(obj));

    engine.run();

    engine.destroy();

    return 0;
}