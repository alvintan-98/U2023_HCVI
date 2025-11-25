//
//            Copyright 1985 - 1994, LTX Corporation
//
//
//  dsp_main.c  -  Main process which dispatches messages that pass
//                 through the nic.
//
//
//   Revision History:
//   ~~~~~~~~~~~~~~~~~
//   02-04-15    yux     Removed OBJ_TCIF, changed OBJ_TC to be OBJ_EVTC
//   01-08-29    ming    LTXun17365: Changed to get build_version by calling get_build_version(...).
//   00-02-21    jhj     LTXun07690: Changed to set tester mode.
//   99-12-01    jhj     LTXun07690: Upgrade to handle Unix or internet sockets.
//   99-09-01    alam    Fixed deadlock for 2 CPU machines
//   99-05-28    alam    Modified handleSignals() to add logging capabilities
//   98-06-02    alam    Updated support for State Notification in close_request()
//   98-05-01    alam    Fixed CTRL-C bug in sendMsg()
//   98-03-24    jrm     Modified to support the new evxio process and removed
//                       SYSHDR support.
//   98-04-11    alam    Added support for State Notification
//   98-02-05    alam    Added support for ENVIF process
//   98-01-26    jrm     Streams Reconciliation Subtask: add new stream objects.
//   97-08-11    ken     Added envision to NICif socket.
//   97-04-29    rjn/ero SPR 9763 - Added server for SkillGateway.
//                           Removed commented out code in main.
//   97-02-21    cmr	 SPR 9894 - Changed 'bcopy' to 'memcpy'.
//   96-11-15    sherryl SPR 4422 - Changed call to build_version to pass "-s".
//   96-10-10    sherryl SPR 4422 - Added getting and saving text for build_version.
//                       Also, removed obsolete function close_mailboxes.
//   96-04-03    bkd     Changed wait_for_msg() to do round-robin checking of
//                           sockets instead of 0->maxfd every time, to give
//                           all sockets an even chance and prevent starvation,
//                           for SPR 7623.
//   96-04-12    bnk     Added pif process socket connections.
//   11-05-95    dano    Purify:  Init fdSetsMax[MAX_SOURCES] to zero.
//   09-13-94    dano    Changed to use buildInfo().
//   06-20-94    dano    Added support for bug's -a switch.
//   04-13-94    dano    Added -debug switch.
//   04-12-94    dano    Converted to sockets.
//   11-19-91    REC     Ansified per ANSI TASK FORCE specs!
//   03-26-91    FLB     Altered routines open_request, close_request and init_objects
//                           to treat OBJ_OCSIN and OBJ_OCSOUT the same as OBJ_STDIN
//                           and OBJ_STDOUT respectively.
//   11-28-90    JHP     Changed cleanup handler so that all clients are sent eof
//                       messages whenever the program is exited.
//   15-01-90    NDG     Set up the name of the process in main() only
//                       if release greater than 9.7;temporary fix since
//                       cpr -cpo does not work properly in 10.2
//   06-27-89    FLB     Added include of file head_util.h since it is now required
//                           by dsp_msg.h.
//                       Changed routine evtc_close to use ALL_LEGAL_HEADS in place of
//                           ALL_HEADS for now until it is changed to close only those
//                           things related to a particular head.
//   02-26-89    Dick    - added call to set priority to 14/14/14
//   12-04-88    Dick    - changed mailbox paths to include dir 'mbox'
//                           (except the mailbox for the network)
//   12-02-88    Dick    - updated to "include/ltx_std.h"

#include <stdio.h>
#include <malloc.h>
#include <sys/types.h>
#include <stdarg.h> // Need for va_arg stuff.
#include <sys/time.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include "include/ltx_names.h"
#include "include/status_text.h"
#include "include/cmd_text.h"
#include "include/files.h"
#include "include/dsp_msg.h"
#include "include/io_cmds.h"
#include "include/calendar.hxx"
#include "include/tc_cmds.h"
#include "include/dsp_sts.h"
#include "include/tc_sts.h"
#include "include/build_version.h"

#include "include/nic_subs.h"
#include "include/dsp_main.ph"
#include "include/dsp_lib.ph"
#include "include/dspio.ph"
#include "include/dsp_cmds.ph"
#include "mtplib/mtbf_log.hxx"
#include <time.h>   // nanosleep
#include <pthread.h> 
#include <mtplib/mtp_client.hxx>
#include <atomic>

/* for socket overflow protection in sendMsg */
#include "sync_sem.hxx"
#include <vector>
#include "cosmlib/file/FileUtil.h"
#include "comm_utils/TraceLog.h"

#include "StatePublisherImpl.h"

using namespace std;
using namespace LTXC;

extern void logStatusUtlmon(logDest dest, const char *format, ...);

// these thresholds are the number of bytes in the transmit queue (max is 128K)
const int tx_queue_overfill_threshold =  30000; // halt testing via sync sem
const int tx_queue_critical_threshold = 110000; // discard messages on affected socket
const int tx_queue_recovery_threshold =    500; // resume testing via sync sem
const size_t min_socket_fd_count = 100;
static vector<bool> tx_queue_overfill_flag(min_socket_fd_count);
#include <sys/ioctl.h>
#include <termios.h>
#include <errno.h>

atomic_bool utlnic_ready(false);

int NicNumExecs = 1;	// assume evtc
int TcifNumExecs = 1;	// assume evtc

/*
** The following macro tests if cur_val is greater than max_val, and returns
** zero if so, else it just returns the increment of cur_val.  This macro is for
** convenience incrementing the rouund-robin loop counter in wait_for_msg().
*/
#define LOOP_INCR(cur_val, max_val)  (((cur_val)>=(max_val)) ? 0 : ((cur_val)+1))

// Notes on dsp variables and notation:
//
//    First off, this process used to the the dspif (Domain Server Processor or something like
//  that).  For 5.0 we renamed the executable to utlnic, but left many 'dsp'references alone
//  due to time pressures.  Following the path towards confusion?  Yes, but that's the way it
//  is.  So please don't be too confused as to why this executable is called 'utlnic' and
//  all of the modules composing it have 'dsp' in their names.
//    In the same manner, there are some comments and perhaps even defines that refer to
//  mailboxes.  Believe me, there was a lot more than what there is now.  We took out
//  what we could.  I wish we had had more time to clean it up nicely. -dano
//
//      'buffer'  - or 'command buffer' refers to one of the DSP_MSG command
//                  buffers which make up an entire command.
//
//      'source'  - is the event count index associated with a mailbox:
//
//                      NET_EVENT       0  dano
//                      EVTC_EVENT      1
//                      DEVIF_EVENT     2
//                      DLOG_EVENT      3
//                      ANY_EVENT       4
//                      PIF_EVENT       5
//
//      'object'  - is the unique identifier to all sources and destinations
//
//                  In general, the object number is assigned
//                  when something is "opened".
//
//                  For pre-defined devices (OCS, STDOUT etc), the object
//                  number is the device number.
//
//                  For any assigned objects, the object number consists
//                  of two bytes:
//                           --------------------
//                          |   tag    |   id    |
//                           --------------------
//                  The tag is used to insure that all object numbers assigned
//                  are unique.  The id is the index into the object table.
///
////////// Global Vars:
OBJECT objects[MAX_OBJECTS];
//??IPC_MSG msgin, msgout;

static FDDATA fdConvert[MAX_DESCRIPTORS]; // Convert from file descriptors returned by select.

static SOCK_IPC connectSockets[MAX_SOURCES], debugConnSock, *debugSock=NULL;

static fd_set fdSets[MAX_SOURCES]; // One fd_set for every source/event.
static int fdSetsMax[MAX_SOURCES]={0};
static char *ltx_path = (char *) ltx_transform_path("/opt/ltx/ltx_os");

// Event Count source to object id number correspondence (this may not be necessary -dano).
COUNT src_to_id[MAX_SOURCES] = {0};

static FILE *logFP=NULL, // Log file.
            *debugFP=NULL; // Debug service.

static int debug=FALSE; // Flag to indicate if debug messages should be echoed to stdout.
static int debug_time = FALSE; // If TRUE, then prepend time to all debug messages.

char testerName[MAX_FNAME]=SIMULATOR;
string build_version;  // This is filled in in main().
extern EVX_TESTER_MODE tester_mode;

DSP_HDR out_buf; // Used a lot in dspio.c, none here. Move me?

