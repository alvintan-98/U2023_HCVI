//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// TesterConnection.cxx  --
//
// Revision History:
//
// 99-12-22    alam     LTXun07771/LTXun06458: re-wrote rebootTc()
// 
//////////////////////////////////////////////////////////////////////


#include "include/tcif_cmds.h"

#include "ConnectionImpl.hxx"
#include "TesterConnectionSingle.hxx"

#include <sys/types.h>
#include <stdlib.h>
#include "evxa/TestheadConnection.hxx"


#include "evxa/MutexSupport.hxx"
#include <assert.h>


// See AddModulePrefix() implementation in ProgramControl.cxx
char* AddModulePrefix(const int ndxModule, const char* szText, char* buffer);
//-h- TesterConnection::TestheadConnection(const TesterConnection& tester,
//                                           int head, int timeout) 
// 
//       hostName       - Hostname or IP address of test executive
//                        Default value - "localhost" 
//       bStartExe      - Start tester executive (dmd.exe) if true.
//       bConnectParser - if true, connect the test executive parser to standard in.
// 
//  This constructor should be called in case if Diamond tester is used
//  Construct the tester connection using the opaque pointer.
//
TesterConnection::TesterConnection(const char *hostName, bool bStartExe, bool bConnectParser)
    : d_impl(new ConnectionImpl(hostName, bStartExe, bConnectParser))
    { EvxaMutex mutexLock(evxaMutex);
    }

//-h- TesterConnection::TesterConnection(const char *testerName,
//                                       int timeout) 
// 
//       *testerName - The tester to connect to.
//       timeout      - The number of seconds after which a connection
//                      attempt should timeout.
// 
//  Construct the tester connection using the opaque pointer.
//
TesterConnection::TesterConnection(const char *testerName, int timeout)
    : d_impl(new ConnectionImpl(testerName, timeout))
    { EvxaMutex mutexLock(evxaMutex);

    }


//-h- TesterConnection::TesterConnection() 
// 
//
TesterConnection::TesterConnection()
    { EvxaMutex mutexLock(evxaMutex);
    }


//-h- TesterConnection::TesterConnection(const TesterConnection& tester) 
// 
//       tester - The tester connection to copy from.
// 
//
TesterConnection::TesterConnection(const TesterConnection& tester)
    : d_impl(new ConnectionImpl(*(tester.d_impl)))
    { EvxaMutex mutexLock(evxaMutex);

    }


//-h- TesterConnection::~TesterConnection() 
// 
//  Delete the tester connection using the opaque pointer.
//
TesterConnection::~TesterConnection()
    { EvxaMutex mutexLock(evxaMutex);
    delete d_impl;
    }


//-h- EVXAStatus TesterConnection::reconnect(int numTrys, int interval) 
// 
//       numTrys  - Number of reconnection attempts to make, defaults to 1.
//       interval - Number of seconds to wait between attempts, defaults to 0.
// 
//
EVXAStatus TesterConnection::reconnect(int numTrys, int interval)
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->reconnect(numTrys, interval));

    return(getStatus());
    }


//-h- const char *TesterConnection::getName() const
// 
// 
//
const char *TesterConnection::getName() const
    { EvxaMutex mutexLock(evxaMutex);
        return (d_impl->d_name);
    }


//-h- int TesterConnection::isTesterReady(int head) const
// 
//       head - Testhead number.
// 
//
int TesterConnection::isTesterReady(int head) const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->isTesterReady());

    return (0);
    }


//-h- int TesterConnection::isHeadPowered(int head) const
// 
//       head - Testhead number.
// 
//
int TesterConnection::isHeadPowered(int head) const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->isHeadPowered(head));
    }


//-h- int TesterConnection::isProgramLoaded(int head) const
// 
//       head - Testhead number.
// 
//
int TesterConnection::isProgramLoaded(int head) const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->isProgramLoaded());
    }


//-h- int TesterConnection::isCadenceLoaded(int head) const 
// 
// 
//
int TesterConnection::isCadenceLoaded(int head) const
    {

    return 0;
    }


//-h- int TesterConnection::isEnvisionLoaded(int head) const 
// 
// 
//
int TesterConnection::isEnvisionLoaded(int head) const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->isEnvisionLoaded());
    }


//-h- int TesterConnection::isProgramRunning(int head) const 
// 
// 
//
int TesterConnection::isProgramRunning(int head) const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->isProgramRunning());
    }


//-h- const char *TesterConnection::getTesterRevision(int getBuildNumber) const
// 
//       getBuildNumber - Flag whether or not the build number is
//                        included in the returned string.  Defaults to 0.
//
//  Return a string showing the release, version, revision, and build numbers
//   for the software currently running on the tester.
//
const char *TesterConnection::getTesterRevision(int getBuildNumber) const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->getTesterRevision(getBuildNumber));
    }


//-h- const char *TesterConnection::getTcStatus(int head) const
// 
//       head      - The head to report.
//
const char *TesterConnection::getTcStatus(int head) const
    { EvxaMutex mutexLock(evxaMutex);

        return(d_impl->getTcStatus(head));
    }

