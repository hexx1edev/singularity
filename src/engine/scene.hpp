#ifndef SINGULARITY_SCENE_HPP
#define SINGULARITY_SCENE_HPP

#include <engine/object.hpp>
#include <unordered_map>
#include <vector>

namespace singularity {

class Engine;

class Scene {
public:
    Scene();
    ~Scene();

    void add_object(std::unique_ptr<Object> object);
    std::shared_ptr<Object> get_object(ObjectView id);
    void destroy_object(ObjectView id);

    void start(Engine& engine);
    void destroy(Engine& engine);

    void update(Engine& engine);

private:
    ObjectId next_id = 1;
    std::vector<ObjectId> holes;

    ObjectId get_next_id();
    void destroy_id(ObjectId id);

    std::unordered_map<ObjectId, std::unique_ptr<Object>> objects;
};

}

#endif // SINGULARITY_SCENE_HPP