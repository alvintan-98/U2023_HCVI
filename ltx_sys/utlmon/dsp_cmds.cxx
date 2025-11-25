///////////////////////////////////////////////////////////////////////////////
//            Copyright 1985 - 1988, LTX Corporation
// 
//
//  dsp_cmds.c  -  Contains dispatcher and routines for handling commands
//                 to the dspif.
// 
//
// Revision History:
//   2011-02-11  agilliga SPR 133645: Added support for default file filter
//   00-02-29    jhj     LTXun07690: Changed NICIF to get tester mode and
//                       tester tcid.
//   00-01-19    yux     Changed all the cleanup() calls and exit() calls in the
//                       child process to _exit(), because this is safe.
//   98-06-09    pal     Added get_nic_ltxhome
//   98-04-18    alam    Added nicif RPC commands
//   98-04-11    alam    Added support for State Notification
//   96-10-25    sherryl SPR 4422 - Added do_allow_connect.
//   96-10-10    sherryl SPR 4422 - Added do_inq_build_version.
//   96-05-02    bkd     Reworked do_inv_pgm_wait to allow the nicif to handle other
//                          tasks while still waiting for the exec'd program to end.
//                          Added child_wait_reply() routine.  Deleted commented-out
//                          do_summary() and do_inq_status() stuff.  Added
//                          do_clr_wait_pgm() command to clear the waiting_for_pid/
//                          wait_finish_reply flags (to be done when a ^C is processed
//                          by TCIF).
//   03-08-95    dano    Added garlic and holy water to do_inv_pgm* to avoid Zombies.
//   02-08-95    dano    Added do_inv_pgm_wait.
//   06-17-94    dano    Removed support for DSP_SUMMARY: 5.0 Port Note:  Ths DSP command
//                          that invokes this function, DSP_SUMMARY, is generated
//                          by a function called summary() in 'tc_bifs/miscfct.c'.
//                          However, no other function that I could find in the tc
//                          subsystems called summary().  Also, there was no 'summary'
//                          executable in 4.6's /ltx/com.  Consequently, I am commenting
//                          the sucker out.
//   01-25-94    dano    changed include of strings.h to string.h
//   11-19/91    REC     Ansified per ANSI TASK FORCE specs!
//   06-23-89    FLB     Added include of file head_util.h since it is now required
//                           by dsp_msg.h.
//   12-02-88    Dick    - updated to "include/ltx_std.h"
//
#include <cstddef>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <vector>
#include <string>

#include "include/strlib.h"
#include "include/dspif.h"
#include "include/cmds.h" 
#include "include/dsp_cmds.h"  
#include "include/dsp_sts.h"
#include "include/nic_subs.h"
#include "include/cmd_text.h"
#include "include/dsp_cmds.ph"  
#include "include/dsp_main.ph"
#include "util/ltx_trans_path.h"
#include "include/dsp_lib.ph"
#include "mtplib/tcid.hxx"
#include "mtplib/mtp_client.hxx"
#include "mtplib/LockFd.h"
#include "StatePublisherImpl.h"
#include "alarms_def.hxx"
#include "CmiServerMonitor.h"
#include "comm_utils/TraceLog.h"

using namespace std;

extern void logStatusUtlmon(logDest dest, const char *format, ...);

extern "C"
    {
    extern long gethostid (void);
    }
extern char testerName[MAX_FNAME];
extern string build_version;
extern bool ioerror_handled;
extern std::mutex write_io_err_mutex;

extern int NicNumExecs;
extern int TcifNumExecs;


//RPC related data, per head. Head numbers are 1 and 2, and are used for
//the index in the following data. Data for index 0 is unused.
#define MAX_HEADS 2
BOOL is_tester_ready                            = NO;    //for both heads
BOOL is_gem_running[MAX_HEADS+1]                = {NO,NO,NO};
BOOL notify_pause_resume[MAX_HEADS+1]           = {NO,NO,NO};
EVX_TESTER_STATE pause_resume[MAX_HEADS+1]      = {MAX_EVX_TESTER_STATE, MAX_EVX_TESTER_STATE, MAX_EVX_TESTER_STATE};
BOOL is_pgm_loaded[MAX_HEADS+1]                 = {NO,NO,NO};
BOOL is_pgm_running[MAX_HEADS+1]     	        = {NO,NO,NO};


BOOL is_envision_loaded[MAX_HEADS+1]            = {NO,NO,NO};
int user_id[MAX_HEADS+1]                        = {0,0,0};
long host_id[MAX_HEADS+1]                       = {0,0,0};
char load_status_string[MAX_HEADS+1][MAX_PNAME] = {"","",""};
char pgm_name[MAX_HEADS+1][MAX_PNAME]           = {"","",""};
char pgm_path[MAX_HEADS+1][MAX_PNAME]           = {"","",""};
char user_name[MAX_HEADS+1][MAX_PNAME]          = {"","",""};
char user_info[MAX_HEADS+1][MAX_PNAME]          = {"","",""};
char start_time[MAX_HEADS+1][MAX_PNAME]         = {"","",""};
char display[MAX_HEADS+1][MAX_PNAME]            = {"","",""};
EVX_OPERATION_MODE op_mode[MAX_HEADS+1]         = {EVX_ENGINEERING_MODE,
                                                   EVX_ENGINEERING_MODE,
                                                   EVX_ENGINEERING_MODE};
EVX_TESTER_MODE tester_mode                     = EVX_HW_MODE;
EVX_LOAD_STATUS load_status[MAX_HEADS+1]        = {EVX_LOAD_NO_INFO,
                                                   EVX_LOAD_NO_INFO,
                                                   EVX_LOAD_NO_INFO};
pid_t envif_pid[MAX_HEADS+1]                    = {-1, -1, -1};
int tester_tcid                                 = -1;
BOOL is_eimproc_running				= NO;

EVX_SESSION_TYPE allowed_session_type[MAX_HEADS+1] = {EVX_UNISON_SESSION_TYPE,
                                                   EVX_UNISON_SESSION_TYPE,
                                                   EVX_UNISON_SESSION_TYPE};
// The Array is in the following order:
// *_filter[
// enum EVX_SESSION_TYPE
// {
//     EVX_CADENCE_SESSION_TYPE   = 0,
//     EVX_UNISON_SESSION_TYPE    = 1,
//     EVX_BOTH_SESSION_TYPES     = 2,
//     EVX_NO_SESSION_TYPE        = -1
// };
//
// 
const char *default_load_filter[] = {
        "*.(ev[ao]|vti|tp|ev.so)",
        "*.un[ao]", // 133372 02-17-2011 MEM only Unison session type changed for now.
        "*.({ev,un}[ao]|vti|tp|{ev,un,ut}.so)"
};

// NOTE: If you change these strings, please udate TestTool as well. Although these strings work fine
// in Motif, they do not work in the wx version of TestTool.
const char *default_overlay_filter[] = {
        "lib*.(ev[ao]|vti|tp|ev.so)",
        "*.(un[ao])|lib*.({un.,ut}so)", // 133372 02-17-2011 MEM only Unison session type changed for now.
        "lib*.({ev,un}[ao]|vti|tp|{ev,un,ut}.so)"
};


std::vector<std::string> extensionList;
std::vector<std::string> extensionErrorList;


//State Notification data
WORD_LIST state_list_1[MAX_EVX_STATE];
WORD_LIST state_list_2[MAX_EVX_STATE];

//Command Notification data
WORD_LIST command_list_1[EVX_MAX_CMD_NOTIFY];
WORD_LIST command_list_2[EVX_MAX_CMD_NOTIFY];

/*
** globals to keep track of whether we are waiting for an
** exec'd program to finish, and what reply to send when
** it is finished.
*/
int waiting_for_pid = 0;
DSP_HDR *wait_finish_reply = NULL;

// Private function prototypes
VOID child_wait_reply(DSP_HDR *cmd);
VOID do_pgm_wait_done(DSP_HDR *cmd);
VOID do_clr_wait_pgm(DSP_HDR *cmd);
BOOL get_tester_ready_status();

//Prototypes for State Notification
VOID print_routing_table();
VOID sendNotification(OBJECT *obj, DSP_HDR buf, EVX_STATE state); // for relaying
VOID sendNotification(DSP_MSG buf, EVX_STATE state); // for sending a new notification
VOID do_new_notification(OBJECT *obj);
VOID do_append_notification();
VOID do_delete_notification();
VOID do_close_notification();

// Prototypes for Command Notification
VOID print_command_routing_table();
VOID sendCmdNotification(OBJECT *obj, DSP_HDR buf, EVX_NOTIFY_COMMANDS cmd); // for relaying
VOID sendRecipeAvailableNotification(OBJECT *obj, DSP_HDR buf, EVX_NOTIFY_COMMANDS cmd); // for relaying
VOID do_new_command_notification(OBJECT *obj);
VOID do_append_command_notification();
VOID do_delete_command_notification();
VOID do_close_command_notification();

//RPC Functions
void do_set_pgm_loaded();
void do_set_tester_tcid();
void do_set_pgm_running();
void do_set_pgm_load_status();
void do_set_pgm_name();
void do_set_pgm_path();
void do_set_user_info();
void do_set_user_name();
void do_set_user_id();
void do_set_start_time();
void do_set_display();
void do_set_operation_mode();
void do_set_tester_mode();
void do_set_envif_pid();
void do_set_eimproc_running();
void do_is_tester_ready();
void do_is_pgm_loaded();
void do_is_pgm_running();
void do_get_pgm_load_status();
void do_get_tester_tcid();
void do_get_pgm_name();
void do_get_pgm_path();
void do_get_user_info();
void do_get_user_name();
void do_get_user_id();
void do_get_start_time();
void do_get_display();
void do_get_nic_ltxhome();
void do_get_operation_mode();
void do_get_tester_mode();
void do_get_envif_pid();
void do_is_eimproc_running();
void do_get_tester_hostid();
void do_is_gem_running();
void reset_session_info(int);
void do_register_recipe_extension();
void do_unregister_recipe_extension();
void do_validate_recipe_extension();
void do_get_session_type();
void do_get_default_file_filter(void);

vector<BYTE> progRunData;

namespace {
    // If EVXA is fully removed, this notification should occur in StatePublisherImpl::SendTesterStateChanged
    void sendUxiTesterStateChangeNotification(EVX_TESTER_STATE evxState)
    {
        switch (evxState)
        {
            case EVX_TESTER_PAUSED:  LTXC::Uxi::StatePublisherImpl::testerStateChanged(LTXC::Uxi::TesterState::Paused); break;
            case EVX_TESTER_RESUMED: LTXC::Uxi::StatePublisherImpl::testerStateChanged(LTXC::Uxi::TesterState::Resumed); break;
            case EVX_TESTER_POLLING_STARTED: LTXC::Uxi::StatePublisherImpl::testerStateChanged(LTXC::Uxi::TesterState::PollingStarted); break;
            case EVX_TESTER_POLLING_STOPPED: LTXC::Uxi::StatePublisherImpl::testerStateChanged(LTXC::Uxi::TesterState::PollingStopped); break;
        }
    }
    void sendProgRunDoneNotification(OBJECT *obj, DSP_HDR *cmd)
    {
        is_pgm_running[cmd->head] = NO;
	    sendNotification(obj,*cmd,EVX_PROGRAM_RUN_DONE);
        if (notify_pause_resume[cmd->head] == YES)
        {
            notify_pause_resume[cmd->head] = NO;
            // Assemble the message to send
            DSP_MSG the_buf;
            EVX_TESTER_STATE state = pause_resume[cmd->head];
            // destination will be updated by sendNotification()
            format_dsp_hdr((DSP_HDR *) &the_buf, DEV_DSPIF, DEV_DSPIF, CMD_TESTER_STATE_CHANGE, cmd->head, STS_OK);
            the_buf.eoc = TRUE;  // Important: must set EOC
            the_buf.len = sizeof(state);
            memcpy(the_buf.data, &state, sizeof(state));

            // Send the notification
            sendNotification(the_buf,EVX_TESTER_STATE_CHANGE);
            sendUxiTesterStateChangeNotification(state);
            pause_resume[cmd->head] = MAX_EVX_TESTER_STATE;
        }
    }
    bool getProgRunData(int &val)
    {
        if (progRunData.size() < sizeof(int))
            return false;
        memcpy(&val, progRunData.data(), sizeof(int));
        progRunData.erase(progRunData.begin(), progRunData.begin() + sizeof(int));
        return true;
    }
    bool getProgRunData(vector<int> &vecData)
    {
        size_t desiredBytes = vecData.size() * sizeof(int);
        if (progRunData.size() < desiredBytes)
            return false;
        memcpy(vecData.data(), progRunData.data(), desiredBytes);
        progRunData.erase(progRunData.begin(), progRunData.begin() + desiredBytes);
        return true;
    }
    void sendUxiProgRunDone(const int arraySize, const vector<int> &site, const vector<int> &serial, 
                        const vector<int> &swBin, const vector<int> &hwBin, const vector<int> &pass)
    {
        std::vector<LTXC::Uxi::SiteResult> sites(arraySize);
        for (int i = 0; i < arraySize; ++i) {
            sites[i].site    = site[i];
            sites[i].serial  = serial[i];
            sites[i].softBin = swBin[i];
            sites[i].hardBin = hwBin[i];
            switch(pass[i]) {
            case -1: sites[i].pass = LTXC::Uxi::SitePass::Untested; break;
            case 0: sites[i].pass = LTXC::Uxi::SitePass::Fail; break;
            case 1: sites[i].pass = LTXC::Uxi::SitePass::Pass; break;
            default: sites[i].pass = LTXC::Uxi::SitePass::Untested;
            }
        }

        LTXC::Uxi::StatePublisherImpl::programRunDone(sites);
    }
}

