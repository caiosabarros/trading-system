#include "tcp_socket.h"

namespace Common {
  /// Create TCPSocket with provided attributes to either listen-on / connect-to.
  auto TCPSocket::connect(const std::string &ip, const std::string &iface, int port, bool is_listening) -> int {
    // Note that needs_so_timestamp=true for FIFOSequencer.
    const SocketCfg socket_cfg{ip, iface, port, false, is_listening, true};
    socket_fd_ = createSocket(logger_, socket_cfg);

    socket_attrib_.sin_addr.s_addr = INADDR_ANY;
    socket_attrib_.sin_port = htons(port);
    socket_attrib_.sin_family = AF_INET;

    return socket_fd_;
  }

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
  auto TCPSocket::sendAndRecv() noexcept -> bool {

      // ============================================================
      // 1. PREPARE MEMORY TO RECEIVE METADATA
      // ============================================================

      // Allocate a character array in userspace (typically on the stack).
      // This array will receive ancillary data (metadata) from the kernel.
      //
      // CMSG_SPACE calculates the memory required to store:
      //   - The control message header (cmsghdr).
      //   - The timestamp structure (timeval).
      //   - Any necessary alignment padding.
      char ctrl[CMSG_SPACE(sizeof(struct timeval))];

      // Interpret the beginning of the ctrl array as a control
      // message header so that its individual fields can be accessed.
      //
      // No data is copied or transferred here.
      // This only changes how the memory address is interpreted.
      auto cmsg = reinterpret_cast<struct cmsghdr *>(&ctrl);


      // ============================================================
      // 2. PREPARE MEMORY TO RECEIVE ACTUAL TCP DATA
      // ============================================================

      // iovec is a structure that tells the kernel:
      //   1. Where to write the incoming data.
      //   2. How many bytes it is allowed to write.
      //
      // inbound_data_ is the preallocated 64 MiB vector on the heap.
      //
      // next_rcv_valid_index_ indicates how many valid bytes are
      // already stored in the vector and where new data should begin.
      //
      // TCPBufferSize - next_rcv_valid_index_ gives the remaining
      // space available in the inbound buffer.
      iovec iov{
          inbound_data_.data() + next_rcv_valid_index_,
          TCPBufferSize - next_rcv_valid_index_
      };


      // ============================================================
      // 3. DESCRIBE ALL MEMORY DESTINATIONS TO THE KERNEL
      // ============================================================

      // msghdr is a structure passed to recvmsg() that describes
      // where the kernel should store the information it returns.
      //
      // It contains pointers to our previously prepared buffers.
      // It does not contain the actual incoming message itself.
      msghdr msg{
          &socket_attrib_,        // Buffer for source address information.
          sizeof(socket_attrib_), // Size of the address buffer.
          &iov,                   // Where to store the actual TCP data.
          1,                      // Number of iovec structures provided.
          ctrl,                   // Where to store ancillary data.
          sizeof(ctrl),           // Available space for ancillary data.
          0                       // Output flags, initially zero.
      };


      // ============================================================
      // 4. RECEIVE DATA FROM THE KERNEL
      // ============================================================

      // recvmsg() is a system call wrapper that asks the kernel
      // to retrieve incoming data associated with socket_fd_.
      //
      // The kernel copies:
      //   - Actual TCP data into inbound_data_ through iov.
      //   - Available ancillary data into ctrl.
      //
      // MSG_DONTWAIT makes this operation non-blocking.
      // The thread does not wait for data to become available.
      //
      // Possible return values:
      //   > 0 : Number of payload bytes successfully received.
      //   = 0 : Peer closed its sending direction (normally).
      //   = -1: No data available or another error occurred.
      const auto read_size = recvmsg(socket_fd_, &msg, MSG_DONTWAIT);


      // Only process incoming data if at least one byte was received.
      if (read_size > 0) {

          // Update the number of valid bytes in the inbound buffer.
          //
          // This also determines where subsequent incoming data
          // should be written.
          next_rcv_valid_index_ += read_size;


          // ========================================================
          // 5. EXTRACT THE KERNEL RECEPTION TIMESTAMP
          // ========================================================

          // Variable that will hold the kernel reception timestamp
          // converted into nanoseconds.
          // Remains zero if the expected timestamp is not extracted.
          Nanos kernel_time = 0;

          // Structure that will hold the original timestamp.
          // timeval contains two members:
          //   tv_sec  : seconds.
          //   tv_usec : microseconds.
          timeval time_kernel;

          // Check whether the control message contains the expected
          // kernel-generated reception timestamp.
          //
          // SOL_SOCKET:
          //   The metadata belongs to the socket level.
          //
          // SCM_TIMESTAMP:
          //   The metadata represents a reception timestamp.
          //
          // CMSG_LEN(sizeof(time_kernel)):
          //   Verify that the control message has the expected size,
          //   including its header and timestamp data.
          //
          // This length is unrelated to the size of the TCP payload.
          if (cmsg->cmsg_level == SOL_SOCKET &&
              cmsg->cmsg_type == SCM_TIMESTAMP &&
              cmsg->cmsg_len == CMSG_LEN(sizeof(time_kernel))) {

              // CMSG_DATA(cmsg) returns a pointer to the actual
              // ancillary data, skipping the control message header.
              //
              // memcpy copies the timestamp bytes from ctrl into
              // the time_kernel structure.
              //
              // This is a userspace-to-userspace memory copy.
              // The timestamp was already retrieved from the kernel
              // during recvmsg().
              memcpy(&time_kernel, CMSG_DATA(cmsg), sizeof(time_kernel));

              // Convert both components of the timestamp into
              // nanoseconds and combine them.
              //
              // 1 second      = 1,000,000,000 nanoseconds.
              // 1 microsecond =         1,000 nanoseconds.
              kernel_time = time_kernel.tv_sec * NANOS_TO_SECS
                          + time_kernel.tv_usec * NANOS_TO_MICROS;
          }


          // ========================================================
          // 6. MEASURE AND LOG THE RECEPTION DELAY
          // ========================================================

          // Obtain the current time from the application's perspective,
          // after the incoming data has been retrieved.
          const auto user_time = getCurrentNanos();

          // Log:
          //   socket : File descriptor of the receiving socket.
          //   len    : Total valid bytes in the inbound buffer.
          //   utime  : Application timestamp.
          //   ktime  : Kernel reception timestamp.
          //   diff   : Difference between these two timestamps.
          //
          // When both timestamps are valid and comparable, this
          // difference estimates the kernel-to-application delay,
          // rather than the network transmission latency.
          logger_.log("%:% %() % read socket:% len:% utime:% ktime:% diff:%\n",
                      __FILE__, __LINE__, __FUNCTION__,
                      Common::getCurrentTimeStr(&time_str_),
                      socket_fd_,
                      next_rcv_valid_index_,
                      user_time,
                      kernel_time,
                      (user_time - kernel_time));


          // ========================================================
          // 7. PROCESS THE RECEIVED DATA
          // ========================================================

          // Execute the receive callback previously registered
          // for this TCPSocket.
          //
          // "this" is a pointer to the current TCPSocket object,
          // allowing the callback to access its inbound buffer,
          // outbound buffer, file descriptor and other members.
          //
          // In socket_example.cpp, the server's callback:
          //   1. Reads the message from inbound_data_.
          //   2. Resets next_rcv_valid_index_.
          //   3. Constructs a reply.
          //   4. Calls TCPSocket::send() to copy the reply into
          //      outbound_data_.
          //
          // The callback executes synchronously on the same thread
          // that called sendAndRecv().
          recv_callback_(this, kernel_time);
      }


      // ============================================================
      // 8. SEND OUTGOING DATA TO THE KERNEL
      // ============================================================

      // Check whether the application's outbound buffer contains
      // any valid bytes waiting to be sent.
      //
      // These bytes may have been placed there before sendAndRecv()
      // was called, or by the receive callback executed above.
      if (next_send_valid_index_ > 0) {

          // ::send() is a system call wrapper that attempts to transfer
          // outgoing data from the application's outbound vector
          // (heap memory in userspace) to the kernel's socket send path.
          //
          // The kernel subsequently handles TCP transmission.
          //
          // Arguments:
          //   socket_fd_:
          //     Identifies the kernel socket through which to send.
          //
          //   outbound_data_.data():
          //     Address of the first byte of the outbound buffer.
          //
          //   next_send_valid_index_:
          //     Number of valid outgoing bytes to send.
          //
          //   MSG_DONTWAIT:
          //     Do not wait for the kernel socket to become writable.
          //
          //   MSG_NOSIGNAL:
          //     Prevent SIGPIPE from being generated if the connection
          //     is broken and sending results in EPIPE.
          //
          // The return value n is the number of bytes accepted by
          // the kernel, or -1 if an error occurred.
          const auto n = ::send(
              socket_fd_,
              outbound_data_.data(),
              next_send_valid_index_,
              MSG_DONTWAIT | MSG_NOSIGNAL
          );

          // Log the result of the send operation.
          // A successful send does not necessarily mean that the
          // receiving application has already read the data.
          logger_.log("%:% %() % send socket:% len:%\n",
                      __FILE__, __LINE__, __FUNCTION__,
                      Common::getCurrentTimeStr(&time_str_),
                      socket_fd_, n);
      }


      // ============================================================
      // 9. RESET THE OUTBOUND BUFFER INDEX
      // ============================================================

      // Mark the outbound buffer as containing zero valid bytes.
      //
      // This does NOT erase, resize or deallocate the vector.
      // Its 64 MiB of allocated storage remains available.
      //
      // The next call to TCPSocket::send() will start copying
      // outgoing data from the beginning of the vector again.
      //
      // WARNING: This implementation resets the index even if
      // ::send() failed or accepted only part of the outgoing data.
      next_send_valid_index_ = 0;


      // ============================================================
      // 10. REPORT WHETHER INCOMING DATA WAS RECEIVED
      // ============================================================

      // Return true if at least one byte was received.
      // Otherwise, return false.
      //
      // This return value indicates reception success,
      // not transmission success.
      return (read_size > 0);
  }

  /// Write outgoing data to the send buffers (outbound_data_) that initialized in the constructor of TCPSocket class
  /// with TCPBufferSize of storage (64MiB)
  auto TCPSocket::send(const void *data, size_t len) noexcept -> void {
    // memcpy copies the data coming to the heap and occupies a size of len
    memcpy(outbound_data_.data() + next_send_valid_index_, data, len);
    // it updates the mem counter
    next_send_valid_index_ += len;
  }
}
