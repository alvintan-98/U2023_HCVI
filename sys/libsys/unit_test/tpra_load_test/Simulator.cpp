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

void printTime(std::string str)
{
     std::time_t result = std::time(NULL);
     std::cout << str << ": " << std::asctime(std::localtime(&result)) << std::endl;
}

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

static std::string getArchName()
{
    std::string archName;
    utsname buf;

    BOOST_REQUIRE(uname(&buf) != -1);

    for (char *ptr = buf.sysname; *ptr; ++ptr)
        *ptr = (char)tolower(*ptr);

    for (char *ptr = buf.release; *ptr; ++ptr)
    {
        if (*ptr == '-')
        {
            *ptr = 0;
            break;
        }
    }
    archName = buf.machine;
    archName += "_";
    archName += buf.sysname;
    archName += "_";
    archName += buf.release;

    return archName;
}

static std::string getReleasePath(const std::string &releaseName)
{
  return std::string("/opt/ltx/releases/") + releaseName;
}

static std::string getArchPath(const std::string &releaseName)
{
  return getReleasePath(releaseName) + "/" + getArchName();
}

std::string CopySimulator(const std::string &ReleaseName,
                   const std::string &SourceSim,
                   const std::string &DestSim)
{
    std::string username = Cosmos::ProcessInfo::getUserName();
    std::string homedir  = getenv("HOME")?:"";

    std::string sourceDir = getArchPath(ReleaseName) + "/default_sims/" + SourceSim;


    std::string destDir = homedir + "/synchro_sim/" + DestSim;
    BOOST_REQUIRE(!bfs::exists(destDir));
    BOOST_REQUIRE(bfs::create_directory(destDir));
    BOOST_REQUIRE(bfs::exists(destDir));

    bfs::recursive_directory_iterator endItr;
    for (bfs::recursive_directory_iterator itr(sourceDir); itr != endItr; ++itr)
    {
        std::string relative = itr->path().string();
        boost::replace_first(relative, sourceDir, "");
        std::string destFile = destDir + relative;

        bfs::copy(itr->path(), destFile);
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


Simulator::Simulator(const std::string &releaseName, const std::string simType): releaseName(releaseName)
{
    customerDir = getenv("CUSTOMER_DIR")?:"";
    setenv("LTXHOME", customerDir.c_str() ,1);
    std::stringstream strm;
    strm << Cosmos::ProcessInfo::getHostName() << "_tpra_ut_" << getpid() << "_" << simType;
    simName = strm.str();
    simDir = CopySimulator(releaseName, simType, simName);
    bfs::copy_file("master_configs/unison_config_"+simType,simDir+"/pwrup/unison_config", bfs::copy_options::overwrite_existing);
    loaded = false;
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
    //system(std::string(customerDir + "/bin/MethodCompiler -f " + unaFile).c_str());
    printTime("Load");
    std::cout << "Loading program " << customerDir << "/com/cex -t " << simName << " -c load " << unaFile << " -display " << std::endl;
    system(std::string(customerDir + "/com/cex -t " + simName + " -c load " + unaFile + " -display").c_str());
    sleep(3);
    std::cout << exec( customerDir + "/com/cex -t " + simName + " -c program_load_done" ) << std::endl;
    printTime("Get pid");
    pid = exec("/bin/ps ax | /bin/grep utlrt | /bin/grep " + simName +" | /bin/grep -v grep | /bin/awk -F ' ' '{print $1}'");
    std::replace( pid.begin(), pid.end(), '\n', ' ');
    std::cout << pid << std::endl;
    printTime("CheckError");
    loaded = true;
    sleep(3);
    return CheckError();
}

std::set<std::string> Simulator::getTpraList()
{
    std::set<std::string> rval;
    std::stringstream ss(exec(customerDir + "/com/cex -t " + simName + " -c plugin_list"));
    std::string line;
    while(std::getline(ss,line,'\n'))
    {
        if(line.find(" ") == std::string::npos)
            rval.insert(line);
    }
    return rval;
}

bool Simulator::CheckError()
{
    if(!bfs::exists(simDir+"/log/errlog.txt"))
    {
        std::cerr << "Missing: " << simDir << "/log/errlog.txt" << std::endl;
        return false;
    }
    {
    std::ifstream infile { simDir+"/log/errlog.txt" };
    std::string file_contents((std::istreambuf_iterator<char>(infile)), std::istreambuf_iterator<char>());
    if(!file_contents.empty())
    {
        std::cerr << file_contents << std::endl;
        return false;
    }
    std::cout << simDir << "/log/errlog.txt Passed" << std::endl;
    }

    if(!bfs::exists(simDir+"/log/dlog.txt"))
        return true;
    std::ifstream infile { simDir+"/log/dlog.txt" };
    std::string file_contents((std::istreambuf_iterator<char>(infile)), std::istreambuf_iterator<char>());
    if(!file_contents.empty())
    {
        int count = std::count(std::istream_iterator<std::string>(infile),
                       std::istream_iterator<std::string>(),
                       "StackTrace");
        if(count == 0)
            return true;
    }
    else 
        return true;
    std::cerr << simDir << "/log/dlog.txt Failed" << std::endl;
    return false;
}

void Simulator::Run()
{
    std::cout << customerDir + "/com/cex -t " + simName + " -c start" << std::endl;
    std::cout << exec( customerDir + "/com/cex -t " + simName + " -c start -nowait") << std::endl;
}


bool Simulator::Stop()
{
    if (loaded)
    {
        printTime("Unload");
        std::cout << customerDir + "/com/cex -t " + simName + " -c unload" << std::endl;
        sleep(3);
        std::cout << exec( customerDir + "/com/cex -t " + simName + " -c unload") << std::endl;
        sleep(3);
        std::cout << exec( customerDir + "/com/cex -t " + simName + " -c program_loaded" ) << std::endl;
        loaded = false;
    }
    sleep(3);
    return CheckError();
}

void Simulator::KillTesterManually()
{
    exec(std::string("/bin/ps ux | /bin/grep " + simName + "| /bin/awk '{ print $2}' | /bin/xargs /bin/kill -9"));
}

std::set<std::string> Simulator::getLoadedPlugins()
{
    std::set<std::string> rval;
    std::stringstream ss(exec("/usr/sbin/lsof -p "+pid+" 2> /dev/null | /bin/grep \"/plugins/\" | /bin/awk -F '"+archName+"' '{print $2}' | /bin/awk -F ' ' '{print $1}'"));
    std::string line;
    while(std::getline(ss,line,'\n'))
    {
        if(line.find(" ") == std::string::npos)
            rval.insert(bfs::path(line).parent_path().string());
    }
    return rval;
}

Simulator::~Simulator()
{
    Stop();
    printTime("Restart_tester");
    if(!customerDir.empty())
    {
        std::cout << customerDir << "/customer/com/restart_tester -k " << simName;
        std::cout << exec(customerDir + "/customer/com/restart_tester -k " + simName +  + " 2>&1") << std::endl;
    }
    printTime("Remove sim");
    std::string dir = std::string(getenv("HOME")) + "/synchro_sim/" + simName;
    sleep(4);
    try{
    if (boost::filesystem::exists(dir))
       boost::filesystem::remove_all(dir);
       //exec("/usr/bin/rm -rf " + dir);
    }catch(const std::exception &e)
    {
        std::cout << e.what() << std::endl;
        exec("/usr/bin/rm -rf " + dir);
    }
    dir = "/opt/ltx/testers/" + simName;
    if (boost::filesystem::exists(dir))
        boost::filesystem::remove(dir);
    printTime("Removed sim");
}

std::string Simulator::getName()
{
    return simName;
}

