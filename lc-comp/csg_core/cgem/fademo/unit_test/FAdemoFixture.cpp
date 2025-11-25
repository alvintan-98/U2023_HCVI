#include "FAdemoFixture.h"
#include "tpra/tpra.h"
#include "DefMsg.h"
#include "iostream"
#include <filesystem>
#include "cosmlib/file/FileUtil.h"
#include "cosmlib/process/ProcessInfo.h"
#include "SMLCfg.h"

#include <signal.h>
#include <unistd.h>


extern const bool loadU1909;

namespace fs = std::filesystem;

// cgem-<sim> -t <sim> -c -d

namespace {

const std::string archName = LTXC::Cosmos::FileUtil::getArchName();
const std::string BuildTpraFile = UTL::TPRA::GetDefaultTPRAFile(getenv("TARGET_NAME") ?: "");
const std::string U1909TpraFile = UTL::TPRA::GetDefaultTPRAFile("U1909");

const std::vector<std::pair<int, int>> handlers = {
    {1, 1}, {1, 13}, {2, 17}, {5, 1},  {6, 1}, {6, 3},
    {6, 9}, {6, 11}, {6, 13}, {9, 1},  {9, 3}, {9, 5},
    {9, 7}, {9, 9},  {9, 11}, {9, 13}, {10, 1}};

ProcessFunction GetProcessFunction(int type, int id) {
  switch (type) {
  case 1:
    switch (id) {
    case 1:
      return ProcessS1F1;
    case 13:
      return ProcessS1F13;
    default:
      return nullptr;
    }
  case 2:
    if (id == 17)
      return ProcessS2F17;
    break;
  case 5:
    if (id == 1)
      return ProcessS5F1;
    break;
  case 6:
    switch (id) {
    case 1:
      return ProcessS6F1;
    case 3:
      return ProcessS6F3;
    case 9:
      return ProcessS6F9;
    case 11:
      return ProcessS6F11;
    case 13:
      return ProcessS6F13;
    default:
      return nullptr;
    }
  case 9:
    switch (id) {
    case 1:
      return ProcessS9F1;
    case 3:
      return ProcessS9F3;
    case 5:
      return ProcessS9F5;
    case 7:
      return ProcessS9F7;
    case 9:
      return ProcessS9F9;
    case 11:
      return ProcessS9F11;
    case 13:
      return ProcessS9F13;
    default:
      return nullptr;
    }
  case 10:
    if (id == 1)
      return ProcessS10F1;
    break;
  default:
    return nullptr;
  }
  return nullptr; // If no matching function is found
}

} // namespace

FAdemoFixture::FAdemoFixture()
  : cgemPid(0), tpraFile(loadU1909 ? U1909TpraFile : BuildTpraFile) {
  std::cout << "FAdemoFixture" << std::endl;
  static const std::string homeDir = std::getenv("HOME") ?: "";
  static const std::string mksimCommand =
      "/vobs/release/" + archName + "/bin/mksim" + " -d " +
      homeDir + "/synchro_sim";
  FILE *pipe = popen(mksimCommand.c_str(), "r");
  if (!pipe)
    throw std::runtime_error("popen failed");
  std::string result;
  char buffer[PATH_MAX];

  while (!feof(pipe)) {
    if (fgets(buffer, sizeof(buffer), pipe))
      result += buffer;
  }

  result.erase(result.size() - 1);
  size_t lastSlash = result.rfind("/");
  if (lastSlash == std::string::npos)
    throw std::runtime_error("mksim output unexpected: " + result);

  simulatorPath = result;
  simulatorName = result.substr(lastSlash + 1);
  std::cout << "simulator: " << simulatorName << std::endl;
  manager = std::shared_ptr<LTXC::Uxi::UxiManager>(
      new LTXC::Uxi::UxiManager(simulatorPath));
  gemStateNotification = std::make_shared<GemStateNotification>();
  manager->setStateCallback(gemStateNotification);
  errorCallback = std::shared_ptr<ErrorCallback>(new ErrorCallback(manager));
  manager->setErrorCallback(errorCallback);
  gemCallback = std::shared_ptr<GemCallback>(new GemCallback());
  manager->setGemNotifyCallback(gemCallback);

  // Update the sim to use cgem
  static const fs::path configGemPath =
      fs::path("/vobs/release") / archName / "com/config_gem";
  std::string configGemCommand =
      configGemPath.native() + " " + simulatorName + " -e 2> /dev/null";
  system(configGemCommand.c_str());

  restartUtlmon();

  // TODO Stop utlmon from spawning cgem

  if (getcwd(buffer, sizeof(buffer)) == nullptr)
    throw std::runtime_error("Failed to get current directory.");
  std::string configFile =
      std::string(buffer) + "/vobs/lc-comp/csg_core/cgem/hcfg/hostcfg.xml";
  config.LoadXML(configFile.c_str());

  configFile = "/vobs/lc-comp/csg_core/cgem/hcfg/smlmsg.xml";
  SMLCfg smlConfig;
  smlConfig.LoadXML(configFile.c_str());

  for (size_t i = 0; i < smlConfig.GetItemsCount(); ++i) {
      const auto& cfg = smlConfig.GetCfgAt(i);
      commandMap[cfg->getSMLHeader()] = cfg->getSMLContent();
  }

  SysCfgItem *pSysCfg = config.GetSysCfg();
  for (uint32 i = 0; i < config.GetItemsCount(); ++i) {
    HostCfgItem *pCfg = config.GetCfgAt(i);
    if (!pCfg)
      throw std::runtime_error(
          "Failed to retrieve host configuration at index " +
          std::to_string(i));

    std::shared_ptr<HostCntl> hostControl = std::make_shared<HostCntl>();
    std::shared_ptr<FAdemoAlarmReport> alarmReport = std::make_shared<FAdemoAlarmReport>();
    std::shared_ptr<FAdemoEventReport> eventReport = std::make_shared<FAdemoEventReport>();

    for (const auto &[type, id] : handlers)
      hostControl->addMsgHandler(type, id, GetProcessFunction(type, id),
                                 pSysCfg->getMessageHandlersStatus());

    hostControl->init(pSysCfg, pCfg, &logger);
    hostControl->setHandle(i);
    hostControl->setNoteSendRecv(&fademoSendRecv);
    hostControl->setNoteAlarmReport(alarmReport.get());
    hostControl->setNoteEventReport(eventReport.get());
    hostControls.push_back(hostControl);
    alarmReports.push_back(alarmReport);
    eventReports.push_back(eventReport);
  }

  for (auto &hostControl : hostControls)
    hostControl->run();

  std::cout << "Connecting to gem" << std::endl;
  int timeout = 30;
  while (!hostControls[0]->isConnectionEstablished() && timeout > 0) {
    --timeout;
    sleep(1);
  }

  timeout = 90;
  while (timeout > 0 && !GetState()->TesterReady()) {
    --timeout;
    sleep(1);
  }

  addPpids();
}

