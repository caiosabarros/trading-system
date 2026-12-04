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
Your computer has 1 physical CPU chip, which contains multiple CPU cores (what threads.cpp:5 counts).
Because store_ is contiguous (side-by-side in memory), as soon as your CPU core reads store_[0] and store_[1], 
the CPU hardware notices the sequential pattern and automatically copies store_[2], store_[3], store_[4] from slow RAM into the 
core's fast L1/L2 cache before your code even asks for store_[2]. That automatic hardware look-ahead is __prefetching__.

  • Just like mem_pool.h, LFQueue is simply a std::vector allocated once at startup, managed by integer indices and helper methods.
  • The two key differences from MemPool are:
      1. It exists to pass data between two separate threads (1 Producer, 1 Consumer), so it uses two separate indices
      (next_write_index_ and next_read_index_) instead of one.
      2. Those trackers (next_write_index_, next_read_index_, num_elements_) are std::atomic<size_t> (lf_queue.h:62-65) so the two
      threads can safely coordinate without a mutex.
  ──────
  2. Is a mutex just to avoid data loss? Could time-based waits (sleep_for) act like a mutex?
  No—a mutex prevents simultaneous memory corruption (data races), and time delays cannot replace it:

  • Even if you add sleep_for(1s) in both threads, the Linux OS can pause one thread for a fraction of a second (OS jitter),
  causing both threads to wake up and touch the exact same memory address at the exact same nanosecond.
  • More importantly, waiting fixed seconds destroys low-latency trading. The sleep_for calls in lf_queue_example.cpp:14-51 are
  only there so you can read the terminal output slowly—in real components (like logging.h), the producer never sleeps.
  ──────
  3. Is the purpose of indexing to avoid allocating and deleting memory for every element?
  Yes, 100%. Instead of calling new when pushing and delete when popping, LFQueue allocates store_ once (lf_queue.h:15) and reuses
  those exact same memory slots forever simply by moving integer indices around in a circle (% store_.size() on lf_queue.h:28-37).

**Atomicity**: The reason behind it is that the operation ++ does three things:
```c++
	// d = 4 && d++ do:
	d = d + 3; // (read d's value, sum it to 3 and overwrite d's value with 7)
```
Hence, imagine two different threads do the same thing concurrently. If they execute at the same exact point in time, 
d might become 7 instead of 10! The reason why is that if they are not atomic, both of them will read a value of d = 4, then update that to 7.
Whereas, atomicity ensures that whenever a thread reads a value, it will update it to 7 without any other thread interrupting it!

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
The std::thread receives a lambda fn and spawns a new thread with a custom fn that will be executed on it - concurrently - after conditionally setting the affinity of a thread).

Multithreading: separates trading operations from expensive logging operations. This is different than JS, for example, a single-threaded language. In JS, await/async allows the single thread to switch between tasks while some other tasks are on the stack waiting. This is concurrency, but not true parallelism like in C++.

Lock-free SPSC queue: allows the threads to communicate without mutex contention. Mutex contention is required though whenever multiple producers or multiple consumers
are needed. With the current design, multiple producers would write data to the same index, which should not be allowed. However,
lfq works great when there is ONE producer and ONE consumer because of its index- and time-based vector management.

Lock-free queue is basically a pattern suited for SPSC where a vector is created to be the queue between the PRODUCER and the CONSUMER (a sharing data vector, basically) 
with management happening through an atomic counter (tracking the size of the vector) and vector indexing (tracking which indexes read and writes are)
Lock-free characteristic comes from avoiding mutexes, which pauses and wakes different threads, which comes at a high latency cost.

Thread affinity: can pin the threads to separate CPU cores, reducing CPU migrations and competition for execution resources.

Memory Pool: The memory pool is simply a dynamically allocated vector. However, one of its capabilities is that it is instantiated 
as an object at some point, as it is a class. Then, the specific type T is specified. At compile time, the new space is computed for
size of memory pool * (T size + bool size + padding size). Hence, if I try adding an element from another type T, the compiler would
complain, as the types would mismatch. 

