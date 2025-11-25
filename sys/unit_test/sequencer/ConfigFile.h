//-----------------------------------------------------------------------------
//
//
//
//-----------------------------------------------------------------------------

#pragma once

#include <string>


class ConfigFile
{
public:
    ConfigFile(const std::string& directory, const std::string& configFilename);
    ~ConfigFile();

private:
    std::string linkedFilename;
};
