#pragma once
#include <sys/types.h>
#include <string>
#include <vector>
#include <unordered_set>

extern void killAndWait(const std::vector<std::string>& processNames, const std::string& testerSimName, bool force = false);
extern void waitProcesses(const std::vector<std::string>& processNames, const std::string& testerSimName, bool running);

extern std::unordered_set<pid_t> getProcessIds(const std::vector<std::string>& processNames, const std::string& testerSimName);

extern bool        isInstrumentedBuild();
extern std::string findGoodBuild(const std::string& release, const std::string& archName);