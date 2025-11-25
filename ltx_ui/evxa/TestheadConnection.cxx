//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// TestheadConnection.cxx  --
//
// Revision History
//
// 2007-07-27  M.Holman SPR:108357 Made writeln safe by using snprintf and
//                      faster by eliminating unnecessary memset and strcpy.
//                      Added writestr to support ProgramControl::writeln.
// 02-01-16    ming     LTXun19408: Fixed purify NPR in writeln();
// 01-10-16    ming     LTXun17353: Added getNumDataviewerClients();
//                        readln() changed to return an error if no dataviewer.
// 01-10-10    ming     LTXun17586: Added getTcType().
// 01-07-20    ming     LTXun17280: readln() changed to handle notifications
//                        from EVXIO when stdin is reset by the dataviewer.
// 01-03-00    yam      Modified partialpowerup
// 10-10-00    jjl      added partial powerup
// 00-05-22    pal      LTXun11241: Added a check in addClient for spaces.
//                      We do not support spaces in client names.
// 99-12-22    alam     LTXun07771/LTXun06458: re-wrote rebootTc()
// 99-04-28    alam     Added EIM_PROC RPC wrappers
// 99-04-20    alam     Added readln(), writeln() for testmethod I/O
// 99-03-25    pal      Added the method powerHdwr()
// 
//////////////////////////////////////////////////////////////////////
#include  <stdarg.h>
#ifndef _ERRNO_H
#endif

#include <cassert>

#include "include/dsp_sts.h"
#include "include/tcif_cmds.h"
#include "EVXAInternalStatus.hxx"
#include "ConnectionImpl.hxx"
#include "mtplib/evxio_client.hxx"
#include "mtplib/mtp_client.hxx"
#include "TestheadConnectionSingle.hxx"

#include <sys/types.h>
#include <stdlib.h>
#include "evxa/TestheadConnection.hxx"


#include "evxa/MutexSupport.hxx"

// See AddModulePrefix() implementation in ProgramControl.cxx
char* AddModulePrefix(const int ndxModule, const char* szText, char* buffer);



//-h- TestheadConnection::TestheadConnection(const TesterConnection& tester,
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
TestheadConnection::TestheadConnection(const char *hostName, bool bStartExe, bool bConnectParser)
    : d_impl(new ConnectionImpl(hostName, bStartExe, bConnectParser))
    { EvxaMutex mutexLock(evxaMutex);
    }

//-h- TestheadConnection::TestheadConnection(const TesterConnection& tester,
//                                           int head, int timeout) 
// 
//       tester  - The tester connection to copy from.
//       head    - The head to connect to.
//       timeout - The number of seconds after which a connection
//                 attempt should timeout.
// 
//  Construct the tester connection using the opaque pointer.
//
TestheadConnection::TestheadConnection(const TesterConnection& tester,
                                       int head, int timeout)
    : d_impl(new ConnectionImpl(*(tester.d_impl), timeout, head))
    { EvxaMutex mutexLock(evxaMutex);

    }


//-h- TestheadConnection::TestheadConnection(const char *testerName, int head,
//                                           int timeout) 
// 
//       *testerName - The tester to connect to.
//       head        - The head to connect to.
//       timeout     - The number of seconds after which a connection
//                      attempt should timeout.
// 
//  Construct the tester connection using the opaque pointer.
//
TestheadConnection::TestheadConnection(const char *testerName, int head,
                                       int timeout)
    : d_impl(new ConnectionImpl(testerName, timeout, head))
    { EvxaMutex mutexLock(evxaMutex);

    }


//-h- TestheadConnection::TestheadConnection(const TestheadConnection& testhead) 
// 
//       testhead - The testhead to copy from.
// 
//
TestheadConnection::TestheadConnection(const TestheadConnection& testhead)
    : d_impl(new ConnectionImpl(*(testhead.d_impl)))
    { EvxaMutex mutexLock(evxaMutex);

    }


//-h- TestheadConnection::~TestheadConnection() 
// 
//  Delete the tester connection using the opaque pointer.
//
TestheadConnection::~TestheadConnection()
    { 
        EvxaMutex mutexLock(evxaMutex);
        if(d_impl)
        {
            delete d_impl;
            d_impl = NULL;    
        }
        
    }


