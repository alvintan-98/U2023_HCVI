#include "Simulator.h"
#include "cosmlib/process/ProcessInfo.h"
#include <boost/filesystem.hpp>
#include <iostream>
#include <sstream>
#include <unistd.h>

using namespace std;
using namespace LTXC;


Simulator::Simulator(Uii::TesterHost &tester, const string &releaseName)
 : tester(tester)
 , releaseName(releaseName)
{
    stringstream strm;
    strm << "evxa_ut_" << Cosmos::ProcessInfo::getHostName() << "_" << getpid() << "_sim";
    simName = strm.str();

    tester.CopySimulator(releaseName, "DMDx_sim", simName);
}


Simulator::~Simulator()
{
    // We need to ensure that all unison processes are killed before we try to
    // remove the sim directory or otherwise it won't be removed because files
    // are still being referenced.

    tester.Kill(releaseName, simName, "-verbose", "/dev/null", true);

    string dir = string(getenv("HOME")) + "/synchro_sim/" + simName;
    boost::filesystem::remove_all(dir);

    dir = "/opt/ltx/testers/" + simName;
    boost::filesystem::remove_all(dir);
}


string Simulator::getName()
{
    return simName;
}

