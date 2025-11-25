#pragma once

#include <string>
#include <vector>

// TODO: Copied from stgcore_comm_utils. This should be imported from that library in the final MIU solution
namespace stgcore {
namespace CommUtils {
enum class MIUMode {
    UnknownMode,
    MIMA,
    UnifiedTest,
    SplitTest
};

enum class InstanceType {
    UnknownType,
    Controller,
    Instance
};

struct MIUInstanceConfig {
    InstanceType type;
    int index; // don't think we need this, but it's in the config file so I'm capturing it
    std::string workstation;
    std::string tester;
    bool isSim; // don't think we need this, but it's in the config file so I'm capturing it
    MIUInstanceConfig();
    MIUInstanceConfig(std::string const& workstation, std::string const& tester);
    MIUInstanceConfig(std::string const& configString);
};

class MIUConfig {
public:
    MIUConfig();
    MIUConfig(std::string const& configFile);

    MIUMode getMode() const;
    void setMode(MIUMode);
    std::string const &getControllerWorkstation() const;
    std::string const &getControllerTester() const;
    std::vector<MIUInstanceConfig> const &getInstances() const;
    int getInstanceCount() const;
    std::string const &getInstanceWorkstation(int) const;
    std::string const &getInstanceTester(int) const;

    void setController(std::string const& workstation, std::string const& tester);
    void addInstance(std::string const& workstation, std::string const& tester);

    static std::string fileName;

private:
    MIUMode mode;
    MIUInstanceConfig controller;
    std::vector<MIUInstanceConfig> instances;
};
}
}
