#include <boost/test/unit_test.hpp>
#include "Fixtures.h"
#include <iostream>
#include "tpra/tpra.h"
#include "tpra/TpraDetails.h"

using namespace std;

extern void beforeLoadTest();
extern void startToolTest();
extern void loadProgramTest(const std::string& programPath, const std::string& tpraFile);
extern void programControlTest();
extern void testheadConnectionTest();
extern void programExecuteTest();
extern void unloadProgramTest();
extern void programOpvarTest();
extern void programSitesTest();
extern void programExpressionTest();
extern void programFailCountTest();
extern void programFlowPolicyTest();
extern void programGetSetTest();
extern void programBinTest();
extern void lotInfoTest();
extern void waferMethodsTest();
extern void testIdTest();
extern void samplingTest();
extern void miscTest();
extern void InternalSessionHistoryTest();
extern void ProgramControlDatalogTest();
extern void ProgramControlGemTest();
extern void ProgramControlFaprocTest();
extern void ProgramControlProfilerTest();
extern void ProgramControlRobotInterfaceTest();
extern void ProgramControlStreamsTest();
extern void saveTest();

vector<string> parseCSV(const string& csvString)
{
    vector<string> rval;
    stringstream s_stream(csvString); //create string stream from the string
    while (s_stream.good())
    {
        string token;
        getline(s_stream, token, ','); //get first string delimited by comma
        rval.push_back(token);
    }
    return rval;
}

std::map<std::string, std::string> releaseToProgramPath = {
    {"current", "/vobs/ltx_ui/evxa/unit_test/test_program/current/TrivialTest.una"},
    {"U4", "/vobs/ltx_ui/evxa/unit_test/test_program/U4.4.5/TrivialTest.una"},
    {"U1709", "/vobs/ltx_ui/evxa/unit_test/test_program/U1709/TrivialTest.una"},
    {"U1909", "/vobs/ltx_ui/evxa/unit_test/test_program/U1909/TrivialTest.una"}};

BOOST_FIXTURE_TEST_SUITE(LibEvxaTest, StartUnisonFixture)

BOOST_AUTO_TEST_CASE(LibEvxaTestA)
{
    std::string releaseListString = unitTestReleaseList.empty() ? "current,U1909,U1709,U4" : unitTestReleaseList;
    std::vector<std::string> releaseList = parseCSV(releaseListString);
    for (auto release : releaseList)
    {
        std::string programPath = releaseToProgramPath[release];
        if (!programPath.empty())
        {
            StartUnisonFixture::unitTestProgramPath = programPath;

            UTL::TPRA::TpraDetails details(programPath);
            if (details.Valid())
            {
                StartUnisonFixture::setUnitTestReleaseName(details.GetVersion());
                StartUnisonFixture::setUnitTestBuildNumber(details.GetBuildNumber());
            }
            else
            {
                StartUnisonFixture::setUnitTestReleaseName(StartUnisonFixture::currentReleaseName);
                StartUnisonFixture::setUnitTestBuildNumber(StartUnisonFixture::currentBuildNumber);
            }
            // Update release type based on release name and build number
            StartUnisonFixture::getVersionString();
            cout << "\n----------------------------------------------------------------------------------------------" << endl
                 << "Running unit test against: " << StartUnisonFixture::unitTestReleaseName << "@" << StartUnisonFixture::unitTestBuildNumber << endl;
            beforeLoadTest();
            loadProgramTest(programPath, "");
            testheadConnectionTest();
            programBinTest();
            programControlTest();
            programOpvarTest();
            programSitesTest();
            programExpressionTest();
            programFailCountTest();
            programFlowPolicyTest();
            programGetSetTest();
            lotInfoTest();
            testIdTest();
            samplingTest();
            programExecuteTest();
            ProgramControlDatalogTest();
            ProgramControlGemTest();
            ProgramControlFaprocTest();
            ProgramControlProfilerTest();
            ProgramControlRobotInterfaceTest();
            ProgramControlStreamsTest();
            miscTest();
            InternalSessionHistoryTest();
            // Make sure waferMethodsTest happens after the DatalogTest
            waferMethodsTest();

            saveTest();

            startToolTest();

            // to disable utlrt crash message from the rf driver during unloading
            streamsClient->deleteStreams(cxnPtr.get(), STDOUT);
            unloadProgramTest();
        }
    }
}

BOOST_AUTO_TEST_SUITE_END()
