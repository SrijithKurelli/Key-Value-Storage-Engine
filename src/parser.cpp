#include "parser.h"

#include <sstream>
#include <algorithm>

Command Parser::parse(const string& line){
    Command command;

    stringstream ss(line);
    string word;
    if(!(ss >> word)){
        return command;
    }

    transform(word.begin(), word.end(), word.begin(), ::tolower);

    if(word == "put")
        command.type = CommandType::PUT;

    else if(word == "get")
        command.type = CommandType::GET;

    else if(word == "erase")
        command.type = CommandType::ERASE;

    else if(word == "exists")
        command.type = CommandType::EXISTS;

    else if(word == "size")
        command.type = CommandType::SIZE;

    else if(word == "clear")
        command.type = CommandType::CLEAR;

    else if(word == "help")
        command.type = CommandType::HELP;

    else if(word == "exit")
        command.type = CommandType::EXIT;

    else if(word =="stats"){
        command.type = CommandType::STATS;
    }

    else
        command.type = CommandType::INVALID;

    while(ss >> word){
        command.arguments.push_back(word);
    }

    return command;

}