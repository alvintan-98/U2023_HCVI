//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// TestheadConnectionSingle.cxx  --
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

#include "include/dsp_sts.h"
#include "include/tcif_cmds.h"
#include "TestheadConnectionSingle.hxx"
#include "EVXAInternalStatusSingle.hxx"
#include "ConnectionImplSingle.hxx"
#include "mtplib/evxio_client.hxx"
#include "mtplib/mtp_client.hxx"


//-h- TestheadConnectionSingle::TestheadConnectionSingle(const TesterConnectionSingle& tester,
//                                           int head, int timeout) 
// 
//       tester  - The tester connection to copy from.
//       head    - The head to connect to.
//       timeout - The number of seconds after which a connection
//                 attempt should timeout.
// 
//  Construct the tester connection using the opaque pointer.
//
TestheadConnectionSingle::TestheadConnectionSingle(const TestheadConnectionSingle& tester,
                                       int head, int timeout)
    : d_impl(new ConnectionImplSingle(*(tester.d_impl), timeout, head))
    {
    }


//-h- TestheadConnectionSingle::TestheadConnectionSingle(const char *testerName, int head,
//                                           int timeout) 
// 
//       *testerName - The tester to connect to.
//       head        - The head to connect to.
//       timeout     - The number of seconds after which a connection
//                      attempt should timeout.
// 
//  Construct the tester connection using the opaque pointer.
//
TestheadConnectionSingle::TestheadConnectionSingle(const char *testerName, int head,
                                       int timeout)
    : d_impl(new ConnectionImplSingle(testerName, timeout, head))
    {
    }


//-h- TestheadConnectionSingle::TestheadConnectionSingle(const TestheadConnectionSingle& testhead) 
// 
//       testhead - The testhead to copy from.
// 
//
TestheadConnectionSingle::TestheadConnectionSingle(const TestheadConnectionSingle& testhead)
    : d_impl(new ConnectionImplSingle(*(testhead.d_impl)))
    {
    }


//-h- TestheadConnectionSingle::~TestheadConnectionSingle() 
// 
//  Delete the tester connection using the opaque pointer.
//
TestheadConnectionSingle::~TestheadConnectionSingle()
    {
    delete d_impl;
    }


//-h- EVXAStatus TestheadConnectionSingle::reconnect(int numTrys, int interval) 
// 
//       numTrys  - Number of reconnection attempts to make, defaults to 1.
//       interval - Number of seconds to wait between attempts, defaults to 0.
// 
//
EVXAStatus TestheadConnectionSingle::reconnect(int numTrys, int interval)
    {
    return (d_impl->reconnect(numTrys, interval));
    }


//-h- const char *TestheadConnectionSingle::getName() const
// 
// 
//
const char *TestheadConnectionSingle::getName() const
    {
    return (d_impl->d_name);
    }


//-h- int TestheadConnectionSingle::getHead() const
// 
// 
//
int TestheadConnectionSingle::getHead() const
    {
    return (d_impl->d_head);
    }


//-h- int TestheadConnectionSingle::isTesterReady() const
// 
// 
//
int TestheadConnectionSingle::isTesterReady() const
    {
    return (d_impl->isTesterReady());
    }


//-h- int TestheadConnectionSingle::isHeadPowered() const
// 
//       head - Testhead number.
// 
//
int TestheadConnectionSingle::isHeadPowered() const
    {
    return (d_impl->isHeadPowered(d_impl->d_head));
    }
 
//-h- int TestheadConnectionSingle::isScmSupported(char *iu_name)  
// 
// 
//
int TestheadConnectionSingle::isScmSupported(char *iu_name) 
    { 
    return (d_impl->does_scm_support_iu(d_impl->d_head, iu_name )); 
    }



//-h- int TestheadConnectionSingle::isProgramLoaded() const
// 
// 
//
int TestheadConnectionSingle::isProgramLoaded() const
    {
    return (d_impl->isProgramLoaded());
    }