//-h- const char *TesterConnection::getTcStatusStruct(int head) const
// 
//       head      - The head to report.
//
TC_STATUS *TesterConnection::getTcStatusStruct(int head) const
    { EvxaMutex mutexLock(evxaMutex);

        return(d_impl->getTcStatusStruct(head));
    }

//-h- const char *TesterConnection::getUserInfo(int head) const
// 
//       head - Testhead number.
// 
//
const char *TesterConnection::getUserInfo(int head) const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->getUserInfo());
    }


//-h- const char *TesterConnection::getProgramName(int head) const
// 
//       head - Testhead number.
// 
//
const char *TesterConnection::getProgramName(int head) const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->getProgramName());
    }


//-h- const char *TesterConnection::getProgramPath(int head) const
// 
//       head - Testhead number.
// 
//
const char *TesterConnection::getProgramPath(int head) const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->getProgramPath());
    }


//-h- const char *TesterConnection::getUserName(int head) const
// 
//       head - Testhead number.
// 
//
const char *TesterConnection::getUserName(int head) const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->getUserName());
    }


//-h- const char *TesterConnection::getUserId(int head) const
// 
//       head - Testhead number.
// 
//
const char *TesterConnection::getUserId(int head) const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->getUserId());
    }


//-h- const char *TesterConnection::getStartTime(int head) const
// 
//       head - Testhead number.
// 
//
const char *TesterConnection::getStartTime(int head) const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->getStartTime());
    }


//-h- const char *TesterConnection::getDisplay(int head) const
// 
//       head - Testhead number.
// 
//
const char *TesterConnection::getDisplay(int head) const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->getDisplay());
    }

//-h- EVXAStatus TesterConnection::haltTc() const 
// 
// 
//
EVXAStatus TesterConnection::haltTc() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->executeCmd(DEV_TC, TC_HALT));

    return(getStatus());
    }

//-h- EVXAStatus TesterConnection::faultTc() const 
// 
// 
//
EVXAStatus TesterConnection::faultTc() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->executeCmd(DEV_TC, TC_ABORT));

    return(getStatus());
    }


//-h- EVXAStatus TesterConnection::rebootTc()
// 
// 
//
EVXAStatus TesterConnection::rebootTc()
    { EvxaMutex mutexLock(evxaMutex);

    {
    //temporarily disable timeouts since tester will be down
    setTimeout(-1);
    
    d_impl->executeCmd(DEV_TC, TC_REBOOT);

    //reset timeouts
    setTimeout(d_impl->d_timeout);
    }
    return (getStatus());
    }


//-h- EVXAStatus restartTester(const char *testerName, const char *options,
//                             const char *logFile) 
// 
//       *testerName -
//       *options    -
//       *logFile    -
// 
//
EVXAStatus TesterConnection::restartTester(const char *options,
                                           const char *logFile)
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->restartTester(options, logFile));
    }       


//-h- EVXAStatus TesterConnection::executeCmd(unsigned short dest,
//                                            unsigned short cmd) 
// 
//       dest -
//       cmd  -
// 
//
EVXAStatus TesterConnection::executeCmd(unsigned short dest,
                                        unsigned short cmd)
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->executeCmd(dest, cmd));

    return (getStatus());
    }


//-h- EVXAStatus TesterConnection::sendCmd(unsigned short dest,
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
EVXAStatus TesterConnection::sendCmd(unsigned short dest, unsigned short cmd, 
                                     EVXA_ULONG cmdsts, void *data,
                                     int datalen, int verbose)
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->sendCmd(dest, cmd, cmdsts, data, datalen, verbose));

    return (getStatus());
    }


//-h- EVXAStatus TesterConnection::setOperationMode(EVX_OPERATION_MODE mode,
//                                                  int head) 
// 
//       mode -
//       head -
// 
//
EVXAStatus TesterConnection::setOperationMode(EVX_OPERATION_MODE mode,
                                              int head)
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->setOperationMode(mode));

    return(getStatus());
    }


//-h- EVXAStatus TesterConnection::getStatus() const 
// 
// 
//
EVXAStatus TesterConnection::getStatus() const
    { EvxaMutex mutexLock(evxaMutex);

    return (d_impl->getStatus());
    }


//-h- const char *TesterConnection::getStatusBuffer() const
// 
// 
//
const char *TesterConnection::getStatusBuffer() const
    { EvxaMutex mutexLock(evxaMutex);
    static char buffer[2000];


        return (d_impl->getStatusBuffer());


    return buffer;
    }


//-h- EVXAStatus TesterConnection::clearStatus() 
// 
// 
//
EVXAStatus TesterConnection::clearStatus()
    { EvxaMutex mutexLock(evxaMutex);

    return (d_impl->clearStatus());
    }

//-h- void  TesterConnection::setTimeout(int time) 
// 
//     
//  Sets a timeout for the socket connection, overriding the value in constructor
//
void  TesterConnection::setTimeout(int time)
    { EvxaMutex mutexLock(evxaMutex);

    {
        d_impl->setTimeout(time);
        return;
    }
    }


// Diamond remote interface helpers
int TesterConnection::dmdIsConnectionProcedureFinished()
{ EvxaMutex mutexLock(evxaMutex);
    return EVXA::OK;
}

