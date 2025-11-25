#include "GlobalFixture.h"
#include <iostream>
#include <boost/filesystem.hpp>
#include <boost/program_options.hpp>
#include <boost/test/unit_test.hpp>
#include <algorithm>
#include "tpra/TpraDetails.h"


using namespace std;
namespace bfs = boost::filesystem;
namespace bpo = boost::program_options;


static string unisonRelease;
static string tpraFile;
static string buildNumber;
static string tempDir;


GlobalFixture::GlobalFixture()
{
    scanArgs();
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

const string& GlobalFixture::getTpraFile()
{
    return tpraFile;
}

const string& GlobalFixture::getTempDir()
{
    return tempDir;
}


void GlobalFixture::scanArgs()
{
    bpo::options_description desc("Allowed options");
    desc.add_options()("help,h", "help message")("tempDir", bpo::value<string>(), "tempDir")("tpraFile,r", bpo::value<string>(), "tpraFile");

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

    if (args.count("tpraFile"))
        tpraFile = args["tpraFile"].as<string>();
    else
    {
        const char* DEFAULT_TPRA = getenv("DEFAULT_TPRA");
        if (DEFAULT_TPRA)
            tpraFile = DEFAULT_TPRA;
    }
    if (!tpraFile.empty())
    {
        UTL::TPRA::TpraDetails tpraDetails(tpraFile);
        if (tpraDetails.Valid())
        {
            unisonRelease = tpraDetails.GetVersion();
            buildNumber   = tpraDetails.GetBuildNumber();
        }
        else if (!tpraDetails.GetErrors().empty())
            throw runtime_error("Invalid TPRA file " + tpraFile + ": " + tpraDetails.GetErrorString());
    }


    if (tpraFile.empty())
        throw std::runtime_error("TPRA file not set. Please specify the -tpraFile parameter.");

    if (args.count("tempDir"))
        tempDir = args["tempDir"].as<string>();

if (tempDir.empty())
    throw std::runtime_error("tempDir not set. Please specify the -tempDir parameter.");
}
