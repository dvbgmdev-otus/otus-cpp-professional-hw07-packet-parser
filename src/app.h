#ifndef APP_H
#define APP_H

#include <iosfwd>

#include "command_reader.h"

int run_app(int argc,
            const char* const argv[],
            std::istream& input,
            std::ostream& output,
            std::ostream& error,
            CommandReader::Clock clock = CommandReader::Clock{});

#endif  // APP_H
