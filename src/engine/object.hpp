#ifndef SINGULARITY_OBJECT_HPP
#define SINGULARITY_OBJECT_HPP

#include <memory>
#include <engine/component.hpp>
#include <rtti/typeid.hpp>
#include <unordered_map>

namespace singularity {

using ObjectId = unsigned long long;

template <typename T>
concept IsComponent = std::derived_from<T, Component>;

class Object {
public:
    Object(ObjectId id);
    Object();
    ~Object();

    // Use move semantics to avoid copying
    Object(Object&&) noexcept = default;
    Object& operator=(Object&&) noexcept = default;
    Object(const Object&) = delete;
    Object& operator=(const Object&) = delete;

    ObjectId id;

    template<IsComponent Comp>
    Comp* add_component() {
        TypeId id = get_type_id<Comp>();

        if (components.contains(id))
            return nullptr;
        
        auto comp = std::make_unique<Comp>();
        Comp* ptr = comp.get();
        components[id] = std::move(comp);

        ptr->object = this;

        return ptr;
    }

    template<IsComponent Comp>
    Comp* get_component() {
        TypeId id = get_type_id<Comp>();

        if (!components.contains(id))
            return nullptr;

        return components[id].get();
    }

    template<IsComponent Comp>
    void remove_component() {
        TypeId id = get_type_id<Comp>();

        if (components.contains(id))
            components.erase(id);
    }

    void on_start(Engine& engine);
    void on_destroy(Engine& engine);
    void on_pre_update(Engine& engine);
    void on_update(Engine& engine);
    void on_post_update(Engine& engine);
    void on_pre_render(Engine& engine);
    void on_render(Engine& engine);
    void on_post_render(Engine& engine);

private:
    std::unordered_map<TypeId, std::unique_ptr<Component>> components;
};

class ObjectView {
public:
    ObjectView(ObjectId id);
    ObjectView(const Object& obj);
    ~ObjectView();

    ObjectId id;
};

}

#endif // SINGULARITY_OBJECT_HPP