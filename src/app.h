#ifndef APP_H
#define APP_H

#include <iosfwd>

#include "command_reader.h"

struct AppStreams {
    std::istream& input;
    std::ostream& output;
    std::ostream& error;
};

int run_app(int argc,
            const char* const argv[],
            AppStreams streams,
            CommandReader::Clock clock = CommandReader::Clock{});

#endif  // APP_H