//////////////////////////////////////////////////////////////////////// 
/*-h- VOID dspif_commands(SOCK_IPC *sipc,DSP_MSG *cmd) 
**
**     Dspif_commands dispatches a DSP_MSG to routines to handle commands to the
**     dspif.
*/
VOID dspif_commands(OBJECT *obj, DSP_HDR *cmd) 
    {
    DSP_HDR buf;
    //    IPC_MSG ipc_msg;
    STS sts;

    memset(reinterpret_cast<void*>(&buf), 0, sizeof(DSP_HDR));
    //Copy the buffer for State Notification and other RPC
    //commands - shah
    //    SOCK_IPC *sipc = obj->socket;
    //    ipc_msg.read_msg(sipc,cmd,sts);

    SOCK_IPC * dest_sock;
    
    switch (cmd->cmd)
        {
        case CMD_DEBUG:
            do_debug(cmd);
            break;
        case CMD_DEBUG_MSGS:
            do_debug_msgs(cmd);
            break;     
        case CMD_RESET:
            do_reset(cmd);
            break;
        case CMD_SUICIDE:
            do_suicide(cmd);
            break;
        case DSP_INQ_STATUS:
//            do_inq_status(cmd);  //See funcion below.
            break;
        case DSP_INQ_TESTER:
            do_inq_tester(cmd);
            break;
        case DSP_INV_PGM_APOLLO:
            do_inv_pgm_apollo(cmd);
            break;
        case DSP_INV_PGM:
            do_inv_pgm(cmd);
            break;
        case DSP_INV_PGM_WAIT:
            do_inv_pgm_wait(cmd);
            break;
        case DSP_WAIT_PGM_DONE:
            do_pgm_wait_done(cmd);
            break;
        case DSP_CLR_WAIT_PGM:
            do_clr_wait_pgm(cmd);
            break;
        case DSP_GET_TESTER_HOSTID:
            do_get_tester_hostid();
            break;
        case DSP_INQ_BUILD_VERSION:
            do_inq_build_version(cmd);
            break;
        case DSP_ALLOW_CONNECT:
            do_allow_connect(cmd);
            break;
	case DSP_SET_PGM_LOADED:
	case DSP_SET_ENVISION_LOADED:
	    do_set_pgm_loaded();
	    break;
	case DSP_SET_TESTER_TCID:
	    do_set_tester_tcid();
	    break;
	case DSP_SET_PGM_RUNNING:
        {
            std::lock_guard<std::mutex> guard(write_io_err_mutex);
            ioerror_handled = false;
        }
	    do_set_pgm_running();
	    break;
        case DSP_SET_PGM_LOAD_STATUS:
            do_set_pgm_load_status();
            break;
	case DSP_SET_PGM_NAME:
	    do_set_pgm_name();
	    break;
	case DSP_SET_PGM_PATH:
	    do_set_pgm_path();
	    break;
	case DSP_SET_USER_INFO:
	    do_set_user_info();
	    break;
	case DSP_SET_USER_NAME:
	    do_set_user_name();
	    break;
	case DSP_SET_USER_ID:
	    do_set_user_id();
	    break;
	case DSP_SET_START_TIME:
	    do_set_start_time();
	    break;
	case DSP_SET_DISPLAY:
	    do_set_display();
	    break;
	case DSP_SET_OPERATION_MODE:
	    do_set_operation_mode();
	    break;
	case DSP_SET_TESTER_MODE:
	    do_set_tester_mode();
	    break;
	case DSP_SET_ENVIF_PID:
	    do_set_envif_pid();
	    break;
	case DSP_SET_EIMPROC_RUNNING:
	    do_set_eimproc_running();
	    break;
	case DSP_IS_TESTER_READY:
	    do_is_tester_ready();
	    break;
        case DSP_IS_PGM_LOADED:
	case DSP_IS_ENVISION_LOADED:
        case DSP_IS_TESTER_LOADED:
	    do_is_pgm_loaded();
	    break;
	case DSP_IS_PGM_RUNNING:
	    do_is_pgm_running();
	    break;
        case DSP_GET_PGM_LOAD_STATUS:
            do_get_pgm_load_status();
            break;
	case DSP_GET_TESTER_TCID:
	    do_get_tester_tcid();
	    break;
	case DSP_GET_PGM_NAME:
	    do_get_pgm_name();
	    break;
	case DSP_GET_PGM_PATH:
	    do_get_pgm_path();
	    break;
	case DSP_GET_USER_INFO:
	    do_get_user_info();
	    break;
	case DSP_GET_USER_NAME:
	    do_get_user_name();
	    break;
	case DSP_GET_USER_ID:
	    do_get_user_id();
	    break;
	case DSP_GET_START_TIME:
	    do_get_start_time();
	    break;
	case DSP_GET_DISPLAY:
	    do_get_display();
	    break;
	case DSP_GET_NIC_LTXHOME:
	    do_get_nic_ltxhome();
	    break;
	case DSP_GET_OPERATION_MODE:
	    do_get_operation_mode();
	    break;
	case DSP_GET_TESTER_MODE:
	    do_get_tester_mode();
	    break;
	case DSP_GET_ENVIF_PID:
	    do_get_envif_pid();
	    break;
	case DSP_IS_EIMPROC_RUNNING:
	    do_is_eimproc_running();
	    break;
	case DSP_GET_SESSION_TYPE:
	    do_get_session_type();
	    break;
	case DSP_IS_GEM_RUNNING:
	    do_is_gem_running();
	    break;
	case DSP_REGISTER_RECIPE_EXTENSION:
	    do_register_recipe_extension();
	    break;
	case DSP_UNREGISTER_RECIPE_EXTENSION:
	    do_unregister_recipe_extension();
	    break;
	case DSP_VALIDATE_RECIPE_EXTENSION:
	    do_validate_recipe_extension();
	    break;
	case DSP_GET_DEFAULT_FILE_FILTER:
	    do_get_default_file_filter();
	    break;
	case CMD_PROG_CHANGE:
	    sendNotification(obj,*cmd,EVX_PROGRAM_CHANGE);
            {
            STS tempSts;
            EVX_PROGRAM_STATE prog_state;
            if (nic_msg.read_data(&prog_state, sizeof(prog_state), tempSts))
            {
               if( prog_state == EVX_PROGRAM_UTL )
               {
                  MTP_Client::SetSessionType( EVX_UNISON_SESSION_TYPE );
                  NicNumExecs++;
		          TcifNumExecs++;
                  logStatusUtlmon(fileAndDebug, "Session set to Unison (utlrt)\n");
               }
               else if( prog_state == EVX_PROGRAM_NONE )
               {
                  MTP_Client::SetSessionType( EVX_NO_SESSION_TYPE );
                  logStatusUtlmon(fileAndDebug, "Session set to None (evtc)\n");
               }

                char textMessage[BUFSIZ];
                if (nic_msg.read_lstr_buff(textMessage, BUFSIZ, tempSts))
                {
                    LTXC::Uxi::StatePublisherImpl::programChange(prog_state, textMessage);
                        {
                            std::lock_guard<std::mutex> guard(write_io_err_mutex);
                            ioerror_handled = false;
                        }
                }
            }
            }
	    break;
	case CMD_STREAM_CHANGE:
	    sendNotification(obj,*cmd,EVX_STREAM_CHANGE);
            LTXC::Uxi::StatePublisherImpl::streamChange();
	    break;
    case DSP_DATA:
        {
            // so far, only see DSP_DATA (ie long messages) for continuations of PROG_RUN_DONE
            if (progRunData.empty())
                break; 
            STS tempSts;
            vector<BYTE> tempVec(nic_msg.rhdr()->len);
            if (!nic_msg.read_data(tempVec.data(), nic_msg.rhdr()->len, tempSts))
                break; // Failure
            progRunData.insert(progRunData.end(), make_move_iterator(tempVec.begin()), make_move_iterator(tempVec.end()));
            if (nic_msg.rhdr()->eoc)
            {
                sendProgRunDoneNotification(obj, cmd);
                
                int arraySize = 0;
                if (!getProgRunData(arraySize))
                    break;

                std::vector<int> site(arraySize);
                if (!getProgRunData(site))
                    break;

                std::vector<int> serial(arraySize);
                if (!getProgRunData(serial))
                    break;

                std::vector<int> swBin(arraySize);
                if (!getProgRunData(swBin))
                    break;

                std::vector<int> hwBin(arraySize);
                if (!getProgRunData(hwBin))
                    break;

                std::vector<int> pass(arraySize);
                if (!getProgRunData(pass))
                    break;
                
                // don't really care if there's anything leftover
                progRunData.clear();
                
                sendUxiProgRunDone(arraySize, site, serial, swBin, hwBin, pass);
            }
        }
        break;
	case CMD_PROG_RUN_DONE:
        // check if this is a long message and stash the contents until we get the rest in DSP_DATA
        // messages to reconstruct the whole data packet
        if (!nic_msg.rhdr()->eoc)
        {
            STS tempSts;
            vector<BYTE> tempVec(nic_msg.rhdr()->len);
            if (!nic_msg.read_data(tempVec.data(), nic_msg.rhdr()->len, tempSts))
                break; // Failure
            progRunData = move(tempVec);
        }
        else
        {
	        sendProgRunDoneNotification(obj, cmd);
        
            STS tempSts;

            int arraySize = 0;
            if (!nic_msg.read_data(&arraySize, sizeof(arraySize), tempSts)) {
                // Failure.
                break;
            }

            std::vector<int> site(arraySize);
            if (!nic_msg.read_data(site.data(), site.size() * sizeof(int), tempSts)) {
                break;
            }

            std::vector<int> serial(arraySize);
            if (!nic_msg.read_data(serial.data(), serial.size() * sizeof(int), tempSts)) {
                break;
            }

            std::vector<int> swBin(arraySize);
            if (!nic_msg.read_data(swBin.data(), swBin.size() * sizeof(int), tempSts)) {
                break;
            }

            std::vector<int> hwBin(arraySize);
            if (!nic_msg.read_data(hwBin.data(), hwBin.size() * sizeof(int), tempSts)) {
                break;
            }

            std::vector<int> pass(arraySize);
            if (!nic_msg.read_data(pass.data(), pass.size() * sizeof(int), tempSts)) {
                break;
            }

            int dspStatus = 0;
            if (!nic_msg.read_data(&dspStatus, sizeof(dspStatus), tempSts)) {
                break;
            }

            sendUxiProgRunDone(arraySize, site, serial, swBin, hwBin, pass);
        }
	    break;
	case CMD_TC_BOOTING:
	    is_tester_ready = NO;
	    sendNotification(obj,*cmd,EVX_TC_BOOTING);
	    break;
	case CMD_TESTER_READY:
        // this is called from tc_init()
	    is_tester_ready = YES;
        stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "is_tester_ready is true (1 of 4 conditions for isTesterReady())" << endl;
	    sendNotification(obj,*cmd,EVX_TESTER_READY);
        LTXC::Uxi::StatePublisherImpl::testerReady();
	    break;
	case CMD_DLOG_CHANGE:
	    sendNotification(obj,*cmd,EVX_DLOG_CHANGE);
	    break;
        case CMD_MODVAR_CHANGE:
	    sendNotification(obj, *cmd, EVX_MODEVAR_CHANGE);
	    break;
        case CMD_WAFER_CHANGE:
	        sendNotification(obj, *cmd, EVX_WAFER_CHANGE);
            {
                STS tempSts;

                EVX_WAFER_STATE waferState;
                if (!nic_msg.read_data(&waferState, sizeof(waferState), tempSts)) {
                    // Failure.
                    break;
                }

                char waferId[BUFSIZ] = {0};
                if (!nic_msg.read_lstr_buff(waferId, sizeof(waferId), tempSts)) {
                    break;
                }

                if (waferState == EVX_WAFER_START) {
                    LTXC::Uxi::StatePublisherImpl::waferStart(waferId);
                } else { // EVX_WAFER_END or other value
                    LTXC::Uxi::StatePublisherImpl::waferEnd(waferId);
                }
            }
	        break;
        case CMD_LOT_CHANGE:
            sendNotification(obj, *cmd, EVX_LOT_CHANGE);
            {
                STS tempSts;
                EVX_LOT_STATE lotState;
                char lotId[BUFSIZ] = {0};

                if (!nic_msg.read_data(&lotState, sizeof(lotState), tempSts)) {
                    // Failure.
                    break;
                }

                if (!nic_msg.read_lstr_buff(lotId, sizeof(lotId), tempSts)) {
                    break;
                }

                if (lotState == EVX_LOT_START) {
                    LTXC::Uxi::StatePublisherImpl::lotStart(lotId);
                } else { // EVX_LOT_END or other value
                    LTXC::Uxi::StatePublisherImpl::lotEnd(lotId);
                }
            }
            break;
        case CMD_TESTER_STATE_CHANGE:
        {
            EVX_TESTER_STATE evxState;
            STS tempSts;
            nic_msg.read_data(&evxState, sizeof(evxState), tempSts);
            if (!tempSts.ok())
                logStatusUtlmon(fileAndDebug, "Error reading EVX_TESTER_STATE value");

            // Send EVX_TESTER_STATE_CHANGE notify only after the current test run is completed.
            if (is_pgm_running[cmd->head] == NO)
            {
                sendNotification(obj, *cmd, EVX_TESTER_STATE_CHANGE);
                sendUxiTesterStateChangeNotification(evxState);
            }
            else
            {
                notify_pause_resume[cmd->head] = YES; // postpone this notify until we get EVX_PROGRAM_RUNDONE
                pause_resume[cmd->head] = evxState;
            }
            break;
        }
        case CMD_ALARM_CHANGE: 
	        sendNotification(obj, *cmd, EVX_ALARM_CHANGE);
            {
                STS tempSts;
                EVX_ALARM_STATE alarmState;
                ALARM_TYPE alarmType;
                EVXA_LONG timeOccurred;
                int descriptionLength;
                if (nic_msg.read_data(&alarmState, sizeof(alarmState), tempSts)
                    && nic_msg.read_data(&alarmType, sizeof(alarmType), tempSts)
                    && nic_msg.read(&timeOccurred, sizeof(timeOccurred), tempSts)
                    && nic_msg.read(descriptionLength, tempSts))
                {
                    std::vector<char> description(descriptionLength+1, 0);
                    nic_msg.read_data(description.data(), descriptionLength, tempSts);
                    description.data()[descriptionLength] = '\0';
                    if (alarmState == EVX_ALARM_SET) {
                        LTXC::Uxi::StatePublisherImpl::alarmSet(timeOccurred, description.data());
                    } else { // EVX_ALARM_CLEAR or other value
                        LTXC::Uxi::StatePublisherImpl::alarmCleared(timeOccurred, description.data());
                    }
                }
            }
	        break;
	case CMD_GEM_RUNNING:
	    is_gem_running[cmd->head] = YES;
    	    sendNotification(obj, *cmd, EVX_GEM_RUNNING);
	    break;
	case CMD_GEM_STATE_CHANGE:
    	    sendNotification(obj, *cmd, EVX_GEM_STATE_CHANGE);
	    break;
	case CMD_GEM_TERMINAL_MESSAGE:
    	    sendNotification(obj, *cmd, EVX_GEM_TERMINAL_MESSAGE);
	    break;
	case CMD_RECIPE_DECODE:
	    sendNotification(obj, *cmd, EVX_RECIPE_DECODE);
            {
                STS tempSts;

                char extText[BUFSIZ] = {0};
                if (!nic_msg.read_lstr_buff(extText, sizeof(extText), tempSts)) {
                    // Failure.
                    break;
                }

                int recipeSize = 0;
                if (!nic_msg.read_data(&recipeSize, sizeof(recipeSize), tempSts)) {
                    break;
                }

                std::vector<char> recipeText(recipeSize + 4, 0);
                if (!nic_msg.read_lstr_buff(recipeText.data(), recipeText.size(), tempSts)) {
                    break;
                }

                //LTXC::Uxi::StatePublisherImpl::recipeDecode(recipeText.data());
            }
	    break;
	case CMD_DECODED_RECIPE:
    	    sendNotification(obj, *cmd, EVX_DECODED_RECIPE);
	    break;
	case CMD_RECIPE_STATUS:
    	    sendNotification(obj, *cmd, EVX_RECIPE_STATUS);
	    break;
	case CMD_SELECTED_SITES_CHANGE:
	    sendNotification(obj, *cmd, EVX_SELECTED_SITES_CHANGE);
        {
            STS tempSts;
            int maxSite  = 0;
            int numInts = 0;
            if (nic_msg.read(maxSite, tempSts) && nic_msg.read(numInts, tempSts))
            {
                std::vector<int> selectedSites(numInts, 0);
                int idx = 0;
                for (; idx < numInts; ++idx)
                {
                    int value = 0;
                    if (nic_msg.read(value, tempSts)) {
                        selectedSites[idx] = value;
                    }
                    else {
                        break;
                    }
                }
                if (idx < numInts) { // failed
                    break;
                }
                LTXC::Uxi::StatePublisherImpl::selectedSitesChange(maxSite, selectedSites);
                LTXC::Uxi::StatePublisherImpl::selectedSitesChangeWithModule(maxSite, selectedSites, 0);
            }
        }
	    break;
	case CMD_LOADED_SITES_CHANGE:
	    sendNotification(obj, *cmd, EVX_LOADED_SITES_CHANGE);
            {
                STS tempSts;
                int maxSites = 0;
                int numInts = 0;
                int value = 0;

                if (!nic_msg.read_data(&maxSites, sizeof(maxSites), tempSts)) {
                    // Failure.
                    break;
                }

                if (!nic_msg.read_data(&numInts, sizeof(numInts), tempSts)) {
                    break;
                }
                std::vector<int> loadedSites(numInts, 0);
                int i = 0;
                for ( ; i < numInts; ++i) {
                    if (nic_msg.read_data(&value, sizeof(value), tempSts)) {
                        loadedSites[i] = value;
                    }
                    else {
                        break;
                    }
                }
                if (i < numInts) { // failed
                    break;
                }

                LTXC::Uxi::StatePublisherImpl::loadedSitesChange(maxSites, loadedSites);
                LTXC::Uxi::StatePublisherImpl::loadedSitesChangeWithModule(maxSites, loadedSites, 0);
            }
	    break;
	case CMD_TESTER_MESSAGE:
	    sendNotification(obj, *cmd, EVX_TESTER_MESSAGE);
            {
                STS tempSts;

                EVX_TESTER_MESSAGE_TYPE msgType;
                if (!nic_msg.read_data(&msgType, sizeof(msgType), tempSts)) {
                    // Failure.
                    break;
                }

                char textMessage[BUFSIZ] = {0};
                if (!nic_msg.read_lstr_buff(textMessage, sizeof(textMessage), tempSts)) {
                    break;
                }

                LTXC::Uxi::StatePublisherImpl::testerMessage(textMessage);
            }
	    break;
	case CMD_DATALOG_CHANGE:
	    sendNotification(obj, *cmd, EVX_DATALOG_CHANGE);
	    {
	        STS tempSts;
	        EVX_DATALOG_STATE datalogState;
	        int datalogTypeLength = 0;
	        int identifierLength = 0;
	        int interimLength = 0;
	    
	        if (!nic_msg.read_data(&datalogState, sizeof(datalogState), tempSts)) {
	            // Failure.
	            break;
	        }
	    
	        // Read the datalog type.
	        if (!nic_msg.read_data(&datalogTypeLength, sizeof(datalogTypeLength), tempSts)) {
	            break;
	        }
	        std::vector<char> datalogType(datalogTypeLength+1, 0);
	        if (!nic_msg.read_lstr_buff(datalogType.data(), datalogType.size(), tempSts)) {
	            break;
	        }
	    
	        // Read the identifier.
	        if (!nic_msg.read_data(&identifierLength, sizeof(identifierLength), tempSts)) {
	            break;
	        }
	        std::vector<char> identifier(identifierLength+1, 0);
	        if (!nic_msg.read_lstr_buff(identifier.data(), identifier.size(), tempSts)) {
	            break;
	        }
	    
	        // Read the interim.
	        if (!nic_msg.read_data(&interimLength, sizeof(interimLength), tempSts)) {
	            break;
	        }
	        std::vector<char> interim(interimLength+1, 0);
	        if (!nic_msg.read_lstr_buff(interim.data(), interim.size(), tempSts)) {
	            break;
	        }
	    
	        if (datalogState == EVX_DATALOG_OPEN) {
	            LTXC::Uxi::StatePublisherImpl::datalogFileOpened(datalogType.data(), identifier.data(), interim.data());
	        } else if (datalogState == EVX_DATALOG_CLOSE) {
	            LTXC::Uxi::StatePublisherImpl::datalogFileClosed(datalogType.data(), identifier.data(), interim.data());
	        } else {
	            // Error.
	            break;
	        }
	    }
	    break;
	case CMD_NEW_STATE_NOTIFICATION:
	    do_new_notification(obj);
	    break;
	case CMD_APPEND_STATE_NOTIFICATION:
	    do_append_notification();
	    break;
	case CMD_DELETE_STATE_NOTIFICATION:
	    do_delete_notification();
	    break;
	case CMD_CLOSE_STATE_NOTIFICATION:
	    do_close_notification();
	    break;   
	case CMD_NEW_COMMAND_NOTIFICATION:
	    do_new_command_notification(obj);
	    break;
	case CMD_APPEND_COMMAND_NOTIFICATION:
	    do_append_command_notification();
	    break;
	case CMD_DELETE_COMMAND_NOTIFICATION:
	    do_delete_command_notification();
	    break;
	case CMD_CLOSE_COMMAND_NOTIFICATION:
	    do_close_command_notification();
	    break;  
	case CMD_RECIPE_AVAILABLE_NOTIFICATION:
	    sendRecipeAvailableNotification(obj, *cmd, EVX_CMD_RECIPE_DECODE_AVAILABLE);
	    // sendCmdNotification(obj, *cmd, EVX_CMD_RECIPE_DECODE_ABILITY);
	    break;
	case CMD_RECIPE_STATUS_NOTIFICATION:
	    sendCmdNotification(obj, *cmd, EVX_CMD_RECIPE_STATUS);
            {
                STS tempSts;

                EVX_RECIPE_PARSE_STATUS evxaRecipeStatus = EVX_RECIPE_PARSE_FAIL;
                if (!nic_msg.read_data(&evxaRecipeStatus, sizeof(evxaRecipeStatus), tempSts)) {
                    // Failure.
                    break;
                }

                LTXC::Uxi::RecipeParseStatus uxiRecipeStatus = LTXC::Uxi::RecipeParseStatus::Fail;
                switch (evxaRecipeStatus) {
                    case EVX_RECIPE_PARSE_BEGIN: uxiRecipeStatus = LTXC::Uxi::RecipeParseStatus::Begin; break;
                    case EVX_RECIPE_PARSE_COMPLETE: uxiRecipeStatus = LTXC::Uxi::RecipeParseStatus::Complete; break;
                    case EVX_RECIPE_PARSE_FAIL: uxiRecipeStatus = LTXC::Uxi::RecipeParseStatus::Fail; break;
                    case EVX_RECIPE_PARSE_ABORT: uxiRecipeStatus = LTXC::Uxi::RecipeParseStatus::Abort; break;
                }

                //LTXC::Uxi::StatePublisherImpl::recipeStatus(uxiRecipeStatus);
            }
	    break;
    case CMD_EXPR_CHANGE:
        {

        STS sts;
        // Reset data
        BOOL name_specified  = FALSE;
        BOOL value_specified = FALSE;
        char object_name[BUFSIZ]   = "";
        char expr_name[BUFSIZ]   = "";
        char new_value[BUFSIZ]   = "";
        bzero(object_name, BUFSIZ);
        bzero(expr_name, BUFSIZ);
        bzero(new_value, BUFSIZ);
        int expr_site = 0;

        //read the expression object name
        if (!nic_msg.read_lstr_buff((char*)object_name, BUFSIZ, sts))
            break;

        // read the flag for expression name
        if (!nic_msg.read(name_specified, sts))
            break;

        if (name_specified == TRUE)
        {
            if (!nic_msg.read_lstr_buff((char*)expr_name, BUFSIZ, sts))
                break;

            // read the flag for expression data
            if (!nic_msg.read(value_specified, sts))
                break;

            if (value_specified == TRUE)
            {
                if (!nic_msg.read_lstr_buff((char*)new_value, BUFSIZ, sts))
                    break;
            }

            // read the site number
            if (!nic_msg.read(expr_site, sts))
                break;
        }

        nic_msg.close_read(sts);


        std::string objectName(object_name);
        std::string expressionName(expr_name);
        std::string expressionValue(new_value);
        int         site(expr_site);
        if (!objectName.empty() && !expressionName.empty() && !expressionValue.empty())
            LTXC::Uxi::StatePublisherImpl::expressionChanged(objectName, expressionName, expressionValue, site);
    }
    break;
    default:
        if (is_command(cmd->cmd) && reply_needed(cmd->cmd))
        {
            format_dsp_hdr(&buf, DEV_DSPIF, cmd->source, (cmd->cmd + 1),
                           cmd->head, STS_UNKNOWN_CMD);
            dest_sock = objAttached(&objects[id(cmd->source)], &buf);
            if (dest_sock)
                sendMsg(&objects[id(cmd->source)], &buf, msg_cmd);
        }
        logDSP_MSG(fileAndDebug, "Unknown dspif command (dspif_commands): %d", cmd);
        gobble(cmd);
        break;
        }
    } 
  

