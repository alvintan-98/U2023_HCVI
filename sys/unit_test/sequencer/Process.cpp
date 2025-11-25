#include "Process.h"
#include <iostream>
#include <fstream>
#include <set>
#include <string>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <boost/filesystem.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/xpressive/xpressive.hpp>

using namespace std;
namespace bfs = boost::filesystem;
namespace xpr = boost::xpressive;

//-----------------------------------------------------------------------------
//
// Find the process info for every process.
//
//-----------------------------------------------------------------------------

PidInfo ReadProcess(bfs::path const & path)
{
    int procPid = atoi(path.filename().c_str());
    if (procPid == 0)
        throw std::runtime_error("Invalid pid");

    bfs::path p = path / "stat";
    ifstream file(p.c_str());
    std::string line;
    std::getline(file, line);
    if (line.empty())
        throw std::runtime_error("Invalid stat file");

    xpr::smatch match;
    xpr::sregex rex = xpr::sregex::compile("^(\\d+)\\s+(\\([^)]+\\))\\s+(\\S+)\\s+(\\d+)\\s+(\\d+)\\b");
    if (!xpr::regex_search(line, match, rex))
        throw std::runtime_error("Invalid stat line");

    PidInfo pi;

    pid_t pid = boost::lexical_cast<pid_t>(match[1].str());
    pi.pid = pid;
    pi.name = match[2].str();
    pi.ppid = boost::lexical_cast<pid_t>(match[4].str());
    pi.grp  = boost::lexical_cast<pid_t>(match[5].str());

    try
    {
        pi.exe = bfs::read_symlink(path / "exe").string();
    }
    catch(exception&)
    {
        // ignore any errors for the exe path
    }

    return pi;
}

PidInfo ReadProcess(pid_t pid)
{
    std::stringstream strm;
    strm << "/proc/" << pid;
    return ReadProcess(strm.str());
}

ProcessMap ReadAllProcesses()
{
    ProcessMap processes;

    // Match the /proc/*/stat file, whose process names might have spaces

    for (bfs::directory_iterator it("/proc"); it != bfs::directory_iterator(); ++it)
    {
        try
        {
            // Make sure the entry is a numeric pid
            auto data = ReadProcess(*it);
            processes[data.pid] = std::move(data);
        }
        catch (exception &)
        {
            // If anything went wrong reading the process's info, then
            // just ignore that process. This can happen for example
            // if the process goes away after we open the ifstream.
        }
    }

    return processes;
}