//-h- int TestheadConnectionSingle::isEnvisionLoaded() const
// 
// 
//
int TestheadConnectionSingle::isEnvisionLoaded() const
    {
    return (d_impl->isEnvisionLoaded());
    }


//-h- int TestheadConnectionSingle::isTesterLoaded() const
// 
//  
//
int TestheadConnectionSingle::isTesterLoaded() const
    {
    return (d_impl->isTesterLoaded());
    }


//-h- int TestheadConnectionSingle::isProgramRunning() const
// 
// 
//
int TestheadConnectionSingle::isProgramRunning() const
    {
    return (d_impl->isProgramRunning());
    }


//-h- int TestheadConnectionSingle::isLedRunning() const
//
//
//
int TestheadConnectionSingle::isLedRunning() const
    {
    return (d_impl->isLedRunning());
    }


//-h- int TestheadConnectionSingle::isGemRunning() const
//
//
//
int TestheadConnectionSingle::isGemRunning() const
    {
    return (d_impl->isGemRunning());
    }


//-h- const char *TestheadConnectionSingle::getTesterRevision(int ) const
// 
//  Return a string showing the release
//   for the software currently running on the tester.
//
const char *TestheadConnectionSingle::getTesterRevision(int ) const
    {
    return (d_impl->getTesterRevision());
    }


//-h- const char *TestheadConnectionSingle::getTesterBuildNumber() const
// 
//  Return a string showing the build number
//   for the software currently running on the tester.
const char *TestheadConnectionSingle::getTesterBuildNumber() const
    {
    return (d_impl->getTesterBuildNumber());
    }


//-h- const char *TestheadConnectionSingle::getTcStatus() const
// 
// 
//
const char *TestheadConnectionSingle::getTcStatus() const
    {
    return(d_impl->getTcStatus(d_impl->d_head));
    }

//-h- const char *TestheadConnectionSingle::getTcStatusStruct() const
// 
//
TC_STATUS *TestheadConnectionSingle::getTcStatusStruct() const
    {
    return(d_impl->getTcStatusStruct(d_impl->d_head));
    }

//-h- int TestheadConnectionSingle::getDigitalHdwBaseline() const
//
//
int TestheadConnectionSingle::getDigitalHdwBaseline() const
    {
    return (d_impl->getDigitalHdwBaseline());
    }

//-h- const char *TestheadConnectionSingle::getUserInfo() const
// 
// 
//
const char *TestheadConnectionSingle::getUserInfo() const
    {
    return (d_impl->getUserInfo());
    }


//-h- const char *TestheadConnectionSingle::getProgramName() const
// 
// 
//
const char *TestheadConnectionSingle::getProgramName() const
    {
    return (d_impl->getProgramName());
    }


//-h- const char *TestheadConnectionSingle::getProgramPath() const
// 
// 
//
const char *TestheadConnectionSingle::getProgramPath() const
    {
    return (d_impl->getProgramPath());
    }


//-h- const char *TestheadConnectionSingle::setProgramPath() const
// 
// 
//
EVXAStatus TestheadConnectionSingle::setProgramPath(const char *path)
    {
    return (d_impl->setProgramPath(path));
    }


//-h- const char *TestheadConnectionSingle::getUserName() const
// 
// 
//
const char *TestheadConnectionSingle::getUserName() const
    {
    return (d_impl->getUserName());
    }


//-h- const char *TestheadConnectionSingle::getUserId() const
// 
// 
//
const char *TestheadConnectionSingle::getUserId() const
    {
    return (d_impl->getUserId());
    }

//-h- const char *TestheadConnectionSingle::getStartTime() const
// 
// 
//
const char *TestheadConnectionSingle::getStartTime() const
    {
    return (d_impl->getStartTime());
    }


//-h- const char *TestheadConnectionSingle::getDisplay() const
// 
// 
//
const char *TestheadConnectionSingle::getDisplay() const
    {
    return (d_impl->getDisplay());
    }