//-h- EVXAStatus TestheadConnection::reconnect(int numTrys, int interval) 
// 
//       numTrys  - Number of reconnection attempts to make, defaults to 1.
//       interval - Number of seconds to wait between attempts, defaults to 0.
// 
//
EVXAStatus TestheadConnection::reconnect(int numTrys, int interval)
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->reconnect(numTrys, interval));

    return(getStatus());
    }


//-h- const char *TestheadConnection::getName() const
// 
// 
//
const char *TestheadConnection::getName() const
    { EvxaMutex mutexLock(evxaMutex);
        return (d_impl->d_name);
    }


//-h- int TestheadConnection::getHead() const
// 
// 
//
int TestheadConnection::getHead() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->d_head);
    }


//-h- int TestheadConnection::isTesterReady() const
// 
// 
//
int TestheadConnection::isTesterReady() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->isTesterReady());

    return (0);
    }


//-h- int TestheadConnection::isHeadPowered() const
// 
//       head - Testhead number.
// 
//
int TestheadConnection::isHeadPowered() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->isHeadPowered(d_impl->d_head));
    }
 
//-h- int TestheadConnection::isScmSupported(char *iu_name)  
// 
// 
//
int TestheadConnection::isScmSupported(char *iu_name) 
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->does_scm_support_iu(d_impl->d_head, iu_name )); 
    }



//-h- int TestheadConnection::isProgramLoaded() const
// 
// 
//
int TestheadConnection::isProgramLoaded() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->isProgramLoaded());
    }


//-h- int TestheadConnection::isCadenceLoaded() const
// 
// 
//
int TestheadConnection::isCadenceLoaded() const
    {

    return 0;
    }


//-h- int TestheadConnection::isEnvisionLoaded() const
// 
// 
//
int TestheadConnection::isEnvisionLoaded() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->isEnvisionLoaded());
    }


//-h- int TestheadConnection::isTesterLoaded() const
// 
//  
//
int TestheadConnection::isTesterLoaded() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->isTesterLoaded());
    }


//-h- int TestheadConnection::isProgramRunning() const
// 
// 
//
int TestheadConnection::isProgramRunning() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->isProgramRunning());
    }


//-h- int TestheadConnection::isLedRunning() const
//
//
//
int TestheadConnection::isLedRunning() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->isLedRunning());
    }


//-h- int TestheadConnection::isGemRunning() const
//
//
//
int TestheadConnection::isGemRunning() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->isGemRunning());
    }


//-h- const char *TestheadConnection::getTesterRevision(int) const
// 
//  Return a string showing the release
//   for the software currently running on the tester.
//
const char *TestheadConnection::getTesterRevision(int) const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->getTesterRevision());
    }

//-h- const char *TestheadConnection::getTesterBuildNumber() const
// 
//  Return a string showing the build number
//   for the software currently running on the tester.
//
const char *TestheadConnection::getTesterBuildNumber() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->getTesterBuildNumber());
    }
//-h- const char *TestheadConnection::getTcType() const
// 
// 
//
const char *TestheadConnection::getTcType() const
    {
        return "SunTC";
    }

//-h- const char *TestheadConnection::getTcStatus() const
// 
// 
//
const char *TestheadConnection::getTcStatus() const
    { EvxaMutex mutexLock(evxaMutex);

        return(d_impl->getTcStatus(d_impl->d_head));
    }

//-h- const char *TestheadConnection::getTcStatusStruct() const
// 
//
TC_STATUS *TestheadConnection::getTcStatusStruct() const
    { EvxaMutex mutexLock(evxaMutex);

        return(d_impl->getTcStatusStruct(d_impl->d_head));
    }

//-h- int TestheadConnection::getDigitalHdwBaseline() const
//
//
int TestheadConnection::getDigitalHdwBaseline() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->getDigitalHdwBaseline());
    }

//-h- const char *TestheadConnection::getNicLtxhome() const
//
//
//
const char *TestheadConnection::getNicLtxhome() const
    { EvxaMutex mutexLock(evxaMutex);
    return (d_impl->getNicLtxhome());
    }


//-h- const char *TestheadConnection::getUserInfo() const
// 
// 
//
const char *TestheadConnection::getUserInfo() const
    { EvxaMutex mutexLock(evxaMutex);
#if  defined(USE_IMASERVER)    
    if (d_impl->m_bIMA)
        return ImaTesterConnections::getInstance()->GetTestHeadConnectionSingle(0)->getUserInfo();
    else
#endif // defined(USE_IMASERVER)    
        return (d_impl->getUserInfo());
    }


