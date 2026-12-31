# Project notes

Have agy go through all the history, fetch the comments and put them in the last commit on main
once all the project has been finished. The goal is for the whole system to be fully commented instead of letting
comments disappear in history - or ask GPT to make me a script for that.

Also, the README comments could all be incorporated into the code. I can
have a branch with that and without the comments - to be deterministic for other additional features.

## Ninja
the choice of Ninja is completely arbitrary; we do not depend on anything that is Ninja-specific for our system to build and run

## Running

The random trading algorithm instance exists to simulate all trades made by the rest of the market participants for any reason. We do this because, in our ecosystem, we only run five trading clients (due to limited resources on our workstation). However, we encourage those interested among you with access to a lot more CPU resources to run as many trading clients as the system can handle. Remember that, in practice, the market is composed of orders and trades from thousands of market participants (if not more).
```shell
$ ./cmake-build-release/trading_main  1 MAKER 100 0.6 150 300 -100 60 0.6 150 300 -100 150 0.5 250 600 -100 200 0.4 500 3000 -100 1000 0.9 5000 4000 -100 300 0.8 1500 3000 -100 50 0.7 150 300 -100 100 0.3 250 300 -100 &
```

One other important note is that the exchange_main application has 10 threads, and each trading_main application has 8 threads. The Logger threads, which are many of these threads (five for exchange_main and four for trading_main), as well as the thread for the main() method (one each for exchange_main and trading_main), are not CPU-intensive and sleep for most of their runtime. The optimal setup would need a lot of cores for the entire ecosystem, which is common for production trading servers used for electronic trading. On these production-grade trading servers, we would be able to assign a CPU core to each of the remaining critical threads (four for exchange_main and three for trading_main). Since we are not sure which server we run on, we intentionally avoid setting affinity on those threads. If CPU and/or memory resources are limited on your system, our advice would be to reduce the number of trading clients launched in the run_clients.sh script.

## Chapter 11: Measurement
The first performance measurement utility we add does not directly measure the time itself but, instead,
measures how many CPU clock cycles elapse between two spots in our code base.
This is achieved by reading the value of the Time Stamp Counter (TSC), a 64-bit register containing the number of CPU cycles.
We will execute an assembly instruction, rdtsc, to fetch and return this value, which returns this in the form of two 32-bit values that we will convert into a single 64-bit value.
We can use these rdtsc values as is to measure/compare performance if we do not really care about converting them into time units.
The other option is to convert this rdtsc value into time units, which is achieved by dividing this value by the system’s clock frequency, which is specified as the number of CPU clock cycles per second.

the CPU clock frequency comes out to be around

```shell
$ cat /proc/cpuinfo | grep MHz
```

### Adding overhead due to instrumentation
The first key point we want to make about measuring performance in practice is that it is important to consider that the measurement system itself is not zero-latency. What this means is that adding instrumentation into the path of the critical code base adds some extra latency. It is important to make sure that the instrumentation system/routine itself is extremely low-latency relative to the latency of the system it’s measuring. A hypothetical example is that if we are measuring something that takes a few microseconds, we need to make sure that the measurement routines take a few nanoseconds to not add too much overhead. One of the reasons we have the option of using rdtsc() to measure performance is that it is significantly faster than calling something such as std::chrono::system_clock::now() or clock_gettime(). That gives us the option of using rdtsc() if we are measuring a code block that has extremely low latency to add minimal overhead.

### Understanding the limitations and reliability of RDTSC
The second key point is regarding rdtsc(), which is not always very portable and can have reliability concerns depending on the platform. Another consideration with rdtsc() when converting it into time units is that CPU clock frequency can vary from core to core on a system, and using a static CPU clock frequency for the conversion is not always accurate.

## Instrumentation - Chapter 11

Exchange Side:

(Picture)

T1_OrderServer_TCP_read – the time when a client request is first read at the TCP socket in OrderServer
T2_OrderServer_LFQueue_write – the time when a client request is written to LFQueue that connects to MatchingEngine
T3_MatchingEngine_LFQueue_read – the time when MatchingEngine reads a client request from LFQueue
T4_MatchingEngine_LFQueue_write – the time when the market update is written to the LFQueue connected to MarketDataPublisher
T4t_MatchingEngine_LFQueue_write – the time when the client response is written to the LFQueue connected to OrderServer
T5_MarketDataPublisher_LFQueue_read – the time when the market update is read from LFQueue
T5t_OrderServer_LFQueue_read – the time when the client response is read from LFQueue
T6_MarketDataPublisher_UDP_write – the time when the market update is written to the UDP socket in MarketDataPublisher
T6t_OrderServer_TCP_write – the time when the client response is written to the TCP socket in OrderServer

