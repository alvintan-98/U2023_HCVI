/////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jeff McAlpine
// utlio.cxx  -- interface process for enVision ++ I/O
//
//  Revision History: 
//  ~~~~~~~~~~~~~~~~~
//  02-11-25   yux   New process model: changed listen backlog from 5 to 50, big enough to accept
//                   burst connection requests from clients
//
//  02-05-16   phu   Disabled ALIGN_WORD/ALIGN_BYTE macros from struct defs
//  01-10-23   ming  LTXun17353: Changed to raise default dataviewer.
//  01-07-20   ming  LTXun17280: Changed to notify the sender when stdin is stopped.
//  00-02-03   jhj   LTXun08754: Changed to cancel any expected replies
//                   at program start.
//  99-12-01   jhj   LTXun07690: Upgrade to handle Unix or internet sockets.
//  99-05-28   alam  Modified handleSignals() to add logging capabilities
//  98-03-24   jrm   Created.
// 
//////////////////////////////////////////////////////////////////////
//

////////// Includes:
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <signal.h>
#include <errno.h>
#include <sys/time.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <sys/param.h>
#include "include/ltx_names.h"
#include "include/calendar.hxx"
#include "include/util.h"
#include "include/io_cmds.h"
#include "include/next_head.h" // Need for 'next_head()'.
#include "include/cmd_text.h"  // Need for dsp_cmd_text(). 
#include "include/dsp_sts.h"  // Need for DSP_OBJECT_DOWN
#include "include/build_version.h"
#include "include/nic_subs.h" // Needed for reply_needed(), format_dsp_hdr() and openLog()
//#include "include/evxio_msg.hxx"
#include "include/io_desc.hxx"
#include "include/evxio_cmds.hxx"
#include "include/evxio_support.h"
#include "include/evxio.ph"
#include "mtplib/evxio_types.h"// EV_IO_* enums & IO_SOURCE enum
#include "mtplib/mtbf_log.hxx"
#include "ErrorPublisherImpl.h"
#include "StreamPublisherImpl.h"
#include "mtplib/LockFd.h"
#include "include/dspio.ph"
#include "boost/algorithm/string.hpp"
#include "evxa/ProgramControl.hxx"
#include "StatePublisherImpl.h"
#include <mutex>

////////// Defines:
//
// The following macro tests if cur_val is greater than max_val, and returns
// zero if so, else it just returns the increment of cur_val.  This macro is for
// convenience incrementing the round-robin loop counter.
//
#define LOOP_INCR(cur_val, max_val)  (((cur_val)>=(max_val)) ? 0 : ((cur_val)+1))

WORD destTmp;   //??

////////// Prototypes:  
#ifdef STUBOUT
static VOID evxioCommands(DSP_MSG *msg);
#endif

//static VOID cleanup(int exitStatus, int dumpCore); // this proto in evxio.ph
static VOID getArgs(int argc, char *argv[]);
static VOID createServices(VOID);
static VOID connectToNicif(VOID);
//static VOID stdCmd(DSP_MSG *msg, LWORD strm); // this proto in evxio.ph

VOID stdReplies(DSP_MSG *msg);
VOID sendStdCmd(DSP_MSG *msg, LWORD strm);
static VOID userDlogHandler(DSP_MSG *msg);
static VOID fileHandler(DSP_MSG *msg);
static VOID processEnvIO(int head, int src);
static WORD envSourceToDevice(int io_source, int head);
static VOID dispatchMsg(int source, DSP_MSG *msg);
        int waitForMsg(VOID);
static VOID dispatchLoop(VOID);
LWORD iotypeToDflt(EV_IO_TYPE io_type); // found in evxio_cmds.cxx

const EV_IO_FLUSH DFLT_FLUSH = EV_IO_FLUSH_TEST;

// Broke down to small readable functions.
static BOOL checkClients(int source);
static BOOL checkEtool(int source);
static BOOL handleClientConnReq();

static VOID handleEtoolConnReq();
static VOID handleEvExecConnReq ();
static VOID handleDebugConnReq ();

static VOID handleDebugSock (int source);
static BOOL handleNicifSock (int source);
static VOID handleEvxOutput (int source);

static BOOL checkToRaiseDefaultDv (DSP_MSG *msg);

// FileIO related functions
void FilePrint(const char *prtrName);
void FileFlush(EV_IO_FLUSH which);
void FileClosePrinter(const char *printer, EV_IO_FLUSH which);
FILE *FileOpenPrinter(const char *printer, EV_IO_FLUSH which);
FILE *FileOpen(const char *filename);
static void printFile (char *fname, char *printer, BOOL delete_file);

extern void recordSelectFd(int size, const fd_set *fdset);


////////// Structs

typedef struct evflushstruct
{
    EV_IO_FLUSH flsh ;
}EVFlushOverlay;


////////// Global Vars:  
IPC_MSG   msgin, msgout;

//EVXIO_MSG evxio_msg;

SOCK_IPC  utlnicSock;

IO_DESC_PTR_ELEM io_desc_ptr_elem;// defined here for IO_DESC_LIST in io_desc.hxx

SOCK_IPC_PTR_ELEM sock_ipc_ptr_elem;// defined here for SOCK_LIST in evxio.hxx

IO_DESC_LIST clientList[MAX_HEAD_NUM+1];

EVX_pErrorClientList etoolList[MAX_HEAD_NUM+1]; //list of SOCK_IPC ptrs for error_tools

static SOCK_IPC  clientConnSock, evexecConnSock, debugConnSock, etoolConnSock, *debugSock;

static STS   static_sts;
static int   pollfds[MAX_HEAD_NUM][IO_ARRAY_SIZE];
static int   maxfd = 0;  // Value of the greatest descriptor, needed for select() call.

COUNT stdReplyExpected = 0,   // Reply expected from stdio pad.
             stdReplyObjNum = 0,     // Obj_num associated with reply. 
             stdReplyHeadNum = 0,    // Head_num associated with reply.
             stdReplySource = 0;     // Source associated with reply.
LWORD strm_saved = 0;

static char  testerName[MAX_PNAME];

extern int   debug_logStatus; // Flag to indicate if debug messages should be echoed to stdout.
extern FILE *logFP;
extern FILE *debugFP;   // Log file and Debug service.
static char *ltx_path = (char *) ltx_transform_path("/opt/ltx/ltx_os");


/////////////////////////////////////////////////////////////////////////////////////
/*-h- static VOID cleanup(int exitStatus, int dumpCore)
 *
 *   This function closes files and unpublishes sockets before the
 *   program terminates.
 *
 *   int exitStatus - Status to pass to the exit() call
 *   int dumpCore - Boolean indicating whether to call abort() in order to dump the core
 */
VOID cleanup_utlio(int exitStatus, int dumpCore, bool doExit)
    {
    if (!doExit)
        return;

    int i, ii;
    logStatus(fileAndDebug,
              "Cleanup function invoked.  Closing log file, unpublishing services.\n");
    clientConnSock.unpublish_service(testerName, eEvxio, static_sts);
    if(!static_sts.ok()) logStatus(fileAndDebug, "%s\n.", static_sts.msg());
    evexecConnSock.unpublish_service(testerName, eEvexecout, static_sts); 
    if(!static_sts.ok()) logStatus(fileAndDebug, "%s\n.", static_sts.msg());
    etoolConnSock.unpublish_service (testerName, eEvxioErrorTool, static_sts); 
    if(!static_sts.ok()) logStatus(fileAndDebug, "%s\n.", static_sts.msg());
    debugConnSock.unpublish_service (testerName, eEvxioDebug, static_sts);
    if(!static_sts.ok()) logStatus(fileAndDebug, "%s\n.", static_sts.msg());

    clientConnSock.close();
    evexecConnSock.close();
    etoolConnSock.close();
    debugConnSock.close();
    utlnicSock.close();

    // close all open evexec fds(pollfds)
    for (i=0;i<MAX_HEAD_NUM;i++)
        for (ii=0;ii<IO_ARRAY_SIZE;ii++)
            {
            if (pollfds[i][ii] > 0)
                close(pollfds[i][ii]);
            }

    // delete all routing table elements
    for (ii=0;ii<MAX_HEAD_NUM+1;ii++)
        {
        clientList[ii].clear();
        try { etoolList[ii].clear(); } catch (...) {}
    }
    

    if (logFP!=NULL)
        fclose(logFP);
    if (debugFP!=NULL)
        fclose(debugFP);

    if (dumpCore)
        abort();  // It seems Apollo generates signal 19 instead of 6 with this command.
    exit(exitStatus);
    }//END cleanup
/////////////////////////////////////////////////////////////////////////////////////
/*-h- static VOID getArgs(int argc, char *argv[])
 *
 *  Parse the command-line arguments for the tester name.
 */
static VOID getArgs(int argc, char *argv[])
    {
    for (argv++; --argc; argv++)
        {
        if (!strncmp(*argv, "-t", 2)) 
            {  
            strcpy(testerName, *(++argv));
            if(argc > 0) argc--;
            }
        else if (!strncmp(*argv, "-debug", strlen(*argv)))
            debug_logStatus=TRUE;
        else  // Unknown argument.
            {
            fprintf(stderr, "Unknown Argument: %s\n", *argv);
            fprintf(stderr, "\nUsage: utlio [-t(ester) testerName] [-debug]\n");
            fprintf(stderr, "\n '-tester' specifies a tester name, the default tester is '%s'.\n", testerName);
            fprintf(stderr, " '-debug' specifies that debug messages should be printed to stdout.\n");
            exit(1);
            }
        }
    }//END getArgs
/////////////////////////////////////////////////////////////////////////////////////
/*-h- static VOID createServices(VOID) 
 * 
 */
VOID createServices(VOID)
    {
    STS sts;
    
    clientConnSock.make_connect_sock(eEvxio, sts);   // Create server side for the service 'Evxio'
    if (!sts.ok())
        {
        logStatus(fileAndDebug, "Error making 'utlio' connect socket '%s'.\n", sts.msg());
        cleanup_utlio(1, FALSE, true); // Anticipate restart.
        }
    maxfd=LTX_MAX(maxfd,clientConnSock.sid());
    clientConnSock.publish_service(testerName, eEvxio, sts);
    if (!sts.ok())
        {
        logStatus(fileAndDebug, "Error publishing 'utlio' service '%s'\n.", sts.msg());
        cleanup_utlio(1, FALSE, true); // Anticipate restart.
        }
    listen(clientConnSock.sid(), 50); 
    logStatus(debugOnly,"clientConnSock: SID=%d.\n",clientConnSock.sid());
    //////////////////////////////////////////////////////////////////////////////////////////
    evexecConnSock.make_connect_sock(eEvexecout, sts);   // Create server side for the service 'Evexecout'
    if (!sts.ok())
        {
        logStatus(fileAndDebug, "Error making 'evexecout' connect socket '%s'.\n", sts.msg());
        cleanup_utlio(1, FALSE, true); // Anticipate restart.
        }
    maxfd=LTX_MAX(maxfd,evexecConnSock.sid());
    evexecConnSock.publish_service(testerName, eEvexecout, sts);
    if (!sts.ok())
        {
        logStatus(fileAndDebug, "Error publishing 'evexecout' service '%s'\n.", sts.msg());
        cleanup_utlio(1, FALSE, true); // Anticipate restart.
        }
    listen(evexecConnSock.sid(), 50); 
    logStatus(debugOnly,"evexecConnSock: SID=%d.\n",evexecConnSock.sid());
   //////////////////////////////////////////////////////////////////////////////////////////
     etoolConnSock.make_connect_sock(eEvxioErrorTool, sts);   // Create server side for the service 'Etool_2'
     if (!sts.ok())
         {
         logStatus(fileAndDebug, "Error making 'etool' connect socket '%s'.\n", sts.msg());
         cleanup_utlio(1, FALSE, true); // Anticipate restart.
         }
     maxfd=LTX_MAX(maxfd,etoolConnSock.sid());
     etoolConnSock.publish_service(testerName, eEvxioErrorTool, sts);
     if (!sts.ok())
         {
         logStatus(fileAndDebug, "Error publishing 'eEvxioErrorTool' service '%s'\n.", sts.msg());
         cleanup_utlio(1, FALSE, true); // Anticipate restart.
         }
     listen(etoolConnSock.sid(), 50); 
     logStatus(debugOnly,"etoolConnSock: SID=%d.\n",etoolConnSock.sid());

    //////////////////////////////////////////////////////////////////////////////////////////
    debugConnSock.make_connect_sock(eEvxioDebug, sts);   // Create server side for the service 'EvxioDebug'
    if (!sts.ok())
        {
        logStatus(fileAndDebug, "Error making 'debug' connect socket '%s'.\n", sts.msg());
        cleanup_utlio(1, FALSE, true); // Anticipate restart.
        }
    maxfd=LTX_MAX(maxfd,debugConnSock.sid());
    debugConnSock.publish_service(testerName, eEvxioDebug, sts); 
    if (!sts.ok())
        {
        logStatus(fileAndDebug, "Error publishing 'debug' service '%s'.\n", sts.msg());
        cleanup_utlio(1, FALSE, true); // Anticipate restart.
        }
    listen(debugConnSock.sid(), 50); 
    logStatus(debugOnly,"debugConnSock: SID=%d.\n",debugConnSock.sid());
    //////////////////////////////////////////////////////////////////////////////////////////
    return;
    }//END createServices
