#include <csignal>

#include "matcher/matching_engine.h"

Common::Logger* logger = nullptr;
Exchange::MatchingEngine* matching_engine = nullptr;

void signal_handler(int) {
  using namespace std::literals::chrono_literals;
  std::this_thread::sleep_for(10s);

  delete logger; logger = nullptr;
  delete matching_engine; matching_engine = nullptr;

  std::this_thread::sleep_for(10s);

  exit(EXIT_SUCCESS);
}

/*
  It instantiates the three lock-free queues for order requests, order responses, and market updates that the matching engine object needs. 
  It also creates the MatchingEngine object and launch the thread, and then the binary simply sleeps forever. 
  Since the application goes into an infinite loop, it installs a signal handler for this application to trap external signals and exit gracefully. 
  Note that this code will be extended in later chapters in this book as we build the order server and market data publisher components on the trading exchange side that need to be added here.
*/
int main(int, char **) {
  logger = new Common::Logger("exchange_main.log");

  /*
  The SIGINT signal is the signal value 2, which is sent to a running process when either Ctrl + C is pressed in Linux or kill –2 PID is sent to that Process ID (PID).
  This is the common way to terminate processes gracefully.
  */
  std::signal(SIGINT, signal_handler);

  const int sleep_time = 100 * 1000;

  Exchange::ClientRequestLFQueue client_requests(ME_MAX_CLIENT_UPDATES);
  Exchange::ClientResponseLFQueue client_responses(ME_MAX_CLIENT_UPDATES);
  Exchange::MEMarketUpdateLFQueue market_updates(ME_MAX_MARKET_UPDATES);

  std::string time_str;

  logger->log("%:% %() % Starting Matching Engine...\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str));
  matching_engine = new Exchange::MatchingEngine(&client_requests, &client_responses, &market_updates);
  matching_engine->start();

  while (true) {
    logger->log("%:% %() % Sleeping for a few milliseconds..\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str));
    usleep(sleep_time * 1000);
  }
}





