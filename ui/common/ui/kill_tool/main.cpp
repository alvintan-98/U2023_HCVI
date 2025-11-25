#include <iostream>
#include "UnisonPlugin.h"
#include "InternalToolManager.h"
#include "boost/filesystem/config.hpp"
#include "boost/filesystem/convenience.hpp"
#include "boost/filesystem/string_file.hpp"
#include <string>
#include "boost/filesystem/operations.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

#include <errno.h>
// waitpid
#include <sys/types.h>
#include <sys/wait.h>

#include <signal.h>

#include <boost/filesystem.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/xpressive/xpressive.hpp>
#include <boost/program_options.hpp>

namespace fs = boost::filesystem;
namespace rx = boost::xpressive;
namespace po = boost::program_options;

// For GetTesterSubdirPath
using namespace ToolManagerHelpers;

// Note that while TEMP_FAILURE_RETRY() should not be required
// as we're not changing signals, use it anyway.

typedef std::vector<std::pair<fs::path,pid_t> > vector_type;

vector_type StillRunning(vector_type const & vec)
{
    vector_type retVal;
    retVal.reserve(vec.size());

    for(vector_type::value_type const & data : vec)
    {
        pid_t pid = data.second;
        if (TEMP_FAILURE_RETRY(kill(pid,0)) == 0)
        {
            retVal.push_back(data);
        }
    }
    return retVal;
}

void SendKill(vector_type const & vec, int sig, bool group = false)
{
    for(vector_type::value_type const & data : vec)
    {
        fs::path const & file = data.first;
        // If the file doesn't exist, the tool likely quit already
        if (!fs::exists(file))
            continue;
        pid_t pid = data.second;
        try
        {
            errno = 0;

            if (TEMP_FAILURE_RETRY(kill(group ? -pid : pid,sig)) != 0)
            {
                if (errno == ESRCH && fs::exists(file) && fs::is_regular_file(file))
                {
                    fs::remove(file);
                }
            }
        }
        catch(std::exception & ex)
        {
        }
    }
}

void TerminateAll(vector_type const & vec)
{
    vector_type running = StillRunning(vec);
    if (!running.empty())
    {
        struct timespec ts;
        // Sleep for 1 second to a max of 10 times,
        // so long as there are still running pids
        for(size_t it = 0; it < 5 && !running.empty(); ++it)
        {
            ts.tv_sec = 1;
            ts.tv_nsec = 0;
            TEMP_FAILURE_RETRY (nanosleep (&ts, &ts));
            // Prune the still running list each time
            running = StillRunning(running);

            // Keep sending SIGTERM, but to entire process group
            SendKill(running, SIGTERM, true);
        }
        running = StillRunning(running);
        if (!running.empty())
        {
            SendKill(running, SIGKILL, true);
            running = StillRunning(running);
            if (!running.empty())
            {
                bool first = true;
                std::cerr << "kill_3p_tools: Failed to kill the following PIDs with SIGKILL: ";
                for(vector_type::value_type const & data : running)
                {
                    if (!first)
                        std::cerr << ", ";
                    first = false;
                    std::cerr << data.second;
                }
                std::cerr << std::endl;
            }
        }
    }
}

const int signals[] = { SIGINT, SIGTERM, SIGQUIT };

void SignalHandler(int val)
{
    std::stringstream strm;
    strm << "Signal caught: " << strsignal(val) << "(" << val << ")";
    throw std::runtime_error(strm.str());
}

// Monitors 'pid' until it exits
void MonitorPid(pid_t pid)
{
    for(int sig : signals)
    {
        if (signal(sig, SignalHandler) == SIG_ERR)
        {
            throw std::runtime_error("Could not initialize signal handlers");
        }
    }
    std::stringstream strm;
    strm << "/proc/" << pid;
    fs::path proc = strm.str();
    if (TEMP_FAILURE_RETRY(kill(pid,0)) == 0 && fs::is_directory(proc))
    {
        std::time_t tm1 = last_write_time(proc);

        /*fs::file_status stat = */fs::status(proc);
        /*fs::file_status stat2 = stat;*/

        errno = 0;
        struct timespec ts;
        while (TEMP_FAILURE_RETRY(kill(pid, 0)) == 0 || errno != ESRCH)
        {
            std::time_t tm2 = last_write_time(proc);
            if (tm2 != tm1)
                break;
            ts.tv_sec = 1;
            ts.tv_nsec = 0;
            TEMP_FAILURE_RETRY (nanosleep (&ts, &ts));
        }
    }
    else
    {
        std::stringstream strm;
        strm << "PID not running: " << pid;
        throw std::invalid_argument(strm.str());
    }
}

