#include "uxi/UxiManager.h"
#include <atomic>

class GemStateNotification : public LTXC::Uxi::StateCallbackServant {
private:
  std::atomic<bool> restartCalled;
  std::atomic<bool> testerReadyCalled;

public:
  GemStateNotification() : restartCalled(false) {}

  bool Restarted() const { return restartCalled; }
  bool TesterReady() const { return testerReadyCalled; }
  void ClearTesterReady() { testerReadyCalled = false; }

  virtual void
  TesterRestarted(LTXC::Uxi::TimestampData && /* Timestamp*/) override;
  virtual void TesterReady(LTXC::Uxi::TimestampData && /* Timestamp*/) override;
};
