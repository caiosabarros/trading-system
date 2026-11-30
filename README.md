# C++ Trading System

I'll start with some catching up on C++ language and then start
the project end-to-end.

## Workflow

### 1. Full Project Build (CMake + Ninja)
Use this for compiling the actual project, which handles multiple files, external libraries, and code optimizations.

**Navigate into the folder:** 
```shell
cd folder_name
```

Configure the project:(Run this the very first time, OR whenever you create a brand new .cpp file, so CMake can find it).
```shell
$ cmake -B cmake-build-release -G Ninja
```

Build the code:(Run this every time you edit your code to compile the changes).
```shell
$ cmake --build cmake-build-release/ --target all -j 4
```
(The above is build-tool agnostic. It will use what's in the 
system - ninja, etc.)

Run the code:
```shell
$ ./cmake-build-release/executable_name
```

• Without a build tool, you would have to manually re-compile all 1,000 files (which takes forever).
• With Ninja, it looks at your folder, says "Hey, only file #43 has changed since my last build. Compiler, go compile just file #43, and then link it back into the rest of the project."

**OR**

When testing an individual file:
```shell
$ g++ -std=c++20 dummy.cpp -o dummy
```

### Lessons

```c++
const int input_flags = (socket_cfg.is_listening_ ? AI_PASSIVE : 0) | (AI_NUMERICHOST | AI_NUMERICSERV);
```
The above input_flags should be read as a set.
| means "add option to the set"
& means "check if option is in the set"
Also, AI_NUMERICHOST and AI_NUMERICSERV are flags, so they have 1s in different positions, meaning that both will be added to the 
input flags.

## Summary

We jumped into the world of low latency application C++ development. We built some relatively fundamental but extremely useful building blocks that can be used for a variety of low latency application purposes. We put into practice a lot of the theoretical discussions related to using C++ and computer architecture features effectively to build low latency and highly performant applications.

The first component was used to create new threads of execution and run the functions that different components might require. One important functionality here is being able to control the CPU core that the newly created thread gets pinned to by setting the thread affinity.

The second component we built was meant to avoid dynamic memory allocation on the critical code path. We reiterated the inefficiencies associated with dynamic memory allocation and designed a memory pool to be used to pre-allocate memory from the heap when constructed. Then, we added utility to the component to allow the allocation and deallocation of objects at runtime without relying on dynamic memory allocation.

Next, we built a lock-free, First In First Out (FIFO)-style queue to communicate between threads in an SPSC setup. The important requirement here was that a single reader and a single writer are able to access the shared data in the queue without using any locks or mutexes. The absence of locks and mutexes means the absence of context switches, which, as discussed, are a major source of inefficiencies and latencies in multi-threaded applications.

The fourth component on our list was a framework to facilitate efficient logging for latency-sensitive applications. Logging is a very important if not mandatory component of all applications, including low latency applications. However, due to issues such as disk I/O, slow string formatting, and so on, traditional logging mechanisms such as writing to a log file on disk is impractical for use with low latency applications. To build this component, we used the multi-threading mechanism we built, as well as the lock-free FIFO queue.

Finally, we had an in-depth discussion about designing our network stack – how to create network sockets, how to use them to create TCP servers and clients, and how to use them to publish and consume multicast traffic. We have not used this last component yet, but we will use this component in subsequent chapters to facilitate communication between our electronic trading exchange and different market participants.

A memory pool can provide contiguous virtual memory, but that does not necessarily mean contiguous physical memory. A memory pool is implemented through dynamically allocating a vector:
```c++
        struct ObjectBlock {
                T object_;
                bool is_free_ = true; // flag to signal whether index is free for storing some Object
        };

        std::vector<ObjectBlock> store_; // custom mempool - dynamic allocate once and static allocate afterwards
```

Thread affinity allows you to restrict a thread to a particular logical CPU or set of logical CPUs, reducing unwanted CPU migrations.

By using two threads, you move expensive operations away from the latency-sensitive, main thread. 
Pinning prevents the OS scheduler from migrating the thread across different cores, avoiding context-switching overhead and keeping the CPU's L1/L2 caches hot.
Each CPU core has its own physical L1/L2 cache. Forbidding the OS from moving your thread to another core means your thread never wakes up on a different core with an empty ("cold") cache.
Without a std::thread (C++ wrapper dependency), I could achieve the exact same thing using `pthread_create()` and `pthread_join()`, direct C POSIX functions.
The std::thread receives a lambda fn and executes the custom fn within it (after conditionally setting the affinity of a thread to it).

Multithreading: separates trading operations from expensive logging operations. This is different than JS, for example, a single-threaded language. In JS, await/async allows the single thread to switch between tasks while some other tasks are on the stack waiting. This is concurrency, but not true parallelism like in C++.

Lock-free SPSC queue: allows the threads to communicate without mutex contention.

Thread affinity: can pin the threads to separate CPU cores, reducing CPU migrations and competition for execution resources.

#### Feature Explanation
Prompt:
```
Do not modify any code in this directory. Teach me the [FEATURE NAME, e.g., lock-free queue / logger / socket] feature in this
folder for our low-latency trading system. Keep all explanations concise and strictly grounded in the actual lines of code:

1. Low-Latency Purpose: Why does this feature make my trading system quicker? Clearly separate what is explicitly done in the
C++ code vs. what is an OS or hardware consequence.
2. The Core Code: Show the exact lines/data structures (grep-style) in the header and example files that make this feature
happen.
3. The Simple Synthesis ("Hence, a [feature] is simply..."):
- Summarize what the feature actually is in one plain-English sentence based on its underlying data structure/mechanism.
- Break down its 3 core building blocks in the code.
- Walk through the exact execution timeline of the example file (who runs when, who waits for whom, and what happens if
waits/sleeps are removed).

Use this exact style and level of concreteness (from our Thread / Memory Pool breakdown):
- Purpose example: "A thread allows me to be quicker by running slow tasks asynchronously off the critical path and pinning
execution to a specific CPU core via `pthread_setaffinity_np` (in code), which prevents OS thread migration and keeps CPU
L1/L2 caches hot (hardware consequence)."
- Core code example:
`$ grep -n -E "pthread_setaffinity_np|new std::thread|std::forward" thread_utils.h`
(or `$ cat mem_pool.h | grep store_\;` -> `std::vector<ObjectBlock> store_;`)
- Synthesis example: "Hence, a memory pool is simply a pre-allocated fixed-size `std::vector<ObjectBlock>` on the heap where
objects are constructed in-place via placement `new`, tracked by a wrapping `next_free_index_`, and toggled with an `is_free_`
boolean struct member. Similarly, a thread in this code is simply a `std::thread` allocated on the heap that wraps any
function and its arguments (`std::forward`), locks itself onto a `core_id` (`setThreadCore`), and starts executing
asynchronously while `main` sleeps for `1s` (to keep stack references alive) before later waiting for completion at
`->join()`."
```

TODO:
- [ ] Understand the tcp_server files

