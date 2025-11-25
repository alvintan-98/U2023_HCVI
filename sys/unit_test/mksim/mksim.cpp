#include <iostream>
#include <fstream>
#include <boost/filesystem.hpp>
#include <signal.h>
#include <sys/prctl.h>
#include <boost/atomic.hpp>
#include <string>

using namespace std;
namespace bfs = boost::filesystem;

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
namespace {
    string              dirNameArg;
    string              unisonConfigFileArg;
    string              simulatorNameArg;
    string              simulatorName;
    string              simulatorPath;
    bool                cleanupSim  = true;
    bool                cleanupLink = true;
    boost::atomic<bool> exitFlag(false);

    void usage()
    {
        cout << endl
             << flush;
        cerr << "Usage: mksim [-d dir] [-c unison_config] [-s simname] [-k]" << endl;
        cerr << "-d dir: the directory in which to create the simulator (default: /tmp)" << endl;
        cerr << "-c unison_config: unison_config file to use (default: a minimal DMDx config with PHX_THCTL)" << endl;
        cerr << "-s simname: simulator name (default: a randomly generated name)" << endl;
        cerr << "-k : don't delete the simulator after completion (note: /opt/ltx/testers link is always deleted)" << endl;
        cerr << flush;
        exit(1);
    };
}

void scanArgs(int /* argc */, const char* argv[])
{
    // The first argument we find without a leading '-' is the unit-test to be
    // executed. All argumensts before that are for us.

    int i;
    for (i = 1; argv[i]; ++i)
    {
        if (strcmp(argv[i], "-d") == 0)
            dirNameArg = argv[++i];
        else if (strcmp(argv[i], "-c") == 0)
            unisonConfigFileArg = argv[++i];
        else if (strcmp(argv[i], "-s") == 0)
            simulatorNameArg = argv[++i];
        else if (strcmp(argv[i], "-k") == 0)
            cleanupSim = false;
        else
        {
            usage();
        }
    }
}

void CreateUnisonConfig(string filePath)
{
    //
    // create minimum viable dmdx sim
    {
        ofstream simFile(filePath);

        if (!simFile.good())
        {
            string errMsg(strerror(errno));
            throw runtime_error(string("Failed to open") + filePath + ", " + errMsg);
        }

        simFile << "[TestHeadInventory]" << endl;
        simFile << "S30   = PHX_THCTL               , 974-1297-00-?-?,	n/a "
                << endl;
    }
    ifstream testFile(filePath);
    if (!testFile.good())
        throw runtime_error(string("failed to create file: ") + filePath);
}

void CreateEmptySimulator()
{
    string    simDir = (dirNameArg.empty()) ? "/tmp/ltxc_sims" : dirNameArg;
    bfs::path fullpath(simDir);
    char      username[128];
    getlogin_r(username, 127);
    boost::system::error_code ec;

    simulatorName = simulatorNameArg.empty() ? std::string(username) + "_" + bfs::unique_path("%%%%%%%%%%%%%%%%").native() + "_sim" : simulatorNameArg;

    fullpath          = fullpath / simulatorName;
    simulatorPath     = fullpath.string();
    bfs::path simfile = fullpath / "pwrup/unison_config";

    if (bfs::exists(fullpath / "pwrup/unison_config"))
    {
        cleanupLink = false;
        cleanupSim  = false;
    }
    else
    {
        // Create subdirs in the simulator
        for (auto dir : std::vector<std::string>({"pwrup", "log", "user_data", "ports", "sys"}))
            if (!bfs::create_directories(fullpath / dir, ec) || ec)
                throw runtime_error("Cannot create directory " + fullpath.string() + "/" + dir);

        if (!bfs::exists(simfile))
        {
            // Use provided config file
            if (!unisonConfigFileArg.empty())
            {
                if (bfs::exists(unisonConfigFileArg))
                    bfs::copy(unisonConfigFileArg, simfile);
                else
                    throw runtime_error("config file " + unisonConfigFileArg + " does not exist.");
            }
            else
                CreateUnisonConfig(simfile.string());
        }
    }
    // create the simlink
    {
        bfs::path symlinkPath = "/opt/ltx/testers/" + simulatorName;
        if (bfs::exists(symlinkPath))
            bfs::remove(symlinkPath, ec);
        bfs::create_symlink(fullpath, symlinkPath, ec);
    }
}

void cleanup()
{
    // now clean up
    string logFile("/tmp/mksim_error_" + simulatorName + ".txt");
    std::ofstream             out(logFile, ios::app);
    boost::system::error_code ec;

    try
    {
        // remove the simlink
        if (cleanupLink)
        {
            bfs::path dir = "/opt/ltx/testers/" + simulatorName;
            bfs::remove_all(dir, ec);
            if (ec)
                out << dir << " " << ec.message() << " " << ec << std::endl;
        }
        // remove the simulator that was generated
        if (cleanupSim)
        {
            int counter = 0;
            while (bfs::exists(simulatorPath) && counter++ < 600)
            {
                bfs::remove_all(simulatorPath, ec);
                if (ec)
                {
                    out << "Sim:" << simulatorPath << " " << ec.message() << " " << ec << std::endl;
                    usleep(500000); // wait .5 sec
                }
            }
        }
    }
    catch (std::exception& e)
    {
        out << __FUNCTION__ << " " << simulatorName << " exception" << e.what() << std::endl;
        std::cerr << "Error removing simulator: " << simulatorName << ". " << e.what() << std::endl
                  << flush;
        return; // keep error file
    }
    bfs::remove_all(logFile, ec);
}

void exitProcess(int /*sig_num*/, siginfo_t* /*info*/, void* /*ucontext*/)
{
    exitFlag = true;
}

int main(int argc, const char* argv[])
{
    try
    {
        // get arguments
        scanArgs(argc, argv);

        // create the simulator
        CreateEmptySimulator();

        // print the full simulator path
        cout << simulatorPath << endl;
        // close stdout so the calling process will stop blocking
        fclose(stdout);
        fclose(stderr);

        if (cleanupSim)
        {
            // Make it so we get asked to exit if the parent process dies
            prctl(PR_SET_PDEATHSIG, SIGINT);

            // Make sure we call the cleanup function
            struct sigaction intAction;
            intAction.sa_sigaction = exitProcess;
            sigemptyset(&intAction.sa_mask);
            intAction.sa_flags = SA_SIGINFO;

            sigaction(SIGINT, &intAction, NULL);
            sigaction(SIGHUP, &intAction, NULL);
            sigaction(SIGQUIT, &intAction, NULL);
            sigaction(SIGABRT, &intAction, NULL);
            sigaction(SIGTERM, &intAction, NULL);

            // wait until we get a sigint
            while (!exitFlag)
                usleep(1000000);

            cleanup();
        }
    }
    catch (exception& e)
    {
        cerr << e.what() << endl;
    }
    return 0;
}
