# Earlier implementation notes

These comments describe earlier versions of the shared components. See the current source for runtime behavior.

## common/lf_queue.h

```cpp
/*
  LFQueue follows a index-based, vector-managed design. Notice also that the example is based on time management (producer needs to start first, then consumer comes in - and both have specific sleep times to avoid problems)
  However, this works for ONE producer and ONE consumer. With multiple producers and consumers,
  mutexes are a must because they are not dependent on time and avoid multiple producers writing to the same index.
  Also, a mutex prevents simultaneous memory corruption (data races), and time delays cannot replace it because of OS jitter.
  Even if you add sleep_for(1s) in both threads, the Linux OS can pause one thread for a fraction of a second (OS jitter),
causing both threads to wake up and touch the exact same memory address at the exact same nanosecond.
*/
// This commit way of doing things relies on the following:
// updateWrite is controlled by the consumer, as having more control will allow it to update (or not update) the index
// Think of cases when only a certain byte is modified, rather than a whole new single object being overwritten, which wastes resources.
// next write is always to the next (+1) within the range of vector's size.
// it's desirable for low-latency that the vector wraps around. This ensure no new dynamic memory allocation.
// explicitly deleted to ensure they are not accidentally called without the developer's knowledge.
// These need to be the std::atomic<> type, since the reading and writing operations are performed from different threads.
// std::atomic<size_t> num_elements_ (lf_queue.h:65) forces the 3 steps (read -> modify -> write) into one
// indivisible ("atomic") transaction at the hardware level so ++ and -- can never corrupt each other.
// Were it not for its atomicity, it two different threads try updating it (both with ++) at the same time,
// then, instead of num_elements_ increasing by 2, it could increase only by 1 because both threads performed it concurrently.
```

## common/logging.h