IPC_MSG nic_msg;
int alarmSerialNumber = 0; // used to identify an alarm

//State Notification data
extern WORD_LIST state_list_1[MAX_EVX_STATE];
extern WORD_LIST state_list_2[MAX_EVX_STATE];
extern VOID sendNotificationToAll(const WORD cmd);

static void evtc_close(void);
static void utlrt_close(void);

extern const char *GetTesterDir(const char *tester_name);

extern void recordSelectFd(int size, const fd_set *fdset);


////////// Functions:

////////////////////////////////////////////////////////////////////////
/*-h- void cleanup(int exitStatus, int dumpcore)
 *
 *  This function closes files and unpublishes sockets before the
 *  program terminates.
 *   int exitStatus - Status to pass to the exit() call
 *   int dumpCore - Boolean indicating whether to call abort() in order to dump the core
 */

//Both args not used ??
void cleanup_utlnic(int exitStatus, int dumpCore, bool doExit)
    {
    STS sts; //don't use the default die
    logStatusUtlmon(fileCritical, "Cleanup function invoked.  Closing log file, unpublishing services.\n");
    connectSockets[NET_EVENT].unpublish_service(testerName, eDspif, sts);
    connectSockets[EVTC_EVENT].unpublish_service(testerName, eTc, sts);
    connectSockets[TCIF_EVENT].unpublish_service(testerName, eTcif, sts);
    connectSockets[DEVIF_EVENT].unpublish_service(testerName, eEvxioNicif, sts);
    connectSockets[ENVIF_1_EVENT].unpublish_service(testerName, eEnvif_1, sts);
    debugConnSock.unpublish_service(testerName, eDspifDebug, sts);
    connectSockets[NET_EVENT].close();
    connectSockets[EVTC_EVENT].close();
    connectSockets[TCIF_EVENT].close();
    connectSockets[DEVIF_EVENT].close();
    connectSockets[ENVIF_1_EVENT].close();
    debugConnSock.close();

    // send_notification to all, logs the notifications, so do it before closing logs
    sendNotificationToAll(CMD_RESET);
    LTXC::Uxi::StatePublisherImpl::testerRestarted();

    int semkey = master_sync.sem_key();
    int semid  = master_sync.sem_id();
    if (master_sync.destroy() == 0)
    {   logStatusUtlmon(fileCritical, "Destroyed master_sync sem: semkey=0x%x, semid=%d\n", semkey, semid);
    }

    if (doExit)
    {
    if (logFP!=NULL)
        fclose(logFP); // Close log file.
    if (debugFP!=NULL)
        fclose(debugFP);

    if (dumpCore)
        abort();  // It seems Apollo generates signal 19 instead of 6 with this command.

    exit(exitStatus);
    }
    }

////////////////////////////////////////////////////////////////////////
/*-h- void logStatusUtlmon(logDest dest, TEXT *format, ...)
 *
 *  This function takes a variable number of parameters that are
 *  formatted exactly like the printf function.  It prints them
 *  to the log file and one or more DevifDebug service sockets, if any are active.

 *  If the dest variable is debugOnly, then the message is not sent to the log file.
 */

void logStatusUtlmon(logDest dest, const char *format, ...)
    {
    va_list ap;
    TEXT string[256] = "";
    INT  len = 0;

    time_str(string);
    strcat(string, " ");
    len = strlen(string);

    va_start(ap,format);
    vsnprintf(&string[len], 256 - len - 1, format, ap);
    va_end(ap);

    if (logFP!=NULL && (dest == fileCritical || (dest != debugOnly && ftell(logFP)<MAX_LOG_FILE_SIZE*4)))
        fprintf(logFP,string);

    if (dest==dnif)
        {

        DSP_HDR     cmd;
        //        IO_WRITE_T  *p;

        memset(reinterpret_cast<void*>(&cmd), 0, sizeof(DSP_HDR));
        format_dsp_hdr(&cmd, DEV_DSPIF, DEV_STDOUT, IO_WRITE, ALL_LEGAL_HEADS, STS_OK);

        //        p       = (IO_WRITE_T *) cmd.data;
        //        p->seek = 0;

        //        strcpy((char *)p->data, string);

        //        cmd.len = sizeof(IO_WRITE_HDR) + strlen((char *) p->data);

        //        io_commands (&cmd);
        io_write (&cmd, string, 0);
        }

    if (debugFP!=NULL)  // If bug is connected.
        {
        fputs(string, debugFP);
        fflush(debugFP);
        }
    if (debug)  // If debug, echo to stdout.
        {
        printf("%s", string);
        fflush(stdout);
        }
    }

////////////////////////////////////////////////////////////////////////
/*-h- void logObject(logDest dest, TEXT *string, OBJECT *obj)
 *
 *  This function provides a pretty format for objects printed to the debug stream.
 */

void logObject(logDest dest, const char *string, OBJECT *obj)
    {
    if (debugFP==NULL && !debug && dest==debugOnly)  // Quick exit.
        return;

    logStatusUtlmon(dest, "%s object=%d (%d:%d), event=%s\n", string,
              obj->obj_num.num, obj->obj_num.obj.tag, obj->obj_num.obj.id, 
              events[obj->event]);
    }

////////////////////////////////////////////////////////////////////////
/*-h- void logDSP_MSG(logDest dest, TEXT *string, DSP_MSG *msg)
 *
 *  This function provides a pretty format for DSP_MSGs printed to the debug stream.
 */

void logDSP_MSG(logDest dest, const char *string, DSP_HDR *msg)
    {
    if (debugFP == NULL && !debug && dest == debugOnly)  // Quick exit.
        return;

    stringstream str;

    if (msg->source < DEV_MAX)
        str << string << " [" << getDSP_MSGDeviceName(msg->source) << ", ";
    else
        str << string << " [" << msg->source << " (" << tag(msg->source) << ":" << id(msg->source) << "), ";

    if (msg->dest < DEV_MAX)
        str << getDSP_MSGDeviceName(msg->source) << ", ";
    else
        str << msg->dest << " (" << tag(msg->dest) << ":" << id(msg->dest) << "), ";

    str << dsp_cmd_text(msg->cmd) << ", " << msg->head << ", " << dsp_status_text(msg->status) << ", " << msg->len << ", " << (msg->eoc ? "EOC" : "CONT") << "]\n";

    logStatusUtlmon(dest, "%s", str.str().c_str());
    }

////////////////////////////////////////////////////////////////////////
/*-h- void getArgs(int argc, char *argv[])
 *
 *  Parse the command-line arguments for the tester name.
 */

void getArgs(int argc, char *argv[])
    {
    for (argv++; --argc; argv++)
        {
        if (!strncmp(*argv, "-tester", strlen(*argv)))
            {
            argc--;
            strcpy(testerName, *(++argv));
            }
        else if (!strncmp(*argv, "-debug", strlen(*argv)))
            debug = TRUE;
        else if (!strncmp(*argv, "-dtime", strlen(*argv)))
            debug_time = TRUE;
        else  // Unknown argument.
            {
            fprintf(stderr, "Unknown Argument: %s\n", *argv);
            fprintf(stderr, "\nUsage: utlnic [-tester testerName] [-debug] [-dtime]\n");
            fprintf(stderr, "\n '-tester' specifies a tester name, the default tester is '%s'.\n", SIMULATOR);
            fprintf(stderr, " '-debug' specifies that debug messages should be printed to stdout.\n");
            fprintf(stderr, " '-dtime' specifies that the time should be prepended to debug messages.\n");
            exit(1); // Don't call cleanup because nothing has been done yet.
            }
        }

    // set tester mode from tester name
    if (strcmp(&testerName[strlen(testerName)-3], "sim") == 0)
        tester_mode = EVX_SIM_MODE;
    }

////////////////////////////////////////////////////////////////////////
/*-h- void dispatch_event(void)
 *
 *  Dispatch_event dispatches on event to be processed.
 */

void dispatch_event(void)
    {
    OBJECT *obj;
    COUNT source;
    readType type;
    DSP_HDR msg;

    memset(reinterpret_cast<void*>(&msg), 0, sizeof(DSP_HDR));
    while (TRUE)
        {
        source=wait_for_msg(ANY_EVENT, &obj, &type, &msg); // Block until message available.

        switch (type)
            {
        case openRequest:          // Open request.
            logStatusUtlmon(fileAndDebug, "Open request, source [%s].\n", sources[source]);
            open_request(source);
            break;

        case closeRequest:         // Close request.
            close_request(source, obj);
            break;

        case dataTx:
            dispatch(obj, msg);
            break;
        default:
            logStatusUtlmon(fileAndDebug, "Unknown message type.  Exiting.\n");
            cleanup_utlnic(1, FALSE, true);  // Anticipate restart.
            break;
            }
        }
    }

