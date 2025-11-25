#include <boost/test/unit_test.hpp>
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/file/FileUtil.h"
#include <iostream>
#include <unistd.h>
#include <stdlib.h>
#include "boost/filesystem.hpp"
#include <sys/wait.h>

namespace fs = boost::filesystem;
using namespace LTXC::Cosmos;
using namespace std;

ostream& operator<< (ostream& out, std::set<unsigned int> const& values)
{
    for (auto value : values)
        cout << value << ", ";
    return out;
}

BOOST_AUTO_TEST_SUITE(ProcessInfoUnitTest);

bool checkEnvFile(pid_t pid, string const& expected)
{
    std::string filename = "/proc/" + to_string(pid) + "/environ";
    BOOST_TEST(fs::exists(filename));
    std::ifstream testFile(filename);
    std::string line;
    bool foundLD_LIBRARY_PATH = false;
    while (getline(testFile, line, '\0'))
    {
        if (line.find("LD_LIBRARY_PATH=") == 0)
        {
            foundLD_LIBRARY_PATH = true;
            BOOST_TEST(line == expected);
        }
    }
    return (foundLD_LIBRARY_PATH);
}

BOOST_AUTO_TEST_CASE(ProcessInfoUnitTestA)
{
    // I don't have a good way to test these other than copying the code
    // from the implementation itself.
    // BOOST_TEST(ProcessInfo::getUserName() == "");
    // BOOST_TEST(ProcessInfo::getHostName() == "");
    // BOOST_TEST(ProcessInfo::getUserGroups() == std::vector<std::string>({""}));

    BOOST_TEST(ProcessInfo::getProcessName() == "cosmLibUnitTest.ut");
    BOOST_TEST(ProcessInfo::getHomeDir() == (getenv("HOME") ?: ""));
    char cwd[PATH_MAX+1];
    getcwd(cwd, PATH_MAX + 1);
    std::string expectCommandLine = string(cwd) + "/cosmLibUnitTest.ut";
    std::string actualCommandLine = ProcessInfo::getCommandLine(getpid());
    BOOST_TEST(expectCommandLine == actualCommandLine);
    BOOST_TEST(ProcessInfo::getProcessOwner(getpid()) == getuid());
    BOOST_TEST(ProcessInfo::getProcessIds("cosmLibUnitTest.ut", false) == std::vector<unsigned int>({static_cast<unsigned int>(getpid())}));
    BOOST_TEST(ProcessInfo::getProcessId() == getpid());
    BOOST_TEST(ProcessInfo::getParentId() == getppid());
    BOOST_TEST(ProcessInfo::getUserId() == getuid());
    ProcessInfo::ExecuteResults result;
// TODO: This does not work reliably on a build VM
#if 0
    std::string processFile(FileUtil::getArchPath() + "/com/launcher");
    std::string test_ld_library_path = "/opt/ltx/releases/U1909/updates/123456/" + FileUtil::getArchName() + "/lib64:/tmp/libdir:/opt/ltx/releases/U1909/" + FileUtil::getArchName() + "/bin";
    std::string expected_ld_library_path = "LD_LIBRARY_PATH="+FileUtil::getArchPath()+"/lib64:/tmp/libdir:" + FileUtil::getArchPath() + "/bin";
    setenv("LD_LIBRARY_PATH", test_ld_library_path.c_str(), 1);

    std::vector<std::string> args = { "launcher", "-f" };
    result = ProcessInfo::executeUnisonProcess(processFile, args);
    BOOST_TEST(result.pid > 0);
    BOOST_TEST(result.status == -1);
    // wait for process exe to change
    int timeout = 300; // 30 sec
    int count = 0;
    char buf[1024];
    memset(buf, 0, sizeof(buf));
    std::string processExeFile = "/proc/" + to_string(result.pid) + "/exe";
    do
    {
        readlink(processExeFile.c_str(), buf, 1024);
        usleep(100000); // give the exec time to go off in the spawned process (0.1 sec)
    }
    while (strstr(buf, "launcher") == NULL && count++ < timeout);
    BOOST_TEST(count < timeout);
    // Wait for LD_LIBRARY_PATH to show up
    count = 0;
    while (!checkEnvFile(result.pid, expected_ld_library_path) && count++ < timeout)
        usleep(100000); // (0,1 sec)
    BOOST_TEST(count < timeout);

    kill(result.pid, SIGKILL);
#endif
    std::string logfile2("../logFile2.txt");
    std::string processFile2("../testScript2");
    fs::remove(logfile2);
    std::vector<std::string> args2 = { processFile2 };
    result = ProcessInfo::executeUnisonProcess(processFile2, args2, true, logfile2);
    BOOST_TEST(result.pid == -1);
    BOOST_TEST(result.status == 0);
    unsigned int pid = getpid();
    BOOST_TEST(ProcessInfo::getChildren(getppid(), std::set<std::string>()).count(pid) == 1);
    BOOST_TEST(ProcessInfo::getChildren(getppid(), std::set<std::string>({"cosmLibUnitTest.ut"})) == std::set<unsigned int>({pid}));
}

BOOST_AUTO_TEST_SUITE_END()