/////////////////////////////////////////////////////////////////////////////////////
/*-h- static VOID connectToNicif(VOID)
 *
 *  This function blocks until a connection is established
 *  with the utlnic.
 */
static VOID connectToNicif(VOID)
    {
    STS sts;
    
    do                     // Attempt to connect to utlnic.  Block until connection.
        {
        sts.clear();
        utlnicSock.setup(testerName, eEvxioNicif, sts);
        if (!sts.ok())
            {
            logStatus(fileAndDebug,"Error with nicif connection: %s. - will retry every 1 second.\n",sts.msg());
            sleep(1); //wait 1 second instead of 5, that's too long - yux 04/07/2003
            }
        else
            logStatus(fileAndDebug, "Opened socket to utlnic. SID=%d.\n",utlnicSock.sid());
        }
    while (!sts.ok());
    maxfd = LTX_MAX(maxfd, utlnicSock.sid());
    return;
    }//END connectToNicif
/////////////////////////////////////////////////////////////////////////////////////
/*-h- static VOID readMsg(SOCK_IPC *source, DSP_MSG *msg, STS *sts)
 *
 *  This function reads a DSP message from the source specified in
 *  the parameter 'source'.  It places the read message into the
 *  structure pointed to by '*msg'.  It also returns a status (STS) class in-
 *  dicating any errors during the read.
 */
static VOID readMsg(SOCK_IPC *source, DSP_MSG *msg, STS *sts)
    {
    sts->clear();
    msgin.get_msg(source, *msg, *sts);
    if (!sts->ok())
        logStatus(debugOnly, "Error in readMsg(utlio): %s\n",sts->msg());
    }//END readMsg
/////////////////////////////////////////////////////////////////////////////////////
/*-h- static VOID sendMsg(SOCK_IPC *dest, DSP_MSG *msg)
 *
 *  This function sends a DSP message to the destination specified in
 *  the parameter 'dest'.  The data sent is whatever is contained in
 *  the structure pointed to by '*msg'.  Errors in transmission are noted.
 */
static VOID sendMsg(SOCK_IPC *dest, DSP_MSG *msg)
    {
    STS sts;

    msgout.put_msg(dest, *msg, sts);
    if (!sts.ok())
        logStatus(debugOnly, "Error in put_msg.sendMsg.utlio: %s\n",sts.msg());
    }//END sendMsg


VOID  sendCmd(SOCK_IPC *dest_sock, WORD src, WORD dest, WORD cmd,
                     HEAD_SET_TYPE head, LWORD status)
    {
    STS sts;
    DSP_HDR dsp_hdr;
    
    dsp_hdr.status = status; 
    dsp_hdr.source = src; 
    dsp_hdr.dest   = dest; 
    dsp_hdr.cmd    = cmd; 
    dsp_hdr.head   = head;
    dsp_hdr.eoc    = YES;
    dsp_hdr.len    = 0; 

    msgout.write_msg (dest_sock, dsp_hdr, sts);
    msgout.close_write (sts);
    if (!sts.ok())
        logStatus(debugOnly, "Error in close_write.sendCmd.utlio: %s\n",sts.msg());
    }

/////////////////////////////////////////////////////////////////////////////////////
/*-h- static VOID stdReplies(DSP_MSG *msg)
 *
 *  Checks to see that a received reply was actually expected.
 *  If so, it echoes that reply to all connected clients
 *  registered for STDOUT and OCSOUT(since STDIN and OCSIN were merged).
 */
VOID stdReplies(DSP_MSG *msg)
    {
    TEXT string[256];
    DSP_MSG echo;
    IO_WRITE_T *iow;

    //init
    //memset(&echo, 0, sizeof(DSP_MSG));

    if (stdReplyExpected)
        {
        if (stdReplyExpected != msg->cmd)
            {
            sprintf(string, "Expected reply: %s (std_replies)",dsp_cmd_text(msg->cmd));
            badCmd (msg, string);
            cleanup_utlio(1, FALSE, true); 
            } 
        else
            {
            msg->source = stdReplyObjNum;

            sendMsg(&utlnicSock, msg);
            
            stdReplyExpected=0;
            stdReplyObjNum=0;
            
            // This code echoes replies to IO_READ commands to everybody
            // including the source. We will force the echoed reply to be one
            // buffer or less, and ensure that it is NULL terminated.

            echo.source = msg->source;
            echo.cmd = IO_WRITE;//IO_REPLY_STDIN;
            echo.head = msg->head;
            echo.status = DSP_OK;
            echo.eoc = YES;          // Forcing only one buffer here.
            
            iow = (IO_WRITE_T *)echo.data;
            iow->seek = 0;

            if (msg->len >= (MAX_MBUF - sizeof(IO_WRITE_HDR)))
                echo.len = MAX_MBUF - sizeof(IO_WRITE_HDR) - 1;
            else
                echo.len = msg->len;

            strncpy((char *)iow->data, (char *)msg->data, echo.len);
            iow->data[echo.len] = '\0';   // Null terminate guarantee.
            echo.len += sizeof(IO_WRITE_HDR);
            
            echo.dest = DEV_STDOUT;

            sendStdCmd(&echo, STDOUT);
            
            echo.dest = DEV_OCSOUT;

            sendStdCmd(&echo, OCSOUT);

            // echo reply to uxi clients
            StreamPublisherImpl::instance()->publishResponse((const char*)iow->data);
            }
        }
    
    else 
        badCmd(msg, "Note - trashing reply");
    }//END stdReplies
/////////////////////////////////////////////////////////////////////////////////////
/*-h- static VOID stdCmd(DSP_MSG *msg, LWORD strm) 
 * 
 *       *msg - message passed from dispatch
 *       strm - the stream to test for
 * 
 *  This function determines if we are trying to send to a busy
 *  device.  If not, it sets a flag expecting a reply, if necessary,
 *  and then calls sendStdCmd.
 */
VOID stdCmd(DSP_MSG *msg, LWORD strm)
    {
    if (reply_needed(msg->cmd))  // If reply needed.
        {
        if (!stdReplyExpected)
            {
            stdReplyExpected=(msg->cmd)+1;
            stdReplyObjNum=msg->dest;
            stdReplyHeadNum = msg->head;
            stdReplySource = msg->source;
            strm_saved = strm;
            }
        else   // Return pending.
            {
            badCmd(msg, "Error: trying to send to busy device.");
            cleanup_utlio(1, FALSE, true); 
            }
        }
    sendStdCmd(msg, strm);
    }//END stdCmd

// limit the number of times we hammer the io error per run
bool ioerror_handled = false;
std::mutex write_io_err_mutex;

// Check errno (remember to set to 0 before calls that set it prior to this)
// for issues and send error to ErrorTool if there was an error other 
// than EAGAIN, EWOULDBLOCK, EINTR
void checkWriteError(char* filename, int headNum)
{
    auto cached_errno = errno; // in case other functions added update errno
    bool local_io_error = false;
    {
        std::lock_guard<std::mutex> guard(write_io_err_mutex);

        if (!ioerror_handled 
            && cached_errno > 0
            && cached_errno != EINTR
            && cached_errno != EAGAIN 
            && cached_errno != EWOULDBLOCK)
        {
            ioerror_handled = true;
            local_io_error = true;
        }
    }
    if (local_io_error)
    {
        TEXT serr[1000] = "";
        sprintf(serr, "Error writing %s: %s\n", filename, strerror(cached_errno));
        // halt_robot_on_ioerror removed from U2023 and will always be true
        {
            TestheadConnection testheadConnection(testerName, 1);
            ProgramControl programControl(testheadConnection);
            // suspend robot from more testing
            programControl.faprocInvoke("suspend");
        }
        // // Assemble the message to send
        DSP_MSG the_buf;
        format_dsp_hdr((DSP_HDR *) &the_buf, DEV_DSPIF, DEV_ERROR_TOOL, MTP_ERROR, headNum, STS_OK);

        the_buf.eoc = TRUE;  // Important: must set EOC
        memset(&the_buf.data, 0, sizeof(the_buf.data));
        the_buf.data[0] = 4; // mtype MUST stay 4 or it won't pop ErrorTool (see /vobs/ltx_mtp/mtplib/error_msg_support.h)
        // buttons on errors higher than WARNING are just nuisances and don't halt program
        the_buf.data[4] = 2; // (see /vobs/src/include/UTLErrorHandlerEnum.hxx) 2 for WARNING; 
        // tool name at index 8...not really used?
        memcpy(&the_buf.data[8], "Datalog", 7);
        time_t t = time(NULL);
        std::string timeStr = asctime(localtime(&t));
        if (!timeStr.empty())
            memcpy(&the_buf.data[40], timeStr.c_str(), 25);
        the_buf.data[104] = 1; // SCCS size (terminating char only)
        // Line no, not really used
        the_buf.data[108] = 0xFF;
        the_buf.data[109] = 0xFF;
        the_buf.data[110] = 0xFF;
        the_buf.data[111] = 0xFF;
        size_t maxCopy = strlen(serr);
        if (maxCopy+112+1 >= sizeof(the_buf.data))
            maxCopy = sizeof(the_buf.data) - 2; // leave room for term char and SCCS term
        the_buf.data[100] = maxCopy+1; // include null char
        memcpy(&the_buf.data[112], serr, maxCopy);
        the_buf.len = 112+maxCopy+2; // 112 is start + maxCopy + 1 term + 1 SCCS term
        // Send the Error to ErrorTool
        dispatchMsg(DEV_DSPIF, &the_buf);
    }
}
/////////////////////////////////////////////////////////////////////////////////////
/*-h-  VOID sendStdCmd(DSP_MSG *msg, LWORD strm) 
 * 
 *       *msg - message passed from dispatch
 *       strm - the stream to test for
 * 
 *  This function sends the DSP message passed to it to the appropriate clients.
 *  It then waits for any continuations from the nicif (if there are any) and sends them too.
 *
 *  The clients registered as NOHEAD will always see each DSP message. 
 *  that have requested the stream.
 *  A DSP message to a specific head will be sent to each client on that head
 *  that has requested the stream.
 */