////////////////////////////////////////////////////////////////////////
/*-h- void close_request(COUNT source, OBJECT *obj)
 *
 *  This function will deallocate memory for an object and list it as unattached.
 */

void close_request(COUNT source, OBJECT *obj)
    {
    OBJECT save_obj;
    STS sts;
    EVX_SESSION_TYPE  evSessionType;
    int save_fd; 
    
    if(obj == NULL)
	return;
    save_obj =  *obj;

    evSessionType = MTP_Client::GetSessionType();
	
    logStatusUtlmon(fileAndDebug, "Closing: object=%d (%d:%d), fd=%d, source=%s\n", 
              obj->obj_num.num, obj->obj_num.obj.tag, obj->obj_num.obj.id, 
              obj->fd, sources[source]);

    if(obj->socket != NULL) {
    	(obj->socket)->close(sts);
    	delete obj->socket;   // Deallocate SOCK_IPC here.
    	obj->socket=NULL;
     }
    	cleanup_c_list(obj, DSP_OBJECT_DOWN);

    if (obj->cleanup)       // Call cleanup routine if it exists.
        (*obj->cleanup)();
    int starting_NicNumExecs = NicNumExecs;
    int starting_TcifNumExecs = TcifNumExecs;

    switch (source)
        {
    case NET_EVENT:
        obj->obj_num.obj.tag=0;
        init_object(obj->obj_num, DST_UNUSED, TYPE_UNDEF, FALSE);
        break;
    case EVTC_EVENT:
	// the session type gets set to EVX_NO_SESSION_TYPE typically before this call is made. In the
	// session type handler (dps_cmds.c) we increment the NicNumExecs variable indicating the creation
	// of evrt or utlrt. But this routine is expected to decrement the variable so there is no state
	// dependancy between the setting of session type and the hang up of the evrt/utlrt process.
    // 32_to_64_porting
        if (NicNumExecs > 1)
            logStatusUtlmon(fileAndDebug, "###### evrt/utlrt close ###### = [%d].[%td: %td]\n", (int)evSessionType, (intptr_t)objects[OBJ_EVTC].socket, (intptr_t)objects[OBJ_EVTC_PWRUP].socket);
        else
            logStatusUtlmon(fileAndDebug, "###### evtc close ###### = [%d].[%td: %td]\n", (int)evSessionType, (intptr_t)objects[OBJ_EVTC].socket, (intptr_t)objects[OBJ_EVTC_PWRUP].socket);
        // Should always have an evtc attached. But if close request comes in
        // with NicNumExecs less than two, then evtc died.
        if (NicNumExecs > 0)
            NicNumExecs--;
        if (NicNumExecs < 1)
            {
            objects[OBJ_EVTC].attached  = FALSE;
            sendNotificationToAll(CMD_EVTC_DISCONNECTED);
            }
         break;
    case TCIF_EVENT:
	// the session type gets set to EVX_NO_SESSION_TYPE typically before this call is made. In the
	// session type handler (dps_cmds.c) we increment the TcifNumExecs variable indicating the creation
	// of evrt or utlrt. But this routine is expected to decrement the variable so there is no state
	// dependancy between the setting of session type and the hang up of the evrt/utlrt process.
    // 32_to_64_porting
        if (TcifNumExecs > 1)
            logStatusUtlmon(fileAndDebug, "###### TCIF_EVENT: evrt/utlrt close ###### = [%d].[%td: %td]\n", (int)evSessionType, (intptr_t)objects[OBJ_EVTC].socket, (intptr_t)objects[OBJ_TCIF_PWRUP].socket);
        else
            logStatusUtlmon(fileAndDebug, "###### TCIF_EVENT: evtc close ###### = [%d].[%td: %td]\n", (int)evSessionType, (intptr_t)objects[OBJ_EVTC].socket, (intptr_t)objects[OBJ_TCIF_PWRUP].socket);
        // Should always have an evtc attached. But if close request comes in
        // with TcifNumExecs less than two, then evtc died.
        if (TcifNumExecs > 0)
            TcifNumExecs--;
        if (TcifNumExecs < 1)
            {
            objects[OBJ_TCIF].attached  = FALSE;
            }
        break;
    case DEVIF_EVENT:
        objects[OBJ_DEVIF].attached=objects[OBJ_OCSOUT].attached=FALSE;
//         objects[OBJ_OCSIN].attached=objects[OBJ_OCS].attached=FALSE;
        objects[OBJ_STDIN].attached=objects[OBJ_STDOUT].attached=FALSE;
        objects[OBJ_STDHDR].attached=objects[OBJ_DLIST].attached=FALSE;
//         objects[OBJ_ERRIN].attached=objects[OBJ_ERROUT].attached=FALSE;
        objects[OBJ_BOOTUP_MSG].attached=objects[OBJ_STDERR].attached=FALSE;
//         objects[OBJ_SYSHDR].attached=FALSE
        objects[OBJ_ERROR_TOOL].attached=objects[OBJ_SUM].attached=FALSE;
        objects[OBJ_FILE_1].attached=objects[OBJ_FILE_2].attached=FALSE;
        break;
    case ENVIF_1_EVENT:
        objects[OBJ_ENVIF_1].attached  = FALSE;
        break;
    default:
        logStatusUtlmon(fileAndDebug, "Unknown source in close_request: [%d]\n", source);
        cleanup_utlnic(1, FALSE, true); // Exit with hopes of restart.
        break;
        }

    FD_CLR(obj->fd, &fdSets[ANY_EVENT]);  // Clear closed socket's fd from active sets.
    FD_CLR(obj->fd, &fdSets[source]);

    logStatusUtlmon(fileAndDebug, "Close Request, session type = [%d].\n", (int)evSessionType);
    logObject(fileAndDebug, "Object closed:", &save_obj);

    //Clear the State Notification list
    for (int i=0;i<MAX_EVX_STATE;i++)
	{
	state_list_1[i].del_elem(save_obj.obj_num.num);
	state_list_2[i].del_elem(save_obj.obj_num.num);
	}

    // Reinstate the evtc object information if evrt/utlrt just closed.
    if ((source == EVTC_EVENT) && (starting_NicNumExecs > 1) && (NicNumExecs < 2))
        {
        logStatusUtlmon(fileAndDebug, "Replacing evrt/utlrt with evtc.\n");
        memcpy(&objects[OBJ_EVTC], &objects[OBJ_EVTC_PWRUP], sizeof(OBJECT));
        // Set the session type back to no session
        MTP_Client::SetSessionType( EVX_NO_SESSION_TYPE );
        }

    // Reinstate the evtc object information if evrt/utlrt just closed.
    if ((source == TCIF_EVENT) && (starting_TcifNumExecs > 1) && (TcifNumExecs < 2))
        {
        logStatusUtlmon(fileAndDebug, "TCIF_EVENT: Replacing evrt/utlrt with evtc.\n");
        memcpy(&objects[OBJ_TCIF], &objects[OBJ_TCIF_PWRUP], sizeof(OBJECT));
        // Set the session type back to no session
        MTP_Client::SetSessionType( EVX_NO_SESSION_TYPE );
        }

    }

////////////////////////////////////////////////////////////////////////
/*-h- void close_tc_files(void)
 *
 *  Close_tc_files walks through the object table and closes any
 *  open tc files.
 */

void close_tc_files(void)
    {
    OBJECT  *obj;
    OBJ_NUM obj_num;

    for (obj_num.num=0; obj_num.num<MAX_OBJECTS; obj_num.num++)
        {
        obj=&objects[obj_num.obj.id];

        if ((obj->flags & TYPE_FILE) && (obj->attached == YES))
            {
            fclose(obj->fp);
            obj_num.obj.tag = 0;            /* nullify object tag */
            init_object(obj_num, DST_UNUSED, TYPE_UNDEF, NO);
            }
        }
    }

////////////////////////////////////////////////////////////////////////
/*-h- void dispatch(OBJECT *obj, DSP_MSG msg)
 *
 *      Dispatch sends the current message to the destination contained
 *      in the command part of the message.  If more data is to be
 *      sent, dispatch continues getting messages and sending them
 *      until the entire message block has been sent.  If destination is
 *      DSP80 or a file, the command is handled seperately.
 */

