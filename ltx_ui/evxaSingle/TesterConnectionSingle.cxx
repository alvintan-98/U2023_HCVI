//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// TesterConnectionSingle.cxx  --
//
// Revision History:
//
// 99-12-22    alam     LTXun07771/LTXun06458: re-wrote rebootTc()
// 
//////////////////////////////////////////////////////////////////////

#include "TesterConnectionSingle.hxx"

#include "include/tcif_cmds.h"

#include "ConnectionImplSingle.hxx"


//-h- TesterConnectionSingle::TesterConnectionSingle(const char *testerName,
//                                       int timeout) 
// 
//       *testerName - The tester to connect to.
//       timeout      - The number of seconds after which a connection
//                      attempt should timeout.
// 
//  Construct the tester connection using the opaque pointer.
//
TesterConnectionSingle::TesterConnectionSingle(const char *testerName, int timeout)
    : d_impl(new ConnectionImplSingle(testerName, timeout))
    {
    }


//-h- TesterConnectionSingle::TesterConnectionSingle() 
// 
//
TesterConnectionSingle::TesterConnectionSingle()
    {
    }


//-h- TesterConnectionSingle::TesterConnectionSingle(const TesterConnectionSingle& tester) 
// 
//       tester - The tester connection to copy from.
// 
//
TesterConnectionSingle::TesterConnectionSingle(const TesterConnectionSingle& tester)
    : d_impl(new ConnectionImplSingle(*(tester.d_impl)))
    {
    }


//-h- TesterConnectionSingle::~TesterConnectionSingle() 
// 
//  Delete the tester connection using the opaque pointer.
//
TesterConnectionSingle::~TesterConnectionSingle()
    {
    delete d_impl;
    }


//-h- EVXAStatus TesterConnectionSingle::reconnect(int numTrys, int interval) 
// 
//       numTrys  - Number of reconnection attempts to make, defaults to 1.
//       interval - Number of seconds to wait between attempts, defaults to 0.
// 
//
EVXAStatus TesterConnectionSingle::reconnect(int numTrys, int interval)
    {
    return (d_impl->reconnect(numTrys, interval));
    }


//-h- int TesterConnectionSingle::isTesterReady(int head) const
// 
//       head - Testhead number.
// 
//
int TesterConnectionSingle::isTesterReady(int /*head*/) const
    {
    return (d_impl->isTesterReady());
    }


//-h- int TesterConnectionSingle::isHeadPowered(int head) const
// 
//       head - Testhead number.
// 
//
int TesterConnectionSingle::isHeadPowered(int head) const
    {
    return (d_impl->isHeadPowered(head));
    }


//-h- int TesterConnectionSingle::isProgramLoaded(int head) const
// 
//       head - Testhead number.
// 
//
int TesterConnectionSingle::isProgramLoaded(int /*head*/) const
    {
    return (d_impl->isProgramLoaded());
    }


//-h- int TesterConnectionSingle::isEnvisionLoaded(int head) const 
// 
// 
//
int TesterConnectionSingle::isEnvisionLoaded(int /*head*/) const
    {
    return (d_impl->isEnvisionLoaded());
    }


//-h- int TesterConnectionSingle::isProgramRunning(int head) const 
// 
// 
//
int TesterConnectionSingle::isProgramRunning(int /*head*/) const
    {
    return (d_impl->isProgramRunning());
    }


//-h- const char *TesterConnectionSingle::getTesterRevision(int getBuildNumber) const
// 
//       getBuildNumber - Flag whether or not the build number is
//                        included in the returned string.  Defaults to 0.
//
//  Return a string showing the release, version, revision, and build numbers
//   for the software currently running on the tester.
//
const char *TesterConnectionSingle::getTesterRevision(int getBuildNumber) const
    {
    return (d_impl->getTesterRevision(getBuildNumber));
    }


//-h- const char *TesterConnectionSingle::getTcStatus(int head) const
// 
//       head      - The head to report.
//
const char *TesterConnectionSingle::getTcStatus(int head) const
    {
    return(d_impl->getTcStatus(head));
    }

//-h- const char *TesterConnectionSingle::getTcStatusStruct(int head) const
// 
//       head      - The head to report.
//
TC_STATUS *TesterConnectionSingle::getTcStatusStruct(int head) const
    {
    return(d_impl->getTcStatusStruct(head));
    }

//-h- const char *TesterConnectionSingle::getUserInfo(int head) const
// 
//       head - Testhead number.
// 
//
const char *TesterConnectionSingle::getUserInfo(int /*head*/) const
    {
    return (d_impl->getUserInfo());
    }


//-h- const char *TesterConnectionSingle::getProgramName(int head) const
// 
//       head - Testhead number.
// 
//
const char *TesterConnectionSingle::getProgramName(int /*head*/) const
    {
    return (d_impl->getProgramName());
    }


