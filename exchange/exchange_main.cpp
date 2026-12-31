#include <csignal>

#include "matcher/matching_engine.h"
#include "market_data/market_data_publisher.h"
#include "order_server/order_server.h"

Common::Logger *logger = nullptr;
Exchange::MatchingEngine *matching_engine = nullptr;
Exchange::MarketDataPublisher *market_data_publisher = nullptr;
Exchange::OrderServer *order_server = nullptr;

volatile std::sig_atomic_t stopping = 0;
void signal_handler(int) { stopping = 1; }

void shutdown_exchange() {
  using namespace std::literals::chrono_literals;

  delete logger;
  logger = nullptr;
  delete matching_engine;
  matching_engine = nullptr;
  delete market_data_publisher;
  market_data_publisher = nullptr;
  delete order_server;
  order_server = nullptr;


  exit(EXIT_SUCCESS);
}

/*
  It instantiates the three lock-free queues for order requests, order responses, and market updates that the matching engine object needs.
  It also creates the MatchingEngine object and launch the thread, and then the binary simply sleeps forever.
  Since the application goes into an infinite loop, it installs a signal handler for this application to trap external signals and exit gracefully.
  Note that this code will be extended in later chapters in this book as we build the order server and market data publisher components on the trading exchange side that need to be added here.
*/
int main(int, char **) {
  // initializes the logger object
  logger = new Common::Logger("exchange_main.log");

  // installs the signal handler - used to stop the application
  std::signal(SIGINT, signal_handler);

  const int sleep_time = 100 * 1000;

  // sets up three lock-free queues:
  // client_requests, of the ClientRequestLFQueue type,
  // client_responses, of the ClientResponseLFQueue type,
  // and market_updates, of the MEMarketUpdateLFQueue type
  // to facilitate communication between the three major components
  Exchange::ClientRequestLFQueue client_requests(ME_MAX_CLIENT_UPDATES);
  Exchange::ClientResponseLFQueue client_responses(ME_MAX_CLIENT_UPDATES);
  Exchange::MEMarketUpdateLFQueue market_updates(ME_MAX_MARKET_UPDATES);

  std::string time_str;

  logger->log("%:% %() % Starting Matching Engine...\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str));
  // create and start the instance of the MatchingEngine component and pass the three LFQueue objects
  matching_engine = new Exchange::MatchingEngine(&client_requests, &client_responses, &market_updates);
  matching_engine->start();

  /*
  NOTE: The market data stream IP:port information used by the electronic exchange and trading clients should match, 
  and similarly, the order server IP:port information used by the electronic exchange and trading clients should also match.
  Chosen arbitrarily.
  TODO: move these into ENV
  */
  const std::string mkt_pub_iface = "lo";
  const std::string snap_pub_ip = "233.252.14.1", inc_pub_ip = "233.252.14.3";
  const int snap_pub_port = 20000, inc_pub_port = 20001;

  // create and start the instance of MarketDataPublisher and provide it with the snapshot and incremental stream information and the market_updates LFQueue object
  logger->log("%:% %() % Starting Market Data Publisher...\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str));
  market_data_publisher = new Exchange::MarketDataPublisher(&market_updates, mkt_pub_iface, snap_pub_ip, snap_pub_port, inc_pub_ip, inc_pub_port);
  market_data_publisher->start();

  const std::string order_gw_iface = "lo";
  const int order_gw_port = 12345;

  // create OrderServer and start it after providing it with the order gateway server configuration information
  logger->log("%:% %() % Starting Order Server...\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str));
  order_server = new Exchange::OrderServer(&client_requests, &client_responses, order_gw_iface, order_gw_port);
  order_server->start();

  // the main() thread just sleeps infinitely since the threads within the three components will run the exchange from this point on
  while (!stopping) {
    logger->log("%:% %() % Sleeping for a few milliseconds..\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str));
    usleep(sleep_time);
  }
  shutdown_exchange();
}