//-h- const char *TestheadConnection::getProgramName() const
// 
// 
//
const char *TestheadConnection::getProgramName() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->getProgramName());
    }


//-h- const char *TestheadConnection::getProgramPath() const
// 
// 
//
const char *TestheadConnection::getProgramPath() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->getProgramPath());
    }


//-h- const char *TestheadConnection::setProgramPath() const
// 
// 
//
EVXAStatus TestheadConnection::setProgramPath(const char *path)
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->setProgramPath(path));

    return(getStatus());
    }


//-h- const char *TestheadConnection::getUserName() const
// 
// 
//
const char *TestheadConnection::getUserName() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->getUserName());
    }


//-h- const char *TestheadConnection::getUserId() const
// 
// 
//
const char *TestheadConnection::getUserId() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->getUserId());
    }

//-h- const long TestheadConnection::getTesterHostid() const
// 
// 
//
const long TestheadConnection::getTesterHostid() const
    { EvxaMutex mutexLock(evxaMutex);
    return (d_impl->get_TesterHostId());
    }

//-h- const char *TestheadConnection::getStartTime() const
// 
// 
//
const char *TestheadConnection::getStartTime() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->getStartTime());
    }


//-h- const char *TestheadConnection::getDisplay() const
// 
// 
//
const char *TestheadConnection::getDisplay() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->getDisplay());
    }

//-h- EVXAStatus TestheadConnection::haltTc() const 
// 
// 
//
EVXAStatus TestheadConnection::haltTc() 
    { EvxaMutex mutexLock(evxaMutex);

    {
        STS sts;
        
        clearStatus();
        SOCK_IPC *eEVTC_MAIN = mtp_get_socket(eEvTC_main, sts);
        if(!sts.ok())
            return (getStatus());
    
        IPC_MSG ipc_m;
        
        sts.clear();
        ipc_m.write_msg(eEVTC_MAIN, DEV_TCIF, TC_HALT, 1, DSP_OK, sts);
        
        if(!sts.ok())
            return (getStatus());
        ipc_m.close_write(sts);
    
        return EVXA::OK;
    }
    return(getStatus());
    }


//-h- EVXAStatus TestheadConnection::faultTc() const 
// 
// 
//
EVXAStatus TestheadConnection::faultTc() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->executeCmd(DEV_TC, TC_ABORT));

    return(getStatus());
    }

//-h- EVXAStatus TestheadConnection::rebootTc() const
// 
// 
//
EVXAStatus TestheadConnection::rebootTc()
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


//-h- EVXAStatus restartTester(const char *options, const char *logFile) 
// 
//       *options    -
//       *logFile    -
// 
//

EVXAStatus TestheadConnection::restartTester(const char *options,
                                             const char *logFile)
    { EvxaMutex mutexLock(evxaMutex);

	

        return (d_impl->restartTester(options, logFile));
    }       


//-h- EVXAStatus restartTesterIMAModulesOnly(const char *options, const char *logFile) 
// 
//       *options    -
//       *logFile    -
// 
//

EVXAStatus TestheadConnection::restartTesterIMAModulesOnly(const char *options,
                                             const char *logFile)
    { EvxaMutex mutexLock(evxaMutex);


        //return (d_impl->restartTester(options, logFile));
	return EVXA::OK;
    }       


//-h- EVXAStatus connectFaprocToModules()
// 
//       
//       
// 
//

EVXAStatus TestheadConnection::connectFaprocToModules()
    { EvxaMutex mutexLock(evxaMutex);


        return EVXA::OK;

    }


//-h- EVXAStatus TestheadConnection::executeCmd(unsigned short dest,
//                                              unsigned short cmd) 
// 
//       dest -
//       cmd  -
// 
//
EVXAStatus TestheadConnection::executeCmd(unsigned short dest,
                                          unsigned short cmd)
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->executeCmd(dest, cmd));

    return (getStatus());
    }


//-h- EVXAStatus TestheadConnection::sendCmd(unsigned short dest,
//                                           unsigned short cmd,
//                                           unsigned long cmdsts,
//                                           void *data, int datalen,
//                                           int verbose) 
// 
//       dest    -
//       cmd     -
//       cmdsts  -
//       *data   -
//       datalen -
//       verbose -
// 
//
EVXAStatus TestheadConnection::sendCmd(unsigned short dest, unsigned short cmd,
                                       EVXA_ULONG cmdsts, void *data,
                                       int datalen, int verbose)
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->sendCmd(dest, cmd, cmdsts, data, datalen, verbose));

    return (getStatus());
    }

