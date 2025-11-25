#include "uxi/TesterHost.h"


class Simulator
{
public:
    Simulator(LTXC::Uii::TesterHost &tester, const std::string &releaseName);
    virtual ~Simulator();

    std::string getName();

private:
    LTXC::Uii::TesterHost &tester;
    std::string releaseName;
    std::string simName;
};

