#include <iostream>
#include <string>
#include <cstring>
#include <vector>

#include "boost/filesystem.hpp"
#include "boost/regex.hpp"
#include "cosmlib/file/FileUtil.h"
#include "cosmlib/process/ProcessInfo.h"
#include "uxi/UxiManager.h"
#include "tpra/tpra.h"


enum class TesterType
{
    PersonalSimulator,
    SystemSimulator,    // Simulator which correspons to a tester
    ImaHostSimulator,   // Simulator running on a tester for IMA
    Tester              // A real tester
};

using namespace std;
using namespace LTXC;
namespace bfs = boost::filesystem;

bool killOnly = false;
bool verbose  = false;
string testerSimName;   // The name of the tester or simulator
std::vector<std::string> utlmonOptions;
std::string utlmonOptionString;
string termOptions;
string simPath;
string ltxPath;
string tpraFile;
bool nowait = false;
string release = Cosmos::FileUtil::getTargetName();


__attribute__((noreturn)) static void errorExit(const string &message, const int errcode) 
{
    cerr << "Error: " << message << endl;

    exit(errcode);
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static void printUsageError(const string &message)
{
    cerr << "\n";
    cerr << "Usage: restart_tester <testsim> [-v(erbose)] [-k(ill)] [-tpra <tpra file>] [utlmon options ...]\n";
    cerr << "\n";
    cerr << "           <testsim>         Testsim name (required)\n";
    cerr << "           -v(erbose)        Maximum verbosity.\n";
    cerr << "           -k                Kills testsim processes without restarting them.\n";
    cerr << "           -tpra <tpra file> Use specified tpra file to select build number.\n";
    cerr << "           -hang             Kill testsim processes without waiting for them to exit cleanly (simulation mode only)\n";
    cerr << "\n";
    cerr << "Note: If you need to set 'DISPLAY' environment variable, please set it before\n";
    cerr << "      you do restart_tester.\n";
    cerr << "\n";

    errorExit(message, 1); // EVXA::UNKNOWN_COMMAND
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static void scanArgs(int argc, const char *argv[])
{
    int i;
    for (i = 1; i < argc; ++i)
    {
        if (!argv[i])
            continue;
        if ((strcmp(argv[i], "-k") == 0) || (strcmp(argv[i], "-kill") == 0))
        {
            killOnly = true;
        }
        else if ((strcmp(argv[i], "-v") == 0) || (strcmp(argv[i], "-verbose") == 0))
        {
            verbose = true;
            utlmonOptions.push_back("-verbose");
        }
        else if (strcmp(argv[i], "-ltx_path") == 0)
        {
            ltxPath = argv[++i] ? : "";
        }
        else if (strcmp(argv[i], "-unload_timeout") == 0)
        {
            termOptions = argv[++i] ? : "";
        }
        else if (strcmp(argv[i], "-tpra") == 0)
        {
            tpraFile = argv[++i] ? : "";
        }
        else if (strcmp(argv[i], "-hang") == 0)
        {
            nowait = true;
        }
        else if (*argv[i] && *argv[i] != '-')
        {
            testerSimName = argv[i];
        }
        else
            break;
    }

    for ( ; i < argc; ++i)
        if (argv[i])
            utlmonOptions.push_back(argv[i]);

    if (testerSimName.empty())
        printUsageError("This script requires at least a tester name.");

    if (!ltxPath.empty() && !tpraFile.empty())
        printUsageError("Both -tpra and -ltx_path were specified.");

    if (tpraFile.empty()) {
	tpraFile = UTL::TPRA::GetDefaultTPRAFile(release);
    }
}

static void setUtlmonOptions()
{
    for (auto option : utlmonOptions)
        utlmonOptionString += (utlmonOptionString.empty() ? "" : " ") + option;
}



//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

int main(int argc, const char *argv[])
{

    try
    {
            // Lets utlmon start in the correct container
            setenv("DEFAULT_TPRA_FILE", tpraFile.c_str(), 1);
        scanArgs(argc, argv);
        setUtlmonOptions();
        std::string logFile;

        auto manager = std::unique_ptr<LTXC::Uxi::UxiManager>(new LTXC::Uxi::UxiManager(testerSimName));
        simPath = Cosmos::ProcessInfo::getHomeDir() + "/synchro_sim/" + testerSimName;
        try  
        {
	    if (killOnly)
        {
            if (nowait)
                manager->testerHost().KillNoWait(logFile);
            else
                manager->testerHost().Kill(logFile);
        }
	    else
	        manager->testerHost().Restart(tpraFile, "", "", true, utlmonOptionString, logFile);
        }
        catch (std::exception& e)
        {
            cerr << e.what() << endl;
        }
    }
    catch (const std::runtime_error& e) 
    {         
        std::cerr << "Caught a runtime_error exception: " << e.what() << std::endl;
    } 
    catch (const std::exception& e) 
    {         
        std::cerr << "Caught an exception: " << e.what() << std::endl; 
    } 
    catch (...) 
    { 
        std::cerr << "Caught an unknown exception" << std::endl;
    }
}



