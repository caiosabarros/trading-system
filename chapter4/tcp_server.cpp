#include "tcp_server.h"

namespace Common {
  /// Add and remove socket file descriptors to and from the EPOLL list.
  auto TCPServer::addToEpollList(TCPSocket *socket) {
    epoll_event ev{EPOLLET | EPOLLIN, {reinterpret_cast<void *>(socket)}};
    return !epoll_ctl(epoll_fd_, EPOLL_CTL_ADD, socket->socket_fd_, &ev);
  }

  /// Start listening for connections on the provided interface and port.
  auto TCPServer::listen(const std::string &iface, int port) -> void {
    // epoll is a kernel mechanism that monitors sockets
    // epoll_create is a system call for the kernel to create the data structure instance representing epoll
    // epoll_fd_ is the app's reference to that instance
    epoll_fd_ = epoll_create(1);
    ASSERT(epoll_fd_ >= 0, "epoll_create() failed error:" + std::string(std::strerror(errno)));

    // listening is true here
    ASSERT(listener_socket_.connect("", iface, port, true) >= 0,
           "Listener socket failed to connect. iface:" + iface + " port:" + std::to_string(port) + " error:" +
           std::string(std::strerror(errno)));

    ASSERT(addToEpollList(&listener_socket_), "epoll_ctl() failed. error:" + std::string(std::strerror(errno)));
  }

  /// Publish outgoing data from the send buffer and read incoming data from the receive buffer.
  auto TCPServer::sendAndRecv() noexcept -> void {
    auto recv = false;

    std::for_each(receive_sockets_.begin(), receive_sockets_.end(), [&recv](auto socket) {
      recv |= socket->sendAndRecv();
    });

    if (recv) // There were some events and they have all been dispatched, inform listener.
      recv_finished_callback_();

    std::for_each(send_sockets_.begin(), send_sockets_.end(), [](auto socket) {
      socket->sendAndRecv();
    });
  }

  /// Check for new connections or dead connections and update containers that track the sockets.
  auto TCPServer::poll() noexcept -> void {
    const int max_events = 1 + send_sockets_.size() + receive_sockets_.size(); // 1 + 0 + 0 in first call from socket_example

    /*
  Kernel, tell me which of my registered sockets have events available right now.
  That's the thing: there isn't any socket in the EPOLLIN queue at the moment, excep the listener_socket_
        The client sockets - even if they exist - were not yet registered in the epoll()
  This makes the for loop run once in the socket_example
    */
    const int n = epoll_wait(epoll_fd_, events_, max_events, 0);
    bool have_new_connection = false;
    for (int i = 0; i < n; ++i) {
      const auto &event = events_[i];
      auto socket = reinterpret_cast<TCPSocket *>(event.data.ptr);

      // Check for new (EPOLLIN) connections
      if (event.events & EPOLLIN) { // Check whether this event is in the EPOLLIN queue
        if (socket == &listener_socket_) {
          logger_.log("%:% %() % EPOLLIN listener_socket:%\n", __FILE__, __LINE__, __FUNCTION__,
                      Common::getCurrentTimeStr(&time_str_), socket->socket_fd_);
          have_new_connection = true;
          continue;
        }
        logger_.log("%:% %() % EPOLLIN socket:%\n", __FILE__, __LINE__, __FUNCTION__,
                    Common::getCurrentTimeStr(&time_str_), socket->socket_fd_);
        if (std::find(receive_sockets_.begin(), receive_sockets_.end(), socket) == receive_sockets_.end())
          receive_sockets_.push_back(socket);
      }

      if (event.events & EPOLLOUT) {
        logger_.log("%:% %() % EPOLLOUT socket:%\n", __FILE__, __LINE__, __FUNCTION__,
                    Common::getCurrentTimeStr(&time_str_), socket->socket_fd_);
        if (std::find(send_sockets_.begin(), send_sockets_.end(), socket) == send_sockets_.end())
          send_sockets_.push_back(socket);
      }

      if (event.events & (EPOLLERR | EPOLLHUP)) {
        logger_.log("%:% %() % EPOLLERR socket:%\n", __FILE__, __LINE__, __FUNCTION__,
                    Common::getCurrentTimeStr(&time_str_), socket->socket_fd_);
        if (std::find(receive_sockets_.begin(), receive_sockets_.end(), socket) == receive_sockets_.end())
          receive_sockets_.push_back(socket);
      }
    }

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

    while (have_new_connection) {
      logger_.log("%:% %() % have_new_connection\n", __FILE__, __LINE__, __FUNCTION__,
                  Common::getCurrentTimeStr(&time_str_));
      sockaddr_storage addr; // imported struct
      socklen_t addr_len = sizeof(addr); // 128 bytes (size in memory is different than size of its contents)
      int fd = accept(listener_socket_.socket_fd_, reinterpret_cast<sockaddr *>(&addr), &addr_len);
      // this is a handle for the client socket and the new server-side socket connection
      if (fd == -1)
  /*
    Non-blocking means that a system call returns immediately if it cannot perform its operation without waiting.
    Since the listener socket will not wait if there is not client socket waiting in the accept queue, it will exit through here.
    If it were blocking, it'd wait for a new client socket arrive at the accept queue.
  */
  break;

      ASSERT(setNonBlocking(fd) && disableNagle(fd),
             "Failed to set non-blocking or no-delay on socket:" + std::to_string(fd));

      logger_.log("%:% %() % accepted socket:%\n", __FILE__, __LINE__, __FUNCTION__,
                  Common::getCurrentTimeStr(&time_str_), fd);

      // the fd of the accepted connection receives a new socket instance in the application - although it's ready in the kernal (fd)
      auto socket = new TCPSocket(logger_);
      socket->socket_fd_ = fd;
      socket->recv_callback_ = recv_callback_;
      // this new server-side socket is added onto the epoll
      ASSERT(addToEpollList(socket), "Unable to add socket. error:" + std::string(std::strerror(errno)));

      // redundant check to ensure the socket is part of the receive_sockets [other check is in the for loop]
      if (std::find(receive_sockets_.begin(), receive_sockets_.end(), socket) == receive_sockets_.end())
        receive_sockets_.push_back(socket);
    }
  }
}