```cpp
// 8MB
// This structure contains a member of type LogType to specify the type of value it holds. The other member in this
// structure is a union of the different possible primitive types
// example: {LogType::CHAR, {.c = 'A'}} -> type and actual value.
// std::variant has worse runtime performance; hence, we choose to move forward with the old-style union
// union doesn't allocate a memory space for each of its members like Struct; it only allocates for the biggest one
// the flushQueue could have been defined outside of the logger class, but it would need:
// - to receive arguments, as the parameters in the class are private
// - have the private parameters be made public
// this condition ensure that consumer will not do anything before the producer writes,
// as queue.size() will be 0. Next also increments only when something is written by the producer.
// overloading happens at compile time, whereas branching happens at runtime.
// this is where the character is written to the file
// it writes to file everything that was accumulated in the buffer, as ofstream:: somehow accumulates in the buffer before
// sending it to disk
// Why does it wait for 10ms?
/*
        1. To stop burning 100% of a CPU core: flushQueue() runs inside an infinite while (running_) loop (logging.h:52). Without
        sleep_for(10ms), once the queue is empty it would spin millions of times per second calling getNextToRead() and file_.flush(),
        wasting a whole CPU core and stealing resources from your actual trading threads.
        2. To batch disk writes: Sleeping 10ms lets new log entries accumulate in queue_ for 10 milliseconds so logger_thread_ drains
        and flushes them to disk in batches (at most 100 flushes/sec), rather than hammering the disk on every single character—while
        still feeling instant to a human reading the log file.
      */
// this opens a file, creates a thread, runs the consumer logging thread (reads from the lfq and adds data onto the file)
// and cleans any cache
// this thread will empty the queue
// of log data and write the data to the file
// anonymous fn: this = Logger class & flushQueue is called
/*
  Notes on flushQueue():
In thread_example.cpp:21 (dummyFn) and lf_queue_example.cpp:40 (consumeFunction), those are standalone functions, so
func(args...) works directly.
• By contrast, flushQueue() is a member function inside class Logger (logging.h:46-51). A member function cannot run on its
own—it needs a Logger instance (this) so it knows which queue_, file_, and running_ belong to it.
• If you tried passing flushQueue directly to createAndStartThread, it wouldn't compile because func() in thread_utils.h has no
Logger object to call it on.
• Wrapping it in [this]() { flushQueue(); } (logging.h:104) packages the this pointer together with the call this->flushQueue()
into a normal 0-argument callable (func()) that createAndStartThread can execute directly on the new thread.
  */
// Destructor is called when the lifetime of Logger() class ends
// it waits until the queue is empty because producer is faster than consumer. This is hit as soon as main returns 0.
// since queue is empty, flushQueue won't be running
// wait for it to finish - 10sec, flush?
// file is closed
/// This technique of the same function name, but different argument types is called **function overloading**
/// It's a fast alternative to if/else branching.
/// Also, only the args in the logger.log will use this overloading. String-only logs will always default to the ::CHAR type.
// copies raw bytes into RAM
// accepts a C++ std::string (by const reference to avoid copying it)
// if log fn receives not only string, but also % with interpolated arguments
// const char *s is a pointer to a string
// actual character
// inscrease the pointer, ignoring the escape character
// replace % with the value specified in the arguments.
// the % was dropped, and a pointer for the rest of the string (s+1) is called with the args argument
// the value argument will be first argument in args and the rest will continue in args - until recursion consumes them all.
// same as pushValue(*s), then s = s+1
// dereference it, then increase the ptr s = s + 1 -> operator-precedence rule: *(s++) before (*s)++.
// ptr to first letter's memory address; as a string is a contiguous array, string is found by just going to the next memory slot (++s)
// file name
// ofstream uses UTF-8 by default. An alternative library (std::ios::binary) could have been chosen
// but it would make all the logs come out in gibberish. Choosing an UTF-8 library has the latency cost of
// converting each char into its ASCII type in the consumer thread (when 'file_ <<' is done). However, the data is human-readable.
/*
This is how all of the function overloading loops would have been saved
      file_.open(file_name, std::ios::binary); //
      file_.write(reinterpret_cast<const char *>(next), sizeof(LogElement));

Although the binary output could have been decoded by an external application later, the mapping between binary and meaning
would still need to happen somehow.
  */
// lock-free queue that is shared between main and logging thread
// swith on and off - this is atomic because both the main and the logger_thread read it.
// if it weren't atomic, the compiler might interpret the while(running_) loop as while(true), as the logger_thread doesn't
// update running_ and the default value is a true.
```

## common/macros.h

```cpp
// headers only
// for EXIT_FAILURE
// not being used yet
// Project is using C++20, so no need to define builtin macros
// catch only the exceptions
// the program stops immediately,
// as opposed to cout
```

## common/mem_pool.h

```cpp
// This is also the reason we made our constructor explicit
// – to prohibit implicit conversions where we do not expect them
// = new T(args...); alternative inneficient approach that uses dynamic memory allocation.
// deliberately choosing to save the new args inside the place we want (obj_block->object_)
// the technique above is called placement new
// after storing the object, we assure that space is occupied.
// update next free index now
// the below is a pointer to the object T, not to object_block. This is why the is_free isn't shown when dereferencing the return from allocate()
// return pointer to that object in memory (it's inside the store range of memory = memory pool)
// reinterpret_cast can be used because a pointer to a struct equals a pointer to its first element
// elem is casted into a _const_ ObjectBlock because of the read-only nature of the _elem_
// TODO: make a test to fail the assert below - get some other store and try to deallocate some object not in that store
// The ptrs subtraction will yield a bigger number than the memory pool size, as the other object is somewhere else in memory
// instead of expanding the memory pool
// it's a best practice to turnaround and begin from 0th index in store_
// the semantic intent of the object
// custom mempool in the heap
// size_t is the default choice for any OS and architecture.
```

## common/socket_utils.h

```cpp
// system call to create the socket/endpoint on the kernel
// system call that lets the kernel find the listening socket for this socket to connect to
// namespace Common
```

## common/tcp_server.cpp