//-h- EVXAStatus TestheadConnectionSingle::haltTc() const 
// 
// 
//
EVXAStatus TestheadConnectionSingle::haltTc() 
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


//-h- EVXAStatus TestheadConnectionSingle::faultTc() const 
// 
// 
//
EVXAStatus TestheadConnectionSingle::faultTc() const
    {
    return (d_impl->executeCmd(DEV_TC, TC_ABORT));
    }

//-h- EVXAStatus TestheadConnectionSingle::rebootTc() const
// 
// 
//
EVXAStatus TestheadConnectionSingle::rebootTc()
    {
    //temporarily disable timeouts since tester will be down
    setTimeout(-1);
    
    d_impl->executeCmd(DEV_TC, TC_REBOOT);

    //reset timeouts
    setTimeout(d_impl->d_timeout);
    
    return (getStatus());
    }


//-h- EVXAStatus TestheadConnectionSingle::executeCmd(unsigned short dest,
//                                              unsigned short cmd) 
// 
//       dest -
//       cmd  -
// 
//
EVXAStatus TestheadConnectionSingle::executeCmd(unsigned short dest,
                                          unsigned short cmd)
    {
    return (d_impl->executeCmd(dest, cmd));
    }


//-h- EVXAStatus TestheadConnectionSingle::sendCmd(unsigned short dest,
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
EVXAStatus TestheadConnectionSingle::sendCmd(unsigned short dest, unsigned short cmd,
                                       EVXA_ULONG cmdsts, void *data,
                                       int datalen, int verbose)
    {
    return (d_impl->sendCmd(dest, cmd, cmdsts, data, datalen, verbose));
    }

//-h- EVXAStatus TestheadConnectionSingle::powerHdwr(POWER_HDWR option)
//
//This function sends all partial powerup(ppu) information (i.e. ppu type,
//ppu crate and ppu flag) to EVTC's main thread which will process and
//create ppu thread to partially power up the tester.

EVXAStatus TestheadConnectionSingle::powerHdwr(POWER_HDWR option)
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


EVXAStatus TestheadConnectionSingle::addClient(char *clientName,
                                         EV_IO_TYPE ioType,
                                         EV_IO_FLUSH flushType,
                                         EVXA_ULONG streamList,
                                         char *absPath,
                                         const char *displayName)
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
    memset(&info, 0, sizeof(info));  //init to 0
    info.strm_list = streamList;
    info.io_type = ioType;
    info.flush_type = flushType;
    strncpy(info.name, clientName, MAX_CLIENT_NAME);
    //strcat(info.name, "\0");// Null terminate guarantee
    strncpy(info.display, displayName, MAX_PNAME);//MAX_PATH_LEN??
    //strcat(info.display, "\0");// Null terminate guarantee
    if ((ioType == EV_IO_TYPE_SOCKET) && absPath)
        {
        strncpy(info.path, absPath, MAX_PNAME);//MAX_PATH_LEN??
        //strcat(info.path, "\0");// Null terminate guarantee
        }
    d_impl->d_evxioClient->evxioAddClient(&info, sts);
    if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed addClient: %s",sts.msg());
    return(getStatus());
    }


EVXAStatus TestheadConnectionSingle::deleteClient(char *clientName, EV_IO_TYPE ioType)
    {
    EVXIO_CLIENT_MSG info;
    STS sts;
    
    // set up info struct to pass to rpc call
    memset(&info, 0, sizeof(info));
    strncpy(info.name, clientName, MAX_CLIENT_NAME);
    //strcat(info.name, "\0");// Null terminate guarantee
    info.io_type = ioType;
    
    d_impl->d_evxioClient->evxioDelClient(&info, sts);
    if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed deleteClient: %s",sts.msg());
    return(getStatus());
    }


