#include <boost/test/unit_test.hpp>
#include "ascii_io/AsciiIO.h"
#include "ascii_io/AsciiMetaData.h"
#include "AsciiIOUnitTestUtils.h"
#include <set>

using namespace std;
using namespace stgcore;

void LoadProgram(const std::string& program)
{
    // Read the input file and parse it for UNA errors
    cout << program << endl;
    AsciiIO::UnisonProgramData programData = AsciiIO::ParseUnisonSyntax(program);
    BOOST_TEST(programData.successful);
    BOOST_TEST(programData.errors.empty());
    if (!programData.errors.empty())
        for (auto && error : programData.errors)
            cerr << "Error: " << error.location << "- " << error.message << endl;
}

BOOST_AUTO_TEST_SUITE(DiagBridgeTestSuite)


BOOST_AUTO_TEST_CASE(DiagBridgeTest)
{
    LoadProgram("../../reddragon_cal.una");
    LoadProgram("../../reddragon_ck.una");
    LoadProgram("../../reddragon_vrf.una");
}
BOOST_AUTO_TEST_SUITE_END()
