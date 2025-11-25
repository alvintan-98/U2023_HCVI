#pragma once

#include <string>

class CreateSimulator
{
public:
    CreateSimulator(std::string testerName = "");
    ~CreateSimulator();
    bool        createdSim;
    std::string testerPath;
    std::string simulatorName;
    std::string testerName;
};


