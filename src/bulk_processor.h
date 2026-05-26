#ifndef BULK_PROCESSOR_H
#define BULK_PROCESSOR_H

#include "command_block.h"

#include <cstddef>
#include <ctime>
#include <functional>
#include <string>

class BulkProcessor {
public:
    using CommandBlockHandler = std::function<void(const CommandBlock&)>;

    BulkProcessor(std::size_t block_size, CommandBlockHandler command_block_handler);

    void process_command(const std::string& command, std::time_t received_at);
    void finish();

private:
    bool is_dynamic_block_active() const;
    void append_command_to_current_block(const std::string& command,
                                         std::time_t received_at);
    void flush_current_block();
    void reset_current_block();

    std::size_t m_block_size;
    CommandBlockHandler m_handler;
    CommandBlock m_block;
    std::size_t m_dynamic_depth;
};

#endif  // BULK_PROCESSOR_H
