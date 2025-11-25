#pragma once
#include <string>
#include <map>

class GlobalFixture
{
public:
    GlobalFixture();
    ~GlobalFixture();

    static const std::string& getUnisonRelease();
    static const std::string& getSimulatorName();
    static const std::string& getSimulatorPath();
    static const std::string& getTpraFile();
    static const std::string& getBuildNumber();

    static std::map<std::string, std::string> getProcessEnv(pid_t);

private:
    void scanArgs();
    void createSimulator();
};