VOID sendStdCmd(DSP_MSG *msg, LWORD strm)
    {
    BOOL msgSent = FALSE;

    if (strm == STDIN)
        msgSent = StreamPublisherImpl::instance()->publish("", true, strm);
    else
    {
        std::string message((char *)msg->data + sizeof(IO_WRITE_HDR), msg->len - sizeof(IO_WRITE_HDR));
        msgSent = StreamPublisherImpl::instance()->publish(message, false, strm);
    }

    //    DSP_MSG outMsg;
    HEAD_ID_TYPE headNum=0;
    fd_set fdvar;
    int j=0,nitems;
    LCOUNT nbytes;
    BYTE *buf;
    IO_WRITE_T *iow;

    if (!Is_Legal_Head_Set(msg->head))
        {
        badCmd(msg, "Bad head set.");
        cleanup_utlio(1, FALSE, true);
        }

    while (1)
        { // while (1)
        //go through the NO_HEAD registered clients
        for (j=0;j<clientList[NO_HEAD].len();j++)
            {
            if (clientList[NO_HEAD][j]->GetStrmList() & strm)
                {
                
                if (strm == STDOUT)
                    { // STDOUT
                    //                    IO_WRITE_T *iow_new;
                    //                    iow_new = (IO_WRITE_T *)msg->data;
                    //                    BYTE dumppp[38];
                    //
                    //
                    //
                    //                    strncpy(dumppp,(char*)iow_new->data,38);
                    /*
                    LCOUNT dump_lc;
                    if (data)
                        *data_buf = *(BYTE *) data;
                    else
                        {
                        msgin.read_data (&dump_lc, sizeof(LCOUNT));
                        msgin.read_data (data_buf, msg->len - sizeof(LCOUNT));
                        }
                    
                    // Special string to bring up default dataviewer -- LTXun17353
                    //                    if (strstr(dumppp, "SpecialStringToRaiseDefaultDataviewer") == dumppp)
                    if (strstr(data_buf, "SpecialStringToRaiseDefaultDataviewer") != NULL)
                    */
                    if (  checkToRaiseDefaultDv(msg) )
                        {
                        if ( (msg->cmd == IO_WRITE) &&
                             (clientList[NO_HEAD][j]->GetSid()) &&
                             (clientList[NO_HEAD][j]->GetType() ==  EV_IO_TYPE_DATAVIEWER))
                            {
                            msgSent = TRUE;
                            //                            sendMsg(clientList[NO_HEAD][j]->SockPtr(), msg);
                            sendMsg(clientList[NO_HEAD][j]->SockPtr(), msg);
                            
                            if ( (stdReplyExpected) && (clientList[headNum][j]->GetStrmList() & strm_saved) )
                                // IO_WRITE will end stdin in dataviewer.
                                {
                                //                                format_dsp_hdr((DSP_HDR *)&outMsg, DEV_EVXIO, stdReplySource, stdReplyExpected, stdReplyHeadNum, DSP_NO_STDIN);
                                //                                sendMsg(&utlnicSock, &outMsg); // notify the sender and save it from a hang.
                                sendCmd(&utlnicSock, DEV_EVXIO, stdReplySource, stdReplyExpected, stdReplyHeadNum, DSP_NO_STDIN);
                                stdReplyExpected = 0;
                                }
                            }
                        continue;
                        }
                    }
                    
                if (clientList[NO_HEAD][j]->GetSid())
                    {
                    msgSent = TRUE;
                    //                    sendMsg(clientList[NO_HEAD][j]->SockPtr(), msg);
                    sendMsg(clientList[NO_HEAD][j]->SockPtr(), msg);

                    if ( (stdReplyExpected) && (msg->cmd == IO_WRITE) &&
                         (clientList[NO_HEAD][j]->GetType() == EV_IO_TYPE_DATAVIEWER) &&
                         (clientList[NO_HEAD][j]->GetStrmList() & strm_saved) )
                        // IO_WRITE will end stdin in dataviewer.
                        {
                        //VOID format_dsp_hdr(DSP_HDR *dsp_hdr, WORD src, WORD dest, WORD cmd, HEAD_SET_TYPE head, LWORD status)
                        
                        //                        format_dsp_hdr((DSP_HDR *)&outMsg, DEV_EVXIO, stdReplySource, stdReplyExpected, stdReplyHeadNum, DSP_NO_STDIN);
                        //                        sendMsg(&utlnicSock, &outMsg); // notify the sender and save it from a hang.
                        sendCmd(&utlnicSock, DEV_EVXIO, stdReplySource, stdReplyExpected, stdReplyHeadNum, DSP_NO_STDIN);
                        stdReplyExpected = 0;
                        }
                    }//write to clients' socket
                else
                    {
                    logStatus(fileAndDebug, "Unconfigured client. Deleting table entry.\n");
                    clientList[NO_HEAD].del(j);
                    }//client is hosed, kill it???
                }
            }

        //go through the specified head set for registered clients
        while ((headNum=next_head(msg->head, headNum))!=NO_HEAD)
            { //while
            for (j=0;j<clientList[headNum].len();j++)
                {
                if (clientList[headNum][j]->GetStrmList() & strm)
                    {
                    if (strm == STDOUT)
                        {
                        //                        IO_WRITE_T *iow_new;
                        //                        iow_new = (IO_WRITE_T *)msg->data;
                        //                        BYTE dumppp[38];
                        //
                        //                        strncpy(dumppp,(char*)iow_new->data,38);
                        /*                        LCOUNT dump_lc;
                        if (data)
                            *data_buf = *(BYTE *)data;
                        else
                            {
                            msgin.read_data (&dump_lc, sizeof (LCOUNT));
                            msgin.read_data (data_buf, msg->len - sizeof(LCOUNT));
                            }

                        // Special string to bring up default dataviewer -- LTXun17353
                        if (strstr(data_buf, "SpecialStringToRaiseDefaultDataviewer") != NULL)
                        */
                        if (  checkToRaiseDefaultDv(msg) )
                            {
                            if ( (msg->cmd == IO_WRITE) &&
                                 (clientList[headNum][j]->GetSid()) &&
                                 (clientList[headNum][j]->GetType() ==  EV_IO_TYPE_DATAVIEWER))
                                {
                                msgSent = TRUE;
                                //                                sendMsg(clientList[headNum][j]->SockPtr(), msg);
                                sendMsg(clientList[headNum][j]->SockPtr(), msg);
                                
                                if ( (stdReplyExpected) && (clientList[headNum][j]->GetStrmList() & strm_saved) )
                                    // IO_WRITE will end stdin in dataviewer.
                                    {
                                    //                                    format_dsp_hdr((DSP_HDR *)&outMsg, DEV_EVXIO, stdReplySource, stdReplyExpected, stdReplyHeadNum, DSP_NO_STDIN);
                                    //                                    sendMsg(&utlnicSock, &outMsg); // notify the sender and save it from a hang.
                                    sendCmd(&utlnicSock, DEV_EVXIO, stdReplySource, stdReplyExpected, stdReplyHeadNum, DSP_NO_STDIN);
                                    stdReplyExpected = 0;
                                    }
                                }
                            continue;
                            }
                        }
                    if (clientList[headNum][j]->GetSid())//write to the clients' socket
                        {
                        msgSent = TRUE;
                        //                        sendMsg(clientList[headNum][j]->SockPtr(), msg);
                        sendMsg(clientList[headNum][j]->SockPtr(), msg);

                        if ( (stdReplyExpected) && (msg->cmd == IO_WRITE) &&
                             (clientList[headNum][j]->GetType() == EV_IO_TYPE_DATAVIEWER) &&
                             (clientList[headNum][j]->GetStrmList() & strm_saved) )
                            // IO_WRITE will end stdin in dataviewer.
                            {
                            //VOID format_dsp_hdr(DSP_HDR *dsp_hdr, WORD src, WORD dest, WORD cmd,
                            //                           HEAD_SET_TYPE head, LWORD status)
                            
                            //                            format_dsp_hdr((DSP_HDR *)&outMsg, DEV_EVXIO, stdReplySource, stdReplyExpected, stdReplyHeadNum, DSP_NO_STDIN);
                            //                            sendMsg(&utlnicSock, &outMsg); // notify the sender and save it from a hang.
                            sendCmd(&utlnicSock, DEV_EVXIO, stdReplySource, stdReplyExpected, stdReplyHeadNum, DSP_NO_STDIN);
                            stdReplyExpected = 0;
                            }
                        }
                    else if (clientList[headNum][j]->Fptr() != NULL)//write to the file
                        {
                        if ( msg->cmd == IO_WRITE)
                            {
                            iow = (IO_WRITE_T *)msg->data;
                            nbytes = msg->len - sizeof(LCOUNT);
                            errno = 0;
                            nitems = fwrite(iow->data,1,nbytes,clientList[headNum][j]->Fptr());
                            checkWriteError(clientList[headNum][j]->GetName(), headNum);
                            }
                        else if ( msg->cmd != IO_READ)
                            {
                            buf = msg->data;
                            errno = 0;
                            nitems = fwrite(buf,1,msg->len,clientList[headNum][j]->Fptr());
                            checkWriteError(clientList[headNum][j]->GetName(), headNum);
                            }
                        else
                            logStatus(fileAndDebug,
                                      "Error: This client can not reply.\n");
                        
                        if (nitems)
                            {
                            logStatus(debugOnly, "WROTE:%d items\n", nitems);
                            errno = 0;
                            fflush(clientList[headNum][j]->Fptr());
                            checkWriteError(clientList[headNum][j]->GetName(), headNum);
                            }
                        else
                            logStatus(fileAndDebug, "Error: Nothing written to the file.\n");
                        }
                    else //client is hosed, kill it???
                        {
                        logStatus(debugOnly,
                                  "Unconfigured client. Nothing sent to client[%d]\n",j);
                        //clientList[headNum].del(j);
                        }
                    }
                }
            }

        //continuations will only come from the nicif socket
        if (msg->eoc)
            {
            break;    // Exit loop if no more continuations.
            }

        //fprintf (stderr, "$$$$$$$$ NEXT ONE\n");
        
        FD_ZERO(&fdvar);
        FD_SET(utlnicSock.sid(),&fdvar);
        
        recordSelectFd(utlnicSock.sid()+1, &fdvar);
        select(utlnicSock.sid()+1, &fdvar, (fd_set *)0, (fd_set *)0, NULL);

        if (FD_ISSET(utlnicSock.sid(),&fdvar))
            {
            readMsg(&utlnicSock, msg, &static_sts);
            if (!static_sts.ok()) 
                {
                static_sts.clear();
                logStatus(fileAndDebug, "Error reading continuation from utlnic.\n");
                }
            if (msg->cmd!=CMD_DATA)
                {
                badCmd(msg, "Non-data command in continuation.");
                cleanup_utlio(1, FALSE, true);
                }
            }
        }
    
    if (stdReplyExpected && !msgSent)
        {
        //        format_dsp_hdr((DSP_HDR *)&outMsg, DEV_EVXIO, msg->source, stdReplyExpected, msg->head, DSP_NO_STDIN); 
        //        sendMsg(&utlnicSock, &outMsg);
        sendCmd(&utlnicSock, DEV_EVXIO, msg->source, stdReplyExpected, msg->head, DSP_NO_STDIN); 
        stdReplyExpected=0;
        stdReplyObjNum=0;
        }
    }//END sendStdCmd
/////////////////////////////////////////////////////////////////////////////////////
/*-h- static VOID userDlogHandler(DSP_MSG *msg) 
 * 
 *    decodes the user dlog stream from the "(IO_WRITE_T *)msg->data->seek"
 *    to send to sendStdCmd since each individual user dlog stream does
 *    NOT have its own DEV_??? destination defined in dsp_msg.h.
 */
