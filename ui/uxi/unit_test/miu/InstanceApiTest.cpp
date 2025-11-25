#define BOOST_TEST_MODULE MiuInstanceApiUT
#include <boost/test/unit_test.hpp>
#include "idl/UxiDefs.h"
#include "uxi/UxiManager.h"
#include "uipc/UipcException.h"
#include "StateCallback.h"
#include "GlobalFixture.h"
#include <memory>
#include <stdexcept>
#include <sys/socket.h>
#include <unistd.h>
#include <sstream>
#include <iostream>
#include <boost/filesystem.hpp>
#include <climits>
#include <set>
#include "MiuUtTools.h"
#include <string>
#include <fstream>
#include <iterator>
#include <filesystem>

using namespace std;
using namespace LTXC;

namespace
{
    // UT var has to be setup before starting miuserver, so we can't wait
    // for the fixture to set up all the sim stuff without a lot of rewrites.
    // Just stick the file in /tmp and clean up later. (Small file anyway)
    string utLog = "/tmp/subsync_ut.log";
    auto blah = setenv("LTXC_SUBSYNC_UT_LOG", utLog.c_str(), 1);
    // auto blah2 = setenv ("LTXC_SUBSYNC_INDEPTH_TRACE", "true", 1);
    inline string getCoutFilePath(unsigned modNum)
    {
        return (GlobalFixture::getSimulatorPath() + "/instances/" + GlobalFixture::getSimulatorName()
                + "." + to_string(modNum) + "/dlog/syncTestCout.txt");
    }

    bool diffFiles (const string& f1, const string& f2)
    {
        vector<string> f1Data;
        vector<string> f2Data;
        ifstream f1Stream(f1);
        ifstream f2Stream(f2);
        string temp;
        while (getline(f1Stream, temp))
            f1Data.push_back(temp);
        while (getline(f2Stream, temp))
            f2Data.push_back(temp);
        cout << "Checking " << f1 << " against " << f2 << endl;
        if (f1Data.size() != f2Data.size())
            return false;
        for (unsigned i = 0; i < f1Data.size(); ++i)
            if (f1Data[i] != f2Data[i])
                return false;
        return true;
    }

    //void coutFile (const string& f1)
    //{
    //    cout << "\n\nContents of " << f1 << ":" << endl;
    //    ifstream fStream(f1);
    //    string temp;
    //    while (getline(fStream, temp))
    //        cout << temp << endl;
    //}
}

class InstanceAPIUTSession : public MiuUTSession
{
public:
    InstanceAPIUTSession() : MiuUTSession("SyncProgram/MiuProgram.una", "", true) { // we are going to rely on the default adapterboard: InstancedAdapterBoardByEight
        GlobalFixture::setNumModules(8);
    }
    ~InstanceAPIUTSession() {}
};

BOOST_GLOBAL_FIXTURE(InstanceAPIUTSession);

BOOST_AUTO_TEST_SUITE(MiuInstanceApiUT)

