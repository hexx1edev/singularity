#include "scene.hpp"

namespace singularity {

Scene::Scene() {}
Scene::~Scene() {}

void Scene::add_object(std::unique_ptr<Object> object) {
    ObjectId id = get_next_id();
    object->id = id;
    objects[id] = std::move(object);
}

std::shared_ptr<Object> Scene::get_object(ObjectView id) {
    if (!objects.contains(id.id))
        return nullptr;

    return std::shared_ptr<Object>(objects[id.id].get(), [](Object*) {});
}

void Scene::destroy_object(ObjectView id) {
    if (objects.contains(id.id))
        objects.erase(id.id);
}

void Scene::start(Engine& engine) {
    for (auto& [id, object] : objects) {
        object->on_start(engine);
    }
}

void Scene::destroy(Engine& engine) {
    for (auto& [id, object] : objects) {
        object->on_destroy(engine);
    }
}

void Scene::update(Engine& engine) {
    for (auto& [id, object] : objects) {
        object->on_pre_update(engine);
    }

    for (auto& [id, object] : objects) {
        object->on_update(engine);
    }

    for (auto& [id, object] : objects) {
        object->on_post_update(engine);
    }

    for (auto& [id, object] : objects) {
        object->on_pre_render(engine);
    }

    for (auto& [id, object] : objects) {
        object->on_render(engine);
    }

    for (auto& [id, object] : objects) {
        object->on_post_render(engine);
    }
}

ObjectId Scene::get_next_id() {
    if (!holes.empty()) {
        ObjectId id = holes.back();
        holes.pop_back();
        return id;
    }
    return next_id++;
}

void Scene::destroy_id(ObjectId id) {
    holes.push_back(id);
}

}