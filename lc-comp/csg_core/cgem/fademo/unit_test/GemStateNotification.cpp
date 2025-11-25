#include "GemStateNotification.h"
#include <iostream>

void GemStateNotification::TesterRestarted(
    LTXC::Uxi::TimestampData && /* Timestamp*/) {
  // Restart may not get called when using cgem
  restartCalled = true;
  std::cout << "TesterRestarted" << std::endl;
}
void GemStateNotification::TesterReady(
    LTXC::Uxi::TimestampData && /* Timestamp*/) {
  testerReadyCalled = true;
  std::cout << "TesterReady" << std::endl;
}
