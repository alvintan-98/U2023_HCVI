#pragma once
#include <string>


class GlobalFixture
{
public:
    GlobalFixture();
    ~GlobalFixture();

    static const std::string& getUnisonRelease();
    static const std::string& getTpraFile();
    static const std::string& getBuildNumber();
    static const std::string& getTempDir();

private:
    void scanArgs();
};

