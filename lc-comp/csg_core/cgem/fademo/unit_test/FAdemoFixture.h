
#include "uxi/UxiManager.h"
#include "ErrorCallback.h"
#include "GemCallback.h"
#include "FAdemoAlarmReport.h"
#include "FAdemoEventReport.h"
#include "FAdemoSendRecv.h"
#include "GemStateNotification.h"
#include "HostApp.h"

// Define the test fixture class
struct FAdemoFixture {
private:
  std::shared_ptr<LTXC::Uxi::UxiManager> manager;
  std::shared_ptr<GemStateNotification> gemStateNotification;
  std::shared_ptr<ErrorCallback> errorCallback;
  int32_t cgemPid;

protected:
  HostCfg config;
  Logger logger;
  FAdemoSendRecv fademoSendRecv;

public:
  std::shared_ptr<GemCallback> gemCallback;
  std::map<std::string, std::string> commandMap;
  std::string tpraFile;
  std::string simulatorPath;
  std::string simulatorName;
  std::vector<std::shared_ptr<HostCntl>> hostControls;
  std::vector<std::shared_ptr<FAdemoAlarmReport>> alarmReports;
  std::vector<std::shared_ptr<FAdemoEventReport>> eventReports;
  std::shared_ptr<GemStateNotification> GetState() {
    return gemStateNotification;
  }
  std::shared_ptr<ErrorCallback> GetError() {
    return errorCallback;
  }
  std::shared_ptr<LTXC::Uxi::UxiManager> GetUxiManager() {
    return manager;
  }
  bool waitForSendRecv(const std::vector<std::string>& messages, int timeout) {
    return fademoSendRecv.waitFor(messages, timeout);
  }
  bool restartUtlmon();
  void addPpids();

  // Setup (called before each test)
  FAdemoFixture();
  ~FAdemoFixture();
};