// This test case isn't entirely stand-alone and requires that the StatePublisher implementation work.
// The StatePublisher UT is a little more standalone but still requires SOME ProgramSession MIU code (mainly prog load) to 
// work, but less than this test case relies on MIU-StatePublisher.
BOOST_AUTO_TEST_CASE(InstanceApi)
{
    BOOST_REQUIRE(MiuUTSession::manager != nullptr);
    int instanceCount = MiuUTSession::manager->miu().getInstanceCount();
    BOOST_REQUIRE(instanceCount > 1);

    shared_ptr<ErrorCallbackSkipAdv> errorCallback = make_shared<ErrorCallbackSkipAdv>(*MiuUTSession::manager);
    MiuUTSession::manager->setErrorCallback(errorCallback);

    auto statePublisher = MiuUTSession::manager->statePublisher();
    auto stateCallback = MiuUTSession::stateCallback;
    stateCallback->clear();

    // make sure no stale utLog
    error_code ec;
    filesystem::remove(utLog, ec);
    BOOST_REQUIRE(!filesystem::exists(utLog));

    auto loadedSites = MiuUTSession::manager->programSession().GetLoadedSites();
    std::vector<bool> expLoadedSites = {false, // s0
                                        true, true, true, true, true, true, true, true, // m0 (s1-8)
                                        true, true, true, true, true, true, true, true};// m1 (s9-16)
    BOOST_CHECK_EQUAL(expLoadedSites, loadedSites);
    BOOST_CHECK_EQUAL(expLoadedSites, MiuUTSession::manager->programSession().GetSelectedSites());

    std::vector<LTXC::Uxi::StreamType> coStreams = {LTXC::Uxi::StreamType::Stdout};
    // setup a datalog file to check the execution paths followed by the program as it prints 
    // out what it's doing
    // customers should be using normal datalog API/interfaces that will expand $TESTER and not AddClient 
    // directly so shouldn't have to deal with manual module file path manipulation (right?)
    for (int i = 0; i < instanceCount; ++i)
    {
        auto coutFile = getCoutFilePath(i);
        getInstanceManager(MiuUTSession::manager, i)->iostreamManager().AddClient(coutFile, LTXC::Uxi::IOType::File, "/ignored");
        getInstanceManager(MiuUTSession::manager, i)->iostreamManager().SetStreams(coutFile, LTXC::Uxi::IOType::File, coStreams);
    }
    // start program
    int i = 0;
    std::cout << "Run " << ++i << " starting..." << std::endl;
    MiuUTSession::manager->programSession().Start();
    // make sure it didn't hang at syncpoints across modules
    bool hung = false;
    hung |= !stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramReady, 300); // Give it up to 5min, but it shouldn't take anywhere NEAR that long
    stateCallback->clear(LTXC::Uxi::StateNotification::ProgramReady);
    BOOST_TEST(!hung);

    if (!hung)
    {
        std::cout << "Run " << ++i << " starting..." << std::endl;
        MiuUTSession::manager->programSession().Start();
        hung |= !stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramReady, 300);
        stateCallback->clear(LTXC::Uxi::StateNotification::ProgramReady);
        BOOST_TEST(!hung);
    }


    stateCallback->clear(LTXC::Uxi::StateNotification::ProgramReady);
    if (!hung)
    {
        std::cout << "Run " << ++i << " starting..." << std::endl;
        MiuUTSession::manager->programSession().Start();
        hung |= !stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramReady, 300);
        stateCallback->clear(LTXC::Uxi::StateNotification::ProgramReady);
        BOOST_TEST(!hung);
    }
    BOOST_CHECK_MESSAGE(i==3, "Did not complete all program runs");

    if (!hung)
    {
        stateCallback->clear(LTXC::Uxi::StateNotification::ProgramResetDone);
        stateCallback->clear(LTXC::Uxi::StateNotification::ProgramResetting);
         std::cout << "Executing Align timeout flow" << std::endl;
        MiuUTSession::manager->programSession().ExecuteTestFlow(LTXC::Uxi::FlowEntryPoint::UserDef0, false);
        errorCallback->waitMessage();
        errorCallback->respond();
        errorCallback->readyForNextMessage();
        std::cout << "Waiting for reset" << std::endl;
        for (int i = 0; i < instanceCount; )
        {
            if (!hung)
            {
                hung |= !stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramResetDone, 300); // reset sent per module
                // might get multiple while waiting (while debugging)
                i += (stateCallback->getAndClearMsgs(LTXC::Uxi::StateNotification::ProgramResetDone)).size();
            }
        }
        stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramReady);
        std::cout << "Timeout flow finished" << std::endl;
        stateCallback->clear();
    
        BOOST_CHECK_MESSAGE(!hung, "Timed out waiting for Reset during the Align timeout flow");
    }

    if (!hung)
    {
        stateCallback->clear(LTXC::Uxi::StateNotification::ProgramResetDone);
        stateCallback->clear(LTXC::Uxi::StateNotification::ProgramResetting);
         std::cout << "Executing SerialMap Wrong Board" << std::endl;
        MiuUTSession::manager->programSession().ExecuteTestFlow(LTXC::Uxi::FlowEntryPoint::UserDef1, false);
        for (int i = 0; i < instanceCount; ++i)
        {
            errorCallback->waitMessage();
            errorCallback->respond();
            errorCallback->readyForNextMessage();
        }
        std::cout << "Waiting for reset" << std::endl;
        for (int i = 0; i < instanceCount; )
        {
            if (!hung)
            {
                hung |= !stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramResetDone, 300); // reset sent per module
                // might get multiple while waiting (while debugging)
                i += (stateCallback->getAndClearMsgs(LTXC::Uxi::StateNotification::ProgramResetDone)).size();
            }
        }
        stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramReady);
        std::cout << "SerialMap wrong board finished" << std::endl;
        stateCallback->clear();
    
        BOOST_CHECK_MESSAGE(!hung, "Timed out waiting for Reset during the SerialMap Wrong Board flow");
    }

    if (!hung)
    {
        stateCallback->clear(LTXC::Uxi::StateNotification::ProgramResetDone);
        stateCallback->clear(LTXC::Uxi::StateNotification::ProgramResetting);
        std::cout << "Executing SerialMap double-back" << std::endl;
        MiuUTSession::manager->programSession().ExecuteTestFlow(LTXC::Uxi::FlowEntryPoint::UserDef2, false);
        for (int i = 0; i < instanceCount; ++i)
        {
            errorCallback->waitMessage();
            errorCallback->respond();
            errorCallback->readyForNextMessage();
        }
        std::cout << "Waiting for reset" << std::endl;
        for (int i = 0; i < instanceCount; )
        {
            if (!hung)
            {
                hung |= !stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramResetDone, 300); // reset sent per module
                // might get multiple while waiting (while debugging)
                i += (stateCallback->getAndClearMsgs(LTXC::Uxi::StateNotification::ProgramResetDone)).size();
            }
        }
        stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramReady);
        std::cout << "SerialMap double-back finished" << std::endl;
        stateCallback->clear();
    
        BOOST_CHECK_MESSAGE(!hung, "Timed out waiting for Reset during the SerialMap double-back flow");
    }

    if (!hung)
    {
        stateCallback->clear(LTXC::Uxi::StateNotification::ProgramResetDone);
        stateCallback->clear(LTXC::Uxi::StateNotification::ProgramResetting);
        std::cout << "Executing OwnershipContext timeout" << std::endl;
        MiuUTSession::manager->programSession().ExecuteTestFlow(LTXC::Uxi::FlowEntryPoint::UserDef3, false);

        // n-1 of the instances will time out
        for (int i = 0; i < instanceCount-1; ++i)
        {
            errorCallback->waitMessage();
            errorCallback->respond();
            errorCallback->readyForNextMessage();
        }
        std::cout << "Waiting for reset" << std::endl;

        stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramReady);
        std::cout << "OwnershipContext finished" << std::endl;
        stateCallback->clear();
    
        BOOST_CHECK_MESSAGE(!hung, "Timed out waiting for OwnershipContext flow");
    }


    auto utSyncGold = filesystem::weakly_canonical("SyncProgram/subsync_ut_qa_enabled.log.gold");
    // test contents of log file == gold file



    ifstream goldStream(utSyncGold.string());
    ifstream utStream(utLog);
    std::filesystem::copy_file(utLog, "SyncProgram/subsync_ut_qa_enabled.log.actual", filesystem::copy_options::overwrite_existing, ec);
    std::string line1, line2;
    std::cout << "DIFFING " << utSyncGold << " vs " << utLog << endl;
    int counter = 1;
    while (std::getline(goldStream, line1) && std::getline(utStream, line2)) {
        BOOST_TEST (line1 == line2, counter << ": " << line1 << " != " << line2);
        counter++;
    }
    // make sure no stale utLog for qa run
    filesystem::remove(utLog, ec);
    BOOST_REQUIRE(!filesystem::exists(utLog));

    i = 0;
    // had a bug with QA off on 2-3 run
    if (!hung)
        MiuUTSession::manager->production().SetQAMode(LTXC::Uxi::QAMode::Off);
    else
    {
        BOOST_CHECK_MESSAGE(!hung, "!Hung");
        cout << "HUNG";
    }

    while (!hung && ++i < 4)
    {
        std::cout << "QA Disabled Run " << i << " starting..." << std::endl;
        MiuUTSession::manager->programSession().Start();
        hung |= !stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramReady, 300);
        stateCallback->clear(LTXC::Uxi::StateNotification::ProgramReady);
        BOOST_TEST(!hung);
    }

    if (!hung)
    {
        MiuUTSession::manager->programSession().Unload();

        // may be dangerous check as UTLRT crashes a lot on exit....
        stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramUnloaded);
        BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramUnloaded));
    }

    // filesystem::path savePath("/u/jthacker/miuserver.txt");
    // filesystem::copy_file(GlobalFixture::getSimulatorPath()+"/log/miuserver.txt", savePath, filesystem::copy_options::overwrite_existing);

    for (int i = 0; i < instanceCount; ++i)
    {
        auto coutFile = getCoutFilePath(i);
        auto goldPath = filesystem::weakly_canonical("SyncProgram");
        goldPath /= (string("console_") + to_string(i) + ".txt.gold");
        std::filesystem::copy_file(coutFile, "SyncProgram/" + string("console_") + to_string(i) + ".txt.actual", filesystem::copy_options::overwrite_existing, ec);
        cout << "diffing " << coutFile << " vs " << goldPath << endl;
        int maxAttempt = 2; // disk-writing can take time, especially across nodes
        int attempt = 0;
        bool match = false;
        while (attempt < maxAttempt)
        {
            match = diffFiles(goldPath.string(), coutFile);
            if (match)
                attempt = maxAttempt;
            else
            {
                cout << "     Failed to match. Sleeping 1 seconds for disk writes before trying again." << endl;
                sleep(1);
                ++attempt;
            }
        }
        if (!match)
            BOOST_CHECK_MESSAGE(false==true, coutFile + " != " + goldPath.string());
    }

    auto utSyncGoldDis = filesystem::weakly_canonical("SyncProgram/subsync_ut_qa_disabled.log.gold");
    std::filesystem::copy_file(utLog, "SyncProgram/subsync_ut_qa_disabled.log.actual", filesystem::copy_options::overwrite_existing, ec);
    ifstream goldStreamDis(utSyncGoldDis.string());
    ifstream utStreamDis(utLog);
    std::cout << "DIFFING " << utSyncGoldDis << " vs " << utLog << endl;
    while (std::getline(goldStreamDis, line1) && std::getline(utStreamDis, line2)) {
        BOOST_TEST (line1 == line2);
    }

    unsetenv("LTXC_SUBSYNC_UT_LOG");
    filesystem::remove(utLog, ec);
}

BOOST_AUTO_TEST_SUITE_END()
