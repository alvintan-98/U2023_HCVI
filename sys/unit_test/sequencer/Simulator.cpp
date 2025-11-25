#include <set>
#include <iostream>
#include <sstream>
#include <boost/filesystem.hpp>
#include "Simulator.h"

using namespace std;
namespace bfs = boost::filesystem;


static std::set<std::string> & activeSims()
{
    static auto * instance = new std::set<std::string>{};
    return *instance;
}

static void setSimulatorsEnvVar()
{
    auto const & sims = activeSims();

    if (sims.empty())
    {
        unsetenv("UNIT_TEST_SIMULATORS");
        return;
    }

    std::stringstream strm;
    bool first = true;
    for(auto const & name : sims)
    {
        if (!first)
            strm << " ";
        else
            first = false;
        strm << name;
    }
    setenv("UNIT_TEST_SIMULATORS", strm.str().c_str(), 1);
}

//-----------------------------------------------------------------------------
//
// If isMain is true, sets LTX_TESTER to a unique simulator name.
// Some testcases will use this to create a temporary simulator.
//
// Also adds all active simulator names to a UNIT_TEST_SIMULATORS env var.
//
//-----------------------------------------------------------------------------

Simulator::Simulator(bool isMain, const string &utPath)
{
    string utName = utPath;
    size_t pos = utPath.rfind('/');
    if (pos != string::npos)
        utName = utPath.substr(pos+1);

    simName = "ut_" + utName + "_" + bfs::unique_path("%%%%%%%%%%%%%%%%").native() + "_sim";

    activeSims().insert(simName);

    if (isMain)
    {
        // So child processes will know the name of the simulator
        setenv("LTX_TESTER", simName.c_str(), 1);
        setenv("UNIT_TEST_SIMULATOR", simName.c_str(), 1);
    }
    setSimulatorsEnvVar();
}

//-----------------------------------------------------------------------------
//
// Move constructor
//
//-----------------------------------------------------------------------------

Simulator::Simulator(Simulator && ot)
    : simName(std::move(ot.simName))
{

}


//-----------------------------------------------------------------------------
//
// Clean up any temporary simulator directories that the testcase may have left
// behind.
//
//-----------------------------------------------------------------------------

Simulator::~Simulator()
{
    if (simName.empty())
        return;

    activeSims().erase(simName);
    setSimulatorsEnvVar();

    try
    {
        string dir = string(getenv("HOME") ?: "") + "/synchro_sim/" + simName;
        bfs::remove_all(dir);

        dir = "/opt/ltx/testers/" + simName;
        bfs::remove_all(dir);
    }
    catch (std::exception& e)
    {
        std::cerr << "Error removing simulator: " << simName << ". " << e.what() << std::endl;
    }
}
