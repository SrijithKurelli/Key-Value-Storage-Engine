#include <iostream>
#include <thread>
#include <vector>
#include <chrono>

#include "parser.h"
#include "executor.h"

using namespace std;

void runStressTest();

// Developer utility:
// Call runStressTest() from main() to validate concurrent operations.

void runStressTest(){
    KeyValueStore store;

    const int NUM_THREADS = 8;
    const int OPERATIONS = 10000;

    auto worker = [&](int id){
        for(int i = 0; i < OPERATIONS; i++){
            int operation = (id + i) % 4;

            string key = "key" + to_string(i % 100);
            string value = "value" + to_string(id * OPERATIONS + i);

            switch(operation){
                case 0:
                    store.put(key, value);
                    break;

                case 1:
                {
                    string result;
                    store.get(key, result);
                    break;
                }

                case 2:
                    store.exists(key);
                    break;

                case 3:
                    store.erase(key);
                    break;
            }
        }
    };

    auto start = chrono::steady_clock::now();

    vector<thread> threads;

    for(int i = 0; i < NUM_THREADS; i++){
        threads.emplace_back(worker, i);
    }

    for(thread &t : threads){
        t.join();
    }

    auto end = chrono::steady_clock::now();

    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);

    cout << "\n========== Concurrent Stress Test ==========\n\n";

    cout << "Threads            : " << NUM_THREADS << endl;
    cout << "Operations/Thread  : " << OPERATIONS << endl;
    cout << "Total Operations   : " << NUM_THREADS * OPERATIONS << endl;

    cout << "Execution Time     : " << duration.count() << " ms" << endl;

    cout << "Final Keys         : " << store.size() << endl;

    if(store.size() <= store.getCapacity()){
        cout << "Status             : PASSED" << endl;
    }
    else{
        cout << "Status             : FAILED" << endl;
    }

    cout << "\n============================================\n";
}
int main(){
    Parser parser;
    Executor executor;

    string input;

    cout << "=========================================\n";
    cout << "      Key Value Storage Engine\n";
    cout << "=========================================\n";
    cout << "Type 'help' to see available commands.\n\n";

    while(true)
    {
        cout << "KV > ";

        getline(cin, input);

        // Ignore empty lines
        if(input.empty())
        {
            continue;
        }

        Command command = parser.parse(input);

        if(!executor.execute(command))
        {
            break;
        }
    }

    cout << "\nShutting down Key Value Storage Engine...\n";
    cout << "Goodbye!\n";

    return 0;
}