bool FAdemoFixture::restartUtlmon() {
  // TODO: Update the port for CGEM so we can run multiple instances of this test on the same system.
  // start utlmon that will spawn cgem
  std::cout << tpraFile << std::endl;

  int32_t pid = manager->testerHost().Restart(tpraFile, "", "", true, "", "");
  // start up cgem if not available yet, this should be run only once
  if (cgemPid == 0) {
    static const fs::path comPath = fs::path("/vobs/release") / archName / "com";
    std::string gemHome = simulatorPath + "/pwrup";
    setenv("CGEM_HOME", gemHome.c_str(), 1);
    std::string cgem = (comPath / "cgem").string() + " -t " + simulatorName + " -c -d > /dev/null &";
    system(cgem.c_str());
  }

  int timeout = 30;
  while (timeout > 0) {
    --timeout;
    std::vector<unsigned int> processPids =
        LTXC::Cosmos::ProcessInfo::getProcessIds("cgem", false, simulatorName);
    if (processPids.size() != 0) {
      cgemPid = processPids[0];
      break;
    }
    sleep(1);
  }
  if (timeout <= 0)
    throw std::runtime_error("Failed to start cgem.");
  std::cout << "cgem's pid: " << cgemPid << std::endl;

  // This pid is not the real utlmon but the thing that spawns it
  // pid = manager->testerHost().Restart(U1909TpraFile, "", "", true, "", ""); // This is for when you want to start U2023 and tpra to U1909 
  while (loadU1909) {
    --timeout;
    std::vector<unsigned int> processPids = LTXC::Cosmos::ProcessInfo::getProcessIds("utlmon", false, simulatorName);
    if (processPids.size() != 0 && pid != processPids[0]) {
      pid = processPids[0];
      break;
    }
    sleep(1);
  }
  std::cout << "utlmon's pid: " << pid << std::endl;
  return timeout > 0;
}

void FAdemoFixture::addPpids() {
  const fs::path unaRoot = fs::path("/vobs/lc-comp/csg_core/cgem/fademo/unit_test/x86_64_linux_5.14.0_64");

  LTXC::Uxi::Gem gem = manager->gem();
  gem.AddRecipe("BinCheckerBadLoad.una", unaRoot.native() + "/BinCheckerBadLoad/Program/BinCheckerBadLoad.una");
  gem.AddRecipe("BinCheckerBadLoad_xtrf", "/vobs/lc-comp/csg_platform/unison/CGEM_SQA/launch/BinCheckerBadLoad/Program/BinCheckerBadLoad.una");
  gem.AddRecipe("BinCheckerNeverLoad_xtrf", "/vobs/lc-comp/csg_platform/unison/CGEM_SQA/files/binchecker_neverload_xtrf.txt");
  gem.AddRecipe("BinCheckerNoLoad_xtrf", "/vobs/lc-comp/csg_platform/unison/CGEM_SQA/files/binchecker_noload_xtrf.txt");
  gem.AddRecipe("BinCheckerRunTimeError.una", unaRoot.native() + "/BinCheckerRunTimeError/Program/BinCheckerRunTimeError.una");
  gem.AddRecipe("BinCheckerRunTimeError_xtrf", "/vobs/lc-comp/csg_platform/unison/CGEM_SQA/files/binchecker_runtimeerror_xtrf.txt");
  gem.AddRecipe("BinChecker_xtrf", "/vobs/lc-comp/csg_platform/unison/CGEM_SQA/files/binchecker_xtrf.txt");
  gem.AddRecipe("STDFContextUpdate_xtrf", "/vobs/lc-comp/csg_platform/unison/CGEM_SQA/files/stdf_context_update.txt");
  gem.AddRecipe("BinChecker.una", unaRoot.native() + "/BinChecker/Program/BinChecker.una");
}

// Teardown (called after each test)
FAdemoFixture::~FAdemoFixture() 
{
  kill(cgemPid, SIGTERM);
  manager->testerHost().Restart(tpraFile, "", "", true, "", "");
  manager->testerHost().Kill("");
}