EVXAStatus TestheadConnectionSingle::addStreams(char *clientName, EV_IO_TYPE ioType, EVXA_ULONG streamList)
    {
    EVXIO_CLIENT_MSG info;
    STS sts;
    
    // set up info struct to pass to rpc call
    memset(&info, 0, sizeof(info));
    info.io_type = ioType;
    info.strm_list = streamList;
    strncpy(info.name, clientName, MAX_CLIENT_NAME);
    //strcat(info.name, "\0");// Null terminate guarantee
    
    d_impl->d_evxioClient->evxioAddStrm(&info, sts);
    if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed addStream: %s",sts.msg());
    return(getStatus());
    }


EVXAStatus TestheadConnectionSingle::deleteStreams(char *clientName, EV_IO_TYPE ioType, EVXA_ULONG streamList)
    {
    EVXIO_CLIENT_MSG info;
    STS sts;
    
    // set up info struct to pass to rpc call
    memset(&info, 0, sizeof(info));
    info.io_type = ioType;
    info.strm_list = streamList;
    strncpy(info.name, clientName, MAX_CLIENT_NAME);
    //strcat(info.name, "\0");// Null terminate guarantee
    
    d_impl->d_evxioClient->evxioDelStrm(&info, sts);
    if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed deleteStream: %s",sts.msg());
    return(getStatus());
    }


EVXAStatus TestheadConnectionSingle::setStreams(char *clientName, EV_IO_TYPE ioType, EVXA_ULONG streamList)
    {
    EVXIO_CLIENT_MSG info;
    STS sts;
    
    // set up info struct to pass to rpc call
    memset(&info, 0, sizeof(info));
    info.io_type = ioType;
    info.strm_list = streamList;
    strncpy(info.name, clientName, MAX_CLIENT_NAME);
    //strcat(info.name, "\0");// Null terminate guarantee
    
    d_impl->d_evxioClient->evxioSetStrm(&info, sts);
    if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed setStream: %s",sts.msg());
    return(getStatus());
    }


EVXA_ULONG TestheadConnectionSingle::getStreams(char *clientName, EV_IO_TYPE ioType) const
    {
    EVXIO_CLIENT_MSG info;
    STS sts;
    
    // set up info struct to pass to rpc call
    memset(&info, 0, sizeof(info));
    strncpy(info.name, clientName, MAX_CLIENT_NAME);
    //strcat(info.name, "\0");// Null terminate guarantee
    info.io_type = ioType;
    
    d_impl->d_evxioClient->evxioGetStrm(&info, sts);
    if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed getStream: %s",sts.msg());
    return(info.strm_list);
    }


int TestheadConnectionSingle::getNumDataviewerClients(void) const
    {
    int num;
    STS sts;
    
    num = d_impl->d_evxioClient->evxioGetNumDataviewerClients(sts);
    if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed getNumDataviewerClients: %s",sts.msg());
    return(num);
    }


int TestheadConnectionSingle::getNumClients(void) const
    {
    int num;
    STS sts;
    
    num = d_impl->d_evxioClient->evxioGetNumClients(sts);
    if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed getNumClients: %s",sts.msg());
    return(num);
    }


int TestheadConnectionSingle::checkForClient(char *clientName,
                                              EV_IO_TYPE ioType)
    {
    EVXIO_CLIENT_MSG info;
    STS sts;
    int status;
    
    // set up info struct to pass to rpc call
    memset(&info, 0, sizeof(info));
    strncpy(info.name, clientName, MAX_CLIENT_NAME);
    //strcat(info.name, "\0");// Null terminate guarantee
    info.io_type = ioType;
    
    status = d_impl->d_evxioClient->evxioCheckForClient(&info, sts);
    if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,
                                         "evxio failed checkForClient: %s",
                                         sts.msg());
    return(status);
    }