//-h- EVXAStatus TestheadConnection::powerHdwr(POWER_HDWR option)
//
//This function sends all partial powerup(ppu) information (i.e. ppu type,
//ppu crate and ppu flag) to EVTC's main thread which will process and
//create ppu thread to partially power up the tester.

EVXAStatus TestheadConnection::powerHdwr(POWER_HDWR option)
    { EvxaMutex mutexLock(evxaMutex);

    {
        EVXA_ULONG cmdsts;
        STS sts;
        cmdsts = DSP_OK;
        
        clearStatus();
        SOCK_IPC *eEVTC_MAIN = mtp_get_socket(eEvTC_main, sts);
        if(!sts.ok())
            return (getStatus());
    
        IPC_MSG ipc_m;
        sts.clear();
        
        ipc_m.write_msg(eEVTC_MAIN, DEV_TCIF, option.type, 1, DSP_OK, sts);
        if(!sts.ok())
            return (getStatus());
        if(option.type == POWER_HDWR_CRATE)
        {     
            sts.clear();
            ipc_m.write_data(&option.crate_num, sizeof(unsigned short), sts);
        }
        if(!sts.ok())
            return (getStatus());
        sts.clear();
        if(option.type != POWER_HDWR_NO_INV)
            ipc_m.write_data(&option.inv, sizeof(int), sts);
        ipc_m.close_write(sts);
        return EVXA::OK;
    }
    return (getStatus());
    }


EVXAStatus TestheadConnection::addClient(char *clientName,
                                         EV_IO_TYPE ioType,
                                         EV_IO_FLUSH flushType,
                                         EVXA_ULONG streamList,
                                         char *absPath,
                                         const char *displayName)
    { EvxaMutex mutexLock(evxaMutex);

    {
        EVXIO_CLIENT_MSG info;
        STS sts;
    
        // We do not allow spaces in the client name.  So lets check it, and if there
        // are spaces, return bad status
        if (strchr(clientName, ' '))
        {
        d_impl->d_status->set(EVXA::BAD_CLIENT_NAME,"Add client failed.\nInvalid client name: %s",clientName);
        return(getStatus());
        }
        
        // set up info struct to pass to rpc call
        info.strm_list = streamList;
        info.io_type = ioType;
        info.flush_type = flushType;
        strncpy(info.name, clientName, MAX_CLIENT_NAME);
        //strcat(info.name, "\0");// Null terminate guarantee
        // using strcat to guarantee null termination is wrong, since strcat will 
        // look for terminating null to add there a terminating null which is nonsese. Change it to:
        // info.name[MAX_CLIENT_NAME] = '\0';
        strncpy(info.display, displayName, MAX_PNAME);//MAX_PATH_LEN??
        // strcat(info.display, "\0");// Null terminate guarantee << chnage this for the same reason
        //info.display[MAX_PNAME-1] = '\0';
        if (absPath)
            {
            strncpy(info.path, absPath, MAX_PNAME);//MAX_PATH_LEN??
            // strcat(info.path, "\0");// Null terminate guarantee
            //info.path[MAX_PNAME-1];
            }
        d_impl->d_evxioClient->evxioAddClient(&info, sts);
        if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed addClient: %s",sts.msg());
    }
    return(getStatus());
    }


EVXAStatus TestheadConnection::deleteClient(char *clientName, EV_IO_TYPE ioType)
    { EvxaMutex mutexLock(evxaMutex);

    {
        EVXIO_CLIENT_MSG info;
        STS sts;
        
        // set up info struct to pass to rpc call
        strncpy(info.name, clientName, MAX_CLIENT_NAME);
        //strcat(info.name, "\0");// Null terminate guarantee
        // using strcat to guarantee null termination is wrong, since strcat will 
        // look for terminating null to add there a terminating null which is nonsese. Change it to:
        //info.name[MAX_CLIENT_NAME] = '\0';
        info.io_type = ioType;
        
        d_impl->d_evxioClient->evxioDelClient(&info, sts);
        if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed deleteClient: %s",sts.msg());
    }
    return(getStatus());
    }


