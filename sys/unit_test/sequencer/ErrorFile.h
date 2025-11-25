
//-----------------------------------------------------------------------------
//
//
//
//-----------------------------------------------------------------------------

#pragma once

#include <string>

class ErrorFile
{
public:
    ErrorFile(const std::string& directory, const std::string& utName, const std::string& configFile);
    ~ErrorFile();

private:
    std::string linkedFilename;
};
