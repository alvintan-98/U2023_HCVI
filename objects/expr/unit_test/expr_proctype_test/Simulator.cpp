#include "Simulator.h"
#include "cosmlib/file/FileUtil.h"
#include "cosmlib/process/ProcessInfo.h"
#include <boost/filesystem.hpp>
#include <boost/algorithm/string/replace.hpp>
#include <sys/utsname.h>
#include <boost/test/unit_test.hpp>
#include <bits/stdc++.h> 
#include <fstream>

using namespace LTXC;

namespace bfs = boost::filesystem;

const std::string archName = getenv("ARCH_NAME")?:"";

std::string exec(const std::string cmd)
{
    std::array<char, 128> buffer;
    std::string result;
    std::shared_ptr<FILE> pipe(popen(cmd.c_str(), "r"), pclose);
    if (!pipe) throw std::runtime_error("popen() failed!");
    while (!feof(pipe.get())) {
        if (fgets(buffer.data(), 128, pipe.get()) != NULL)
            result += buffer.data();
    }
    return result;
}

std::string CopySimulator(const std::string &,
                   const std::string &SourceSim,
                   const std::string &DestSim)
{
    std::string username = Cosmos::ProcessInfo::getUserName();
    std::string homedir  = getenv("HOME")?:"";

    std::string sourceDir = Cosmos::FileUtil::getArchPath() + "/default_sims/" + SourceSim;


    std::string destDir = homedir + "/synchro_sim/" + DestSim;
    BOOST_REQUIRE(!bfs::exists(destDir));

    BOOST_REQUIRE(bfs::create_directory(destDir));

    bfs::recursive_directory_iterator endItr;
    for (bfs::recursive_directory_iterator itr(sourceDir); itr != endItr; ++itr)
    {
        std::string relative = itr->path().string();
        boost::replace_first(relative, sourceDir, "");
        std::string destFile = destDir + relative;

        bfs::copy(itr->path(), destFile, bfs::copy_options::overwrite_existing);
    }

    std::vector<std::string> dirs = {destDir + "/pwrup", destDir + "/unison_pwrup"};

    for (int i = 0; i < dirs.size(); ++ i)
    {
        if (bfs::exists(dirs[i]))
        {
            for (bfs::recursive_directory_iterator itr(dirs[i]); itr != endItr; ++itr)
                bfs::permissions(itr->path(), bfs::add_perms|bfs::owner_write);
        }
    }
   return destDir;
}


char simenv[512];
Simulator::Simulator(const std::string &releaseName, const std::string simType): releaseName(releaseName)
{
    customerDir = getenv("CUSTOMER_DIR")?:"";
    setenv("LTXHOME", customerDir.c_str() ,1);
    std::stringstream strm;
    strm << Cosmos::ProcessInfo::getHostName() << "_expr_proctype_ut_" << getpid() << "_" << simType;
    simName = strm.str();
    simDir = CopySimulator(releaseName, simType, simName);
    std::cout << "./unison_config ," + simDir+"/pwrup/unison_config";
    bfs::copy_file("./unison_config", simDir+"/pwrup/unison_config", bfs::copy_options::overwrite_existing);
}

bool Simulator::start(bool launcher)
{
    setenv("TESTER","FX1",1);
    if(launcher)
        exec("/opt/ltx/bin/launcher");
    else 
    {
        exec(customerDir + "/customer/com/restart_tester " + simName + " -nfaproc 2> /dev/null");
    }
    do
    {
        sleep(5);
        std::cout << "Waiting for tester to be ready" << std::endl;
    }
    while(exec(customerDir + "/com/cex -t " + simName + " -c status 2> /dev/null").find("Tester Idle") == std::string::npos);
    return true;
}

bool Simulator::load(std::string unaFile)
{
    // Moved MethodCompiler into build test phase
    //system(std::string(customerDir + "/bin/MethodCompiler -f " + unaFile).c_str());
    std::cout << "Loading program " << customerDir << "/com/cex -t " << simName << " -c load " << unaFile << " -display " << std::endl;
    system(std::string(customerDir + "/com/cex -t " + simName + " -c load " + unaFile + " -display").c_str());
    sleep(3);
    std::cout << exec( customerDir + "/com/cex -t " + simName + " -c program_loaded" ) << std::endl;

    pid = exec("/bin/ps ax | /bin/grep utlrt | /bin/grep " + simName +" | /bin/grep -v grep | /bin/awk -F ' ' '{print $1}'");
    std::replace( pid.begin(), pid.end(), '\n', ' ');
    sleep(3);
    return CheckError();
}

void Simulator::cexCmd(std::string cmd)
{
    std::stringstream ss(exec(customerDir + "/com/cex -t " + simName + " -c " + cmd));
}

bool Simulator::CheckError()
{
    if(!bfs::exists(simDir+"/log/errlog.txt"))
    {
        std::cerr << "Missing: " << simDir << "/log/errlog.txt" << std::endl;
        return false;
    }

    std::ifstream infile { simDir+"/log/errlog.txt" };
    std::string file_contents((std::istreambuf_iterator<char>(infile)), std::istreambuf_iterator<char>());
    if(!file_contents.empty())
    {
        std::cerr << file_contents << std::endl;
        return false;
    }
    return true;
}

void Simulator::Stop()
{
    std::cout << customerDir + "/com/cex -t " + simName + " -c unload" << std::endl;
    sleep(3);
    std::cout << exec( customerDir + "/com/cex -t " + simName + " -c unload") << std::endl;
    sleep(3);
    std::cout << exec( customerDir + "/com/cex -t " + simName + " -c program_load_done" ) << std::endl;
    
    if(!customerDir.empty())
    {   
        std::cout << customerDir << "/customer/com/restart_tester -k " << simName;
        std::cout << exec(customerDir + "/customer/com/restart_tester -k " + simName +  + " 2>&1") << std::endl;
    }
    sleep(3);
}

Simulator::~Simulator()
{
    try
    {
    std::cout << "Unloading program and cleaning tester." << std::endl;
    Stop();
    std::string dir = std::string(getenv("HOME")) + "/synchro_sim/" + simName;
    std::cout << "Removing: " << dir << std::endl;
    boost::filesystem::remove_all(dir);

    dir = "/opt/ltx/testers/" + simName;
    std::cout << "Removing: " << dir << std::endl;
    boost::filesystem::remove_all(dir);
    }
    catch(...)
    {
        std::cout << "failed to clean up sim" << std::endl;
    }
}

std::string Simulator::getName()
{
    return simName;
}

