# Key-Value Storage Engine

A thread-safe in-memory key-value storage engine implemented in **C++20**, featuring **TTL (Time-To-Live) expiration**, **LRU (Least Recently Used) eviction**, and a **background cleanup thread**. The project explores systems programming concepts including thread synchronization, cache eviction policies, and concurrent data structures.

---

## Motivation

Modern in-memory storage systems such as Redis achieve high performance by combining efficient data structures with concurrency and memory management techniques.

This project was built to gain hands-on experience with those concepts by implementing a simplified storage engine from scratch using modern C++. Rather than focusing only on CRUD operations, the goal was to design a modular system that supports automatic key expiration, cache eviction, concurrent access, and stress testing.

---

## Features

- Thread-safe key-value storage using mutex-based synchronization
- Automatic TTL (Time-To-Live) expiration
- LRU (Least Recently Used) eviction policy
- Background cleanup thread using condition variables
- Interactive command-line interface
- Concurrent stress testing with multiple worker threads
- Storage statistics and utilization monitoring
- Modular parser, executor, and storage engine architecture

---

## System Architecture

```text
                 +----------------------+
                 |        CLI           |
                 +----------+-----------+
                            |
                            v
                 +----------------------+
                 |       Parser         |
                 +----------+-----------+
                            |
                            v
                 +----------------------+
                 |      Executor        |
                 +----------+-----------+
                            |
                            v
                 +----------------------+
                 |    KeyValueStore     |
                 +----------+-----------+
                            |
        +-------------------+-------------------+
        |                   |                   |
        v                   v                   v
  In-Memory Store      TTL Engine         LRU Engine
 (unordered_map)      (multimap)      (list + hash map)
                            |
                            v
                 Background Cleanup Thread
```

---

## Project Structure

```text
Key-Value-Storage-Engine
│
├── include
│   ├── command.h
│   ├── parser.h
│   ├── executor.h
│   └── key_value_store.h
│
├── src
│   ├── main.cpp
│   ├── parser.cpp
│   ├── executor.cpp
│   └── key_value_store.cpp
│
├── README.md
└── .gitignore
```

---

## Supported Commands

| Command | Description |
|----------|-------------|
| `put <key> <value> [ttl_seconds]` | Insert a new key or update an existing key. An optional TTL (in seconds) can be specified. |
| `get <key>` | Retrieve the value associated with a key. |
| `erase <key>` | Remove a key from the storage engine. |
| `exists <key>` | Check whether a key exists. |
| `size` | Display the number of keys currently stored. |
| `clear` | Remove all keys from the storage engine. |
| `stats` | Display storage engine statistics such as total keys, TTL keys, capacity, and utilization. |
| `help` | Display the list of supported commands. |
| `exit` | Terminate the application. |

---

## Sample CLI Session

```text
========== Available Commands ==========

put <key> <value> [ttl_seconds]  - Insert or update a key
get <key>                        - Retrieve the value of a key
erase <key>                      - Delete a key
exists <key>                     - Check if a key exists
size                             - Display the number of keys
clear                            - Remove all keys
stats                            - Display storage engine statistics
help                             - Show available commands
exit                             - Exit the application

========================================

> put name Srijith
Stored successfully.

> get name
Srijith

> put otp 123456 5
Stored successfully.

(wait 5 seconds)

> get otp
Key not found.

> stats

========== Storage Engine Statistics ==========

Total Keys      : 1
TTL Protected   : 0
LRU Capacity    : 1000
Current Usage   : 0.1%

===============================================
```

---

## Building and Running

Compile the project using **g++** with C++20 support.

```bash
g++ src/main.cpp src/parser.cpp src/executor.cpp src/key_value_store.cpp -I include -std=c++20 -pthread -o kvstore.exe
```

Run the executable:

```bash
./kvstore.exe
```

On Windows PowerShell:

```powershell
.\kvstore.exe
```

---

## Concurrent Stress Test

The project includes a deterministic multithreaded stress test that validates thread safety under concurrent access.

The test launches multiple worker threads that simultaneously perform `PUT`, `GET`, `EXISTS`, and `ERASE` operations on a shared `KeyValueStore` instance while competing for the same set of keys.

Example output:

```text
========== Concurrent Stress Test ==========

Threads            : 8
Operations/Thread  : 10000
Total Operations   : 80000

Execution Time     : 1432 ms
Final Keys         : 51

Status             : PASSED

============================================
```
The stress test is provided as a developer utility and can be enabled by calling `runStressTest()` from `main()`.

---

## Implementation Details

The storage engine uses specialized STL containers to efficiently implement storage, expiration scheduling, and cache eviction.

| Component | Data Structure | Purpose |
|----------|----------------|---------|
| Storage | `std::unordered_map` | Average **O(1)** key-value lookup and updates |
| TTL Scheduler | `std::multimap` | Maintains keys ordered by expiration time |
| TTL Index | `std::unordered_map` | Enables efficient TTL updates and removal |
| LRU Cache | `std::list` | Maintains keys in Most Recently Used → Least Recently Used order |
| LRU Index | `std::unordered_map` | Allows **O(1)** updates within the LRU list |

Concurrency is achieved using:

- `std::mutex` for thread-safe access to shared data structures.
- `std::lock_guard` for scoped locking during simple operations.
- `std::unique_lock` with `std::condition_variable` inside the background cleanup thread.
- A dedicated cleanup thread that automatically removes expired keys.

---

## Key Design Decisions

- **`std::unordered_map`** was chosen for the primary storage to provide average **O(1)** key lookup, insertion, and deletion.
- **`std::multimap`** maintains keys ordered by expiration time, allowing the cleanup thread to efficiently identify the next key to expire.
- **`std::list`** combined with an **`std::unordered_map`** enables **O(1)** LRU updates and eviction by storing iterators to list nodes.
- A **background cleanup thread** automatically removes expired keys, while a **condition variable** allows the thread to sleep until the next expiration or a new TTL update.
- A single **`std::mutex`** protects all shared data structures, ensuring thread-safe concurrent access while keeping the synchronization strategy simple and maintainable.

---

## Time Complexity

| Operation | Average Time Complexity |
|-----------|-------------------:|
| PUT | O(log n) |
| GET | O(1) |
| EXISTS | O(1) |
| ERASE | O(log n) |
| SIZE | O(1) |
| CLEAR | O(n) |

> **Note:** `PUT` and `ERASE` involve additional work when maintaining TTL metadata. The dominant cost comes from updating the ordered TTL schedule (`std::multimap`), resulting in **O(log n)** complexity.

---

## Future Improvements

Possible extensions to the storage engine include:

- Persistent on-disk storage.
- Snapshot and recovery support.
- Benchmark suite for performance evaluation.
- Configurable eviction policies (LFU, FIFO, etc.).
- Networked client-server architecture.

---

## Technologies Used

- C++20
- C++ Standard Template Library (STL) 
- Object-Oriented Programming (OOP)
- Multithreading
- Synchronization Primitives (`mutex`, `condition_variable`)
- Visual Studio Code

---