void dispatch(OBJECT *obj, DSP_HDR msg)
    {
    DSP_HDR buf;
    DSP_HDR cmd;
    OBJECT *destObj;
    SOCK_IPC *dest_sock;

    //memset(&buf, 0, sizeof(DSP_HDR));
    destObj=&objects[id(msg.dest)];

    // Check and make sure object exists, if not send back a bad reply
    // if a reply is required.
    if (!destObj->attached)
        {
        if (is_command(msg.cmd) && reply_needed(msg.cmd))
            {
            format_dsp_hdr( &buf, DEV_DSPIF, msg.source, (msg.cmd+1), msg.head, DSP_OBJECT_DOWN);
            dest_sock = objAttached(&objects[id(msg.source)], &buf);
            if ( (tagMatched (&objects[id(msg.source)], &buf)) && dest_sock )
                {
                //            sendReply(&objects[id(msg.source)], &buf);
                sendMsg(&objects[id(msg.source)], &buf, msg_cmd);
                }
            }

        logDSP_MSG(fileAndDebug, "Destination not attached.  Unable to send:", &msg);
        logObject(fileAndDebug,  "  To:", obj);
        gobble(&msg);
        return;
        }

    if (id(msg.dest) >= MAX_OBJECTS)   // Make sure that the object id is less than MAX_OBJECTS.
        {
        if (is_command(msg.cmd) && reply_needed(msg.cmd))
            {
            format_dsp_hdr( &buf, DEV_DSPIF, msg.source, (msg.cmd + 1), msg.head, DSP_BAD_OBJECT_ID);
            //            sendReply(&objects[id(msg.source)], &buf);
            dest_sock = objAttached(&objects[id(msg.source)], &buf);
            if ( (tagMatched (&objects[id(msg.source)], &buf)) && dest_sock )
                {
                sendMsg(&objects[id(msg.source)], &buf, msg_cmd);
                }
            }
        logDSP_MSG(fileAndDebug, "Destination id is greater then MAX_OBJECTS.  Unable to send:", &msg);
        logObject(fileAndDebug,  "  To:", obj);
        gobble(&msg);
        return;
        }


    // Make sure that the tag of the destination is the same as the tag of the object number.

    if (tag(msg.dest) != destObj->obj_num.obj.tag)
        {
        if (is_command(msg.cmd) && reply_needed(msg.cmd))
            {
            format_dsp_hdr(&buf, DEV_DSPIF, msg.source, (msg.cmd + 1), msg.head, DSP_BAD_OBJECT);
            //            sendReply(&objects[id(msg.source)], &buf);
            dest_sock = objAttached(&objects[id(msg.source)], &buf);
            if ( (tagMatched (&objects[id(msg.source)], &buf)) && dest_sock )
                {
                sendMsg(&objects[id(msg.source)], &buf, msg_cmd);
                }
            }

        logDSP_MSG(fileAndDebug, "Destination tag != object tag.  Unable to send:", &msg);
        logObject(fileAndDebug,  "  To:", obj);
        gobble(&msg);
        return;
        }

    if (destObj->dst == DST_DSPIF)     // If destination is dspif or a file or a pad, process it now.
        {
        dspif_commands(obj,&msg);
        return;
        }

    if (destObj->dst == DST_IO)
        {
        io_commands(&msg);
        return;
        }

    dest_sock = objAttached (destObj, &msg);
    if (dest_sock)
        sendMsg(destObj, &msg, msg_relay);   // Send message on to destination, sending entire block if more data.

    cmd=msg;
	while (!cmd.eoc)
        {
        if (!readMsg(obj, &cmd))
            {  // If can't read continuation...
            format_dsp_hdr(&buf, msg.source, msg.dest, CMD_BAD_DATA,
                           msg.head, DSP_OBJECT_DOWN);
            //            sendReply(destObj, &buf); // Send error to waiting process.
            dest_sock = objAttached(destObj, &buf);
            if ( (tagMatched (destObj, &buf)) && dest_sock )
                {
                sendMsg(destObj, &buf, msg_cmd);
                }
            close_request(obj->event, obj);  // Close it.
            return;
            }

        if (cmd.cmd != CMD_DATA)
            {
            logStatusUtlmon(fileAndDebug, "Non-data cmd in continuation.\n");
            cmd.cmd = CMD_BAD_DATA;
            }

        cmd.source = obj->obj_num.num;

        dest_sock = objAttached (&objects[id(cmd.dest)], &cmd);
        if (dest_sock)
            sendMsg(&objects[id(cmd.dest)], &cmd, msg_relay);
        }
    }

////////////////////////////////////////////////////////////////////////
/*-h- BOOL readMsg(OBJECT *obj, DSP_MSG *msg)
 *
 *  Read in a DSP_MSG from an object.
 */

BOOL readMsg(OBJECT *obj, DSP_HDR *msg)
    {
    STS sts;
    C_LIST      *cl;
    SOCK_IPC *source;

    source=obj->socket;
    if (source == NULL)
        return(FALSE);
    
    sts.clear();

    //    msgin.get_msg(source, *msg, sts);
    nic_msg.read_msg(source, *msg, sts);
    
    if (!sts.ok())
        return(FALSE);
    else
        {   // msg is a dsp_msg.
        logDSP_MSG(debugOnly, "Received:", msg);
        logObject(debugOnly,  "  From:", obj);

        //set the message source based on which socket it is from, so when the reply comes,
        //utlnic knows where to send reply
        //if (obj->event==NET_EVENT)
            msg->source=obj->obj_num.num;

        if (!is_command(msg->cmd))   //  If this is a reply, delete it from the appropriate cmd list.
            {
            cl=search_c_list(obj, msg->dest, msg->source, msg->cmd-1, msg->head);
            if (cl)
                del_from_c_list(obj, cl);
            else
                {
                logStatusUtlmon(fileAndDebug, "No cmd to match reply(%s) in c_list.\n", dsp_cmd_text(msg->cmd));
                dump_c_list(obj);
                }
            }
        return(TRUE);
        }
    }
////////////////////////////////////////////////////////////////////////
/*-h- void registerFD(int fd, int event, readType type, int object)
 *
 *  Load the fdSets and fdConvert structure when a new object is made.
 */

void registerFD(int fd, int event, readType type, int object)
    {
    //fdConvert was defined as fdConvert[MAX_DESCRIPTORS], thus this scheck has
    //been added on to prevent utlnic from crashing, in case fd exceeds the value
    //of MAX_DESCRIPTORS.
    if (fd >= MAX_DESCRIPTORS)
        {
        logStatusUtlmon(fileAndDebug, "Connect refused: No. of File Descriptors exceeds MAX_DESCRIPTORS.\n");
        }
    else
        {
        FD_SET(fd,&fdSets[ANY_EVENT]);
        /// I can't get Purify to shut up about a UMR on the next line even if
        /// I set fdSetsMax[ANY_EVENT]=0; in main().  I KNOW this is init'd to
        /// zero, so I'm going to supress the UMR.
        fdSetsMax[ANY_EVENT]=LTX_MAX(fd,fdSetsMax[ANY_EVENT]);

        FD_SET(fd,&fdSets[event]);
        fdSetsMax[event]=LTX_MAX(fd,fdSetsMax[event]);
        
        fdConvert[fd].type=type;
        fdConvert[fd].source=event;
        fdConvert[fd].object=object;
        }
    }

////////////////////////////////////////////////////////////////////////
/*-h- void init_objects( void )
 *
 *  Init_objects initializes the object table for pre-defined objects.
 *  Note that for physical devices, the object number is the device number.
 */