////////////////////////////////////////////////////////////////////////
/*-h- VOID do_debug(DSP_MSG *cmd)
**  
**      This function is a holdover from before the UNIX port.  It really does nothing except
**      send a reply to the process that sent the message.  The idea of having a command from
**      another process turning on and off utlnic debug messages is incompatible with the Debug
**      service socket implementation.
*/
VOID do_debug(DSP_HDR *cmd)
    {
    DSP_HDR buf;
    SOCK_IPC * dest_sock;
    
    memset(reinterpret_cast<void*>(&buf), 0, sizeof(DSP_HDR));
    format_dsp_hdr(&buf, cmd->dest, cmd->source, CMD_R_DEBUG, cmd->head, STS_OK);
    dest_sock = objAttached (&objects[id(buf.dest)], &buf);
    if (dest_sock)
        sendMsg(&objects[id(buf.dest)], &buf, msg_cmd);
    }


////////////////////////////////////////////////////////////////////////
/*-h- VOID do_debug_msgs(DSP_MSG *cmd)
**  
**      This function is a holdover from before the UNIX port.  It really does nothing except
**      send a reply to the process that sent the message.  The idea of having a command from
**      another process turning on and off utlnic debug messages is incompatible with the Debug
**      service socket implementation.
*/
VOID do_debug_msgs(DSP_HDR *cmd)
    {
    DSP_HDR buf;
    SOCK_IPC *dest_sock;

    memset(reinterpret_cast<void*>(&buf), 0, sizeof(DSP_HDR));
    format_dsp_hdr(&buf, cmd->dest, cmd->source, CMD_R_DEBUG_MSGS, cmd->head, STS_OK);
    dest_sock = objAttached (&objects[id (buf.dest)], &buf);
    if (dest_sock)
        sendMsg(&objects[id (buf.dest)], &buf, msg_cmd);
    }


////////////////////////////////////////////////////////////////////////
/*-h-  VOID do_inq_tester(DSP_MSG *cmd)
**
**    do_inq_testers returns the tester name.
*/
VOID do_inq_tester(DSP_HDR *cmd)
   {
    DSP_HDR             buf;
    SOCK_IPC * dest_sock;
    COUNT len;

    memset(reinterpret_cast<void*>(&buf), 0, sizeof(DSP_HDR));

    format_dsp_hdr(&buf, cmd->dest, cmd->source, DSP_R_INQ_TESTER, cmd->head, STS_OK);

    dest_sock = objAttached (&objects[id (buf.dest)], &buf);

    if (dest_sock)
        {
        nic_msg.write_msg (dest_sock, buf);
        
        //    p=(DSP_R_INQ_TESTER_T *) buf.data;
        //        p->len=walign(strlen(testerName)+1); 
        //        strcpy(p->tester, testerName); 
        //        buf.len=sizeof(p->len)+p->len;
        len = walign(strlen(testerName)+1);
        
        nic_msg.write_data (&len, sizeof(COUNT));
        nic_msg.write_data (testerName, strlen(testerName)+1);
        
        sendMsg(&objects[id (buf.dest)], &buf, msg_data);
        }
    
    }

/*-h-  VOID do_inq_build_version(DSP_MSG *cmd)
**
**    do_inq_build_version returns the build version text gotten at process startup.
*/
VOID do_inq_build_version(DSP_HDR *cmd)
   {
    DSP_HDR             buf;
    //    DSP_R_INQ_BUILD_VERSION_T  *p;
    COUNT len;
    SOCK_IPC * dest_sock;

    memset(reinterpret_cast<void*>(&buf), 0, sizeof(DSP_HDR));
    format_dsp_hdr(&buf, cmd->dest, cmd->source, DSP_R_INQ_BUILD_VERSION, cmd->head, STS_OK);

    //    p=(DSP_R_INQ_BUILD_VERSION_T *) buf.data;
    //    p->len=walign(strlen(build_version)+1); 
    //    strcpy(p->build_version, build_version); 

    //    buf.len=sizeof(p->len)+p->len;
    dest_sock = objAttached (&objects[id (buf.dest)], &buf);
    if (dest_sock)
        {
        nic_msg.write_msg (dest_sock, buf);
        len = walign(build_version.size()+1);
        nic_msg.write_data (&len, sizeof(COUNT));
        nic_msg.write_data (build_version.c_str(), build_version.size()+1);

        sendMsg(&objects[id (buf.dest)], &buf, msg_data);
        }
    }


/*-h-  VOID do_allow_connect(DSP_MSG *cmd)
**
**    do_allow_connect
*/
VOID do_allow_connect(DSP_HDR *cmd)
   {
    DSP_HDR                 buf;
    DSP_R_ALLOW_CONNECT_T  q;
    SOCK_IPC * dest_sock;

    //    DSP_R_ALLOW_CONNECT_T  *p = (DSP_R_ALLOW_CONNECT_T *) &(cmd->data);
    nic_msg.read_data (&q, sizeof (DSP_R_ALLOW_CONNECT_T));
    
    /* Right now we always set the connection_allowed member to YES.  One day though,
     * when something happens to cause some sort of incompatibility between a 
     * tester access program and a NIC, we will need to make a decision and
     * set connection_allowed accordingly.
     */
    q.connection_allowed = YES;

    /* Let the requestor know our version, in case they want to reject a connection
     * that uses software newer than that running on the nic.
     */
    q.nicif_version =  ALLOW_CONNECT_VERSION;

    /* We currently do not look at p->requestor_version, but return it to the requestor. */
    //    q.requestor_version =  p->requestor_version;

    /* Use memcpy to copy the misaligned data */
    memset(reinterpret_cast<void*>(&buf), 0, sizeof(DSP_HDR));

    //    memcpy(&buf.data, &q, sizeof(q));

    format_dsp_hdr(&buf, cmd->dest, cmd->source, DSP_R_ALLOW_CONNECT, cmd->head, STS_OK);
    dest_sock = objAttached (&objects[id (buf.dest)], &buf);
    if (dest_sock)
        {
        nic_msg.write_msg (dest_sock, buf);
        nic_msg.write_data (&q, sizeof (DSP_R_ALLOW_CONNECT_T));
    
    //    buf.len = cmd->len;

        sendMsg(&objects[id (buf.dest)], &buf, msg_data);
        }
    }


