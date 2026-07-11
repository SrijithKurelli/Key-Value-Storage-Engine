#ifndef PARSER_H
#define PARSER_H

#include <string>
#include "command.h"

using namespace std;

class Parser{
public:
    Command parse(const string& line);
};

#endif