void init_objects( void )
    {
    OBJ_NUM     obj_num;

    obj_num.num = OBJ_NET;            // Initialize the objects table.
    init_object (obj_num, DST_SOCKET, TYPE_SOCKET, NO);

    obj_num.num = OBJ_DSPIF;
    init_object(obj_num, DST_DSPIF, TYPE_DSPIF, YES);

    obj_num.num = OBJ_EVTC;
    init_object(obj_num, DST_SOCKET, TYPE_SOCKET, NO);
    objects[OBJ_EVTC].cleanup = evtc_close;

    obj_num.num = OBJ_TCIF;
    init_object(obj_num, DST_SOCKET, TYPE_SOCKET, NO);
    /*objects[OBJ_TCIF].cleanup = evtc_close;*/ //evtc_close only needs to be called once
    
    obj_num.num = OBJ_DEVIF;
    init_object(obj_num, DST_SOCKET, TYPE_SOCKET, NO);

    obj_num.num = OBJ_ENVIF_1;
    init_object(obj_num, DST_SOCKET, TYPE_SOCKET, NO);

    obj_num.num = OBJ_IO;
    init_object(obj_num, DST_IO, TYPE_IO, YES);

    obj_num.num = OBJ_FILE_1;
    init_object(obj_num, DST_SOCKET, TYPE_SOCKET, NO);
    
    obj_num.num = OBJ_FILE_2;
    init_object(obj_num, DST_SOCKET, TYPE_SOCKET, NO);
    
//     obj_num.num = OBJ_OCS;
//     init_object(obj_num, DST_IO, (TYPE_OCS | TYPE_SOCKET), NO);

    // Should the next 2 be TYPE_PAD or TYPE_OCS?

//     obj_num.num = OBJ_OCSIN;
//     init_object(obj_num, DST_IO, (TYPE_PAD | TYPE_SOCKET), NO);

    obj_num.num = OBJ_OCSOUT;
    init_object(obj_num, DST_IO, (TYPE_PAD | TYPE_SOCKET), NO);

    obj_num.num = OBJ_STDIN;
    init_object(obj_num, DST_IO, (TYPE_PAD | TYPE_SOCKET), NO);

    obj_num.num = OBJ_STDOUT;
    init_object(obj_num, DST_IO, (TYPE_PAD | TYPE_SOCKET), NO);

    obj_num.num = OBJ_BOOTUP_MSG;
    init_object(obj_num, DST_IO, (TYPE_PAD | TYPE_SOCKET), NO);/* New for enVision++ */

    obj_num.num = OBJ_DLIST;
    init_object(obj_num, DST_IO, (TYPE_PAD | TYPE_SOCKET), NO);/* New for enVision++ */

    obj_num.num = OBJ_STDHDR;
    init_object(obj_num, DST_IO, (TYPE_PAD | TYPE_SOCKET), NO);

//     obj_num.num = OBJ_SYSHDR;
//     init_object(obj_num, DST_IO, (TYPE_PAD | TYPE_SOCKET), NO);

//     obj_num.num = OBJ_ERRIN;
//     init_object(obj_num, DST_IO, (TYPE_PAD | TYPE_SOCKET), NO);

//     obj_num.num = OBJ_ERROUT;
//     init_object(obj_num, DST_IO, (TYPE_PAD | TYPE_SOCKET), NO);

    obj_num.num = OBJ_STDERR;
    init_object(obj_num, DST_IO, (TYPE_PAD | TYPE_SOCKET), NO);/* New for enVision++ */

    obj_num.num = OBJ_SUM;
    init_object(obj_num, DST_IO, (TYPE_PAD | TYPE_SOCKET), NO);/* New for enVision++ */

    obj_num.num = OBJ_ERROR_TOOL;
    init_object(obj_num, DST_SOCKET, TYPE_SOCKET, NO);/* New for enVision++ */
    

    // Initialize the rest of the objects to type = UNUSED and attached = NO.

    for (obj_num.num=FIRST_UNDEFINED_OBJ; obj_num.num<MAX_OBJECTS; obj_num.num++)
        init_object(obj_num, DST_UNUSED, TYPE_UNDEF, NO);

    src_to_id[NET_EVENT]    = OBJ_NET;    // Initialize the event count source to object table.
    src_to_id[EVTC_EVENT]   = OBJ_EVTC;
    src_to_id[TCIF_EVENT]   = OBJ_TCIF;
    src_to_id[DEVIF_EVENT]  = OBJ_DEVIF;
    src_to_id[ENVIF_1_EVENT]  = OBJ_ENVIF_1;

    // Create the connect sockets for network, evtc, evxio, dlog, and pif.

    connectSockets[NET_EVENT].make_connect_sock(eDspif);
    connectSockets[NET_EVENT].publish_service(testerName, eDspif);
    listen(connectSockets[NET_EVENT].sid(), 5);
    logStatusUtlmon(fileAndDebug, "NETConnSock: SID=%d.\n", connectSockets[NET_EVENT].sid());
    objects[OBJ_NET].event=NET_EVENT;

    connectSockets[EVTC_EVENT].make_connect_sock(eTc);
    connectSockets[EVTC_EVENT].publish_service(testerName, eTc);
    listen(connectSockets[EVTC_EVENT].sid(), 5);
    logStatusUtlmon(fileAndDebug, "EVTCConnSock: SID=%d.\n", connectSockets[EVTC_EVENT].sid());
    objects[OBJ_EVTC].event=EVTC_EVENT;

    connectSockets[TCIF_EVENT].make_connect_sock(eTcif);
    connectSockets[TCIF_EVENT].publish_service(testerName, eTcif);
    listen(connectSockets[TCIF_EVENT].sid(), 5);
    logStatusUtlmon(fileAndDebug, "EVTCMainConnSock: SID=%d.\n", connectSockets[TCIF_EVENT].sid());
    objects[OBJ_TCIF].event=TCIF_EVENT;
    
    connectSockets[DEVIF_EVENT].make_connect_sock(eEvxioNicif);
    connectSockets[DEVIF_EVENT].publish_service(testerName, eEvxioNicif);
    listen(connectSockets[DEVIF_EVENT].sid(), 5);
    logStatusUtlmon(fileAndDebug, "DEVIFConnSock: SID=%d.\n", connectSockets[DEVIF_EVENT].sid());
    objects[OBJ_DEVIF].event=DEVIF_EVENT;
//     objects[OBJ_OCS].event=DEVIF_EVENT;
//     objects[OBJ_OCSIN].event=DEVIF_EVENT;
    objects[OBJ_OCSOUT].event=DEVIF_EVENT;
    objects[OBJ_STDIN].event=DEVIF_EVENT;
    objects[OBJ_STDOUT].event=DEVIF_EVENT;
    objects[OBJ_STDHDR].event=DEVIF_EVENT;
//     objects[OBJ_SYSHDR].event=DEVIF_EVENT;//I will hopefully remove this
//     objects[OBJ_ERRIN].event=DEVIF_EVENT;//I will hopefully remove this
//     objects[OBJ_ERROUT].event=DEVIF_EVENT;//I will hopefully remove this
    objects[OBJ_BOOTUP_MSG].event=DEVIF_EVENT;
    objects[OBJ_DLIST].event=DEVIF_EVENT;
    objects[OBJ_STDERR].event=DEVIF_EVENT;
    objects[OBJ_SUM].event=DEVIF_EVENT;
    objects[OBJ_ERROR_TOOL].event=DEVIF_EVENT;
    objects[OBJ_FILE_1].event=DEVIF_EVENT;
    objects[OBJ_FILE_2].event=DEVIF_EVENT;

    debugConnSock.make_connect_sock(eDspifDebug);
    debugConnSock.publish_service(testerName, eDspifDebug);
    listen(debugConnSock.sid(), 5);
    logStatusUtlmon(fileAndDebug, "DebugConnSock: SID=%d.\n", debugConnSock.sid());
    FD_SET(debugConnSock.sid(), &fdSets[ANY_EVENT]);
    fdSetsMax[ANY_EVENT]=LTX_MAX(debugConnSock.sid(), fdSetsMax[ANY_EVENT]);

    logStatusUtlmon(fileAndDebug, "About to open ENVIF_1 connection socket.\n");
    connectSockets[ENVIF_1_EVENT].make_connect_sock(eEnvif_1);
    connectSockets[ENVIF_1_EVENT].publish_service(testerName, eEnvif_1);
    listen(connectSockets[ENVIF_1_EVENT].sid(), 5);
    logStatusUtlmon(fileAndDebug, "ENVIF_1ConnSock: SID=%d.\n", connectSockets[ENVIF_1_EVENT].sid());
    objects[OBJ_ENVIF_1].event=ENVIF_1_EVENT;

    registerFD(connectSockets[NET_EVENT].sid(), NET_EVENT, openRequest, 0);
    registerFD(connectSockets[EVTC_EVENT].sid(), EVTC_EVENT, openRequest, 0);
    registerFD(connectSockets[TCIF_EVENT].sid(), TCIF_EVENT, openRequest, 0);
    registerFD(connectSockets[DEVIF_EVENT].sid(), DEVIF_EVENT, openRequest, 0);
    registerFD(connectSockets[ENVIF_1_EVENT].sid(), ENVIF_1_EVENT, openRequest, 0);
    }