/*-h- VOID do_inv_pgm_apollo (cmd)
**
**      DSP_MSG *cmd    - reset command
**
**      Do_inv_pgm invokes a /com shell in the background to run a program.
**      If we happen to be running on a Sun, then it uses /bin/ksh.
**      It does not wait for the child to die, and the status returned only
**      indicates if the fork was successful (alost always TRUE).
*/
VOID do_inv_pgm_apollo(DSP_HDR *cmd)
    {
    DSP_INV_PGM_T   *p;
    DSP_HDR         buf;
    BYTE            cmd_ltx_data[MAX_MBUF];
    WORD            cmd_ltx_len;
    int status=STS_OK, pid=0;
    STS             sts;

    SOCK_IPC *dest_sock;
    TEXT str_data[MAX_MBUF];
    memset(str_data, 0, MAX_MBUF);

    nic_msg.read_data (str_data, cmd->len, sts);
    
    //    strcpy ( (char *) cmd_ltx_data, ltx_split_transform_path( (const char *) cmd->data));
    strcpy ( (char *) cmd_ltx_data, ltx_split_transform_path( (const char *) str_data));

    cmd_ltx_len = strlen( (const char *) cmd_ltx_data);
    p = (DSP_INV_PGM_T *) cmd_ltx_data;
                                       
    if ((pid=fork()) < 0)
        {
        status=DSP_PGM_NOT_FOUND;
        logStatusUtlmon(fileAndDebug, "Error in fork executing DSP_INV_PGM [%s].\n", p->pgm);
        }
    
    else if (pid == 0)  // First Child process.
        {
        if ((pid=fork()) < 0)
            {
            status=DSP_PGM_NOT_FOUND;
            logStatusUtlmon(fileAndDebug, "Error in fork executing DSP_INV_PGM [%s].\n", p->pgm);
            }
        else if (pid > 0)
            _exit(0);
        
        logStatusUtlmon(debugOnly, "Spawning [/bin/sh -c %s].\n", p->pgm);
        execl("/bin/sh", "sh", "-c", p->pgm, (char *)0);
        //cleanup(1, FALSE);  // Should never get here.
        _exit(1);
        }

    if (waitpid(pid, NULL, 0) != pid)
        logStatusUtlmon(fileAndDebug, "Error waiting for first child to die.\n");

    memset(reinterpret_cast<void*>(&buf), 0, sizeof(DSP_HDR));
    format_dsp_hdr(&buf, cmd->dest, cmd->source, DSP_R_INV_PGM_APOLLO, cmd->head, 
                   status);
    dest_sock = objAttached (&objects[id(buf.dest)], &buf);
    if (dest_sock)
        sendMsg(&objects[id(buf.dest)], &buf, msg_cmd);
    }


/*-h- VOID do_inv_pgm (cmd)
**
**      DSP_MSG *cmd    - reset command
**
**      Do_inv_pgm invokes a UNIX shell in the background to run a program.
**      It does not wait for the child to die, and the status returned only
**      indicates if the fork was successful (alost always TRUE).
*/
VOID do_inv_pgm(DSP_HDR *cmd)
    {
    DSP_INV_PGM_T   *p;
    DSP_HDR         buf;
    BYTE            cmd_ltx_data[MAX_MBUF];
    WORD            cmd_ltx_len;
    int status=STS_OK, pid=0;
    STS sts;

    SOCK_IPC *dest_sock;
    TEXT str_data[MAX_MBUF];
    memset(str_data, 0, MAX_MBUF);

    nic_msg.read_data (str_data, cmd->len, sts);
    
    //    strcpy ( (char *) cmd_ltx_data, ltx_split_transform_path( (const char *) cmd->data));
    strcpy ( (char *) cmd_ltx_data, ltx_split_transform_path( (const char *) str_data));
    cmd_ltx_len = strlen((const char *) cmd_ltx_data);
    p = (DSP_INV_PGM_T *) cmd_ltx_data;
    
    if ((pid=fork()) < 0)
        {
        status=DSP_PGM_NOT_FOUND;
        logStatusUtlmon(fileAndDebug, "Error in fork executing DSP_INV_PGM [%s].\n", p->pgm);
        }
    
    else if (pid == 0)  // First Child process.
        {
        if ((pid=fork()) < 0)
            {
            status=DSP_PGM_NOT_FOUND;
            logStatusUtlmon(fileAndDebug, "Error in fork executing DSP_INV_PGM [%s].\n", p->pgm);
            }
        else if (pid > 0)
            _exit(0);
        
        logStatusUtlmon(debugOnly, "Spawning [/bin/sh -c %s].\n", p->pgm); // Second child
        execl("/bin/sh", "sh", "-c", p->pgm, (char *)0);
        //cleanup(1, FALSE);  // Should never get here.
        _exit(1);
        }
     
    if (waitpid(pid, NULL, 0) != pid)
        logStatusUtlmon(fileAndDebug, "Error waiting for first child to die.\n");

    memset(reinterpret_cast<void*>(&buf), 0, sizeof(DSP_HDR));
    format_dsp_hdr(&buf, cmd->dest, cmd->source, DSP_R_INV_PGM, cmd->head, status);
    dest_sock = objAttached (&objects[id(buf.dest)], &buf);
    if (dest_sock)
        sendMsg(&objects[id(buf.dest)], &buf, msg_cmd);
    }


/*-h- VOID do_inv_pgm_wait (cmd)
**
**      DSP_MSG *cmd    - reset command
**
**      Do_inv_pgm_wait invokes a UNIX shell to run a program.  It waits for 
**      the child to die, and returns the exit status of the child to the TC.
*/
VOID do_inv_pgm_wait(DSP_HDR *cmd)
    {
    //    DSP_INV_PGM_T   *p;
    DSP_HDR         buf;

    SOCK_IPC * dest_sock;
#if defined(LINUX_TARGET)
    int status=0;
#else
    union wait status;
#endif     
    int pid=0, sts=STS_OK;

    memset(reinterpret_cast<void*>(&buf), 0, sizeof(DSP_HDR));

    // This condition should never happen, but just in case...
    if (waiting_for_pid)
        {
        /*
        ** Somehow, we've been asked to invoke/wait for another program
        ** while we're already waiting for one to finish.  We'll send an
        ** error reply and continue waiting for original program.
        */
        logStatusUtlmon(fileAndDebug, "do_inv_pgm_wait() called but already waiting for a program!\n");
        format_dsp_hdr(&buf, cmd->dest, cmd->source, DSP_R_INV_PGM_WAIT,
                       cmd->head, DSP_PGM_INV_BUSY);
        dest_sock = objAttached (&objects[id(buf.dest)], &buf);
        if (dest_sock)
            sendMsg(&objects[id(buf.dest)], &buf, msg_cmd);
        return;
        }

    // not used !
    //    p = (DSP_INV_PGM_T *) cmd->data;

    if ((pid=fork()) < 0)
        {
        sts=DSP_PGM_NOT_FOUND;
        logStatusUtlmon(fileAndDebug, "Error in fork for do_inv_pgm_wait().\n");
        format_dsp_hdr(&buf, cmd->dest, cmd->source, DSP_R_INV_PGM_WAIT, cmd->head, sts);
        dest_sock = objAttached (&objects[id(buf.dest)], &buf);
        if (dest_sock)
            sendMsg(&objects[id(buf.dest)], &buf, msg_cmd);
        /*
        ** Since we already sent reply, and no child process is running,
        ** we clear our global flags.
        */
        waiting_for_pid = 0;
        wait_finish_reply = NULL;
        return;
        }
    else if (pid == 0)  // Child process.
        {
        /*
        ** forked off child process exec's the program and
        ** waits for it to finish, then sends parent a
        ** DSP message (DSP_WAIT_PGM_DONE) saying the program
        ** has finished.
        */
        child_wait_reply(cmd); // no return from this call
        //cleanup(1, FALSE);   // Should never get here.
        _exit(1);
        }

    /*
    ** Parent process sets up global variables to indicate we are waiting
    ** for child process to finish (and what reply to send) and
    ** then just returns and goes about its business while waiting
    ** for child to send us DSP_WAIT_PGM_DONE message.
    */
    waiting_for_pid = pid;
    wait_finish_reply = new DSP_HDR;
    memset(reinterpret_cast<void*>(wait_finish_reply), 0, sizeof(DSP_HDR));
    format_dsp_hdr(wait_finish_reply, cmd->dest, cmd->source, DSP_R_INV_PGM_WAIT,
                   cmd->head, sts);
    }


////////////////////////////////////////////////////////////////////////
/*-h- VOID child_wait_reply(DSP_MSG *cmd)
**
** Routine called from already-forked process to fork and exec a program,
** wait for it to finish, and then send a "completed" reply back to the
** original utlnic.
*/
VOID child_wait_reply(DSP_HDR *cmd)
    {
    STS sock_sts;   
    SOCK_IPC utlnic_sock;
    DSP_HDR buf;
    DSP_INV_PGM_T *prg;
    BYTE            cmd_ltx_data[MAX_MBUF];
    WORD            cmd_ltx_len;
    int pid=0, sts=STS_OK;
    int buf_size, wlen;
    STS ists;
#if defined(LINUX_TARGET)
    int status=0;
#else
    union wait status;
#endif

    TEXT str_data[MAX_MBUF];
    memset(str_data, 0, MAX_MBUF);

    // Please note this is in a child process.
    nic_msg.read_data (str_data, cmd->len, ists);
    //    strcpy ((char *) cmd_ltx_data, ltx_split_transform_path((const char *) cmd->data));
    strcpy ((char *) cmd_ltx_data, ltx_split_transform_path((const char *) str_data));
    cmd_ltx_len = strlen((const char *) cmd_ltx_data);
    prg = (DSP_INV_PGM_T *)cmd_ltx_data;

    if ((pid=fork()) < 0)
        {
        logStatusUtlmon(fileAndDebug, "Error in fork for child_wait_reply().\n");
        // fall through and tell utlnic that we failed to fork/run program
        sts = EXIT_FAILURE;
        }
    else if (pid == 0)  // Child process.
        {
        logStatusUtlmon(debugOnly, "Spawning [/bin/sh -c %s].  \n", prg->pgm);
        logStatusUtlmon(debugOnly, "    child_wait_reply() waiting for its termination.\n");
        execl("/bin/sh", "sh", "-c", prg->pgm, (char *)0);  // no return from this call
        //cleanup(1, FALSE);  // Should never get here.
        _exit(1);
        }
    else
        {
        waitpid(pid, &status, 0);
        sts=WEXITSTATUS(status);  // Get exit status.
        }

    /*
    ** The exec'd process has finished, so we must send Nicif the "all done" flag:
    ** So first, connect to eDspif service, then send DSP_MSG (DSP_WAIT_PGM_DONE).
    */
    utlnic_sock.setup(testerName, eDspif, sock_sts);
    if (!sock_sts.ok())
        {
        logStatusUtlmon(fileAndDebug, "Error in child_wait_reply() connecting to utlnic.  Exiting\n");
        _exit(1);
        }

    memset(reinterpret_cast<void*>(&buf), 0, sizeof(DSP_HDR));
    format_dsp_hdr(&buf, DEV_DSPIF, DEV_DSPIF, DSP_WAIT_PGM_DONE, cmd->head, sts);
    buf_size = sizeof(buf);
    wlen = write(utlnic_sock.sid(), &buf, buf_size);
    if (wlen < buf_size)
        {
        logStatusUtlmon(fileAndDebug, "Error sending reply to utlnic: %d of %d bytes sent.\n",
                  wlen, buf_size);
        _exit(1);
        }
    utlnic_sock.close();
    _exit(1);
    }

////////////////////////////////////////////////////////////////////////
/*-h- BOOL get_tester_ready_status()
**
** Checks the status of all relevant tester connections and updates the 
** tester_ready flag accordingly.
*/
#include <fstream>
BOOL get_tester_ready_status()
{
  // utlmon has 3 threads: utlinv, utlio and utlnic
  // We're in utlnic now, wait on utlinv and utlio
  if(LTXC::CmiServerMonitor::fpgaReady &&  is_tester_ready && (objects[OBJ_EVTC].attached == TRUE) && (objects[OBJ_DEVIF].attached == TRUE))
    return(TRUE);
  else
    return(FALSE);
}

/*-h- VOID do_pgm_wait_done(DSP_MSG *cmd)
**
** The forked off child_wait_reply() function has finished and
** sent us the exit status of the exec'd program.  We must now
** send a reply back to the original requester of the do_inv_pgm_wait().
*/
VOID do_pgm_wait_done(DSP_HDR *cmd)
    {
#if defined(LINUX_TARGET)
    int status=0;
#else
    union wait status;
#endif

    SOCK_IPC * dest_sock;
    
    if (!waiting_for_pid)
        {
        logStatusUtlmon(fileAndDebug, "Odd: a DSP_WAIT_PGM_DONE, but I wasn't waiting!\n");
        // clear out global reply flag, just to be sure everything is tidy
        wait_finish_reply = NULL;
        }

    /*
    ** The status field of cmd contains the exit status of the executing program,
    ** passed to us in the DSP_MSG by child_wait_reply().  We must put that
    ** status into our reply message, so the original caller gets it.
    */
    wait_finish_reply->status = cmd->status;

    dest_sock = objAttached (&objects[id(wait_finish_reply->dest)],
                             wait_finish_reply);
    if (dest_sock)
        // The exec'd program has finished: send our reply to the waiting caller (TC)
        sendMsg(&objects[id(wait_finish_reply->dest)], wait_finish_reply, msg_cmd);

    // Now do waitpid() to prevent zombies forming from child process, which
    // will have exited by now
    waitpid(waiting_for_pid, &status, 0);

    // Reset global vars
    waiting_for_pid = 0;
    delete wait_finish_reply;
    wait_finish_reply = NULL;
    }


/*-h- VOID do_clr_wait_pgm(DSP_MSG *cmd)
**
** If we are waiting for a fork()'d process to end, kill it and then
** clear the global flags to indicate that we are no longer waiting for
** a process to finish
*/
VOID do_clr_wait_pgm(DSP_HDR *cmd)
    {
    //DSP_MSG rpl;  //comment out because it's not used
    COUNT retval;
#if defined(LINUX_TARGET)
    int status=0;
#else
    union wait status;
#endif

    if (waiting_for_pid)
        {
        if((retval=kill(waiting_for_pid, SIGKILL)))
            {
            logStatusUtlmon(fileAndDebug, "Error status %d killing wait_pgm pid %d\n",
                      retval, waiting_for_pid);
            }
        /*
        ** do waitpid here to prevent zombies
        */
        waitpid(waiting_for_pid, &status, 0);
        }
    
    // Reset global vars
    waiting_for_pid = 0;
    delete wait_finish_reply;
    wait_finish_reply = NULL;
    }


////////////////////////////////////////////////////////////////////////
/*-h-  VOID do_reset(DSP_MSG *cmd)
**  This function causes the program to exit with an error status.  It should
**  be restarted as a result.
*/
VOID do_reset(DSP_HDR *cmd)
    {
    DSP_HDR buf;
    SOCK_IPC * dest_sock;
    
    memset(reinterpret_cast<void*>(&buf), 0, sizeof(DSP_HDR));
    format_dsp_hdr(&buf, cmd->dest, cmd->source, CMD_R_RESET, cmd->head, STS_OK);
    dest_sock = objAttached (&objects[id(buf.dest)], &buf);
    if (dest_sock)
        sendMsg(&objects[id(buf.dest)], &buf, msg_cmd);
                       
    cleanup_utlnic(1, FALSE, true);
    }


////////////////////////////////////////////////////////////////////////
/*-h-  VOID do_suicide(DSP_MSG *cmd)     
**  This function causes the program to exit 'normally'.  It should not
**  be restarted.
*/
VOID do_suicide(DSP_HDR *cmd)     
    {
    DSP_HDR buf;
    SOCK_IPC * dest_sock;
     
    memset(reinterpret_cast<void*>(&buf), 0, sizeof(DSP_HDR));                
    format_dsp_hdr(&buf, DEV_DSPIF, cmd->source, CMD_R_SUICIDE, cmd->head, STS_OK);
    dest_sock = objAttached (&objects[id(buf.dest)], &buf);
    if (dest_sock)
        sendMsg(&objects[id(buf.dest)], &buf, msg_cmd);

    cleanup_utlnic(0, FALSE, true);
    }