static VOID userDlogHandler(DSP_MSG *msg)
    {
    LWORD strm;
    IO_WRITE_T *iow;

    iow = (IO_WRITE_T *)msg->data;
    strm = iow->seek;
    
    logStatus(debugOnly, "User dlog number %#x.\n",strm);
    iow->seek = 0;

    sendStdCmd(msg,strm);
    }//END userDlogHandler

/////////////////////////////////////////////////////////////////////////////////////
/*-h- static VOID fileHandler(DSP_MSG *msg) 
 * 
 *       *msg -
 * 
 */
static VOID fileHandler(DSP_MSG *msg)
    {
    WORD j, hd = 0;
    EVFlushOverlay *flush;

    if (msg->head)
        hd = msg->head - 1;

    flush = (EVFlushOverlay *)msg->data;
    logStatus(debugOnly,"flush enum = %d\n", flush->flsh);
    switch(msg->cmd)
        {
        case FILEIO_FLUSH:
            FileFlush(flush->flsh);
            break;
        case FILEIO_PRINT:
            //a summary event has happened so print all files for printer
            //clients that get the summary stream for this head
            for (j=0;j<clientList[msg->head].len();j++)
                {
                if ( (clientList[msg->head][j]->GetType() == EV_IO_TYPE_PRINTER) &&
                     (clientList[msg->head][j]->GetStrmList() & SUM) )
                    {
                    FilePrint(clientList[msg->head][j]->GetName());
                    }
                }
            break;
        default:
            break;
        }
    }//END fileHandler


/////////////////////////////////////////////////////////////////////////////////////
/*-h- static VOID StuffEvxaErrorDspMsg(DSP_MSG &evxa_msg, const DSP_MSG &orig_msg)
 *
 *  takes contents of msgrec and stuffs evx_err_msgrec for evxa clients.
 *  puts evx_err_msgrec back into a DSP_MSG.
 *  Only the data part of the DSP_MSG is different betwenn the orig and evxa msg.
 */
static void StuffEvxaErrorDspMsg(const DSP_MSG &orig_msg, DSP_MSG &evxa_msg)
{
    EVX_ErrorInterchange::instance()->InterchangeMsgRec(orig_msg, evxa_msg);

}


/////////////////////////////////////////////////////////////////////////////////////
/*-h- static VOID dispatch(DSP_MSG *msg)
 *
 *  Routes incoming commands by destination.
 *  Passes corresponding stream to test against clients' list
 *  Do all need to go to stdCmd or just DEV_STDIN?
 */
static VOID dispatchMsg(int source, DSP_MSG *msg)
    {
    switch (msg->dest)
        {
        case DEV_EVXIO:
            //now utlio will get a reset message on reset (software reset), it's processed inside utlioCommands
            evxioCommands(msg);
            break;
        case DEV_OCSOUT:            
            stdCmd(msg,OCSOUT);
            break;
        case DEV_STDIN:            
            destTmp = msg->source;
            stdCmd(msg,STDIN);
            break;
        case DEV_STDOUT:
            stdCmd(msg,STDOUT);
            break;
        case DEV_STDHDR:
            stdCmd(msg,STDHDR);
            break;
        case DEV_BOOTUP_MSG:
            stdCmd(msg,BOOTUP_MSG);
            break;
        case DEV_DLIST:
            stdCmd(msg,DLIST);
            break;
        case DEV_STDERR:
            stdCmd(msg,STDERR);
            break;
        case DEV_SUM:
            stdCmd(msg,SUM);
            break;
        case DEV_WMAP:
            stdCmd(msg,WMAP);
            break;
        case DEV_CHRTZ:
            stdCmd(msg,CHRTZ);
            break;
        case DEV_EXTVALIDATION:
            stdCmd(msg,EXTVALIDATION);
            break;
        case DEV_HWT:
            stdCmd(msg,HWT);
            break;
        case DEV_EV_DLOG:
            stdCmd(msg,EV_DLOG);
            break;
        case DEV_DLUSER:
            userDlogHandler(msg);
            break;
        case DEV_FILE_1:
        case DEV_FILE_2:
            fileHandler(msg);
            break;
        case DEV_ERROR_TOOL:
        {
            destTmp = msg->source;

            unsigned int i;
            fd_set fdvar;
            DSP_MSG evxa_msg;
        StuffEvxaErrorDspMsg(*msg, evxa_msg);
            for (i=0;i<etoolList[msg->head].size();i++)
                {
                if (etoolList[msg->head][i]->sid() != source)
            {
            if (etoolList[msg->head][i]->IsInternalConnection()) 
            sendMsg(etoolList[msg->head][i]->GetSock(),msg);
            else
            sendMsg(etoolList[msg->head][i]->GetSock(),&evxa_msg);
            }
                }
            while (!msg->eoc)
                {
                // handle continuations
                 FD_ZERO(&fdvar);
                 FD_SET(utlnicSock.sid(), &fdvar);
                 select(utlnicSock.sid()+1, &fdvar, (fd_set *)0, (fd_set *)0, NULL);
                 if (FD_ISSET(utlnicSock.sid(), &fdvar))
                     {
                     readMsg(&utlnicSock, msg, &static_sts);
                     if (!static_sts.ok()) 
                         {
                         static_sts.clear();
                         logStatus(fileAndDebug, "Error reading continuation from utlnic.\n");
                         }
                     if (msg->cmd != CMD_DATA)
                         {
                         badCmd(msg, "Non-data command in continuation.");
                         cleanup_utlio(1, FALSE, true);
                         }
                     }
         // for continuation the IPC_MSG data is just teh error message, no msgrec.
         // StuffEvxaErrorDspMsg(*msg, evxa_msg);
         for (i = 0; i < etoolList[msg->head].size(); i++)
                     {
                     if (etoolList[msg->head][i]->sid() != source)
                 {
                 sendMsg(etoolList[msg->head][i]->GetSock(), msg);
             }
                     }
                }

            evx_err_msgrec *msgrec = (evx_err_msgrec *)&evxa_msg.data;
            if (msgrec->err_msg_len > 0)
            {
                std::string error_msg(msgrec->error_msg, msgrec->err_msg_len-1);
                ErrorPublisherImpl::instance()->publish(msgrec->severity, error_msg.c_str());
            }
        }
            break;
        default:
            badCmd(msg, "Unknown destination in command.");
            cleanup_utlio(1, FALSE, true);
            break;
        }
}//END dispatch

/////////////////////////////////////////////////////////////////////////////////////
/*-h- static VOID dispatchErrorResponseMsg(DSP_MSG *msg)
 *
 *  Routes incoming error response to error clients.
 */
static VOID dispatchErrorResponseMsg(int source, DSP_MSG *int_msg, DSP_MSG *ext_msg)
{
    switch (int_msg->dest)
    {
        case DEV_ERROR_TOOL:
        {
            unsigned int i;
            fd_set fdvar;
            for (i=0;i<etoolList[int_msg->head].size();i++)
            {
                if (etoolList[int_msg->head][i]->sid() != source)
                {
                    SOCK_IPC *socket = etoolList[int_msg->head][i]->GetSock();
                    LockFd lock(socket);
                    if (etoolList[int_msg->head][i]->IsInternalConnection()) 
                        sendMsg(socket,int_msg);
                    else
                        sendMsg(socket,ext_msg);
                }	
            }
        }
        break;
        default:
            badCmd(int_msg, "Unknown destination in command.");
            cleanup_utlio(1, FALSE, true);
            break;
    }
}//END dispatchErrorResponseMsg



/////////////////////////////////////////////////////////////////////////////////////
/*-h- static VOID processEnvIO(int head, int aa) 
 * 
 *       aa - enVision EV_IO_SOURCE(data stream)
 *
 *    reads the enVision output stream into a dsp_msg.
 *    sends dsp_msg to dispatch() for routing to clients
 */
static VOID processEnvIO(int head, int src)
    {
    int size = 0;
    DSP_MSG        msg;
    IO_WRITE_T     *iow;
    EVFlushOverlay *flsh;

    //init msg to all 0
    //memset(&msg, 0, sizeof(DSP_MSG));
    
    msg.source = DEV_EVXIO;          
    msg.head   = (WORD)(head ? 2 : 1);//envision returns head 0->1,1->2          
    msg.eoc    = YES;       // Forcing only one buffer here.
    iow = (IO_WRITE_T *)msg.data;
        
    if ((msg.dest = envSourceToDevice(src,head)) > 0 )
        {
    if (msg.dest == DEV_FILE_1 || msg.dest == DEV_FILE_2)
            {
        // flush the printer file(s).
            msg.cmd  = FILEIO_FLUSH;
            flsh     = (EVFlushOverlay *)msg.data;
            // fill msg.data with the flush enum
            if ((msg.len = read(pollfds[head][src],(EV_IO_FLUSH *)&(flsh->flsh), sizeof(EV_IO_FLUSH))) > 0)
                {
                msg.status = STS_OK;
                if (flsh->flsh == EV_IO_FLUSH_SUMMARY)
                    msg.cmd = FILEIO_PRINT;

                }
            else if (msg.len == 0)
                {
                // if its empty, close it up, when evtc close those socket connection for each session unload,
                //it will send 0 length data, so we need to check that
                logStatus(fileAndDebug, "evtc I/O %d closed!\n", src);
                close(pollfds[head][src]);
                pollfds[head][src] = -1;
                return;            
                }
            else                
                {
                // why do we still find activity in select after an unload?
                msg.len    = sizeof(EV_IO_FLUSH);
                msg.status = STS_SOCK_EOF;
                flsh->flsh = EV_IO_FLUSH_BEGIN;
                badCmd(&msg, "Bad read of enVision io, closing fd.\n");
                close(pollfds[head][src]);
                pollfds[head][src] = -1;
                //return;
                }
            }
        else
            {
            msg.cmd = IO_WRITE;            
        if (msg.dest == DEV_DLUSER)//if this is a user-defined dlog stream                
            //encode the stream flag in iow->seek for userDlogHandler().            
                iow->seek=(DLUSER0 >> (src - IO_D0));            
            else                
                iow->seek=0;
            
//             if ((msg.len = read(pollfds[head][src], iow->data, MAX_MBUF - sizeof(IO_WRITE_HDR) - 1)) > 0)                
//                 //MAX_MBUF-5 because iow->seek is an LCOUNT(4 bytes) and the '\0'(1 byte)
//                 {                
//                 iow->data[msg.len++] = '\0';   // Null terminate guarantee.               
            //            if ((msg.len = read(pollfds[head][src], iow->data, MAX_MBUF - sizeof(IO_WRITE_HDR))) > 0)
            if ((msg.len = read(pollfds[head][src], iow->data, MAX_MBUF - sizeof(IO_WRITE_HDR))) > 0)
                //MAX_MBUF-4 because iow->seek is an LCOUNT(4 bytes)
                {                
                // this is causing stdf dlog failures iow->data[msg.len++] = '\0';// Null terminate guarantee.               
                msg.len  += sizeof(IO_WRITE_HDR);                
                msg.status   = STS_OK;                
                }
            else if (msg.len == 0)
                {
                // if its empty, close it up, when evtc close those socket connection for each session unload,
                //it will send 0 length data, so we need to check that
                logStatus(fileAndDebug, "evtc I/O %d closed!\n", src);
                close(pollfds[head][src]);
                pollfds[head][src] = -1;
                return;            
                }
            else                
                {               
                // why do we still find activity in select after an unload?
                msg.len           = 0;                
                msg.status        = STS_SOCK_EOF;
                msg.data[msg.len] = '\0';
                badCmd(&msg, "Bad read of enVision io, closing fd.\n");
                close(pollfds[head][src]);
                pollfds[head][src] = -1;
                return;
                }
            }
        }
    
    else
        {
        // enVision used this to rebuild ev_exec_out's routing table
    logStatus(fileAndDebug, "IO_UPDATE from evtc.\n");
        msg.cmd = IO_WRITE;
        msg.dest = DEV_STDOUT;
        iow->seek=0;
        // try to read any data
        //        if ((msg.len = read(pollfds[head][src],iow->data,MAX_MBUF - sizeof(IO_WRITE_HDR) - 1)) > 0)
        if ((msg.len = read(pollfds[head][src],iow->data,MAX_MBUF - sizeof(IO_WRITE_HDR) - 1)) > 0)
            {
            iow->data[msg.len++] = '\0';   // Null terminate guarantee.
            msg.len += sizeof(IO_WRITE_HDR);                
            msg.status   = STS_OK;                
            }            
        else if (msg.len == 0)
            {
            // if its empty, close it up, when evtc close those socket connection for each session unload,
            //it will send 0 length data, so we need to check that
            logStatus(fileAndDebug, "evtc I/O %d closed!\n", src);
            close(pollfds[head][src]);
            pollfds[head][src] = -1;
            return;            
            }
        else //error
            // why do we still find activity in select after an unload?
            {
            msg.len           = 0;                
            msg.status        = STS_SOCK_EOF;
            msg.data[msg.len] = '\0';
            badCmd(&msg, "Bad read on IO_UPDATE.\n");
            close(pollfds[head][src]);
            pollfds[head][src] = -1;
            return;
            }
        }

    dispatchMsg(src, &msg);
    }//END processEnvIO
