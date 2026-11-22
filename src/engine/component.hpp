#ifndef SINGULARITY_COMPONENT_HPP
#define SINGULARITY_COMPONENT_HPP

namespace singularity {

class Object;
class Engine;

class Component {
public:
    virtual void on_start(Engine& engine) = 0;
    virtual void on_destroy(Engine& engine) = 0;

    virtual void on_pre_update(Engine& engine) = 0;
    virtual void on_update(Engine& engine) = 0;
    virtual void on_post_update(Engine& engine) = 0;

    virtual void on_pre_render(Engine& engine) = 0;
    virtual void on_render(Engine& engine) = 0;
    virtual void on_post_render(Engine& engine) = 0;

    Object* object = nullptr;
};

}

#endif // SINGULARITY_COMPONENT_HPP