EVXAStatus TestheadConnection::addStreams(char *clientName, EV_IO_TYPE ioType,
                                          EVXA_ULONG streamList)
    { EvxaMutex mutexLock(evxaMutex);

    {
        EVXIO_CLIENT_MSG info;
        STS sts;
        
        // set up info struct to pass to rpc call
        info.io_type = ioType;
        info.strm_list = streamList;
        strncpy(info.name, clientName, MAX_CLIENT_NAME);
        //strcat(info.name, "\0");// Null terminate guarantee
        // using strcat to guarantee null termination is wrong, since strcat will 
        // look for terminating null to add there a terminating null which is nonsese. Change it to:
        //info.name[MAX_CLIENT_NAME] = '\0';
        
        d_impl->d_evxioClient->evxioAddStrm(&info, sts);
        if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed addStream: %s",sts.msg());
    }
    return(getStatus());
    }


EVXAStatus TestheadConnection::deleteStreams(char *clientName, EV_IO_TYPE ioType,
                                             EVXA_ULONG streamList)
    { EvxaMutex mutexLock(evxaMutex);

    {
        EVXIO_CLIENT_MSG info;
        STS sts;
        
        // set up info struct to pass to rpc call
        info.io_type = ioType;
        info.strm_list = streamList;
        strncpy(info.name, clientName, MAX_CLIENT_NAME);
        //strcat(info.name, "\0");// Null terminate guarantee
        // using strcat to guarantee null termination is wrong, since strcat will 
        // look for terminating null to add there a terminating null which is nonsese. Change it to:
        //info.name[MAX_CLIENT_NAME] = '\0';
        
        d_impl->d_evxioClient->evxioDelStrm(&info, sts);
        if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed deleteStream: %s",sts.msg());
    }
    return(getStatus());
    }


EVXAStatus TestheadConnection::setStreams(char *clientName, EV_IO_TYPE ioType,
                                          EVXA_ULONG streamList)
    { EvxaMutex mutexLock(evxaMutex);


        {
            EVXIO_CLIENT_MSG info;
            STS sts;
            
            // set up info struct to pass to rpc call
            info.io_type = ioType;
            info.strm_list = streamList;
            strncpy(info.name, clientName, MAX_CLIENT_NAME);
            //strcat(info.name, "\0");// Null terminate guarantee
            // using strcat to guarantee null termination is wrong, since strcat will 
            // look for terminating null to add there a terminating null which is nonsese. Change it to:
            //info.name[MAX_CLIENT_NAME] = '\0';
            
            d_impl->d_evxioClient->evxioSetStrm(&info, sts);
            if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed setStream: %s",sts.msg());
        }
        return(getStatus());
    }


EVXA_ULONG TestheadConnection::getStreams(char *clientName, EV_IO_TYPE ioType) const
    { EvxaMutex mutexLock(evxaMutex);

    {
        EVXIO_CLIENT_MSG info;
        STS sts;
        
        // set up info struct to pass to rpc call
        strncpy(info.name, clientName, MAX_CLIENT_NAME);
        //strcat(info.name, "\0");// Null terminate guarantee
        // using strcat to guarantee null termination is wrong, since strcat will 
        // look for terminating null to add there a terminating null which is nonsese. Change it to:
        //info.name[MAX_CLIENT_NAME] = '\0';
        info.io_type = ioType;
        
        d_impl->d_evxioClient->evxioGetStrm(&info, sts);
        if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed getStream: %s",sts.msg());
        return(info.strm_list);
    }
    }


EVXAStatus TestheadConnection::setStreamLock(char *clientName, EV_IO_TYPE ioType, boolean lock)
    { EvxaMutex mutexLock(evxaMutex);
    EVXIO_CLIENT_MSG info;
    STS sts;
    
    // set up info struct to pass to rpc call
    info.io_type = ioType;
    info.c_lock = lock;
    strncpy(info.name, clientName, MAX_CLIENT_NAME);
    strcat(info.name, "\0");// Null terminate guarantee
    
    d_impl->d_evxioClient->evxioSetLock(&info, sts);
    if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed setLock: %s",sts.msg());
    return(getStatus());
    }


boolean TestheadConnection::getStreamLock(char *clientName, EV_IO_TYPE ioType) const
    { EvxaMutex mutexLock(evxaMutex);
    EVXIO_CLIENT_MSG info;
    STS sts;
    
    // set up info struct to pass to rpc call
    strncpy(info.name, clientName, MAX_CLIENT_NAME);
    strcat(info.name, "\0");// Null terminate guarantee
    info.io_type = ioType;
    
    d_impl->d_evxioClient->evxioGetLock(&info, sts);
    if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed getStream: %s",sts.msg());
    return(info.c_lock);
    }


