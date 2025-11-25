#include "test_framework.h"
#include <iostream>

using namespace std;


TEST(TestheadConnection_checkForClient)
{
  int retVal = testheadConnection->checkForClient((char*)"bogus client", 
                                                  EV_IO_TYPE_DATAVIEWER);
  CHECK(retVal == 0);
}

// EVXAStatus TestheadConnection::clearStatus()
TEST(TestheadConnection_clearStatus)
{
  CHECK(testheadConnection->clearStatus() == EVXA::OK);
}

// int TestheadConnection::dmdIsConnectionProcedureFinished()
TEST(TestheadConnection_dmdIsConnectionProcedureFinished)
{
  CHECK(testheadConnection->dmdIsConnectionProcedureFinished() == EVXA::OK);
}

TEST(TestheadConnection_getClientPid)
{
  // NOT IMPLEMENTED - causes getStatus to return BAD_STATUS and getStatusBuffer to return:
  //  evxio failed getStream: 0x5017 returned a bad status: unknown error: 0x7f300002 (intnl/sts)

  /*long retVal = testheadConnection->getClientPid((char*)"bogus client", 
                                                 EV_IO_TYPE_DATAVIEWER);
  CHECK(retVal == 0);*/
}

// int TestheadConnection::getDigitalHdwBaseline() const
TEST(TestheadConnection_getDigitalHdwBaseline)
{
  CHECK(testheadConnection->getDigitalHdwBaseline() >= 0);
}

// const char * TestheadConnection::getDisplay() const
TEST(TestheadConnection_getDisplay)
{
  //CHECK(isString(testheadConnection->getDisplay()));
  CHECK(testheadConnection->getDisplay());
}

// int TestheadConnection::getHead() const
TEST(TestheadConnection_getHead)
{
  CHECK(testheadConnection->getHead() == 1);
}

// const char * TestheadConnection::getName() const
TEST(TestheadConnection_getName)
{
  //CHECK(isString(testheadConnection->getName()));
  CHECK(testheadConnection->getName());
}

// const char * TestheadConnection::getNicLtxhome() const
TEST(TestheadConnection_getNicLtxhome)
{
  //CHECK(isString(testheadConnection->getNicLtxhome()));
  CHECK(testheadConnection->getNicLtxhome());
}

// int TestheadConnection::getNumClients() const
TEST(TestheadConnection_getNumClients)
{
  // If optool is running, this will be 1, otherwise 0
  CHECK(testheadConnection->getNumClients() >= 0);
}

// int TestheadConnection::getNumDataviewerClients() const
TEST(TestheadConnection_getNumDataviewerClients)
{
  // If optool is running, dataviewer will be open, and this will be 1, otherwise 0
  CHECK(testheadConnection->getNumDataviewerClients() >= 0);
}

// const char * TestheadConnection::getProgramName() const
TEST(TestheadConnection_getProgramName)
{
  //CHECK(strcmp(testheadConnection->getProgramName(), "BinInterfaceTest") == 0);
  CHECK(testheadConnection->getProgramName());
}

// const char * TestheadConnection::getProgramPath() const
TEST(TestheadConnection_getProgramPath)
{
  //CHECK(isString(testheadConnection->getProgramPath()));
  CHECK(testheadConnection->getProgramPath());
}

// int TestheadConnection::getSocketId() const
TEST(TestheadConnection_getSocketId)
{
  CHECK(testheadConnection->getSocketId() >= 0);
}

// const char * TestheadConnection::getStartTime() const
TEST(TestheadConnection_getStartTime)
{
  //CHECK(isString(testheadConnection->getStartTime()));
  CHECK(testheadConnection->getStartTime());
}

// const char * TestheadConnection::getStatusBuffer() const
TEST(TestheadConnection_getStatusBuffer)
{
  // this returns an empty string
  const char* buff = testheadConnection->getStatusBuffer();
  //CHECK(buff != NULL && *buff == '\0');
  CHECK(buff != NULL);
}

// EVXAStatus TestheadConnection::getStatus() const
TEST(TestheadConnection_getStatus)
{
  CHECK_EQUAL(testheadConnection->getStatus(), EVXA::OK);
}

// boolean TestheadConnection::getStreamLock(char*, EV_IO_TYPE) const
TEST(TestheadConnection_getStreamLock)
{
  // NOT IMPLEMENTED - causes getStatus to return BAD_STATUS and getStatusBuffer to return:
  //  evxio failed getStream: 0x5017 returned a bad status: unknown error: 0x7f300002 (intnl/sts)
  /*boolean retVal = testheadConnection->getStreamLock((char*)"bogus client name", 
                                                     EV_IO_TYPE_DATAVIEWER); 
  CHECK(retVal == 0);*/
}

