#ifndef WOODMETAL_COMMAND_H
#define WOODMETAL_COMMAND_H

#include <cstdint>
#include <vector>

namespace WoodMetal {

enum class CommandType {
    Clear,
    Draw,
    Dispatch
};

struct Command {
    CommandType type;
    uint32_t count;
};

class CommandBuffer {
public:
    void begin();
    void add(CommandType type, uint32_t count);
    void end();
    const std::vector<Command>& getCommands() const;

private:
    std::vector<Command> commands;
    bool recording = false;
};

}

#endif
