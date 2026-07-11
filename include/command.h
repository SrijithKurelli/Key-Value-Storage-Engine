#ifndef COMMAND_H
#define COMMAND_H

#include <string>
#include <vector>
using namespace std;

enum class CommandType{
    PUT,
    GET,
    ERASE,
    EXISTS,
    SIZE,
    CLEAR,
    HELP,
    EXIT,
    STATS,
    INVALID
};
struct Command{
    CommandType type = CommandType::INVALID;
    vector<string> arguments;
};


#endif