## Interactive GDB session

```shell 
(gdb) # commands used
(gdb) break exit
Download failed: Invalid argument.  Continuing without source file ./stdlib/./stdlib/exit.c.
Note: breakpoint 2 also set at pc 0x7ffff78486a0.
Breakpoint 3 at 0x7ffff78486a0: file ./stdlib/exit.c, line 147.
(gdb) run
The program being debugged has been started already.
Start it from the beginning? (y or n) y
Starting program: /home/caiosa/cplusplus/chapter4/cmake-build-debug/mem_pool_example
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/usr/lib/x86_64-linux-gnu/libthread_db.so.1".
Download failed: Invalid argument.  Continuing without source file ./stdlib/./stdlib/exit.c.
prim elem:0 allocated at:0x555555573020
struct elem:0,1,2 allocated at:0x555555573690
deallocating prim elem:0 from:0x555555573020
deallocating struct elem:0,1,2 from:0x555555573690
prim elem:1 allocated at:0x555555573030
struct elem:1,2,3 allocated at:0x5555555736a0
prim elem:2 allocated at:0x555555573040
struct elem:2,3,4 allocated at:0x5555555736b0
prim elem:3 allocated at:0x555555573050
struct elem:3,4,5 allocated at:0x5555555736c0
prim elem:4 allocated at:0x555555573060
struct elem:4,5,6 allocated at:0x5555555736d0
prim elem:5 allocated at:0x555555573070
struct elem:5,6,7 allocated at:0x5555555736e0
deallocating prim elem:5 from:0x555555573070
deallocating struct elem:5,6,7 from:0x5555555736e0
prim elem:6 allocated at:0x555555573080
struct elem:6,7,8 allocated at:0x5555555736f0
prim elem:7 allocated at:0x555555573090
struct elem:7,8,9 allocated at:0x555555573700
prim elem:8 allocated at:0x5555555730a0
struct elem:8,9,10 allocated at:0x555555573710
prim elem:9 allocated at:0x5555555730b0
struct elem:9,10,11 allocated at:0x555555573720
prim elem:10 allocated at:0x5555555730c0
struct elem:10,11,12 allocated at:0x555555573730
deallocating prim elem:10 from:0x5555555730c0
deallocating struct elem:10,11,12 from:0x555555573730
prim elem:11 allocated at:0x5555555730d0
struct elem:11,12,13 allocated at:0x555555573740
prim elem:12 allocated at:0x5555555730e0
struct elem:12,13,14 allocated at:0x555555573750
prim elem:13 allocated at:0x5555555730f0
struct elem:13,14,15 allocated at:0x555555573760
prim elem:14 allocated at:0x555555573100
struct elem:14,15,16 allocated at:0x555555573770
prim elem:15 allocated at:0x555555573110
struct elem:15,16,17 allocated at:0x555555573780
deallocating prim elem:15 from:0x555555573110
deallocating struct elem:15,16,17 from:0x555555573780
prim elem:16 allocated at:0x555555573120
struct elem:16,17,18 allocated at:0x555555573790
prim elem:17 allocated at:0x555555573130
struct elem:17,18,19 allocated at:0x5555555737a0
prim elem:18 allocated at:0x555555573140
struct elem:18,19,20 allocated at:0x5555555737b0
prim elem:19 allocated at:0x555555573150
struct elem:19,20,21 allocated at:0x5555555737c0
prim elem:20 allocated at:0x555555573160
struct elem:20,21,22 allocated at:0x5555555737d0
deallocating prim elem:20 from:0x555555573160
deallocating struct elem:20,21,22 from:0x5555555737d0
prim elem:21 allocated at:0x555555573170
struct elem:21,22,23 allocated at:0x5555555737e0
prim elem:22 allocated at:0x555555573180
struct elem:22,23,24 allocated at:0x5555555737f0
prim elem:23 allocated at:0x555555573190
struct elem:23,24,25 allocated at:0x555555573800
prim elem:24 allocated at:0x5555555731a0
struct elem:24,25,26 allocated at:0x555555573810
prim elem:25 allocated at:0x5555555731b0
struct elem:25,26,27 allocated at:0x555555573820
deallocating prim elem:25 from:0x5555555731b0
deallocating struct elem:25,26,27 from:0x555555573820
prim elem:26 allocated at:0x5555555731c0
struct elem:26,27,28 allocated at:0x555555573830
prim elem:27 allocated at:0x5555555731d0
struct elem:27,28,29 allocated at:0x555555573840
prim elem:28 allocated at:0x5555555731e0
struct elem:28,29,30 allocated at:0x555555573850
prim elem:29 allocated at:0x5555555731f0
struct elem:29,30,31 allocated at:0x555555573860
prim elem:30 allocated at:0x555555573200
struct elem:30,31,32 allocated at:0x555555573870
deallocating prim elem:30 from:0x555555573200
deallocating struct elem:30,31,32 from:0x555555573870
prim elem:31 allocated at:0x555555573210
struct elem:31,32,33 allocated at:0x555555573880
prim elem:32 allocated at:0x555555573220
struct elem:32,33,34 allocated at:0x555555573890
prim elem:33 allocated at:0x555555573230
struct elem:33,34,35 allocated at:0x5555555738a0
prim elem:34 allocated at:0x555555573240
struct elem:34,35,36 allocated at:0x5555555738b0
prim elem:35 allocated at:0x555555573250
struct elem:35,36,37 allocated at:0x5555555738c0
deallocating prim elem:35 from:0x555555573250
deallocating struct elem:35,36,37 from:0x5555555738c0
prim elem:36 allocated at:0x555555573260
struct elem:36,37,38 allocated at:0x5555555738d0
prim elem:37 allocated at:0x555555573270
struct elem:37,38,39 allocated at:0x5555555738e0
prim elem:38 allocated at:0x555555573280
struct elem:38,39,40 allocated at:0x5555555738f0
prim elem:39 allocated at:0x555555573290
struct elem:39,40,41 allocated at:0x555555573900
prim elem:40 allocated at:0x5555555732a0
struct elem:40,41,42 allocated at:0x555555573910
deallocating prim elem:40 from:0x5555555732a0
deallocating struct elem:40,41,42 from:0x555555573910
prim elem:41 allocated at:0x5555555732b0
struct elem:41,42,43 allocated at:0x555555573920
prim elem:42 allocated at:0x5555555732c0
struct elem:42,43,44 allocated at:0x555555573930
prim elem:43 allocated at:0x5555555732d0
struct elem:43,44,45 allocated at:0x555555573940
prim elem:44 allocated at:0x5555555732e0
struct elem:44,45,46 allocated at:0x555555573950
prim elem:45 allocated at:0x5555555732f0
struct elem:45,46,47 allocated at:0x555555573960
deallocating prim elem:45 from:0x5555555732f0
deallocating struct elem:45,46,47 from:0x555555573960
prim elem:46 allocated at:0x555555573300
struct elem:46,47,48 allocated at:0x555555573970
prim elem:47 allocated at:0x555555573310
struct elem:47,48,49 allocated at:0x555555573980
prim elem:48 allocated at:0x555555573320
struct elem:48,49,50 allocated at:0x555555573990
prim elem:49 allocated at:0x555555573330
struct elem:49,50,51 allocated at:0x5555555739a0
MEMORY LAYOUT
0x555555573330
0x555555573320
0x555555573310
0x555555573300
0x5555555732f0
0x5555555732e0
0x5555555732d0
0x5555555732c0
0x5555555732b0
0x5555555732a0
0x555555573290
0x555555573280
0x555555573270
0x555555573260
0x555555573250
0x555555573240
0x555555573230
0x555555573220
0x555555573210
0x555555573200
0x5555555731f0
0x5555555731e0
0x5555555731d0
0x5555555731c0
0x5555555731b0
0x5555555731a0
0x555555573190
0x555555573180
0x555555573170
0x555555573160
0x555555573150
0x555555573140
0x555555573130
0x555555573120
0x555555573110
0x555555573100
0x5555555730f0
0x5555555730e0
0x5555555730d0
0x5555555730c0
0x5555555730b0
0x5555555730a0
0x555555573090
0x555555573080
0x555555573070
0x555555573060
0x555555573050
0x555555573040
0x555555573030
0x555555573020
ASSERT : Element being deallocated does not belong to this Memory pool.
Download failed: Invalid argument.  Continuing without source file ./stdlib/./stdlib/exit.c.

Breakpoint 2, __GI_exit (status=1) at ./stdlib/exit.c:147
⚠️ warning: 147 ./stdlib/exit.c: No such file or directory
(gdb) backtrace
#0  __GI_exit (status=1) at ./stdlib/exit.c:147
#1  0x0000555555556f51 in ASSERT (cond=false, msg="Element being deallocated does not belong to this Memory pool.")
    at /home/caiosa/cplusplus/chapter4/macros.h:14
#2  0x000055555555704f in Common::MemPool<double>::deallocate (this=0x7fffffffdd90, elem=0x5555555739c0)
    at /home/caiosa/cplusplus/chapter4/mem_pool.h:45
#3  0x00005555555568aa in main () at /home/caiosa/cplusplus/chapter4/mem_pool_example.cpp:54
(gdb) frame 2
#2  0x000055555555704f in Common::MemPool<double>::deallocate (this=0x7fffffffdd90, elem=0x5555555739c0)
    at /home/caiosa/cplusplus/chapter4/mem_pool.h:45
45                              ASSERT(elem_index >= 0 && static_cast<size_t>(elem_index) < store_.size(), "Element being deallocated does not belong to this Memory pool.");
(gdb) print elem
$4 = (const double *) 0x5555555739c0
(gdb) print elem_index
$5 = 154
(gdb) print &store_[0]
$6 = (Common::MemPool<double>::ObjectBlock *) 0x555555573020
```

