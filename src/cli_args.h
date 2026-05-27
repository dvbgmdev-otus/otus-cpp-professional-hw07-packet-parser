#ifndef CLI_ARGS_H
#define CLI_ARGS_H

#include <cstddef>
#include <string>

struct CliArgsParseResult {
    bool success = false;
    std::size_t block_size = 0;
    std::string error;
};

CliArgsParseResult parse_cli_args(int argc, const char* const argv[]);

#endif  // CLI_ARGS_H