///////////////////////////// State Notification Functions ///////////////////////

////////////////////////////////////////////////////////////////////////
//-h-  VOID sendNotification(OBJECT *obj, DSP_MSG buf, EVX_STATE state)
//
//	*obj 	-	Object read in
//	buf	-	msg read in
//	state	-	type of state notification
//
//	Send the  state notification. Reads the associated data
//	and  routes them to the registered processes. Does not have
//	any knowledge of the actual data, this is more efficient
//	implementation than reading the data one at time.
//
VOID sendNotification(OBJECT *obj, DSP_HDR buf, EVX_STATE state)
    {
    OBJECT *destobj;

    SOCK_IPC * dest_sock;
    
    //loop until no more data in the socket
    for (int i=0;;i++)
	{ // upper for
	if (buf.head == 1)
	    {
	    //run through the list of destinations for head 1
	    for (int j=0;j<state_list_1[state].len();j++)
		{
		destobj = &objects[id(state_list_1[state][j])];
		if (destobj->attached && destobj->socket)
		    {
		    logStatusUtlmon(fileAndDebug,"Sending state %d to destination = %d (Head 1)\n",state,state_list_1[state][j]);

		    //update the destination
		    buf.dest = state_list_1[state][j];

                    dest_sock = objAttached (destobj,&buf);
                    if (dest_sock)
                        //send out the msg
                        sendMsg(destobj,&buf, msg_relay);
	    	    
		    }
		else
		    logStatusUtlmon(fileAndDebug,"Destination %d not attached (Head 1)\n",state_list_1[state][j]);
		}//for
	    }

	else if (buf.head == 2)
	    {
	    //run through the list of destinations for head 2
	    for (int j=0;j<state_list_2[state].len();j++)
		{
		destobj = &objects[id(state_list_2[state][j])];
		if (destobj->attached && destobj->socket)
		    {
		    logStatusUtlmon(fileAndDebug,"Sending state %d to destination (head 2) = %d\n",state,state_list_2[state][j]);

		    //update the destination
		    buf.dest = state_list_2[state][j];

                    dest_sock = objAttached (destobj,&buf);
                    if (dest_sock)
                        //send out the msg
                        sendMsg(destobj,&buf, msg_relay);
	    	    
		    }
		else
		    logStatusUtlmon(fileAndDebug,"Destination %d not attached (head 2)\n",state_list_2[state][j]);
		}//for
	    }
	else
	    {
	    logStatusUtlmon(fileAndDebug,"NICIF: Error, Illegal head = %d\n",buf.head);
	    break;
	    }
	
	//check if more data to be read
	if (buf.eoc)
	    {
	    logStatusUtlmon(fileAndDebug,"End of command, loop = %d\n",i);
	    break;
	    }
	else
	    readMsg(obj,&buf);
	}//forever

    }


////////////////////////////////////////////////////////////////////////
//-h-  VOID sendNotification(DSP_MSG buf, EVX_STATE state)
//
//	buf	-	msg read in
//	state	-	type of state notification
//
//	Send the  state notification. Reads the associated data
//	and  routes them to the registered processes. Does not have
//	any knowledge of the actual data, this is more efficient
//	implementation than reading the data one at time.
//
VOID sendNotification(DSP_MSG buf, EVX_STATE state)
    {
    OBJECT *destobj;

    SOCK_IPC * dest_sock;
    STS sts;
    
    if (buf.head == 1)
        {
        //run through the list of destinations for head 1
        for (int j=0;j<state_list_1[state].len();j++)
            {
            destobj = &objects[id(state_list_1[state][j])];
            if (destobj->attached && destobj->socket)
                {
                logStatusUtlmon(fileAndDebug,"Sending state %d to destination = %d (Head 1)\n",state,state_list_1[state][j]);
                
                //update the destination
                buf.dest = state_list_1[state][j];
                
                dest_sock = objAttached (destobj,&buf);
                if (dest_sock)
                    //send out the msg
                    {
                    nic_msg.write_msg(dest_sock, buf, sts);
                    if (!sts.ok())
                        logStatusUtlmon(fileAndDebug,"NICIF: Error writing data for notification cmd for state=%d, %s\n", state, sts.msg());
                    nic_msg.write_data(buf.data, buf.len, sts);
                    if (!sts.ok())
                        logStatusUtlmon(fileAndDebug,"NICIF: Error writing data for notification cmd for state=%d, %s\n", state, sts.msg());
                    sendMsg(destobj,&buf, msg_data);
                    }
                }
            else
                logStatusUtlmon(fileAndDebug,"Destination %d not attached (Head 1)\n",state_list_1[state][j]);
            }//for
        }
    
    else if (buf.head == 2)
        {
        //run through the list of destinations for head 2
        for (int j=0;j<state_list_2[state].len();j++)
            {
            destobj = &objects[id(state_list_2[state][j])];
            if (destobj->attached && destobj->socket)
                {
                logStatusUtlmon(fileAndDebug,"Sending state %d to destination (head 2) = %d\n",state,state_list_2[state][j]);
                
                //update the destination
                buf.dest = state_list_2[state][j];
                
                dest_sock = objAttached (destobj,&buf);
                if (dest_sock)
                    //send out the msg
                    {
                    nic_msg.write_msg(dest_sock, buf, sts);
                    if (!sts.ok())
                        logStatusUtlmon(fileAndDebug,"NICIF: Error writing data for notification cmd for state=%d, %s\n", state, sts.msg());
                    nic_msg.write_data(buf.data, buf.len, sts);
                    if (!sts.ok())
                        logStatusUtlmon(fileAndDebug,"NICIF: Error writing data for notification cmd for state=%d, %s\n", state, sts.msg());
                    sendMsg(destobj,&buf, msg_data);
                    }
                }
            else
                logStatusUtlmon(fileAndDebug,"Destination %d not attached (head 2)\n",state_list_2[state][j]);
            }//for
        }
    else
        {
        logStatusUtlmon(fileAndDebug,"NICIF: Error, Illegal head = %d\n",buf.head);
        }
    }


////////////////////////////////////////////////////////////////////////
//-h-  VOID sendNotificationToAll(const WORD cmd)
//
//	cmd 	-	Any command 
//
//	Send the  command to all registered processes
//
VOID sendNotificationToAll(const WORD cmd)
    {
    OBJECT *destobj;
    DSP_HDR buf;
    EVX_STATE state = EVX_OBJECT_CHANGE;

    SOCK_IPC * dest_sock;
    
    memset(reinterpret_cast<void*>(&buf), 0, sizeof(DSP_HDR));
    //run through the list of destinations for head 1
    for (int j=0;j<state_list_1[state].len();j++)
	{
	destobj = &objects[id(state_list_1[state][j])];
	if (destobj->attached && destobj->socket)
	    {
	    logStatusUtlmon(fileAndDebug,"Sending cmd %s to destination = %d (Head 1)\n",dsp_cmd_text(cmd),state_list_1[state][j]);
	    
	    //format the message
	    format_dsp_hdr(&buf, DEV_NICIF, state_list_1[state][j], cmd, 1, STS_OK);

            dest_sock = objAttached (destobj,&buf);
            if (dest_sock)
                //send out the msg
                sendMsg(destobj,&buf,msg_cmd);
	    	    
	    }
	else
	    {
	    logStatusUtlmon(fileAndDebug,"Destination %d not attached (Head 1)\n",state_list_1[state][j]);
	    }
	}//for
	    

	
    //run through the list of destinations for head 2
    for (int j=0;j<state_list_2[state].len();j++)
	{
	destobj = &objects[id(state_list_2[state][j])];
	if (destobj->attached && destobj->socket)
	    {
	    logStatusUtlmon(fileAndDebug,"Sending cmd %s to destination (head 2) = %d\n",dsp_cmd_text(cmd),state_list_2[state][j]);

	    //format the message
	    format_dsp_hdr(&buf, DEV_NICIF, state_list_2[state][j], cmd, 1, STS_OK);

            dest_sock = objAttached (destobj,&buf);
            if (dest_sock)
                //send out the msg
                sendMsg(destobj,&buf,msg_cmd);
	    	    
	    }
	else
	    {
	    logStatusUtlmon(fileAndDebug,"Destination %d not attached (head 2)\n",state_list_2[state][j]);
	    }
	}//for
	 
    }


////////////////////////////////////////////////////////////////////////
//-h-  VOID  print_notification_table()
//
//	Prints out the Notification Routing Table
//
//
VOID print_notification_table()
    {
    logStatusUtlmon(fileAndDebug,"State Notification Routing Table for Head 1\n");
    for (int i=0;i<MAX_EVX_STATE;i++)
	{
	logStatusUtlmon(fileAndDebug,"  state_list_1[%d]:\n",i);
	for (int j=0;j<state_list_1[i].len();j++)
	    logStatusUtlmon(fileAndDebug,"    destination = %d\n",state_list_1[i][j]);
	}

    logStatusUtlmon(fileAndDebug,"State Notification Routing Table for Head 2\n");
    for (int i=0;i<MAX_EVX_STATE;i++)
	{
	logStatusUtlmon(fileAndDebug,"  state_list_2[%d]:\n",i);
	for (int j=0;j<state_list_2[i].len();j++)
	    logStatusUtlmon(fileAndDebug,"    destination = %d\n",state_list_2[i][j]);
	}
    }


////////////////////////////////////////////////////////////////////////
//-h-  VOID do_new_notification(OBJECT *obj)     
//
//	*obj	 -	Object read in
//	&ipc_msg -	IPC_MSG initialized with DSP_MSG
//
//	Processes the new notification command. Initializes the
//	Routing Table.
//
VOID do_new_notification(OBJECT *obj)  
    {
    STS sts;
    WORD notify_id;
    BOOL bool_result = FALSE;
    WORD head;
    
    nic_msg.close_read(sts);

    //get the head number
    head = (nic_msg.rhdr())->head;
    
    logStatusUtlmon(fileAndDebug,"New notification for Head %d, obj->obj_num.num = %d\n",head, obj->obj_num.num);
        
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
 	logStatusUtlmon(fileAndDebug,"NICIF: Error replying to NEW NOTIFICATION cmd, %s\n",sts.msg());

    //set up the data structure, set bool_result if any problem
    notify_id = obj->obj_num.num;

    if (head == 1)
	{
	for (int i=0;i<MAX_EVX_STATE;i++)
	    state_list_1[i].append(notify_id);
	}
    else if (head == 2)
	{
	for (int i=0;i<MAX_EVX_STATE;i++)
	    state_list_2[i].append(notify_id);
	}
    else
	{
	logStatusUtlmon(fileAndDebug,"New notification error, Illegal head %d\n",head);
	bool_result = TRUE;
	}

    logStatusUtlmon(fileAndDebug,"do_new_notification():state list content. \n");
    print_notification_table();
       
    
    //send the result
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
 	logStatusUtlmon(fileAndDebug,"NICIF: Error writing the result of NEW NOTIFICATION cmd, %s\n",sts.msg());

    //write the data if the result is FALSE (OK)
    if (!bool_result)
	nic_msg.write(notify_id,sts);
    
    nic_msg.close_write(sts);
    
    }


////////////////////////////////////////////////////////////////////////
//-h-  VOID VOID do_append_notification()
//
//	&ipc_msg -	IPC_MSG initialized with DSP_MSG
//
//	Reads the notify_id and the EVX_STATE and adds to
//	the Notification Routing Table
//
VOID do_append_notification()
    {
    STS sts;
    WORD notify_id;
    BOOL bool_result = FALSE;
    int array_size;
    EVX_STATE *evx_state;

    logStatusUtlmon(fileAndDebug,"NICIF: do_append_notification()\n");
    sts.clear();
    nic_msg.read(notify_id,sts);
    if (!sts.ok())
	bool_result = TRUE;
    else
	{
	nic_msg.read(array_size,sts);
	if (!sts.ok())
	    bool_result = TRUE;
	else
	    {
	    logStatusUtlmon(fileAndDebug,"allocating EVX_STATE[%d]\n",array_size);
	    evx_state = new EVX_STATE[array_size];
	    nic_msg.read_data(evx_state,array_size*sizeof(EVX_STATE),sts);
	    if (!sts.ok())
		bool_result = TRUE;
	    }
	}      
	
    nic_msg.close_read(sts);

    //get the head number
    WORD head = (nic_msg.rhdr())->head; 
        
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
 	logStatusUtlmon(fileAndDebug,"NICIF: Error replying to APPEND NOTIFICATION cmd, %s\n",sts.msg());

    
    //append the routing table
    if (head == 1)
	{
	if (!bool_result)
	    {
	    for (int j=0;j<array_size;j++)
		state_list_1[evx_state[j]].append_uniq(notify_id);	    
	    }
	}
    else if (head == 2)
	{
	if (!bool_result)
	    {
	    for (int j=0;j<array_size;j++)
		state_list_2[evx_state[j]].append_uniq(notify_id);	    
	    }
	}
    else
	{
	logStatusUtlmon(fileAndDebug,"Append notification error, Illegal head %d\n",head);
	bool_result = TRUE;
	}
    

    logStatusUtlmon(fileAndDebug,"do_append_notification():state list content. \n");
    print_notification_table();
    
    //send the result
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
 	logStatusUtlmon(fileAndDebug,"NICIF: Error writing the result of APPEND NOTIFICATION cmd, %s\n",sts.msg());

    nic_msg.close_write(sts);

    if (evx_state)
	delete [] evx_state;
    }


////////////////////////////////////////////////////////////////////////
//-h-  VOID VOID do_delete_notification()
//
//	&ipc_msg -	IPC_MSG initialized with DSP_MSG
//
//	Reads the notify_id and the EVX_STATE and deletes them from 
//	the Notification Routing Table
//
VOID do_delete_notification()
    {
    STS sts;
    WORD notify_id;
    BOOL bool_result = FALSE;
    int array_size;
    EVX_STATE *evx_state;

    logStatusUtlmon(fileAndDebug,"NICIF: do_delete_notification()\n");
    sts.clear();
    nic_msg.read(notify_id,sts);
    if (!sts.ok())
	bool_result = TRUE;
    else
	{
	nic_msg.read(array_size,sts);
	if (!sts.ok())
	    bool_result = TRUE;
	else
	    {
	    logStatusUtlmon(fileAndDebug,"allocating EVX_STATE[%d]\n",array_size);
	    evx_state = new EVX_STATE[array_size];
	    nic_msg.read_data(evx_state,array_size*sizeof(EVX_STATE),sts);
	    if (!sts.ok())
		bool_result = TRUE;
	    }
	}      
	
    nic_msg.close_read(sts);

    //get the head number
    WORD head = (nic_msg.rhdr())->head;  
        
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
 	logStatusUtlmon(fileAndDebug,"NICIF: Error replying to DELETE NOTIFICATION cmd, %s\n",sts.msg());

    
    //update the routing table
    if (head == 1)
	{
        // Loop through the list of evx states and remove each one from the
        // routine table.  It is OK if we fail to remove a requested evx state
        // because it does not exist in the table.  The client deliberately does 
        // not care about this state.
        for (int j=0;j<array_size;j++)
            {
            state_list_1[evx_state[j]].del_elem(notify_id);
            }
        }
    else if (head == 2)
	{
        // Loop through the list of evx states and remove each one from the
        // routine table.  It is OK if we fail to remove a requested evx state
        // because it does not exist in the table.  The client deliberately does 
        // not care about this state.
        for (int j=0;j<array_size;j++)
            {
            bool_result = !(state_list_2[evx_state[j]].del_elem(notify_id));
            }
	}
    else
	{
	logStatusUtlmon(fileAndDebug,"Delete notification error, Illegal head %d\n",head);
	bool_result = TRUE;
	}

    logStatusUtlmon(fileAndDebug,"do_delete_notification():state list content. \n");
    print_notification_table();
    
    //send the result
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
 	logStatusUtlmon(fileAndDebug,"NICIF: Error writing the result of DELETE NOTIFICATION cmd, %s\n",sts.msg());

    nic_msg.close_write(sts);

    if (evx_state)
	delete [] evx_state;
    }


