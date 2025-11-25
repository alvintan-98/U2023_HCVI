#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE ExprProcTypeTest

#include "uxi/UxiManager.h"
#include <boost/test/unit_test.hpp>
#include <filesystem>
#include <fstream>
#include <string>
#include <valgrind/valgrind.h>

BOOST_AUTO_TEST_SUITE(exprProcTypeTest)

namespace fs = std::filesystem;
std::string simulatorDir(getenv("LOG_DEST") ?: "");

const std::string releaseName = getenv("TARGET_NAME")?:"";
const fs::path testDir = fs::read_symlink("/proc/self/exe").parent_path();
bool runningOnValgrind() 
{ 
    return (RUNNING_ON_VALGRIND || getenv("DO_VALGRIND"));
}
int loadTimeout = (runningOnValgrind()) ? 1200 : 120;



BOOST_AUTO_TEST_CASE(Test)
{
    LTXC::Uxi::UxiManager manager("");
    std::string simulatorPath = manager.workstationHost().MakeUnitTestSimulator("./unison_config", simulatorDir, "", "-k");
    manager.setTesterName(simulatorPath);
    manager.testerHost().LoadProgram(releaseName, (testDir / "test_program" / "testprogram.una").string(), "", true, "-nfaproc", "-nodisplay -noGUI", "", true, loadTimeout);

    std::string filename = "test_program/output.txt";
    fs::remove(filename);

    manager.programSession().EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceUseStoredStates, true); // enable stored state
    std::cout << "Run program" << std::endl;
    manager.programSession().Start(); // inducefail is FALSE
    while (manager.programSession().IsRunning())
        usleep(100000);
    manager.programSession().SetExpression("inducefail", "TRUE");
    manager.programSession().Start(); // inducefail is TRUE
    while (manager.programSession().IsRunning())
        usleep(100000);

    // check the output from the test execution
    std::string expected = "onstart\n"
                           "Vih : 1.00003, 1.00003\n"
                           "Vih : 1.00003, 1.00003\n"
                           "VM  : 0V, 0V\n"
                           "onstart\n"
                           "Vih : 1.99998, 1.00003\n"
                           "Vih : 1.99998, 1.00003\n"
                           "VM  : 0V, 0V\n";

    std::ifstream file(filename);
    BOOST_CHECK(file.good());

    std::stringstream buf;
    buf << file.rdbuf();
    BOOST_CHECK_EQUAL(expected, buf.str());

    // shut down tester
    manager.testerHost().Kill("");
}

BOOST_AUTO_TEST_SUITE_END()