```cpp
// epoll is a kernel mechanism that monitors sockets
// epoll_create is a system call for the kernel to create the data structure instance representing epoll
// epoll_fd_ is the app's reference to that instance
// listening is true here
// 1 + 0 + 0 in first call from socket_example
/*
Kernel, tell me which of my registered sockets have events available right now.
That's the thing: there isn't any socket in the EPOLLIN queue at the moment, excep the listener_socket_
      The client sockets - even if they exist - were not yet registered in the epoll()
This makes the for loop run once in the socket_example
  */
// Check for new (EPOLLIN) connections
// Check whether this event is in the EPOLLIN queue
/*
      When have_new_connection is true, the kernel has a connection
      waiting in the listening socket's accept queue.

      The TCP handshake has already been completed by the kernel.

      accept() is a system call wrapper that retrieves the pending
      connection and returns the file descriptor of a new connected
      server-side socket.

      In our example:
          Socket 5: listening socket.
          Socket 6: client-side connected socket.
          Socket 7: server-side connected socket returned by accept().

      Sockets 6 and 7 can now exchange data in both directions, while
      socket 5 remains available to accept new connections.

      The application then creates a TCPSocket object to manage
      socket 7, registers it with epoll, and adds it to receive_sockets_.

      The while loop continues accepting pending connections until
      accept() returns -1, normally because the accept queue is empty
      and the listening socket is non-blocking.
  */
// imported struct
// 128 bytes (size in memory is different than size of its contents)
// this is a handle for the client socket and the new server-side socket connection
/*
        Non-blocking means that a system call returns immediately if it cannot perform its operation without waiting.
        Since the listener socket will not wait if there is not client socket waiting in the accept queue, it will exit through here.
        If it were blocking, it'd wait for a new client socket arrive at the accept queue.
      */
// the fd of the accepted connection receives a new socket instance in the application - although it's ready in the kernal (fd)
// this new server-side socket is added onto the epoll
// redundant check to ensure the socket is part of the receive_sockets [other check is in the for loop]
// namespace Common
```

## common/tcp_server.h

```cpp
/// TCPServer is a C++ object in the application that manager a kernel socket through `listener_socket_` and epoll events
// Which epoll instance to consult
// Application socket - TCPSocket initializes with a logger and data buffers
// namespace Common
```

## common/tcp_socket.cpp