////////////////////////////////////////////////////////////////////////
/*-h- void init_object(OBJ_NUM obj_num, COUNT dst, WORD flags, BOOL attached)
 *
 *      OBJ_NUM obj_num     - object to initialize
 *      COUNT   dst         - how to dispatch to object
 *      WORD    flags       - flags describing type
 *      BOOL    attached    - whether actual object is alive
 *   Init_object initializes objects[obj_num.obj.id].
 */

void init_object(OBJ_NUM obj_num, COUNT dst, WORD flags, BOOL attached)
    {
    OBJ_LIST    *list;
    OBJECT      *obj;
    OBJ_LIST    *o;

    obj = &objects[obj_num.obj.id];

    obj->obj_num=obj_num;
    obj->dst=dst;
    obj->flags=flags;
    obj->attached=attached;
    obj->fp=NULL;

    obj->socket=NULL;
    obj->event=ANY_EVENT;
    obj->cleanup=NULL;

    for (list=obj->list; list; )
        {
        o=list;
        list=list->next;
        free(o);
        }

    obj->list=NULL;
    }

////////////////////////////////////////////////////////////////////////
/*-h- void open_request(COUNT source)
 *
 *  Open_request responds to a request to open a mailbox
 *  channel.  Currently it always accepts the request.
 */

void open_request(COUNT source)
    {
    OBJ_NUM     obj_num;
    int temp=0;
    OBJECT *obj=NULL; // Need for printing.
    int optval=120000;
    EVX_SESSION_TYPE  evSessionType;

    evSessionType = MTP_Client::GetSessionType();
    
    switch (source)
        {
    case NET_EVENT:
        temp=accept(connectSockets[NET_EVENT].sid(),0,0);
        if (temp == -1)
	    {
            logStatusUtlmon(fileAndDebug, "FAILED Connection on Net.  Failed on fd [%d].\n",temp);
	    return;
	    }
	setsockopt(temp, SOL_SOCKET, SO_SNDBUF, (char *)&optval, sizeof(int));
        obj_num=new_object_num();
        registerFD(temp, NET_EVENT, dataTx, obj_num.obj.id);
        init_object(obj_num, DST_SOCKET, TYPE_SOCKET, TRUE);
        objects[obj_num.obj.id].socket=new SOCK_IPC(temp);
        objects[obj_num.obj.id].event=NET_EVENT;
        objects[obj_num.obj.id].fd=temp;
        obj=&objects[obj_num.obj.id];
        logStatusUtlmon(debugOnly, "New Connection on service Net.  Acceptd on fd [%d].\n",temp);
        break;
    case EVTC_EVENT:
        temp=accept(connectSockets[EVTC_EVENT].sid(),0,0);
        if (temp == -1)
	    {
            logStatusUtlmon(fileAndDebug, "FAILED Connection on Evtc.  Failed on fd [%d].\n",temp);
	    return;
	    }
        // 32_to_64_porting
        logStatusUtlmon(fileAndDebug, "###### evtc open ###### FID[%d] Session[%d].[%td: %td]\n",(int)objects[OBJ_EVTC].fd, (int)evSessionType, (intptr_t)objects[OBJ_EVTC].socket, (intptr_t)objects[OBJ_EVTC_PWRUP].socket);
        registerFD(temp, EVTC_EVENT, dataTx, OBJ_EVTC);
        objects[OBJ_EVTC].attached=TRUE;
        stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "OBJ_EVTC attached is true  (1 of 4 conditions for isTesterReady())" << endl;
        objects[OBJ_EVTC].fd=temp;
        objects[OBJ_EVTC].socket=new SOCK_IPC(temp);
        logStatusUtlmon(debugOnly, "New Connection on service Evtc.  Acceptd on fd [%d].\n",temp);
        obj=&objects[OBJ_EVTC];
        // If we're connecting evtc with no session, copy evtc info to
        // OBJ_EVTC_PWRUP also
        if (evSessionType == EVX_NO_SESSION_TYPE) // evtc startup... save state
            {
            logStatusUtlmon(fileAndDebug, "*****setting evtc_pwrup ***** = [%d]\n", (int)evSessionType);
            sendNotificationToAll(CMD_EVTC_CONNECTED);
            memcpy(&objects[OBJ_EVTC_PWRUP], &objects[OBJ_EVTC], sizeof(OBJECT));
            }
        else if (evSessionType == EVX_UNISON_SESSION_TYPE)   // This is the evrt starting.
            {
            logStatusUtlmon(fileAndDebug, "*****setting utlrt ***** = [%d]\n", (int)evSessionType);
            objects[OBJ_EVTC].cleanup = utlrt_close;
            MTP_Client::SetSessionType( EVX_UNISON_SESSION_TYPE );
            }
        break;
    case TCIF_EVENT:
        temp=accept(connectSockets[TCIF_EVENT].sid(),0,0);
        if (temp == -1)
	    {
            logStatusUtlmon(fileAndDebug, "TCIF_EVENT: FAILED Connection on Evtc.  Failed on fd [%d].\n",temp);
	    return;
	    }
        // 32_to_64_porting
        logStatusUtlmon(fileAndDebug, "###### evtc open ###### FID[%d] Session[%d].[%td: %td]\n",(int)objects[OBJ_TCIF].fd, (int)evSessionType, (intptr_t)objects[OBJ_TCIF].socket, (intptr_t)objects[OBJ_TCIF_PWRUP].socket);
        registerFD(temp, TCIF_EVENT, dataTx, OBJ_TCIF);
        objects[OBJ_TCIF].attached=TRUE;
        objects[OBJ_TCIF].fd=temp;
        objects[OBJ_TCIF].socket=new SOCK_IPC(temp);
        logStatusUtlmon(debugOnly, "New Connection on service Evtc.  Acceptd on fd [%d].\n",temp);
        obj=&objects[OBJ_TCIF];
        // If we're connecting evtc with no session, copy evtc info to
        // OBJ_TCIF_PWRUP also
        if (evSessionType == EVX_NO_SESSION_TYPE) // evtc startup... save state
            {
            logStatusUtlmon(fileAndDebug, "*****setting tcif_pwrup ***** = [%d]\n", (int)evSessionType);
            memcpy(&objects[OBJ_TCIF_PWRUP], &objects[OBJ_TCIF], sizeof(OBJECT));
            }
        else if (evSessionType == EVX_UNISON_SESSION_TYPE)   // This is the evrt starting.
            {
            logStatusUtlmon(fileAndDebug, "*****setting utlrt ***** = [%d]\n", (int)evSessionType);
            objects[OBJ_TCIF].cleanup = utlrt_close;
            MTP_Client::SetSessionType( EVX_UNISON_SESSION_TYPE );
            }
        break;
    case DEVIF_EVENT:
        temp=accept(connectSockets[DEVIF_EVENT].sid(),0,0);
        if (temp == -1)
	    {
            logStatusUtlmon(fileAndDebug, "FAILED Connection on UtlioUtlif.  Failed on fd [%d].\n",temp);
	    return;
	    }
        registerFD(temp, DEVIF_EVENT, dataTx, OBJ_DEVIF);
        objects[OBJ_DEVIF].fd=temp;
        stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "OBJ_DEVIF attached is true  (1 of 4 conditions for isTesterReady())" << endl;
        objects[OBJ_DEVIF].attached=objects[OBJ_SUM].attached=TRUE;
        objects[OBJ_STDERR].attached=objects[OBJ_OCSOUT].attached=TRUE;
        objects[OBJ_STDIN].attached=objects[OBJ_STDOUT].attached=TRUE;
        objects[OBJ_STDHDR].attached=objects[OBJ_ERROR_TOOL].attached=TRUE;
        objects[OBJ_FILE_1].attached=objects[OBJ_FILE_2].attached=TRUE;
        objects[OBJ_BOOTUP_MSG].attached=objects[OBJ_DLIST].attached=TRUE;
        objects[OBJ_DEVIF].socket=new SOCK_IPC(temp);
        objects[OBJ_STDERR].socket=objects[OBJ_OCSOUT].socket=objects[OBJ_DEVIF].socket;
        objects[OBJ_STDIN].socket=objects[OBJ_STDOUT].socket=objects[OBJ_DEVIF].socket;
        objects[OBJ_STDHDR].socket=objects[OBJ_ERROR_TOOL].socket=objects[OBJ_DEVIF].socket;
        objects[OBJ_FILE_1].socket=objects[OBJ_FILE_2].socket=objects[OBJ_DEVIF].socket;
        objects[OBJ_BOOTUP_MSG].socket=objects[OBJ_DLIST].socket=objects[OBJ_DEVIF].socket;
        objects[OBJ_SUM].socket=objects[OBJ_DEVIF].socket;
        logStatusUtlmon(debugOnly, "New Connection on service UtlioUtlif.  Acceptd on fd [%d].\n",temp);
        obj=&objects[OBJ_DEVIF];
        break;
     case ENVIF_1_EVENT:
        temp=accept(connectSockets[ENVIF_1_EVENT].sid(),0,0);
        if (temp == -1)
	    {
            logStatusUtlmon(fileAndDebug, "FAILED Connection on Envif_1.  Failed on fd [%d].\n",temp);
	    return;
	    }
        registerFD(temp, ENVIF_1_EVENT, dataTx, OBJ_ENVIF_1);
        objects[OBJ_ENVIF_1].attached=TRUE;
        objects[OBJ_ENVIF_1].fd=temp;
        objects[OBJ_ENVIF_1].socket=new SOCK_IPC(temp);
        logStatusUtlmon(debugOnly, "New Connection on service Envif_1.  Acceptd on fd [%d].\n",temp);
        obj=&objects[OBJ_ENVIF_1];
        break;

   default:
        logStatusUtlmon(fileAndDebug, "Unknown source in open_request: [%d].  Exiting (should restart).\n", source);
        cleanup_utlnic(1, FALSE, true);
        break;
        }
    logStatusUtlmon(fileAndDebug, "Open Request, session type = [%d].\n", (int)evSessionType);
    logObject(debugOnly, "Object opened:", obj);
    }



