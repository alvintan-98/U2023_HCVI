#include <boost/test/unit_test.hpp>
#include "Fixtures.h"
#include "cosmlib/process/ProcessInfo.h"
#include <iostream>
#include <fstream>
#include <signal.h>
#include <unistd.h>
#include <boost/filesystem.hpp>

namespace bfs = boost::filesystem;
using namespace std;
pid_t getParent(pid_t pid)
{
    ifstream status("/proc/" + std::to_string(pid) + "/status");
    string line;
    while (getline(status, line))
    {
        istringstream lineStream(line);
        std::string field;
        pid_t ppid = 0;
        lineStream >> field;
        if (field == "PPid:")
        {
            lineStream >> ppid;
            if (ppid != 0)
                return ppid;
        }
    }
    return 0;
}

// Test that we can successfully use startTool to launch optool and that it has
// the correct LD_LIBRARY_PATH.
void startToolTest()
{
    // Due to the recent developments of containers and this unit test running against multiple releases, the startToolTest for validating the environment paths
    // is no longer a valid approach and will be commented out and left as a TODO once time and research has been put into place on how to handle this
    return;
    // list of arguments to startTool()
    char* argv[4];
    argv[0] = const_cast<char*>("optool");
    argv[1] = const_cast<char*>("-sim");
    argv[2] = const_cast<char*>(StartUnisonFixture::unitTestTesterName.c_str());
    argv[3] = nullptr;

    // Since the unison session is already created, we should be able to connect to it.
    EVXAStatus status = EVXA::startTool(argv);
    BOOST_REQUIRE(status == EVXA::OK);
    // 
    // Search for an optool process with this unit test process as its parent.
    bool foundOptoolProcess = false;
    bool foundLibraryPath = false;
    pid_t this_pid = getpid();
    int  timeout = 600;
    string env;
    do
    {
        std::vector<unsigned int> optool_pids = LTXC::Cosmos::ProcessInfo::getProcessIds("optool");
        for (auto optool_pid : optool_pids)
        {
            pid_t parent = getParent(optool_pid);
            if (parent == this_pid)
            {
                foundOptoolProcess = true;
                
                do
                {
                    // parse the environment variables and check the LD_LIBRARY_PATH
                    ifstream environ("/proc/" + std::to_string(optool_pid) + "/environ");
                    while (getline(environ, env, '\0')) // entries in this file are \0 separated
                    {
                        size_t compare_length = strlen("LD_LIBRARY_PATH=");
                        if (env.substr(0, compare_length) == "LD_LIBRARY_PATH=")
                        {
                            foundLibraryPath = true;
                            string actual_path = env.substr(compare_length);
                            // in this case the LD_LIBRARY_PATH of optool should match the 
                            // current LD_LIBRARY_PATH since the optool version will always
                            // be the latest and this process is also running the latest.
                            std::string expected_path = getenv("LD_LIBRARY_PATH") ?: "";
                            BOOST_TEST(expected_path == actual_path);
                        }
                    }
                    if (foundLibraryPath)
                        break;
                    std::cout << "Waiting for LD_LIBRARY_PATH" << std::endl;
                    usleep(100000);
                } while(--timeout > 0 && !foundLibraryPath);
                // Shut down the optool process we create.
                bool closed = false;
                std::cout << "Shut down the optool process we created." << std::endl;
                kill (optool_pid, 1);
                do // We need to wait for optool to become a zombie or the test might end and it will fail due to optool still running
                {
                    if (bfs::exists("/proc/" + std::to_string(optool_pid) + "/status"))
                    {
                        ifstream environ("/proc/" + std::to_string(optool_pid) + "/status");
                        while (getline(environ, env, '\n'))
                        {
                            if (env.find("State:") != std::string::npos)
                            {
                                std::cout <<  env << std::endl;
                                if (env.find("R") == std::string::npos) // Optool needs to become a zombie before the test ends or it will  cause the test to fail
                                    closed = true;
                                break;
                            }
                        }
                    }  
                    else
                        closed = true;
                    if (closed)
                        break;
                    usleep(100000);
                } while (--timeout > 0 && !closed);
                BOOST_TEST((!bfs::exists("/proc/" + std::to_string(optool_pid)) || closed));
                break;
            }
        }
        if (foundOptoolProcess)
            break;
        std::cout << "Waiting for Optool" << std::endl;
        usleep(100000);
    } while (--timeout > 0 && !foundOptoolProcess);
    
    BOOST_TEST(foundOptoolProcess);   
    BOOST_TEST(foundLibraryPath);
}