/////////////////////////////////////////////////////////////////////////////////////
/*-h- static WORD sourceToDevice ( EVX_IO_SOURCE io_source ) 
 * 
 *       io_source - enVision EVX_IO_SOURCE("data stream") enum
 * 
 */
static WORD envSourceToDevice(int io_source, int head)
    {
    switch ((IO_SOURCE)io_source)
        {
        case IO_UPDATE:   return (0);
            
        case IO_FLUSH:    return ((head ? DEV_FILE_2 : DEV_FILE_1));
        
        case IO_TMSTDOUT: return (DEV_STDOUT);   // Test Method stdout
        case IO_TMSTDERR: return (DEV_STDERR);   // Test Method stderr
        case IO_SUM:      return (DEV_SUM);      // Summary
        case IO_WMAP:     return (DEV_WMAP);     // Wafer Map
        case IO_CHAR:     return (DEV_CHRTZ);    // Characterization
      case IO_EXTVALIDATION: return (DEV_EXTVALIDATION); // ExtendedValidation
        case IO_HWT:      return (DEV_HWT);      // Hardware Tool
        case IO_DD:       return (DEV_EV_DLOG);  // Default enVision datalog
            
        case IO_D0:
        default:          return (DEV_DLUSER);   // User datalog function
        }
    }//END sourceToDevice
/////////////////////////////////////////////////////////////////////////////////////
/*-h- int waitForMsg(VOID) 
 * 
 * 
 */
int waitForMsg(VOID)
    {
    fd_set fdvar;
    static int last_j=0;  // need to preserve curr last_j value between proc calls
    int j=0,k=0;
    unsigned int l=0;

    // LTXun25347 - Give preference to the pollfds which send the dlog data
    // If those sockets are ready to read, read them first before handling any
    // commands that may close the sockets before we manage to read everything.
    struct timeval waitTime;
    waitTime.tv_sec = 0;
    waitTime.tv_usec = 0;
    FD_ZERO(&fdvar);
    // all the envision sources            
    for (l=0; l<MAX_HEAD_NUM; l++)
        {
        for (k=0; k<IO_ARRAY_SIZE; k++)
            {
            if (pollfds[l][k] != -1)
                {
        FD_SET(pollfds[l][k],&fdvar);
                maxfd=LTX_MAX(maxfd,pollfds[l][k]);
                }
            }
        }

    recordSelectFd(maxfd+1, &fdvar);
    if ( select(maxfd+1, &fdvar, (fd_set *)0, (fd_set *)0, &waitTime)) 
        {
        // Find next active socket.
        for (j = LOOP_INCR(last_j, maxfd); j != last_j; j = LOOP_INCR(j, maxfd))
            {
            if (FD_ISSET(j,&fdvar))
                break;
            }

        last_j = j;
        return(j);
        
        }
    
    // If ev_exec wasn't ready to read continue as before

    // all the connection sockets
    FD_ZERO(&fdvar);
    FD_SET(clientConnSock.sid(), &fdvar);
    FD_SET(evexecConnSock.sid(), &fdvar);
    FD_SET(etoolConnSock.sid(), &fdvar);
    FD_SET(debugConnSock.sid(),&fdvar);
    FD_SET(utlnicSock.sid(),&fdvar);
    // all the clients
    for (k=0;k<=MAX_HEAD_NUM;k++)  // For each head list.
        {
        for (j=0;j<clientList[k].len();j++)  // For each connection in a head list.
            {
            if (clientList[k][j]->GetSid())
                {
                FD_SET(clientList[k][j]->GetSid(),&fdvar);   // Load the FD into the set.
                maxfd=LTX_MAX(maxfd,clientList[k][j]->GetSid());
                }
            }
        }
    // all the envision sources            
    for (l=0; l<MAX_HEAD_NUM; l++)
        {
        for (k=0; k<IO_ARRAY_SIZE; k++)
            {
            if (pollfds[l][k] != -1)
                {
        FD_SET(pollfds[l][k],&fdvar);
                maxfd=LTX_MAX(maxfd,pollfds[l][k]);
                }
            }
        }
    // all errortools
    for (k=0; k<MAX_HEAD_NUM+1; k++)
        {
        for (l=0; l<etoolList[k].size(); l++)
            {
            FD_SET(etoolList[k][l]->sid(),&fdvar);   // Load the FD into the set.
            maxfd=LTX_MAX(maxfd,etoolList[k][l]->sid());
            }
        }
    
    // the debug service
    if (debugFP)
        {
        FD_SET(debugSock->sid(), &fdvar);
        maxfd=LTX_MAX(maxfd, debugSock->sid());
        }
        
    recordSelectFd(maxfd+1, &fdvar);
    select(maxfd+1, &fdvar, (fd_set *)0, (fd_set *)0, NULL);  // Wait here.

    // Find next active socket.
    for (j = LOOP_INCR(last_j, maxfd); j != last_j; j = LOOP_INCR(j, maxfd))
        {
        if (FD_ISSET(j,&fdvar))
            break;
        }

    last_j = j;

    return(j);
    }

/////////////////////////////////////////////////////////////////////////////////////
/*-h- VOID dispatchLoop(VOID) 
 * 
 * 
 */
static VOID dispatchLoop(VOID)
    {
    int source;

    do
        {
        source = waitForMsg();

        if (checkClients(source))
            continue;

        if (checkEtool(source))
            continue;
        
        if (source==clientConnSock.sid())  // Open request on service Evxio.
            {
            if (handleClientConnReq())
                continue;
            }
        else if (source==etoolConnSock.sid())
            
            handleEtoolConnReq();
        
        else if (source==evexecConnSock.sid())  // Open request on service Evexecout.
            
            handleEvExecConnReq ();
        
        else if (source==debugConnSock.sid()) // Debug connection.

            handleDebugConnReq ();
        
        else if (debugSock!=NULL) // If a debug socket is active.

            handleDebugSock (source);
        
        else if (source==utlnicSock.sid()) // activity on utlnicSock
            {
            if (handleNicifSock (source))
                continue;
            }       
        else // evx stream output
            
            handleEvxOutput (source);
        
        }
    while(1);
    }//END DISPATCHLOOP



// Return TRUE if we want to wait for a new msg.
static BOOL checkClients (int source)
    {
    DSP_MSG msg;
    int k=0, l=0;
    
    for (k=0;k<MAX_HEAD_NUM+1;k++)  // For each head list.
        for (l=0;l<clientList[k].len();l++)  // For each connection in a head list.
            if (clientList[k][l] && (source==clientList[k][l]->GetSid()))  // If it was a reply from a client connection.
                {
                readMsg(clientList[k][l]->SockPtr(), &msg, &static_sts);
                if (!static_sts.ok())  // If this is true, we assume the connection was
                    // severed at the other end.
                    {
                    static_sts.clear();
                    logStatus(fileAndDebug, "Error reading from 'Evxio' connection [%d] on head [%d].\n", l+1, k);
                    clientList[k].del(l);
                    logStatus(fileAndDebug, "Deleting 'Evxio' connection.  Number remaining is [%d].\n",clientList[k].len());
                    return TRUE;
                    }
                stdReplies(&msg);
                return TRUE;
                }

    return FALSE;
    }

// Makes a copy of DSP_MSG and then changes the data based on if it's evxa or internal.
// Only the data part of the DSP_MSG is different between orig and new.
static void StuffErrorResponseMsg (const DSP_MSG &orig_msg, DSP_MSG &new_msg, bool internal_conn)
{
    EVX_ErrorInterchange::instance()->InterchangeErrorResponse(orig_msg, new_msg, internal_conn);
}

// OMG, what a mess this code is...
// This function is dispatching error responses between errorTool and evxa (and now uxi)
// "internal_conn" is error tool, it uses one format
// not "internal_conn" is evxa, it uses a different format
// StuffErrorResponseMsg is going to take whatever format comes and and convert it to the other
// It's confusing because which format is "msg" and which format is "new_msg" depends on what it
// originally came in as, ala internal_conn.
//
// Return TRUE if we want to wait for a new msg.
static BOOL checkEtool (int source)
    {
    DSP_MSG msg;
    unsigned int l=0, k=0;
    for (l=0;l<MAX_HEAD_NUM+1;l++)  // For each head list.
        for (k=0;k<etoolList[l].size();k++)
            if (etoolList[l][k]->GetSock() && (source==etoolList[l][k]->sid()))
                {
                // This must be a reply from an ErrorTool so echo the reply to the etoolList also
        readMsg(etoolList[l][k]->GetSock(), &msg, &static_sts);

                if (!static_sts.ok())  // If this is true, we assume the connection was
                    // severed at the other end.
                    {
                    static_sts.clear();
                    logStatus(fileAndDebug, "Error reading from an Error Tool. Deleting connection and continuing.\n");
                    etoolList[l].erase(etoolList[l].begin() + k);
                    return TRUE;
                    }
        

        bool internal_conn = etoolList[l][k]->IsInternalConnection();
                DSP_MSG new_msg;
        StuffErrorResponseMsg(msg, new_msg, internal_conn); 

        // send response to ErrorPublisher for uxi clients
        err_recv_rec record;
        if (internal_conn)       
            memcpy(&record, msg.data, msg.len);
        else
            memcpy(&record, new_msg.data, new_msg.len);

        LTXC::Uxi::ErrorButton button;
        switch (record.button_type)
        {
            case YES_BUTTON:
            case YES_ALL_BUTTON: button = LTXC::Uxi::ErrorButton::Yes; break;
            case NO_BUTTON:
            case NO_ALL_BUTTON: button = LTXC::Uxi::ErrorButton::No; break;
            case ABORT_BUTTON:
            case RESET_BUTTON: 
            case RESET1_BUTTON: button = LTXC::Uxi::ErrorButton::Reset; break;
            case ACK_BUTTON:
            case CONT_BUTTON:
            case CONT1_BUTTON:
            case CONT_ALL_BUTTON: 
            default: button = LTXC::Uxi::ErrorButton::Ok; break;
        };
        ErrorPublisherImpl::instance()->DispatchResponse(button, -1, -1);

        if (internal_conn)
            sendMsg(&utlnicSock, &msg);// return response to original source
        else
            sendMsg(&utlnicSock, &new_msg);// return response to original source
               
        // echo this reply to all ErrorTools
                msg.source = DEV_EVXIO;
                msg.dest = DEV_ERROR_TOOL;
        new_msg.source = DEV_EVXIO;
                new_msg.dest = DEV_ERROR_TOOL;
    
        
        if (internal_conn)
            dispatchErrorResponseMsg(source, &msg, &new_msg);
        else
            dispatchErrorResponseMsg(source, &new_msg, &msg);
                return TRUE;
                }
    return FALSE;
    }

