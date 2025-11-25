#include <boost/test/unit_test.hpp>
#include <boost/filesystem.hpp>
#include "uxi/UxiManager.h"
#include "StateCallback.h"
#include "Fixtures.h"
#include <iostream>
#include <string>

using namespace std;
using namespace LTXC;
namespace bfs = boost::filesystem;


// StateCallback APIs to be tested

class StateCallbackFixture : public StartUnisonFixture
{
public:
    StateCallbackFixture()
        : StartUnisonFixture()
        , stateCallback(shared_ptr<StateCallback>(new StateCallback()))
    {
        manager().setStateCallback(stateCallback);
    }

    ~StateCallbackFixture()
    {
    }
    shared_ptr<StateCallback> stateCallback;
};

BOOST_FIXTURE_TEST_SUITE(StateCallbackTest, StateCallbackFixture)

BOOST_AUTO_TEST_CASE(Test1)
{
    while (!manager().testerSession().IsReady())
        usleep(100000);

    auto statePublisher = manager().statePublisher();
    stateCallback->clear();

    // load program
    std::string programPath = "SimpleTest.una";
    stateCallback->clear(LTXC::Uxi::StateNotification::ProgramLoadContinuing);
    loadProgram(programPath);

    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramLoading);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramLoading));

    string programLoadMessage = stateCallback->getLastMessage(LTXC::Uxi::StateNotification::ProgramLoading);
    auto found = (/*programLoadMessage.find("Loading Test Program...") != string::npos &&*/ programLoadMessage.find("SimpleTest.una") != string::npos);
    BOOST_CHECK(found);

    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramLoadContinuing);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramLoadContinuing));
    // BOOST_TEST(stateCallback->getFirstMessage(LTXC::Uxi::StateNotification::ProgramLoadContinuing) == "10; errorTool start up");

    // stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramLoadProgress);
    // BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramLoadProgress));
    // test job loading history during loading
    auto jobLoadingHistory = statePublisher.GetJobLoadingHistory();

    // There's no way to know how far along the program load is, so we can't
    // verify the exact values here.
    BOOST_TEST(jobLoadingHistory.message != "");
    // BOOST_TEST(jobLoadingHistory.progress != 0);
    // BOOST_TEST(jobLoadingHistory.progressMessage != "");
    BOOST_TEST(jobLoadingHistory.timestamp.seconds != 0);
    BOOST_TEST(jobLoadingHistory.timestamp.nanoseconds != 0);

    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramLoaded);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramLoaded));
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::ProgramLoaded) == "SimpleTestProg");
    // Program has finished saving, so we can check the last message of
    // ProgramLoadContinuing as well.
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::ProgramLoadContinuing) == "100; OnLoadFlow begin execution");

    jobLoadingHistory = statePublisher.GetJobLoadingHistory();
    // jobLoadingHistory should be reset now that the load is complete.
    BOOST_TEST(jobLoadingHistory.message == "");
    BOOST_TEST(jobLoadingHistory.progress == 0);
    BOOST_TEST(jobLoadingHistory.progressMessage == "");
    BOOST_TEST(jobLoadingHistory.timestamp.seconds == 0);
    BOOST_TEST(jobLoadingHistory.timestamp.nanoseconds == 0);

    std::string expectedMessage
        = std::string("Sites = {\n")
        + "    [0] = 0\n"
        + "    [1] = 1\n"
        + "    [2] = 1\n"
        + "    [3] = 1\n"
        + "    [4] = 1\n"
        + "}\n"
        + "Module = -1";
    std::string expectedMessageUxi2Evxa
        = std::string("Sites = {\n")
        + "    [0] = 0\n"
        + "    [1] = 1\n"
        + "    [2] = 1\n"
        + "    [3] = 1\n"
        + "    [4] = 1\n"
        + "}\n"
        + "Module = 0";
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::LoadedSitesChanged));
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::LoadedSitesChanged) == (isUxiNative() ? expectedMessage : expectedMessageUxi2Evxa));
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramReady);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramReady));

    bool done = false;
    while (!done)
    {
        if (!manager().programServerUp())
            usleep(100000);
        else
            done = true;
    }
    if (!done)
        throw std::runtime_error("timed out waiting for program load to start");

    // set selected sites
    expectedMessage
        = std::string("Sites = {\n")
        + "    [0] = 0\n"
        + "    [1] = 1\n"
        + "    [2] = 0\n"
        + "    [3] = 0\n"
        + "    [4] = 0\n"
        + "}\n"
        + "Module = -1";

    manager().programSession().SetSelectedSites({true, true});
    stateCallback->waitFor(LTXC::Uxi::StateNotification::SelectedSitesChanged);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::SelectedSitesChanged));
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::SelectedSitesChanged) == expectedMessage);

    // save program using a unique .una name
    string uniqueUnaName = "saved-" + bfs::unique_path().native() + ".una";
    stateCallback->clear(LTXC::Uxi::StateNotification::ProgramSaveContinuing);
    manager().programSession().Save(uniqueUnaName, true);

    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramSaving);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramSaving));

    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramSaveContinuing);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramSaveContinuing));
    BOOST_TEST(stateCallback->getFirstMessage(LTXC::Uxi::StateNotification::ProgramSaveContinuing).find("Saving") != string::npos);

    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramSaved);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramSaved));
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::ProgramSaved) == (uniqueUnaName + " -justSave"));
    unlink(uniqueUnaName.c_str()); // Clean up after ourselves

    // datalog failed override filter changed
    stateCallback->clear(LTXC::Uxi::StateNotification::DatalogFilterChanged);
    manager().datalogManager().SetDatalogFilter(Uxi::DatalogFilter::On);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::DatalogFilterChanged);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::DatalogFilterChanged)); 
    if (isUxiNative())
        BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::DatalogFilterChanged) == "On");
    else
        BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::DatalogFilterChanged) == "Clear");

    manager().programSession().SetOverride(Uxi::DatalogFilter::On);

    stateCallback->waitFor(LTXC::Uxi::StateNotification::DatalogFailOverrideFilterChanged);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::DatalogFailOverrideFilterChanged));

    // lot information
    manager().production().SetLotInformation(Uxi::LotInfoType::Operator, "operator");
    stateCallback->waitFor(LTXC::Uxi::StateNotification::OperatorChanged);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::OperatorChanged));
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::OperatorChanged) == "operator");

    manager().production().SetLotInformation(Uxi::LotInfoType::LotId, "statecallback_id");
    stateCallback->waitFor(LTXC::Uxi::StateNotification::LotIdChanged);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::LotIdChanged));
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::LotIdChanged) == "statecallback_id");

    manager().production().SetLotInformation(Uxi::LotInfoType::SublotId, "statecallback_sublot_id");
    stateCallback->waitFor(LTXC::Uxi::StateNotification::SublotIdChanged);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::SublotIdChanged));
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::SublotIdChanged) == "statecallback_sublot_id");

    // start program
    manager().programSession().Start();

    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramStarting);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramStarting));
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::ProgramStarting) == "Program Start of Test");

    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramRunning);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramRunning));
    stateCallback->waitFor(LTXC::Uxi::StateNotification::DatalogFileOpened);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::DatalogFileOpened));

    expectedMessage
        = std::string("results = {\n")
        + "    [0] = {site = 0, serial = 0, softBin = 0, hardBin = 0, pass = fail}\n"
        + "    [1] = {site = 1, serial = 1, softBin = 1, hardBin = 1, pass = pass}\n"
        + "}";
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramRunDone);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramRunDone));
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::ProgramRunDone) == expectedMessage);