////////////////////////////////////////////////////////////////////////
//-h-  VOID VOID do_close_notification()
//
//	&ipc_msg -	IPC_MSG initialized with DSP_MSG
//
//	Reads the notify_id and closes the connection
//
VOID do_close_notification()
    {
    STS sts;
    WORD notify_id;
    BOOL bool_result = FALSE;

    logStatusUtlmon(fileAndDebug,"NICIF: do_close_notification()\n");
    sts.clear();
    nic_msg.read(notify_id,sts);
    if (!sts.ok())
	bool_result = TRUE;
   
    nic_msg.close_read(sts);

    //get the head number
    WORD head = (nic_msg.rhdr())->head;  
        
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
 	logStatusUtlmon(fileAndDebug,"NICIF: Error replying to CLOSE NOTIFICATION cmd, %s\n",sts.msg());

    
    //close the connection and update the routing table
    close_request(NET_EVENT,&objects[id(notify_id)]);

    logStatusUtlmon(fileAndDebug,"do_close_notification():state list content. \n");
    print_notification_table();
    
    //send the result
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
 	logStatusUtlmon(fileAndDebug,"NICIF: Error writing the result of DELETE NOTIFICATION cmd, %s\n",sts.msg());

    nic_msg.close_write(sts);

    
    }


///////////////////////////// Command Notification Functions ///////////////////////

////////////////////////////////////////////////////////////////////////
//-h-  VOID sendCmdNotification(OBJECT *obj, DSP_MSG buf, EVX_NOTIFY_COMMANDS command)
//
//	*obj 	-	Object read in
//	buf	-	msg read in
//	command	-	type of command notification
//
//	Send the command notification. Reads the associated data
//	and  routes them to the registered processes. Does not have
//	any knowledge of the actual data, this is more efficient
//	implementation than reading the data one at time.
//
VOID sendCmdNotification(OBJECT *obj, DSP_HDR buf, EVX_NOTIFY_COMMANDS command)
    {
    OBJECT *destobj;

    SOCK_IPC * dest_sock;
    
    //loop until no more data in the socket
    for (int i=0;;i++)
	{ // upper for
	if (buf.head == 1)
	    {
	    //run through the list of destinations for head 1
	    for (int j=0;j<command_list_1[command].len();j++)
		{
		destobj = &objects[id(command_list_1[command][j])];
		if (destobj->attached && destobj->socket)
		    {
		    logStatus(fileAndDebug,"Sending command %d to destination = %d (Head 1)\n",command,command_list_1[command][j]);

		    //update the destination
		    buf.dest = command_list_1[command][j];

                    dest_sock = objAttached (destobj,&buf);
                    if (dest_sock)
                        //send out the msg
                        sendMsg(destobj,&buf, msg_relay);
	    	    
		    }
		else
		    logStatus(fileAndDebug,"Destination %d not attached (Head 1)\n",command_list_1[command][j]);
		}//for
	    }

	else if (buf.head == 2)
	    {
	    //run through the list of destinations for head 2
	    for (int j=0;j<command_list_2[command].len();j++)
		{
		destobj = &objects[id(command_list_2[command][j])];
		if (destobj->attached && destobj->socket)
		    {
		    logStatus(fileAndDebug,"Sending state %d to destination (head 2) = %d\n",command,state_list_2[command][j]);

		    //update the destination
		    buf.dest = command_list_2[command][j];

                    dest_sock = objAttached (destobj,&buf);
                    if (dest_sock)
                        //send out the msg
                        sendMsg(destobj,&buf, msg_relay);
	    	    
		    }
		else
		    logStatus(fileAndDebug,"Destination %d not attached (head 2)\n",command_list_2[command][j]);
		}//for
	    }
	else
	    {
	    logStatus(fileAndDebug,"NICIF: Error, Illegal head = %d\n",buf.head);
	    break;
	    }
	
	//check if more data to be read
	if (buf.eoc)
	    {
	    logStatus(fileAndDebug,"End of command, loop = %d\n",i);
	    break;
	    }
	else
	    readMsg(obj,&buf);
	}//forever

    }


////////////////////////////////////////////////////////////////////////
//-h-  VOID sendRecipeAvailableNotificationHd1(OBJECT *obj, DSP_HDR *buf, EVX_NOTIFY_COMMANDS command)
//
//	*obj 	-	Object read in
//	buf	-	msg read in
//	command	-	type of command notification
//
//	Send the command notification. Reads the associated data
//	and  routes them to the registered processes. 
//
VOID sendRecipeAvailableNotificationHd1(OBJECT *obj, DSP_HDR *buf, EVX_NOTIFY_COMMANDS command)
{
    STS sts;
    
    // read the recipe from the msg.
    int rsize = 0;
    sts.clear();
    nic_msg.read_data(&rsize, sizeof(rsize), sts);
    if (!sts.ok()) {
	fprintf(stdout, "rsize error: %s\n", sts.msg());
    }
    char *recipe_text = new char[rsize + 4];
    if (rsize > 0) {
	sts.clear();
	nic_msg.read_lstr_buff(recipe_text, rsize + 4, sts);
	if (!sts.ok()) {
	    fprintf(stdout, "recipe_text error: %s\n", sts.msg());
	}	    
    }
    sts.clear();
    nic_msg.close_read(sts);
    
    OBJECT *destobj;
    SOCK_IPC * dest_sock;
    DSP_HDR dest_hdr;
    bool result = false;
    bool found_client = false;
    int numAvailableClients = command_list_1[command].len();
    if (numAvailableClients) 
    {
	format_dsp_hdr(&dest_hdr, DEV_DSPIF, DEV_DSPIF, buf->cmd, buf->head, STS_OK); 
	//run through the list of destinations for head 1
	for (int j=0;j<command_list_1[command].len();j++)
	{
	    destobj = &objects[id(command_list_1[command][j])];
	    if (destobj->attached && destobj->socket)
	    {
		logStatus(fileAndDebug,"Sending command %d to destination = %d (Head 1)\n",command,command_list_1[command][j]);

		//update the destination
		dest_hdr.dest = command_list_1[command][j];
		dest_sock = objAttached (destobj, &dest_hdr);
		if (dest_sock) {
		    LockFd lock(dest_sock);
		    //send out the msg
		    nic_msg.write_msg(dest_sock, dest_hdr, sts);
		    if (!sts.ok())
                        logStatus(fileAndDebug,"NICIF: Error writing msg for command notification: %d, %s\n", command, sts.msg());
		    int ssize = strlen(recipe_text);
		    nic_msg.write_data(&ssize, sizeof(ssize), sts);
		    if (!sts.ok())
                        logStatus(fileAndDebug,"NICIF: Error writing ssize for command notification: %d, %s\n", command, sts.msg());
		    nic_msg.write_lstr(recipe_text, sts);
		    if (!sts.ok())
                        logStatus(fileAndDebug,"NICIF: Error writing recipe_text for command notification: %d, %s\n", command, sts.msg());
		    nic_msg.close_write(sts);
		    if (!sts.ok())
			logStatus(fileAndDebug,"NICIF: Error close_write for command notification: %d, %s\n", command, sts.msg());
		    nic_msg.read_reply(CMD_R_RECIPE_AVAILABLE_NOTIFICATION, sts);
		    if (!sts.ok())
                        logStatus(fileAndDebug,"NICIF: Error read_reply for command notification: %d, %s\n", command, sts.msg());
		    nic_msg.read_data(&result, sizeof(result), sts);
		    if (!sts.ok())
                        logStatus(fileAndDebug,"NICIF: Error read data for command notification: %d, %s\n", command, sts.msg());
		    nic_msg.close_read(sts);
		    if (!sts.ok())
                        logStatus(fileAndDebug,"NICIF: Error close_read for command notification: %d, %s\n", command, sts.msg());
		    
		    if (result == true) {
			found_client = true;	
			break;  // break from for loop			
		    }
		}	    
	    }
	    else
		logStatus(fileAndDebug,"Destination %d not attached (Head 1)\n",command_list_1[command][j]);
	}//for
    }

    // send the result back to the caller
    DSP_HDR reply;
    SOCK_IPC * reply_sock;
    format_dsp_hdr(&reply, buf->dest, buf->source, CMD_R_RECIPE_AVAILABLE_NOTIFICATION, buf->head, STS_OK);
    reply_sock = objAttached (&objects[id (reply.dest)], &reply);
    if (reply_sock) {
	nic_msg.write_msg (reply_sock, reply, sts);
 	if (!sts.ok())
	    logStatus(fileAndDebug,"NICIF: Error writing msg for CMD_R_RECIPE_AVAILABLE_NOTIFICATION: %s\n", sts.msg());
	nic_msg.write_data (&result, sizeof(result), sts);
 	if (!sts.ok())
	    logStatus(fileAndDebug,"NICIF: Error writing result for CMD_R_RECIPE_AVAILABLE_NOTIFICATION: %s\n", sts.msg());
        sendMsg(&objects[id (reply.dest)], &reply, msg_data);
    }

    // Send the client the recipe to parse again so it can parse for real
    // This is put in the same call because we searched for a client that said
    // it could parse the stream so send the stream to the same client.
    if (found_client == true) {
	dest_hdr.cmd = CMD_RECIPE_DECODE_NOTIFICATION;
	
	//send out the msg
	nic_msg.write_msg(dest_sock, dest_hdr, sts);
	if (!sts.ok())
	    logStatus(fileAndDebug,"NICIF: Error writing msg for CMD_RECIPE_DECODE_NOTIFICATION: %s\n", sts.msg());
	int ssize = strlen(recipe_text);
	nic_msg.write_data(&ssize, sizeof(ssize), sts);
	if (!sts.ok())
	    logStatus(fileAndDebug,"NICIF: Error writing ssize for CMD_RECIPE_DECODE_NOTIFICATION: %s\n", sts.msg());
	nic_msg.write_lstr(recipe_text, sts);
	if (!sts.ok())
	    logStatus(fileAndDebug,"NICIF: Error writing recipe_text for CMD_RECIPE_DECODE_NOTIFICATION: %s\n", sts.msg());
	nic_msg.close_write(sts);

	// nothing else to read back.
    }
}

////////////////////////////////////////////////////////////////////////
//-h-  VOID sendCmdNotification(OBJECT *obj, DSP_MSG buf, EVX_NOTIFY_COMMANDS command)
//
//	*obj 	-	Object read in
//	buf	-	msg read in
//	command	-	type of command notification
//
//	Send the  Command notification. Reads the associated data
//	and  routes them to the registered processes. 
//
VOID sendRecipeAvailableNotification(OBJECT *obj, DSP_HDR buf, EVX_NOTIFY_COMMANDS command)
    {

	if (buf.head == 1) {
	    sendRecipeAvailableNotificationHd1(obj, &buf, command);
	}
	else if (buf.head == 2) {
	    logStatus(fileAndDebug,"NICIF: Error sendRecipeAvailableNotification, Not Supported head = %d\n",buf.head);
	}
	else {
	    logStatus(fileAndDebug,"NICIF: Error sendRecipeAvailableNotification, Illegal head = %d\n",buf.head);
	}
    }


////////////////////////////////////////////////////////////////////////
//-h-  VOID  print_notification_table()
//
//	Prints out the Notification Routing Table
//
//
VOID print_command_notification_table()
    {
    logStatus(fileAndDebug,"Command Notification Routing Table for Head 1\n");
    for (int i=0;i<EVX_MAX_CMD_NOTIFY;i++)
	{
	logStatus(fileAndDebug,"  command_list_1[%d]:\n",i);
	for (int j=0;j<command_list_1[i].len();j++)
	    logStatus(fileAndDebug,"    destination = %d\n",command_list_1[i][j]);
	}

    logStatus(fileAndDebug,"Command Notification Routing Table for Head 2\n");
    for (int i=0;i<EVX_MAX_CMD_NOTIFY;i++)
	{
	logStatus(fileAndDebug,"  command_list_2[%d]:\n",i);
	for (int j=0;j<command_list_2[i].len();j++)
	    logStatus(fileAndDebug,"    destination = %d\n",command_list_2[i][j]);
	}
    }


////////////////////////////////////////////////////////////////////////
//-h-  VOID do_new_notification(OBJECT *obj)     
//
//	*obj	 -	Object read in
//	&ipc_msg -	IPC_MSG initialized with DSP_MSG
//
//	Processes the new command notification command. Initializes the
//	Routing Table.
//
VOID do_new_command_notification(OBJECT *obj)  
    {
    STS sts;
    WORD notify_id;
    BOOL bool_result = FALSE;
    WORD head;
    
    nic_msg.close_read(sts);

    //get the head number
    head = (nic_msg.rhdr())->head;
    
    logStatus(fileAndDebug,"New commmand notification for Head %d, obj->obj_num.num = %d\n",head, obj->obj_num.num);
        
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
 	logStatus(fileAndDebug,"NICIF: Error replying to NEW COMMAND NOTIFICATION cmd, %s\n",sts.msg());

    //set up the data structure, set bool_result if any problem
    notify_id = obj->obj_num.num;

    if (head == 1)
	{
	// The for loop registers each CommandNotify function.
        // Don't do this.  The process needs to explicitly register
	// which commands to be notified for.
	// for (int i=0;i<EVX_MAX_CMD_NOTIFY;i++)
	//    command_list_1[i].append(notify_id);
	}
    else if (head == 2)
	{
	// The for loop registers each CommandNotify function.
        // Don't do this.  The process needs to explicitly register
	// which commands to be notified for.
	// for (int i=0;i<EVX_MAX_CMD_NOTIFY;i++)
	//    command_list_2[i].append(notify_id);
	}
    else
	{
	logStatus(fileAndDebug,"New command notification error, Illegal head %d\n",head);
	bool_result = TRUE;
	}

    logStatus(fileAndDebug,"do_new_command_notification():command list content. \n");
    print_command_notification_table();
       
    
    //send the result
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
 	logStatus(fileAndDebug,"NICIF: Error writing the result of NEW COMMAND NOTIFICATION cmd, %s\n",sts.msg());

    //write the data if the result is FALSE (OK)
    sts.clear();
    if (!bool_result)
	nic_msg.write(notify_id,sts);
    if(!sts.ok())
 	logStatus(fileAndDebug,"NICIF: Error writing the notify_id of NEW COMMAND NOTIFICATION cmd, %s\n",sts.msg());
    
    sts.clear();
    nic_msg.close_write(sts);
    if(!sts.ok())
 	logStatus(fileAndDebug,"NICIF: Error in close_write of the result of NEW COMMAND NOTIFICATION cmd, %s\n",sts.msg());
   
    }


