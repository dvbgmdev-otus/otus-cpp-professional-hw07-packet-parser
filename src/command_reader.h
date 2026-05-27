#ifndef COMMAND_READER_H
#define COMMAND_READER_H

#include <ctime>
#include <functional>
#include <istream>
#include <string>

class CommandReader {
public:
    using CommandHandler = std::function<void(const std::string&, std::time_t)>;
    using FinishHandler = std::function<void()>;
    using Clock = std::function<std::time_t()>;

    CommandReader(std::istream& input,
                  CommandHandler command_handler,
                  FinishHandler finish_handler);

    CommandReader(std::istream& input,
                  CommandHandler command_handler,
                  FinishHandler finish_handler,
                  Clock clock);

    void read_all();

private:
    std::istream& m_input;
    CommandHandler m_command_handler;
    FinishHandler m_finish_handler;
    Clock m_clock;
};

#endif  // COMMAND_READER_H