////////////////////////////////////////////////////////////////////////
// monitor_overflowed_socket
extern "C" void* monitor_overflowed_socket_thread_func(void* pdata);
void* monitor_overflowed_socket_thread_func(void* pdata)
{
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);
    int* pfd = static_cast<int*>(pdata);
    int fd = *pfd;
    delete pfd; // free the memory allocated by the creator thread
    struct timespec sleeptime;
    sleeptime.tv_sec = 0;
    sleeptime.tv_nsec = 10000000; // MAGIC!! 10ms
    int tx_queue = 0;
    // note that it is not really necessary to monitor the tx_queue_overfill_flag
    // since this function is only called when it is set and it is only cleared
    // by this function; it's just a sanity check
    while (tx_queue_overfill_flag[fd])
    {
        int rc = ioctl(fd, TIOCOUTQ, &tx_queue);
        if (rc == 0 && tx_queue <= tx_queue_recovery_threshold)
        {
            logStatusUtlmon(fileCritical, "Socket fd %d reached recovery threshold %d - sync sem %d\n", fd, tx_queue, master_sync.peek());
            master_sync.idle(); // resume allowing program starts
            tx_queue_overfill_flag[fd] = false;
            break;
        }
        if (tx_queue > tx_queue_critical_threshold && master_sync.peek() == 0)
        {
            master_sync.busy();
            logStatusUtlmon(fileCritical, "Socket fd %d reached critical threshold %d but sync sem is idle - reasserting busy state\n", fd, tx_queue);
        }
        nanosleep(&sleeptime, NULL);
    }
    // If the thread is joinable and exits, a pthread_join must be called to
    // clean up resource allocations.
    // Make sure we don't have any memory leaks by detaching first; this also
    // means we don't need a pthread_join but allow for canceling te thread
    // using pthread_join by not making the thread detached from the start.
    pthread_detach(pthread_self()); // make sure there is no memory leak
    pthread_exit(0); // hasta la vista baby!
    return 0;
}


////////////////////////////////////////////////////////////////////////
/*-h- void sendMsg(OBJECT *obj, DSP_MSG *msg)
 *
 *  Sends msg to obj.
 */


SOCK_IPC *getSock(WORD dest)
{
    return objects[id(dest)].socket;
}


/*aln_rebase -- took out enum*/
void sendMsg(OBJECT *obj, DSP_HDR *msg, /*enum endOp*/INT msg_send)
    { // sendMsg
    OBJECT *cl_obj;
    STS sts;
    SOCK_IPC *dest=obj->socket;

    /* socket overflow protection */
    int tx_queue = 0;
    int rc = ioctl(dest->sid(), TIOCOUTQ, &tx_queue);
    if (rc == 0)
    {
        size_t fd = static_cast<size_t>(dest->sid());
        if (fd >= tx_queue_overfill_flag.size())
        {   tx_queue_overfill_flag.resize(fd + min_socket_fd_count);
        }
        if (tx_queue > tx_queue_critical_threshold)
        {
            logStatusUtlmon(fileCritical, "Socket fd %d reached critical threshold %d - discarding data\n", fd, tx_queue);
            logDSP_MSG(fileAndDebug, "Unable to send:", msg);
            logObject(fileAndDebug,  "  To:", obj);
            return;
        }
        if (tx_queue > tx_queue_overfill_threshold && !tx_queue_overfill_flag[fd])
        {   master_sync.busy(); // prevent further program starts
            tx_queue_overfill_flag[fd] = true;
            logStatusUtlmon(fileCritical, "Socket fd %d reached overfill threshold %d - sync sem %d\n", fd, tx_queue, master_sync.peek());
            logDSP_MSG(fileCritical, "Overfill sending:", msg);
            logObject(fileCritical,  "  To:", obj);
            // create the socket monitor thread that will set the idle state when the socket empties
            pthread_t tid;
            pthread_attr_t attr;
            pthread_attr_init(&attr); // initialize with default attributes
            // pass the address of the file descriptor to the new thread which will delete the pointer
            int* pfd = new int;
            *pfd = fd;
            int rval = pthread_create(&tid, &attr, &monitor_overflowed_socket_thread_func, pfd);
            if (rval != 0)
            {   logStatusUtlmon(fileCritical, "Socket fd %d - pthread_create failed to create monitor thread; error code %d\n", fd, rval);
            }
        }
    }
    else
    {
         logStatusUtlmon(fileAndDebug, "Socket fd %d ioctl TIOCOUTQ failed; errno = %d\n", dest->sid(), errno);
    }
    //    if (!obj->attached || !dest)  // Check if attached and dest exists
    //        {
    //        logDSP_MSG(fileAndDebug, "Unable to send:", msg);
    //        logObject(fileAndDebug,  "  Object not attached:", obj);
    //        return;
    //        }
    switch (msg_send)
        {
        case msg_relay:
            nic_msg.relay_msg (dest, *msg, sts);
            break;
        case msg_cmd:
            nic_msg.write_msg (dest, *msg, sts);
            nic_msg.close_write (sts);
            break;
        case msg_data:
            // data prepared before calling.
            nic_msg.close_write (sts);
            break;
        default:
            // Do nothing for now.
            break;
        }
    
    //    msgout.put_msg(dest, *msg, sts); // Send it off.

    if (!sts.ok())
        {
        logDSP_MSG(fileAndDebug, "Unable to send:", msg);
        logObject(fileAndDebug,  "  To:", obj);
        return;
        }

    logDSP_MSG(debugOnly, "Sent:", msg);
    logObject(debugOnly,  "  To:", obj);

    if (is_command(msg->cmd))
        {
        if (reply_needed (msg->cmd))
            {
            if (obj->event==NET_EVENT)
                cl_obj=obj;
            else
                cl_obj=&objects[src_to_id[obj->event]];

            add_to_c_list(cl_obj, msg);
            }
        }
    }

// Return SOCK_IPC * if attached; Otherwise NULL.
SOCK_IPC * objAttached (OBJECT *obj, DSP_HDR *msg)
    {
    SOCK_IPC *dest=obj->socket;

    if (!obj->attached || !dest)  // Check if attached and dest exists
        {
        logDSP_MSG(fileAndDebug, "Unable to send:", msg);
        logObject(fileAndDebug,  "  Object not attached:", obj);
        return NULL;
        }

    return dest;
    }

////////////////////////////////////////////////////////////////////////
/*-h- void sendReply (OBJECT *obj, DSP_MSG *rpl)
 *
 *  Send_reply sends a DSP_MSG reply to the object associated with obj.
 */