int TestheadConnection::getNumDataviewerClients(void) const
    { EvxaMutex mutexLock(evxaMutex);
    int num;
    STS sts;


    {
        num = d_impl->d_evxioClient->evxioGetNumDataviewerClients(sts);
        if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed getNumDataviewerClients: %s",sts.msg());
    }
    return(num);
    }


int TestheadConnection::getNumClients(void) const
    { EvxaMutex mutexLock(evxaMutex);

    {
        int num;
        STS sts;
        num = d_impl->d_evxioClient->evxioGetNumClients(sts);
        if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed getNumClients: %s",sts.msg());
        return(num);
    }
    }


int TestheadConnection::checkForClient(char *clientName,
                                              EV_IO_TYPE ioType)
    { EvxaMutex mutexLock(evxaMutex);


    {
        int status;
        EVXIO_CLIENT_MSG info;
        STS sts;

        // set up info struct to pass to rpc call
        strncpy(info.name, clientName, MAX_CLIENT_NAME);
        //strcat(info.name, "\0");// Null terminate guarantee
        // using strcat to guarantee null termination is wrong, since strcat will 
        // look for terminating null to add there a terminating null which is nonsese. Change it to:
        //info.name[MAX_CLIENT_NAME] = '\0';
        info.io_type = ioType;

        status = d_impl->d_evxioClient->evxioCheckForClient(&info, sts);
        if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,
                                             "evxio failed checkForClient: %s",
                                             sts.msg());
        return(status);
    }
    }


EVXAStatus TestheadConnection::getClient(int index,
                                         char *clientName,
                                         EV_IO_TYPE *ioType,
                                         EV_IO_FLUSH *flushType,
                                         EVXA_ULONG *streamList,
                                         char *absPath,
                                         EVXA_LONG* the_pid ) const
    { EvxaMutex mutexLock(evxaMutex);

    {
        EVXIO_CLIENT_MSG info;
        STS sts;
    
        d_impl->d_evxioClient->evxioGetClient(index,&info,sts);
        if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed getClient: %s",sts.msg());
        *streamList = info.strm_list;
        *flushType  = info.flush_type;
        *ioType     = info.io_type;
        strncpy(clientName, info.name, MAX_CLIENT_NAME);
        //clientName[MAX_CLIENT_NAME-1] = '\0'; // added -1 because tipcal usage is to declare "char* clientName[MAX_CLIENT_NAME]"
        //strcat(clientName, "\0");// Null terminate guarantee //note: this is wrong, it overwrite the next variable on stack
        if (info.path && absPath)
            {
            strncpy(absPath, info.path, MAX_PNAME-1);//MAX_PATH_LEN??
            //absPath[MAX_PNAME-1] = '\0'; // Null terminate guarantee
            //strcat(absPath, "\0");// Null terminate guarantee //note: this is wrong, it overwrite the next variable on stack
            }
        else if (absPath)
            *absPath = '\0';
        if( the_pid ) *the_pid = info.pid;
    }
    return(getStatus());     
    }



//-h- EVXAStatus TestheadConnection::setOperationMode() 
// 
// 
//
EVXAStatus TestheadConnection::setOperationMode(EVX_OPERATION_MODE mode)
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->setOperationMode(mode));

    return(getStatus());
    }


//-h- EVXAStatus TestheadConnection::getStatus() const
// 
// 
//
EVXAStatus TestheadConnection::getStatus() const
    { EvxaMutex mutexLock(evxaMutex);

    return (d_impl->getStatus());
    }


//-h- const char *TestheadConnection::getStatusBuffer() const
// 
// 
//
const char *TestheadConnection::getStatusBuffer() const
    { EvxaMutex mutexLock(evxaMutex);

        return (d_impl->getStatusBuffer());

    }


//-h- EVXAStatus TestheadConnection::clearStatus() 
// 
// 
//
EVXAStatus TestheadConnection::clearStatus()
    { EvxaMutex mutexLock(evxaMutex);

    return (d_impl->clearStatus());
    }