//-h- const char *TesterConnectionSingle::getProgramPath(int head) const
// 
//       head - Testhead number.
// 
//
const char *TesterConnectionSingle::getProgramPath(int /*head*/) const
    {
    return (d_impl->getProgramPath());
    }


//-h- const char *TesterConnectionSingle::getUserName(int head) const
// 
//       head - Testhead number.
// 
//
const char *TesterConnectionSingle::getUserName(int /*head*/) const
    {
    return (d_impl->getUserName());
    }


//-h- const char *TesterConnectionSingle::getUserId(int head) const
// 
//       head - Testhead number.
// 
//
const char *TesterConnectionSingle::getUserId(int /*head*/) const
    {
    return (d_impl->getUserId());
    }


//-h- const char *TesterConnectionSingle::getStartTime(int head) const
// 
//       head - Testhead number.
// 
//
const char *TesterConnectionSingle::getStartTime(int /*head*/) const
    {
    return (d_impl->getStartTime());
    }


//-h- const char *TesterConnectionSingle::getDisplay(int head) const
// 
//       head - Testhead number.
// 
//
const char *TesterConnectionSingle::getDisplay(int /*head*/) const
    {
    return (d_impl->getDisplay());
    }

//-h- EVXAStatus TesterConnectionSingle::haltTc() const 
// 
// 
//
EVXAStatus TesterConnectionSingle::haltTc() const
    {
    return (d_impl->executeCmd(DEV_TC, TC_HALT));
    }

//-h- EVXAStatus TesterConnectionSingle::faultTc() const 
// 
// 
//
EVXAStatus TesterConnectionSingle::faultTc() const
    {
    return (d_impl->executeCmd(DEV_TC, TC_ABORT));
    }


//-h- EVXAStatus TesterConnectionSingle::rebootTc()
// 
// 
//
EVXAStatus TesterConnectionSingle::rebootTc()
    {
    
    //temporarily disable timeouts since tester will be down
    setTimeout(-1);
    
    d_impl->executeCmd(DEV_TC, TC_REBOOT);

    //reset timeouts
    setTimeout(d_impl->d_timeout);
    
    return (getStatus());
    }


//-h- EVXAStatus TesterConnectionSingle::executeCmd(unsigned short dest,
//                                            unsigned short cmd) 
// 
//       dest -
//       cmd  -
// 
//
EVXAStatus TesterConnectionSingle::executeCmd(unsigned short dest,
                                        unsigned short cmd)
    {
    return (d_impl->executeCmd(dest, cmd));
    }


//-h- EVXAStatus TesterConnectionSingle::sendCmd(unsigned short dest,
//                                         unsigned short cmd,
//                                         unsigned long cmdsts,
//                                         void *data, int datalen,
//                                         int verbose) 
// 
//       dest    -
//       cmd     -
//       cmdsts  -
//       *data   -
//       datalen -
//       verbose -
// 
//
EVXAStatus TesterConnectionSingle::sendCmd(unsigned short dest, unsigned short cmd, 
                                     EVXA_ULONG cmdsts, void *data,
                                     int datalen, int verbose)
    {
    return (d_impl->sendCmd(dest, cmd, cmdsts, data, datalen, verbose));
    }


//-h- EVXAStatus TesterConnectionSingle::setOperationMode(EVX_OPERATION_MODE mode,
//                                                  int head) 
// 
//       mode -
//       head -
// 
//
EVXAStatus TesterConnectionSingle::setOperationMode(EVX_OPERATION_MODE mode,
                                              int /*head*/)
    {
    return (d_impl->setOperationMode(mode));
    }


//-h- EVXAStatus TesterConnectionSingle::getStatus() const 
// 
// 
//
EVXAStatus TesterConnectionSingle::getStatus() const
    {
    return (d_impl->getStatus());
    }


//-h- const char *TesterConnectionSingle::getStatusBuffer() const
// 
// 
//
const char *TesterConnectionSingle::getStatusBuffer() const
    {
    return (d_impl->getStatusBuffer());
    }


//-h- EVXAStatus TesterConnectionSingle::clearStatus() 
// 
// 
//
EVXAStatus TesterConnectionSingle::clearStatus()
    {
    return (d_impl->clearStatus());
    }

//-h- void  TesterConnectionSingle::setTimeout(int time) 
// 
//     
//  Sets a timeout for the socket connection, overriding the value in constructor
//
void  TesterConnectionSingle::setTimeout(int time)
    {
    d_impl->setTimeout(time);
    return;
    }

void TesterConnectionSingle::setModuleId(int ID)
    {
    d_impl->setModuleId(ID);
    }


