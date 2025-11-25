#include <boost/test/unit_test.hpp>
#include "idl/UxiDefs.h"
#include "uxi/UxiManager.h"
#include "StreamCallback.h"
#include "StateCallback.h"
#include "Fixtures.h"

using namespace std;
using namespace LTXC;

class StreamCallbackFixture : public StartUnisonFixture
{
public:
    StreamCallbackFixture()
        : StartUnisonFixture()
        , stateCallback(shared_ptr<StateCallback>(new StateCallback()))
        , streamCallback(shared_ptr<StreamCallback>(new StreamCallback(manager())))

    {
        manager().setStateCallback(stateCallback);
        manager().setStreamCallback(streamCallback);

        while (!manager().testerSession().IsReady())
            usleep(100000);
    }

    shared_ptr<StateCallback>  stateCallback;
    shared_ptr<StreamCallback> streamCallback;
};

BOOST_FIXTURE_TEST_SUITE(StreamCallbackTest, StreamCallbackFixture)

BOOST_AUTO_TEST_CASE(StreamTest)
{
    // test the host server implementation
    streamCallback->clear();
    manager().testerHostStreamPublisher().WriteOutput(std::vector<LTXC::Uxi::StreamType>({LTXC::Uxi::StreamType::Stdout}), "Hello from hostserver");
    streamCallback->waitFor("[stdout 0]");
    std::string log = streamCallback->getLog();
    cout << "testerhost log: " << log << endl;
    BOOST_TEST(log.find("[stdout 0] Hello from hostserver") != log.npos);

    // load test program
    stateCallback->clear();
    loadProgram("SimpleTest.una");

    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramLoaded);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramLoaded));

    // disconnect and reconnect, this is to test that we don't end up subscribed twice
    manager().setTesterName("");
    manager().setTesterName(unitTestTesterName);

    // test Bootup, Stdout, and Stderr type messages are generated during loading
    log = streamCallback->getLog();
    BOOST_TEST(log.find("[bootup 0]") != log.npos);
    BOOST_TEST(log.find("[stdout 0]") != log.npos);
    BOOST_TEST(log.find("[stderr 0]") != log.npos);
    streamCallback->clear();

    auto                          publisher = manager().streamPublisher();
    vector<LTXC::Uxi::StreamType> streams   = {Uxi::StreamType::Stdout};
    //
    // test of the ReadInput API
    std::string response = publisher.ReadInput("gimme input");
    // The stream callback stuffs 1 as the response
    BOOST_TEST(response.find("1") != log.npos);
    streamCallback->waitFor("Response");
    log = streamCallback->getLog();
    // TODO Remove this #ifdef once we get U2023_MIU Rebased and actually Uxi native
    // see the the prompt came in
    if (isUxiNative())
        BOOST_TEST(log.find("[stdin 1] gimme input") != log.npos);
    else
    {
        BOOST_TEST(log.find("[stdout 0] gimme input") != log.npos);
        BOOST_TEST(log.find("[stdin 1]") != log.npos);
    }
    // check that we got the notification of the response
    BOOST_TEST(log.find("[0 -1] Response: 1") != log.npos);

    // test WriteOutput
    streams.clear();
    streams.push_back(Uxi::StreamType::Stdout);
    streams.push_back(Uxi::StreamType::Bootup);
    streams.push_back(Uxi::StreamType::Stderr);
    streams.push_back(Uxi::StreamType::Summary);
    streams.push_back(Uxi::StreamType::Wafermap);
    streams.push_back(Uxi::StreamType::Characterization);
    streams.push_back(Uxi::StreamType::ExtValidation);
    streams.push_back(Uxi::StreamType::HardwareTool);
    streams.push_back(Uxi::StreamType::Default);
    streams.push_back(Uxi::StreamType::Datalog);
    publisher.WriteOutput(streams, "WriteOutput to streams");
    streamCallback->waitFor("[stderr 0]");
    streamCallback->waitFor("[stdout 0]");
    streamCallback->waitFor("[bootup 0]");
    streamCallback->waitFor("[summary 0]");
    streamCallback->waitFor("[wafermap 0]");
    streamCallback->waitFor("[char 0]");
    streamCallback->waitFor("[extvalidation 0]");
    streamCallback->waitFor("[hardwaretool 0]");
    streamCallback->waitFor("[datalog 0]");
    log = streamCallback->getLog();
    BOOST_TEST(log.find("[stderr 0] WriteOutput to streams") != log.npos);

    // user datalog StreamTypes
    for (int idx = (int)Uxi::StreamType::UserDatalog0; idx <= (int)Uxi::StreamType::UserDatalog9; ++idx)
    {
        streamCallback->clear();
        streams.clear();
        streams.push_back((Uxi::StreamType)idx);
        ostringstream strm;
        strm << "WriteOutput to dlog " << idx - (int)Uxi::StreamType::UserDatalog0;
        publisher.WriteOutput(streams, strm.str());
        // uxi2evxa comes through dlog, uxinative through dlog0
        if (isUxiNative())
            streamCallback->waitFor("[dlog0 0]");
        else
            streamCallback->waitFor("[dlog 0]");
        log = streamCallback->getLog();
        BOOST_TEST(log.find(strm.str()) != log.npos);
    }

    // verify history of messages are maintained
    vector<Uxi::ConsoleDetails> consoleMessageHistory = publisher.GetHistory();

    BOOST_TEST(consoleMessageHistory.size() > 0);

    // int inventoryFilesIndex        = -1;
    // int inventoryTestHardwareIndex = -1;
    // int assemblyUIIndex            = -1;
    int unisonRunTimeIndex         = -1;
    int dlogIndex0                 = -1;

    for (int i = 0; i < (int)consoleMessageHistory.size(); ++i)
    {
        Uxi::ConsoleDetails consoleMessage = consoleMessageHistory[i];
        // std::cout << consoleMessage.message << std::endl;

        // check for a few of the messages from unison startup. Note: this is highly susceptible to unison changes

        // if (consoleMessage.message.find("**** Powerup sequence complete ****") != std::string::npos)
        //     inventoryTestHardwareIndex = i;

        // if (consoleMessage.message.find("Assembling IU's from hardware ID data") != std::string::npos)
        //     assemblyUIIndex = i;

        if (consoleMessage.message.find("Unison run-time Executive program") != string::npos)
            unisonRunTimeIndex = i;

        if (consoleMessage.message.compare("WriteOutput to dlog 0") == 0)
            dlogIndex0 = i;

        BOOST_TEST(consoleMessage.timestamp.seconds != 0);
        BOOST_TEST(consoleMessage.timestamp.nanoseconds != 0);
        // module should always be -1
        BOOST_TEST(consoleMessage.module == -1);
    }

    // BOOST_TEST(inventoryFilesIndex != -1);
    // if (inventoryFilesIndex != -1)
    //     BOOST_CHECK(consoleMessageHistory[inventoryFilesIndex].stream == Uxi::StreamType::Bootup);

    // BOOST_TEST(inventoryTestHardwareIndex != -1);
    // if (inventoryTestHardwareIndex != -1)
    //     BOOST_CHECK(consoleMessageHistory[inventoryTestHardwareIndex].stream == Uxi::StreamType::Bootup);

    // BOOST_TEST(assemblyUIIndex != -1);
    // if (assemblyUIIndex != -1)
    //     BOOST_CHECK(consoleMessageHistory[assemblyUIIndex].stream == Uxi::StreamType::Stdout);

    BOOST_TEST(unisonRunTimeIndex != -1);
    if (unisonRunTimeIndex != -1)
        BOOST_CHECK(consoleMessageHistory[unisonRunTimeIndex].stream == Uxi::StreamType::Stderr);

    // Uxi native comes through UserDatalog0, uxi2evxa comes through UserDatalog
    BOOST_TEST(dlogIndex0 != -1);
    if (dlogIndex0 != -1)
        BOOST_CHECK(consoleMessageHistory[dlogIndex0].stream == Uxi::StreamType::UserDatalog0 ||
                    consoleMessageHistory[dlogIndex0].stream == Uxi::StreamType::UserDatalog);

    // unsubscribe and test message is not received
    streamCallback->clear();
    publisher.Unsubscribe(*streamCallback);
    publisher.WriteOutput(streams, "WriteOutput to Stdout again");
    log = streamCallback->getLog();
    BOOST_TEST(log.empty());

    // negative test
    try
    {
        publisher.Unsubscribe(*streamCallback);
    }
    catch (exception& e)
    {
        BOOST_TEST("The subscriber is not found. virtual void StreamPublisherImpl::Unsubscribe(const LTXC::Uxi::StreamCallback&)", e.what());
    }
}

BOOST_AUTO_TEST_SUITE_END()
