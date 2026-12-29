#pragma once

#include <functional>

#include "common/thread_utils.h"
#include "common/macros.h"
#include "common/tcp_server.h"

#include "exchange/order_server/client_request.h"
#include "exchange/order_server/client_response.h"

namespace Trading {
  class OrderGateway {
  public:
    OrderGateway(ClientId client_id,
                 Exchange::ClientRequestLFQueue *client_requests,
                 Exchange::ClientResponseLFQueue *client_responses,
                 std::string ip, const std::string &iface, int port);

    ~OrderGateway() {
      stop();

      using namespace std::literals::chrono_literals;
      std::this_thread::sleep_for(5s);
    }

    auto start() {
      run_ = true;
      // initialize our tcp_socket_ member variable and have it connect to the ip_ and port_ interface information of the order gateway server at the exchange
      ASSERT(tcp_socket_.connect(ip_, iface_, port_, false) >= 0,
             "Unable to connect to ip:" + ip_ + " port:" + std::to_string(port_) + " on iface:" + iface_ + " error:" + std::string(std::strerror(errno)));
      ASSERT(Common::createAndStartThread(-1, "Trading/OrderGateway", [this]() { run(); }) != nullptr, "Failed to start OrderGateway thread.");
    }

    auto stop() -> void {
      run_ = false;
    }

    // Deleted default, copy & move constructors and assignment-operators.
    OrderGateway() = delete;

    OrderGateway(const OrderGateway &) = delete;

    OrderGateway(const OrderGateway &&) = delete;

    OrderGateway &operator=(const OrderGateway &) = delete;

    OrderGateway &operator=(const OrderGateway &&) = delete;

  private:
    // make sure that responses received on the TCP socket are meant for the correct client
    const ClientId client_id_;

    // the network interface in the iface_ variable and the IP and port of the exchange’s order gateway server in the ip_ and port_ member variables
    std::string ip_;
    const std::string iface_;
    const int port_ = 0;

    // These will be used by OrderGateway to receive order requests and send order responses to TradeEngine.
    Exchange::ClientRequestLFQueue *outgoing_requests_ = nullptr;
    Exchange::ClientResponseLFQueue *incoming_responses_ = nullptr;

    // used to start and stop the execution of the OrderGateway thread and is marked volatile since it is accessed from different threads
    volatile bool run_ = false;

    std::string time_str_;
    Logger logger_;

    // the sequence number that will be sent on the next outgoing OMClientRequest message sent to the exchange
    size_t next_outgoing_seq_num_ = 1;
    // used to check and validate that the OMClientResponse messages received from the exchange are in sequence
    size_t next_exp_seq_num_ = 1;
    //  used to connect to the exchange order gateway server and to send and receive messages
    Common::TCPSocket tcp_socket_;

  private:
    auto run() noexcept -> void;

    auto recvCallback(TCPSocket *socket, Nanos rx_time) noexcept -> void;
  };
}