Logging: The logging feature of the trading system application is built with two threads: the main thread (producer) and the logger 
thread (consumer). The main thread uses function overloading to check each character type in a string to be logged and adds it to a
lock-free queue. The consumer reads each character in the queue and appends it to a file using the character type to select how the 
character will be interpreted by the OS. For example, std::ofstream uses the UTF-8/ASCII translation table when translating each 
character into human-readable output. However, the faster way to do this is to have each line in the logs obey a specific pattern 
or schema that is saved outside of the application. Hence, once the binary logs have been generated and matched against the pattern, 
a correct interpretation can be found. This is useful especially if the logs are not read at the same time they are output to the 
file. 

Another important fact about logging: the log function treats every single character in a string as a char. All the function overloading
is only for the arguments, which may be of a different type. This shows that if we have a logger.log("any string") without any argument,
the function overloading will not even be used.

1. Does main open the file and logger_thread_ write to it? How does that work internally?
Yes—and it is 100% allowed and safe.
• How it works internally on Linux: When main calls file_.open(file_name) (logging.h:100), the Linux kernel hands back an
integer file descriptor (e.g., fd = 3) stored inside std::ofstream file_. Just like heap memory, file descriptors belong to the
entire process, not to a single thread—so logger_thread_ (which accesses file_ through the captured this pointer) can legally
write to fd = 3.
• Why it's thread-safe without a mutex: main and logger_thread_ never touch file_ at the same time:
1. main calls file_.open(...) (logging.h:100) before logger_thread_ exists.
2. Only logger_thread_ writes (file_ <<) and flushes (file_.flush()) while running (logging.h:58-89).
3. main waits for logger_thread_->join() (logging.h:119) and calls file_.close() (logging.h:121) after logger_thread_ has
completely stopped.

In a trading system, the hot path is the time-critical thread executing between receiving market data and sending a trade
order—where every nanosecond matters.
• In logging.h, the producer thread (main) calling logger.log(...) is the hot path.
• The background consumer thread (logger_thread_) running flushQueue() is the cold (off-path) thread, where spending
microseconds/milliseconds does not slow down trading.
──────
2. How is formatting avoided on the hot path? (Exact Code)

Compare where the raw value enters vs. where it gets formatted into text:

• On the hot path (main, logging.h:128-139) — ZERO formatting:
auto pushValue(const LogElement &log_element) noexcept {
*(queue_.getNextToWriteTo()) = log_element; // copies raw bytes into RAM
queue_.updateWriteIndex();
}
auto pushValue(const int value) noexcept {
pushValue(LogElement{LogType::INTEGER, {.i = value}}); // NO to_string(), NO file_ <<!
}
It just tags the raw binary int with LogType::INTEGER, drops it into queue_, and returns immediately.
• Off the hot path (logger_thread_, logging.h:56-62) — Formatting happens HERE:
switch (next->type_) {
case LogType::INTEGER:
file_ << next->u_.i; // Slow binary-to-ASCII formatting happens on the background thread
break;

──────
3. Why union instead of struct? Memory savings OR performance savings?

BOTH—in low-latency C++, smaller memory directly produces faster CPU performance!

Look at LogElement in logging.h:30-44:

• With union u_: All 9 types overlap in the same 8 bytes → sizeof(LogElement) = 16 bytes (1 byte type_ + 7 bytes alignment
padding + 8 bytes u_).
• 8 * 1024 * 1024 queue slots (logging.h:13) = 128 MB in RAM.
• If u_ were a struct: All 9 types get separate space (char + int + long + long long + unsigned + unsigned long + unsigned long
long + float + double) → sizeof(LogElement) ≈ 64 bytes (4× bigger).
• 8 * 1024 * 1024 queue slots = ~512 MB in RAM!


How that 4× memory reduction gives direct speed gains:

1. 4× less copying on the hot path: Every time line 129 runs *(queue_.getNextToWriteTo()) = log_element;, the CPU copies 16
bytes instead of 64 bytes.
2. 4× better L1/L2 cache efficiency: One CPU cache line is 64 bytes. With union, 4 LogElements fit inside a single cache line
(instead of just 1 with a struct), causing 4× fewer cache misses as main and logger_thread_ walk through queue_.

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
- [ ] Timestamp validation: read_size > 0 does not guarantee that ancillary data was received. The code should use CMSG_FIRSTHDR(&msg) to verify that a control message exists before accessing it, and ensure proper buffer alignment.
- [ ] Partial sends: ::send() may accept fewer bytes than requested. Resetting next_send_valid_index_ unconditionally could discard unsent data.
- [ ] Buffer overflow: TCPSocket::send() does not check whether sufficient space remains in outbound_data_.