// reset
// TODO: Disabling this test. Reset is a dangerous operation, especially in
// older Unison releases and it makes this test unstable
#if 0
    manager().programSession().Reset();
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramResetDone);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramResetDone));
#endif

    // summary
    manager().production().EnableSummary(Uxi::SummaryType::UpdateFinal, true);
    manager().production().OutputFinalSummary(false);

    stateCallback->waitFor(LTXC::Uxi::StateNotification::SummaryCompleted);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::SummaryCompleted));
    stateCallback->waitFor(LTXC::Uxi::StateNotification::DatalogFileClosed);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::DatalogFileClosed));
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::DatalogFileClosed).find(StateCallbackFixture::unitTestTesterName) != std::string::npos);

    // wafer
    manager().production().StartOfWafer("wafer_id");
    stateCallback->waitFor(LTXC::Uxi::StateNotification::WaferStart);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::WaferStart));
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::WaferStart) == "WaferId = wafer_id");

    manager().production().EndOfWafer(false);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::WaferEnd);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::WaferEnd));
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::WaferEnd) == "WaferId = wafer_id");

    // SendTesterState API
    manager().statePublisher().SendTesterStateChanged(LTXC::Uxi::TesterState::Paused);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::TesterStateChanged);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::TesterStateChanged));
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::TesterStateChanged) == "testerState = Paused");
    usleep(100000); // this test is intermittent without this delay
    stateCallback->clear(LTXC::Uxi::StateNotification::TesterStateChanged);
    manager().statePublisher().SendTesterStateChanged(LTXC::Uxi::TesterState::Resumed);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::TesterStateChanged);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::TesterStateChanged));
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::TesterStateChanged) == "testerState = Resumed");

    // unload
    manager().programSession().Unload();
    
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramUnloading);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramUnloading));

    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramUnloaded);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramUnloaded));
}

BOOST_AUTO_TEST_SUITE_END()
