#include <boost/test/unit_test.hpp>
#include <iostream>
#include "cosmlib/file/FileUtil.h"
#include "include/evxio.hxx"   // DFLT_DV_STRM_LIST
#include "include/evxio_sts.h" // EVXIO_STS_CLIENT_EXIST
#include "Fixtures.h"

using namespace std;
using namespace LTXC;

void testheadConnectionTest()
{
    auto cxnPtr = StartUnisonFixture::cxnPtr.get();
    BOOST_TEST(cxnPtr->getTesterRevision() == StartUnisonFixture::unitTestReleaseName);
    BOOST_TEST(cxnPtr->getTesterBuildNumber() == StartUnisonFixture::unitTestBuildNumber);
    BOOST_TEST(cxnPtr->getName() == StartUnisonFixture::unitTestTesterName);
    BOOST_TEST(cxnPtr->getHead() == 1);
    BOOST_TEST(cxnPtr->getDigitalHdwBaseline() == 0);

    BOOST_TEST(cxnPtr->getTcType() == "SunTC");
    ostringstream strm;
    strm << "Tester:      " << StartUnisonFixture::unitTestTesterName << ": Head 1\n"
         << "  Power:     Yes\n"
         << "  OS:        Yes\n"
         << "  Running:   No\n"
         << "  Debugging: No\n"
         << "  Locked:    No\n";
    BOOST_TEST(cxnPtr->getTcStatus() == strm.str());

    TC_STATUS* status = cxnPtr->getTcStatusStruct();
    BOOST_TEST(status->power == 1);
    BOOST_TEST(status->os == 1);
    BOOST_TEST(status->running == 0);
    BOOST_TEST(status->debugging == 0);
    BOOST_TEST(status->locked == 0);
    BOOST_TEST(status->enable_timeouts == 0);
    BOOST_TEST(status->tc_timeout == 0);
    BOOST_TEST(status->dbus_timeout == 0);

    if (StartUnisonFixture::isCurrentRelease())
        BOOST_TEST(cxnPtr->getNicLtxhome() == Cosmos::FileUtil::getReleaseArchPath(StartUnisonFixture::unitTestReleaseName, StartUnisonFixture::unitTestBuildNumber));
    BOOST_TEST(cxnPtr->getTesterHostid() == gethostid());

    const char* setprog = "some/anyname.una";
    BOOST_TEST(cxnPtr->setProgramPath(setprog) == EVXA::OK);
    BOOST_TEST(cxnPtr->getProgramPath() == setprog);

    BOOST_TEST(cxnPtr->setOperationMode(EVX_PRODUCTION_MODE) == EVXA::OK);
    BOOST_TEST(cxnPtr->setOperationMode(EVX_ENGINEERING_MODE) == EVXA::OK);


    // Default Dataviewer is now added by IOStreamManagerImpl in utlmon for UXI-native in U2023
    int numDataviewerClients = (!StartUnisonFixture::isU1909ContainerRelease() ? 1 : 0);
    int numClients = (!StartUnisonFixture::isU1909ContainerRelease() ? 2 : 1);
    BOOST_TEST(cxnPtr->getNumDataviewerClients() == numDataviewerClients);
    BOOST_TEST(cxnPtr->getNumClients() == numClients);

    // BasicEvxioStreamClient
    char        clientName[MAX_CLIENT_NAME + 1];
    EV_IO_TYPE  ioType;
    EV_IO_FLUSH flushType;
    EVXA_ULONG  streamList;
    BOOST_TEST(cxnPtr->getClient(numDataviewerClients, clientName, &ioType, &flushType, &streamList) == EVXA::OK);
    auto streamsClient = StartUnisonFixture::streamsClient.get();
    BOOST_TEST(clientName == streamsClient->getClientName());
    BOOST_TEST(streamList == streamsClient->getStreams(cxnPtr)); // DFLT_PENDANT_STRM_LIST
    streamsClient->addStreams(cxnPtr, STDOUT | DLUSER0);

    char*      name = (char*)"DataViewer1";
    EV_IO_TYPE type = EV_IO_TYPE_DATAVIEWER;
    cxnPtr->clearStatus();
    BOOST_TEST(cxnPtr->addClient(name, type) == EVXA::OK);
    ++numDataviewerClients;
    BOOST_TEST(cxnPtr->getNumDataviewerClients() == numDataviewerClients);
    BOOST_TEST(cxnPtr->getNumClients() == numClients + 1);
    BOOST_TEST(cxnPtr->checkForClient(name, type) == EVXIO_STS_CLIENT_EXIST);
    BOOST_TEST(cxnPtr->getClient(numClients, clientName, &ioType, &flushType, &streamList) == EVXA::OK);
    BOOST_TEST(string(clientName) == name);
    BOOST_TEST(ioType == type);
    BOOST_TEST(flushType == 0);
    BOOST_TEST((streamList & DFLT_DV_STRM_LIST) == DFLT_DV_STRM_LIST);

    cxnPtr->clearStatus();
    streamsClient->clear();
    BOOST_TEST(cxnPtr->writeln(STDOUT | DLUSER0, "Test writeln\n") == EVXA::OK);
    BOOST_TEST(streamsClient->waitFor("STDOUT"));
    BOOST_TEST(streamsClient->waitFor("EV_UDlog"));
    BOOST_TEST(streamsClient->getLastMessage() == "Test writeln ");
    BOOST_TEST(streamsClient->getLog() == "[STDOUT 0] Test writeln \n[EV_UDlog 0] Test writeln \n");

    cxnPtr->clearStatus();
    BOOST_TEST(cxnPtr->writestr(STDOUT, "Test writestr\n") == EVXA::OK);
    BOOST_TEST(streamsClient->waitFor("writestr"));
    BOOST_TEST(streamsClient->getLastMessage() == "Test writestr ");

    strm.str("");                                            // clear
    strm << "[" << getDSP_MSGDeviceName(DEV_STDIN) << " 1]"; // [STD/OCSIN 1]
    string expected = strm.str();

    streamsClient->deleteStreams(cxnPtr, DLUSER0);
    streamsClient->clear();
    char reply[10];
    cxnPtr->clearStatus();
    BOOST_TEST(cxnPtr->readln("Test readln:", 10, reply) == EVXA::OK);
    BOOST_TEST(streamsClient->waitFor(expected.c_str()));
    BOOST_TEST(reply == "1");

    cxnPtr->clearStatus();
    BOOST_TEST(cxnPtr->deleteStreams(name, type, streamList) == EVXA::OK); // delete all streams
    BOOST_TEST(cxnPtr->getStreams(name, type) == 0);
    EVXA_ULONG streams = STDOUT | STDERR;
    cxnPtr->clearStatus();
    BOOST_TEST(cxnPtr->setStreams(name, type, streams) == EVXA::OK);
    BOOST_TEST(cxnPtr->getStreams(name, type) == streams);
    cxnPtr->clearStatus();
    BOOST_TEST(cxnPtr->addStreams(name, type, BOOTUP_MSG) == EVXA::OK);
    BOOST_TEST(cxnPtr->getStreams(name, type) == streams | BOOTUP_MSG);

    cxnPtr->clearStatus();
    BOOST_TEST(cxnPtr->getStreamLock(name, type) == false);
    BOOST_TEST(cxnPtr->setStreamLock(name, type, true) == EVXA::OK);
    BOOST_TEST(cxnPtr->getStreamLock(name, type) == true);

    BOOST_TEST(cxnPtr->getClientPid(name, type) == 0);
    if (StartUnisonFixture::isU4Release())
    {
        BOOST_TEST(cxnPtr->getStatusBuffer() == "TestheadConnection::getClientPid is not supported in this version of Unison.");
        BOOST_TEST(cxnPtr->getStatus() == EVXA::NOT_EXIST);
        BOOST_TEST(cxnPtr->clearStatus() == EVXA::OK);
    }

    cxnPtr->clearStatus();
    BOOST_TEST(cxnPtr->deleteClient(name, type) == EVXA::OK);
    --numDataviewerClients;
    BOOST_TEST(cxnPtr->getNumDataviewerClients() == numDataviewerClients);
    BOOST_TEST(cxnPtr->getNumClients() == numClients);
}