List of commands used:
```shell
break exit # tells the debugger to stop whenever an exit is triggered
run # run the program
backtrace # open what happened
frame 2 # select the part I am interested
print elem # find its exact value
print &stack_[0] # exact value
print elem_index # shows me why it violated the logic
```

---

## Sockets

The loopback interface (lo) is not the server. It is a virtual network interface provided by the operating system that allows applications on the same machine to communicate.

The server uses a listening socket to accept connections on port 12345, accessible through 127.0.0.1.

Each client has its own IP address and port. In this example, they share the IP address 127.0.0.1, but the OS assigns them different temporary ports (called ephemeral ports).

A socket is a communication endpoint managed by the operating system.

Your TCPSocket struct is a C++ wrapper around that endpoint.

Concept	Meaning
TCP connection	Communication channel between two endpoints
Socket	One endpoint of that communication
TCPSocket	Your C++ abstraction for managing a socket

It asks the kernel, through epoll_wait(), whether any registered sockets have events available.

In your implementation, it:
- Detects new connection requests.
- Calls accept() to create server-side sockets for new clients.
- Registers those sockets with epoll.
- Updates the vectors of tracked sockets when readiness or error events occur.
It does not read the actual application messages.

Function	Plain English
server.listen()	Start accepting connections at this address and port.
client.connect()	Establish a connection with the server.
server.poll()	Discover new connections and socket events.
client.send()	Prepare bytes for transmission.
client.sendAndRecv()	Exchange bytes through the client's socket.
server.sendAndRecv()	Exchange bytes through the server's tracked client sockets.

