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

A memory pool can provide contiguous virtual memory, but that does not necessarily mean contiguous physical memory.

Thread affinity allows you to restrict a thread to a particular logical CPU or set of logical CPUs, reducing unwanted CPU migrations.

By using two threads, you move expensive operations away from the latency-sensitive thread.

Multithreading: separates trading operations from expensive logging operations.

Lock-free SPSC queue: allows the threads to communicate without mutex contention.

Thread affinity: can pin the threads to separate CPU cores, reducing CPU migrations and competition for execution resources.

TODO:
- [ ] Understand the tcp_server files
