#include "key_value_store.h"
#include <thread>
#include <chrono>
using namespace std;

void KeyValueStore::put(const string& key,const string& value,int ttlSeconds){
    lock_guard<mutex> lock(mtx);

    database[key] = value;
    touchKey(key);

    // Remove old TTL if one exists
    auto oldTTL = expiryLookup.find(key);

    if(oldTTL != expiryLookup.end()){
        expirySchedule.erase(oldTTL->second);
        expiryLookup.erase(oldTTL);
    }

    // Add new TTL if requested
    if(ttlSeconds != -1){
        TimePoint expiryTime = chrono::steady_clock::now() + chrono::seconds(ttlSeconds);

        ExpiryIterator it =expirySchedule.insert({expiryTime, key});

        expiryLookup[key] = it;

        cv.notify_one();
    }

    if(database.size() > capacity){
        evictLRU();
    }
}
bool KeyValueStore::exists(const string& key){
    lock_guard<mutex> lock(mtx);
    auto it = database.find(key);

    if(it == database.end()){
        return false;
    }

    touchKey(key);

    return true;
}

size_t KeyValueStore::size() const{
    lock_guard<mutex> lock(mtx);
    return database.size();
}

void KeyValueStore::clear(){
    lock_guard<mutex> lock(mtx);

    database.clear();
    expirySchedule.clear();
    expiryLookup.clear();
    usageList.clear();
    usageLookup.clear();
}

bool KeyValueStore::get(const string& key, string& value){
    lock_guard<mutex> lock(mtx);
    auto it = database.find(key);

    if(it == database.end()){
        return false;
    }

    touchKey(key);
    value = it->second;
    return true;
}

bool KeyValueStore::erase(const string& key){
    lock_guard<mutex> lock(mtx);

    auto ttl = expiryLookup.find(key);

    if(ttl != expiryLookup.end()){
        expirySchedule.erase(ttl->second);
        expiryLookup.erase(ttl);
    }
    auto lru = usageLookup.find(key);

    if(lru != usageLookup.end()){
        usageList.erase(lru->second);
        usageLookup.erase(lru);
    }

    return database.erase(key) > 0;
}

KeyValueStore::KeyValueStore(size_t capacity) : capacity(capacity),stopCleanup(false){
    cleanupThread = thread(&KeyValueStore::cleanupExpiredKeys,this);
}
 
KeyValueStore::~KeyValueStore(){
    stopCleanup = true;
    cv.notify_one();
    if(cleanupThread.joinable()){
        cleanupThread.join();
    }
}

void KeyValueStore::cleanupExpiredKeys(){
    unique_lock<mutex> lock(mtx);

    while(!stopCleanup){
        if(expirySchedule.empty()){
            cv.wait(lock);
            continue;
        }

        auto earliest = expirySchedule.begin();

        TimePoint expiryTime = earliest->first;
        TimePoint now = chrono::steady_clock::now();
        if(now < expiryTime){
            cv.wait_until(lock, expiryTime);
            continue;
        }
        now = chrono::steady_clock::now();

        while(!expirySchedule.empty()){
            auto it = expirySchedule.begin();

            if(it->first > now){
                break;
            }
            string expiredKey = it->second;

            // Remove from LRU
            auto lru = usageLookup.find(expiredKey);

            if(lru != usageLookup.end()){
                usageList.erase(lru->second);
                usageLookup.erase(lru);
            }

            // Remove from database
            database.erase(expiredKey);

            // Remove TTL metadata
            expiryLookup.erase(expiredKey);

            expirySchedule.erase(it);
        }
    }
}

void KeyValueStore::touchKey(const string& key){
    auto it = usageLookup.find(key);

    if(it != usageLookup.end()){
        usageList.erase(it->second);
    }

    usageList.push_front(key);
    usageLookup[key] = usageList.begin();
}

void KeyValueStore::evictLRU(){
    string victim = usageList.back();
    auto ttl = expiryLookup.find(victim);

    if(ttl != expiryLookup.end()){
        expirySchedule.erase(ttl->second);
        expiryLookup.erase(ttl);
    }

    database.erase(victim);
    usageLookup.erase(victim);
    usageList.pop_back();
}

size_t KeyValueStore::getTotalKeys() const{
    lock_guard<mutex> lock(mtx);
    return database.size();
}

size_t KeyValueStore::getTTLKeys() const{
    lock_guard<mutex> lock(mtx);
    return expiryLookup.size();
}

size_t KeyValueStore::getCapacity() const{
    return capacity;
}

