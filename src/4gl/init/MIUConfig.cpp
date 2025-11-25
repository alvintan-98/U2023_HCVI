// TODO: Copied from stgcore_comm_utils. This should be imported from that library in the final MIU solution
#include "MIUConfig.h"
#include <boost/filesystem.hpp>
#include <sstream>
#include <fstream>

namespace fs = boost::filesystem;
using namespace std;
using namespace stgcore::CommUtils;

std::string MIUConfig::fileName("miu.cfg");

MIUInstanceConfig::MIUInstanceConfig()
: index(-1)
, isSim(false)
{}

MIUInstanceConfig::MIUInstanceConfig(std::string const& workstation, std::string const& tester)
: index(-1)
, workstation(workstation)
, tester(tester)
, isSim(false)
{}

MIUInstanceConfig::MIUInstanceConfig(std::string const& configString)
: index(-1)
, isSim(false)
{
    std::string typeString, isSimString;
    istringstream configStream(configString);

    configStream >> typeString;
    if (typeString == "IMA_HOST")
    {
        configStream >> workstation >> tester >> isSimString;
        type = InstanceType::Controller;
    }
    else if (typeString == "IMA_MODULE")
    {
        configStream >> index >> workstation >> tester >> isSimString;
        type = InstanceType::Instance;
    }
    else
        type = InstanceType::UnknownType;

    if (isSimString == "sim")
        isSim = true;
}

MIUConfig::MIUConfig() : mode(MIUMode::UnknownMode) {}

MIUConfig::MIUConfig(std::string const& configFile)
: mode(MIUMode::UnknownMode)
{
    boost::system::error_code ec;
    if (fs::exists(configFile, ec))
    {
        std::ifstream configStream(configFile);
        string line;
        
        while(getline(configStream, line, '\n'))
        {
            MIUInstanceConfig config = MIUInstanceConfig(line);
            if (config.type == InstanceType::Controller)
                controller = config;
            else if (config.type == InstanceType::Instance)
                instances.push_back(config);
        }    
    }
}

MIUMode MIUConfig::getMode() const
{
    return mode;
}

void MIUConfig::setMode(MIUMode modeArg)
{
    mode = modeArg;
}

std::string const &MIUConfig::getControllerWorkstation() const
{
    return controller.workstation;
}

std::string const &MIUConfig::getControllerTester() const
{
    return controller.tester;
}

std::vector<MIUInstanceConfig> const &MIUConfig::getInstances() const
{
    return instances;
}

int MIUConfig::getInstanceCount() const
{
    return static_cast<int>(instances.size());
}

std::string const &MIUConfig::getInstanceWorkstation(int index) const
{
    return instances.at(index).workstation;
}

std::string const &MIUConfig::getInstanceTester(int index) const
{
    return instances.at(index).tester;
}

void MIUConfig::setController(std::string const& workstation, std::string const& tester)
{
    controller = MIUInstanceConfig(workstation, tester);
}

void MIUConfig::addInstance(std::string const& workstation, std::string const& tester)
{
    instances.push_back(MIUInstanceConfig(workstation, tester));
}