////////////////////////////////////////////////////////////////////////
//-h-  VOID VOID do_append_command_notification()
//
//	&ipc_msg -	IPC_MSG initialized with DSP_MSG
//
//	Reads the notify_id and the EVX_STATE and adds to
//	the Notification Routing Table
//
VOID do_append_command_notification()
    {
    STS sts;
    WORD notify_id;
    BOOL bool_result = FALSE;
    int array_size;
    EVX_NOTIFY_COMMANDS *evx_cmd;

    logStatus(fileAndDebug,"NICIF: do_append_command_notification()\n");
    sts.clear();
    nic_msg.read(notify_id,sts);
    if (!sts.ok())
	bool_result = TRUE;
    else
	{
	nic_msg.read(array_size,sts);
	if (!sts.ok())
	    bool_result = TRUE;
	else
	    {
	    logStatus(fileAndDebug,"allocating EVX_NOTIFY_COMMANDS[%d]\n",array_size);
	    evx_cmd = new EVX_NOTIFY_COMMANDS[array_size];
	    nic_msg.read_data(evx_cmd,array_size*sizeof(EVX_NOTIFY_COMMANDS),sts);
	    if (!sts.ok())
		bool_result = TRUE;
	    }
	}      
	
    nic_msg.close_read(sts);

    //get the head number
    WORD head = (nic_msg.rhdr())->head; 
        
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
 	logStatus(fileAndDebug,"NICIF: Error replying to APPEND COMMAND NOTIFICATION cmd, %s\n",sts.msg());

    
    //append the routing table
    if (head == 1)
	{
	if (!bool_result)
	    {
	    for (int j=0;j<array_size;j++)
		command_list_1[evx_cmd[j]].append_uniq(notify_id);	    
	    }
	}
    else if (head == 2)
	{
	if (!bool_result)
	    {
	    for (int j=0;j<array_size;j++)
		command_list_2[evx_cmd[j]].append_uniq(notify_id);	    
	    }
	}
    else
	{
	logStatus(fileAndDebug,"Append command notification error, Illegal head %d\n",head);
	bool_result = TRUE;
	}
    

    logStatus(fileAndDebug,"do_append_command_notification():state list content. \n");
    print_command_notification_table();
    
    //send the result
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
 	logStatus(fileAndDebug,"NICIF: Error writing the result of APPEND COMMAND NOTIFICATION cmd, %s\n",sts.msg());

    sts.clear();
    nic_msg.close_write(sts);
    if(!sts.ok())
 	logStatus(fileAndDebug,"NICIF: Error in close_write of the result of APPEND NOTIFICATION cmd, %s\n",sts.msg());

    if (evx_cmd)
	delete [] evx_cmd;
    }


////////////////////////////////////////////////////////////////////////
//-h-  VOID VOID do_delete_command_notification()
//
//	&ipc_msg -	IPC_MSG initialized with DSP_MSG
//
//	Reads the notify_id and the EVX_STATE and deletes them from 
//	the Notification Routing Table
//
VOID do_delete_command_notification()
    {
    STS sts;
    WORD notify_id;
    BOOL bool_result = FALSE;
    int array_size;
    EVX_NOTIFY_COMMANDS *evx_cmd;

    logStatus(fileAndDebug,"NICIF: do_delete_command_notification()\n");
    sts.clear();
    nic_msg.read(notify_id,sts);
    if (!sts.ok())
	bool_result = TRUE;
    else
	{
	nic_msg.read(array_size,sts);
	if (!sts.ok())
	    bool_result = TRUE;
	else
	    {
	    logStatus(fileAndDebug,"allocating EVX_NOTIFY_COMMANDS[%d]\n",array_size);
	    evx_cmd = new EVX_NOTIFY_COMMANDS[array_size];
	    nic_msg.read_data(evx_cmd,array_size*sizeof(EVX_NOTIFY_COMMANDS),sts);
	    if (!sts.ok())
		bool_result = TRUE;
	    }
	}      
	
    nic_msg.close_read(sts);

    //get the head number
    WORD head = (nic_msg.rhdr())->head;  
        
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
 	logStatus(fileAndDebug,"NICIF: Error replying to DELETE COMMAND NOTIFICATION cmd, %s\n",sts.msg());

    
    //update the routing table
    if (head == 1)
	{
        // Loop through the list of evx states and remove each one from the
        // routine table.  It is OK if we fail to remove a requested evx state
        // because it does not exist in the table.  The client deliberately does 
        // not care about this state.
        for (int j=0;j<array_size;j++)
            {
            command_list_1[evx_cmd[j]].del_elem(notify_id);
            }
        }
    else if (head == 2)
	{
        // Loop through the list of evx states and remove each one from the
        // routine table.  It is OK if we fail to remove a requested evx state
        // because it does not exist in the table.  The client deliberately does 
        // not care about this state.
        for (int j=0;j<array_size;j++)
            {
            bool_result = !(command_list_2[evx_cmd[j]].del_elem(notify_id));
            }
	}
    else
	{
	logStatus(fileAndDebug,"Delete notification error, Illegal head %d\n",head);
	bool_result = TRUE;
	}

    logStatus(fileAndDebug,"do_delete_notification():state list content. \n");
    print_command_notification_table();
    
    //send the result
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
 	logStatus(fileAndDebug,"NICIF: Error writing the result of DELETE COMMAND NOTIFICATION cmd, %s\n",sts.msg());

    sts.clear();
    nic_msg.close_write(sts);
    if(!sts.ok())
 	logStatus(fileAndDebug,"NICIF: Error in close_write of the result of DELETE COMMAND NOTIFICATION cmd, %s\n",sts.msg());

    if (evx_cmd)
	delete [] evx_cmd;
    }


////////////////////////////////////////////////////////////////////////
//-h-  VOID VOID do_close_command_notification()
//
//	&ipc_msg -	IPC_MSG initialized with DSP_MSG
//
//	Reads the notify_id and closes the connection
//
VOID do_close_command_notification()
    {
    STS sts;
    WORD notify_id;
    BOOL bool_result = FALSE;

    logStatus(fileAndDebug,"NICIF: do_close_command_notification()\n");
    sts.clear();
    nic_msg.read(notify_id,sts);
    if (!sts.ok())
	bool_result = TRUE;
   
    nic_msg.close_read(sts);

    //get the head number
    WORD head = (nic_msg.rhdr())->head;  
        
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
 	logStatus(fileAndDebug,"NICIF: Error replying to CLOSE COMMAND NOTIFICATION cmd, %s\n",sts.msg());

    
    //close the connection and update the routing table
    close_request(NET_EVENT,&objects[id(notify_id)]);

    logStatus(fileAndDebug,"do_close_command_notification():state list content. \n");
    print_command_notification_table();
    
    //send the result
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
 	logStatus(fileAndDebug,"NICIF: Error writing the result of CLOSE COMMAND NOTIFICATION cmd, %s\n",sts.msg());

    sts.clear();
    nic_msg.close_write(sts);
    if(!sts.ok())
 	logStatus(fileAndDebug,"NICIF: Error in close_write of the result of CLOSE COMMAND NOTIFICATION cmd, %s\n",sts.msg());

    
    }


//////////////////////////////////// RPC Functions //////////////////////////////

//////////////////////////////////////////////////////////////
// -h- void do_set_pgm_loaded()
//
//	Reads and sets the is_pgm_loaded flag
//
void do_set_pgm_loaded()
    {
    STS sts;
    BOOL bool_result = FALSE;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    //read the data
    sts.clear();
    if (cmd == DSP_SET_PGM_LOADED)
	{
	nic_msg.read(is_pgm_loaded[head],sts);
	logStatusUtlmon(fileAndDebug,"Set is_pgm_loaded = %d\n",is_pgm_loaded[head]);
        if (is_pgm_loaded[head] == NO) // Program is unloaded
            reset_session_info(head);
	}

    else if (cmd == DSP_SET_ENVISION_LOADED)
	{
	nic_msg.read(is_envision_loaded[head],sts);
	logStatusUtlmon(fileAndDebug,"Set is_envision_loaded = %d\n",is_envision_loaded[head]);
	}
    else
	{
	logStatusUtlmon(fileAndDebug, "Illegal command: 0x%x in do_set_pgm_loaded()\n",cmd);
	bool_result = TRUE;
	}
    
    if (!sts.ok())
	{
	logStatusUtlmon(fileAndDebug, "Error reading command: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
	bool_result = TRUE;
	}
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying to  cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);
    
    }


//////////////////////////////////////////////////////////////
// -h- void do_set_tester_tcid()
//
//	Reads and sets the tester_tcid
//
void do_set_tester_tcid()
    {
    STS sts;
    BOOL bool_result = FALSE;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    //read the data
    sts.clear();

    nic_msg.read(tester_tcid, sts);
    logStatusUtlmon(fileAndDebug,"Set tester_tcid = %d\n",tester_tcid);

    if (!sts.ok())
	{
	logStatusUtlmon(fileAndDebug, "Error reading command: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
	bool_result = TRUE;
	}
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying to  cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);
    
    }


// -h- void do_set_pgm_running()
//
//	Reads and sets the is_pgm_running flag
//
void do_set_pgm_running()
    {
    STS sts;
    BOOL bool_result = FALSE;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    //read the data
    sts.clear();
    nic_msg.read(is_pgm_running[head],sts);

    logStatusUtlmon(fileAndDebug,"Set is_pgm_running = %d\n",is_pgm_running[head]);

    if (!sts.ok())
	{
	logStatusUtlmon(fileAndDebug, "Error reading command: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
	bool_result = TRUE;
	}
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying to cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);
    
    }