// This function is called from UTLErrorPublisher, which means that
// it's going to be in a different thread from everything else.
// We need to be careful about thread safety.
void replyToError(err_recv_rec &reply)
{
    extern SOCK_IPC *getSock(WORD dest);

    DSP_MSG evxa_msg, utl_msg;
    utl_msg.source = 0;
    utl_msg.dest = destTmp;
    utl_msg.cmd = MTP_ERROR_RESPONSE;
    utl_msg.head = 1;
    utl_msg.status = 0;
    utl_msg.eoc = 1;

    utl_msg.len = sizeof(reply);
    memcpy(utl_msg.data, &reply, utl_msg.len);
    {
        SOCK_IPC *sock = getSock(destTmp);
        LockFd lock(sock);
        sendMsg(sock, &utl_msg); // respond to original error
    }

    // broadcast to all error tools
    evxa_msg.dest = DEV_ERROR_TOOL;
    utl_msg.dest = DEV_ERROR_TOOL;
    StuffErrorResponseMsg(utl_msg, evxa_msg, true); // convert evxa button enums to utl button enums
    dispatchErrorResponseMsg(-1, &utl_msg, &evxa_msg);
}


void replyToStream(const std::string &message)
{
    DSP_MSG msg;
    msg.source = 0;
    msg.dest = destTmp;
    msg.cmd = IO_R_READ;
    msg.head = 1;
    msg.status = 0;
    msg.eoc = 1;

    msg.len = message.length();
    memcpy(msg.data, message.c_str(), msg.len);

    stdReplies(&msg);
}


// Return TRUE if we want to wait for a new msg.
static BOOL handleClientConnReq ()
    {
    IO_DESC *tempClient;
    CONN_MSG connMsg;
    int i=0,k=0,l=0,temp=0,head=0,index=0;
    fd_set fdvar;
    struct timeval timeout={10, 0}; // Ten-second timeout.

    if ((temp=accept(clientConnSock.sid(),0,0)) < 0)
        {
        logStatus(fileAndDebug,"Error: clientConnSock did not accept client's connection request.\n");
        cleanup_utlio(1, FALSE, true);
        }
    else
        {
        tempClient = new IO_DESC(temp);            
        FD_ZERO(&fdvar);
        FD_SET(tempClient->GetSid(),&fdvar);
        // Wait for conn message.
        if (select((tempClient->GetSid())+1, &fdvar, (fd_set *)0, (fd_set *)0, &timeout))  // If conn message arrived.
            read(tempClient->GetSid(), &connMsg, sizeof(connMsg));
        else
            {
            logStatus(fileAndDebug,"Error: client did not register.\n");
            delete tempClient;
            cleanup_utlio(1, FALSE, true);
            }
        
        // check to see if the head specified in connMsg is valid
        if (connMsg.head < 0 && connMsg.head > MAX_HEAD_NUM)
          {
            logStatus(fileAndDebug, "Error: client %s specified an invalid head (%d) for utlio connection.\n",
                      connMsg.name ? connMsg.name : "", connMsg.head);
            delete tempClient;
            cleanup_utlio(1, FALSE, true);
          }

        // check to see if a record exists for a client with this name
        if (clientList[connMsg.head].len())// a list exists
            for (k=0;k<clientList[connMsg.head].len();k++)// go thru the list
                if (clientList[connMsg.head][k] && clientList[connMsg.head][k]->CmpName(connMsg.name))// break on client's record
                    if ((clientList[connMsg.head][k]->GetType() == EV_IO_TYPE_DATAVIEWER) ||
                        (clientList[connMsg.head][k]->GetType() == EV_IO_TYPE_SOCKET))
                        {
                        if (clientList[connMsg.head][k]->GetSid())// client has existing sock
                            {
                            logStatus(fileAndDebug,"Error: client already exists.\n");
                            delete tempClient;
                            }
                        else // copy existing info into tempClient, append to list, and delete the previous record
                            {
                            tempClient->SetName(connMsg.name);// name is valid no need to check
                            tempClient->SetPid(connMsg.id);
                            tempClient->SetType(clientList[connMsg.head][k]->GetType());
                            //connecting clients don't need flush type
                            tempClient->SetStrmList(clientList[connMsg.head][k]->GetStrmList());
                            //clientList[connMsg.head].replace(k,tempClient);
                            // new method: replace(), to be impemented in list class
                            clientList[connMsg.head].append(tempClient);// keep record
                            tempClient = NULL;
                            clientList[connMsg.head].del(k);
                            logStatus(fileAndDebug,"Existing client: %s connected to service.\n",connMsg.name);
                            }
                        return TRUE;
                        }
        }
    
    // no record for client 
    if (!tempClient->SetName(connMsg.name))// valid name?
        {
        logStatus(fileAndDebug,"Error: client had no name.\n");
        delete tempClient;
        return TRUE;
        }
    tempClient->SetPid(connMsg.id);// for posible future use

    switch (connMsg.type)
        {
        case EV_IO_TYPE_DATAVIEWER:
        case EV_IO_TYPE_SOCKET:
        case EV_IO_TYPE_STREAM:
            tempClient->SetType(connMsg.type);
            tempClient->SetStrmList(iotypeToDflt(tempClient->GetType()));
            break;
        default:
            break;
        }
    
    clientList[connMsg.head].append(tempClient);// keep record
    logStatus(fileAndDebug,"Connection [%d] to head [%d] on service Evxio.\n",clientList[connMsg.head].len(), connMsg.head);
    tempClient = NULL;

    return FALSE;
    }

// 
static VOID handleEtoolConnReq ()
{
    std::unique_ptr<EVX_ErrorClientElem> tempSock;
    int temp = 0, head = 0;
    EVX_ERROR_CONNECTION err_connection = EVX_ERR_CONNECT_NONE;
    fd_set fdvar;
    struct timeval timeout={10, 0}; // Ten-second timeout.

    if ((temp=accept(etoolConnSock.sid(),0,0)) < 0)
    {
        logStatus(fileAndDebug,"Error: etoolConnSock did not accept error tool connection request.\n");
        cleanup_utlio(1, FALSE, true);
    }
    else
    {
        tempSock.reset(new EVX_ErrorClientElem(temp)); //  SOCK_IPC(temp);
        FD_ZERO(&fdvar);
        FD_SET(tempSock->sid(),&fdvar);
        // Wait for conn message.
        if (select((tempSock->sid())+1, &fdvar, (fd_set *)0, (fd_set *)0, &timeout))  // If conn message arrived.
        {
            read(tempSock->sid(), &head, sizeof(int));
            read(tempSock->sid(), &err_connection, sizeof(EVX_ERROR_CONNECTION));
        }
        else
        {
            logStatus(fileAndDebug,"Error: etool did not register.\n");
            cleanup_utlio(1, FALSE, true);
        }
        // Validate head
        if (head < 0 && head > MAX_HEAD_NUM)
          {
            logStatus(fileAndDebug, "Error: Invalid head specified for etool.\n");
            cleanup_utlio(1, FALSE, true);
          }
        etoolList[head].push_back(std::move(tempSock));
        etoolList[head].back()->AddConnectionType(err_connection);
        logStatus(fileAndDebug,"Connection [%d] to head [%d] on service eEvxioErrorTool.\n",etoolList[head].size(),head);
    }            
}

//
static VOID handleEvExecConnReq ()
    {
    CONN_MSG connMsg;
    int temp = 0;
    fd_set fdvar;
    struct timeval timeout={10, 0}; // Ten-second timeout.
    
    if ((temp=accept(evexecConnSock.sid(),0,0)) < 0)
        {
        logStatus(fileAndDebug,"Error: evexecConnSock did not accept envision i/o connection request.\n");
        cleanup_utlio(1, FALSE, true);
        }
    else
        {
        FD_ZERO(&fdvar);
        FD_SET(temp,&fdvar);
        if (select(temp+1, &fdvar, (fd_set *)0, (fd_set *)0, &timeout))  // If conn message arrived.
            {
            read(temp,&connMsg,sizeof(connMsg));
            // Validate head
            if (connMsg.head < 0 && connMsg.head > MAX_HEAD_NUM)
              {
                logStatus(fileAndDebug, "Error: invalid head specified for evexec connection.\n");
                cleanup_utlio(1, FALSE, true);
              }
            if ((IO_SOURCE)connMsg.id < IO_ARRAY_SIZE)// valid evx stream?
                if (pollfds[connMsg.head][connMsg.id] > 0)// previously connected?
                    {
                    close(pollfds[connMsg.head][connMsg.id]);
                    pollfds[connMsg.head][connMsg.id] = temp;
                    }
                else
                    pollfds[connMsg.head][connMsg.id] = temp;
            else
                {
                logStatus(fileAndDebug,"Port overflow from envision.\n");
                close(temp);
                }
            }
        else
            {
            logStatus(fileAndDebug,"Error: envision stream did not register.\n");
            cleanup_utlio(1, FALSE, true);
            }
        }
    }

//
static VOID handleDebugConnReq ()
    {
    int temp = 0;
    fd_set fdvar;
    struct timeval timeout={10, 0}; // Ten-second timeout.
    char debugArgs[DEBUG_ARGS_SIZE]="";
    
    logStatus(debugOnly,"Activity on Debug Connect socket.\n");
    temp=accept(debugConnSock.sid(),0,0);
    debugSock=new SOCK_IPC(temp);
    
    FD_ZERO(&fdvar);
    FD_SET(debugSock->sid(),&fdvar);
    // Wait for open message.
    if (select((debugSock->sid())+1, &fdvar, (fd_set *)0, (fd_set *)0, &timeout))  // If opening message arrived.
        read(debugSock->sid(), debugArgs, sizeof(debugArgs));
    else
        {
        logStatus(fileAndDebug,"Error: Bug did not register correctly. Bye.\n");
        cleanup_utlio(1, FALSE, true);
        }
    
    debugFP=fdopen(debugSock->sid(), "w");
    logStatus(fileAndDebug,"Connection on service EvxioDebug.  Extra args [%s].\n", debugArgs);
    }

//
static VOID handleDebugSock (int source)
    {
    if (source==debugSock->sid())  // Here we assume Bug was squashed.
        {
        debugSock->close(static_sts);
        delete debugSock;  // De-allocate memory for SOCK_IPC instance.
        debugSock=NULL;
        debugFP=NULL;
        }
    }

// Return TRUE if we want to wait for a new msg.
static BOOL handleNicifSock (int source)
    {
    DSP_MSG msg;
    
    readMsg(&utlnicSock, &msg, &static_sts);
    if (!static_sts.ok()) // Here we assume nicif is down.
        {
        static_sts.clear();
        logStatus(fileAndDebug, "Error reading from utlnic, trying to reconnect.\n");
        utlnicSock.close();
        connectToNicif(); // Attempt to reconnect.
        return TRUE;
        }
    dispatchMsg(source, &msg);  // Dispatch message.
    return FALSE;
    }