The server manages connections; the sockets are the endpoints through which communication actually happens.

Because epoll shifts the responsibility of tracking socket readiness from your application to the operating system's kernel, 
Epoll does not enable the server to accept multiple client connections. It enables the server to efficiently monitor the server-side sockets associated with those connections.
There's a server socket and client sockets. These connect to each other through the loopback network using the TCP communication protocol. Epoll brings low-latency benefits because it makes the OS do the polling job, not the application.

---

### Sockets

The sockets feature is so relevant on its own that I want to detail an entire section to it.

#### Flow

Starting with the flow, let's see how the whole thing works:

```shell
TCPServer server(logger_); # socket_example.cpp

tcp_server.h:8:    explicit TCPServer(Logger &logger)
tcp_server.h-9-        : listener_socket_(logger), logger_(logger) {
tcp_server.h-10-    }

tcp_server.h:30:    TCPSocket listener_socket_;

server.recv_callback_ = tcpServerRecvCallback;

# attributes below

tcp_socket.h:55:    std::function<void(TCPSocket *s, Nanos rx_time)> recv_callback_ = nullptr;

server.recv_finished_callback_ = tcpServerRecvFinishedCallback

tcp_server.h:40:    std::function<void()> recv_finished_callback_ = nullptr;

# function calls
server.listen(iface, port);

tcp_server.cpp:11:  auto TCPServer::listen(const std::string &iface, int port) -> void {
tcp_server.cpp-12-    // epoll is a kernel mechanism that monitors sockets
tcp_server.cpp-13-    // epoll_create is a system call for the kernel to create the data structure instance representing epoll
tcp_server.cpp-14-    // epoll_fd_ is the app's reference to that instance
tcp_server.cpp-15-    epoll_fd_ = epoll_create(1);
tcp_server.cpp-16-    ASSERT(epoll_fd_ >= 0, "epoll_create() failed error:" + std::string(std::strerror(errno)));
tcp_server.cpp-17-
tcp_server.cpp-18-    // listening is true here
tcp_server.cpp-19-    ASSERT(listener_socket_.connect("", iface, port, true) >= 0,
tcp_server.cpp-20-           "Listener socket failed to connect. iface:" + iface + " port:" + std::to_string(port) + " error:" +
tcp_server.cpp-21-           std::string(std::strerror(errno)));

tcp_socket.cpp:5:  auto TCPSocket::connect(const std::string &ip, const std::string &iface, int port, bool is_listening) -> int {
tcp_socket.cpp-6-    // Note that needs_so_timestamp=true for FIFOSequencer.
tcp_socket.cpp-7-    const SocketCfg socket_cfg{ip, iface, port, false, is_listening, true};
tcp_socket.cpp-8-    socket_fd_ = createSocket(logger_, socket_cfg);
tcp_socket.cpp-9-
tcp_socket.cpp-10-    socket_attrib_.sin_addr.s_addr = INADDR_ANY;
tcp_socket.cpp-11-    socket_attrib_.sin_port = htons(port);
tcp_socket.cpp-12-    socket_attrib_.sin_family = AF_INET;
tcp_socket.cpp-13-
tcp_socket.cpp-14-    return socket_fd_;
tcp_socket.cpp-15-  }

socket_utils.h:94:  [[nodiscard]] inline auto createSocket(Logger &logger, const SocketCfg& socket_cfg) -> int {
socket_utils.h-95-    std::string time_str;
socket_utils.h-96-
socket_utils.h-97-    const auto ip = socket_cfg.ip_.empty() ? getIfaceIP(socket_cfg.iface_) : socket_cfg.ip_;
socket_utils.h-98-    logger.log("%:% %() % cfg:%\n", __FILE__, __LINE__, __FUNCTION__,
socket_utils.h-99-               Common::getCurrentTimeStr(&time_str), socket_cfg.toString());
socket_utils.h-100-
socket_utils.h-101-    const int input_flags = (socket_cfg.is_listening_ ? AI_PASSIVE : 0) | (AI_NUMERICHOST | AI_NUMERICSERV);
socket_utils.h-102-    const addrinfo hints{input_flags, AF_INET, socket_cfg.is_udp_ ? SOCK_DGRAM : SOCK_STREAM,
socket_utils.h-103-                         socket_cfg.is_udp_ ? IPPROTO_UDP : IPPROTO_TCP, 0, 0, nullptr, nullptr};
socket_utils.h-104-
socket_utils.h-105-    addrinfo *result = nullptr;
socket_utils.h-106-    const auto rc = getaddrinfo(ip.c_str(), std::to_string(socket_cfg.port_).c_str(), &hints, &result);
socket_utils.h-107-    ASSERT(!rc, "getaddrinfo() failed. error:" + std::string(gai_strerror(rc)) + "errno:" + strerror(errno));
socket_utils.h-108-
socket_utils.h-109-    int socket_fd = -1;
socket_utils.h-110-    int one = 1;
socket_utils.h-111-    for (addrinfo *rp = result; rp; rp = rp->ai_next) {
socket_utils.h-112-                         // system call to create the socket/endpoint on the kernel
socket_utils.h-113-      ASSERT((socket_fd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol)) != -1, "socket() failed. errno:" + std::string(strerror(errno)));
socket_utils.h-114-
socket_utils.h-115-      ASSERT(setNonBlocking(socket_fd), "setNonBlocking() failed. errno:" + std::string(strerror(errno)));
socket_utils.h-116-
socket_utils.h-117-      if (!socket_cfg.is_udp_) { // disable Nagle for TCP sockets.
socket_utils.h-118-        ASSERT(disableNagle(socket_fd), "disableNagle() failed. errno:" + std::string(strerror(errno)));
socket_utils.h-119-      }

# creation of client sockets
std::vector<TCPSocket *> clients(5); # socket_example.cpp

  for (size_t i = 0; i < clients.size(); ++i) {
    // it creates the logger thread and the data buffers for each
    // because the logger is a reference (&logger) in the TCPSocket class,
    // all the sockets will refer to the same logger thread (logger_ created here)
    // Although all sockets main be alive simultenously, the main thread is the one that executed sequencial instructions on them all
    clients[i] = new TCPSocket(logger_);
    clients[i]->recv_callback_ = tcpClientRecvCallback;

    clients[i]->connect(ip, iface, port, false);

    /*
        At this point, the low-level connect() has already established a connection between
        the client socket and the listening socket (the TCP hadnshake has been handled by the kernel)
        However, it's not guaranteed, as the sockets are non-blocking (?)
        The poll fn:
        - checks the sockets in the epoll,
        - loops through them
        - accepts their connection to the listening socket [the listening socket "delegates" its connection, as it needs to remain listening]
        - creates a new socket in the kernel and wraps it in the TCPSocket class
        - adds the new created socket onto the receive_sockets [server-side sockets]
        - adds the created socket onto the epoll
    */
    server.poll();
  }

# function calls
tcp_socket.h:15:    explicit TCPSocket(Logger &logger)
tcp_socket.h-16-        : logger_(logger) {
tcp_socket.h-17-      // allocate space at startup instead of doing it dynamically (more expensive)
tcp_socket.h-18-      outbound_data_.resize(TCPBufferSize);
tcp_socket.h-19-      inbound_data_.resize(TCPBufferSize);
tcp_socket.h-20-    }

tcp_socket.cpp:5:  auto TCPSocket::connect(const std::string &ip, const std::string &iface, int port, bool is_listening) -> int {
tcp_socket.cpp-6-    // Note that needs_so_timestamp=true for FIFOSequencer.
tcp_socket.cpp-7-    const SocketCfg socket_cfg{ip, iface, port, false, is_listening, true};
tcp_socket.cpp-8-    socket_fd_ = createSocket(logger_, socket_cfg);
tcp_socket.cpp-9-
tcp_socket.cpp-10-    socket_attrib_.sin_addr.s_addr = INADDR_ANY;
tcp_socket.cpp-11-    socket_attrib_.sin_port = htons(port);
tcp_socket.cpp-12-    socket_attrib_.sin_family = AF_INET;
tcp_socket.cpp-13-
tcp_socket.cpp-14-    return socket_fd_;
tcp_socket.cpp-15-  }

socket_utils.h:94:  [[nodiscard]] inline auto createSocket(Logger &logger, const SocketCfg& socket_cfg) -> int {
socket_utils.h-95-    std::string time_str;
socket_utils.h-96-
socket_utils.h-97-    const auto ip = socket_cfg.ip_.empty() ? getIfaceIP(socket_cfg.iface_) : socket_cfg.ip_;
socket_utils.h-98-    logger.log("%:% %() % cfg:%\n", __FILE__, __LINE__, __FUNCTION__,
socket_utils.h-99-               Common::getCurrentTimeStr(&time_str), socket_cfg.toString());
socket_utils.h-100-
socket_utils.h-101-    const int input_flags = (socket_cfg.is_listening_ ? AI_PASSIVE : 0) | (AI_NUMERICHOST | AI_NUMERICSERV);
socket_utils.h-102-    const addrinfo hints{input_flags, AF_INET, socket_cfg.is_udp_ ? SOCK_DGRAM : SOCK_STREAM,
socket_utils.h-103-                         socket_cfg.is_udp_ ? IPPROTO_UDP : IPPROTO_TCP, 0, 0, nullptr, nullptr};
socket_utils.h-104-
socket_utils.h-105-    addrinfo *result = nullptr;
socket_utils.h-106-    const auto rc = getaddrinfo(ip.c_str(), std::to_string(socket_cfg.port_).c_str(), &hints, &result);
socket_utils.h-107-    ASSERT(!rc, "getaddrinfo() failed. error:" + std::string(gai_strerror(rc)) + "errno:" + strerror(errno));
socket_utils.h-108-
socket_utils.h-109-    int socket_fd = -1;
socket_utils.h-110-    int one = 1;
socket_utils.h-111-    for (addrinfo *rp = result; rp; rp = rp->ai_next) {
socket_utils.h-112-                         // system call to create the socket/endpoint on the kernel
socket_utils.h-113-      ASSERT((socket_fd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol)) != -1, "socket() failed. errno:" + std::string(strerror(errno)));
socket_utils.h-114-
socket_utils.h-115-      ASSERT(setNonBlocking(socket_fd), "setNonBlocking() failed. errno:" + std::string(strerror(errno)));
socket_utils.h-116-
socket_utils.h-117-      if (!socket_cfg.is_udp_) { // disable Nagle for TCP sockets.
socket_utils.h-118-        ASSERT(disableNagle(socket_fd), "disableNagle() failed. errno:" + std::string(strerror(errno)));
socket_utils.h-119-      }

# server.poll()
tcp_server.cpp:43:  auto TCPServer::poll() noexcept -> void {
tcp_server.cpp-44-    const int max_events = 1 + send_sockets_.size() + receive_sockets_.size(); // 1 + 0 + 0 in first call from socket_example
tcp_server.cpp-45-
tcp_server.cpp-46-    /*
tcp_server.cpp-47-      Kernel, tell me which of my registered sockets have events available right now.
tcp_server.cpp-48-      That's the thing: there isn't any socket in the EPOLLIN queue at the moment, excep the listener_socket_
tcp_server.cpp:49:        The client sockets - even if they exist - were not yet registered in the epoll()
tcp_server.cpp-50-      This makes the for loop run once in the socket_example
tcp_server.cpp-51-    */
tcp_server.cpp-52-    const int n = epoll_wait(epoll_fd_, events_, max_events, 0);
tcp_server.cpp-53-    bool have_new_connection = false;
tcp_server.cpp-54-    for (int i = 0; i < n; ++i) {
tcp_server.cpp-55-      const auto &event = events_[i];
tcp_server.cpp-56-      auto socket = reinterpret_cast<TCPSocket *>(event.data.ptr);
tcp_server.cpp-57-
tcp_server.cpp-58-      // Check for new (EPOLLIN) connections
tcp_server.cpp-59-      if (event.events & EPOLLIN) { // Check whether this event is in the EPOLLIN queue
tcp_server.cpp-60-        if (socket == &listener_socket_) {
tcp_server.cpp-61-          logger_.log("%:% %() % EPOLLIN listener_socket:%\n", __FILE__, __LINE__, __FUNCTION__,
tcp_server.cpp-62-                      Common::getCurrentTimeStr(&time_str_), socket->socket_fd_);
tcp_server.cpp-63-          have_new_connection = true;
tcp_server.cpp-64-          continue;
tcp_server.cpp-65-        }
tcp_server.cpp-66-        logger_.log("%:% %() % EPOLLIN socket:%\n", __FILE__, __LINE__, __FUNCTION__,
tcp_server.cpp-67-                    Common::getCurrentTimeStr(&time_str_), socket->socket_fd_);
tcp_server.cpp-68-        if (std::find(receive_sockets_.begin(), receive_sockets_.end(), socket) == receive_sockets_.end())
tcp_server.cpp-69-          receive_sockets_.push_back(socket);
tcp_server.cpp-70-      }
tcp_server.cpp-71-
tcp_server.cpp-72-      if (event.events & EPOLLOUT) {
tcp_server.cpp-73-        logger_.log("%:% %() % EPOLLOUT socket:%\n", __FILE__, __LINE__, __FUNCTION__,
tcp_server.cpp-74-                    Common::getCurrentTimeStr(&time_str_), socket->socket_fd_)
tcp_server.cpp-75-        if (std::find(send_sockets_.begin(), send_sockets_.end(), socket) == send_sockets_.end())
tcp_server.cpp-76-          send_sockets_.push_back(socket);
tcp_server.cpp-77-      }
tcp_server.cpp-78-
tcp_server.cpp-79-      if (event.events & (EPOLLERR | EPOLLHUP)) {
tcp_server.cpp-80-        logger_.log("%:% %() % EPOLLERR socket:%\n", __FILE__, __LINE__, __FUNCTION__,
tcp_server.cpp-81-                    Common::getCurrentTimeStr(&time_str_), socket->socket_fd_);
tcp_server.cpp-82-        if (std::find(receive_sockets_.begin(), receive_sockets_.end(), socket) == receive_sockets_.end())
tcp_server.cpp-83-          receive_sockets_.push_back(socket);
tcp_server.cpp-84-      }
tcp_server.cpp-85-    }
tcp_server.cpp-86-
tcp_server.cpp-87-      /*
tcp_server.cpp-88-          When have_new_connection is true, the kernel has a connection
tcp_server.cpp-89-          waiting in the listening socket's accept queue.
tcp_server.cpp-90-
tcp_server.cpp-91-          The TCP handshake has already been completed by the kernel.
tcp_server.cpp-92-
tcp_server.cpp-93-          accept() is a system call wrapper that retrieves the pending
tcp_server.cpp-94-          connection and returns the file descriptor of a new connected
tcp_server.cpp-95-          server-side socket.
tcp_server.cpp-96-
tcp_server.cpp-97-          In our example:
tcp_server.cpp-98-              Socket 5: listening socket.
tcp_server.cpp-99-              Socket 6: client-side connected socket.
tcp_server.cpp-100-             Socket 7: server-side connected socket returned by accept().
tcp_server.cpp-101-
tcp_server.cpp-102-         Sockets 6 and 7 can now exchange data in both directions, while
tcp_server.cpp-103-         socket 5 remains available to accept new connections.
tcp_server.cpp-104-
tcp_server.cpp-105-         The application then creates a TCPSocket object to manage
tcp_server.cpp-106-         socket 7, registers it with epoll, and adds it to receive_sockets_.
tcp_server.cpp-107-
tcp_server.cpp-108-         The while loop continues accepting pending connections until
tcp_server.cpp-109-         accept() returns -1, normally because the accept queue is empty
tcp_server.cpp-110-         and the listening socket is non-blocking.
tcp_server.cpp-111-     */
tcp_server.cpp-112-
tcp_server.cpp-113-    while (have_new_connection) {
tcp_server.cpp-114-      logger_.log("%:% %() % have_new_connection\n", __FILE__, __LINE__, __FUNCTION__,
tcp_server.cpp-115-                  Common::getCurrentTimeStr(&time_str_));
tcp_server.cpp-116-      sockaddr_storage addr; // imported struct
tcp_server.cpp-117-      socklen_t addr_len = sizeof(addr); // 128 bytes (size in memory is different than size of its contents)
tcp_server.cpp-118-      int fd = accept(listener_socket_.socket_fd_, reinterpret_cast<sockaddr *>(&addr), &addr_len);
tcp_server.cpp-119-      // this is a handle for the client socket and the new server-side socket connection
tcp_server.cpp-120-      if (fd == -1)
tcp_server.cpp-121-     /*
tcp_server.cpp-122-             Non-blocking means that a system call returns immediately if it cannot perform its operation without waiting.
tcp_server.cpp-123-             Since the listener socket will not wait if there is not client socket waiting in the accept queue, it will exit through here.
tcp_server.cpp-124-             If it were blocking, it'd wait for a new client socket arrive at the accept queue.
tcp_server.cpp-125-     */
tcp_server.cpp-126-     break;
tcp_server.cpp-127-
tcp_server.cpp-128-      ASSERT(setNonBlocking(fd) && disableNagle(fd),
tcp_server.cpp-129-             "Failed to set non-blocking or no-delay on socket:" + std::to_string(fd));
tcp_server.cpp-130-
tcp_server.cpp-131-      logger_.log("%:% %() % accepted socket:%\n", __FILE__, __LINE__, __FUNCTION__,
tcp_server.cpp-132-                  Common::getCurrentTimeStr(&time_str_), fd);
tcp_server.cpp-133-
tcp_server.cpp-134-      // the fd of the accepted connection receives a new socket instance in the application - although it's ready in the kernal (fd)
tcp_server.cpp-135-      auto socket = new TCPSocket(logger_);
tcp_server.cpp-136-      socket->socket_fd_ = fd;
tcp_server.cpp-137-      socket->recv_callback_ = recv_callback_;
tcp_server.cpp-138-      // this new server-side socket is added onto the epoll
tcp_server.cpp-139-      ASSERT(addToEpollList(socket), "Unable to add socket. error:" + std::string(std::strerror(errno)));
tcp_server.cpp-140-
tcp_server.cpp-141-      // redundant check to ensure the socket is part of the receive_sockets [other check is in the for loop]
tcp_server.cpp-142-      if (std::find(receive_sockets_.begin(), receive_sockets_.end(), socket) == receive_sockets_.end())
tcp_server.cpp-143-        receive_sockets_.push_back(socket);
tcp_server.cpp-144-    }
tcp_server.cpp-145-  }
tcp_server.cpp-146-}

# socket_example.cpp

  for (auto itr = 0; itr < 5; ++itr) {
    for (size_t i = 0; i < clients.size(); ++i) {
      // create the message
      const std::string client_msg = "CLIENT-[" + std::to_string(i) + "] : Sending " + std::to_string(itr * 100 + i);
      logger_.log("Sending TCPClient-[%] %\n", i, client_msg);
      // data is copied to the heap - specifically to the outbound vector initialized in TCPSocket constructor
      clients[i]->send(client_msg.data(), client_msg.length());
      // data leaves the userspace and goes to the kernel to be transferred between sockets.
      clients[i]->sendAndRecv();

      std::this_thread::sleep_for(500ms);
      server.poll();
      server.sendAndRecv();
    }
  }

# client send and sendAndRecv

tcp_socket.cpp:65:  auto TCPSocket::send(const void *data, size_t len) noexcept -> void {
tcp_socket.cpp-66-    // memcpy copies the data coming to the heap and occupies a size of len
tcp_socket.cpp-67-    memcpy(outbound_data_.data() + next_send_valid_index_, data, len);
tcp_socket.cpp-68-    // it updates the mem counter
tcp_socket.cpp-69-    next_send_valid_index_ += len;
tcp_socket.cpp-70-  }
tcp_socket.cpp-71-}

# server.poll()
tcp_server.cpp:43:  auto TCPServer::poll() noexcept -> void {
tcp_server.cpp-44-    const int max_events = 1 + send_sockets_.size() + receive_sockets_.size(); // 1 + 0 + 0 in first call from socket_example
tcp_server.cpp-45-
tcp_server.cpp-46-    /*
tcp_server.cpp-47-      Kernel, tell me which of my registered sockets have events available right now.
tcp_server.cpp-48-      That's the thing: there isn't any socket in the EPOLLIN queue at the moment, excep the listener_socket_
tcp_server.cpp:49:        The client sockets - even if they exist - were not yet registered in the epoll()
tcp_server.cpp-50-      This makes the for loop run once in the socket_example
tcp_server.cpp-51-    */
tcp_server.cpp-52-    const int n = epoll_wait(epoll_fd_, events_, max_events, 0);
tcp_server.cpp-53-    bool have_new_connection = false;
tcp_server.cpp-54-    for (int i = 0; i < n; ++i) {
tcp_server.cpp-55-      const auto &event = events_[i];
tcp_server.cpp-56-      auto socket = reinterpret_cast<TCPSocket *>(event.data.ptr);
tcp_server.cpp-57-
tcp_server.cpp-58-      // Check for new (EPOLLIN) connections
tcp_server.cpp-59-      if (event.events & EPOLLIN) { // Check whether this event is in the EPOLLIN queue
tcp_server.cpp-60-        if (socket == &listener_socket_) {
tcp_server.cpp-61-          logger_.log("%:% %() % EPOLLIN listener_socket:%\n", __FILE__, __LINE__, __FUNCTION__,
tcp_server.cpp-62-                      Common::getCurrentTimeStr(&time_str_), socket->socket_fd_);
tcp_server.cpp-63-          have_new_connection = true;
tcp_server.cpp-64-          continue;
tcp_server.cpp-65-        }
tcp_server.cpp-66-        logger_.log("%:% %() % EPOLLIN socket:%\n", __FILE__, __LINE__, __FUNCTION__,
tcp_server.cpp-67-                    Common::getCurrentTimeStr(&time_str_), socket->socket_fd_);
tcp_server.cpp-68-        if (std::find(receive_sockets_.begin(), receive_sockets_.end(), socket) == receive_sockets_.end())
tcp_server.cpp-69-          receive_sockets_.push_back(socket);
tcp_server.cpp-70-      }
tcp_server.cpp-71-
tcp_server.cpp-72-      if (event.events & EPOLLOUT) {
tcp_server.cpp-73-        logger_.log("%:% %() % EPOLLOUT socket:%\n", __FILE__, __LINE__, __FUNCTION__,
tcp_server.cpp-74-                    Common::getCurrentTimeStr(&time_str_), socket->socket_fd_);
tcp_server.cpp-75-        if (std::find(send_sockets_.begin(), send_sockets_.end(), socket) == send_sockets_.end())
tcp_server.cpp-76-          send_sockets_.push_back(socket);
tcp_server.cpp-77-      }
tcp_server.cpp-78-
tcp_server.cpp-79-      if (event.events & (EPOLLERR | EPOLLHUP)) {
tcp_server.cpp-80-        logger_.log("%:% %() % EPOLLERR socket:%\n", __FILE__, __LINE__, __FUNCTION__,
tcp_server.cpp-81-                    Common::getCurrentTimeStr(&time_str_), socket->socket_fd_);
tcp_server.cpp-82-        if (std::find(receive_sockets_.begin(), receive_sockets_.end(), socket) == receive_sockets_.end())
tcp_server.cpp-83-          receive_sockets_.push_back(socket);
tcp_server.cpp-84-      }
tcp_server.cpp-85-    }
tcp_server.cpp-86-
tcp_server.cpp-87-      /*
tcp_server.cpp-88-          When have_new_connection is true, the kernel has a connection
tcp_server.cpp-89-          waiting in the listening socket's accept queue.
tcp_server.cpp-90-
tcp_server.cpp-91-          The TCP handshake has already been completed by the kernel.
tcp_server.cpp-92-
tcp_server.cpp-93-          accept() is a system call wrapper that retrieves the pending
tcp_server.cpp-94-          connection and returns the file descriptor of a new connected
tcp_server.cpp-95-          server-side socket.
tcp_server.cpp-96-
tcp_server.cpp-97-          In our example:
tcp_server.cpp-98-              Socket 5: listening socket.
tcp_server.cpp-99-              Socket 6: client-side connected socket.
tcp_server.cpp-100-             Socket 7: server-side connected socket returned by accept().
tcp_server.cpp-101-
tcp_server.cpp-102-         Sockets 6 and 7 can now exchange data in both directions, while
tcp_server.cpp-103-         socket 5 remains available to accept new connections.
tcp_server.cpp-104-
tcp_server.cpp-105-         The application then creates a TCPSocket object to manage
tcp_server.cpp-106-         socket 7, registers it with epoll, and adds it to receive_sockets_.
tcp_server.cpp-107-
tcp_server.cpp-108-         The while loop continues accepting pending connections until
tcp_server.cpp-109-         accept() returns -1, normally because the accept queue is empty
tcp_server.cpp-110-         and the listening socket is non-blocking.
tcp_server.cpp-111-     */
tcp_server.cpp-112-
tcp_server.cpp-113-    while (have_new_connection) {
tcp_server.cpp-114-      logger_.log("%:% %() % have_new_connection\n", __FILE__, __LINE__, __FUNCTION__,
tcp_server.cpp-115-                  Common::getCurrentTimeStr(&time_str_));
tcp_server.cpp-116-      sockaddr_storage addr; // imported struct
tcp_server.cpp-117-      socklen_t addr_len = sizeof(addr); // 128 bytes (size in memory is different than size of its contents)
tcp_server.cpp-118-      int fd = accept(listener_socket_.socket_fd_, reinterpret_cast<sockaddr *>(&addr), &addr_len);
tcp_server.cpp-119-      // this is a handle for the client socket and the new server-side socket connection
tcp_server.cpp-120-      if (fd == -1)
tcp_server.cpp-121-     /*
tcp_server.cpp-122-             Non-blocking means that a system call returns immediately if it cannot perform its operation without waiting.
tcp_server.cpp-123-             Since the listener socket will not wait if there is not client socket waiting in the accept queue, it will exit through here.
tcp_server.cpp-124-             If it were blocking, it'd wait for a new client socket arrive at the accept queue.
tcp_server.cpp-125-     */
tcp_server.cpp-126-     break;
tcp_server.cpp-127-
tcp_server.cpp-128-      ASSERT(setNonBlocking(fd) && disableNagle(fd),
tcp_server.cpp-129-             "Failed to set non-blocking or no-delay on socket:" + std::to_string(fd));
tcp_server.cpp-130-
tcp_server.cpp-131-      logger_.log("%:% %() % accepted socket:%\n", __FILE__, __LINE__, __FUNCTION__,
tcp_server.cpp-132-                  Common::getCurrentTimeStr(&time_str_), fd);
tcp_server.cpp-133-
tcp_server.cpp-134-      // the fd of the accepted connection receives a new socket instance in the application - although it's ready in the kernal (fd)
tcp_server.cpp-135-      auto socket = new TCPSocket(logger_);
tcp_server.cpp-136-      socket->socket_fd_ = fd;
tcp_server.cpp-137-      socket->recv_callback_ = recv_callback_;
tcp_server.cpp-138-      // this new server-side socket is added onto the epoll
tcp_server.cpp-139-      ASSERT(addToEpollList(socket), "Unable to add socket. error:" + std::string(std::strerror(errno)));
tcp_server.cpp-140-
tcp_server.cpp-141-      // redundant check to ensure the socket is part of the receive_sockets [other check is in the for loop]
tcp_server.cpp-142-      if (std::find(receive_sockets_.begin(), receive_sockets_.end(), socket) == receive_sockets_.end())
tcp_server.cpp-143-        receive_sockets_.push_back(socket);
tcp_server.cpp-144-    }
tcp_server.cpp-145-  }
tcp_server.cpp-146-}

# server sendAndRecv

tcp_server.cpp:27:  auto TCPServer::sendAndRecv() noexcept -> void {
tcp_server.cpp-28-    auto recv = false;
tcp_server.cpp-29-
tcp_server.cpp-30-    std::for_each(receive_sockets_.begin(), receive_sockets_.end(), [&recv](auto socket) {
tcp_server.cpp:31:      recv |= socket->sendAndRecv();
tcp_server.cpp-32-    });
tcp_server.cpp-33-
tcp_server.cpp-34-    if (recv) // There were some events and they have all been dispatched, inform listener.
tcp_server.cpp-35-      recv_finished_callback_();
tcp_server.cpp-36-
tcp_server.cpp-37-    std::for_each(send_sockets_.begin(), send_sockets_.end(), [](auto socket) {
tcp_server.cpp:38:      socket->sendAndRecv();
tcp_server.cpp-39-    });
tcp_server.cpp-40-  }

```
