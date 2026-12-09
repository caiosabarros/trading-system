# Chapter 6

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