//
static VOID handleEvxOutput (int source)
    {
    int k=0,l=0;
    
    for (l=0; l<MAX_HEAD_NUM; l++)
        for (k=0; k<IO_ARRAY_SIZE; k++)
            if (source==pollfds[l][k]) // which stream
                {
                processEnvIO(l,k); // Process envision stream output
                return;
                }
    
    if (l==MAX_HEAD_NUM && k==IO_ARRAY_SIZE)
        {
        logStatus(fileAndDebug, "BOZO MODE: bad select.\n");
        cleanup_utlio(1, FALSE, true);
        }
    }


// Return True if found the special string.
static BOOL checkToRaiseDefaultDv (DSP_MSG *msg)
    {
    IO_WRITE_T *iow_new;
    iow_new = (IO_WRITE_T *)msg->data;
    char dump_buf[38];
    strncpy(dump_buf,(char*)iow_new->data,38);
    dump_buf[37] = '\0';

    // Special string to bring up default dataviewer -- LTXun17353
    if (strstr((char*)dump_buf, "SpecialStringToRaiseDefaultDataviewer") == (char*)dump_buf)
        return TRUE;
    else
        return FALSE;
    }


// Begin Code Region for Fileio

class PRTR_FILE
{
private:
    PRTR_FILE();
    PRTR_FILE(const PRTR_FILE &);
    PRTR_FILE & operator= (const PRTR_FILE &);
    
public:
    PRTR_FILE(const char *prtname, const char *path, int desc = 0)
        {
        if (desc) fd    = desc;
        if (prtname) pname = new HString(prtname);
        if (path) fname = new HString(path);        
        }
    ~PRTR_FILE()
        {
        delete fname;
        delete pname;
        }

//     void setFD(int foo)      {fd = foo;}
    BOOL CmpName(const char *name)
        {
        if (name)
            return (*pname == name); // using overloaded operator ==
        else
            return (NO);
        }
    
    HString *pname;// printer name
    HString *fname;// complete path
    int      fd;   // associated file descriptor
};

class PRTR_FILE_PTR_ELEM : public LIST_ELEM
{
public:
    VOID destruct (VOID *elem)                 // deletes any memory used by elem 
        {
        fakey = (PRTR_FILE **)elem;
        destruction(*fakey);
        }
    WORD rtn_flags()            // returns flags indicating what routines are present
        { return (LIST_ELEM_DESTRUCT); }

private:
    VOID destruction(PRTR_FILE *elem)
        {
        close(elem->fd);
        delete elem;
        }

    PRTR_FILE **fakey;
};

PRTR_FILE_PTR_ELEM prtr_file_ptr_elem;
DEFINE_LIST(PRTR_FILE *, PRTR_LIST, &prtr_file_ptr_elem);

// an array of lists of PRTR_FILE objects
// indexed by flush type
static PRTR_LIST prtfList[(int)EV_IO_FLUSH_END];

FILE *FileOpen(const char *filename)
    {
    int fd = -1;
    mode_t old_mask;
    FILE *fp = NULL;
    
    if (!filename)
        {
        logStatus(fileAndDebug, "FileOpen(): filename is not given!\n");
        return NULL;
        }
        
    old_mask = umask(0); // allow rwx permission

    fd = open64(filename,
              O_RDWR | O_CREAT | O_TRUNC,
              S_IRUSR | S_IWUSR | S_IWGRP | S_IRGRP | S_IROTH | S_IWOTH);

    if (fd > 0){
        close(fd);
        fp = fopen64(filename, "w");
    }

    umask(old_mask); // revert to old mask
    return fp;
    }


FILE *FileOpenPrinter(const char *printer, EV_IO_FLUSH which)
    {
    char path[MAX_CLIENT_NAME+1] = "";
    int fd;
    mode_t old_mask;
    Calendar cal;//static int count=1;
    char *user_name;
    FILE *fp = NULL;

    // Safe check
    if (!printer)
        {
        logStatus(fileAndDebug, "FileOpenPrinter(): no printer name is given!\n");
        return NULL;
        }
    
    // do the work
    user_name = get_username();
    if(user_name)
        sprintf(path,
            "/tmp/EVX.%s.%s.%d-%d-%d.%d:%d:%d"
            ,printer, user_name, cal.get_year(), cal.get_month(), cal.get_day(),
            cal.get_hour(), cal.get_minute(), cal.get_second());
    else
        sprintf(path,
            "/tmp/EVX.%s.%d-%d-%d.%d:%d:%d"
            ,printer, cal.get_year(), cal.get_month(), cal.get_day(),
            cal.get_hour(), cal.get_minute(), cal.get_second());
        
    old_mask = umask(0); // allow rwx permission
    fd = open64(path,
              O_RDWR | O_CREAT | O_TRUNC,
              S_IRUSR | S_IWUSR | S_IWGRP | S_IRGRP | S_IROTH | S_IWOTH);
    umask(old_mask); // revert to old mask

    // add this into the flushtype indexed list
    if (fd>0)
        {
        prtfList[which].append(new PRTR_FILE(printer,path,fd));
      
        // Open the file
        logStatus(fileAndDebug, "Opening printer file: %s\n", (char *)path);
        fp = fopen64(path, "a");
        }

    return fp;
    }


void FileClosePrinter(const char *printer, EV_IO_FLUSH which)
    {
    // Safe check
    if (!printer)
        {
        logStatus(fileAndDebug, "FileOpenPrinter(): no printer name is given!\n");
        return;
        }
    
    // do the work
    for (int x=0;x<prtfList[which].len();x++)
        {
        if (prtfList[which][x]->CmpName(printer))
            {
            logStatus(fileAndDebug, "Closing printer file: %s\n", (char *)prtfList[which][x]->fname->data());
            
            printFile((char *)prtfList[which][x]->fname->data(),
                      (char *)prtfList[which][x]->pname->data(),
                      YES);
            prtfList[which].del(x);
            }
        }
    }


void FileFlush(EV_IO_FLUSH which)
    {
    static int count=1;

    // do the work
    if (which == EV_IO_FLUSH_BEGIN)// at pgm unload
        {
        //flush all the files in prtfList
        for (int j=0;j<(int)EV_IO_FLUSH_END;j++)
            {
            for (int i=0; i<prtfList[j].len();i++)
                {
                printFile((char *)prtfList[j][i]->fname->data(),
                          (char *)prtfList[j][i]->pname->data(),
                          YES);
                }
            }
        }
    else
        {
        for (int i=0; i<prtfList[which].len();i++)
            {
            //flush the files in prtfList[which]
            char buf[MAXPATHLEN];
            sprintf(buf,
            "%s.%d",
                    prtfList[which][i]->fname->data(),
                    count);
            

        // Begin ER125411. Don't mix use of vfork/exec with system because of child signal handling conflicts
        pid_t pid;
        if ((pid = vfork()) < 0 )
            {
          char szError[1024]; 
          logStatus(fileAndDebug,"Error with vfork in FileFlush: %s\n", strerror_r(errno, szError, 1024));
            }
        else {
          if (pid == 0) {
        execlp("cp", "cp", prtfList[which][i]->fname->data(), buf, (char *)NULL);
        _exit(1);
          }
          waitpid(pid, NULL, 0);
        }
        // End ER125411
            //system(buf);
            // call print_io_msg to print & rm file
            printFile(buf, (char *)prtfList[which][i]->pname->data(), YES);
            //rewind
            lseek(prtfList[which][i]->fd, 0L, 0);
            ftruncate(prtfList[which][i]->fd,0);
            //write(prtfList[which][i]->fd,buf,n);
            //see ev_exec_out.cxx
            }
        }
    if (count > 100) count = 0;
    count++;
    }


void FilePrint(const char *prtrName)
    {
    if (!prtrName)
        logStatus(fileAndDebug, "FilePrint(): No printer name is given!\n");
    
    // do the work
    for (int j=0;j<(int)EV_IO_FLUSH_END;j++)
        {
        for (int i=0; i<prtfList[j].len();i++)
            {
            if (*(prtfList[j][i]->pname) == prtrName)
                {
                char bufa[MAXPATHLEN] = "";
                char bufb[32] = "";
                
                snprintf(bufb, sizeof(bufb), "/tmp/EVX.summary.%d.%d", j, i);

                //fprintf(stderr, "fname = %s\n", prtfList[j][i]->fname->data());
                //fprintf(stderr, "pname = %s\n", prtfList[j][i]->pname->data());
                //fprintf(stderr, "bufb = %s\n", bufb);
                //fprintf(stderr, "bufa = %s\n", bufa);
                logStatus(fileAndDebug, "executing '%s'\n", bufa);
                // Begin ER125411. Don't mix use of vfork/exec with system because of child signal handling conflicts
        pid_t pid;
        if ((pid = vfork()) < 0 )
        {
          char szError[1024]; 
          logStatus(fileAndDebug,"Error with vfork in FilePrint: %s\n", strerror_r(errno, szError, 1024));
        }
        else {
          if (pid == 0) {
            execlp("cp", "cp", prtfList[j][i]->fname->data(), bufb, (char *)NULL);
            _exit(1);
          }
          waitpid(pid, NULL, 0);
        }
        // End ER125411
                
                printFile(bufb, (char *)prtfList[j][i]->pname->data(), YES);
                }
            if (prtfList[j][i]->fd != 0) 
                  {
              lseek(prtfList[j][i]->fd, 0L, 0);
              ftruncate(prtfList[j][i]->fd,0);
              }
             }
        }
    }


static void printFile (char *fname, char *printer, BOOL delete_file)
    { 
    const char *argv[12];
    HString *print_io_msg_prog;
    COUNT    num_args = 0;
    const char *testHead = "1"; // hard code head = 1

    // Safe check
    if (!fname || !printer)
        {
        logStatus(fileAndDebug, "printFile(): either filename or printer name is not given!\n");
        return;
        }
    
    // Set the default values for the  print_io_msg program.
    const char *temp = ltx_transform_path("/ltx/com/print_io_msg");
    print_io_msg_prog = new HString(temp);

    // The zeroth argument should be the leafname of the program
    if (strrchr( print_io_msg_prog->data(), '/'))
        argv[num_args++] = strrchr( print_io_msg_prog->data(), '/') + 1;
    else        
        argv[num_args++] = print_io_msg_prog->data();
    
    argv[num_args++] = fname;
    argv[num_args++] = "-pr";
    argv[num_args++] = printer;
    argv[num_args++] = "-tester";
    argv[num_args++] = testerName;
    argv[num_args++] = "-head";
    argv[num_args++] = testHead;
    if ( delete_file )
        argv[num_args++] = "-delete";
    // If debugging is on for this program, pass that on to the print program
    if ( debug_logStatus )
        argv[num_args++] = "-showdebug";

    // The argument vector must be NULL terminated
    argv[num_args] = 0;

    logStatus(debugOnly, "Printing file, execv arguments are:\n");
    logStatus(debugOnly, "'%s'\n", print_io_msg_prog->data());
    for ( int i = 0; argv[i]; i++)
        logStatus(debugOnly, "'%s'\n", argv[i]);

    pid_t pid;
    if ((pid = vfork()) < 0 )
    {
        char szError[1024]; 
        logStatus(fileAndDebug,"Error with vfork in printFile: %s\n", strerror_r(errno, szError, 1024));
    }
    else if (pid == 0)
        {
        execv(print_io_msg_prog->data(), const_cast<char * const *>(argv));
      // We should never return, if we do there was an error with the execv
        _exit(-1);
        }
  // The parent resumes running
    delete print_io_msg_prog;
    delete [] temp;
    return;
    }


// End of Fileio Code Region

/////////////////////////////////////////////////////////////////////////////////////
/*-h- VOID main(int argc, char *argv[])
 *
 */
