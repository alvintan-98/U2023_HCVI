#define BOOST_TEST_MODULE EvxaUnitTest
#include <boost/test/included/unit_test.hpp>
#include "Fixtures.h"
#include <boost/program_options.hpp>
#include <iostream>

using namespace std;
// using namespace LTXC;

namespace bpo = boost::program_options;
//-----------------------------------------------------------------------------
//
// Parses and validates the command-line options
//
//-----------------------------------------------------------------------------

class GlobalFixture
{
public:
    GlobalFixture()
        : simulator(nullptr)
    {
        bpo::options_description desc("Allowed options");
        desc.add_options()("help,h", "help message")("tester", bpo::value<string>(), "tester")("release,r", bpo::value<string>(), "release");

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
            StartUnisonFixture::unitTestTesterName = args["tester"].as<string>();
        else
        {
            const char* LTX_TESTER = getenv("LTX_TESTER");
            if (LTX_TESTER)
                StartUnisonFixture::unitTestTesterName = LTX_TESTER;
        }
        if (args.count("release"))
            StartUnisonFixture::unitTestReleaseList = args["release"].as<string>();

        simulator = new CreateSimulator(StartUnisonFixture::unitTestTesterName);
    }

    ~GlobalFixture()
    {
        delete simulator;
    }

    GlobalFixture(const GlobalFixture&) = delete;
    GlobalFixture& operator=(const GlobalFixture&) = delete;

    CreateSimulator* simulator;
};

BOOST_GLOBAL_FIXTURE(GlobalFixture);

