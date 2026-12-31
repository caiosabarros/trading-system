#include "order_gateway.h"

namespace Trading {
  /*
    The constructor accepts the client_id ID of the trading client, 
    a pointer to a ClientRequestsLFQueue object (client_requests), 
    a pointer to a ClientResponseLFQueue object (client_responses), and the ip, port, 
    and interface information (iface) for the TCP connection.
  */
  OrderGateway::OrderGateway(ClientId client_id,
                             Exchange::ClientRequestLFQueue *client_requests,
                             Exchange::ClientResponseLFQueue *client_responses,
                             std::string ip, const std::string &iface, int port)
      : client_id_(client_id), ip_(ip), iface_(iface), port_(port), outgoing_requests_(client_requests), incoming_responses_(client_responses),
      logger_("trading_order_gateway_" + std::to_string(client_id) + ".log"), tcp_socket_(logger_) {
    // It updates the recv_callback_ member inside the tcp_socket_ variable of the TCPSocket type so that callbacks dispatched on data reads will go to the OrderGateway::recvCallback() method
    tcp_socket_.recv_callback_ = [this](auto socket, auto rx_time) { recvCallback(socket, rx_time); };
  }

  /// Main thread loop - sends out client requests to the exchange and reads and dispatches incoming client responses.
  auto OrderGateway::run() noexcept -> void {
    logger_.log("%:% %() %\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str_));
    while (run_) {
      //  send and receive data on the established TCP connection
      tcp_socket_.sendAndRecv();

      for(auto client_request = outgoing_requests_->getNextToRead(); client_request; client_request = outgoing_requests_->getNextToRead()) {
        TTT_MEASURE(T11_OrderGateway_LFQueue_read, logger_);
        logger_.log("%:% %() % Sending cid:% seq:% %\n", __FILE__, __LINE__, __FUNCTION__,
                    Common::getCurrentTimeStr(&time_str_), client_id_, next_outgoing_seq_num_, client_request->toString());
        // reads any MEClientRequest messages available on the outgoing_requests_ LFQueue sent by the TradeEngine engine and writes them to the tcp_socket_ send buffer
        // writing the next_outgoing_seq_num_ field
        // This works because we designed the OMClientRequest object to be a struct that contains a size_t seq_num_ field followed by a MEClientRequest object.
        START_MEASURE(Trading_TCPSocket_send);
        tcp_socket_.send(&next_outgoing_seq_num_, sizeof(next_outgoing_seq_num_));
        // writing the  the MEClientRequest object that the TradeEngine sent
        tcp_socket_.send(client_request, sizeof(Exchange::MEClientRequest));
        END_MEASURE(Trading_TCPSocket_send, logger_);

        outgoing_requests_->updateReadIndex();
        TTT_MEASURE(T12_OrderGateway_TCP_write, logger_);
        // increment the next_outgoing_seq_num_ instance for the next outgoing socket message
        next_outgoing_seq_num_++;
      }
    }
  }

  /// Callback when an incoming client response is read, we perform some checks and forward it to the lock free queue connected to the trade engine.
  auto OrderGateway::recvCallback(TCPSocket *socket, Nanos rx_time) noexcept -> void {
    TTT_MEASURE(T7t_OrderGateway_TCP_read, logger_);

    START_MEASURE(Trading_OrderGateway_recvCallback);
    logger_.log("%:% %() % Received socket:% len:% %\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str_), socket->socket_fd_, socket->next_rcv_valid_index_, rx_time);

    if (socket->next_rcv_valid_index_ >= sizeof(Exchange::OMClientResponse)) {
      size_t i = 0;
      for (; i + sizeof(Exchange::OMClientResponse) <= socket->next_rcv_valid_index_; i += sizeof(Exchange::OMClientResponse)) {
        auto response = reinterpret_cast<const Exchange::OMClientResponse *>(socket->inbound_data_.data() + i);
        logger_.log("%:% %() % Received %\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str_), response->toString());
        // check to make sure the client ID on the response matches the OrderGateway’s client ID and ignore the response if it does not match
        if(response->me_client_response_.client_id_ != client_id_) { // this should never happen unless there is a bug at the exchange.
          logger_.log("%:% %() % ERROR Incorrect client id. ClientId expected:% received:%.\n", __FILE__, __LINE__, __FUNCTION__,
                      Common::getCurrentTimeStr(&time_str_), client_id_, response->me_client_response_.client_id_);
          // TODO: There is an opportunity to improve the error handling here, but for the sake of simplicity, we just log an error and continue
          continue;
        }
        if(response->seq_num_ != next_exp_seq_num_) { // this should never happen since we use a reliable TCP protocol, unless there is a bug at the exchange.
          logger_.log("%:% %() % ERROR Incorrect sequence number. ClientId:%. SeqNum expected:% received:%.\n", __FILE__, __LINE__, __FUNCTION__,
                      Common::getCurrentTimeStr(&time_str_), client_id_, next_exp_seq_num_, response->seq_num_);
          continue;
        }

        // increment the expected sequence number on the next OMClientResponse and write the response we just read to the incoming_responses_ LFQueue for the TradeEngine to read
        ++next_exp_seq_num_;

        auto next_write = incoming_responses_->getNextToWriteTo();
        *next_write = std::move(response->me_client_response_);
        TTT_MEASURE(T8t_OrderGateway_LFQueue_write, logger_);
        incoming_responses_->updateWriteIndex();
      }
      memcpy(socket->inbound_data_.data(), socket->inbound_data_.data() + i, socket->next_rcv_valid_index_ - i);
      socket->next_rcv_valid_index_ -= i;
    }
    END_MEASURE(Trading_OrderGateway_recvCallback, logger_);
  }
}