int main(int argc, char * argv[])
{
    po::options_description desc("Allowed options");
    desc.add_options()
        ("help,h", "produce help message")
        ("tester,t", po::value<std::string>(), "tester name")
        ("ltx_path,l", po::value<std::string>(), "testers directory - typically /opt/ltx/ltx_os")
        ("monitor,m", po::value<pid_t>(), "monitor pid - will kill tools when pid exits");

    po::variables_map vm;
    try
    {
        po::store(po::parse_command_line(argc, argv, desc), vm);
        po::notify(vm); 
    }
    catch(std::exception & ex)
    {
        std::cerr << ex.what() << std::endl;
        std::cerr << desc << std::endl;
        return 1;
    }

    if (vm.count("help"))
    {
        std::cout << desc << std::endl;
        return 0;
    }

    if (vm.count("tester"))
    {
        setenv("LTX_TESTER",vm["tester"].as<std::string>().c_str(),1);
    }
    if (vm.count("ltx_path"))
    {
        setenv("LTXHOME",vm["ltx_path"].as<std::string>().c_str(),1);
    }


    if (vm.count("monitor"))
    {
        try
        {
            MonitorPid(vm["monitor"].as<pid_t>());
        }
        catch(std::invalid_argument & ex)
        {
            std::cerr << ex.what() << std::endl;
        }
        catch(std::exception & ex)
        {
        }
    }

    fs::path pidDir;

    try
    {
        pidDir = GetTesterSubdirPath("pid", false);
    }
    catch(std::exception & ex)
    {
        std::cerr << ex.what() << std::endl;
        return 1;
    }
    if (!fs::is_directory(pidDir))
        return 0;



    try
    {
        // Ignore further signals
        for(int sig : signals)
        {
            if (signal(sig, SIG_IGN) == SIG_ERR)
            {
                throw std::runtime_error("Could not initialize signal handlers");
            }
        }

        fs::directory_iterator it(pidDir), end;
        
        vector_type launchers, tools;

        rx::sregex rxTool = rx::bos >> (rx::s1=+rx::_d) >> !(rx::s2="_tool") >> rx::eos;

        for(fs::path const & file : std::make_pair(it, end))
        {
            try
            {
                rx::smatch what;
                if (rx::regex_match(file.filename().string(), what, rxTool))
                {
                    std::pair<fs::path, pid_t> data(file, 0);
                    data.second = boost::lexical_cast<pid_t>(what[1].str());
                    if (what[2])
                    {
                        tools.push_back(data);
                    }
                    else
                    {
                        launchers.push_back(data);
                    }
                }
                else
                {
                    throw std::runtime_error(std::string("Unexpected filename format: ") + file.string());
                }
            }
            catch(std::exception & ex)
            {
                std::cerr << "kill_3p_tools: Failed to kill " << file << ": " << ex.what() << std::endl;
            }
        }

        // Send SIGTERM to the launchers first
        SendKill(launchers, SIGTERM);
        
        // Wait for 1 second
        // Check for still running each time

        // List of still running processes:
        vector_type running = StillRunning(tools);
        
        for(size_t it = 0; it < 5 && !running.empty(); ++it)
        {
            struct timespec ts;
            ts.tv_sec = 0;
            ts.tv_nsec = 100000000L; 
            TEMP_FAILURE_RETRY (nanosleep (&ts, &ts));
            running = StillRunning(running);
        }

        if (!running.empty())
        {
            // Send SIGTERM directly to the tools instead of the launchers
            SendKill(running, SIGTERM);

            std::cerr << "kill_3p_tools: " << running.size() << " tools still running." << std::endl 
                      << "Sleeping for 5 seconds before sending SIGKILL to tools." << std::endl;

            TerminateAll(running);
        }

        // At this point, if any launchers are still running, wait 10 seconds for them to die
        // If they don't die, something bad probably happened
        // because the launchers are very simple processes that shouldn't hang
        TerminateAll(launchers);
    }
    catch(std::exception & ex)
    {
        std::cerr << "kill_3p_tools: Failed to kill 3rd party tools: " << ex.what() << std::endl;
    }

    return 0;
}
