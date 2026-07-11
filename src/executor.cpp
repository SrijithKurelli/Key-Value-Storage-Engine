#include <iostream>
#include <iomanip>
#include "executor.h"

using namespace std;

bool Executor::execute(const Command& command){
    switch(command.type){
        case CommandType::PUT:
            return handlePut(command);

        case CommandType::GET:
            return handleGet(command);

        case CommandType::ERASE:
            return handleErase(command);

        case CommandType::EXISTS:
            return handleExists(command);

        case CommandType::SIZE:
            return handleSize();

        case CommandType::CLEAR:
            return handleClear();

        case CommandType::HELP:
            return handleHelp();

        case CommandType::EXIT:
            return handleExit();

        case CommandType::STATS:
            return handleStats();

        default:
            cout << "Invalid command.\n";
            return true;
    }
}

bool Executor::handlePut(const Command& command){
    if(command.arguments.size() != 2 &&command.arguments.size() != 3){
        cout << "Usage: put <key> <value> [ttl_seconds]\n";
        return true;
    }

    if(command.arguments.size() == 2){
        store.put(command.arguments[0],command.arguments[1]);
    }
    else{
        try{
            int ttl = stoi(command.arguments[2]);

            if(ttl <= 0){
                cout << "TTL must be greater than 0.\n";
                return true;
            }

            store.put(command.arguments[0],
                      command.arguments[1],
                      ttl);
        }
        catch(...){
            cout << "Invalid TTL value.\n";
            return true;
        }
    }

    cout << "Stored successfully.\n";
    return true;
}

bool Executor::handleGet(const Command& command){
    if(command.arguments.size() != 1){
        cout << "Usage: get <key>\n";
        return true;
    }

    string value;

    if(store.get(command.arguments[0], value)){
        cout << value << endl;
    }
    else{
        cout << "Key not found.\n";
    }

    return true;
}

bool Executor::handleErase(const Command& command){
    if(command.arguments.size() != 1){
        cout << "Usage: erase <key>\n";
        return true;
    }

    if(store.erase(command.arguments[0])){
        cout << "Deleted successfully.\n";
    }
    else{
        cout << "Key not found.\n";
    }

    return true;
}

bool Executor::handleExists(const Command& command){
    if(command.arguments.size() != 1){
        cout << "Usage: exists <key>\n";
        return true;
    }

    cout << (store.exists(command.arguments[0]) ? "Yes" : "No") << endl;

    return true;
}

bool Executor::handleSize(){
    cout << store.size() << endl;

    return true;
}

bool Executor::handleClear(){
    store.clear();

    cout << "Database cleared.\n";

    return true;
}

bool Executor::handleHelp(){
    cout << "========== Available Commands ==========\n\n";

    cout << "put <key> <value> [ttl_seconds]  - Insert or update a key\n";
    cout << "get <key>                        - Retrieve the value of a key\n";
    cout << "erase <key>                      - Delete a key\n";
    cout << "exists <key>                     - Check if a key exists\n";
    cout << "size                             - Display the number of keys\n";
    cout << "clear                            - Remove all keys\n";
    cout << "stats                            - Display storage engine statistics\n";
    cout << "help                             - Show available commands\n";
    cout << "exit                             - Exit the application\n";

    cout << "\n========================================\n";

    return true;
}

bool Executor::handleExit(){
    return false;
}

Executor::Executor() : store(1000){
}

bool Executor::handleStats(){
    size_t totalKeys = store.getTotalKeys();

    size_t ttlKeys = store.getTTLKeys();

    size_t capacity = store.getCapacity();

    double usage =(static_cast<double>(totalKeys) / capacity) * 100.0;

    cout << "\n========== Storage Engine Statistics ==========\n\n";

    cout << "Total Keys      : " << totalKeys << endl;

    cout << "TTL Protected   : " << ttlKeys << endl;

    cout << "LRU Capacity    : " << capacity << endl;

    cout << fixed << setprecision(1);

    cout << "Current Usage   : " << usage << "%" << endl;

    cout << "\n===============================================\n";

    return true;
}