void utlioMain(int argc, char *argv[])
    {
    char logFileName[MAX_PNAME];
    int k=0,l=0;
    Calendar cal;
    
    strcpy(testerName,default_sim_name());

    getArgs(argc, argv);

    snprintf(logFileName, sizeof(logFileName), "%s/%s/log/utlio.log", LTX_TESTERS, testerName);
    logFP=openLog(logFileName);
    logStatus(fileAndDebug, "Evxio-\n%s\n", buildInfo());
    logStatus(fileAndDebug, "Current Time: %d:%d.%d, Date: %d/%d/%d\n", cal.get_hour(), cal.get_minute(),
                 cal.get_second(), cal.get_month(), cal.get_day(), cal.get_year());

    connectToNicif();

    createServices();// create server sockets

    // initialization
    for (l=0; l<MAX_HEAD_NUM; l++)
        {
        for (k=0; k<IO_ARRAY_SIZE; k++)
            {
            pollfds[l][k] = -1;// initialize the array that contains the envision
            }                  // stream file descriptors
        }
    dispatchLoop();
    }//END MAIN
/////////////////////////////////////////////////////////////////////////////////////
//
// Local Variables:
// c-file-style: "ltx"
// End:
//removed
// #include <sys/stat.h>  // Need for stat.
// #include <stdarg.h> // Need for va_arg stuff.
// #include "include/tc_cmds.h"
// #include "include/tcif_cmds.h"
// #include "include/devio.h"
// #include "include/status_text.h" // Need for dsp_status_text().
// DEFINE_LIST(SOCK_IPC *, SOCK_LIST, NULL);
// SOCK_LIST fioList; //list of SOCK_IPCs for file_io processes
//


/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
EVX_ErrorClientElem::EVX_ErrorClientElem(int fd) : SOCK_IPC(fd)
{
    m_connectionType = EVX_ERR_CONNECT_NONE;
}

// The copy constructor is used to place the elem in the vector.
EVX_ErrorClientElem::EVX_ErrorClientElem(const EVX_ErrorClientElem &other) : SOCK_IPC((SOCK_IPC)other)  // Need copy constructor
{
    m_connectionType = other.m_connectionType;
}

EVX_ErrorClientElem::~EVX_ErrorClientElem()
{
    m_connectionType = EVX_ERR_CONNECT_NONE;
}

EVX_ErrorClientElem& EVX_ErrorClientElem::operator = (const EVX_ErrorClientElem &other)
{
    
    m_connectionType = other.m_connectionType;
    return *this;

}

void EVX_ErrorClientElem::AddConnectionType(EVX_ERROR_CONNECTION err_connection)
{
    m_connectionType = err_connection;
}

SOCK_IPC* EVX_ErrorClientElem::GetSock()
{
    return (SOCK_IPC *)this;
}


bool EVX_ErrorClientElem::IsInternalConnection()
{
    return (EVX_ERR_CONNECT_INTERNAL == m_connectionType);
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

EVX_ErrorInterchange* EVX_ErrorInterchange::m_singleInterchange = NULL;

EVX_ErrorInterchange::EVX_ErrorInterchange() 
{
}

EVX_ErrorInterchange::~EVX_ErrorInterchange()
{
    if (m_singleInterchange != NULL) 
    {
    delete m_singleInterchange;
    m_singleInterchange = NULL;
    }
}

EVX_ErrorInterchange* EVX_ErrorInterchange::instance()
{
    if (m_singleInterchange == NULL)
    {
    m_singleInterchange = new EVX_ErrorInterchange();
    }
    return m_singleInterchange;
}

void EVX_ErrorInterchange::InterchangeSeverity(const UTL_ERR_SEVERITY &utl_severity, EVX_ERR_SEVERITY &evx_severity)
{
    switch (utl_severity)
    {
    case UTL_ERR_INVALID:	evx_severity = EVX_ERR_UNKNOWN;    	break;
    case UTL_ERR_ADVISORY: 	evx_severity = EVX_ERR_ADVISORY;	break;
    case UTL_ERR_WARNING:	evx_severity = EVX_ERR_WARNING;		break;
    case UTL_ERR_CRITICAL:	evx_severity = EVX_ERR_CRITICAL; 	break;
    case UTL_ERR_FATAL:		evx_severity = EVX_ERR_FATAL;		break;
    case UTL_ERR_DIALOG_YES_NO:	evx_severity = EVX_ERR_DIALOG_YES_NO;	break;
    case UTL_ERR_DIALOG_OK:	evx_severity = EVX_ERR_DIALOG_OK;	break;
    default: 			evx_severity = EVX_ERR_UNKNOWN; 	break;
    };
}


void EVX_ErrorInterchange::InterchangeMsgRec(const DSP_MSG &utl_msg, DSP_MSG &evx_msg)
{
    evx_msg = utl_msg;
    const msgrec& utl_msgrec = (const msgrec&) utl_msg.data;
    evx_err_msgrec & evxa_msgrec = (evx_err_msgrec&)evx_msg.data; 
    int len = strlen(utl_msgrec.error_msg);
    memcpy(evxa_msgrec.error_msg, utl_msgrec.error_msg, len);
    int err_len = utl_msgrec.u.urec.error_msg_size;  // len of total error message from continuations.
    evxa_msgrec.err_msg_len = len + 1;


    if (utl_msgrec.u.mtype == USER_TYPE)
    {
    InterchangeSeverity(utl_msgrec.u.urec.severity, evxa_msgrec.severity);
    }
    else
    {	
    // came from legacy enVision enum Severity in $ms/include/Severity.hxx
    // send it as UNKNOWN because UTL doesn't seem to be sending them.
    evxa_msgrec.severity = EVX_ERR_UNKNOWN;	
    }	
    // Magic getting the len.
    evx_msg.len -= (sizeof(msgrec_header) - (sizeof(int)*2));
}

void EVX_ErrorInterchange::InterchangeErrorResponse(const DSP_MSG &orig_msg, DSP_MSG &new_msg, bool internal_conn)
{                                                             \
    new_msg = orig_msg;
    err_recv_rec utl_rec{};
    evx_err_recv_rec evxa_rec{};
    if (internal_conn)
    {
    // This is from an errorTool so stuff an external structure.
    memcpy(&utl_rec, orig_msg.data, orig_msg.len);
    EVX_ErrorInterchange::instance()->InterchangeErrorResponseFromInternal(utl_rec, evxa_rec);
    int len = sizeof(evxa_rec);
    memcpy(new_msg.data, &evxa_rec, len);
    }
    else
    {
    // This is from an evxa client so stuff an internal structure.
    memcpy(&evxa_rec, orig_msg.data, orig_msg.len);
    EVX_ErrorInterchange::instance()->InterchangeErrorResponseFromExternal(evxa_rec, utl_rec);
    int len = sizeof(utl_rec);
    memcpy(new_msg.data, &utl_rec, len);
    }
}

void EVX_ErrorInterchange::InterchangeErrorResponseFromInternal(const err_recv_rec &utl_rec, evx_err_recv_rec &evx_rec)
{
    InterchangeButtonFromInternal(utl_rec.button_type, evx_rec.button_type);
    InterchangeMTypeFromInternal(utl_rec.mtype, evx_rec.mtype);
    evx_rec.mtext[0] = utl_rec.mtext[0];
}

void EVX_ErrorInterchange::InterchangeErrorResponseFromExternal(const evx_err_recv_rec &evx_rec, err_recv_rec &utl_rec)
{
    InterchangeButtonFromExternal(evx_rec.button_type, utl_rec.button_type);
    InterchangeMTypeFromExternal(evx_rec.mtype, utl_rec.mtype);
    utl_rec.mtext[0] = evx_rec.mtext[0];
}

void  EVX_ErrorInterchange::InterchangeButtonFromInternal(const int &utl_button, EVX_ERROR_BUTTON_TYPE &evxa_button)
{
    switch (utl_button) 
    {
    case NO_BUTTON_PRESS:
    evxa_button = EVX_NO_BUTTON_PRESS;
    break;
    case YES_BUTTON:
    case YES_ALL_BUTTON:
    evxa_button = EVX_YES_BUTTON;
    break;
    case NO_BUTTON:
    case NO_ALL_BUTTON:
    evxa_button = EVX_NO_BUTTON;
    break;
    case RESET_BUTTON:
    evxa_button = EVX_RESET_BUTTON;
    break;
    case RESET1_BUTTON:
    evxa_button = EVX_RESET1_BUTTON;
    break;
    case CONT_BUTTON:
    case CONT_ALL_BUTTON:
    evxa_button = EVX_CONT_BUTTON;
    break;
    case CONT1_BUTTON:
    evxa_button = EVX_CONT1_BUTTON;
    break;
    case ABORT_BUTTON:
    evxa_button = EVX_ABORT_BUTTON;
    break;
    case ACK_BUTTON:
    evxa_button = EVX_ACK_BUTTON;
    break;
    default:
    evxa_button = EVX_NO_BUTTON_PRESS;
    break;
    };
}
 
void  EVX_ErrorInterchange::InterchangeButtonFromExternal(const EVX_ERROR_BUTTON_TYPE &evxa_button, int &utl_button)
{
    switch (evxa_button)
    {	
    case EVX_NO_BUTTON_PRESS: 	utl_button = NO_BUTTON_PRESS;	break;
    case EVX_YES_BUTTON: 	utl_button = YES_BUTTON;	break;
    case EVX_NO_BUTTON: 	utl_button = NO_BUTTON;		break;
    case EVX_RESET_BUTTON: 	utl_button = RESET_BUTTON;	break;
    case EVX_RESET1_BUTTON: 	utl_button = RESET1_BUTTON;	break;
    case EVX_CONT_BUTTON: 	utl_button = CONT_BUTTON;	break;
    case EVX_CONT1_BUTTON: 	utl_button = CONT1_BUTTON;	break;
    case EVX_ABORT_BUTTON: 	utl_button = ABORT_BUTTON;	break;
    case EVX_ACK_BUTTON: 	utl_button = ACK_BUTTON;	break;
    default:			utl_button = NO_BUTTON_PRESS;	break;
    };
}
void  EVX_ErrorInterchange::InterchangeMTypeFromInternal(const signed int &utl_mtype, EVX_ERROR_MTYPE &evxa_mtype)
{
    switch (utl_mtype)
    {
    case NORMAL_TYPE:		evxa_mtype = EVX_NORMAL_TYPE;  		break; 
    case BAD_QUEUE_TYPE:	evxa_mtype = EVX_BAD_QUEUE_TYPE; 	break;
    case ABORT_TYPE:		evxa_mtype = EVX_ABORT_TYPE; 		break;
    case USER_TYPE:		evxa_mtype = EVX_USER_TYPE; 		break;
    case NON_RETURN_COMMAND:	evxa_mtype = EVX_NON_RETURN_COMMAND; 	break;
    default: 			evxa_mtype = EVX_NORMAL_TYPE;  		break;
    };
}   	

void  EVX_ErrorInterchange::InterchangeMTypeFromExternal(const EVX_ERROR_MTYPE &evxa_mtype, signed int &utl_mtype)
{
    switch (evxa_mtype)
    {
    case EVX_NORMAL_TYPE:		utl_mtype = NORMAL_TYPE;       	break; 
    case EVX_BAD_QUEUE_TYPE:		utl_mtype = BAD_QUEUE_TYPE; 	break;
    case EVX_ABORT_TYPE:		utl_mtype = ABORT_TYPE;		break;
    case EVX_USER_TYPE:			utl_mtype = USER_TYPE; 		break;
    case EVX_NON_RETURN_COMMAND:	utl_mtype = NON_RETURN_COMMAND;	break;
    default: 				utl_mtype = NORMAL_TYPE;       	break;
    };
}    