```cpp
/*
    This function performs three main operations:

    1. RECEIVE: Transfer incoming data from the kernel's socket
       receive buffer into the application's inbound buffer.

    2. PROCESS: Extract the kernel reception timestamp and execute
       the callback responsible for processing the received data.

    3. SEND: Transfer outgoing data from the application's outbound
       buffer to the kernel, which handles TCP transmission.

    All operations are non-blocking with respect to socket readiness.
*/
// ============================================================
// 1. PREPARE MEMORY TO RECEIVE METADATA
// ============================================================
// Allocate a character array in userspace (typically on the stack).
// This array will receive ancillary data (metadata) from the kernel.
// CMSG_SPACE calculates the memory required to store:
//   - The control message header (cmsghdr).
//   - The timestamp structure (timeval).
//   - Any necessary alignment padding.
// Interpret the beginning of the ctrl array as a control
// message header so that its individual fields can be accessed.
// No data is copied or transferred here.
// This only changes how the memory address is interpreted.
// ============================================================
// 2. PREPARE MEMORY TO RECEIVE ACTUAL TCP DATA
// ============================================================
// iovec is a structure that tells the kernel:
//   1. Where to write the incoming data.
//   2. How many bytes it is allowed to write.
// inbound_data_ is the preallocated 64 MiB vector on the heap.
// next_rcv_valid_index_ indicates how many valid bytes are
// already stored in the vector and where new data should begin.
// TCPBufferSize - next_rcv_valid_index_ gives the remaining
// space available in the inbound buffer.
// ============================================================
// 3. DESCRIBE ALL MEMORY DESTINATIONS TO THE KERNEL
// ============================================================
// msghdr is a structure passed to recvmsg() that describes
// where the kernel should store the information it returns.
// It contains pointers to our previously prepared buffers.
// It does not contain the actual incoming message itself.
// Buffer for source address information.
// Size of the address buffer.
// Where to store the actual TCP data.
// Number of iovec structures provided.
// Where to store ancillary data.
// Available space for ancillary data.
// Output flags, initially zero.
// ============================================================
// 4. RECEIVE DATA FROM THE KERNEL
// ============================================================
// recvmsg() is a system call wrapper that asks the kernel
// to retrieve incoming data associated with socket_fd_.
// The kernel copies:
//   - Actual TCP data into inbound_data_ through iov.
//   - Available ancillary data into ctrl.
// MSG_DONTWAIT makes this operation non-blocking.
// The thread does not wait for data to become available.
// Possible return values:
//   > 0 : Number of payload bytes successfully received.
//   = 0 : Peer closed its sending direction (normally).
//   = -1: No data available or another error occurred.
// Only process incoming data if at least one byte was received.
// Update the number of valid bytes in the inbound buffer.
// This also determines where subsequent incoming data
// should be written.
// ========================================================
// 5. EXTRACT THE KERNEL RECEPTION TIMESTAMP
// ========================================================
// Variable that will hold the kernel reception timestamp
// converted into nanoseconds.
// Remains zero if the expected timestamp is not extracted.
// Structure that will hold the original timestamp.
// timeval contains two members:
//   tv_sec  : seconds.
//   tv_usec : microseconds.
// Check whether the control message contains the expected
// kernel-generated reception timestamp.
// SOL_SOCKET:
//   The metadata belongs to the socket level.
// SCM_TIMESTAMP:
//   The metadata represents a reception timestamp.
// CMSG_LEN(sizeof(time_kernel)):
//   Verify that the control message has the expected size,
//   including its header and timestamp data.
// This length is unrelated to the size of the TCP payload.
// CMSG_DATA(cmsg) returns a pointer to the actual
// ancillary data, skipping the control message header.
// memcpy copies the timestamp bytes from ctrl into
// the time_kernel structure.
// This is a userspace-to-userspace memory copy.
// The timestamp was already retrieved from the kernel
// during recvmsg().
// Convert both components of the timestamp into
// nanoseconds and combine them.
// 1 second      = 1,000,000,000 nanoseconds.
// 1 microsecond =         1,000 nanoseconds.
// ========================================================
// 6. MEASURE AND LOG THE RECEPTION DELAY
// ========================================================
// Obtain the current time from the application's perspective,
// after the incoming data has been retrieved.
// Log:
//   socket : File descriptor of the receiving socket.
//   len    : Total valid bytes in the inbound buffer.
//   utime  : Application timestamp.
//   ktime  : Kernel reception timestamp.
//   diff   : Difference between these two timestamps.
// When both timestamps are valid and comparable, this
// difference estimates the kernel-to-application delay,
// rather than the network transmission latency.
// ========================================================
// 7. PROCESS THE RECEIVED DATA
// ========================================================
// Execute the receive callback previously registered
// for this TCPSocket.
// "this" is a pointer to the current TCPSocket object,
// allowing the callback to access its inbound buffer,
// outbound buffer, file descriptor and other members.
// In socket_example.cpp, the server's callback:
//   1. Reads the message from inbound_data_.
//   2. Resets next_rcv_valid_index_.
//   3. Constructs a reply.
//   4. Calls TCPSocket::send() to copy the reply into
//      outbound_data_.
// The callback executes synchronously on the same thread
// that called sendAndRecv().
// ============================================================
// 8. SEND OUTGOING DATA TO THE KERNEL
// ============================================================
// Check whether the application's outbound buffer contains
// any valid bytes waiting to be sent.
// These bytes may have been placed there before sendAndRecv()
// was called, or by the receive callback executed above.
// ::send() is a system call wrapper that attempts to transfer
// outgoing data from the application's outbound vector
// (heap memory in userspace) to the kernel's socket send path.
// The kernel subsequently handles TCP transmission.
// Arguments:
//   socket_fd_:
//     Identifies the kernel socket through which to send.
//   outbound_data_.data():
//     Address of the first byte of the outbound buffer.
//   next_send_valid_index_:
//     Number of valid outgoing bytes to send.
//   MSG_DONTWAIT:
//     Do not wait for the kernel socket to become writable.
//   MSG_NOSIGNAL:
//     Prevent SIGPIPE from being generated if the connection
//     is broken and sending results in EPIPE.
// The return value n is the number of bytes accepted by
// the kernel, or -1 if an error occurred.
// Log the result of the send operation.
// A successful send does not necessarily mean that the
// receiving application has already read the data.
// ============================================================
// 9. RESET THE OUTBOUND BUFFER INDEX
// ============================================================
// Mark the outbound buffer as containing zero valid bytes.
// This does NOT erase, resize or deallocate the vector.
// Its 64 MiB of allocated storage remains available.
// The next call to TCPSocket::send() will start copying
// outgoing data from the beginning of the vector again.
// WARNING: This implementation resets the index even if
// ::send() failed or accepted only part of the outgoing data.
// ============================================================
// 10. REPORT WHETHER INCOMING DATA WAS RECEIVED
// ============================================================
// Return true if at least one byte was received.
// Otherwise, return false.
// This return value indicates reception success,
// not transmission success.
/// Write outgoing data to the send buffers (outbound_data_) that initialized in the constructor of TCPSocket class
/// with TCPBufferSize of storage (64MiB)
// memcpy copies the data coming to the heap and occupies a size of len
// it updates the mem counter
// namespace Common
```

