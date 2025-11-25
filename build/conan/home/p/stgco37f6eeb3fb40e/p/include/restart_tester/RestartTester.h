#pragma once
#include <sys/types.h>
#include <string>
#include <functional>
#include <set>
#include <vector>
#include <string>

#pragma GCC visibility push(default)
namespace stgcore {
namespace RestartTester {
    struct Pids
    {
        pid_t utlmon, bridge, imaServer;
    };

    Pids  Restart(const std::string& ReleaseName, const std::string& BuildNumber, const std::string& TesterName, const std::string& Options, const std::string& LogFile, const std::string& tpraFile = "");
    void  Kill(const std::string& TesterName, const std::string& Options, const std::string& LogFile);
    void  loadFpgas(const std::string& releaseName, const std::string& buildNumber, const std::string& testerName, const std::string& tpraFile, std::function<void(const std::string& text)> output);
    bool  hasCmiServer(const std::string& releaseName, const std::string& buildNumber);
    pid_t startCmiServer(const std::string& releaseName, const std::string& buildNumber, const std::string& testerNameOrPath);
    pid_t loadProgram(const std::string& release, const std::string& buildNumber, const std::string& tester, const std::string& program, bool nodisplay, const std::string& utlrtArguments = "", const std::string& tpraFile = "");
}
}

// external access for unit tests only
namespace stgcore_unit_test {
    std::set<unsigned int> killProcessAndChildren(const std::vector<std::string>& processNames, int main_process_timeout = 0, int child_process_timeout = 0);
    bool                   waitForProcesses(std::set<unsigned int>& pids, int timeout);
    void                   setTimeout(bool value);
    bool                   getTimeout();
    void                   setTesterName(std::string newTesterSimName);
}

#pragma GCC visibility pop