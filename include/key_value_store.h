#ifndef KEY_VALUE_STORE_H
#define KEY_VALUE_STORE_H
#include <list>
#include <string>
#include <unordered_map>
#include <mutex>
#include <chrono>
#include <thread>
#include <atomic>
#include <map>
#include <condition_variable>

using namespace std;
using TimePoint = chrono::steady_clock::time_point;
using ExpiryIterator = multimap<TimePoint, string>::iterator;

class KeyValueStore{
private:
    // Storage
    unordered_map<string, string> database;

    //TTL
    multimap<TimePoint, string> expirySchedule;
    unordered_map<string, ExpiryIterator> expiryLookup;

    //LRU
    list<string> usageList;
    unordered_map<string, list<string>::iterator> usageLookup;

    //Configuration
    size_t capacity;

    //Synchronization
    mutable mutex mtx;
    condition_variable cv;
    thread cleanupThread;
    atomic<bool> stopCleanup;
    
    void cleanupExpiredKeys();
    void touchKey(const string& key);
    void evictLRU();
    
public:

    void put(const string& key,const string& value,int ttlSeconds = -1);
    bool get(const string& key, string& value);
    bool erase(const string& key);
    bool exists(const string& key);
    size_t size() const;
    void clear();
    KeyValueStore(size_t capacity = 1000);
    ~KeyValueStore();
    size_t getTotalKeys() const;
    size_t getTTLKeys() const;
    size_t getCapacity() const;
    
};

#endif