/* 
void sendReply (OBJECT *obj, DSP_MSG *rpl)
    {

    if (tag (rpl->dest) != obj->obj_num.obj.tag) // Make sure that the tag of the destination is the
        {                                                                        // same as the tag of the object number.
        logDSP_MSG(fileAndDebug, "dst tag did not match obj tag (sendReply):", rpl);
        return;
        }

    sendMsg(obj, rpl, msg_cmd); // Send message on to destination.
    }
    */

// Return TRUE if tag matched; Otherwise FALSE.
BOOL tagMatched (OBJECT *obj, DSP_HDR *rpl)
    {

    if (tag (rpl->dest) != obj->obj_num.obj.tag) // Make sure that the tag of the destination is the
        {                                                                        // same as the tag of the object number.
        logDSP_MSG(fileAndDebug, "dst tag did not match obj tag (sendReply):", rpl);
        return FALSE;
        }

    return TRUE;
    }

////////////////////////////////////////////////////////////////////////
/*-h- void evtc_close(void)
 *
 *    Evtc_close is the cleanup routine for the evtc.  It is called
 *    whenever the evtc disconnects.
 *
 *    1.  Closes all files that the tc has open
 *    2.  Sends a run done to devif
 */

void evtc_close(void)
    {
    DSP_HDR buf;

    SOCK_IPC * dest_sock;
    
    logStatusUtlmon(fileAndDebug, "Cleaning up for evtc. \n");

    close_tc_files();

    memset(reinterpret_cast<void*>(&buf), 0, sizeof(DSP_HDR));
    // Tell devif so it gets printed to dnif or ocs emulator.
    format_dsp_hdr(&buf, DEV_DSPIF, DEV_DEVIF, TC_RUN_DONE, ALL_LEGAL_HEADS, TC_CRASHED);
    dest_sock = objAttached (&objects[OBJ_DEVIF], &buf);
    if (dest_sock)
        sendMsg(&objects[OBJ_DEVIF], &buf, msg_cmd);
    }


////////////////////////////////////////////////////////////////////////
/*-h- void utlrt_close(void)
 *
 *    Utlrt_close is the cleanup routine for the utlrt.  It is called
 *    whenever the utlrt disconnects.
 *
 *    1. Does nothing at the moment.. place holder.
 */

void utlrt_close(void)
    {
    DSP_HDR buf;

    SOCK_IPC * dest_sock;
    
    logStatusUtlmon(fileAndDebug, "Cleaning up for utlrt. \n");

    }


////////////////////////////////////////////////////////////////////////
/*-h- COUNT wait_for_msg(COUNT waitSource, OBJECT **obj, readType *type, DSP_MSG *msg)
 *
 *  Waits for an incoming DSP_MSG from the source specified in waitSource.
 *  Open and close requests are also taken.  '*obj' will be set to the object
 *  generating the message.  'type' will be set to the type of activity.  'msg'
 *  will be loaded with the DSP_MSG, if any, read.
 */
COUNT wait_for_msg(COUNT waitSource, OBJECT **obj, readType *type, DSP_HDR *msg)
    {
    fd_set fdTemp;
    int j=0, temp=0, k=0, maxfd;
    static int last_j=0;  // need to preserve curr last_j value between proc calls
    char debugArgs[DEBUG_ARGS_SIZE]="";
    struct timeval timeout={10, 0}; // Ten-second timeout.

    do
        {
        memcpy((char *)(&fdTemp),(char *)(&fdSets[waitSource]), sizeof(fd_set));
        // There was a bcopy here , but it is not portable between
	// Solaris 2.5 and 2.4 libraries. C. Richmond 20/02/97

        maxfd = fdSetsMax[waitSource];  // number of last fd in set

        // Wait for activity on sockets.
        recordSelectFd(maxfd+1, &fdTemp);
        select(maxfd+1, &fdTemp, (fd_set *)0, (fd_set *)0, NULL);

        // Find one of active sockets.
        /*
        ** The old loop from 0 to maxfd was causing a starvation problem for
        ** messages from debugger when the TC was sending mucho output to
        ** I/O windows, such that a ^C abort message from the debugger was unable
        ** to get through to the TC to stop running the tp.  (SPR 7623)
        **
        ** The new loop here starts from last_j+1 (the next fd after the
        ** last one used) so that a round-robin-type arrangement is used
        ** where all sockets get a chance to communicate and none can get starved
        ** out.
        */
        for (j = LOOP_INCR(last_j, maxfd); j != last_j; j = LOOP_INCR(j, maxfd))
            {
            if (FD_ISSET(j,&fdTemp))
                break;
            }

        last_j = j;

        if (j==debugConnSock.sid()) // Special case for DebugService connect socket.
            {
            logStatusUtlmon(debugOnly, "Activity on Debug Connect socket.\n");
            temp=accept(debugConnSock.sid(),0,0);
            FD_SET(temp, &fdSets[ANY_EVENT]);
            fdSetsMax[ANY_EVENT]=LTX_MAX(temp, fdSetsMax[ANY_EVENT]);
            debugSock=new SOCK_IPC(temp);

            FD_ZERO(&fdTemp);
            FD_SET(debugSock->sid(),&fdTemp);
            k=select((debugSock->sid())+1, &fdTemp, (fd_set *)0, (fd_set *)0, &timeout); // Wait for open message.
            if (k)  // If opening message arrived.
                read(debugSock->sid(), debugArgs, sizeof(debugArgs));
            else
                {
                logStatusUtlmon(fileAndDebug,"Error: Bug did not register correctly. Bye.\n");
                cleanup_utlnic(1, FALSE, true);
                }

            debugFP=fdopen(debugSock->sid(), "w");
            logStatusUtlmon(debugOnly, "New Connection on service DebugDspif.  Extra args [%s].\n", debugArgs);
            continue;
            }
        else if (debugSock!=NULL)  // If one is already connected.
            {
            if (j==debugSock->sid())  // Only incoming message from there is a close request.
                {
                FD_CLR(temp, &fdSets[ANY_EVENT]);
                delete debugSock;
                debugSock=NULL;
                debugFP=NULL;
                continue;
                }
            }

        if ((*type=fdConvert[j].type)==openRequest)   // Discover type of read.
            return(fdConvert[j].source);
        else // dataTx or close request
            {
            *obj=&objects[fdConvert[j].object];
            if (!readMsg(*obj, msg)) // Close request.
                {
                *type=closeRequest;
                return(fdConvert[j].source);
                }
            else
                return(fdConvert[j].source);
            }
        }
    while (1);
    //return(fdConvert[j].source); // never get here
    }

////////////////////////////////////////////////////////////////////////
/*-h-  int main(int argc, char *argv[])
 *
 *
 */
void utlnicMain(int argc, char *argv[])
    {
    int j=0;
    Calendar cal;
    char logFileName[MAX_PNAME];
    build_version = Cosmos::FileUtil::getVersionString();
    //init out_buf
    memset(reinterpret_cast<void*>(&out_buf), 0, sizeof(DSP_HDR));
    
    for (j=0; j<MAX_SOURCES; j++)
        FD_ZERO(&fdSets[j]);

    getArgs(argc, argv);

    sprintf(logFileName, "%s/%s/log/utlnic.log", LTX_TESTERS, testerName);
    logFP=openLog(logFileName);

    logStatusUtlmon(fileAndDebug, "Utlif-\n%s\n", buildInfo());
    logStatusUtlmon(fileAndDebug, "Current Time: %d:%d.%d, Date: %d/%d/%d\n", cal.get_hour(), cal.get_minute(),
                 cal.get_second(), cal.get_month(), cal.get_day(), cal.get_year());
    logStatusUtlmon(fileAndDebug, "Tester [%s].\n", testerName);

    // create the master synchronization semaphore (SPR:114727)
    int semid = master_sync.create(testerName);
    if (semid >= 0)
    {   logStatusUtlmon(fileAndDebug, "Created master_sync sem: semkey=0x%x, semid=%d, path=%s\n", master_sync.sem_key(), semid, master_sync.path());
    }
    else
    {   logStatusUtlmon(fileCritical, "Failed to create master_sync sem: errno=%d, path=%s\n", errno, master_sync.path());
    }

    // process name change went here dano.

    // Continue with intialization and dispatch loop.
    init_objects();
    utlnic_ready = true;  // flag says that this thread is now available
    LTXC::Uxi::StatePublisherImpl::programLoadProgress(3, "Starting main server");
    
    // enter server loop
    dispatch_event();
    }












