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

A TCPSocket is a just a C++ object of a class that starts two data vector buffers (incoming and outbound buffers) of 64MB each. 
```shell
TCPServer server(logger_); # socket_example.cpp

tcp_server.h:8:    explicit TCPServer(Logger &logger)
tcp_server.h-9-        : listener_socket_(logger), logger_(logger) {
tcp_server.h-10-    }

tcp_server.h:30:    TCPSocket listener_socket_;

server.recv_callback_ = tcpServerRecvCallback;
```

Attributes for the class are set
```shell
# attributes below

tcp_socket.h:55:    std::function<void(TCPSocket *s, Nanos rx_time)> recv_callback_ = nullptr;

server.recv_finished_callback_ = tcpServerRecvFinishedCallback

tcp_server.h:40:    std::function<void()> recv_finished_callback_ = nullptr;
```

Function calls begin. The TCPServer class differs from the TCPSocket class in which the TCPServer is a TCPSocket class with additional methods (poll(), different sendAndRecv(), time_str and events. When the server begins to listen, it does the following:
- it creates an epoll data structure instance from the kernel.
- it calls connect with the is_listening = true.
- a new socket is created using the syscall wrapper socket(
- non-blocking is set (wait for a connection) and disableNagle (gather packets before sending) as well.
- the listening socket is bound to the specific ip and port in the specified (lo=loopback) network.
- the listening socket is also added to the Epoll list.
```shell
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
tcp_server.cpp-22-
tcp_server.cpp:23:    ASSERT(addToEpollList(&listener_socket_), "epoll_ctl() failed. error:" + std::string(std::strerror(errno)));
tcp_server.cpp-24-  }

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
socket_utils.h-120-
socket_utils.h-121-      if (!socket_cfg.is_listening_) {
socket_utils.h-122-     // system call that lets the kernel find the listening socket for this socket to connect to
socket_utils.h-123-        ASSERT(connect(socket_fd, rp->ai_addr, rp->ai_addrlen) != 1, "connect() failed. errno:" + std::string(strerror(errno)));
socket_utils.h-124-      }
socket_utils.h-125-
socket_utils.h-126-      if (socket_cfg.is_listening_) { // allow re-using the address in the call to bind()
socket_utils.h-127-        ASSERT(setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char *>(&one), sizeof(one)) == 0, "setsockopt() SO_REUSEADDR failed. errno:" + std::string(strerror(errno)));
socket_utils.h-128-      }
socket_utils.h-129-
socket_utils.h-130-      if (socket_cfg.is_listening_) {
socket_utils.h-131-        // bind to the specified port number.
socket_utils.h-132-        const sockaddr_in addr{AF_INET, htons(socket_cfg.port_), {htonl(INADDR_ANY)}, {}};
socket_utils.h-133-        ASSERT(bind(socket_fd, socket_cfg.is_udp_ ? reinterpret_cast<const struct sockaddr *>(&addr) : rp->ai_addr, sizeof(addr)) == 0, "bind() failed. errno:%" + std::string(strerror(errno)));
socket_utils.h-134-      }
socket_utils.h-135-
socket_utils.h-136-      if (!socket_cfg.is_udp_ && socket_cfg.is_listening_) { // listen for incoming TCP connections.
socket_utils.h-137-        ASSERT(listen(socket_fd, MaxTCPServerBacklog) == 0, "listen() failed. errno:" + std::string(strerror(errno)));
socket_utils.h-138-      }
socket_utils.h-139-
socket_utils.h-140-      if (socket_cfg.needs_so_timestamp_) { // enable software receive timestamps.
socket_utils.h-141-        ASSERT(setSOTimestamp(socket_fd), "setSOTimestamp() failed. errno:" + std::string(strerror(errno)));
socket_utils.h-142-      }
socket_utils.h-143-    }
socket_utils.h-144-
socket_utils.h-145-    return socket_fd;
socket_utils.h-146-  }
socket_utils.h-147-}
```
After the server-side socket is created - which will listen at its own endpoint - the client sockets are created. They follow the same function for creation, which is
the connect function, but with the caveat that they are set to false on their listening modes. This makes them be created as sockets throough low-level syscalls - wrapped in C++. They will also start a connection through the `connect(` call. This establishes the TCP handshake with the server-side socket. All about this connection is handled by the OS kernel. However, the client socket cannot connect directly with the server-side socket because the server-side socket needs to be open to listen to new, incoming connections. Hence, a new server-side socket must be created in the file descriptor of that connection. This is done in the poll() function. 
```shell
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
socket_utils.h-120-
socket_utils.h-121-      if (!socket_cfg.is_listening_) {
socket_utils.h-122-     // system call that lets the kernel find the listening socket for this socket to connect to
socket_utils.h-123-        ASSERT(connect(socket_fd, rp->ai_addr, rp->ai_addrlen) != 1, "connect() failed. errno:" + std::string(strerror(errno)));
socket_utils.h-124-      }
socket_utils.h-125-
socket_utils.h-126-      if (socket_cfg.is_listening_) { // allow re-using the address in the call to bind()
socket_utils.h-127-        ASSERT(setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char *>(&one), sizeof(one)) == 0, "setsockopt() SO_REUSEADDR failed. errno:" + std::string(strerror(errno)));
socket_utils.h-128-      }
socket_utils.h-129-
socket_utils.h-130-      if (socket_cfg.is_listening_) {
socket_utils.h-131-        // bind to the specified port number.
socket_utils.h-132-        const sockaddr_in addr{AF_INET, htons(socket_cfg.port_), {htonl(INADDR_ANY)}, {}};
socket_utils.h-133-        ASSERT(bind(socket_fd, socket_cfg.is_udp_ ? reinterpret_cast<const struct sockaddr *>(&addr) : rp->ai_addr, sizeof(addr)) == 0, "bind() failed. errno:%" + std::string(strerror(errno)));
socket_utils.h-134-      }
socket_utils.h-135-
socket_utils.h-136-      if (!socket_cfg.is_udp_ && socket_cfg.is_listening_) { // listen for incoming TCP connections.
socket_utils.h-137-        ASSERT(listen(socket_fd, MaxTCPServerBacklog) == 0, "listen() failed. errno:" + std::string(strerror(errno)));
socket_utils.h-138-      }
socket_utils.h-139-
socket_utils.h-140-      if (socket_cfg.needs_so_timestamp_) { // enable software receive timestamps.
socket_utils.h-141-        ASSERT(setSOTimestamp(socket_fd), "setSOTimestamp() failed. errno:" + std::string(strerror(errno)));
socket_utils.h-142-      }
socket_utils.h-143-    }
socket_utils.h-144-
socket_utils.h-145-    return socket_fd;
socket_utils.h-146-  }
socket_utils.h-147-}
```
The server.poll() function is interesting because it checks with the kernel whether any sockets are flagged EPOLLIN for connections with the server-side socket. The epoll_wait returns quickly with a 0 timeout with the results. By now, in the first iteration, remember that EPOLLIN only has registered the server-side socket (in the TCPServer::listen fn) and the client sockets are not registered. As send_sockets and receive_sockets have both a size of 0, the first iteration will only contain n = 1 = listener_socket. A log will be emitted, the have_new_connection flag will be set to true and the while loop will break out because fd = -1, as there are no incoming socket connections in the acceptance queue. Yes, although the server has listened and establis the client has established a TCP handshake with the server, the client still needs to be accepted, which is basically generating a file descriptor for the connection, as the listening server cannot stop to focus on a connection and miss the other ones. 
```shell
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
tcp_server.cpp-126-     break; # BREAK HAPPENS HERE <-------------------BREAK----------------------------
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
```

Now, it's the turn for clients to get accepted. But first, they have their `client_msg` data copied from the program onto the heap in the outbound_data vector that had been 
initialized earlier. Once that is done, the sendAndRecv() is called. 
```shell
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
```

recvmsg() is the system call wrapper that actually transfers incoming data from kernel space into userspace.
This is why receiving before sending is particularly useful: the function can receive a message, construct a response through the callback, and send that response in the same invocation.
```shell
tcp_socket.cpp:31:      auto TCPSocket::sendAndRecv() noexcept -> bool {
tcp_socket.cpp-32-
tcp_socket.cpp-33-          // ============================================================
tcp_socket.cpp-34-          // 1. PREPARE MEMORY TO RECEIVE METADATA
tcp_socket.cpp-35-          // ============================================================
tcp_socket.cpp-36-
tcp_socket.cpp-37-          // Allocate a character array in userspace (typically on the stack).
tcp_socket.cpp-38-          // This array will receive ancillary data (metadata) from the kernel.
tcp_socket.cpp-39-          //
tcp_socket.cpp-40-          // CMSG_SPACE calculates the memory required to store:
tcp_socket.cpp-41-          //   - The control message header (cmsghdr).
tcp_socket.cpp-42-          //   - The timestamp structure (timeval).
tcp_socket.cpp-43-          //   - Any necessary alignment padding.
tcp_socket.cpp-44-          char ctrl[CMSG_SPACE(sizeof(struct timeval))];
tcp_socket.cpp-45-
tcp_socket.cpp-46-          // Interpret the beginning of the ctrl array as a control
tcp_socket.cpp-47-          // message header so that its individual fields can be accessed.
tcp_socket.cpp-48-          //
tcp_socket.cpp-49-          // No data is copied or transferred here.
tcp_socket.cpp-50-          // This only changes how the memory address is interpreted.
tcp_socket.cpp-51-          auto cmsg = reinterpret_cast<struct cmsghdr *>(&ctrl);
tcp_socket.cpp-52-
tcp_socket.cpp-53-
tcp_socket.cpp-54-          // ============================================================
tcp_socket.cpp-55-          // 2. PREPARE MEMORY TO RECEIVE ACTUAL TCP DATA
tcp_socket.cpp-56-          // ============================================================
tcp_socket.cpp-57-
tcp_socket.cpp-58-          // iovec is a structure that tells the kernel:
tcp_socket.cpp-59-          //   1. Where to write the incoming data.
tcp_socket.cpp-60-          //   2. How many bytes it is allowed to write.
tcp_socket.cpp-61-          //
tcp_socket.cpp-62-          // inbound_data_ is the preallocated 64 MiB vector on the heap.
tcp_socket.cpp-63-          //
tcp_socket.cpp-64-          // next_rcv_valid_index_ indicates how many valid bytes are
tcp_socket.cpp-65-          // already stored in the vector and where new data should begin.
tcp_socket.cpp-66-          //
tcp_socket.cpp-67-          // TCPBufferSize - next_rcv_valid_index_ gives the remaining
tcp_socket.cpp-68-          // space available in the inbound buffer.
tcp_socket.cpp-69-          iovec iov{
tcp_socket.cpp-70-              inbound_data_.data() + next_rcv_valid_index_,
tcp_socket.cpp-71-              TCPBufferSize - next_rcv_valid_index_
tcp_socket.cpp-72-          };
tcp_socket.cpp-73-
tcp_socket.cpp-74-
tcp_socket.cpp-75-          // ============================================================
tcp_socket.cpp-76-          // 3. DESCRIBE ALL MEMORY DESTINATIONS TO THE KERNEL
tcp_socket.cpp-77-          // ============================================================
tcp_socket.cpp-78-
tcp_socket.cpp-79-          // msghdr is a structure passed to recvmsg() that describes
tcp_socket.cpp-80-          // where the kernel should store the information it returns.
tcp_socket.cpp-81-          //
tcp_socket.cpp-82-          // It contains pointers to our previously prepared buffers.
tcp_socket.cpp-83-          // It does not contain the actual incoming message itself.
tcp_socket.cpp-84-          msghdr msg{
tcp_socket.cpp-85-              &socket_attrib_,        // Buffer for source address information.
tcp_socket.cpp-86-              sizeof(socket_attrib_), // Size of the address buffer.
tcp_socket.cpp-87-              &iov,                   // Where to store the actual TCP data.
tcp_socket.cpp-88-              1,                      // Number of iovec structures provided.
tcp_socket.cpp-89-              ctrl,                   // Where to store ancillary data.
tcp_socket.cpp-90-              sizeof(ctrl),           // Available space for ancillary data.
tcp_socket.cpp-91-              0                       // Output flags, initially zero.
tcp_socket.cpp-92-          };
tcp_socket.cpp-93-
tcp_socket.cpp-94-
tcp_socket.cpp-95-          // ============================================================
tcp_socket.cpp-96-          // 4. RECEIVE DATA FROM THE KERNEL
tcp_socket.cpp-97-          // ============================================================
tcp_socket.cpp-98-
tcp_socket.cpp-99-          // recvmsg() is a system call wrapper that asks the kernel
tcp_socket.cpp-100-         // to retrieve incoming data associated with socket_fd_.
tcp_socket.cpp-101-         //
tcp_socket.cpp-102-         // The kernel copies:
tcp_socket.cpp-103-         //   - Actual TCP data into inbound_data_ through iov.
tcp_socket.cpp-104-         //   - Available ancillary data into ctrl.
tcp_socket.cpp-105-         //
tcp_socket.cpp-106-         // MSG_DONTWAIT makes this operation non-blocking.
tcp_socket.cpp-107-         // The thread does not wait for data to become available.
tcp_socket.cpp-108-         //
tcp_socket.cpp-109-         // Possible return values:
tcp_socket.cpp-110-         //   > 0 : Number of payload bytes successfully received.
tcp_socket.cpp-111-         //   = 0 : Peer closed its sending direction (normally).
tcp_socket.cpp-112-         //   = -1: No data available or another error occurred.
tcp_socket.cpp-113-         const auto read_size = recvmsg(socket_fd_, &msg, MSG_DONTWAIT);
tcp_socket.cpp-114-
tcp_socket.cpp-115-
tcp_socket.cpp-116-         // Only process incoming data if at least one byte was received.
tcp_socket.cpp-117-         if (read_size > 0) {
tcp_socket.cpp-118-
tcp_socket.cpp-119-             // Update the number of valid bytes in the inbound buffer.
tcp_socket.cpp-120-             //
tcp_socket.cpp-121-             // This also determines where subsequent incoming data
tcp_socket.cpp-122-             // should be written.
tcp_socket.cpp-123-             next_rcv_valid_index_ += read_size;
tcp_socket.cpp-124-
tcp_socket.cpp-125-
tcp_socket.cpp-126-             // ========================================================
tcp_socket.cpp-127-             // 5. EXTRACT THE KERNEL RECEPTION TIMESTAMP
tcp_socket.cpp-128-             // ========================================================
tcp_socket.cpp-129-
tcp_socket.cpp-130-             // Variable that will hold the kernel reception timestamp
tcp_socket.cpp-131-             // converted into nanoseconds.
tcp_socket.cpp-132-             // Remains zero if the expected timestamp is not extracted.
tcp_socket.cpp-133-             Nanos kernel_time = 0;
tcp_socket.cpp-134-
tcp_socket.cpp-135-             // Structure that will hold the original timestamp.
tcp_socket.cpp-136-             // timeval contains two members:
tcp_socket.cpp-137-             //   tv_sec  : seconds.
tcp_socket.cpp-138-             //   tv_usec : microseconds.
tcp_socket.cpp-139-             timeval time_kernel;
tcp_socket.cpp-140-
tcp_socket.cpp-141-             // Check whether the control message contains the expected
tcp_socket.cpp-142-             // kernel-generated reception timestamp.
tcp_socket.cpp-143-             //
tcp_socket.cpp-144-             // SOL_SOCKET:
tcp_socket.cpp-145-             //   The metadata belongs to the socket level.
tcp_socket.cpp-146-             //
tcp_socket.cpp-147-             // SCM_TIMESTAMP:
tcp_socket.cpp-148-             //   The metadata represents a reception timestamp.
tcp_socket.cpp-149-             //
tcp_socket.cpp-150-             // CMSG_LEN(sizeof(time_kernel)):
tcp_socket.cpp-151-             //   Verify that the control message has the expected size,
tcp_socket.cpp-152-             //   including its header and timestamp data.
tcp_socket.cpp-153-             //
tcp_socket.cpp-154-             // This length is unrelated to the size of the TCP payload.
tcp_socket.cpp-155-             if (cmsg->cmsg_level == SOL_SOCKET &&
tcp_socket.cpp-156-                 cmsg->cmsg_type == SCM_TIMESTAMP &&
tcp_socket.cpp-157-                 cmsg->cmsg_len == CMSG_LEN(sizeof(time_kernel))) {
tcp_socket.cpp-158-
tcp_socket.cpp-159-                 // CMSG_DATA(cmsg) returns a pointer to the actual
tcp_socket.cpp-160-                 // ancillary data, skipping the control message header.
tcp_socket.cpp-161-                 //
tcp_socket.cpp-162-                 // memcpy copies the timestamp bytes from ctrl into
tcp_socket.cpp-163-                 // the time_kernel structure.
tcp_socket.cpp-164-                 //
tcp_socket.cpp-165-                 // This is a userspace-to-userspace memory copy.
tcp_socket.cpp-166-                 // The timestamp was already retrieved from the kernel
tcp_socket.cpp-167-                 // during recvmsg().
tcp_socket.cpp-168-                 memcpy(&time_kernel, CMSG_DATA(cmsg), sizeof(time_kernel));
tcp_socket.cpp-169-
tcp_socket.cpp-170-                 // Convert both components of the timestamp into
tcp_socket.cpp-171-                 // nanoseconds and combine them.
tcp_socket.cpp-172-                 //
tcp_socket.cpp-173-                 // 1 second      = 1,000,000,000 nanoseconds.
tcp_socket.cpp-174-                 // 1 microsecond =         1,000 nanoseconds.
tcp_socket.cpp-175-                 kernel_time = time_kernel.tv_sec * NANOS_TO_SECS
tcp_socket.cpp-176-                             + time_kernel.tv_usec * NANOS_TO_MICROS;
tcp_socket.cpp-177-             }
tcp_socket.cpp-178-
tcp_socket.cpp-179-
tcp_socket.cpp-180-             // ========================================================
tcp_socket.cpp-181-             // 6. MEASURE AND LOG THE RECEPTION DELAY
tcp_socket.cpp-182-             // ========================================================
tcp_socket.cpp-183-
tcp_socket.cpp-184-             // Obtain the current time from the application's perspective,
tcp_socket.cpp-185-             // after the incoming data has been retrieved.
tcp_socket.cpp-186-             const auto user_time = getCurrentNanos();
tcp_socket.cpp-187-
tcp_socket.cpp-188-             // Log:
tcp_socket.cpp-189-             //   socket : File descriptor of the receiving socket.
tcp_socket.cpp-190-             //   len    : Total valid bytes in the inbound buffer.
tcp_socket.cpp-191-             //   utime  : Application timestamp.
tcp_socket.cpp-192-             //   ktime  : Kernel reception timestamp.
tcp_socket.cpp-193-             //   diff   : Difference between these two timestamps.
tcp_socket.cpp-194-             //
tcp_socket.cpp-195-             // When both timestamps are valid and comparable, this
tcp_socket.cpp-196-             // difference estimates the kernel-to-application delay,
tcp_socket.cpp-197-             // rather than the network transmission latency.
tcp_socket.cpp-198-             logger_.log("%:% %() % read socket:% len:% utime:% ktime:% diff:%\n",
tcp_socket.cpp-199-                         __FILE__, __LINE__, __FUNCTION__,
tcp_socket.cpp-200-                         Common::getCurrentTimeStr(&time_str_),
tcp_socket.cpp-201-                         socket_fd_,
tcp_socket.cpp-202-                         next_rcv_valid_index_,
tcp_socket.cpp-203-                         user_time,
tcp_socket.cpp-204-                         kernel_time,
tcp_socket.cpp-205-                         (user_time - kernel_time));
tcp_socket.cpp-206-
tcp_socket.cpp-207-
tcp_socket.cpp-208-             // ========================================================
tcp_socket.cpp-209-             // 7. PROCESS THE RECEIVED DATA
tcp_socket.cpp-210-             // ========================================================
tcp_socket.cpp-211-
tcp_socket.cpp-212-             // Execute the receive callback previously registered
tcp_socket.cpp-213-             // for this TCPSocket.
tcp_socket.cpp-214-             //
tcp_socket.cpp-215-             // "this" is a pointer to the current TCPSocket object,
tcp_socket.cpp-216-             // allowing the callback to access its inbound buffer,
tcp_socket.cpp-217-             // outbound buffer, file descriptor and other members.
tcp_socket.cpp-218-             //
tcp_socket.cpp-219-             // In socket_example.cpp, the server's callback:
tcp_socket.cpp-220-             //   1. Reads the message from inbound_data_.
tcp_socket.cpp-221-             //   2. Resets next_rcv_valid_index_.
tcp_socket.cpp-222-             //   3. Constructs a reply.
tcp_socket.cpp-223-             //   4. Calls TCPSocket::send() to copy the reply into
tcp_socket.cpp-224-             //      outbound_data_.
tcp_socket.cpp-225-             //
tcp_socket.cpp-226-             // The callback executes synchronously on the same thread
tcp_socket.cpp:227:             // that called sendAndRecv().
tcp_socket.cpp-228-             recv_callback_(this, kernel_time);
tcp_socket.cpp-229-         }
tcp_socket.cpp-230-
tcp_socket.cpp-231-
tcp_socket.cpp-232-         // ============================================================
tcp_socket.cpp-233-         // 8. SEND OUTGOING DATA TO THE KERNEL
tcp_socket.cpp-234-         // ============================================================
tcp_socket.cpp-235-
tcp_socket.cpp-236-         // Check whether the application's outbound buffer contains
tcp_socket.cpp-237-         // any valid bytes waiting to be sent.
tcp_socket.cpp-238-         //
tcp_socket.cpp:239:         // These bytes may have been placed there before sendAndRecv()
tcp_socket.cpp-240-         // was called, or by the receive callback executed above.
tcp_socket.cpp-241-         if (next_send_valid_index_ > 0) {
tcp_socket.cpp-242-
tcp_socket.cpp-243-             // ::send() is a system call wrapper that attempts to transfer
tcp_socket.cpp-244-             // outgoing data from the application's outbound vector
tcp_socket.cpp-245-             // (heap memory in userspace) to the kernel's socket send path.
tcp_socket.cpp-246-             //
tcp_socket.cpp-247-             // The kernel subsequently handles TCP transmission.
tcp_socket.cpp-248-             //
tcp_socket.cpp-249-             // Arguments:
tcp_socket.cpp-250-             //   socket_fd_:
tcp_socket.cpp-251-             //     Identifies the kernel socket through which to send.
tcp_socket.cpp-252-             //
tcp_socket.cpp-253-             //   outbound_data_.data():
tcp_socket.cpp-254-             //     Address of the first byte of the outbound buffer.
tcp_socket.cpp-255-             //
tcp_socket.cpp-256-             //   next_send_valid_index_:
tcp_socket.cpp-257-             //     Number of valid outgoing bytes to send.
tcp_socket.cpp-258-             //
tcp_socket.cpp-259-             //   MSG_DONTWAIT:
tcp_socket.cpp-260-             //     Do not wait for the kernel socket to become writable.
tcp_socket.cpp-261-             //
tcp_socket.cpp-262-             //   MSG_NOSIGNAL:
tcp_socket.cpp-263-             //     Prevent SIGPIPE from being generated if the connection
tcp_socket.cpp-264-             //     is broken and sending results in EPIPE.
tcp_socket.cpp-265-             //
tcp_socket.cpp-266-             // The return value n is the number of bytes accepted by
tcp_socket.cpp-267-             // the kernel, or -1 if an error occurred.
tcp_socket.cpp-268-             const auto n = ::send(
tcp_socket.cpp-269-                 socket_fd_,
tcp_socket.cpp-270-                 outbound_data_.data(),
tcp_socket.cpp-271-                 next_send_valid_index_,
tcp_socket.cpp-272-                 MSG_DONTWAIT | MSG_NOSIGNAL
tcp_socket.cpp-273-             );
tcp_socket.cpp-274-
tcp_socket.cpp-275-             // Log the result of the send operation.
tcp_socket.cpp-276-             // A successful send does not necessarily mean that the
tcp_socket.cpp-277-             // receiving application has already read the data.
tcp_socket.cpp-278-             logger_.log("%:% %() % send socket:% len:%\n",
tcp_socket.cpp-279-                         __FILE__, __LINE__, __FUNCTION__,
tcp_socket.cpp-280-                         Common::getCurrentTimeStr(&time_str_),
tcp_socket.cpp-281-                         socket_fd_, n);
tcp_socket.cpp-282-         }
tcp_socket.cpp-283-
tcp_socket.cpp-284-
tcp_socket.cpp-285-         // ============================================================
tcp_socket.cpp-286-         // 9. RESET THE OUTBOUND BUFFER INDEX
tcp_socket.cpp-287-         // ============================================================
tcp_socket.cpp-288-
tcp_socket.cpp-289-         // Mark the outbound buffer as containing zero valid bytes.
tcp_socket.cpp-290-         //
tcp_socket.cpp-291-         // This does NOT erase, resize or deallocate the vector.
tcp_socket.cpp-292-         // Its 64 MiB of allocated storage remains available.
tcp_socket.cpp-293-         //
tcp_socket.cpp-294-         // The next call to TCPSocket::send() will start copying
tcp_socket.cpp-295-         // outgoing data from the beginning of the vector again.
tcp_socket.cpp-296-         //
tcp_socket.cpp-297-         // WARNING: This implementation resets the index even if
tcp_socket.cpp-298-         // ::send() failed or accepted only part of the outgoing data.
tcp_socket.cpp-299-         next_send_valid_index_ = 0;
tcp_socket.cpp-300-
tcp_socket.cpp-301-
tcp_socket.cpp-302-         // ============================================================
tcp_socket.cpp-303-         // 10. REPORT WHETHER INCOMING DATA WAS RECEIVED
tcp_socket.cpp-304-         // ============================================================
tcp_socket.cpp-305-
tcp_socket.cpp-306-         // Return true if at least one byte was received.
tcp_socket.cpp-307-         // Otherwise, return false.
tcp_socket.cpp-308-         //
tcp_socket.cpp-309-         // This return value indicates reception success,
tcp_socket.cpp-310-         // not transmission success.
tcp_socket.cpp-311-         return (read_size > 0);
tcp_socket.cpp-312-     }
tcp_socket.cpp-313-
tcp_socket.cpp-314-  /// Write outgoing data to the send buffers (outbound_data_) that initialized in the constructor of TCPSocket class
tcp_socket.cpp-315-  /// with TCPBufferSize of storage (64MiB)
tcp_socket.cpp-316-  auto TCPSocket::send(const void *data, size_t len) noexcept -> void {
tcp_socket.cpp-317-    // memcpy copies the data coming to the heap and occupies a size of len
tcp_socket.cpp-318-    memcpy(outbound_data_.data() + next_send_valid_index_, data, len);
tcp_socket.cpp-319-    // it updates the mem counter
tcp_socket.cpp-320-    next_send_valid_index_ += len;
tcp_socket.cpp-321-  }
tcp_socket.cpp-322-}
```
```shell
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
In socket_example.cpp, the main execution flow is:

Client: send() copies the message into its outbound buffer.

Client: sendAndRecv() checks for incoming data and then transmits the outgoing message.

Server: poll() checks whether any registered sockets have events ready.

Server: sendAndRecv() receives the client's message, executes the callback that prepares a reply, and transmits that reply.

Client: During its next sendAndRecv() call, receives the server's previous reply and sends its next message.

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