EVXAStatus TestheadConnectionSingle::getClient(int index,
                                         char *clientName,
                                         EV_IO_TYPE *ioType,
                                         EV_IO_FLUSH *flushType,
                                         EVXA_ULONG *streamList,
                                         char *absPath,
                                         EVXA_LONG* the_pid ) const
    {
    EVXIO_CLIENT_MSG info;
    STS sts;
    
    d_impl->d_evxioClient->evxioGetClient(index,&info,sts);
    if (!sts.ok()) d_impl->d_status->set(EVXA::EVXIO_ERR,"evxio failed getClient: %s",sts.msg());
    *streamList = info.strm_list;
    *flushType  = info.flush_type;
    *ioType     = info.io_type;
    strncpy(clientName, info.name, MAX_CLIENT_NAME);
    //clientName[MAX_CLIENT_NAME-1] = '\0';
    //strcat(clientName, "\0");// Null terminate guarantee //note: this is wrong, it overwrite the next variable on stack
    if ((info.io_type == EV_IO_TYPE_SOCKET) && info.path && absPath)
        {
        strncpy(absPath, info.path, MAX_PNAME-1);//MAX_PATH_LEN??
        //absPath[MAX_PNAME-1] = '\0'; // Null terminate guarantee
        //strcat(absPath, "\0");// Null terminate guarantee //note: this is wrong, it overwrite the next variable on stack
        }
    else if (absPath)
        *absPath = '\0';
    if( the_pid ) *the_pid = info.pid;
    return(getStatus());     
    }



//-h- EVXAStatus TestheadConnectionSingle::setOperationMode() 
// 
// 
//
EVXAStatus TestheadConnectionSingle::setOperationMode(EVX_OPERATION_MODE mode)
    {
    return (d_impl->setOperationMode(mode));
    }


//-h- EVXAStatus TestheadConnectionSingle::getStatus() const
// 
// 
//
EVXAStatus TestheadConnectionSingle::getStatus() const
    {
    return (d_impl->getStatus());
    }


//-h- const char *TestheadConnectionSingle::getStatusBuffer() const
// 
// 
//
const char *TestheadConnectionSingle::getStatusBuffer() const
    {
    return (d_impl->d_status->buffer());
    }


//-h- EVXAStatus TestheadConnectionSingle::clearStatus() 
// 
// 
//
EVXAStatus TestheadConnectionSingle::clearStatus()
    {
    return (d_impl->clearStatus());
    }

EVXA_LONG TestheadConnectionSingle::getClientPid( char*      the_client,
                                       EV_IO_TYPE the_io_type ) const
{
   EVXIO_CLIENT_MSG info;

   memset(&info, 0, sizeof(info));
   // set up info struct to pass to rpc call
   strncpy( info.name, the_client, MAX_CLIENT_NAME );
   //strcat( info.name, "\0" );// Null terminate guarantee
   info.io_type = the_io_type;
   info.pid     = 0;
    
   STS sts;
   d_impl->d_evxioClient->evxioGetClientPid( &info, sts );

   if( !sts.ok() )
      d_impl->d_status->set( EVXA::EVXIO_ERR, "evxio failed getStream: %s",
                             sts.msg() );

   return( info.pid );
}

//-h- int TestheadConnectionSingle::getSocketId() const
// 
// 	Returns the socket id for connection to nicif
//
int  TestheadConnectionSingle::getSocketId() const
    {
    return (d_impl->socket()->sid());
    }

//-h- EVXAStatus TestheadConnectionSingle::writeln(long unsigned int streamList,
//                                           const char *format, ...)
//
//	streamList - list of streams to write into
//      format     - var arg message to write into the specified streams
//	
//
EVXAStatus TestheadConnectionSingle::writeln(EVXA_ULONG streamList,
				       const char *format, ...)
{
    if (!format)
    {   d_impl->d_status->set(EVXA::ILLEGAL_NULL_PTR, "TestheadConnectionSingle::writeln(): NULL format parameter");
        return getStatus();
    }

    const size_t buf_len = BUFSIZ; // alias in case we ever want to increase the buffer size 
    char buf[buf_len];
    va_list ap;
    va_start(ap, format);
    int n = vsnprintf(buf, buf_len, format, ap);
    va_end(ap);
    if (n < 0)
    {   d_impl->d_status->set(EVXA::EVXIO_ERR, "TestheadConnectionSingle::writeln(): Formatting error", n);
        return getStatus();
    }
    if (n >= buf_len)
    {   d_impl->d_status->set(EVXA::EVXIO_ERR, "TestheadConnectionSingle::writeln(): Truncated: writing %d chars; max is %d chars", n, buf_len-1);
    }
    return writestr(streamList, buf);
}