## common/tcp_socket.h

```cpp
/// TCPSocket is a C++ object that manages a kernel socket
/// The kernel socket is the actual endpoint managed by Linux and created through the socket() @socket_utils.h
// allocate space at startup instead of doing it dynamically (more expensive)
// namespace Common
```

## common/thread_utils.h

```cpp
/// A thread depends on std::thread. It executes a fn by creating a new thread by using a lambda std::thread that accepts a fn
/// and executes it parallely independent of the main thread after conditionally setting its affinity to a core.
/// The sleep for 1 sec at the end is crucial so that this thread has time to consume the stack before main continue (maybe executing another thread).
/// Removing 1 sec yielded logs like `Set affinity for main waiting`, which can be split into: 'Set affinity for' (custom thread) 'main waiting' (main thread)
/// The stdout was shared because the different threads were using the same stdout in the process. Also, some garbage confusion happened (Set affinity for -259, for example)
/// Simply because although there are three stacks (main, t1, t2), createAndStartThread is called by the same thread: main. T1 and T2 have their own stacks, but refer to the variables
/// coming from main because they are initialized by reference [&]. Had they been initialized by copy [=], the thread would have created its own copy of all stack variables in the main thread.
/// Although this is costly, as it's done before trading begins, it wouldn't be a problem. It seems the author wanted to teach perfect forwarding for some reason.
// thread identifier
// constant to prevent copy
// double && == forwarding reference == keep every incoming var exactly as it is - no copies, no data loss
// the below std::thread is what starts a new thread with the tmpl fn being executed right there (after affinity is set)
// main does NOT execute these lines below or wait for them - this thread is executed asynchronously (in parallel)
// this is a lambda fn -> [&]() { ... }, which receives a fn and executes it within it.
// if affinity is not set, exit will happen. This allows for no affinity printing happening is core_id < 0
// ^                          ^ -> these are the parenthesis invoking the fn call on the spot.
// std::this_thread::sleep_for(1s) pauses main (thread_utils.h:41): Because line 41 is outside the std::thread lambda,
// std::this_thread refers to the calling thread (main). It forces main to freeze for 1 full second before createAndStartThread even returns t1.
// keep stack references alive, as thread consumes them
```

## common/time_utils.h

```cpp
// namespace Common
```

## common/time_utils.h

```cpp
// namespace Common
```
