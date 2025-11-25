#ifdef __linux__
#include "UipcPortsDir.h"
#include "UipcUMask.h"
#include <sys/time.h>
#include <sstream>
#include <unistd.h>

using namespace std;
using namespace LTXC::Uipc;


//-----------------------------------------------------------------------------
//
// The returned filename only has to be unique on this host.
//
//-----------------------------------------------------------------------------

static string makeUniqueName()
{
    struct timeval tv;
    gettimeofday(&tv, 0);

    stringstream stream;
    stream << hex << tv.tv_sec << tv.tv_usec << random();

    return stream.str();
}


//-----------------------------------------------------------------------------
//
// Checks if the specified directory exists or not.
//
//-----------------------------------------------------------------------------

static bool doesDirExist(const string& path)
{
    struct stat stats;

    // Does the path refer to a directory?

    if (stat(path.c_str(), &stats) != 0)
        return false;

    if (!S_ISDIR(stats.st_mode))
        return false;

    // Can we access it?

    return (access(path.c_str(), R_OK | W_OK | X_OK) == 0);
}


//-----------------------------------------------------------------------------
//
// Creates the specified directory and opens up it's permissions.
// Assumes that all the parent directories already exist.
//
// Returns true if the directory was successfully created.
//
//-----------------------------------------------------------------------------

static bool createDirectory(const string& path)
{
    if ((mkdir(path.c_str(), 0777) != 0) && (errno != EEXIST))
        return false;

    if (chmod(path.c_str(), S_IRUSR | S_IWUSR | S_IXUSR | S_IRGRP | S_IWGRP | S_IXGRP | S_IROTH | S_IWOTH | S_IXOTH) != 0)
        return false;

    return true;
}


//-----------------------------------------------------------------------------
//
// Remembers the backup path.
//
//-----------------------------------------------------------------------------

static string getInitialPortsDir()
{
    string portsDirPath = getenv("LTXC_UIPC_PORTS_DIR") ?: "";

    // If the environment variable is already set
    // (by a parent process), then just use it.

    if (!portsDirPath.empty())
        return portsDirPath;

    // Remember for later.

    portsDirPath = "/tmp/ltxc_uipc_ports/" + makeUniqueName();

    // Set for child processes.

    setenv("LTXC_UIPC_PORTS_DIR", portsDirPath.c_str(), 0);

    return portsDirPath;
}


static const string& portsDirPath()
{
    static string* instance = new string(getInitialPortsDir());

    return *instance;
}


//-----------------------------------------------------------------------------
//
// This will return something like one of the following:
//
//     /opt/ltx/testers/<tester>/ltxc_uipc_ports/<service>.uipc
//     /u/name/synchro_sim/<tester>/ltxc_uipc_ports/<service>.uipc
//     /tmp/ltxc_uipc_ports/55cc-369a-cc4c-73c8-<service>.uipc
//
// If we end up using the tmp directory, we need to ensure that the filename
// is unique because multiple users could be using the same service. We don't
// make a unique directory per session because we would not know when to delete
// it if the last service goes away.
//
//-----------------------------------------------------------------------------

string PortsDir::getFilename(const string& tester, const string& service)
{
    string portsDir = getPortsDir(tester);

    if (portsDir != "/tmp/ltxc_uipc_ports")
        return portsDir + "/" + service + ".uipc";
    else
        return portsDirPath() + "-" + service + ".uipc";
}


//-----------------------------------------------------------------------------
//
// This will return something like one of the following:
//
//     /opt/ltx/testers/<tester>/ltxc_uipc_ports
//     /u/name/synchro_sim/<tester>/ltxc_uipc_ports
//     /tmp/ltxc_uipc_ports
//
//-----------------------------------------------------------------------------

string PortsDir::getPortsDir(const string& tester)
{
    string portsDir;

    string testerNameOrPath = tester;
    if (testerNameOrPath.empty())
    {
        const char* testerNameOrPathStr = getenv("LTX_TESTER");
        if (testerNameOrPathStr)
            testerNameOrPath = testerNameOrPathStr;
    }

    // If the tester name has been specified, then try to use it.

    if (!testerNameOrPath.empty())
    {
        size_t pos = testerNameOrPath.find_last_of('/');
        pos        = (pos == string::npos) ? 0 : pos + 1;

        // Use the link in /opt/ltx/testers if
        // it exists for the specified tester.

        portsDir = "/opt/ltx/testers/";
        portsDir += testerNameOrPath.substr(pos);

        if (doesDirExist(portsDir))
        {
            portsDir += "/ltxc_uipc_ports";

            // Make sure the containing directory exists.
            if (doesDirExist(portsDir) || createDirectory(portsDir))
                return portsDir;
        }

        // The /opt/ltx/testers/<tester> directory didn't exist
        // see whether the passed in string is a tester dir.
        if (pos > 0)
        {
            portsDir = testerNameOrPath;
            if (doesDirExist(portsDir))
            {
                portsDir += "/ltxc_uipc_ports";

                // Make sure the containing directory exists.
                if (doesDirExist(portsDir) || createDirectory(portsDir))
                    return portsDir;
            }
        }

        // so let's try /u/<home>/synchro_sim/<tester>
        const char* home = getenv("HOME");
        if (home && *home)
        {
            portsDir = home;
            portsDir += "/synchro_sim/";
            portsDir += testerNameOrPath.substr(pos);

            if (doesDirExist(portsDir))
            {
                portsDir += "/ltxc_uipc_ports";

                // Make sure the containing directory exists.
                if (doesDirExist(portsDir) || createDirectory(portsDir))
                    return portsDir;
            }
        }
        std::stringstream message;
        message << "failed to get ports directory on tester " << tester;

        struct stat stats;
        message << " " << portsDir;
        message << (stat(portsDir.c_str(), &stats) ? " can stat" : " cannot stat");
        message << (S_ISDIR(stats.st_mode) ? " is dir" : " is not dir");
        message << (access(portsDir.c_str(), R_OK | W_OK | X_OK) ? " can access" : " can not access");

        throw std::runtime_error(message.str());
    }

    // None of the previous locations worked, so use the default.
    // Make sure the containing directory exists.

    portsDir = "/tmp/ltxc_uipc_ports";

    if (!doesDirExist(portsDir))
        createDirectory(portsDir);

    return portsDir;
}


#endif