//-h- EVXAStatus TestheadConnectionSingle::writestr(unsigned long streamList, const char* str)
//
//	streamList - list of streams to write into
//         str - NUL terminated string to write to stream(s)
//	
//
EVXAStatus TestheadConnectionSingle::writestr(EVXA_ULONG streamList, const char* str)
{
    if (!str)
    {   d_impl->d_status->set(EVXA::ILLEGAL_NULL_PTR, "TestheadConnectionSingle::writestr(): NULL string parameter");
        return getStatus();
    }
    
    STS sts;
    if (d_impl->evxio())
    {   d_impl->evxio()->evxioWriteToStream(streamList, str, sts);
    	if (!sts.ok())
        {   d_impl->d_status->set(EVXA::EVXIO_ERR, "TestheadConnectionSingle::writestr(): Failed: %s", sts.msg());
        }
    }
    else
    {   d_impl->d_status->set(EVXA::EVXIO_ERR, "TestheadConnectionSingle::writestr(): Failed: evxio client is NULL.");
    }
    return getStatus();
}



//-h- EVXAStatus TestheadConnectionSingle::readln(const char *prompt, const int reply_size, char *reply)
//
//	prompt     - message to printout to stdout and ocsout streams
//      reply_size - size of the reply buffer
//	reply      - the response from dataviewer/qterm etc. will be copied
//                   into this buffer. The caller must allocate the buffer.
//	
//
EVXAStatus TestheadConnectionSingle::readln(const char *prompt, const int reply_size, char *reply)
    {
    fd_set     fdvar;

    int loop_count = 0;

    int num_clients =  getNumDataviewerClients();
    if ( num_clients == 0 )
        {
        // No dataviewer -- can NOT proceed;
        // Future work: start a dataviewer from here.
        d_impl->d_status->set(EVXA::NO_DATAVIEWER,
                              "Error: TestheadConnectionSingle::readln() failed to get user response: there is no dataviewer.");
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
                                      "Error: TestheadConnectionSingle::readln() failed to get user response: %s",
                                      sts.msg());
                return (getStatus());
                }
        
        if (FD_ISSET(socket_id,&fdvar))
            { //
            IPC_MSG msgin;
            DSP_HDR reply_msg;
            STS sts;

            TEXT str_data[MAX_MBUF];
            memset(str_data, 0, MAX_MBUF);
            
            //read the reply
            msgin.read_msg(d_impl->socket(), reply_msg, sts);
            if (!sts.ok())	    
                {
                d_impl->d_status->set(EVXA::BAD_STATUS,
                                      "Error: TestheadConnectionSingle::readln() failed to get user response: %s",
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
                                              "Error: TestheadConnectionSingle::readln() failed to get user response: stdin is reset by the tester.");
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


//-h- void  TestheadConnectionSingle::setTimeout(int time) 
// 
//     
//  Sets a timeout for the socket connection, overriding the value in constructor
//
void  TestheadConnectionSingle::setTimeout(int time)
    {
    d_impl->setTimeout(time);
    return;
    }

//-h- void TesterConnection::partialpowerup() 
// 
// requests tcif to start a partial powerup
//
 void TestheadConnectionSingle::partialpowerup()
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

void TestheadConnectionSingle::setModuleId(int ID)
{
    d_impl->setModuleId(ID); 
}