EVXA_LONG TestheadConnection::getClientPid( char*      the_client,
                                       EV_IO_TYPE the_io_type ) const
{ EvxaMutex mutexLock(evxaMutex);
   if (d_impl->getTesterVersion() < 1709)
   {
       d_impl->d_status->set(EVXA::NOT_EXIST, "TestheadConnection::getClientPid is not supported in this version of Unison.");
       return 0;
   }

   EVXIO_CLIENT_MSG info;

   // set up info struct to pass to rpc call
   strncpy( info.name, the_client, MAX_CLIENT_NAME );
   //strcat(info.name, "\0");// Null terminate guarantee
   // using strcat to guarantee null termination is wrong, since strcat will 
   // look for terminating null to add there a terminating null which is nonsese. Change it to:
   //info.name[MAX_CLIENT_NAME] = '\0';
   info.io_type = the_io_type;
   info.pid     = 0;
    
   STS sts;
   d_impl->d_evxioClient->evxioGetClientPid( &info, sts );

   if( !sts.ok() )
      d_impl->d_status->set( EVXA::EVXIO_ERR, "evxio failed getStream: %s",
                             sts.msg() );

   return( info.pid );
}

//-h- int TestheadConnection::getSocketId() const
// 
// 	Returns the socket id for connection to nicif
//
int  TestheadConnection::getSocketId() const
    { EvxaMutex mutexLock(evxaMutex);

	return (d_impl->socket()->sid());
    }

//-h- EVXAStatus TestheadConnection::writeln(LWORD streamList,
//                                           const char *format, ...)
//
//	streamList - list of streams to write into
//      format     - var arg message to write into the specified streams
//	
//
EVXAStatus TestheadConnection::writeln(EVXA_ULONG streamList,
				       const char *format, ...)
{ EvxaMutex mutexLock(evxaMutex);

    {
        if (!format)
        {   d_impl->d_status->set(EVXA::ILLEGAL_NULL_PTR, "TestheadConnection::writeln(): NULL format parameter");
            return getStatus();
        }
    
        const size_t buf_len = BUFSIZ; // alias in case we ever want to increase the buffer size 
        char buf[buf_len];
        va_list ap;
        va_start(ap, format);
        int n = vsnprintf(buf, buf_len, format, ap);
        va_end(ap);
        if (n < 0)
        {   d_impl->d_status->set(EVXA::EVXIO_ERR, "TestheadConnection::writeln(): Formatting error", n);
            return getStatus();
        }
        if (n >= (int)buf_len)
        {   d_impl->d_status->set(EVXA::EVXIO_ERR, "TestheadConnection::writeln(): Truncated: writing %d chars; max is %d chars", n, buf_len-1);
        }
        return writestr(streamList, buf);
    }
}



//-h- EVXAStatus TestheadConnection::writestr(unsigned long streamList, const char* str)
//
//	streamList - list of streams to write into
//         str - NUL terminated string to write to stream(s)
//	
//
EVXAStatus TestheadConnection::writestr(EVXA_ULONG streamList, const char* str)
{ EvxaMutex mutexLock(evxaMutex);

    {
        if (!str)
        {   d_impl->d_status->set(EVXA::ILLEGAL_NULL_PTR, "TestheadConnection::writestr(): NULL string parameter");
            return getStatus();
        }
        
        STS sts;
        if (d_impl->evxio())
        {   d_impl->evxio()->evxioWriteToStream(streamList, str, sts);
            if (!sts.ok())
            {   d_impl->d_status->set(EVXA::EVXIO_ERR, "TestheadConnection::writestr(): Failed: %s", sts.msg());
            }
        }
        else
        {   d_impl->d_status->set(EVXA::EVXIO_ERR, "TestheadConnection::writestr(): Failed: evxio client is NULL.");
        }
    }
    return getStatus();
}



