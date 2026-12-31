#include "common/logging.h"
#include "common/time_utils.h"

int main() {
  using namespace Common;

  Logger logger("random_file.log");

  logger.log("Hello World - 5:23 - HARDOCODED!");
  logger.log("Hello, babby %%");
  logger.log("Hello, baby %s and %d", 3, 4, 5);
  return 0;
}