//-h- void do_set_pgm_load_status() 
// 
//       &ipc_msg -
// 
// Read and set the load status and string for this head.
//
void do_set_pgm_load_status()
    {
    STS sts;
    BOOL bool_result = FALSE;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    // Read the data.
    sts.clear();
    nic_msg.read(&load_status[head], sizeof(load_status[head]), sts);
    if (!sts.ok())
	{
	logStatusUtlmon(fileAndDebug, "Error reading (load_status) in command: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
	bool_result = TRUE;
	}
    
    sts.clear();
    nic_msg.read_lstr_buff(load_status_string[head],MAX_PNAME,sts);
    if (!sts.ok())
	{
	logStatusUtlmon(fileAndDebug, "Error reading (load_status_string) in command: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
	bool_result = TRUE;
	}
    
    nic_msg.close_read(sts);

    // Reply to the socket communication.
    sts.clear();
    nic_msg.reply(STS_OK, sts);
    if (!sts.ok())
        {
	logStatusUtlmon(fileAndDebug, "Error replying to cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
	}
    
    // Send the result.
    sts.clear();
    nic_msg.write(bool_result, sts);
    if(!sts.ok())
        {
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
	}

    nic_msg.close_write(sts);

    return;
    }


//-h- void do_set_pgm_name()
//
//	Reads and set the program name
//
void do_set_pgm_name()
    {
    STS sts;
    BOOL bool_result = FALSE;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    //read the data
    sts.clear();
    nic_msg.read_lstr_buff(pgm_name[head],MAX_PNAME,sts);
    if (!sts.ok())
	{
	logStatusUtlmon(fileAndDebug, "Error reading command: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
	bool_result = TRUE;
	}
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying to cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    
    nic_msg.close_write(sts);
    
    
    }

//-h- void do_set_pgm_path()
//
//	Reads and sets the program path
//
void do_set_pgm_path()
    {
    STS sts;
    BOOL bool_result = FALSE;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    //read the data
    sts.clear();
    nic_msg.read_lstr_buff(pgm_path[head],MAX_PNAME,sts);
    if (!sts.ok())
	{
	logStatusUtlmon(fileAndDebug, "Error reading command: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
	bool_result = TRUE;
	}
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying to cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);
    

    }

//-h- void do_set_user_info()
//
//	Reads and sets the user info
//	
void do_set_user_info()
    {
    STS sts;
    BOOL bool_result = FALSE;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    //read the data
    sts.clear();
    nic_msg.read_lstr_buff(user_info[head],MAX_PNAME,sts);
    if (!sts.ok())
	{
	logStatusUtlmon(fileAndDebug, "Error reading command: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
	bool_result = TRUE;
	}
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying to cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);
    
    }


//-h- void do_set_user_name()
//
//	Reads and sets the user name
//	
void do_set_user_name()
    {
    STS sts;
    BOOL bool_result = FALSE;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    // Read the data.
    sts.clear();
    nic_msg.read_lstr_buff(user_name[head], MAX_PNAME, sts);
    if (!sts.ok())
	{
	logStatusUtlmon(fileAndDebug, "Error reading command: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
	bool_result = TRUE;
	}
    nic_msg.close_read(sts);
    
    // Reply to the socket communication.
    sts.clear();
    nic_msg.reply(STS_OK, sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying to cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    
    // Send the result.
    sts.clear();
    nic_msg.write(bool_result, sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    
    nic_msg.close_write(sts);

    return;
    }


//-h- void do_set_user_id()
//
//	reads and sets the user id of the owner of the session/program
//
void do_set_user_id()
    {
    STS sts;
    BOOL bool_result = FALSE;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    //read the data
    sts.clear();
    nic_msg.read(user_id[head],sts);
    if (!sts.ok())
	{
	logStatusUtlmon(fileAndDebug, "Error reading command: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
	bool_result = TRUE;
	}
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying to cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    
    nic_msg.close_write(sts);
    

    }

//-h- void do_set_start_time()
//
//	Reads and sets the start time	
//
void do_set_start_time()
    {
    STS sts;
    BOOL bool_result = FALSE;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    //read the data
    sts.clear();
    nic_msg.read_lstr_buff(start_time[head],MAX_PNAME,sts);
    if (!sts.ok())
	{
	logStatusUtlmon(fileAndDebug, "Error reading command: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
	bool_result = TRUE;
	}
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying to cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);
    

    }

//-h- void do_set_display()
//
//	Reads and sets the display for the session tools
//
void do_set_display()
    {
    STS sts;
    BOOL bool_result = FALSE;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    //read the data
    sts.clear();
    nic_msg.read_lstr_buff(display[head],MAX_PNAME,sts);
    if (!sts.ok())
	{
	logStatusUtlmon(fileAndDebug, "Error reading command: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
	bool_result = TRUE;
	}
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying to cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    
    nic_msg.close_write(sts);
    

    }


//-h- void do_set_operation_mode()
//
//	Reads and sets the operation  mode
//
void do_set_operation_mode()
    {
    STS sts;
    BOOL bool_result = FALSE;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    DSP_MSG buf;
    
    //read the data
    sts.clear();
    nic_msg.read(&op_mode[head],sizeof(op_mode[head]),sts);
    if (!sts.ok())
	{
	logStatusUtlmon(fileAndDebug, "Error reading command: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
	bool_result = TRUE;
	}
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying to cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    
    nic_msg.close_write(sts);
    }

//-h- void do_set_tester_mode()
//
//	Reads and sets the tester mode
//
void do_set_tester_mode()
    {
    STS sts;
    BOOL bool_result = FALSE;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    //read the data
    sts.clear();
    nic_msg.read(&tester_mode,sizeof(tester_mode),sts);
    if (!sts.ok())
	{
	logStatusUtlmon(fileAndDebug, "Error reading command: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
	bool_result = TRUE;
	}
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying to cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    
    nic_msg.close_write(sts);
   
    }


//-h- void do_set_envif_pid()
//
//	reads and sets the pid of the envif process
//
void do_set_envif_pid()
    {
    STS sts;
    BOOL bool_result = FALSE;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    //read the data
    sts.clear();

    pid_t epid;
    nic_msg.read(epid,sts);
    if (epid != -1)     // Only remember running processes
        envif_pid[head] = epid;

    if (!sts.ok())
	{
	logStatusUtlmon(fileAndDebug, "Error reading command: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
	bool_result = TRUE;
	}
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying to cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    
    nic_msg.close_write(sts);
    

    }

// -h- void do_set_eimproc_running()
//
//	Reads and sets the is_eimproc_running flag
//
void do_set_eimproc_running()
    {
    STS sts;
    BOOL bool_result = FALSE;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    //read the data
    sts.clear();
    nic_msg.read(is_eimproc_running,sts);

    logStatusUtlmon(fileAndDebug,"Set is_eimproc_running = %d\n",is_eimproc_running);

    if (!sts.ok())
	{
	logStatusUtlmon(fileAndDebug, "Error reading command: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
	bool_result = TRUE;
	}
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying to cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write(bool_result,sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);
    
    }


//-h- void do_is_tester_ready()
//
//	Returns if the tester is ready or not
//
void do_is_tester_ready()
    {
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;

    BOOL ready_result = get_tester_ready_status();

    nic_msg.close_read(sts);

    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write(ready_result,sts);
   
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);
    
    }



//-h- void do_is_pgm_loaded()
//
//	Returns if a program is loaded or not, i.e., session running or not
//
void do_is_pgm_loaded()
    {
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    if (cmd == DSP_IS_PGM_LOADED)
	nic_msg.write(is_pgm_loaded[head],sts);
    else if (cmd == DSP_IS_ENVISION_LOADED)
	nic_msg.write(is_envision_loaded[head],sts);
    else if (cmd == DSP_IS_TESTER_LOADED)
        {
        BOOL bool_result = FALSE;
        for(WORD hd = 1; hd <= MAX_HEADS; hd++)
            {  
            if (is_pgm_loaded[hd])
                {
                bool_result = TRUE;
                break;
                }
            }
        nic_msg.write(bool_result,sts);
        }
    else
	{
	logStatusUtlmon(fileAndDebug, "Illegal command: %s in do_is_pgm_loaded()\n",dsp_cmd_text(cmd));
	}
    
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);
    
    }

//-h- void do_is_pgm_running()
//
//	Returns if a program running or not, i.e., session running or not
//
void do_is_pgm_running()
    {
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    nic_msg.close_read(sts);
    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    
    //send the result 
    sts.clear();
    nic_msg.write(is_pgm_running[head],sts);

   
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);
    
    }


//-h- void do_get_pgm_load_status() 
// 
//       &ipc_msg -
//
// Sends back the load status and string.
//
void do_get_pgm_load_status()
    {
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    nic_msg.close_read(sts);

    // Reply to the socket communication.
    sts.clear();
    nic_msg.reply(STS_OK, sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
	
    // Send the result.
    sts.clear();
    nic_msg.write(load_status[head], sts);
    if (!sts.ok())
        logStatusUtlmon(fileAndDebug, "Error writing the result(load_status) of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    nic_msg.write_lstr(load_status_string[head], sts);
    if (!sts.ok())
       logStatusUtlmon(fileAndDebug, "Error writing the result(load_status_string) of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    
    nic_msg.close_write(sts);

    return;
    }


//-h- void do_get_tester_tcid()
//
//	Returns the tester tcid
//
void do_get_tester_tcid()
    {
    STS sts;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    // get the tester_tcid
    if (tester_tcid < 0) {
        if (tester_mode == EVX_HW_MODE) {
            tester_tcid = EVX_TESTER_TCID;
        } else {
            tester_tcid = getTcid();
        } // end if
    } // end if
    
    //send the result 
    sts.clear();
    nic_msg.write(tester_tcid, sts);
   
    
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);
    
    }



//-h- void do_get_pgm_name()
//
//	returns the program name
//
void do_get_pgm_name()
    {
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write_lstr(pgm_name[head],sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);
    
    }

//-h- void do_get_pgm_path()
//
//	Returns the program path
//
void do_get_pgm_path()
    {
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write_lstr(pgm_path[head],sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);

    }

//-h- void do_get_user_info()
//
//	Returns the user info
//
void do_get_user_info()
    {
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write_lstr(user_info[head],sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);

    }


//-h- void do_get_user_name()
//
//	Returns the user name
//
void do_get_user_name()
    {
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    nic_msg.close_read(sts);
    
    // Reply to the socket communication.
    sts.clear();
    nic_msg.reply(STS_OK, sts);
    if (!sts.ok())
       logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    
    // Send the result .
    sts.clear();
    nic_msg.write_lstr(user_name[head], sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    nic_msg.close_write(sts);

    return;
    }


//-h- void do_get_user_id()
//
//	Returns the user id
//
void do_get_user_id()
    {
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write(user_id[head],sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);

    }

//-h- void do_get_start_time()
//
//	Returns the start time
//
void do_get_start_time()
    {
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write_lstr(start_time[head],sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);

    }


//-h- void do_get_display()
//
//	Returns the display for the session tools
//
void do_get_display()
    {
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write_lstr(display[head],sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);

    }


//-h- void do_get_nic_ltxhome()
//
//	Returns the value of LTXHOME
//
void do_get_nic_ltxhome()
    {
    STS sts;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write_lstr( (char *)ltxhome(),sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);

    }

//-h- void do_get_operation_mode()
//
//	Returns the operation mode
//
void do_get_operation_mode()
    {
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write(op_mode[head],sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);

    }

//-h- void do_get_tester_mode()
//
//	Returns the tester mode
//
void do_get_tester_mode()
    {
    STS sts;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write(tester_mode,sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);

    }



//-h- void do_get_tester_hostid()
//
//	Returns the hostid where tester is running
//
void do_get_tester_hostid()
{
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    nic_msg.close_read(sts);

    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    //  get the tester workstation hostid.
    //  To avoid the multiple ip for a single workstation
    //  and aliases to the host name hostid is used - stp
    
    host_id[head] = gethostid();

    //send the result 
    sts.clear();
    nic_msg.write(host_id[head], sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);
    }

//-h- void do_get_envif_pid()
//
//	Returns the pid of the envif process
//
void do_get_envif_pid()
    {
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    nic_msg.close_read(sts);

    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    
    //send the result 
    sts.clear();
    nic_msg.write(envif_pid[head],sts);
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);

    }

//-h- void do_is_eimproc_running()
//
//	Returns if eimproc is running or not
//
void do_is_eimproc_running()
    {
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    nic_msg.close_read(sts);
    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    
    //send the result 
    sts.clear();
    nic_msg.write(is_eimproc_running,sts);

   
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);
    
    }


//-h- void do_get_session_type()
//
//	Returns ev_session_type
//
void do_get_session_type()
    {
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    nic_msg.close_read(sts);
    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    
    //send the result 
    sts.clear();
    nic_msg.write(MTP_Client::GetSessionType(),sts);

   
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);
    
    }

//-h- void do_is_gem_running()
//
//	Returns if a gem is running in this tester or not
//
void do_is_gem_running()
    {
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;
    
    nic_msg.close_read(sts);
    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying do_is_gem_running, %s\n",sts.msg());
    
    //send the result 
    sts.clear();
    nic_msg.write(is_gem_running[head],sts);

   
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of do_is_gem_running: %s\n",sts.msg());
    nic_msg.close_write(sts);
    
    }

//-h- void do_get_default_file_filter()
//
//	Returns the default file filter based on the input token
//      and current program state.
//
void do_get_default_file_filter(void)
{
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;

    char *l_filterType = NULL;

    nic_msg.read_lstr(l_filterType, sts);
    STS_CODE l_code = STS_OK;
    if (!sts.ok() || (NULL == l_filterType)) {
	logStatusUtlmon(fileAndDebug, "Error reading token for cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
        l_code = STS_INSUFFICIENT_DATA;
    }

    nic_msg.close_read(sts);

    const char *l_defaultFileFilter = NULL;
   
    if (STS_OK == l_code) {
        if (stricmp("load", l_filterType) == 0) {
            if (EVX_NO_SESSION_TYPE == allowed_session_type[head]) l_code = STS_INSUFFICIENT_DATA; 
            else l_defaultFileFilter = default_load_filter[allowed_session_type[head]];
	}
        else if (stricmp("overlay", l_filterType) == 0) {
            if (EVX_NO_SESSION_TYPE == MTP_Client::GetSessionType()) l_code = STS_INSUFFICIENT_DATA; 
            else l_defaultFileFilter = default_overlay_filter[MTP_Client::GetSessionType()];
	}
        else l_code = STS_BAD_DATA_FOUND;
    }
    
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(l_code,sts); // let the caller know of the fail on read.
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());

    if (STS_OK == l_code) {
        //send the result 
        sts.clear();
        nic_msg.write_lstr((TEXT *) l_defaultFileFilter,sts);
    }

   
    if(!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing the result of cmd: %s, %s\n",dsp_cmd_text(cmd),sts.msg());
    nic_msg.close_write(sts);

    if (NULL != l_filterType) delete [] l_filterType;
    
}

//-h- void reset_session_info()
//
//  Reset session info including user info, program info, etc.
//
void reset_session_info(int head)
    {
    if (head < 0 || head > MAX_HEADS)
        {
        logStatusUtlmon(fileAndDebug, "Error reset_session_info(): invalid head specified (%d)\n", head);
        return;
        }
    
    user_id[head] = 0;
    bzero(user_name[head], MAX_PNAME);
    bzero(user_info[head], MAX_PNAME);
    bzero(pgm_name[head], MAX_PNAME);
    bzero(pgm_path[head], MAX_PNAME);
    bzero(start_time[head], MAX_PNAME);
    bzero(display[head], MAX_PNAME);
    }

//-h- void do_register_recipe_extension()
//
//	registers the given extension as one we can handle.
//
void do_register_recipe_extension()
    {
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;

    //read the data
    char *temp = new char[BUFSIZ];
    sts.clear();
    nic_msg.read_lstr_buff(temp,BUFSIZ,sts);
    if (!sts.ok())
	{
	logStatusUtlmon(fileAndDebug, "Error reading recipe extension: %s\n",sts.msg());
	}
    nic_msg.close_read(sts);
        
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying to recipe extension: %s\n",sts.msg());

    // check if this extension already exists
    // if so then add it to the error list
    // remove leading '.' if it exists
    char *ptemp = strchr(temp, '.');
    char *presult = NULL;
    if (NULL == ptemp)
	presult = temp;
    else
	presult = ptemp+1;

    bool duplicate = false;
    if (strlen(presult) > 0) {
	int nsize = extensionList.size();
	for (int ii=0; ii<nsize; ii++) {
	    if (extensionList[ii].compare(presult) == 0) {
		duplicate = true;
		break;
	    }	
	}
	if (duplicate) {
	    int esize = extensionErrorList.size();
	    bool duplicate_exist = false;
	    for (int ii=0; ii<esize; ii++) {
		if (extensionErrorList[ii].compare(presult) == 0) {
		    duplicate_exist = true;
		    break;
		}
	    }
	    if (false == duplicate_exist)
		extensionErrorList.push_back(presult);
	}
	else
	    extensionList.push_back(presult);
    }

    int ext_len = 0;
    if(false == duplicate) 
	ext_len = strlen(presult);

    sts.clear();
    nic_msg.write_data(&ext_len,sizeof(ext_len), sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error writing ext_len to recipe ext: %s\n",sts.msg());
    
    if (ext_len > 0) {
	sts.clear();
	nic_msg.write_lstr(presult, sts);
	if (!sts.ok())
	    logStatusUtlmon(fileAndDebug, "Error writing presult to recipe ext: %s\n",sts.msg());
    }
    sts.clear();
    nic_msg.close_write(sts);

    if (NULL != temp) {
	delete []temp;
	temp = NULL;
    }
    
   }

//-h- void do_unregister_recipe_extension()
//
//	unregisters the given extension as one we can handle.
//
void do_unregister_recipe_extension()
    {
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;

    //read the data
    char *temp = new char[BUFSIZ];
    sts.clear();
    nic_msg.read_lstr_buff(temp,BUFSIZ,sts);
    if (!sts.ok())
	{
	logStatusUtlmon(fileAndDebug, "Error reading recipe extension unregister: %s\n",sts.msg());
	}
    sts.clear();
    nic_msg.close_read(sts);
        
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying to unregister recipe: %s\n",sts.msg());

    // check if this extension already exists
    // if so then add it to the error list
    // remove leading '.' if it exists
    char *ptemp = strchr(temp, '.');
    char *presult = NULL;
    if (NULL == ptemp)
	presult = temp;
    else
	presult = ptemp+1;

    int foundIndex = -1;;
    if (strlen(presult) > 0) {
	int nsize = extensionList.size();
	for (int ii=0; ii<nsize; ii++) {
	    if (extensionList[ii].compare(presult) == 0) {
		foundIndex = ii;;
		break;
	    }	
	}
    }
    bool result = false;
    if (foundIndex >= 0) {
	extensionList.erase(extensionList.begin()+foundIndex);
	result = true;
    }
    sts.clear();
    nic_msg.write_data(&result, sizeof(result), sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error sending result to unregister recipe: %s\n",sts.msg());
    
    nic_msg.close_write(sts);

    }

//-h- void do_validate_recipe_extension()
//
//	check the given extension as one we can handle.
//
void do_validate_recipe_extension()
    {
    STS sts;
    WORD head = (nic_msg.rhdr())->head;
    WORD cmd = (nic_msg.rhdr())->cmd;

    //read the data
    char *temp = new char[BUFSIZ];
    sts.clear();
    nic_msg.read_lstr_buff(temp,BUFSIZ,sts);
    if (!sts.ok())
	{
	logStatusUtlmon(fileAndDebug, "Error reading recipe extension validate: %s\n",sts.msg());
	}
    nic_msg.close_read(sts);
        
    //reply to the socket communication
    sts.clear();
    nic_msg.reply(STS_OK,sts);
    if (!sts.ok())
	logStatusUtlmon(fileAndDebug, "Error replying to validate recipe: %s\n",sts.msg());

    EVX_RecipeExtensionState result = EVX_ExtensionNotDefined;
    
    // check if this extension exists
    // and doesn't exist in the error list
    // remove leading '.' if it exists
    char *ptemp = strchr(temp, '.');
    char *presult = NULL;
    if (NULL == ptemp)
	presult = temp;
    else
	presult = ptemp+1;
    if (strlen(presult) > 0) {
	int nsize = extensionList.size();
	for (int ii=0; ii<nsize; ii++) {
	    if (extensionList[ii].compare(presult) == 0) {
		result = EVX_ExtensionGood;
		break;
	    }	
	}
	if (EVX_ExtensionGood == result) {
	    int esize = extensionErrorList.size();
	    for (int ii=0; ii<esize; ii++) {
		if (extensionErrorList[ii].compare(presult) == 0) {
		    result = EVX_ExtensionMultplyDefined;
		    break;
		}	 
	    }
	}
    }

     nic_msg.write_data(&result, (signed int)sizeof(result), sts);
     if(!sts.ok())
	 logStatusUtlmon(fileAndDebug, "Error writing the result of validate recipe: %s\n",sts.msg());
     nic_msg.close_write(sts);

    if (NULL != temp) {
	delete []temp;
	temp = NULL;
    }   
   }

// end of file
