
#include "Fixtures.h"
#include "cosmlib/file/FileUtil.h"
#include "cosmlib/process/ProcessInfo.h"
#include <boost/filesystem.hpp>
#include <boost/test/unit_test.hpp>
#include <iostream>
#include <unistd.h>

namespace fs = boost::filesystem;
using namespace LTXC;
using namespace std;

CreateSimulator::CreateSimulator(string simulatorNameArg)
    : createdSim(false)
    , testerPath()
{
    try
    {
        string archName = LTXC::Cosmos::FileUtil::getArchName();
        char   cwd[PATH_MAX];
        getcwd(cwd, PATH_MAX);
        fs::path curPath(cwd);
        string    simdir;
        string    homeDir = getenv("HOME") ?: "";
        if (homeDir.empty())
            throw runtime_error("HOME environment variable is not set");
        fs::path simdir_path = homeDir + "/synchro_sim";
        testerPath            = simdir_path.native();

        fs::path mksim_path   = fs::path("/vobs/release") / string(archName) / "/bin/mksim";
        string    mksimCommand = mksim_path.native();
        // sim directory (optional)
        mksimCommand += " -d " + testerPath;

        // simulator name (optional)
        //if (!simulatorName.empty())
        //    mksimCommand += " -s " + simulatorName;

        FILE* pipe = popen(mksimCommand.c_str(), "r");
        if (!pipe)
            throw runtime_error("popen failed");

        // Read all its output
        string result;
        char   buffer[1024];

        while (!feof(pipe))
        {
            if (fgets(buffer, sizeof(buffer), pipe))
                result += buffer;
        }

        // Note: do not call pclose. That will wait for mksim to exit and it doesn't
        // strip whitespace (result will have a carriage return that we don't want)
        result.erase(remove_if(result.begin(), result.end(),
                               [](unsigned char c) { return std::isspace(c); }),
                     result.end());

        size_t lastSlash = result.rfind("/");
        if (lastSlash == string::npos)
            throw runtime_error("mksim output unexpected: " + result);
        simulatorName = result.substr(lastSlash + 1);
        cout << "Created simulator " << simulatorName << endl;
        if (LTXC::Cosmos::FileUtil::runningOnTester())
        {
            char buffer[128];
            if (gethostname(buffer, 128) == 0)
                testerName = buffer;
            else
                throw runtime_error("gethostname failed.");
        }
        else
            testerName = simulatorName;
    }
    catch (exception& e)
    {
        cerr << __FUNCTION__ << " " << e.what() << endl;
    }
}

CreateSimulator ::~CreateSimulator() {}
