#include "GlobalFixture.h"
#include <iostream>
#include <fstream>
#include <boost/filesystem.hpp>
#include <boost/program_options.hpp>
#include <boost/test/unit_test.hpp>
#include <algorithm>
#include "WorkstationHost.h"
#include "tpra/TpraDetails.h"


using namespace std;
namespace bfs = boost::filesystem;
namespace bpo = boost::program_options;


static string unisonRelease;
static string simulatorName;
static string simulatorPath;
static string tpraFile;
static string buildNumber;
  

GlobalFixture::GlobalFixture()
{
    scanArgs();
    createSimulator();
}


GlobalFixture::~GlobalFixture()
{
}


const string& GlobalFixture::getUnisonRelease()
{
    return unisonRelease;
}

const string& GlobalFixture::getBuildNumber()
{
    return buildNumber;
}

const string& GlobalFixture::getSimulatorName()
{
    return simulatorName;
}

const std::string& GlobalFixture::getSimulatorPath()
{
    return simulatorPath;
}

const string& GlobalFixture::getTpraFile()
{
    return tpraFile;
}

std::map<std::string,std::string> GlobalFixture::getProcessEnv(pid_t pid)
{
    std::map<std::string,std::string> ret;
    std::string filename = "/proc/" + std::to_string(pid) + "/environ";
    if (!bfs::exists(filename))
        return ret;
    std::ifstream testFile(filename);
    std::string line;
    while (getline(testFile, line, '\0'))
    {
        auto pos = line.find('=');
        if (pos == std::string::npos)
            continue;
        std::string key = line.substr(0, pos);
        std::string value = line.substr(pos+1);
        ret.insert({key, value});
    }
    return ret;
}

void GlobalFixture::scanArgs()
{
    bpo::options_description desc("Allowed options");
    desc.add_options()("help,h", "help message")("tester", bpo::value<string>(), "tester")("tpraFile,r", bpo::value<string>(), "tpraFile");

    bpo::variables_map args;

    try
    {
        auto argc = boost::unit_test::framework::master_test_suite().argc;
        auto argv = boost::unit_test::framework::master_test_suite().argv;
        bpo::store(bpo::parse_command_line(argc, argv, desc), args);
        bpo::notify(args);
    }
    catch (exception& exp)
    {
        cerr << "Error: " << exp.what() << endl
             << desc;
        exit(1);
    }

    if (args.count("help"))
    {
        cout << desc << endl;
        exit(0);
    }

    if (args.count("tester"))
    {
        simulatorName = args["tester"].as<string>();
    }
    else
    {
        simulatorName = getenv("LTX_TESTER") ?: "";
    }

    if (args.count("tpraFile"))
        tpraFile = args["tpraFile"].as<string>();
    else
        tpraFile = getenv("TPRA") ?: "";

    if (!tpraFile.empty())
    {
        UTL::TPRA::TpraDetails tpraDetails(tpraFile);
        if (tpraDetails.Valid())
        {
            unisonRelease = tpraDetails.GetVersion();
            buildNumber = tpraDetails.GetBuildNumber();
        }
        else if (!tpraDetails.GetErrors().empty())
            throw runtime_error("Invalid TPRA file " + tpraFile + ": " + tpraDetails.GetErrorString());
    }


    if (tpraFile.empty())
        throw std::runtime_error("TPRA file not set. Please specify the -tpraFile parameter.");
}


void GlobalFixture::createSimulator()
{
    try
    {
        // fullPath could be a full path or just a name or it could be empty
        bfs::path fullPath = simulatorName;
        std::string simName = fullPath.filename().string();
        std::string simDir(getenv("LOG_DEST") ?: "");

        // if we didn't get a directory from the tester parameter, try this environment variable
        if (simDir.empty())
            simDir = getenv("UNIT_TEST_SIMULATOR_DIR") ?: "";
            
        // mksim returns the actual path to the tester directory
        fullPath = LTXC::Uxi::WorkstationHost::MakeUnitTestSimulator("" , simDir, simName, "");
        simulatorName = fullPath.filename().string();
        simulatorPath = fullPath.string();
        cout << "Created simulator " << simulatorPath << endl;
    }
    catch(exception& e)
    {
        cerr << __FUNCTION__ << " " << e.what() << endl;
    }
}