//-h- EVXAStatus TestheadConnection::readln(const char *prompt, const int reply_size, char *reply)
//
//	prompt     - message to printout to stdout and ocsout streams
//      reply_size - size of the reply buffer
//	reply      - the response from dataviewer/qterm etc. will be copied
//                   into this buffer. The caller must allocate the buffer.
//	
//
EVXAStatus TestheadConnection::readln(const char *prompt, const int reply_size, char *reply)
    { EvxaMutex mutexLock(evxaMutex);

    {
        fd_set     fdvar;
    
        int loop_count = 0;
    
        int num_clients =  getNumDataviewerClients();
        if ( num_clients == 0 )
            {
            // No dataviewer -- can NOT proceed;
            // Future work: start a dataviewer from here.
            d_impl->d_status->set(EVXA::NO_DATAVIEWER,
                                  "Error: TestheadConnection::readln() failed to get user response: there is no dataviewer.");
            return (getStatus());
            }
        
        // LTXun17280: ming
        // 1. Stdin can be reset by an IO_WRITE in dataviewer.
        // 2. Whenever this happens, we just need a minute to try a dozen times
        //    before we fail this function with an EVXA::BAD_STATUS.
        while (1)
            { // while (1)
            // first generate the prompt for input in the STDOUT and OCSOUT streams
            if ((writeln(STDOUT | OCSOUT, prompt)) != EVXA::OK)
                return getStatus();
            else if ((writeln(STDIN," ")) != EVXA::OK)
                return getStatus();
            
            // get the existing socket id 
            int socket_id = getSocketId();//d_impl->socket()->sid();
            
            FD_ZERO(&fdvar);
            FD_SET(socket_id,&fdvar);
            
            // wait in select for reply
            //     for some reason the select call is being interrupted
            //     so we'll loop until a good select occurs
            //     or until select returns an error other than EINTR
            
            // LTXun17280: ming
            // EVXIO is changed to make sure to send something back here whenever
            // stdin is reset by the dataviewer. So this function won't block
            // here forever.
            while ((select(socket_id+1, &fdvar, (fd_set *)0, (fd_set *)0, NULL)) < 0)
                if (errno != EINTR)
                    {
                    STS sts;
                    sts.error (UNIX_STS, "readln(): waiting for input");
                    d_impl->d_status->set(EVXA::BAD_STATUS,
                                          "Error: TestheadConnection::readln() failed to get user response: %s",
                                          sts.msg());
                    return (getStatus());
                    }
            
            if (FD_ISSET(socket_id,&fdvar))
                { //
                IPC_MSG msgin;
                DSP_HDR reply_msg;
                STS sts;
    
                TEXT str_data[MAX_MBUF];
                memset(str_data, 0, sizeof(str_data));
                
                //read the reply
                msgin.read_msg(d_impl->socket(), reply_msg, sts);
                if (!sts.ok())	    
                    {
                    d_impl->d_status->set(EVXA::BAD_STATUS,
                                          "Error: TestheadConnection::readln() failed to get user response: %s",
                                          sts.msg());	
                    return (getStatus());
                    }
                else
                    if ( reply_msg.status == DSP_NO_STDIN )
                        {
                        if (loop_count == 12)
                            {
                            // LTXun17280: ming
                            // This function does its part. Now it's up to the user to decide how to proceed.
                            d_impl->d_status->set(EVXA::BAD_STATUS,
                                                  "Error: TestheadConnection::readln() failed to get user response: stdin is reset by the tester.");
                            return (getStatus());
                            }
                        else
                            {
                            loop_count++;
                            sleep(5);
                            continue;
                            }
                        }
                    else
                        {
                        //check if the reply is too large
                        int copy_size = 0;
                        msgin.read_data (str_data, reply_msg.len);
                        copy_size = strlen(str_data);
                        
                        if (copy_size >= reply_size)
                            copy_size = reply_size - 1;
                        strncpy(reply,str_data,copy_size);
                        
                        //remove the \n at the end and/or terminate the string
                        reply[strcspn(reply,"\n")] = '\0';
                        return (getStatus());
                        }
                }
            }
    }
    }


//-h- void  TestheadConnection::setTimeout(int time) 
// 
//     
//  Sets a timeout for the socket connection, overriding the value in constructor
//
void  TestheadConnection::setTimeout(int time)
    { EvxaMutex mutexLock(evxaMutex);

        d_impl->setTimeout(time);

    return;
    }

//-h- void TesterConnection::partialpowerup() 
// 
// requests tcif to start a partial powerup
//
 void TestheadConnection::partialpowerup()
{ EvxaMutex mutexLock(evxaMutex);

    {
        EVXA_ULONG cmdsts;
        
        cmdsts = CMD_STS;
        d_impl->sendCmd(DEV_TCIF, PARTIAL_POWERUP, cmdsts,
                    (void*)"", 1, NO);
    
        return ;
    
        // orginal
        //d_impl->executeCmd(DEV_TCIF, PARTIAL_POWERUP);  
        //return;
    }
}


// Diamond remote interface helpers
int TestheadConnection::dmdIsConnectionProcedureFinished()
{ EvxaMutex mutexLock(evxaMutex);
    return EVXA::OK;
}

