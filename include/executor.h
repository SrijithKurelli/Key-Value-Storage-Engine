#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "command.h"
#include "key_value_store.h"

using namespace std;

class Executor{
private:
    KeyValueStore store;

    bool handlePut(const Command& command);

    bool handleGet(const Command& command);

    bool handleErase(const Command& command);

    bool handleExists(const Command& command);

    bool handleSize();

    bool handleClear();

    bool handleHelp();

    bool handleExit();

    bool handleStats();

public:
    Executor();
    bool execute(const Command& command);
};

#endif