Trading Engine Side:

(Picture)

T7_MarketDataConsumer_UDP_read – the time when a market data update is read from the UDP socket in MarketDataConsumer
T7t_OrderGateway_TCP_read – the time when a client response is read from the TCP socket in OrderGateway
T8_MarketDataConsumer_LFQueue_write – the time when a market data update is written to the LFQueue connected to TradeEngine
T8t_OrderGateway_LFQueue_write – the time when a client response is written to the LFQueue connected to TradeEngine
T9_TradeEngine_LFQueue_read – the time when a market data update is read from the LFQueue from MarketDataConsumer
T9t_TradeEngine_LFQueue_read – the time when a client response is read from the LFQueue from OrderGateway
T10_TradeEngine_LFQueue_write – the time when a client request is written to the LFQueue connected to OrderGateway
T11_OrderGateway_LFQueue_read – the time when OrderGateway reads a client request from the LFQueue from TradeEngine
T12_OrderGateway_TCP_write – the time when OrderGateway writes a client request to the TCP socket


## TODO
Run the trading engine and the trading exchange in different computers -
exchange on Google Cloud, for example, trading engine locally.

- [ ] Blog detailing my experience with the book. Show overall summary,
then, when explanining the findings, show:
28 · T3_MatchingEngine_LFQueue_read -> T4t_MatchingEngine_LFQueue_write

The Logger benchmark uses the string optimization, for example.

```shell
$ ./cmake-build-release/benchmarks/logger_benchmark
Set core affinity for Common/Logger logger_benchmark_original.log 129244174739136 to -1
ORIGINAL LOGGER 22919 CLOCK CYCLES PER OPERATION.
23:23:25.226426249 Flushing and closing Logger for logger_benchmark_original.log
23:23:25.227261581 Logger for logger_benchmark_original.log exiting.
OPTIMIZED LOGGER 60 CLOCK CYCLES PER OPERATION.
```

Here's some explanation of the logger benchmark improvement:

