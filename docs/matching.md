# Matching engine

## Matching Engine Overview
<br>
<img width="1252" height="761" alt="MATCHING_ENGINE" src="https://github.com/user-attachments/assets/b18e0882-bd9b-408a-87e6-342f481f299f" />


Begin matching engine by:

Defining the operations and interactions in our matching engine
Building the matching engine and exchanging external data
Building the order book and matching orders

1. System settings:
```shell
=== OS & Kernel ===
Linux Mudge 6.18.58.1-microsoft-standard-WSL2 #1 SMP PREEMPT_DYNAMIC Tue Oct 27 00:24:11 UTC 2026 x86_64 GNU/Linux
Ubuntu 26.04.1 LTS
=== GCC / G++ ===
g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0
=== CMake ===
cmake version 4.2.3
=== Ninja ===
1.13.2
```

2.

The matching engine is an independent thread of execution that:
consumes order requests from ClientRequestLFQueue,
publishes order responses to ClientResponseLFQueue,
and publishes market updates to MEMarketUpdateLFQueue.

3.
There is an order book for each TICKER. For example, APPL has its own order book, FORD its own order book, etc.

## Matching Inside The System

<img width="875" height="311" alt="MATCHING_ENGINE_IN_SYSTEM" src="https://github.com/user-attachments/assets/a656575b-d072-45af-afd3-232cd2ac6c53" />



4. One Logger Instance
`FIFOSequencer` does not instantiate its own logger; instead, it receives a `Logger*` pointer via its constructor (`FIFOSequencer(ClientRequestLFQueue *client_requests, Logger *logger)`) and stores that reference in its `logger_` member variable. This dependency injection is made possible by passing a pointer to a single, top-level `Logger` object (typically instantiated once in `main()` or the top-level server class) down through the constructors of dependent components—for example, `Logger logger("exchange.log");` is created at startup and injected via `&logger` into `OrderServer` or `FIFOSequencer(&client_requests, &logger)`. Because all exchange components receive and store this same `Logger*` pointer rather than constructing separate instances, they share the exact same underlying `Logger` object, ensuring centralized, synchronized logging across the program.
