#ifndef COMMAND_BLOCK_H
#define COMMAND_BLOCK_H

#include <ctime>
#include <string>
#include <vector>

struct CommandBlock {
    std::vector<std::string> commands;
    std::time_t timestamp;
};

#endif  // COMMAND_BLOCK_H
