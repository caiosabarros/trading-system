#include "common/logging.h"
#include "common/tcp_server.h"
#include "common/time_utils.h"

int main(int, char**) {
  using namespace Common;

  std::string time_str_;
  Logger logger_("socket_example.log");

  auto tcpServerRecvCallback = [&](TCPSocket* socket, Nanos rx_time) noexcept {
    logger_.log("TCPServer::defaultRecvCallback() socket:% len:% rx:%\n",
                socket->socket_fd_, socket->next_rcv_valid_index_, rx_time);

    const std::string reply = "TCPServer received msg:" + std::string(socket->inbound_data_.data(), socket->next_rcv_valid_index_);
    socket->next_rcv_valid_index_ = 0;

    socket->send(reply.data(), reply.length());
  };

  auto tcpServerRecvFinishedCallback = [&]() noexcept {
    logger_.log("TCPServer::defaultRecvFinishedCallback()\n");
  };

  auto tcpClientRecvCallback = [&](TCPSocket* socket, Nanos rx_time) noexcept {
    const std::string recv_msg = std::string(socket->inbound_data_.data(), socket->next_rcv_valid_index_);
    socket->next_rcv_valid_index_ = 0;

    logger_.log("TCPSocket::defaultRecvCallback() socket:% len:% rx:% msg:%\n",
                socket->socket_fd_, socket->next_rcv_valid_index_, rx_time, recv_msg);
  };

  const std::string iface = "lo";
  const std::string ip = "127.0.0.1";
  const int port = 12345;

  logger_.log("Creating TCPServer on iface:% port:%\n", iface, port);
  // Create the C++ application TCPServer/TCPSocket object with inbound and outbound data buffers and a logger.
  TCPServer server(logger_);
  // set the attributes for the class obj
  server.recv_callback_ = tcpServerRecvCallback;
  server.recv_finished_callback_ = tcpServerRecvFinishedCallback;
  /*
  1. It performs a system call to the kernel to create an epoll data struct instance
  2. It calls createSocket, which in turn:
    - assigns IP according to the interface, if it hasn't received one yet
    - set flags (IS_PASSIVE, IS_TCP, etc.)
    - getaddrinfo
    - binds (system call) the listening socket to the specific addr (ip + port + etc)
    - opens the socket to listen (system call) for incoming connections
  3. createSocket returns a positive socket descriptor if successful.
  */
  server.listen(iface, port);

  // vector of fixed-size pointers to the TCPSocket class
  std::vector<TCPSocket*> clients(5);

  for (size_t i = 0; i < clients.size(); ++i) {
    // it creates the logger thread and the data buffers for each
    // because the logger is a reference (&logger) in the TCPSocket class,
    // all the sockets will refer to the same logger thread (logger_ created here)
    // Although all sockets main be alive simultenously, the main thread is the one that executed sequencial instructions on them all
    clients[i] = new TCPSocket(logger_);
    clients[i]->recv_callback_ = tcpClientRecvCallback;

    logger_.log("Connecting TCPClient-[%] on ip:% iface:% port:%\n", i, ip, iface, port);
    /*
  sockets are created, but not on listening mode
  sockets are created on the kernel using the socket() system call wrapper
  sockets find the listening socket through the kernel && perform the TCP handshake
    */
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

  using namespace std::literals::chrono_literals;

  /*
  After all connections have been established in the client and server-side,
  Data exchange happens.
  */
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

  return 0;
}
