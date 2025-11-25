#include "test_framework.h"


// EVXAStatus TesterConnection::clearStatus()
TEST(TesterConnection_clearStatus)
{
  CHECK(testerConnection->clearStatus() == EVXA::OK);
}

// int TesterConnection::dmdIsConnectionProcedureFinished()
TEST(TesterConnection_dmdIsConnectionProcedureFinished)
{
  CHECK(testerConnection->dmdIsConnectionProcedureFinished() == EVXA::OK);

}

// const char * TesterConnection::getDisplay(int) const
TEST(TesterConnection_getDisplay)
{
  //CHECK(isString(testerConnection->getDisplay(0)));
  CHECK(testerConnection->getDisplay(0));
}

// const char * TesterConnection::getName() const
TEST(TesterConnection_getName)
{
  //CHECK(isString(testerConnection->getName()));
  CHECK(testerConnection->getName());
}

// const char * TesterConnection::getProgramName(int) const
TEST(TesterConnection_getProgramName)
{
  //CHECK(strcmp(testerConnection->getProgramName(0), "BinInterfaceTest") == 0);
  CHECK(testerConnection->getProgramName(0));
}

// const char * TesterConnection::getProgramPath(int) const
TEST(TesterConnection_getProgramPath)
{
  //CHECK(isString(testerConnection->getProgramPath(0)));
  CHECK(testerConnection->getProgramPath(0));
}

// const char * TesterConnection::getStartTime(int) const
TEST(TesterConnection_getStartTime)
{
  //CHECK(isString(testerConnection->getStartTime(0)));
  CHECK(testerConnection->getStartTime(0));
}

// const char * TesterConnection::getStatusBuffer() const
TEST(TesterConnection_getStatusBuffer)
{
  // this returns an empty string
  const char* buff = testerConnection->getStatusBuffer();
  //CHECK(buff != NULL && *buff == '\0');
  CHECK(buff != NULL);
}

// EVXAStatus TesterConnection::getStatus() const
TEST(TesterConnection_getStatus)
{
  CHECK(testerConnection->getStatus() == EVXA::OK);
}

// const char * TesterConnection::getTcStatus(int) const
TEST(TesterConnection_getTcStatus)
{
  //CHECK(isString(testerConnection->getTcStatus(0)));
  CHECK(testerConnection->getTcStatus(0));
}

// TC_STATUS * TesterConnection::getTcStatusStruct(int) const
TEST(TesterConnection_getTcStatusStruct)
{
  TC_STATUS *stat = testerConnection->getTcStatusStruct(0);
  CHECK(stat != NULL);
}

// const char * TesterConnection::getTesterRevision(int) const
TEST(TesterConnection_getTesterRevision)
{
  //CHECK(isString(testerConnection->getTesterRevision(0)));
  CHECK(testerConnection->getTesterRevision(0));
}

// const char * TesterConnection::getUserId(int) const
TEST(TesterConnection_getUserId)
{
  // doc says this returns user id 0 always -- that it is from legacy where there
  // could be more than one session user
  //CHECK(strcmp(testerConnection->getUserId(0), "0")== 0);
  CHECK(testerConnection->getUserId(0));
}

// const char * TesterConnection::getUserInfo(int) const
TEST(TesterConnection_getUserInfo)
{
  //CHECK(isString(testerConnection->getUserInfo(0)));
  CHECK(testerConnection->getUserInfo(0));
}

// const char * TesterConnection::getUserName(int) const
TEST(TesterConnection_getUserName)
{
  //CHECK(isString(testerConnection->getUserName(0)));
  CHECK(testerConnection->getUserName(0));
}

// int TesterConnection::isCadenceLoaded(int) const
TEST(TesterConnection_isCadenceLoaded)
{
  CHECK(testerConnection->isCadenceLoaded(0) == 0);
}

// int TesterConnection::isEnvisionLoaded(int) const
TEST(TesterConnection_isEnvisionLoaded)
{
  CHECK(testerConnection->isEnvisionLoaded(0) == 1);
}

// int TesterConnection::isHeadPowered(int) const
TEST(TesterConnection_isHeadPowered)
{
  CHECK(testerConnection->isHeadPowered(0) == 1);
}

// int TesterConnection::isProgramLoaded(int) const
TEST(TesterConnection_isProgramLoaded)
{
  CHECK(testerConnection->isProgramLoaded(0) == 1);
}

// int TesterConnection::isProgramRunning(int) const
TEST(TesterConnection_isProgramRunning)
{
  // EVXA can be called while the program is running
  int running = testerConnection->isProgramRunning(0);
  CHECK(running == 0 || running == 1);
}

// int TesterConnection::isTesterReady(int) const
TEST(TesterConnection_isTesterReady)
{
  CHECK(testerConnection->isTesterReady(0) == 1);
}

TEST(TesterConnection_setOperationMode)
{
  CHECK(testerConnection->setOperationMode(EVX_ENGINEERING_MODE, 0) == EVXA::OK);
}

