#ifndef SINGULARITY_CMDBUFFER_HPP
#define SINGULARITY_CMDBUFFER_HPP

#include <engine/object.hpp>
#include <memory>
#include <queue>

namespace singularity {

enum class CommandType {
    Exit,
    SpawnObject,
    DestroyObject
};

struct Command {
    CommandType type;
};

struct ExitCommand : public Command {
    CommandType type = CommandType::Exit;
};

struct SpawnObjectCommand : public Command {
    CommandType type = CommandType::SpawnObject;
    std::unique_ptr<Object> object;

    explicit SpawnObjectCommand(std::unique_ptr<Object> obj)
        : Command(CommandType::SpawnObject), object(std::move(obj)) {}
};

struct DestroyObjectCommand : public Command {
    CommandType type = CommandType::DestroyObject;
    ObjectView view;
};

class CommandBuffer {
public:
    void push(std::unique_ptr<Command> command);

    bool empty() const;

    std::unique_ptr<Command> pop();

private:
    std::queue<std::unique_ptr<Command>> commands;
};

}

#endif // SINGULARITY_CMDBUFFER_HPP