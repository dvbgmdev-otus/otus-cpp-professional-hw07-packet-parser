#ifndef BULK_WRITER_H
#define BULK_WRITER_H

#include <ostream>

#include "command_block.h"

class ConsoleBulkWriter {
public:
    explicit ConsoleBulkWriter(std::ostream& output);

    void write(const CommandBlock& block);

private:
    std::ostream& m_output;
};

class FileBulkWriter {
public:
    void write(const CommandBlock& block);
};

#endif  // BULK_WRITER_H