// long unsigned int TestheadConnection::getStreams(char*, EV_IO_TYPE) const
TEST(TestheadConnection_getStreams)
{
  // NOT IMPLEMENTED - causes getStatus to return BAD_STATUS and getStatusBuffer to return:
  //  evxio failed getStream: 0x5017 returned a bad status: unknown error: 0x7f300002 (intnl/sts)
  /*long unsigned int retVal = testheadConnection->getStreams((char*)"bogus client name", 
                                                            EV_IO_TYPE_DATAVIEWER);
  CHECK(retVal == 0);*/
}

// const char * TestheadConnection::getTcStatus() const
TEST(TestheadConnection_getTcStatus)
{
  // this is an empty string
  const char* str = testheadConnection->getTcStatus();
  CHECK(str);
  /*std::string val = str;
  std::string expectedStart = "Tester:";
  CHECK(str && (str[0] == '\0' || val.compare(0, expectedStart.length(), expectedStart) == 0));*/
}

// TC_STATUS * TestheadConnection::getTcStatusStruct() const
TEST(TestheadConnection_getTcStatusStruct)
{
  TC_STATUS *stat = testheadConnection->getTcStatusStruct();
  CHECK(stat != NULL);
}

// const char * TestheadConnection::getTcType() const
TEST(TestheadConnection_getTcType)
{
  // this is an empty string
  const char* stat = testheadConnection->getTcType();
  CHECK(stat);
  //CHECK(stat != NULL  &&  (strcmp(stat,"SunTC") == 0 || *stat == '\0'));
}

// const long TestheadConnection::getTesterHostid() const
TEST(TestheadConnection_getTesterHostid)
{
  CHECK(testheadConnection->getTesterHostid() >= 0);
}

// const char * TestheadConnection::getTesterRevision(int) const
TEST(TestheadConnection_getTesterRevision)
{
  const char * revision = testheadConnection->getTesterRevision(0);
  // May be blank, should be target name
  CHECK(revision);
}

// const char * TestheadConnection::getUserId() const
TEST(TestheadConnection_getUserId)
{
  // doc says this returns user id 0 always -- that it is from legacy where there
  // could be more than one session user
  //CHECK(strcmp(testheadConnection->getUserId(), "0")== 0);
  CHECK(testheadConnection->getUserId());
}

// const char * TestheadConnection::getUserInfo() const
TEST(TestheadConnection_getUserInfo)
{
  //CHECK(isString(testheadConnection->getUserInfo()));
  CHECK(testheadConnection->getUserInfo());
}

// const char * TestheadConnection::getUserName() const
TEST(TestheadConnection_getUserName)
{
  //CHECK(isString(testheadConnection->getUserName()));
  CHECK(testheadConnection->getUserName());
}

// int TestheadConnection::isCadenceLoaded() const
TEST(TestheadConnection_isCadenceLoaded)
{
  CHECK(testheadConnection->isCadenceLoaded() == 0);
}

// int TestheadConnection::isEnvisionLoaded() const
TEST(TestheadConnection_isEnvisionLoaded)
{
  CHECK(testheadConnection->isEnvisionLoaded() == 1);
}

// int TestheadConnection::isGemRunning() const
TEST(TestheadConnection_isGemRunning)
{
  CHECK(testheadConnection->isGemRunning() == 0);
}

// int TestheadConnection::isHeadPowered() const
TEST(TestheadConnection_isHeadPowered)
{
  // NOT IMPLEMENTED - value changes based on state of execution
  testheadConnection->isHeadPowered();
}

// int TestheadConnection::isLedRunning() const
TEST(TestheadConnection_isLedRunning)
{
  CHECK(testheadConnection->isLedRunning() == 0);
}

// int TestheadConnection::isProgramLoaded() const
TEST(TestheadConnection_isProgramLoaded)
{
  CHECK(testheadConnection->isProgramLoaded() == 1);
}

// int TestheadConnection::isProgramRunning() const
TEST(TestheadConnection_isProgramRunning)
{
  // EVXA can still be used when the program is running
  int running = testheadConnection->isProgramRunning();
  CHECK(running == 0 || running == 1);
}

// int TestheadConnection::isScmSupported(char*)
TEST(TestheadConnection_isScmSupported)
{
  CHECK(testheadConnection->isScmSupported((char*)"bogus string") == 0);
}

// int TestheadConnection::isTesterLoaded() const
TEST(TestheadConnection_isTesterLoaded)
{
  CHECK(testheadConnection->isTesterLoaded() == 1);
}

// int TestheadConnection::isTesterReady() const
TEST(TestheadConnection_isTesterReady)
{
    CHECK(testheadConnection->isTesterReady());
}

TEST(TestheadConnection_writeln)
{
  // this prints out in the dataviewer
  EVXAStatus status = 
    programControl->writeln(STDOUT, "This is the output from calling TestheadConnection::writeln\n");

  CHECK_EQUAL(status, EVXA::OK);
}
