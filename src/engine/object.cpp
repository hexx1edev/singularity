#include "object.hpp"

namespace singularity {

Object::Object(ObjectId id) : id(id) {}
Object::Object() : id(0) {}

Object::~Object() {}

void Object::on_start(Engine& engine) {
    for (auto& [id, component] : components) {
        component->on_start(engine);
    }
}

void Object::on_destroy(Engine& engine) {
    for (auto& [id, component] : components) {
        component->on_destroy(engine);
    }
}

void Object::on_pre_update(Engine& engine) {
    for (auto& [id, component] : components) {
        component->on_pre_update(engine);
    }
}

void Object::on_update(Engine& engine) {
    for (auto& [id, component] : components) {
        component->on_update(engine);
    }
}

void Object::on_post_update(Engine& engine) {
    for (auto& [id, component] : components) {
        component->on_post_update(engine);
    }
}

void Object::on_pre_render(Engine& engine) {
    for (auto& [id, component] : components) {
        component->on_pre_render(engine);
    }
}

void Object::on_render(Engine& engine) {
    for (auto& [id, component] : components) {
        component->on_render(engine);
    }
}

void Object::on_post_render(Engine& engine) {
    for (auto& [id, component] : components) {
        component->on_post_render(engine);
    }
}

ObjectView::ObjectView(ObjectId id) : id(id) {}
ObjectView::ObjectView(const Object& object) : id(object.id) {}
ObjectView::~ObjectView() = default;

bool operator==(const ObjectView& lhs, const ObjectView& rhs) {
    return lhs.id == rhs.id;
}

}