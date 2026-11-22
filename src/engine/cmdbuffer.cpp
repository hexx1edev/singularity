#include "cmdbuffer.hpp"

namespace singularity {

void CommandBuffer::push(std::unique_ptr<Command> command) {
    commands.push(std::move(command));
}

bool CommandBuffer::empty() const {
    return commands.empty();
}

std::unique_ptr<Command> CommandBuffer::pop() {
    if (commands.empty())
        return nullptr;

    std::unique_ptr<Command> command = std::move(commands.front());
    commands.pop();
    return command;
}

}