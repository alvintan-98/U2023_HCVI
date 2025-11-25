#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE DatalogTest

#include "Simulator.h"
#include <boost/test/unit_test.hpp>
#include <boost/filesystem.hpp>
#include <boost/filesystem/path.hpp>
#include <iostream>
#include <boost/algorithm/string/predicate.hpp>
#include <set>
#include <fstream>

BOOST_AUTO_TEST_SUITE(fileTest)

namespace fs = boost::filesystem;
namespace bfs = boost::filesystem;


const std::string releaseName = getenv("TARGET_NAME")?:"";
const std::string customerDir = getenv("CUSTOMER_DIR")?:"";
const std::vector<std::string> simTypes = {"DMDx"};
const fs::path testDir = fs::read_symlink("/proc/self/exe").parent_path();


void runTpraTest()
{
        std::cout << "Run program" << std::endl;
        std::cout << "Check file names" << std::endl;
        std::cout << "Done" << std::endl;
}

BOOST_AUTO_TEST_CASE(Test)
{
    Simulator simulator(releaseName, simTypes[0]+"_sim");
    BOOST_CHECK(simulator.start());
    std::cout << "Build and Load program" << std::endl;
    BOOST_CHECK(simulator.load((testDir / "TestCase_Program" / "Program" / "Demo_wt_map.una").string()));

    //Check to make sure the error log is empty
    BOOST_CHECK(simulator.CheckError());

    std::cout << "Run program" << std::endl;
    simulator.cexCmd("start");
    BOOST_CHECK(simulator.logCheck("10","txt", true));
    BOOST_CHECK(simulator.logCheck("10","std", true));
    simulator.cexCmd("set_end_of_wafer");
    BOOST_CHECK(simulator.logClear("10","txt", false));
    BOOST_CHECK(simulator.logClear("10","std", false));

    simulator.cexCmd("start");
    BOOST_CHECK(simulator.logCheck("11","txt", true));
    BOOST_CHECK(simulator.logCheck("11","std", true));
    simulator.cexCmd("start");
    BOOST_CHECK(simulator.logCheck("11","txt", true));
    BOOST_CHECK(simulator.logCheck("11","std", true));
    simulator.cexCmd("set_end_of_wafer");
    BOOST_CHECK(simulator.logClear("11","txt", false));
    BOOST_CHECK(simulator.logClear("11","std", false));

    simulator.cexCmd("start");
    BOOST_CHECK(simulator.logCheck("12","txt", true));
    BOOST_CHECK(simulator.logCheck("12","std", true));
    simulator.cexCmd("set_end_of_wafer");

    BOOST_CHECK(simulator.logClear("12","txt", false));
    BOOST_CHECK(simulator.logClear("12","std", false));

    simulator.cexCmd("start");
    BOOST_CHECK(simulator.logCheck("WaferStart","txt", true));
    BOOST_CHECK(simulator.logCheck("WaferStart","std", true));
    simulator.cexCmd("set_end_of_wafer");
    BOOST_CHECK(simulator.logClear("WaferStart","txt", false));
    BOOST_CHECK(simulator.logClear("WaferStart","std", false));

    simulator.cexCmd("set_lot_info WaferID 10");
    simulator.cexCmd("start");
    BOOST_CHECK(simulator.logCheck("10","txt", true));
    BOOST_CHECK(simulator.logCheck("10","std", true));
    simulator.cexCmd("set_end_of_wafer");
    BOOST_CHECK(simulator.logClear("10","txt", false));
    BOOST_CHECK(simulator.logClear("10","std", false));
    simulator.cexCmd("start");
    BOOST_CHECK(simulator.logCheck("11","txt", true));
    BOOST_CHECK(simulator.logCheck("11","std", true));
    simulator.cexCmd("start");
    BOOST_CHECK(simulator.logCheck("11","txt", true));
    BOOST_CHECK(simulator.logCheck("11","std", true));
    simulator.cexCmd("set_end_of_wafer");
    BOOST_CHECK(simulator.logClear("11","txt", false));
    BOOST_CHECK(simulator.logClear("11","std", false));


    simulator.cexCmd("set_expr TestProgData.WaferId '10'");
    simulator.cexCmd("start");
    BOOST_CHECK(simulator.logCheck("10","txt", true));
    BOOST_CHECK(simulator.logCheck("10","std", true));
    simulator.cexCmd("set_end_of_wafer");
    BOOST_CHECK(simulator.logClear("10","txt", false));
    BOOST_CHECK(simulator.logClear("10","std", false));

    simulator.cexCmd("set_expr TestProgData.WaferId ''");
    simulator.cexCmd("set_expr TestProgData.NextWaferId ''");
    simulator.cexCmd("set_end_of_wafer");
    simulator.cexCmd("set_start_of_wafer");
}

BOOST_AUTO_TEST_SUITE_END()