"""
What's the main change? Instead of going through each letter, the new logger grabs a whole word at once? Use the example string: "Hello World"

Exactly! Except that your optimized logger grabs the entire string at once, including spaces.

Consider:

logger->log("%\n", "Hello World");

### Original logger

auto pushValue(const char* value) noexcept {
  while (*value) {
    pushValue(*value);
    ++value;
  }
}

It iterates through every character and pushes each one individually into the lock-free queue.

Lock-Free Queue
┌───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬────┐
│ H │ e │ l │ l │ o │   │ W │ o │ r │ l │ d │ \n │
└───┴───┴───┴───┴───┴───┴───┴───┴───┴───┴───┴────┘

12 queue writes and 12 queue reads.

### Optimized logger

auto pushValue(const char *value) noexcept {
  LogElement l{LogType::STRING, {.s = {}}};
  strncpy(l.u_.s, value, sizeof(l.u_.s) - 1);
  pushValue(l);
}

It copies the entire string into a single LogElement and pushes that element into the queue.

Lock-Free Queue
┌─────────────────┬────┐
│   Hello World   │ \n │
└─────────────────┴────┘

2 queue writes and 2 queue reads.

### Why is this faster?

Every queue write involves operations such as:

- Accessing the next available queue element.
- Updating the atomic write index.
- Incrementing the atomic element counter.
- Potential cache synchronization between producer and consumer threads.

Your optimization significantly reduces these operations.

| Metric | Original | Optimized |
|---|---:|---:|
| Queue writes | 12 | 2 |
| Queue reads | 12 | 2 |
| Total queue operations | 24 | 4 |
| Queue operation reduction | — | 83.33% |

Both produce exactly the same output:

Hello World

The trade-off is memory consumption. Each optimized LogElement now reserves space for 256 characters, even when logging a single character or integer. Additionally, your current strncpy implementation truncates strings longer than 255 characters.

The fundamental optimization is reducing synchronization overhead by batching characters into a single queue element.
  Worked for 13s • 23:28

Why does it separate the string from the \n character? Also, why is the size fixed in 256? Isn't the purpose of the union to use the size of the biggest character only.

### 1. Why is \n separated from the string?

Because of how your log() method parses the format string.

Consider:

logger->log("%\n", "Hello World");

You are passing two distinct arguments:

"%\n"           // Format string
"Hello World"   // Value to substitute

When your logger encounters %, it executes:

pushValue(value);
log(s + 1, args...);

The first line pushes "Hello World" as a STRING. The second recursively processes the remaining format string, which contains \n, pushing it as a CHAR.

Queue
┌─────────────────┬─────────┐
│   Hello World   │   \n    │
│     STRING      │  CHAR   │
└─────────────────┴─────────┘

However, if you wrote:

logger->log("%", "Hello World\n");

You would get:

Queue
┌───────────────────┐
│   Hello World\n   │
│      STRING       │
└───────────────────┘

One queue write instead of two.

### 2. Why is the size fixed at 256?

Your understanding of unions is almost correct. A union occupies enough memory to accommodate its largest member, subject to alignment requirements.

Your union looks approximately like this:

union {
    char c;                 // 1 byte
    int i;                  // 4 bytes
    long l;                 // 8 bytes
    long long ll;           // 8 bytes
    unsigned u;             // 4 bytes
    unsigned long ul;       // 8 bytes
    unsigned long long ull; // 8 bytes
    float f;                // 4 bytes
    double d;               // 8 bytes
    char s[256];            // 256 bytes
} u_;

The largest member is char s[256].

Therefore, the union occupies 256 bytes, regardless of which member is currently active.

#### When storing an integer

┌─────────┬────────────────────────────────────┐
│ 4 bytes │          252 unused bytes          │
└─────────┴────────────────────────────────────┘

#### When storing "Hello World"

┌─────────────────┬────┬───────────────────────┐
│   Hello World   │ \0 │   244 unused bytes    │
└─────────────────┴────┴───────────────────────┘

The union allows all members to share the same memory location. Its allocated size doesn't dynamically shrink depending on the active member.

### 3. What does this mean for your logger?

On your 64-bit machine, the expected sizes are:

| Component | Original | Optimized |
|---|---:|---:|
| LogType | 1 byte | 1 byte |
| Alignment padding | 7 bytes | 7 bytes |
| Union | 8 bytes | 256 bytes |
| sizeof(LogElement) | 16 bytes | 264 bytes |

Each optimized queue element is therefore 16.5 times larger.

### 4. Why specifically 256?

It's a design choice. You could use 32, 64, 128, 256, or 512 bytes.

A better approach for your application might be to use a smaller fixed-size buffer and split longer strings into multiple queue elements.

For example, with a 64-byte buffer and a 128-character message:

| Implementation | String queue writes |
|---|---:|
| Original | 128 |
| Optimized (char[64], null-terminated chunks) | 3 |
| Optimized (char[256]) | 1 |

This is a classic low-latency engineering trade-off between memory footprint, cache efficiency, and synchronization overhead.
  Worked for 19s • 23:30

union {
    char c;                 // 1 byte
    int i;                  // 4 bytes
    long l;                 // 8 bytes
    long long ll;           // 8 bytes
    unsigned u;             // 4 bytes
    unsigned long ul;       // 8 bytes
    unsigned long long ull; // 8 bytes
    float f;                // 4 bytes
    double d;               // 8 bytes
    char s[256];            // 256 bytes
} u_;``` Wouldn't the char c be disposable? I mean, a char c fits inside a 256 length.

Yes! You could remove char c and use s[0] to store individual characters.

However, you wouldn't save any memory, because all union members already share the same memory location.

### Current implementation

union {
    char c;
    int i;
    double d;
    char s[256];
} u_;

All members start at the same address:

Memory offset
         0       1       2       3             255
         ┌───────┬───────┬───────┬───────┬───────┐
char c   │       │
int i    │                               │
double d │          8 bytes ...                  ...
char s   │             256 bytes                 │
         └───────┴───────┴───────┴───────┴───────┘

### Without char c

You could replace:

pushValue(LogElement{LogType::CHAR, {.c = value}});

With:

pushValue(LogElement{LogType::CHAR, {.s = {value}}});

And replace:

file_ << next->u_.c;

With:

file_ << next->u_.s[0];

Both implementations occupy the same amount of memory.

| Implementation | Union size |
|---|---:|
| With char c | 256 bytes |
| Without char c | 256 bytes |

### Should you remove it?

I'd keep it for three reasons:

- Readability: .c clearly communicates that you're storing a character.
- Type semantics: It maintains a direct mapping between LogType::CHAR and its corresponding union member.
- Initialization cost: .s = {value} also zero-initializes the remaining 255 characters, potentially introducing unnecessary work.

Technically, you could also remove every other union member and store everything inside char s[256] using std::memcpy. But that would complicate the implementation without reducing its memory footprint.

Keeping char c costs you zero additional bytes.
"""
