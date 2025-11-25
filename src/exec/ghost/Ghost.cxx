////////////////////////////////////////////////////////////////////////////////////
//     Copyright (C) Cohu 2025. All rights reserved.
////////////////////////////////////////////////////////////////////////////////////

#include "Ghost.hxx"
#include <stdio.h>
#include <sys/errno.h>
#include <alloca.h>
#include <dlfcn.h>

#include <signal.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <X11/Xlib.h>
#include <malloc.h>
#include <sys/socket.h>
#include <tpa_stage3.h>
#include <rtls_stubs.h>
#include <unistd.h>
#include <WFCapture.hxx>

#include <ghost_msgstruct.hxx>
#include <TimeStamp.hxx>
#include <fcntl.h>
#include <wnid.hxx>
#include <WaferDescriptor.hxx>
#include <TIPattern.hxx>
#include <HWT_Support.hxx>

/* For resource lookups */

/* Needed to check power status */
#include <evx_commands.hxx>
#include <include/tc_ph.h>

#include <dll_method.hxx>
#include <sys/resource.h>


#include <include/intp_sts.h>
#include <mtplib/mtp_client.hxx>
#include <include/tc_main.ph>
#include <include/tc_cmd_disp.ph>
#include <include/proc_args.hxx>
#include <include/tc_sockets.ph>
#include <include/tcif_cmds.h>
#include <include/tmid.h>

#include <include/pr_libs.hxx>
#include "stdlib.h"
#include "stdio.h"
#include "string.h"
#include "tm_globals.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "stdarg.h"
#include <mtplib/tc_wrappers.hxx>
#include <mtplib/mtbf_log.hxx>
#include <mtplib/nicif_client.hxx>
#include <include/strlib_subs.h>
#include <ev_TM_cbit.hxx>

#include <thread_exception.hxx>

#include "memory.h"
#include "ctype.h"
#include "GDT_Instrument.hxx"
#include <DiagAdapterBoardGen.h>
#include <UTL_UDSParser.h>
#include <IDESupport.h>
#include <UTL_UTest.h>
#include <UTL_FocusFrequency.h>
#include <UTL_UDSTaskDescription.h>
#include <UtlDatalogMethod.h>
#include <vector>
#include "UTLErrorHandlerSA.hxx"
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include <UTLDriverManager.h>
#ifndef UTL_SERMAP_H
#include <UTL_SerMap.h>
#endif
#include "UNO_Shmoo.h"

// ILQA
#include "UTL_LimitTable.h"
#include "VirtualSegmentAllocator.hxx"

#include "ProgramEvents.h"
#include "crash_handler/CrashHandler.h"

#include "UnisonPlugin.h"
#include "optionscfg/Options.h"
#include "stgcore/licensing/client/Licensing.h"
#include "ExpiringLicenseCheck.h"
#include <boost/filesystem.hpp>

#include "SubflowSyncPublisherImpl.h"

#include "UxiNotify.h"
// #include "comm_utils/TraceLog.h"

#include <sstream>

using namespace LTXC;
using namespace stgcore::uxi_impl;
#include <atomic>
/*************************************************************************
Global Variables
*************************************************************************/
extern int                   ev_msgid;
extern int                   output_pid;
extern ev_sys_bid            ev_sys_BID[];
extern Display*              DisplayP;
extern EVR_NestLevel         evR_nest_level;
extern EVR_DebuggerNestLevel evR_debugger_nest_level;
extern boolean               ev_InContext;
extern int16                 sender_id, command_id;
extern void                  preExit();

static ev_SiteInfo old_active_sites;
boolean            OutputToPH             = FALSE;
static int         NumLoadedAdapterboards = 0;
int                ConfigFromEvExec       = 0;       // Flag used to suppress config errors on cold system start for DS
boolean            GhostShowReset;                   // make this global so EV_Dispatch can see it.
boolean            IamEIMProc               = FALSE; // make this global so tli_cleanup can see it.
sig_atomic_t       EIM_ProcSbusInterruptHd1 = 0;     // used to deliver SBUS Interrupts for hd1
sig_atomic_t       EIM_ProcSbusInterruptHd2 = 0;     // used to deliver SBUS Interrupts for hd2
boolean            EIM_ProcStopSelectLoop   = FALSE; //flag to break from EIM_Proc's select loop
boolean            EIM_ProcAlarm            = FALSE; //flag to deliver alarms.
LWORD              dsp_status;                       //Holds the value of the dsp_hdr status to send back to EVXA (CEX)
static bool        InitFlowWasDone = false;

extern int ev_i_am_evtc; //special flag for evtc process
extern int ev_i_am_evrt;
extern int ev_i_am_utlrt;


// This is really a kludge to deal with halts and stops issued from cadence
// during a syncronous command. We can't really reply to the syncronous command
// until we're completely done so we have to save off this information in order
// to finish the reply inside FinishReset.
static boolean sync_reply = FALSE;
static DSP_HDR sync_reply_hdr;
static IPC*    sync_reply_ipc = NULL;
extern boolean tpa_read_digital_bds;
extern LWORD   vx_baseline; //defined in proc_pwrup.hxx

//this will be set to FALSE on each program load (session start)
boolean envision_cleanedup = TRUE;

//this flag indicate if the execution thread has requested a reset and waiting to be reaped
boolean evtc_exec_dying = FALSE;

//this global tells if the system is running, it is based on mtp_run_start and mtp_run_done;
//ideally this global information should be saved in EV_CURTP so it's known to all envision++
//processes. This information is used to help reset (if it's not running, then reset has nothing
//to do). Other state information include "cadence breakpoint" and "envision breakpoint".
//note: this "running" information is different from the one nicif keeps. In the OnLoad flow
//execution, nicif won't have the right information but this one can
boolean             envision_running = FALSE;
extern MT_SOCK_IPC* nicif_sock_ptr;

//this flag is used to indicate if envision is stopped at an envision breakpoint, this
//information helps the main thread in doing reset
boolean envision_breakpoint = FALSE;

//this global record the previous session tr_sp->Gghost_pid_index, so that when
//the next session starts, when the new shared memory is re-attached, evtc can use
//this old saved information to get a new unique pid index (note that tr_sp->Gghost_pid_index
//is always initialized to be 0 on each envision session restart
int Last_Gghost_pid_index = 0;

// This is the operating mode, engineering or production that the user is in.  If the system
// is in production mode then led will indicate
// not treat a fault as a breakpoint and will not pop up the led debugger.
EVX_OPERATION_MODE op_mode;

/******************************************************************************************************/
/******************************************************************************************************/
/* New Global Variables used to improve the reset handling with regard to TM - to be more inteligent  */
/* in detecting TM hang when reset. - yux 09/04/2003 */

//tr_sp->reset_flag get changed before FinishReset really finish in order to run the OnReset flow
//cntrl_q_sts_val get changed in order to run cadence code before reset really finish
boolean evtc_is_resetting = FALSE; //true global indicate if evtc is resetting
int     hanging_tm        = -1;    //the TM id of the tm that may be hanging when a reset is issued

extern bool LtxUnitTestProgram;

void stgcore::GhostCallbacks::registerEndExecutionCallback(std::function<void()> callback)
{
    endExecutionCallbacks.push_back(callback);
}

void stgcore::GhostCallbacks::executeEndExecutionCallbacks()
{
    for (auto& callback : endExecutionCallbacks)
    {
        callback();
    }
}

void stgcore::GhostCallbacks::registerOnBreakpointCallback(std::function<void()> callback)
{
    onBreakpointCallbacks.push_back(callback);
}

void stgcore::GhostCallbacks::executeOnBreakpointCallbacks()
{
    for (auto& callback : onBreakpointCallbacks)
    {
        callback();
    }
}

void stgcore::GhostCallbacks::registerOnResetCallback(std::function<void()> callback)
{
    onResetCallbacks.push_back(callback);
}

void stgcore::GhostCallbacks::executeOnResetCallbacks()
{
    for (auto& callback : onResetCallbacks)
    {
        callback();
    }
}
/******************************************************************************************************/
/******************************************************************************************************/

static bool UnloadingFlag = false; // This flag inhibits FinishReset after the program unload is done

#define TEST_TITLE_HEADER "Block Title = " // LTXtr15517
#define BLANK_TEST_TITLE "No Title" // LTXtr15517

EXTERN_FUNCTION(int getrusage, (int, struct rusage*));
extern double ev_GetTime();
void          ghost_cleanup();
void          tli_cleanup();
void          close_exec_output();
// boolean reg_debug ();
void        init_exec_out();
void        ev_add_output();
void        ev_test_event(const char*);
void        ev_tems_test_event(const char*);
void        ev_end_test_event(const char*);
void        ev_reset_event();
void        ev_summary_event(ev_summary_param1, bool unload);
void        ev_update_start_of_lot(bool is_start);
void        ev_program_load_event(bool doModeCheck, bool isLoad = false, bool isStart = false);
void        ev_install_dlmid();
void        ev_connect_dlmid();
void        ev_remove_datalog(int dlog_index);
void        dlog_unload_event();
void        ev_start_of_wafer_event();
void        ev_set_end_of_wafer_event_flag(bool flag);
extern void ev_reset_X11_error_handlers();
// void ev_flush_char ();//not used
void generate_sys_bid_array(); //exec_sys_config.cxx

//reading/setting DPRO variables from Cadence (vobs/src/tms/tms/dpro/DPROInterface.cxx)
//Added for 3GL+ dpro:

// these functions are for initializing
extern void initializeTestLimitResults();

// Foreman stuff
void eim_proc_checkExistingSessions();
void eim_proc_ConnectErrorPort();
void eim_proc_ConnectEvxioPort();
void eim_proc_SetLtxEnvironment();
void eim_proc_delete_shmem();
void process_socket_connection_foreman(int head, IPC_MSG& msg);
void process_extIntf_command(int address, int fid, int responseNeeded, int16 test_head, int16 port_type, IPC_MSG& msg);
void process_extIntf_data(int address, int fid, int head, int16 port_type, IPC_MSG& msg);

extern void foreman_exit(int the_sig);

int  terminate_process_via_signal();
void terminate_process_via_signal(int sig);
// flag for indicating process termination via signal; to be used by server loop
// this is used in lieu of terminating directly in the signal handler since that
// can cause problems when the various functions called as part of shutdown have
// side-effects like allocating from the heap or using the standard streams etc.
sig_atomic_t terminate_process_via_signal_val = 0;
// wrappers for terminate_process_via_signal_val
int terminate_process_via_signal()
{
    return static_cast<int>(terminate_process_via_signal_val);
}

void test_tester_power_status();
void log_power_fault_status(int pwr_sts);
void handle_power_error_on_load(int pwr_sts);
static int
EV_ServerLoopCondition(int return_status);

extern void reset_endOfTestEventHappened();

extern void (*onExceptionCallback)(std::exception* exception);

namespace {
    struct InsideBreakpointServer
    {
        InsideBreakpointServer() { flag = true; }
        ~InsideBreakpointServer() { flag = false; }

        static bool getFlag() { return flag; }
        static bool flag;
    };
    bool InsideBreakpointServer::flag = false;
}
/**************************************************************************
**************************************************************************/

static int mtp_run_count = 0;

//use this flag to keep track of if led received the mtp_run_start command and
//waiting for mtp_run_done, if everything works correctly we don't really need
//this extra flag, added here just in case something is not working correctly.
static int led_waiting_run_done = 0;

static void set_program_running()
{
    STS sts;
    int test_head = EV_CURTP->GetHead() + 1;

    // envision_running is a state flag used by code in the utlrt process.
    envision_running = TRUE;

    // In contrast, the following code notifies the nicif process of the state
    // change, so other processes (e.g. cex, optool) can be made aware of it.
    NICIF_CLIENT nic_client(nicif_sock_ptr, test_head, sts);
    nicif_sock_ptr->lock();
    nic_client.set_program_running((BOOL)envision_running, sts);
    nicif_sock_ptr->unlock();
    if (!sts.ok())
    {
        std::cout << "Error: set_program_running notify nicif failed - "
                  << sts.msg() << std::endl;
        pr(P_LOG, "Error: set_program_running(%d) notify nicif failed - %s\n",
           (int)envision_running, sts.msg());
        sts.clear();
    }
}

static void set_program_not_running()
{
    STS sts;
    int test_head = EV_CURTP->GetHead() + 1;

    // See comments for set_program_running().

    envision_running = FALSE;
    sts.clear();
    NICIF_CLIENT nic_client(nicif_sock_ptr, test_head, sts);

    SharedMemory::reverse_lock reverseShmMutex;
    nicif_sock_ptr->lock();
    nic_client.set_program_running((BOOL)envision_running, sts);
    nicif_sock_ptr->unlock();
    if (!sts.ok())
    {
        std::cout << "Error: set_program_not_running notify nicif failed - "
                  << sts.msg() << std::endl;
        pr(P_LOG, "Error: set_program_running(%d) notify nicif failed - %s\n",
           (int)envision_running, sts.msg());
        sts.clear();
    }
}

void mtp_run_start(EVX_MSG& msg_arg, int* power_status)
{
    // If we're running from a software unit test,
    // we don't have nicif running, so skip MTP calls
    if (LtxUnitTestProgram)
        return;

    int     test_head = EV_CURTP->GetHead() + 1;
    STS     sts;
    int     status;
    boolean power_check_only = FALSE;

    if (mtp_run_count <= 0)
    {
        mtp_run_count = 0;

        //set running
        envision_running = TRUE;
        NICIF_CLIENT nic_client(nicif_sock_ptr, test_head, sts);
        nicif_sock_ptr->lock();
        nic_client.set_program_running((BOOL)envision_running, sts);
        nic_client.get_operation_mode(op_mode, sts); // To support hiding led in prod
        nicif_sock_ptr->unlock();

        if (!sts.ok())
        {
            pr(P_LOG, "Error: set_program_running(%d) notify nicif failed - %s\n",
               (int)envision_running, sts.msg());
            sts.clear();
        }
    }
    mtp_run_count++;
}

void mtp_run_done(EVX_MSG& msg_arg)
{
    //don't allow thread cancellation during mtp_run_done
    //to make sure it matches mtp_run_start, we don't have
    //to worry about protection on mtp_run_start because it's
    //almost impossible to get a reset there
    pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, NULL);
    int test_head = EV_CURTP->GetHead() + 1;
    STS sts;

    DSP_HDR* hdr_temp = msg_arg.rhdr();
    if (hdr_temp)
        dsp_status = hdr_temp->status;

    //note: this code only assumes a cadence source (.tp) program is loaded,
    //for .vti (binary) case, this needs change
    //this is the socket connection to led_server socket
    if (tr_sp->reset_flag == EVs_RUN_MODE)
    {
        if (mtp_run_count == 1)
        {
            EV_CURTP->Notify(EV_END_OF_TEST, EV_CURTP->GetProgNumber());

            if (sync_reply == TRUE)
            // send out the reply to a syncrounous command. We get here
            // because a reset happened inside a syncronous command and we
            // need to finish it off once we're done resetting.
            {
                sts.clear();
                IPC_MSG msg_inner(getEvExecDev(test_head));
                msg_inner.write_msg(sync_reply_ipc, sync_reply_hdr, sts);
                sts.clear();
                msg_inner.write_data(&sync_reply, sizeof(sync_reply));
                msg_inner.close_write(sts);
                sync_reply     = FALSE;
                sync_reply_ipc = NULL;
            }

            //set running state to be false
            envision_running = FALSE;
            sts.clear();
            NICIF_CLIENT nic_client(nicif_sock_ptr, test_head, sts);


            {
                SharedMemory::reverse_lock reverseShmMutex;
                nicif_sock_ptr->lock();
                nic_client.set_program_running((BOOL)envision_running, sts);
                nicif_sock_ptr->unlock();
            }
            if (!sts.ok())
            {
                pr(P_LOG, "Error: set_program_running(%d) notify nicif failed - %s\n",
                   (int)envision_running, sts.msg());
                sts.clear();
            }
        }
        if (tr_sp->reset_flag == EVs_RUN_MODE)
            mtp_run_count--;
    }
    pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, NULL);
}

static void force_mtp_run_done(EVX_MSG& msg_arg)
{
    //force mtp_run_count to be 1 only if we only there's at least one mtp_run_start
    if (mtp_run_count > 1)
        mtp_run_count = 1;
    mtp_run_done(msg_arg);
}

static LWORD default_test_id = 0;
static WORD  record_type     = EVX_TEST_VALUE;

void exec_hw_reset(ev_RTLS_sys_resources reset_data)
{
    TR_DEBUG0(GHOST, BIT_1, 0,
              " Message type = EXEC_HW_RESET");
    Region_Timer rt("Ev_exec: EXEC_HW_RESET", __FILE__,
                    __LINE__, 0);

    fprintf(stdout, "Executing Hardware Reset\n");

    fprintf(stdout, "Hardware Reset Complete\n");

    EV_CURTP->Notify(EV_TP_NT_QDIAG, 1, 0);
}

void dlog_unload_event()
{
    // Generate a Final Summary Output event. This will write all of the summary data
    // to the dlog streams.

    EV_CURTP->SetClearFinal(TRUE);   // clear lot counters...
    EV_CURTP->SetUpdateFinal(TRUE);  // ...add Sublot totals to Lot counts...
    EV_CURTP->SetClearPartial(TRUE); // ...and clear Sublot counts.

    ev_summary_event(EV_OUTPUT_FINAL, true);
}


void tli_cleanup()
{
    //do not do it again if already cleaned up
    if (!envision_cleanedup)
    {
        {
            SharedMemory::lock shmLock;
            void               ev_uninstall_dlmid(void);
            ev_uninstall_dlmid();
            // delete datalog method pointers
            DeleteDLMethodPtrArray();
        }
        if (DisplayP != NULL)
        {
            ev_reset_X11_error_handlers(); //now no special processing of X11 error
        }
    }

    tr_cleanup();
}

/** GdtLoadActions is a function which allows the gdts to 
    preform actions when a test program is loaded and unloaded.
    @param is the action that is being performed, the two handled 
     values are EXEC_PROGRAM_LOAD and EXEC_PROGRAM_UNLOAD
     114293
 */
void GdtLoadActions(int action)
{
    EVD_GdtManager& gdtManager(EVD_GdtManager::Reference());
    if (gdtManager.empty())
        return; // no gdt container, no actions are required.

    std::vector<int> gdtIds(gdtManager.getGdtIds());
    for (int i(0); i < gdtIds.size(); ++i)
    {
        int                tmextm = gdtIds[i];
        EVD_GDTInstrument* gdt_ptr(gdtManager.getGdt(tmextm));
        if (gdt_ptr)
        {
            TR_DEBUG4(GHOST, BIT_10, 0, "GDT_load_actions(%d) gdtManager[%d] %s = 0x%lX", // 32_to_64_porting
                      (int)action,
                      tmextm,
                      gdtManager.getGdtName(tmextm).c_str(),
                      gdt_ptr);
            if (action == EXEC_PROGRAM_LOAD)
                gdt_ptr->OnLoad();
            else if (action == EXEC_PROGRAM_UNLOAD)
                gdt_ptr->OnUnload();
        }
    }
}


/* ***************************************************************************** */

void ghost_cleanup()
{
    if ((!ev_i_am_evtc && !ev_i_am_evrt && !ev_i_am_utlrt)
        || ((ev_i_am_evtc || ev_i_am_evrt || ev_i_am_utlrt) && !envision_cleanedup))
    {
        TR_DEBUG0(GHOST, BIT_10, FALSE, "Entering ghost_cleanup()");
        evm_FundementalMid::DoAction(evm_FundementalMid::Mid_ProcessEnd, IamEIMProc);
        TR_DEBUG0(GHOST, BIT_10, FALSE, "Ghost: tli_cleanup() is called");
        tr_sp->change_keys[EVg_GHOST_ONLINE] = FALSE;
        // tell everyone ghost is going down
        // the following code is for cleanup of Plot or Margin Tool axes, if the execution of Plot or Margin Tool
        // is stopped with Ev_exec crash.
        if ((evR_nest_level > 1) || (evR_debugger_nest_level > 1))
        {
            int largest_id = EV_CURTP->GetLargestPlotOrMarginObjectId(); //get the currently Largest defined number from the ShmptrArray
            for (int id = largest_id; id >= 0; id--)
            {
                BaseSymbolPtr& cur_shmptr = EV_CURTP->GetGlobalPlotOrMarginObject(id);
                BaseSymbol*    symbol     = cur_shmptr.dref();

                if (symbol != NULL)
                {
                    if (symbol->GetType() == EV_PLOT || symbol->GetType() == EV_MARGIN || symbol->GetType() == EV_SHMOO)
                    {
                        set_active_sites(old_active_sites);
                        symbol->BreakpointCleanup(TRUE);
                        EV_CURTP->RemovePlotOrMarginObject(id);
                    }
                }
            }
        }
    }

    TR_DEBUG1(GHOST, BIT_12, FALSE, "Checking to delete shmem IamEIMProc=%d", IamEIMProc);
    tli_cleanup();


    // We want to make sure all shared memory based global objects (that includes
    // global auto variables, static auto variables and dynamically allocated variables)
    // are destroyed, otherwise they still exist and reference old deleted shared
    // memory, that will cause problems. So we'll destroy these objects here and
    // recreate for the next session (when new shared memory segments are attached)
    //
    // diana, 2/11/04, spr82645 - the static cleanup below was originally done in
    // EV_GhostDispatch right before the call to this function. Moved it here because
    // the cleanup code above might evaluate expressions that need parse and that can
    // result in recreation of some of the statics if they've already been cleaned up.
    // So this needs to be last.

    //1. delete old func - parameter table
    void tr_delete_func_table(); //see 4gl/base/expr/func_parm_stack.cxx
    tr_delete_func_table();


    //4. re-initialize the EV_DLogProgInfo class static class members to prepare for
    //the next session, this initilaization can be done either at the end of the
    //previous session or the beginning of the next session, it shouldn't matter
    //too much, but if we put more stuff here, we save some start up time for the
    //next session
    //set the global EVO_TestProgData::TestProgData to be NULL
    EVO_TestProgData::ZapTestProgData();
    EV_DlogProgInfo::InitDlogProgInfo();

    //5. if you know anything, please add here
}

/********************************************************************************************************/
/* This function is very similar to ghost_cleanup, but it is not used as a per session complete cleanup,
 * It is used as a way to cleanup the current session in case the execution thread crashed or in case it
 * will be canceled because of a 'hard reset' (i.e. a regular reset does not finish in the given time, default
 * 5 seconds. The main purpose of this function is to tell tpa to stop and also stops the execution of plot
 * or margin tool.  - yux 09/24/2003
 */
void exec_cleanup()
{
    if (ev_i_am_utlrt)
    {
        // the following code is for cleanup of Plot or Margin Tool axes, if the execution of Plot or Margin Tool
        // is stopped with evtc execution thread
        if (((evR_nest_level > 1) || (evR_debugger_nest_level > 1)) && EV_CURTP)
        {
            //get semaphore first in case any cleanup function requires tpa or shared memory exclusive access
            SharedMemory::lock shmLock;

            int largest_id = EV_CURTP->GetLargestPlotOrMarginObjectId(); //get the currently Largest defined number from the ShmptrArray
            for (int id = largest_id; id >= 0; id--)
            {
                BaseSymbolPtr& cur_shmptr = EV_CURTP->GetGlobalPlotOrMarginObject(id);
                BaseSymbol*    symbol     = cur_shmptr.dref();

                if (symbol != NULL)
                {
                    if (symbol->GetType() == EV_SHMOO)
                    {
                        set_active_sites(old_active_sites);
                        symbol->BreakpointCleanup(TRUE);
                        EV_CURTP->RemovePlotOrMarginObject(id);
                    }
                }
            }
        }
    }
}


/* ************************************************************************** */
// This class saves all the information it needs in its constructor so that the
// proper context can be restored as needed in its destructor.  It is used below in
// EV_BreakPoint and UTL_IDE_Service so that the proper FlowNode context is restored
// if need be when we return from the breakpoint. This is needed to handle the case
// where while at the breakpoint the user clicks the tab of a different TestGroup
// in TestTool than the one being executed.
#include <EVO_CTest.hxx>
class RestoreFlowNodeContext
{
public:
    RestoreFlowNodeContext();
    ~RestoreFlowNodeContext();

private:
    EVO_FlowNode* activeFlowNode;
    EVO_FlowNode* activeCTestTestGroup;
};

RestoreFlowNodeContext::RestoreFlowNodeContext()
    : activeFlowNode()
    , activeCTestTestGroup()
{
    EVO_FlowNode* activeFN = EV_CURTP->GetActiveEVOFlowNode();
    if (activeFN != NULL)
    {
        if (activeFN->IsTestGroup() || activeFN->IsCTestGroup())
            activeFlowNode = activeFN;
        if (activeFN->IsCTestGroup())
        {
            EVO_CTest* ctest     = activeFN->GetCTestGroupExecObj();
            activeCTestTestGroup = ctest->GetActiveTestGroup();
        }
    }
}

RestoreFlowNodeContext::~RestoreFlowNodeContext()
{
    if (activeFlowNode != NULL)
    {
        //
        // Initially I had code here that checked if the active FlowNode was different
        // than what we saved in the ctor and only restored if it needed to.  That way I
        // didn't unnecessarily exec the specs and masks.  But I can't do that because
        // the code in the FlowNode that TestTool is calling when the user clicks between
        // tabs will not change the active FlowNode if the nest level is greater than 1,
        // so it only actually execs the specs and masks. But since they are at a
        // breakpoint anyway, I really don't need to be concerned about the performance hit.
        //

        // Even though at present I know that clicking in TestTool while at a breakpoint
        // does not change the active FlowNode restore it anyway in case that changes..
        EV_CURTP->SetActiveEVOFlowNode(activeFlowNode);

        // If this is a CTest then the context comes from the active TestGroup
        EVO_FlowNode* fnToExec = activeFlowNode;
        if (activeFlowNode->IsCTestGroup())
        {
            fnToExec = activeCTestTestGroup;
        }

        fnToExec->ExecSpec();
        UTL_UTest* fnExecObj = fnToExec->GetTestGroupExecObj();
        fnExecObj->ExecMasks();
    }
}


/* ************************************************************************** */

void EV_BreakPoint(const char* name)
{
    // disable breakpoints in instancing mode
    if (tr_sp->isInstancedExecution())
        return;

    // SPR 162503
    string      strName(name);
    std::string str = "EV_BreakPoint - " + strName;
    stgcore::CommUtils::CrashHandler::getInstance()->addAction(str + " start");

    TR_DEBUG1(GHOST, BIT_0, 0, "ENTER EV_BreakPoint(%s)\n", name);
    if ((evR_nest_level > 1) || (tr_sp->reset_flag != EVs_RUN_MODE) || // only break at the lowest nesting
        EV_CURTP->GetLargestPlotOrMarginObjectId() >= 0)               // to skip if TestGroup mode shmoo is running
    {
        stgcore::CommUtils::CrashHandler::getInstance()->addAction(str + " return");
        return;
    }

    // This stores the current context and restores it as needed in its destructor.
    // This is needed to handle the case where while at the breakpoint the user
    // clicks the tab of a different TestGroup in TestTool than the one being executed.
    RestoreFlowNodeContext restoreFlowNodeContext;

    evx_exec_modes exec_mode = EVx_EXEC_IDLE;

    exec_mode            = tr_sp->run_mode_flag;
    tr_sp->run_mode_flag = EVx_EXEC_BREAKPOINT;

    // Forces reload of waveform and timing at next node
    ev_RunTime.SetLastPatSetup((EVO_PatSetup*)NULL, true);

    // LTXtr15517
    // Added the following lines to get the (Test)Column Title.
    // To display this Column Title in the BreakPoint popup, appropiate changes are made
    // to the following if block; i.e. (len = ...) and ( sprintf(breakpt_str, ...) )

    int         tm_column;
    const char* col_title;
    EVO_Test*   test = (EVO_Test*)EV_CURTP->GetActiveTest();
    tm_column        = ev_RunTime.GetTMColumn();
    if (test != NULL)
        col_title = ((tm_column < 0) ? "" : test->GetColTitle(tm_column));
    else
        col_title = NULL;


    const char* test_id     = EV_CURTP->GetTestId();
    char*       breakpt_str = NULL;

    // D. Snitily 4/97 - move this variable outside the if so I can use it below in
    // fix for LTXtr10131.
    int len = 0;
    if (((test_id != NULL) || (col_title != NULL)) && (EV_CURTP->GetNumDiagLoops() < 0))
    {
        len = strlen(EV_NS(name)) + (test_id ? strlen(test_id) : strlen(EV_NS((char*)(NULL))))
              + (((col_title != NULL) && (*col_title != '\0'))
                     ? strlen(col_title)
                     : strlen(EV_NS(BLANK_TEST_TITLE)))
              + strlen(EV_NS(TEST_TITLE_HEADER)) + 10; // 10 is for the formatting in sprintf
        breakpt_str = (char*)malloc(len + 1);          // 1 for termination character
        if (breakpt_str != NULL)
            sprintf(breakpt_str, "%s\n   %s%s%c %s", EV_NS(test_id), EV_NS(TEST_TITLE_HEADER),
                    (((col_title != NULL) && (*col_title != '\0'))
                         ? col_title
                         : EV_NS(BLANK_TEST_TITLE)),
                    (name ? ((*name == '\n') ? ' ' : '\n') : ' '),
                    EV_NS(name));
        else
        {
            perror("malloc");
            stgcore::CommUtils::CrashHandler::getInstance()->addAction(str + " exit(1)");
            exit(1);
        }
    }

    // D. Snitily 4/97 - Fix LTXtr10131 - breakpt_str can be more than 2048. In the
    // test program that caused the core dump its length was 2593. So I changed this
    // to allocate the buffer dynamically. I also modified the sprintf to make
    // sure that breakpt_str is not null.
    //
    //char buffer[2048];
    char* buffer = new char[len + 50];
    sprintf(buffer, "At breakpoint %s", EV_NS(breakpt_str ? breakpt_str : "<no test id>"));

    stgcore::GhostCallbacks::instance().executeOnBreakpointCallbacks();

    //note: there's a race condition here with ghost and the breakTool here, ghost will set the
    //breakStackSize of EV_TestProg in EV_TestProg::PushBreakPt, while breakTool will read it,
    //since originally ghost released the semaphore here, it's not guaranteed who will gets there
    //first, so I changed the code here to put the shared memory semaphore management inside the
    //PushBreakPt code to make sure it has the semaphore when bump the breakStackSize and release
    //it if to start breakTool - yux 06/22/2003
    //shared_memory.tr_release_shm_sem (); // release semaphore so breakTool can start if needed. (moved inside PushBreakPt)
    if (breakpt_str != NULL)
    {
        EV_CURTP->PushBreakPt(breakpt_str);
        free(breakpt_str);
    }
    else
        EV_CURTP->PushBreakPt(EV_NS(name));

    EV_CURTP->IncrementBreakId();

    // LTXtr04496 -- notify the Waveform Tool and Spec Tool
    EV_CURTP->update_window_of_type(EV_WAVEFORM_TABLE);
    EV_CURTP->update_window_of_type(EV_SPEC);

    {
        EV_FifoSwitch fifo_switch(__FILE__, __LINE__);

        struct SaveRestoreStateData
        {
            // Cache the current test program state. This will be EV_TP_CADENCE_BREAK
            // if the enVision breakpoint is called from a CadenceBreakpoint (via command "eb")
            EV_TESTPROGSTATE cachedState;
            SaveRestoreStateData()
            {
                cachedState = EV_CURTP->GetState();
                EV_CURTP->SetAtBreakPoint(TRUE);
            }
            ~SaveRestoreStateData()
            {
                EV_CURTP->SetAtBreakPoint(FALSE);
                // Restore the cached testprogram state. The exit of above mtp_server_loop sets
                // the test program state to EV_TP_RUNNING which may not always be right. eg:
                // when enVision breakpoint is called from a Cadence breakpoint via command "eb"
                EV_CURTP->NotifyState(cachedState);
            }
        };
        SaveRestoreStateData saveRestoreStateData;
        {
            // Do not release the semaphore until after the creation of fifo_switch. BaseEtic::TriggerAfter()
            // needs the semaphore to get the TestColTitle for ETest objects.
            SharedMemory::reverse_lock reverseShmMutex;

            EV_CURTP->Stage2()->IncHardwareTC();
            EVO_Hardware::NotifyAll(EVH_HWT_MAX); /* Cause all HWTools to redraw status */

            struct SaveRestoreServerLoop
            {
                MTP_Server_ServerLoop* top_loop = nullptr;
                mtp_loop_condition     old_loop_condition;
                SaveRestoreServerLoop()
                {
                    ++evR_nest_level;
                    // set breakpoint flag before entering the server loop
                    envision_breakpoint = TRUE;
                    // get the top server loop and enter the loop again
                    top_loop = MTP_Server_ServerLoop::Get_MTP_Server(); // get the top server loop
                    // the new condition to break this loop is the default MTP_Server_DefaultLoopCondition, and we don't
                    // know what is the original loop condition, so save it and restore it afterwards
                    old_loop_condition = top_loop->Get_Loop_Condition();
                }
                ~SaveRestoreServerLoop()
                {
                    // restore the loop condition
                    if (top_loop != nullptr)
                        top_loop->Set_Loop_Condition(old_loop_condition);
                    --evR_nest_level;
                    //unset breakpoint flag after leaving the local server loop
                    envision_breakpoint = FALSE;
                }
            };
            SaveRestoreServerLoop saveRestoreServerLoop;
            saveRestoreServerLoop.top_loop->Set_Loop_Condition(); //set default loop condition
            {
                InsideBreakpointServer ibs;
                saveRestoreServerLoop.top_loop->Start_ServerLoop(); //condition does not change
            }
        }
        // Reaquire the semaphore. Destructor of fifo_switch -> BaseEtic::TriggerAfter() needs the
        // semaphore to get the TestColTitle for ETest objects.
    }
    // shared_memory.tr_get_shm_sem ();
    // Restore the object if the last operation was a single point re-execute
    // Make sure this happens after we get the shared memory semaphore back.
    UNO_Shmoo::RestoreLastSinglePoint();

    EV_CURTP->PopBreakPt();

    delete[] buffer;

    if (tr_sp)
        tr_sp->run_mode_flag = exec_mode;

    stgcore::CommUtils::CrashHandler::getInstance()->addAction(str + " end");
    TR_DEBUG0(GHOST, BIT_0, 0, "EXIT  EV_BreakPoint()\n");
}

// Shared memory flag to say we are in the service loop. We do this so that
// TestTool knows whether or not it's safe to detach the debugger. The dc_up_to_date
// field in TestProg is being recycled so we don't have to touch TestProg
// in the middle of a long term release.
// TODO: rename TestProg::dc_up_to_date during the development phase
class InServiceLoop
{
public:
    InServiceLoop() { EV_CURTP->dc_up_to_date = TRUE; }
    ~InServiceLoop() { EV_CURTP->dc_up_to_date = FALSE; }
};

// *****************************************************************************
// UTL_IDE_Service provides the UTL IDE with the ability to service LTX debug tools
// and to make heavy content calls to the utlrt process. The IDE will use the debugger
// state engine to call this function which will then return the thread to the running
// state, recursive from the IDE breakpoint. Using the IDE commands to the utlrt process,
// the IDE will terminate this call.

// NOTE:  This function is called from TotalView/GDB.  Do NOT remove.  SPR 161280 RM 04/12/2016

// extern "C" prevents name mangling, allowing totalview to call it without needing debug symbols
extern "C" void UTL_IDE_Service()
{
    TR_DEBUG1(GHOST, BIT_17, 0, "UTL_IDE_Service() tr_sp->reset_flag = %d", (int)tr_sp->reset_flag);
    if (tr_sp->reset_flag != EVs_RUN_MODE)
        return;

    stgcore::GhostCallbacks::instance().executeOnBreakpointCallbacks();

    // This stores the current context and restores it as needed in its destructor.
    // This is needed to handle the case where while at the breakpoint the user
    // clicks the tab of a different TestGroup in TestTool than the one being executed.
    RestoreFlowNodeContext restoreFlowNodeContext;

    evx_exec_modes exec_mode = EVx_EXEC_IDLE;

    exec_mode            = tr_sp->run_mode_flag;
    tr_sp->run_mode_flag = EVx_EXEC_BREAKPOINT;
    TR_DEBUG0(GHOST, BIT_17, 0, "UTL_IDE_Service() set EVx_EXEC_BREAKPOINT\n");


    EV_CURTP->IncrementBreakId(); // 149872 make source (formerly cadence) breakpoints count up, needed in patternDebugTool

    // Forces reload of waveform and timing at next node
    ev_RunTime.SetLastPatSetup((EVO_PatSetup*)NULL, true);

    // LTXtr15517
    // Added the following lines to get the (Test)Column Title.
    // To display this Column Title in the BreakPoint popup, appropiate changes are made
    // to the following if block; i.e. (len = ...) and ( sprintf(breakpt_str, ...) )

    // LTXtr04496 -- notify the Waveform Tool and Spec Tool
    EV_CURTP->update_window_of_type(EV_WAVEFORM_TABLE);
    EV_CURTP->update_window_of_type(EV_SPEC);
    EV_CURTP->update_window_of_type(EV_PATTERN_DEBUG);

    EV_CURTP->NotifyState(EV_TP_CADENCE_BREAK);
    {
        struct SaveRestoreState
        {
            EV_TESTPROGSTATE CachedState;
            SaveRestoreState()
            {
                CachedState = EV_CURTP->GetState();
                TR_DEBUG1(GHOST, BIT_17, 0, "UTL_IDE_Service() pre loop state = %d", (int)CachedState);
                // assert EV_TP_CADENCE_BREAK here before releasing the semaphore...
                EV_CURTP->NotifyState(EV_TP_CADENCE_BREAK);
            }
            ~SaveRestoreState()
            {
                // Restore the cached testprogram state. The exit of above mtp_server_loop sets
                // the test program state to EV_TP_RUNNING which may not always be right. eg:
                // when enVision breakpoint is called from a Cadence breakpoint via command "eb"
                EV_CURTP->SetAtBreakPoint(FALSE, true);
                EV_CURTP->NotifyState(CachedState);
            }
        };
        SaveRestoreState saveRestoreState;

        InServiceLoop isl; // set flag that indicates we are in the service loop
        EV_FifoSwitch fifo_switch(__FILE__, __LINE__);
        {
            // Do not release the semaphore until after the creation of fifo_switch. BaseEtic::TriggerAfter()
            // needs the semaphore to get the TestColTitle for ETest objects.
            SharedMemory::reverse_lock reverseShmMutex;

            EV_CURTP->SetAtBreakPoint(TRUE, true);
            TR_DEBUG0(GHOST, BIT_17, 0, "UTL_IDE_Service() released shmem, for EV_TP_CADENCE_BREAK");
            EV_CURTP->Stage2()->IncHardwareTC();
            EVO_Hardware::NotifyAll(EVH_HWT_MAX); /* Cause all HWTools to redraw status */

            struct SaveRestoreServerLoop
            {
                MTP_Server_ServerLoop* top_loop = nullptr;
                mtp_loop_condition     old_loop_condition;
                SaveRestoreServerLoop()
                {
                    ++evR_debugger_nest_level;  // breakpoint nest level, needed to make patternDebugTool work
                    envision_breakpoint = TRUE; // set breakpoint flag before entering the server loop
                    TR_DEBUG1(GHOST, BIT_17, 0, "UTL_IDE_Service() set envision_breakpoint = TRUE, src nest level = %d",
                              (int)evR_debugger_nest_level);
                    //get the top server loop and enter the loop again
                    top_loop = MTP_Server_ServerLoop::Get_MTP_Server(); // get the top server loop
                    // the new condition to break this loop is the default MTP_Server_DefaultLoopCondition, and we don't
                    // know what is the original loop condition, so save it and restore it afterwards
                    TR_DEBUG1(GHOST, BIT_17, 0, "UTL_IDE_Service() top_loop = %lX", top_loop);
                    old_loop_condition = top_loop->Get_Loop_Condition();
                }
                ~SaveRestoreServerLoop()
                {
                    //restore the loop condition
                    if (top_loop != nullptr)
                        top_loop->Set_Loop_Condition(old_loop_condition);
                    --evR_debugger_nest_level;
                    //unset breakpoint flag after leaving the local server loop
                    envision_breakpoint = FALSE;
                    TR_DEBUG1(GHOST, BIT_17, 0, "UTL_IDE_Service() set envision_breakpoint = FALSE, src nest level = %d",
                              (int)evR_debugger_nest_level);
                }
            };
            SaveRestoreServerLoop saveRestoreServerLoop;

            saveRestoreServerLoop.top_loop->Set_Loop_Condition(); //set default loop condition
            TR_DEBUG0(GHOST, BIT_17, 0, "UTL_IDE_Service() top_loop->Start_ServerLoop()");
            {
                InsideBreakpointServer ibs;
                saveRestoreServerLoop.top_loop->Start_ServerLoop(); //condition does not change
            }
            TR_DEBUG0(GHOST, BIT_17, 0, "UTL_IDE_Service() out of top_loop->Start_ServerLoop()");
        }
        // Reaquire the semaphore. Destructor of fifo_switch -> BaseEtic::TriggerAfter() needs the
        // semaphore to get the TestColTitle for ETest objects.
        TR_DEBUG0(GHOST, BIT_17, 0, "UTL_IDE_Service() reaquire shmem");
    }

    TR_DEBUG0(GHOST, BIT_17, 0, "UTL_IDE_Service() out of loop");

    if (tr_sp)
        tr_sp->run_mode_flag = exec_mode;
    TR_DEBUG0(GHOST, BIT_17, 0, "UTL_IDE_Service() done.");
}

/* ***************************************************************************** */

/*********************************************************************************/
// UTL_IDE_ExecOutlineCode is used by TestTool to execute outline code during
// debugging process. This function also uses UTL_IDE_ExecAddOutlineCodeVar(name, type, address)
// and UTL_IDE_ExecClearOutlineCodeVars()
/*********************************************************************************/

namespace {
    void ImmediateErrorHandler()
    {
        UTL_ErrorTrace trace("ProgramErrorHandler()");
        UTL_ErrorLog*  log = UTL_ErrorLog::instance();
        if (log == NULL)
            return;

        int num = log->GetErrorNum();
        for (int ii = 0; ii < num; ++ii)
        {
            UTL_ErrorInfoBase* err = log->GetError(ii);
            if (err)
            {
                UTL_ERR_SEVERITY severity = err->GetSeverity();
                if (severity == UTL_ERR_CRITICAL)
                {
                    err->SetSeverity(UTL_ERR_WARNING);
                }
            }
        }
    }
}

// NOTE:  This function is called from TotalView/GDB.  Do NOT remove.  SPR 161280 RM 04/12/2016
extern "C" void UTL_IDE_ExecOutlineCode(const char* path, const char* callback)
{
    TR_DEBUG1(GHOST, BIT_17, 0, "UTL_IDE_Service() tr_sp->reset_flag = %d", (int)tr_sp->reset_flag);
    if (tr_sp->reset_flag != EVs_RUN_MODE)
        return;

    if (path == NULL || *path == '\0' || callback == NULL || *callback == '\0')
        return;

    void* ldHandle = NULL;

    dlerror();
    ldHandle    = dlopen(path, RTLD_NOW);
    char* error = dlerror();
    if (ldHandle == NULL)
    {
        if (error == NULL)
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Can not open Immediate Mode library");
        }
        else
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, error);
        }
        return;
    }

    dlerror();
    void (*ImmediateUnisonCallback)();
    ImmediateUnisonCallback = (void (*)())dlsym(ldHandle, callback);
    error                   = dlerror();
    if (error == NULL)
    {
        UTL_InstallErrorHandler(ImmediateErrorHandler);
        ImmediateUnisonCallback();
        UTL_UninstallErrorHandler();
        error = dlerror();
    }
    if (error != NULL)
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, error);
    }
    dlclose(ldHandle);
}

void evGetTester(ev_action action = EV_BEGIN_ACTIONS);
void evReleaseTester(boolean exec_system_reset, ev_action action = EV_BEGIN_ACTIONS, bool processUTLEvent = true);

boolean
LoadLoadboard(bool expect_loadboard = true)
{
    SharedMemory::lock shmLock; // changed in SPR159972

    BaseSymbol* lb   = EV_CURTP->GetActiveLoadboard();
    boolean     rval = FALSE;

    if (lb != NULL)
    {
        int present_nest_level = EV_CURTP->GetExecNestLevel();
        if (present_nest_level < 2)
            EV_CURTP->SetExecNestLevel(0); /* needed to make sure loadboard can change sites */
        rval = lb->Execute();
        EV_CURTP->SetExecNestLevel(present_nest_level);
    }
    else if (expect_loadboard)
        tr_error_handler(CONTINUE, DEVICE_SUPPORT, TR,
                         "NO_LOADBOARD_ERROR",
                         0, __FILE__, __LINE__);
    return rval;
}

/* ***************************************************************************** */
void evGetTester(ev_action action)
{
    Region_Timer rt("evGetTester", __FILE__, __LINE__, 0);
    if ((evR_nest_level <= 1) && (evR_debugger_nest_level <= 1))
    // act only at the bottom level
    {
        if (tr_sp)
            tr_sp->run_mode_flag = EVx_EXEC_RUN;

        if (tr_sp->DutPowerDuringProgramLoad == FALSE)
        { //  During the program load the DUT Power is OFF
            exec_hw_reset(RESET_NORM);
            tr_sp->DutPowerDuringProgramLoad = TRUE;
        }
        ev_InContext = TRUE;
        if (ev_i_am_utlrt)
        {
            if ((action == EXEC_OBJECT) || (action == EXEC_PRELOAD) || (action == EXEC_PROGRAM_LOAD))
            {
                EVe_Sites::CheckLoadedSiteChange();
                if (LoadLoadboard(false))
                    EV_CURTP->ResetChangeFlags(EVG_CONFIG_CHANGE | EVG_LOADBOARD_CHANGE | EVG_PIN_TYPE_CHANGE);
            }
        }
    }
}

static void UTLPrepareExec(ev_action action)
{
    // return if not safe to execute
    if (!ev_i_am_utlrt || EV_CURTP->TestChangeFlags(EVG_CONFIG_CHANGE | EVG_LOADBOARD_CHANGE | EVG_PIN_TYPE_CHANGE))
        return;

    if (action == EXEC_OBJECT)
        UTL_ProcessEvent(UTL_START_TEST_EVENT);
    else if ((action == EXEC_PRELOAD) || (action == EXEC_PROGRAM_LOAD))
        UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);
    else if (action == EXEC_PROGRAM_UNLOAD)
        UTL_ProcessEvent(UTL_PRE_UNLOAD_EVENT);
}

/* ***************************************************************************** */
void evReleaseTester(boolean exec_system_reset, ev_action action, bool processUtlEvent)
{
    if ((evR_nest_level <= 1) && (evR_debugger_nest_level <= 1))
    // act only at the bottom level
    {
        if (ev_i_am_utlrt && processUtlEvent)
        {
            try
            {
                if (action == EXEC_OBJECT)
                    UTL_ProcessEvent(UTL_END_TEST_EVENT);
                else if ((action == EXEC_PRELOAD) || (action == EXEC_PROGRAM_LOAD))
                    UTL_ProcessEvent(UTL_POST_LOAD_EVENT);
                else if (action == EXEC_PROGRAM_UNLOAD)
                {
                    UTL_ProcessEvent(UTL_POST_UNLOAD_EVENT);
                    EVO_TIPattern::RemoveTmpUpfDir(); // remove dir used for upfs during translation
                }
                // This was requested by TSSI. They need to differentiate between normal
                // EOT and reset for the purpose of Virtual Test. The simulation needs
                // to continue running past the end of the test and the customer (AMS)
                // wants to be able to stop it by pressing the Reset button.
                // This particular case is when the program execution is terminated with
                // Reset. See the EXEC_FLOW_ENTRYPOINT command for the case where Reset
                // is hit while the program is not running.
                if (evtc_is_resetting)
                    UTL_ProcessEvent(UTL_RESET_TEST_EVENT);
            }
            catch (std::exception& exp)
            {
                std::cout << exp.what() << endl;
            }
        }
        if (exec_system_reset)
        {
            ev_RunTime.Zap(TRUE); // Force clear the RunTime object

            // SPR132703: restore all axis objects that might have been mid-variance
            // when the reset happened
            int numAxisObj = TR_GetNumOfNames(EV_AXIS, NULL, NULL, TRUE);
            if (numAxisObj)
            {
                std::vector<BaseSymbol*> axisList(numAxisObj);

                // numAxisObj and numAxisInList should be the same, but if for some
                // reason they aren't, only iterate through what was put in the list
                int numAxisInList = EV_GetObjectPtrList(&axisList.front(), numAxisObj, EV_AXIS,
                                                        NULL, TRUE);
                for (int i = 0; i < numAxisInList; i++)
                {
                    if (axisList[i] != NULL && axisList[i]->GetType() == EV_AXIS)
                        ((EVO_Axis*)(axisList[i]))->RestoreState();
                }
            }
        }
        ev_InContext = FALSE;
        if (tr_sp)
            tr_sp->run_mode_flag = EVx_EXEC_IDLE;
    } // end if ...
}

/* ***************************************************************************** */

void evDumpProgName(int tpa)
{
    tpa_dpr_struct* l_tpa_dpr = tr_tpa[tpa].tpa_dpr;
    for (int ii = 0; ii < 2; ii++)
    {
        fprintf(stdout, "Station %d\n", ii + 1);
        fprintf(stdout, "    Loaded:         %s\n", EV_NS(BooleanName(l_tpa_dpr->StationData[ii].Loaded)));
        fprintf(stdout, "    Program Name:   %s\n", EV_NS((l_tpa_dpr->StationData[ii].ProgName)));
        fprintf(stdout, "    Name Length:    %d\n", (l_tpa_dpr->StationData[ii].NameLength));
        fprintf(stdout, "    Master:         %s\n", EV_NS(BooleanName(l_tpa_dpr->StationData[ii].Master)));
        fprintf(stdout, "    Slave:          %s\n", EV_NS(BooleanName(l_tpa_dpr->StationData[ii].Slave)));
        fprintf(stdout, "    Shared:         %s\n", EV_NS(BooleanName(l_tpa_dpr->StationData[ii].Shared)));
        fprintf(stdout, "    Executed:       %s\n", EV_NS(BooleanName(l_tpa_dpr->StationData[ii].Executed)));
        fprintf(stdout, "    Changed:        %s\n", EV_NS(BooleanName(l_tpa_dpr->StationData[ii].Changed)));
        fprintf(stdout, "    Source File:    %s\n", EV_NS((l_tpa_dpr->StationSource[ii].SourceFile)));
        fprintf(stdout, "    TimeStamp:      %d\n", (l_tpa_dpr->StationSource[ii].TimeStamp)); //32_to_64 porting
        fprintf(stdout, "\n");
    }
}

void evRegisterProgName(int tpa)
{
    int head       = tr_sp->test_head;
    int other_head = (head == 1) ? 0 : 1;

    tpa_dpr_struct* l_tpa_dpr = tr_tpa[tpa].tpa_dpr;
    if (l_tpa_dpr == NULL)
        return;

    const char* ProgName = EV_CURTP->GetProgName();
    if (ProgName == NULL)
    {
        char buff3[128];
        sprintf(buff3, "Station%d", head + 1);
        strcpy(l_tpa_dpr->StationData[head].ProgName, buff3);
    }
    else
        strcpy(l_tpa_dpr->StationData[head].ProgName, ProgName);
    l_tpa_dpr->StationData[head].NameLength = strlen(l_tpa_dpr->StationData[head].ProgName);
    l_tpa_dpr->StationData[head].Loaded     = TRUE;

    const char* File = EV_CURTP->GetDir();
    if (File != NULL)
    {
        strcpy(l_tpa_dpr->StationSource[head].SourceFile, File);
        struct stat stat_t;
        if (stat(File, &stat_t) != -1)
            l_tpa_dpr->StationSource[head].TimeStamp = stat_t.st_mtime;
    }

    EV_CURTP->ResetChangeFlags(EVG_PROGRAM_SHARE);

    if (TR_DEBUG(GHOST, BIT_13, 0))
        evDumpProgName(tpa);
}

void evReleaseProgName(int tpa)
{
    int head       = tr_sp->test_head;
    int other_head = (head == 1) ? 0 : 1;

    tpa_dpr_struct* l_tpa_dpr = tr_tpa[tpa].tpa_dpr;
    if (l_tpa_dpr == NULL)
        return;
    if (l_tpa_dpr->StationData[head].Master)
    {
        l_tpa_dpr->StationData[other_head].Slave = FALSE;
    }
    else if (l_tpa_dpr->StationData[head].Slave)
    {
        l_tpa_dpr->StationData[other_head].Master = FALSE;
    }
    l_tpa_dpr->StationData[head].Shared       = FALSE;
    l_tpa_dpr->StationData[other_head].Shared = FALSE;

    l_tpa_dpr->StationData[head].Executed        = FALSE;
    l_tpa_dpr->StationData[head].Master          = FALSE;
    l_tpa_dpr->StationData[head].Slave           = FALSE;
    l_tpa_dpr->StationData[head].Loaded          = FALSE;
    l_tpa_dpr->StationData[head].NameLength      = 0;
    l_tpa_dpr->StationData[head].ProgName[0]     = '\0';
    l_tpa_dpr->StationSource[head].SourceFile[0] = '\0';

    if (TR_DEBUG(GHOST, BIT_13, 0))
        evDumpProgName(tpa);
}

/* ************************************************************************** */

void evG_DisableCalReload(int head)
{
    int             ChangeIndex = (head == 0) ? EVg_STD_CAL1_UTD : EVg_STD_CAL2_UTD;
    tpa_dpr_struct* l_tpa_dpr   = tr_tpa[0].tpa_dpr;
    if (l_tpa_dpr != NULL)
    {
        tr_tpa[0].tpa_dpr->shmem_struct_area.change_keys[ChangeIndex] = TRUE;
    }
}

/* ************************************************************************** */
/* Check status of the tester power */
/* Each test execution the status of the system power is checked to ensure that
   the socket adapter has power and that there are no power supply failures or
   coolant failures.  The function that checks the status is chk_sa_sts in
   /vobs/ltx_libs/tc_bifs/miscfct.c.  This function is executed from the TC
   process, so a socket call must be made.  The call is made during the
   mtp_run_start socket call from Ev_exec to tcif indicating that test
   execution is about to start.  The function is called and the return value
   is available in mtp_run_start on the Ev_exec.  The return value is checked
   before OnInitFLow is executed in ghost_exec_object by calling this function,
   check_tester_power_status, passing the chk_sa_sts return value as an arg.

   There are three possible return values:

     Value From Socket       Value From mtp_run_start
     --------------------    --
     TC_SA_PWR_SWITCH_OFF =>  0: Socket adapter power disabled - Do not execute, warn user
                                 that socket adapter power was not detected, can be overriden
                                 by setting the "ignore_power_fault" opvar "TRUE"
     TC_SA_PWR_OFF        => -1: Power supply or coolant fault - Do not execute, warn user
                                 that socket adapter power was not detected, can be overriden
                                 by setting the "ignore_power_fault" opvar "TRUE"
     STS_OK (or other)    =>  1: System status ok - Execution continues normally
 */

boolean
check_tester_power_status(int status)
{

    boolean ret_val = FALSE;
    if (status == 1)
    {
        TR_DEBUG2(GHOST, BIT_9, 0, "check_tester_power_status (status = %d) returned %s",
                  status, ret_val ? "TRUE" : "FALSE");
        EV_CURTP->SetTesterPowerStatus(status);
        return ret_val; /* Power is OK */
    }
    else if (status == SA_PWR_TOGGLED)
    {
        log_power_fault_status(status);
        status = PWR_STS_OK;
        EV_CURTP->SetTesterPowerStatus(status);
        return ret_val; /* Power is OK, just need to reset SCM stuff after SA toggled */
    }

    /* There is a power issue if we get here */
    int ignore = 0;
    EV_CURTP->get_expr("ignore_power_fault", ignore);

    if (!ignore)
    {

        log_power_fault_status(status);

        if (status <= 0)
        {
            EV_CURTP->SetTesterPowerStatus(status);
            test_tester_power_status();            /* Moved before reset, Error tool message was blocked by reset */
            ev_reset_exec("Power Fault Detected"); /* Cause a soft reset with bin to evReset */
            ret_val = TRUE;
        }
        else /* Should not get here, but... */
        {
            EV_CURTP->SetTesterPowerStatus(1); /* Call it ok */
        }
    }

    TR_DEBUG4(GHOST, BIT_9, 0, "check_tester_power_status (status = %d) returned %s ignore %s %d",
              status, ret_val ? "TRUE" : "FALSE", ignore ? "TRUE" : "FALSE", ignore);
    return ret_val;
}

void test_tester_power_status()
{
    int status = EV_CURTP->GetTesterPowerStatus();
    int ignore = 0;
    EV_CURTP->get_expr("ignore_power_fault", ignore);
    TR_DEBUG2(GHOST, BIT_9, 0, "test_tester_power_status (status = %d, ignore = %s)",
              status, ignore ? "TRUE" : "FALSE");

    if ((status == 1) || ignore)
    {
        return;
    }
    else if (status == 0)
    {
        char buff1[256];
        char buff2[256];
        sprintf(buff1, "Socket adapter power was not detected on testhead %d", ev_ts->UserConfig.test_head + 1);
        sprintf(buff2, "Verify that the socket adapter switch is enabled and an adapterboard is installed");
        tr_error_handler(ERR_EVERROR, HARDWARE_SUPPORT, TR, "ERROR_2_STR", 0, __FILE__, __LINE__, buff1, buff2);
    }
    else if (status < 0)
    {
        char buff1[256];
        char buff2[256];
        sprintf(buff1, "A power fault was detected");
        sprintf(buff2, "Reboot TC or Restart Tester will be required to continue");
        tr_error_handler(ERR_EVERROR, HARDWARE_SUPPORT, TR, "ERROR_2_STR", 0, __FILE__, __LINE__, buff1, buff2);
    }
    return;
}


void log_power_fault_status(int pwr_sts)
{
    int ignore = 0;
    STS log_sts;

    EV_CURTP->get_expr("ignore_power_fault", ignore);
    switch (pwr_sts)
    {
    case SA_PWR_DOWN:
        log_event(tr_sp->tester_name, "power", "fault", "SA_PWR_DOWN", "SA Power Failed", &log_sts);
        EV_CURTP->EVXStateNotification(EVX_POWER_FAULT, "SA_PWR_DOWN");
        break;

    case TH_DIG_PWR_DOWN:
        log_event(tr_sp->tester_name, "power", "fault", "TH_DIG_PWR_DOWN", "Test Head DIG Power is OFF", &log_sts);
        EV_CURTP->EVXStateNotification(EVX_POWER_FAULT, "TH_DIG_PWR_DOWN");
        break;

    case SYS_COOLING_FAULT:
        log_event(tr_sp->tester_name, "power", "fault", "SYS_COOLING_FAULT", "System Cooling Failed", &log_sts);
        EV_CURTP->EVXStateNotification(EVX_POWER_FAULT, "SYS_COOLING_FAULT");
        break;

    case SA_TH_SWITCH_OFF:
        log_event(tr_sp->tester_name, "power", "fault", "TH_SWITCH_OFF", "Test Head Power Switch is OFF", &log_sts);
        EV_CURTP->EVXStateNotification(EVX_POWER_FAULT, "TH_SWITCH_OFF");
        break;

    case TH_COOLING_FAULT:
        log_event(tr_sp->tester_name, "power", "fault", "TH_COOLING_FAULT", "TH Cooling Failed", &log_sts);
        EV_CURTP->EVXStateNotification(EVX_POWER_FAULT, "TH_COOLING_FAULT");
        break;

    case HD_PS_FAULT:
        log_event(tr_sp->tester_name, "power", "fault", "HD_PS_FAULT", "Test Head Power Supply Fault", &log_sts);
        EV_CURTP->EVXStateNotification(EVX_POWER_FAULT, "HD_PS_FAULT");
        break;

    case SA_SWITCH_OFF:
        log_event(tr_sp->tester_name, "power", "fault", "SA_SWITCH_OFF", "SA Switch is OFF", &log_sts);
        EV_CURTP->EVXStateNotification(EVX_POWER_FAULT, "SA_SWITCH_OFF");
        break;

    case SA_PWR_TOGGLED:
        ev_SCM_reset();
        ev_SCM_init();
        EV_CURTP->SetTesterPowerStatus(PWR_STS_OK);
        log_event(tr_sp->tester_name, "power", "fault", "SA_PWR_TOGGLED", "SA Power was toggled", &log_sts);
        EV_CURTP->EVXStateNotification(EVX_POWER_FAULT, "SA_PWR_TOGGLED");
        break;

    default:
        break;
    }

    return;
}

//------------------------------------------------------------------------------

boolean
TestForChange()
{
    boolean successful_loadboard_load = TRUE;

    EVe_Sites::CheckLoadedSiteChange();
    if (EV_CURTP->TestChangeFlags(EVG_CONFIG_CHANGE | EVG_LOADBOARD_CHANGE | EVG_PIN_TYPE_CHANGE))
    {
        if (successful_loadboard_load = LoadLoadboard())
        // load loadboard object
        {
            EV_CURTP->ResetChangeFlags(EVG_CONFIG_CHANGE | EVG_LOADBOARD_CHANGE | EVG_PIN_TYPE_CHANGE);
        } // end if ...
    }     // end if ...
    return successful_loadboard_load;
}

/* ***************************************************************************** */

static boolean evTestForLicense(ev_action mtype)
{
    boolean licenseIsValid = TRUE;

    try
    {
        // Verify we still have licenses
        stgcore::Licensing::CheckForLicenseErrors();
    }
    catch (std::exception& ex)
    {
        std::string err = std::string("Licensing error: ") + ex.what();
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, err.c_str());
        licenseIsValid = FALSE;
    }

    if ((mtype == EXEC_OBJECT) && (evR_nest_level < 2))
    {
        EVO_Flow* flow = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();
        if (flow != NULL)
            if (flow->ValidateLicense() & evLicenseError)
                licenseIsValid = FALSE;
    }
    return licenseIsValid;
}

void ev_check_for_datalog()
{
    EV_DlogBase::InitDlogStaticMembers(); // initalize datalog static members.
    ev_install_dlmid();
    ev_add_output();
}

/* ***************************************************************************** */

/* ***************************************************************************** */

/* To get the serial numbers correct for test and retest here's what was implemented:
   On Bin for test and retest-> NextSerNum = CurSerialNum + 1;
   On Test-> CurSerialNum = NextSerNum;
   On Retest-> CurSerialNum = CurSerialNum;
   */

void ev_PH_start_of_test()
{
    EV_CURTP->UpdateCurExecutionNo(); //updates the execution no
                                      //irrespective of the place from
                                      //where test is clicked
    if (OutputToPH)
    {
        //serial number changes only when the test command
        //comes from a control process
        //control process means OperatorTool,Foreman eims
        EV_RUNMODE run_mode = EV_CURTP->GetRunMode();
        if (run_mode == EV_TP_TEST)
            EV_CURTP->UpdateSerial();
        else if (run_mode == EV_TP_RETEST)
            EV_CURTP->DecrementCounts(); /* back out last results */
    }                                    // end if ...
}

/* ***************************************************************************** */

void ev_PH_end_of_test()
{
    if (OutputToPH)
    {
        if (tr_sp->reset_flag == EVs_RUN_MODE)
        {
            EV_RUNMODE run_mode = EV_CURTP->GetRunMode();
            if (run_mode == EV_TP_TEST)
            {
                EV_CURTP->IncrementNextSerial(); // NextSerial++ and TotalPass, TotalFail increment
            }
            else if (run_mode == EV_TP_RETEST)
            {
                EV_CURTP->IncrementCounts(); /* TotalPass, TotalFail increment */
            }
        }
        else if (tr_sp->reset_flag != EVs_RUNTIME_ERROR)
        {   /* Simulate a retest condition for the next execution */
            /* to insure Bins are properly reset, do the following */
            EV_CURTP->IncrementCounts();
            EV_CURTP->DecrementCounts();
        }
    } // end if ...

    if (tr_sp->reset_flag == EVs_RUN_MODE)
    {
        UTLDatalogMethod::IncEOTTransactionCount();
    }
}

/* ***************************************************************************** */

void ev_check_bin_overflow(EVO_Flow* flow)
{
    if (flow == NULL)
        return;

    const EVO_Bin*  FoundBins[ev_MaxSite];
    int             NumBinsChecked     = 0;
    boolean         ProcessBinOverflow = FALSE;
    ev_SiteIterator Iter(&EV_CURTP->GetSelectedSites());
    for (ev_SiteNumber site = Iter.Start(); Iter.Done() == FALSE; site = Iter.Next())
    {
        const EVO_Bin* Bin = flow->GetBin(site);
        if (Bin != NULL)
        {
            boolean NewBin = TRUE;
            for (int ii = 0; ii < NumBinsChecked; ii++)
            {
                if (FoundBins[ii] == Bin)
                {
                    NewBin = FALSE;
                    break;
                }
            }
            if (NewBin)
            {
                int count     = Bin->GetCount();
                int max_count = Bin->GetMaxCount();
                if (count > max_count)
                {
                    if (Bin->GetOverFlow())
                    { /* This means take the actions for bypassing this bin.  */
                        if (flow->GetEntryPoint(EVOF_BIN_OVERFLOW) != NULL)
                            ProcessBinOverflow = TRUE;
                    }
                    else
                    { /* if the bin overflows, it's an error, and all execution stops awaiting more input from the operator. */
                        tr_error_handler(CONTINUE, BIN_TOOL, TR, "BIN_OVERFLOW", 0, __FILE__, __LINE__, count, max_count, Bin->GetHWBin());
                    }
                }
                FoundBins[NumBinsChecked++] = Bin;
            }
        }
    }
    if (ProcessBinOverflow)
        flow->ExecuteEvent(EVOF_BIN_OVERFLOW);
}

/* ***************************************************************************** */

const char* ev_GetLibraryRevision();
void        ev_ghost_header()
{
    SharedMemory::lock shmLock; // SPR155485 shm corruption fix
    int                pwr_sts          = PWR_STS_OK;
    int                test_head        = EV_CURTP->GetHead() + 1;
    boolean            check_power_only = TRUE;
    if (EV_CURTP->IsDiagProg() != EV_DEVICE_PROG)
        stgcore::Licensing::SetDiagnosticMode();
    if (ev_i_am_utlrt)
    {
        UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);
    }

    if (getenv("EV_TITLE_UNDERGROUND") != NULL)
    {
        fprintf(stderr, ".\n");
        return;
    }

    fprintf(stderr,
            "----------  Unison run-time Executive program  ----------\n");
    fprintf(stderr, "            %s: Library revision: %s\n", EV_NS(ev_GetTargetName()), EV_NS(ev_GetLibraryRevision()));

    void displayENVDebugLibraryRevision(void);
    displayENVDebugLibraryRevision();

    const char* ProgName = EV_CURTP->GetProgName();
    if (ProgName != NULL)
    {
        fprintf(stderr,
                "  Program Loaded = %s   %s\n",
                EV_NS(EV_CURTP->GetDir()), EV_NS(ProgName));
    } // end if ...
    fprintf(stderr, "\n");

    // set TestProgData.TesterType
    EV_CURTP->SetTesterType(UTL_GetTestHeadType());
}

/*******************************************************************************
TellClientsLoadDone sends the EVX_PROGRAM_LOAD_DONE state notification to clients.
*******************************************************************************/
void TellClientsLoadDone()
{
    //Send the state notification
    STS         sts;
    const char* pname = EV_CURTP->GetProgName();
    char*       fname = tr_sp->envif_filename;

    //Log whether or not the load executed in the tester log.  2004-08-25 jhj (spr 91255)
    if (tr_sp->load_executed)
    {
        //Log load complete event in the tester log
        log_event(tr_sp->tester_name, "load", "readytotest", leafname(fname), fname, &sts);
        if (!sts.ok())
            fprintf(stderr, "evtc ERROR: log_event load readytotest: %s\n", sts.msg());
    }

    EV_CURTP->EVXStateNotification(EVX_PROGRAM_LOADED, pname ? pname : "");
}

namespace {
    // Simple stack popper method to inform clients load is done, even if an exception occurs.
    class AssureToTellClientsLoadDone
    {
    public:
        AssureToTellClientsLoadDone() { }
        ~AssureToTellClientsLoadDone()
        {
            TellClientsLoadDone();
        }

    private: // Disallow copies.
        AssureToTellClientsLoadDone(const AssureToTellClientsLoadDone&);
        AssureToTellClientsLoadDone& operator=(const AssureToTellClientsLoadDone&);
    };
}


/*****************************************************************************
EnsureAllSitesHaveBin(EVO_Flow *flow) - Will force all sites to have a Bin
When this is called all sites will be checked for a bin.
If a site exists without a bin then that site will be assigned the evDefaultBin.

Additionally: This increments the counts used in the bin tool spreadsheet/status
*****************************************************************************/
void EnsureAllSitesHaveBin(EVO_Flow* flow)
{
    if (flow == NULL)
        return;

    ev_SiteInfo&    SelectedSites = EV_CURTP->GetSelectedSites();
    ev_SiteIterator Iter(SelectedSites);
    for (ev_SiteNumber site = Iter.Start(); Iter.Done() == FALSE; site = Iter.Next())
    {
        if (flow->GetBin(site) == NULL)
        {
            EVO_Bin* bin = (EVO_Bin*)TR_FindSymbol("evDefaultBin", EV_BIN);
            if (bin != NULL)
            {
                flow->PutBin(bin, site);
                bin->IncPerSiteCount(site);
            }
        }

        EVO_Bin* bin = flow->GetBin(site);
        if (bin != NULL)
        {
            bin->IncrementCombinedCount();
            bin->IncrementPerSiteCombinedCount(site);
        }
    }
}

static std::vector<bool> utl_GetCurrentBinDecisions(const EVO_Flow& flow)
{
    ev_SiteInfo&      SelectedSites = EV_CURTP->GetSelectedSites();
    int               nsites        = (int)SelectedSites.GetMaxSite() + 1;
    std::vector<bool> bins(nsites, false);
    ev_SiteIterator   Iter(SelectedSites);
    for (ev_SiteNumber site = Iter.Start(); Iter.Done() == FALSE; site = Iter.Next())
        bins[site] = flow.GetBin(site) != NULL;
    return bins;
}

static void utl_ForceFailBin(EVO_Flow& flow, const std::vector<bool>& bins_decided, const std::string& bin_name1, const std::string& bin_name2)
{
    EVO_Bin* bin_obj = NULL;
    if (bin_name1.size() > 0)
        bin_obj = (EVO_Bin*)TR_FindSymbol(bin_name1.c_str(), EV_BIN);
    if ((bin_obj == NULL) && (bin_name2.size() > 0))
        bin_obj = (EVO_Bin*)TR_FindSymbol(bin_name2.c_str(), EV_BIN);
    if (bin_obj == NULL)
        bin_obj = (EVO_Bin*)TR_FindSymbol("evDefaultBin", EV_BIN);
    if (bin_obj != NULL)
    {
        ev_SiteInfo&    SelectedSites = EV_CURTP->GetSelectedSites();
        ev_SiteIterator Iter(SelectedSites);
        for (ev_SiteNumber site = Iter.Start(); Iter.Done() == FALSE; site = Iter.Next())
        {
            bool     replace     = true;
            EVO_Bin* current_bin = flow.GetBin(site);
            if (current_bin != NULL)
            {
                // The bins_decided parameter came from utl_GetCurrentBinDecisions being called before the OnReset / OnRuntimeFault call in FinishReset.
                // If there was not a previous Bin assignment and now there is a Bin assignment and that Bin is a failing Bin, then the test
                // program has a proper handler and we want to respect their Bin choice for this condition. Otherwise we want to assert our
                // default Fail bin condition as it is safer than letting a test escape through.
                if ((bins_decided.size() > site) && (bins_decided[site] == false) && (current_bin->GetBinType() == EVB_FAIL))
                    replace = false;
                if (replace)
                    current_bin->DecPerSiteCount(site);
            }
            if (replace)
            {
                bin_obj->IncPerSiteCount(site);
                flow.PutBin(bin_obj, site);
            }
        }
    }
}

/*****************************************************************************
   NotifyClientsTestResult() -  Notify clients about the test results.  The
information sent to the clients is as follows:
array_size : number of sites that the program is written for + 1.
             The additional 1 is because multi site arrays start at 1
             and not 0.  This means that for a dual site program
             array_size = 3 and index 1 and 2 are valid and index 0
             is invalid.
site[] : int array of size array_size defining if that site is tested.
         0 = not tested. 1 = tested.
serial[] : int array of size array_size that has a valid serial number if that site is tested.
sw_bin[] : int array of size array_size that has a valid sw_bin if that site
           is tested.
hw_bin[] : int array of size array_size that has a valid hw_bin if that site
           is tested.
pass[] : int array of size array_size defining if that site passed or failed.
         0 = failed. 1 = passed.

*****************************************************************************/
void NotifyClientsTestResult(EVO_Flow* flow)
{
    if (flow == NULL)
    {
        return;
    }
    // SUT does not have utlnic running
    // if (LtxUnitTestProgram)
    //   return;

    EVO_WaferDescriptor* WaferDes      = (EVO_WaferDescriptor*)EV_CURTP->GetActiveWaferMap();
    boolean              Retest        = (EV_CURTP->GetRunMode() == EV_TP_TEST) ? FALSE : TRUE;
    ev_SiteInfo&         SelectedSites = EV_CURTP->GetSelectedSites();
    ev_SiteIterator      Iter(SelectedSites);
    ev_SiteNumber        LastSite = SelectedSites.GetMaxSite();

    int array_size = LastSite + 1;
    TR_DEBUG2(GHOST, BIT_3, 0, "NotifyClientsTestResults LastSite=%d array_size=%d", LastSite, array_size);

    //allocate test result arrays
    int* site = new int[array_size];
    memset(site, 0, (sizeof(int) * array_size));
    int* serial = new int[array_size];
    memset(serial, 0, (sizeof(int) * array_size));
    int* sw_bin = new int[array_size];
    memset(sw_bin, 0, (sizeof(int) * array_size));
    int* hw_bin = new int[array_size];
    memset(hw_bin, 0, (sizeof(int) * array_size));
    int* pass = new int[array_size];
    memset(pass, 0, (sizeof(int) * array_size));

    int            no_hw_bin = 0;
    const EVO_Bin* no_hw_bin_list[MAX_SITES];

    // Get total count for all the sites
    for (int index = 1; index < array_size; index++)
    {
        // go through all sites
        if (SelectedSites.IsSiteSet(index))
        {
            //site was tested, fill in the results.
            site[index]              = 1;
            serial[index]            = EV_CURTP->GetCurSerial(index);
            const EVO_Bin* Bin       = flow->GetBin(index);
            const EVO_Bin* NullHWBin = flow->GetBinWithNullHardware(index);

            if ((Bin != NULL) && (NullHWBin == NULL))
            {
                sw_bin[index] = Bin->GetSoftBinNumber();
                EV_CURTP->set_expr("TestProgData.LastBin", sw_bin[index], index); // LTXun08018
                hw_bin[index] = Bin->GetHWBin();
                EV_CURTP->set_expr("TestProgData.LastHWBin", hw_bin[index], index); // LTXun21279

                if (Bin->GetBinType() == EVB_PASS)
                    pass[index] = 1;
                else
                    pass[index] = 0;

                if (WaferDes != NULL) // LTXun01699, restore wafermapping, 12-15-98 VG
                    WaferDes->SetPoint(sw_bin[index], pass[index], hw_bin[index], serial[index],
                                       index, Bin->GetFullName());
            }
            else if (NullHWBin)
            {
                bool duplicate = false;
                for (int ii = 0; !duplicate && (ii < no_hw_bin); ++ii)
                {
                    const EVO_Bin* nhw_bin = no_hw_bin_list[ii];
                    if (nhw_bin == NullHWBin)
                        duplicate = true;
                }
                if (duplicate == false)
                {
                    no_hw_bin_list[no_hw_bin] = NullHWBin;
                    ++no_hw_bin;
                }
            }

            TR_DEBUG11(GHOST, BIT_3, 0, "NotifyClientsTestResult: index=%d site[%d]=%d serial[%d]=%d sw_bin[%d]=%d hw_bin[%d]=%d pass[%d]=%d", index, index, site[index], index, serial[index], index, sw_bin[index], index, hw_bin[index], index, pass[index]);
        }
        else
        {
            //site not tested
            site[index]   = 0;
            serial[index] = -1;
            sw_bin[index] = -1;
            hw_bin[index] = -1;
            pass[index]   = -1;
        }
    }

    if ((no_hw_bin > 0) && ((EV_CURTP->Stage2()->GetControlFlags2() & EVt_DisableHWBinError) == 0))
    {
        std::stringstream temp_buffer;
        if (no_hw_bin == 1)
            temp_buffer << "Binning error:  Bin, " << EV_NS(no_hw_bin_list[0]->GetFullName())
                        << ", doesn't have Hardware Bin number.\n"
                        << "Please return to Bin Spreadsheet to complete the assignments.";
        else
        {
            temp_buffer << "Binning error:  The following bins do not have Hardware Bin Number.\n   ";
            for (int ii = 0; ii < no_hw_bin; ++ii)
            {
                if (ii != 0)
                    temp_buffer << ", ";
                temp_buffer << no_hw_bin_list[ii]->GetFullName();
            }
            temp_buffer << "\nPlease return to Bin Spreadsheet to complete the assignment.";
        }
        tr_error_handler(CONTINUE, GHOST, ERR_TR, "ERROR_1_STR", 0, __FILE__,
                         __LINE__, temp_buffer.str().c_str());
    }

    if (EV_CURTP->get_profiler_mode() == 1) // LTXun00311 do automode shutdown action
    {
        if (EV_CURTP->get_profiler_status() > (int)PROFILER_IDLE) // profiler is still active
        {
            TR_DEBUG0(GHOST, BIT_3, 0, "NotifyClientsTestResult(), shut off profiler, and transfer");
            ProfilerControl::toDisable();
            ProfilerControl::toPresent(EV_CURTP->get_profiler_tctpa(),
                                       ProfilerHow::DO_WFC,
                                       "",
                                       "",
                                       EV_CURTP->get_profiler_name());
        }
    }

    // Send the state notification

    EV_CURTP->EVXStateNotification(array_size, site, serial, sw_bin, hw_bin, pass, dsp_status);

    Uxi::endOfTestProgramEvent(array_size, site, serial, sw_bin, hw_bin, pass);

    //delete ptrs.
    delete[] site;
    delete[] serial;
    delete[] sw_bin;
    delete[] hw_bin;
    delete[] pass;
}


/* ***************************************************************************** */

//I think 100 is unnecessarily too big (which can generate a lot of errorTool messages), 4
//should be big enough, the only case for a recursive reset I know of is there's a cadence fault
//inside the reset flow (e.g. on_halt procedure) and if it's a .vti program loaded it will silently
//converted into a internal reset, which becomes recursive, this usually happens when there's hardware
//failure or driver problem, if it failed 4 times in a row, most probably it won't pass later - yux 10/16/2003
#define MAX_RESET_LOOPS 4

//this is a new global variable created to signal if the reset operation started, this is only
//set at the beginning of FinishReset() call and checked by the main thread to see if the reset
//operation has started (after the default 5 seconds timeout), if not, it will try to kill the
//current execution thread and start a new one. - yux 05/04/2004
//A rare race condition may happen if the set of this flag and the check of it happen at almost
//the same time
boolean exec_reset_started = FALSE;

static void evFinishSoftReset(int test_head)
{
    EV_CURTP->SetAtBreakPoint(FALSE);
    int tpa_bit = 1;
    for (int tpa_num = 0; tpa_num < MAX_TPA; tpa_num++, tpa_bit <<= 1)
        if (tr_sp->s_tpa & tpa_bit)
            ev_tpa_resume(tpa_num);
    //Note: this code is intentionally added here, after request tpa tp resume, wait 1 second
    //for it to be ready before we continue, there's some weird timing issue if we don't do this
    //which could result in evtc hang on getting reply from tpa - yufeng 05/28/2004
    sleep(1);

    evReleaseTester(TRUE, EXEC_OBJECT);
}

namespace {
    struct RunningQAContext
    {
        RunningQAContext()
            : previousSkipping(false)
            , previousSampling(false)
        {
        }

        RunningQAContext(const RunningQAContext& rc)
        {
            selected         = rc.selected;
            enabled          = rc.enabled;
            active           = rc.active;
            ilqaSites        = rc.ilqaSites;
            previousSkipping = rc.previousSkipping;
            previousSampling = rc.previousSampling;
        }

        void SaveSites()
        {
            // Save production sites
            selected = EV_CURTP->GetSelectedSites();
            enabled  = EV_CURTP->GetEnabledSites();
            active   = EV_CURTP->GetActiveSites();
        }

        // This toggles the global variable for dlog, bins, flow, etc
        void Set100PCQARunning()
        {
            // Set a non-SHM variable for utlrt
            Is100PCQARunning = true;
        }

        // This is a local variable specifically for ILQA mode
        // for handling the site changes
        void SetILQARunning()
        {
            IsILQARunning = true;

            DisableSkippingAndSampling();
        }

        // Sampling/Skipping should be ignored when running ILQA
        void DisableSkippingAndSampling()
        {
            previousSampling = EV_CURTP->GetSamplingEnable();
            previousSkipping = EV_CURTP->GetSkippingEnable();

            EV_CURTP->SetSamplingEnable(false);
            EV_CURTP->SetSkippingEnable(false);
        }

        void EnableSkippingAndSampling()
        {
            EV_CURTP->SetSamplingEnable(previousSampling);
            EV_CURTP->SetSkippingEnable(previousSkipping);
        }

        // We need to be able to restore the sites for the on after bin
        void RestoreSites()
        {
            // Only restore if we were doing ILQA, not 100% QA
            if (IsILQARunning)
            {
                // Restore production sites
                EV_CURTP->GetSelectedSites() = selected;
                EV_CURTP->GetEnabledSites()  = enabled;
                EV_CURTP->GetActiveSites()   = active;
                UTL_ResyncUnisonSites();
                stgcore::SubflowSync::setSelectedSites(EV_CURTP->GetSelectedSites().NumberOfSites());

                EnableSkippingAndSampling();
            }
        }
        // But we need Dlog to run with the ILQA site
        void SetILQASites()
        {
            if (IsILQARunning)
            {
                EV_CURTP->GetSelectedSites() = ilqaSites;
                UTL_ResyncUnisonSites();
                stgcore::SubflowSync::setSelectedSites(EV_CURTP->GetSelectedSites().NumberOfSites());
            }
        }
        // Finally, sites will be restored and QA turned off as needed
        ~RunningQAContext()
        {
            RestoreSites();
            IsILQARunning    = false;
            Is100PCQARunning = false;
        }
        ev_SiteInfo selected, enabled, active, ilqaSites;
        bool        previousSkipping, previousSampling;
    };

    // this is to keep the context when exception happens
    std::shared_ptr<RunningQAContext> globalILQAContext;
}

static void ReportException(std::exception* exception)
{
    using namespace LTXC::Exception;
    CaughtSignal*     caughtSig(dynamic_cast<CaughtSignal*>(exception));
    std::stringstream message;

    // What message do we need to display?

    if (exception == 0)
    {
        message << "An unknown exception has occurred.";
    }
    else if (caughtSig)
    {
        // before getting what() and file dump, check if it was possibly user lib error
        caughtSig->CheckForUserLibError();

        char filename[FILENAME_MAX];
        sprintf(filename, "/tmp/pstack.%d", getpid());
        int fd = creat(filename, S_IRUSR | S_IWUSR);
        if (fd != -1)
        {
            caughtSig->DumpStackTrace(fd);
            close(fd);
        }

        message << caughtSig->what()
                << " A full stack trace has been stored in " << filename;
    }
    else if (dynamic_cast<UnknownException*>(exception))
        message << exception->what();
    else if (dynamic_cast<ResetExecution*>(exception))
    {
        // Handle this exception silently.
    }
    else
    {
        message << exception->what();
    }

    // Now output the message (if there is one).

    if (!message.str().empty())
    {
        message << " If you feel this issue is caused by a Unison bug, please use /ltx/scripts/linperf (as root if possible) ";
        message << " to collect diagnostic data and contact your local support organization.";

        tr_error_handler(ERR_EVERROR, CADENCE, TR, "ERROR_1_STR", 0, "", -1, message.str().c_str());
    }
}

boolean
FinishReset(boolean ShowReset)
{
    // use the ilqa context if defined
    std::shared_ptr<RunningQAContext> localContext = globalILQAContext;
    globalILQAContext.reset();

    if (UnloadingFlag)
        return FALSE;

    ControlNotify(EV_RESET, (int16)(EV_CURTP->GetProgNumber()), (int16)eRESET_FR_SRT, 0); //128222

    EV_CURTP->SetAtBreakPoint(FALSE);
    //note: this function does the regular reset job, we should protect it from
    //thread cancellation (i.e. it's critical region, if canceled while doing reset,
    //thing will go bad!)
    pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, NULL);

    stgcore::GhostCallbacks::instance().executeOnResetCallbacks();

    //protect the whole function with semaphore (shared memory and tpa exclusive use during reset)
    //this can prevent unload command comes while doing reset
    SharedMemory::lock shmLock;

    exec_reset_started = TRUE;

    //there are race cases where the tr_sp->reset_flag is manipulated to do something but
    //didn't get a chance to restore the value (e.g. thread cancelled or terminated), but evtc_is_resetting
    //flag indicate it is doing reset, set the flag so FinishReset can properly do the reset actions
    if (tr_sp->reset_flag == EVs_RUN_MODE)
    {
        if (evtc_is_resetting)
            tr_sp->reset_flag = EVs_SOFT_RESET;
        else
            printf("Oppps! This is a huge programming error, FinishReset should not be called\n"
                   "when there's no reset or other failure condition!\n");
    }

    int         test_head = EV_CURTP->GetHead() + 1;
    STS         sts;
    EVX_MSG     msg_local(getEvExecDev(test_head));
    int         reset_count            = 0;
    boolean     need_reset_done_notify = FALSE;
    const char* reset_type             = "";
    log_event(tr_sp->tester_name, "reset", "start", "evtc", reset_type, &sts);

    if (InitFlowWasDone)
    { // need to execute user power down Flow ASAP
        struct SaveRestoreResetFlag
        {
            // this is done here in case of an exception in the PowerDown flow
            SaveRestoreResetFlag() { save_mode = tr_sp->reset_flag; }
            ~SaveRestoreResetFlag() { tr_sp->reset_flag = save_mode; }
            evS_reset_modes save_mode;
        };
        SaveRestoreResetFlag saveRestoreResetFlag;
        try
        {
            InitFlowWasDone   = false;
            tr_sp->reset_flag = EVs_RUN_MODE;
            set_active_sites(EV_CURTP->GetSelectedSites());
            EVO_Flow* flow = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();
            if ((flow != NULL) && (flow->GetEntryPoint(EVOF_ON_POWERDOWN) != NULL))
                flow->ExecuteEvent(EVOF_ON_POWERDOWN);
        }
        catch (...)
        {
            // just want to continue if there is a fault during the power down
        }
        LTXC::Cosmos::BaseException::clearException();
    }

    while ((tr_sp->reset_flag != EVs_RUN_MODE)
           && (reset_count++ < MAX_RESET_LOOPS))
    {
        TIMESTAMP_SECTION("EV_ExecServer: Reset processing");
        //get old filter type
        EV_FILTER_TYPE break_type = EV_CURTP->GetBreakFilter();
        //turn off filter
        //only do this if different
        if (break_type != EV_FILTER_OFF)
            EV_CURTP->SetBreakFilter(EV_FILTER_OFF);
        evo_flow_entry_point epoint = EVOF_NOT_ENTRY_POINT;

        switch (tr_sp->reset_flag)
        {
        case EVs_TERM_CLAMP_FAULT: /* this needs to do power down flow first, then normal reset */
        {
            reset_type             = "(Termination Clamp Fault)";
            need_reset_done_notify = TRUE;
            epoint                 = EVOF_ON_FAULT;
            evFinishSoftReset(test_head);
        }
        break;
        case EVs_GLOBAL_FAIL_FAULT: {
            reset_type             = "(Global Fail Fault)";
            need_reset_done_notify = TRUE;
            epoint                 = EVOF_ON_FAULT;
            evFinishSoftReset(test_head);
        }
        break;
        case EVs_PATGEN_DISCREPANCY_FAULT: {
            reset_type             = "(Patgen Discrepancy Fault)";
            need_reset_done_notify = TRUE;
            epoint                 = EVOF_ON_FAULT;
            evFinishSoftReset(test_head);
        }
        break;
        case EVs_ECPS_HIGH_TEMPERATURE_FAULT: {
            reset_type             = "(ECPS High Temperature Fault)";
            need_reset_done_notify = TRUE;
            epoint                 = EVOF_ON_FAULT;
            evFinishSoftReset(test_head);
        }
        break;
        case EVs_SOFT_RESET:
        case EVs_HARD_RESET:
        case EVs_RESET_TEST_MODE: {

            need_reset_done_notify = TRUE;
            epoint                 = EVOF_ON_RESET;
            evFinishSoftReset(test_head);
        }
        break; /* used by RTLS for ART tests */
        case EVs_DPRO_INT_FIFO_OVRFL:
            epoint     = EVOF_ON_FAULT;
            reset_type = "(DPRO Int FIFO Overflow)";
            break;
        case EVs_DPRO_EXT_FIFO_OVRFL:
            epoint     = EVOF_ON_FAULT;
            reset_type = "(DPRO Ext FIFO Overflow)";
            break;
        case EVs_CADENCE_FAULT:
            epoint     = EVOF_ON_FAULT;
            reset_type = "(Cadence Fault)";
            break;
        case EVs_CADENCE_STOP:
            epoint     = EVOF_ON_POWERDOWN;
            reset_type = "(Cadence Stop)";
            break;
        case EVs_CADENCE_HALT:
            epoint     = EVOF_ON_RESET;
            reset_type = "(Cadence Halt)";
            break;
        case EVs_RUNTIME_ERROR:
            epoint     = EVOF_ON_RUNTIME_ERROR;
            reset_type = "(Runtime Error)";
            break;
        case EVs_RUN_MODE:
        default:
            EV_ASSERT0(FALSE, "Can\'t reset from RUN_MODE");
            break;
        }

        //note: here force the reset flag change back to be EVs_RUN_MODE in order to
        //run the on_reset flow. The global variable evtc_is_resetting is still set
        //to track the end of FinishReset and that's what the evtc main thread is checking
        //also do the same thing for the cadence side reset flag
        tr_sp->reset_flag      = EVs_RUN_MODE;
        cntrl_q_sts_val        = 0; //to prevent the cadence on_halt procedure from not being run because of this flag set on reset
        extm_global_abort_flag = 0; //this flag should always follow cntrl_q_sts_val

        mtp_run_start(msg_local, 0);

        set_active_sites(EV_CURTP->GetSelectedSites());

        int                 nwords = 0;
        const unsigned int* bits   = EV_CURTP->GetSelectedSites().GetAllSiteBits(nwords);
        UTL_UpdateUnisonSites(UTL_SELECTED_SITE_CHANGE, bits, nwords);

        // We are calling into user code here, so catch any exceptions and make sure they are handled properly
        try
        {
            EVO_Flow* flow = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();
            if (flow != NULL)
            {
                auto previous_bins = utl_GetCurrentBinDecisions(*flow); // capture Bin decisions before execution of OnReset or OnRuntimeFault
                if (epoint != EVOF_NOT_ENTRY_POINT)
                {
                    flow->BeforeExec(true); // Null the bins first.
                    flow->ExecuteEvent(epoint);
                    // The following will insure that all faults and resets (which terminate into FinishReset) result in a failing Bin.
                    // This is necessary to prevent test escapes if a Pass bin is executed before the fault/reset. If FinishReset is
                    // called, it indicates that the test Flow did not finish and thus the result must not end in a Pass Bin.
                    // Unison auto creates evResetBin if the user does not specify an OnReset subflow and the program is loaded in Engineering mode.
                    // Unison auto creates evRunTimeErrorBin if the user does not specify an OnRrntimeFaulnDecisionst subflow and the program is loaded in Production mode
                    if (epoint == EVOF_ON_RESET)
                        utl_ForceFailBin(*flow, previous_bins, "evResetBin", "evDefaultBin");
                    else
                        utl_ForceFailBin(*flow, previous_bins, "evRunTimeErrorBin", "evResetBin");
                }
                EV_CURTP->GlobalUpdate();
                EnsureAllSitesHaveBin(flow);
                ev_PH_end_of_test();
                ev_end_test_event(flow->GetName());
                NotifyClientsTestResult(flow);
                flow->ExecuteEvent(EVOF_ON_AFTER_BIN);
                ev_check_bin_overflow(flow);
            }
        }
        catch (std::exception& exception)
        {
            ReportException(&exception);
        }

        //restore old filter type
        if (break_type != EV_FILTER_OFF)
            EV_CURTP->SetBreakFilter(break_type);

        // Turn dlog formatters on or off based on their sample frequency
        // settings and the number of times the program has executed...
        EV_DlogBase::UpdateDlogTestIdFilters();
        EV_DlogBase::SetDlogSamplingFlags();

        if (ShowReset)
            ev_reset_event();
        evm_FundementalMid::DoAction(evm_FundementalMid::Mid_ResetRecover, IamEIMProc);

        if (tr_sp->reset_flag == EVs_RUN_MODE)
        {
            //reset FaultStatus - this call grabs the shared memory semaphore,
            // so it must be called before the state notification is generated
            // to prevent envif from possibly grabbing the same semaphore
            // while FinishReset() still needs it
            EV_CURTP->set_expr("TestProgData.FaultStatus", 0);

            EV_CURTP->NotifyState(EV_TP_READY);
        }
        force_mtp_run_done(msg_local);
        // This ensures that mtp_run_done gets executed even if there's been
        // more than one call to mtp_run_start. Note, however, that the
        // mtp_run_done will not happen unless we're still in EVs_RUN_MODE
        // (i.e. a further reset hasn't happened inside the reset handling).
    }
    //if maximum recursive reset happens and still not done, issue warning and force
    //a mtp_run_done
    if (reset_count >= MAX_RESET_LOOPS && tr_sp->reset_flag != EVs_RUN_MODE)
    {
        tr_error_handler(CONTINUE, CADENCE, TR, "ERROR_1_STR",
                         FALSE, __FILE__, __LINE__,
                         "               !!! Max reset loops exceeded !!!\n\n"
                         "It's most likely a fault/halt condition occurs in the reset flow "
                         "(or cadence on_halt procedure) that is converted into an internal reset "
                         "operation, which eventually becomes a recursive reset. "
                         "Your can check the test program and errorTool messages for detailed error information.\n\n"
                         "Please hit continue to let the system finish the operation!");

        //we should just let the system continue as if the reset is done, no reason to exit here - yux 10/16/2003
        //force the reset flag
        tr_sp->reset_flag = EVs_RUN_MODE; //force it back into run mode
        EV_CURTP->set_expr("TestProgData.FaultStatus", 0);
        EV_CURTP->NotifyState(EV_TP_READY); //make the system thinks the it's ready again
        force_mtp_run_done(msg_local);
        //exit(1);
    }
    //send out reset done info
    if (need_reset_done_notify)
        EV_CURTP->EVXStateNotification(EVX_PROGRAM_RESET_DONE, "Done reset");
    EV_CURTP->ClearBreakStack();

    log_event(tr_sp->tester_name, "reset", "complete", "evtc", reset_type, &sts);

    // reconnect after the reset is complete
    //MTP_Client::RegisterCallback (getEvExecTcSer(test_head),
    //                              EV_CadenceJobs, sts);

    //clear the global reset flag after reset is really done
    evtc_is_resetting = FALSE;

    //we are done with reset, check if reset happened while waiting for tm -
    //check if any tm is hung
    boolean check_hanging_tm(WORD tmid);
    if (hanging_tm >= 0)
    {
        sleep(1); //allow time for tm to reset SPR89200
        if (!check_hanging_tm((WORD)hanging_tm))
        {
            printf("*** Warning: tm %s is not ready after reset finished - it may be hung! ***\n", tmid_to_tmname((WORD)hanging_tm));
            char err[1024] = "";
            sprintf(err,
                    "            **************** Warning **************         \n"
                    "Fatal tester hardware error: '%s' is not ready after reset - it "
                    "may be hung, if you think this is a software problem, please report "
                    "the problem. You may have to restart tester in this situation.\n",
                    tmid_to_tmname((WORD)hanging_tm));
            //issue an errorTool warning message, ask user to check tester and restart!
            tr_error_handler(CONTINUE, GHOST, TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
                             err);
        }
        else
            hanging_tm = -1; //reset this to prepare for next time
    }

    //if the DoTestFilter was still set (somehow never cleared), clear it to prepare for next test
    if (EV_CURTP->GetDoTestFilter() == 1)
        EV_CURTP->SetDoTestFilter(0);

    // Turn off execution flag
    ev_RunTime.SetTestInExecution(false);

    //enable thread cancellation after FinishReset
    pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, NULL);

    ControlNotify(EV_RESET, (int16)(EV_CURTP->GetProgNumber()), (int16)eRESET_FR_END, 0); //128222
    return TRUE;                                                                          /* used to turn ShowReset back on */
}

static void HandleException(std::exception* exception)
{
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("HandleException - start");

    // Don't do any of this if we are inside a breakpoint server.
    if (InsideBreakpointServer::getFlag())
    {
        stgcore::CommUtils::CrashHandler::getInstance()->addAction("HandleException - return: breakpoint server");
        return;
    }

    ReportException(exception);

    // Setup the necessary flags and try to force a reset.

    evtc_is_resetting      = TRUE;
    tr_sp->reset_flag      = EVs_SOFT_RESET;
    UTL::SerMapIter* itPtr = UTL_SerMap::GetSerMapIterPtr();
    if (itPtr)
    {
        itPtr->RestoreContext();
        itPtr = NULL;
    }
    GhostShowReset = FinishReset(GhostShowReset);
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("HandleException - end");
}

void ghostExecutionOfObject(const msgstruct& the_msg,
                            BaseSymbol*      the_symbol = NULL,
                            ev_action        the_action = EXEC_OBJECT,
                            bool             the_param3 = false);


// True if running from normal execution (optool Start for example)
// and Sampling is enabled globally and on the active limit table
bool LTESamplingEnabled = false;

namespace {
    bool NotAtBreakpoint()
    {
        return evR_nest_level == 1 && evR_debugger_nest_level == 1;
    }
    bool AtBreakpoint()
    {
        return !NotAtBreakpoint();
    }

    // Execute the object
    // Does pre-init, exec, powerdown
    bool DoGhost_EXEC_OBJECT(
        BaseSymbol*          symbol,
        evo_flow_entry_point epoint,
        int&                 power_status,
        bool                 LicenseGood,
        UNO_Shmoo*           shmoo,
        const ShmooPoints&   points)
    {
        Region_Timer rt1("Ev_exec: EXEC_OBJECT", __FILE__, __LINE__, 0);
        bool         rval        = false;
        bool         isQARunning = IsILQARunning || Is100PCQARunning;

        // LTXun17952 - Bin counts must match Total Pass/Fail counts
        //   => Don't bin this device if we're not executing the full active flow...
        if (OutputToPH
            && (isQARunning || EV_CURTP->GetActiveNewFlow() == symbol)
            && (tr_sp->reset_flag == EVs_RUN_MODE))
        {
            EVO_Bin::SetAdjustBinCounts(TRUE);
        }
        else
        {
            EVO_Bin::SetAdjustBinCounts(FALSE);
        }

        if (EV_CURTP->TestChangeFlags(EVG_FLOW_FIRST_EXEC))
        {
            EVO_Flow* flow = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();
            if ((flow != NULL) && (isQARunning || flow == symbol))
            { /* executing main flow */
                // Evaluate, Allocate and Load all the patterns
                EVO_Flow::UpdatePWT(true);
                LicenseGood = flow->ValidLicenseUsage();
                EV_CURTP->ResetNeedsParamCheck();
            }
        }
        else if (EV_CURTP->NeedsParamCheck()) // some object changed
        {
            EVO_Flow* flow = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();
            if (flow)
            {
                EV_CURTP->ResetNeedsParamCheck();
            }
        }

        if (TR_DEBUG(EV_SID_SPARE9, BIT_0, FALSE))
        {
            char newName[PATH_MAX];
            snprintf(newName, PATH_MAX, "%s/testers/%s/log/tests_run.log",
                     EV_NS(getenv("LTXHOME")),
                     EV_NS(tr_sp->tester_name));
            static FILE* auto_sqa_log = NULL;
            if ((auto_sqa_log = fopen(newName, "w")) != NULL)
            {
                fclose(auto_sqa_log);
            }
        }

        EV_CURTP->SetDoTestFilter(0);
        EV_CURTP->Notify(EV_START_OF_TEST,
                         (int16)EV_CURTP->GetWaferXCoord(),
                         (int16)EV_CURTP->GetWaferYCoord());

        stgcore::SubflowSync::startOfTest();

        if (NotAtBreakpoint()) // only when not at a breakpoint
        {
            UTL_OptimizeLevels(-1); // reset Levels object optimization
            EV_CURTP->GetEnabledSites() = EV_CURTP->GetSelectedSites();
            EVO_Flow* flow              = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();
            if (flow != NULL)
            {
                check_tester_power_status(power_status);
                // The set active sites is required for PTOneTime.Execute().
                // PTOneTime.Execute() executes an Mcl once per test program
                // execution, before OnInitFlow.  Currently it executes the
                // PinType setup for the DC PinType.
                set_active_sites(EV_CURTP->GetEnabledSites());

                // initialize all the Test Limit Results of all LimitTables
                initializeTestLimitResults();

                {
                    ProfilerTimer pt("PinTypeAtStart", __FILE__, __LINE__, 0);
                    EV_CURTP->GetPTOneTime().Execute();
                }
                if (LicenseGood && (epoint == EVOF_NOT_ENTRY_POINT))
                { // No epoint specified
                    InitFlowWasDone = true;
                    UTL::ProfilerContext pc("NoTest"); // prevent on-init-flow from contributing to PUT
                    flow->ExecuteEvent(EVOF_ON_INIT_FLOW);
                }
            }
        }
        else // save off the active sites and then
            // set the active site to be the one
            // that is the "Displayable" site from
            // the site tool
        {
            symbol->BreakpointSetup();
            old_active_sites = EV_CURTP->GetActiveSites();
            if (symbol->GetType() != EV_GDT && symbol->GetType() != EV_DEVICE_SETUP)
                set_active_sites(EV_CURTP->GetDisplayableSite());
        }

        // Execute the symbol (or flow event if specified)
        if (epoint != EVOF_NOT_ENTRY_POINT)
        {
            EVO_Flow* flow = (EVO_Flow*)symbol;
            if (LicenseGood)
                rval = (flow ? flow->ExecuteEvent(epoint) : false);
            else
                rval = false;
        }
        else
        {
            // this will check whether unit test should be run or not.
            // If it should, it runs and returns true.  Otherwise, return
            // false and the symbol should be executed normally.
            if (EV_CURTP->runUnitTest(symbol) == false)
            {
                // Evaluate, Allocate and Load all the patterns
                if (symbol->GetType() == EV_FLOWNODE)
                    EVO_Flow::UpdatePWT(true);

                if (LicenseGood)
                {
                    if (shmoo && symbol->GetType() == EV_FLOWNODE)
                    {
                        rval = static_cast<EVO_FlowNode*>(symbol)->ExecuteFlowNode(shmoo, points);
                    }
                    //// Legacy PlotTools support - remove when CharTool is ready
                    else if (symbol->GetType() == EV_SHMOO)
                    {
                        static_cast<UNO_Shmoo*>(symbol)->SetByPlotTool(true);
                        try
                        {
                            rval = symbol->Execute();
                        }
                        catch (...)
                        {
                            // Ignore exceptions from Margin/Shmoo execution for plot tool
                            rval = false;
                        }
                        static_cast<UNO_Shmoo*>(symbol)->SetByPlotTool(false);
                    }
                    else if (symbol->GetType() == EV_MARGIN)
                    {
                        try
                        {
                            rval = symbol->Execute();
                        }
                        catch (...)
                        {
                            // Ignore exceptions from Margin/Shmoo execution for plot tool
                            rval = false;
                        }
                    }
                    else
                        rval = symbol->Execute();
                }
                else
                    rval = FALSE;
            }
        }

        if (tr_sp->reset_flag == EVs_CADENCE_STOP)
        // the CADENCE_STOP command just gets us out of the main
        // flow execution. At this point, reset it to the RUN_MODE
        // to finish up the reset of the program execution as normal
        {
            tr_sp->reset_flag = EVs_RUN_MODE;
        }

        if (tr_sp->reset_flag == EVs_RUN_MODE)
        {
            // only when not at a breakpoint. Make sure to reenable
            // all sites before power down.
            if (NotAtBreakpoint())
            {
                EV_CURTP->GetEnabledSites() = EV_CURTP->GetSelectedSites();
                EVO_Flow* flow              = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();
                if (flow != NULL)
                {
                    if (LicenseGood && (epoint == EVOF_NOT_ENTRY_POINT))
                    {
                        InitFlowWasDone = false;
                        UTL::ProfilerContext pc("NoTest"); // prevent pwr-down from contributing to PUT
                        flow->ExecuteEvent(EVOF_ON_POWERDOWN);
                    }
                    flow->AfterExec();
                }
            }
            else // restore the active sites to what
                // they were before the execute call.
            {
                set_active_sites(old_active_sites);
                symbol->BreakpointCleanup();
            }
        }
        stgcore::GhostCallbacks::instance().executeEndExecutionCallbacks();

        TIMESTAMP("EV_ExecServer:EXEC_OBJECT - "
                  "Execute()");

        return rval;
    }

    bool allSitesPassing(ev_SiteInfo& selectedSites, EVO_Flow* flow)
    {
        ev_SiteIterator itr(&selectedSites);
        for (ev_SiteNumber site = itr.Start(); !itr.Done(); site = itr.Next())
        {
            EVO_Bin const* bin = flow->GetBin(site);
            if (!bin || bin->GetBinType() != EVB_PASS)
                return false;
        }
        return true;
    }

    std::pair<bool, ev_SiteInfo> removePassSites(const ev_SiteInfo& selectedSites, const EVO_Flow* flow)
    {
        std::pair<bool, ev_SiteInfo> ret(false, selectedSites);
        ev_SiteIterator              itr(selectedSites);
        for (ev_SiteNumber site = itr.Start(); !itr.Done(); site = itr.Next())
        {
            EVO_Bin const* bin = flow->GetBin(site);
            if (bin && bin->GetBinType() == EVB_PASS)
            {
                ret.second.RemoveSite(site);
                ret.first = true;
            }
        }

        return ret;
    }

    struct SelectedSiteContext
    {
        SelectedSiteContext()
            : selected(EV_CURTP->GetSelectedSites())
        {
        }

        ~SelectedSiteContext()
        {
            EV_CURTP->GetSelectedSites() = selected;
            UTL_ResyncUnisonSites();
            stgcore::SubflowSync::setSelectedSites(EV_CURTP->GetSelectedSites().NumberOfSites());
        }

        ev_SiteInfo selected;
    };

    // Retest support for ILQA
    void DoGhost_RETEST_ILQA(
        BaseSymbol*          ILQA_SubFlow,
        evo_flow_entry_point epoint,
        int&                 power_status,
        bool                 LicenseGood,
        EVO_Flow*            flow,
        UNO_Shmoo*           shmoo,
        const ShmooPoints&   points,
        ev_SiteInfo&         ilqaSites)
    {
        BaseSymbol* baseSym = EV_CURTP->GetActiveLimitTable();
        if (!baseSym)
            return;

        UTL_LimitTable* table     = static_cast<UTL_LimitTable*>(baseSym);
        size_t          loopCount = table->GetQARetestCount();
        // If we're not looping, return now
        if (loopCount <= 0)
            return;

        // If we've got a pass bin already, skip the retest
        ev_SiteInfo& selectedSites = EV_CURTP->GetSelectedSites();
        if (allSitesPassing(selectedSites, flow))
            return;

        // Send the end of test event for the previous ILQA run
        ev_end_test_event(ILQA_SubFlow->GetName());

        SelectedSiteContext          selectedContext;
        std::pair<bool, ev_SiteInfo> sitesPair = removePassSites(selectedSites, flow);
        if (sitesPair.first)
        {
            selectedSites = sitesPair.second;
            UTL_ResyncUnisonSites();
            stgcore::SubflowSync::setSelectedSites(selectedSites.NumberOfSites());
        }

        // Set the RETEST mode
        EV_CURTP->SetRunMode(EV_TP_RETEST);
        // And loop that many times
        for (size_t it = 0; it < loopCount; ++it)
        {
            // Send the end of test event for the previous loop
            if (it != 0)
            {
                std::pair<bool, ev_SiteInfo> sitesPair = removePassSites(selectedSites, flow);
                if (sitesPair.first)
                    UTLDatalogMethod::IncEOTTransactionCount();
                ev_end_test_event(ILQA_SubFlow->GetName());
                if (sitesPair.first)
                {
                    selectedSites = sitesPair.second;
                    UTL_ResyncUnisonSites();
                    stgcore::SubflowSync::setSelectedSites(selectedSites.NumberOfSites());
                }
            }

            // back out previous bin counts
            EV_CURTP->DecrementCounts();
            // Send the start of test event for this next run
            ev_test_event(ILQA_SubFlow->GetName());
            ev_tems_test_event(ILQA_SubFlow->GetName());
            // We need to do BeforeExec here, AfterExec happens in the DoGhost_EXEC_OBJECT call
            // This is because the first BeforeExec for production happens before code
            // that doesn't need to run for ILQA
            flow->BeforeExec();
            // Do the execution
            DoGhost_EXEC_OBJECT(ILQA_SubFlow, epoint, power_status, LicenseGood, shmoo, points);

            // If we have all sites passing, stop now and return
            if (allSitesPassing(selectedSites, flow))
            {
                break;
            }
        }
        UTLDatalogMethod::IncEOTTransactionCount();
        ilqaSites = selectedSites;
    }

    // Exec when mtype == EXEC_PRELOAD
    bool DoGhost_EXEC_PRELOAD(BaseSymbol* symbol)
    {
        Region_Timer rt1("Ev_exec: EXEC_PRELOAD", __FILE__, __LINE__, 0);

        system_reset(RESET_NORM, __FILE__, __LINE__);
        ev_check_for_datalog();
        (void)symbol->ExecPrep();
        TIMESTAMP("EV_ExecServer:EXEC_OBJECT - "
                  "ExecPrep()");
        evm_FundementalMid::DoAction(evm_FundementalMid::Mid_ProgramLoad, IamEIMProc);
        // Indicate whether or not the load completed execution.
        // 2004-08-25 jhj (spr 91255)
        tr_sp->load_executed = (tr_sp->reset_flag == EVs_RUN_MODE);
        TIMESTAMP("EV_ExecServer:EXEC_OBJECT - Mid::DoAction(Mid_ProgramLoad)");
        //tell clients program load is done
        TellClientsLoadDone();

        return true;
    }

    // Check if we need to run calibration
    void DoGhost_CheckRunCal(BaseSymbol* symbol, int& power_status, bool LicenseGood)
    {
        if (EV_CURTP->TestChangeFlags(EVG_FOCUS_CAL_DIRTY)
            && (evR_nest_level == 1) && (LicenseGood))
        {
            if ((tr_sp->hwp_to_hw)
                || (TR_DEBUG(TIMING_CAL, BIT_31, FALSE)))
            {
                EVO_Flow* flow = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();
                if ((flow != NULL) && (flow == symbol))
                {
                    EVO_SubFlow* cal_subflow = flow->GetEntryPoint(EVOF_USR_CAL);
                    if (cal_subflow != NULL)
                    {
                        if (!EVO_TestProgData::GetTestProgData()->StandardCalOnly())
                        {
                            // Moved the Calibration logic to $ms/4gl/class/NewFlow/NewFlowWalk.cxx
                            // under new method RunCalibration().
                            // Let's check for power faults here.
                            check_tester_power_status(power_status);
                            flow->RunCalibration();
                        }
                        else
                        {
                            //If we have a focus cal flow and the user insists on selecting
                            //standard cal then tell them about it.
                            tr_error_handler(ERR_ADVISORY, TIMING_CAL, TR, "STANDARD_CAL_ENABLED", 0, __FILE__, __LINE__);
                        }
                    } //if UsrCal flow exists
                    else if (!EVO_TestProgData::GetTestProgData()->StandardCalOnly())
                    {
                        //If there is no focus cal flow and the user insists on selecting
                        //focus cal then tell them about it.
                        tr_error_handler(ERR_ADVISORY, TIMING_CAL, TR, "STANDARD_CAL_NOT_ENABLED", 0, __FILE__, __LINE__);
                    }
                }
            }
        }

        if (EV_CURTP->TestChangeFlags(EVG_COMP_CAL_DIRTY) && !EVO_TestProgData::GetTestProgData()->StandardCalOnly() && (tr_sp->hwp_to_hw || TR_DEBUG(TIMING_CAL, BIT_31, FALSE)))
            EVO_Calibration::UpdateCompositeCalTables();
    }

    size_t CountPassingSites(const EVO_Bin* qaBin)
    {
        size_t       count         = 0;
        ev_SiteInfo& SelectedSites = EV_CURTP->GetSelectedSites();

        const EVO_Flow* flow = static_cast<const EVO_Flow*>(EV_CURTP->GetActiveNewFlow());

        ev_SiteIterator Iter(&SelectedSites);
        for (ev_SiteNumber site = Iter.Start(); Iter.Done() == FALSE; site = Iter.Next())
        {
            const EVO_Bin* Bin = flow->GetBin(site);
            // If the bin is not NULL
            // And the bin is either the QA bin if one is set
            // OR there is no QA bin set and the bin is a pass bin,
            // count the site
            if (Bin && (Bin == qaBin || (!qaBin && Bin->GetBinType() == EVB_PASS)))
            {
                ++count;
            }
        }
        return count;
    }

    ev_SiteInfo GetILQASites();

    // need to know if program is setup for ILQA
    // and if this instance is going to run ILQA
    struct ILQASubflowSetup
    {
        EVO_SubFlow* ilqaSubflow;
        ev_SiteInfo  ilqaSites;
        ILQASubflowSetup()
            : ilqaSubflow(nullptr)
        {
        }
    };

    bool IsSetupForILQA()
    {
        if (EV_CURTP->GetQAMode() != EVX_QA_INLINE)
            return false;

        BaseSymbol* baseSym = EV_CURTP->GetActiveLimitTable();
        if (!baseSym)
            return false;

        UTL_LimitTable* table = static_cast<UTL_LimitTable*>(baseSym);
        if (!table->GetQAEnable())
            return false;

        EVO_SubFlow* symbol = table->GetQASubFlow();
        if (!symbol)
            return false;

        return true;
    }

    bool ILQA_CommonFunctionality(ILQASubflowSetup& ilqa, UTL_LimitTable& table, const size_t count)
    {
        int& QARunsLeft  = EV_CURTP->GetQARunsLeft();
        int& QAPartCount = EV_CURTP->GetQAPartCount();

        // QARunCount will be -1 if this is the first run
        if (QARunsLeft == -1)
        {
            QAPartCount = table.GetQAStartAfter() + 1;
            QARunsLeft  = table.GetQAStopAfter();
        }
        // After we've ran qaSampleSize QA runs, stop
        else if (QARunsLeft == 0)
            return false;

        // Track device count for interval
        QAPartCount -= count;
        // If we haven't hit interval yet, stop
        if (QAPartCount > 0)
            return false;

        QAPartCount += table.GetQAInterval();

        // If we plan to execute, store the count we are executing at
        ilqa.ilqaSubflow = table.GetQASubFlow();
        ilqa.ilqaSites   = GetILQASites();
        return true;
    }

    ILQASubflowSetup DoGhostLegacy_CheckIfWillRunILQASubFlow()
    {
        ILQASubflowSetup rval;
        if (!IsSetupForILQA())
            return rval;

        UTL_LimitTable* table = static_cast<UTL_LimitTable*>(EV_CURTP->GetActiveLimitTable());
        size_t passCount = CountPassingSites(table->GetQASampleBin());
        if (passCount == 0)
            return rval;

        if (!ILQA_CommonFunctionality(rval, *table, passCount))
            return rval;

        int &QARunsLeft = EV_CURTP->GetQARunsLeft();
        QARunsLeft -= rval.ilqaSites.NumberOfSites();
        if (QARunsLeft < 0)
            QARunsLeft = 0;

        return rval;
    }

    ILQASubflowSetup DoGhostInstanced_CheckIfWillRunILQASubFlow()
    {
        ILQASubflowSetup rval;

        if (!IsSetupForILQA())
            return rval;

        // if unison isInstanced and we are not in instance execution
        // or if we are in instance execution with no passing devices
        // just return as we don't want to do any Inline QA processes
        if (tr_sp == nullptr || !tr_sp->isInstanced() || !tr_sp->instanceExecution)
            return rval;

        UTL_LimitTable* table = static_cast<UTL_LimitTable*>(EV_CURTP->GetActiveLimitTable());
        const Loadboard* loadBoard = static_cast<const Loadboard*>(EV_CURTP->GetActiveLoadboard());
        size_t deviceCount = (loadBoard ? loadBoard->GetMaxSite() : 0);
        if (deviceCount == 0)
            return rval;

        if (!ILQA_CommonFunctionality(rval, *table, deviceCount))
            return rval;

        int &QARunsLeft = EV_CURTP->GetQARunsLeft();
        // for instanced ILQA executions, we want to update the runs left based on the device count
        // since we are not using the passing devices
        QARunsLeft -= deviceCount;
        if (QARunsLeft < 0)
            QARunsLeft = 0;

        // if we do not have any passing devices, we don't want to run the ILQA subflow
        // so just force the subflow to be nullptr, which will notify the server to not wait for this instance
        // if (rval.ilqaSites.NumberOfSites() == 0)
        //     rval.ilqaSubflow = nullptr;
        return rval;
    }

    ILQASubflowSetup DoGhost_CheckIfWillRunILQASubFlow()
    {
        // Precondition: Shm semaphore locked
        // Execute ILQA subflow

        /*
            Conditions:
                if instance execution use total devices, including pass, fail and untested
                else if none-instance execution, only run if we had some passing devices
            
            The difference between legacy and an instanced ILQASubFlow process and management is that the instanced
            version will update its data based on the total number of devices, not just the passing devices.
        */
        if (tr_sp->isInstanced())
        {
            return DoGhostInstanced_CheckIfWillRunILQASubFlow();
        }
        else
        {
            return DoGhostLegacy_CheckIfWillRunILQASubFlow();
        }
    }

    // For ILQA, we want only 1 random passing site unless QASampleAllSites is set
    // Requires there be at least 1 passing site in SelectedSites
    ev_SiteInfo GetILQASites()
    {
        ev_SiteInfo& SelectedSites = EV_CURTP->GetSelectedSites();

        EVO_Flow*       flow  = static_cast<EVO_Flow*>(EV_CURTP->GetActiveNewFlow());
        UTL_LimitTable* table = static_cast<UTL_LimitTable*>(EV_CURTP->GetActiveLimitTable());
        EVO_Bin*        qaBin = table ? table->GetQASampleBin() : NULL;

        std::vector<ev_SiteNumber> sites;
        sites.reserve(SelectedSites.NumberOfSites());

        ev_SiteIterator Iter(&SelectedSites);
        for (ev_SiteNumber site = Iter.Start(); Iter.Done() == FALSE; site = Iter.Next())
        {
            const EVO_Bin* Bin = flow->GetBin(site);

            // If the bin is not NULL
            // And the bin is either the QA bin if one is set
            // OR there is no QA bin set and the bin is a pass bin,
            // OR we are in instanced mode, push all selected sites
            // count the site
            if (((tr_sp && tr_sp->isInstanced())) || Bin && (Bin == qaBin || (!qaBin && Bin->GetBinType() == EVB_PASS)))
            {
                sites.push_back(site);
            }
        }

        ev_SiteInfo siteinfo;
        if (!sites.empty())
        {
            std::vector<ev_SiteNumber>::iterator it = sites.begin();

            const LimitTableFileHeader* hdr = table ? table->GetFileHeader() : nullptr;
            if (hdr && hdr->GetQASampleAllSites()) // add all appropriate sites
            {
                for (; it != sites.end(); ++it)
                    siteinfo.AddSite(*it);
            }
            else
            {
                std::advance(it, std::rand() % sites.size());
                siteinfo = *it;
            }
        }

        return siteinfo;
    }

    // Check to see if we are in ILQA Override mode
    // and if so and this is a pass bin then replace it with
    // the production pass bin.
    // precondition flow must not be NULL.
    void CheckAndOverrideILQABin(EVO_Flow* flow)
    {
        UTL_LimitTable* limitTable    = (UTL_LimitTable*)EV_CURTP->GetActiveLimitTable();
        bool            Override_ILQA = (limitTable == NULL) || limitTable->GetQAKeepProductionPassBin();

        if ((Override_ILQA == false) || (IsILQARunning == false))
            return;

        ev_SiteIterator Iter(&EV_CURTP->GetSelectedSites());
        for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next())
        {
            EVO_Bin* ILQABin = static_cast<EVO_Bin*>(flow->GetILQABins()[site].dref());
            if (ILQABin && (ILQABin->GetBinType() == EVB_PASS))
            {
                EVO_Bin* ProdBin   = static_cast<EVO_Bin*>(flow->GetProductionBins()[site].dref());
                EVO_Bin* NULLHWBin = const_cast<EVO_Bin*>(flow->GetBinWithNullHardware(site));
                if (ProdBin)
                {
                    // UpdateBin is actually replacing the flow's bin in that site
                    // from ILQABin to ProdBin with this API
                    // It's kinda goofy.
                    ProdBin->UpdateBin(flow, ILQABin, NULLHWBin, site);
                }
            }
        }
    }

    struct UseCombinedBinsContext
    {
        UseCombinedBinsContext()
        {
            EVO_Flow::SetUseCombinedBins(true);
        }
        ~UseCombinedBinsContext()
        {
            EVO_Flow::SetUseCombinedBins(false);
        }
    };

    struct SamplingContext
    {
        ~SamplingContext()
        {
            LTESamplingEnabled = false;
        }
        void set()
        {
            LTESamplingEnabled = true;
        }
    };

    // Saves and restores the run mode
    struct RetestContext
    {
        RetestContext()
            : mode(EV_CURTP->GetRunMode())
        {
        }

        ~RetestContext()
        {
            EV_CURTP->SetRunMode(mode);
        }

        void reset()
        {
            EV_CURTP->SetRunMode(mode);
        }

        EV_RUNMODE mode;
    };

} // end namespace


//this function handle reset request at the end, however, since this function is re-entrant (i.e.
//it can be called recursively), we need to make sure the reset is acknowledged only at the outest
//level, we use a simple static variable to record the recursive level
//
// The flow_entry_point epoint defaults to EVOF_NOT_ENTRY_POINT and should only be specified if
// running a specific flow event (ie. EXEC_TEST_FLOW_ENTRYPOINT, not EXEC_OBJECT). In this case,
// we're still performing the EXEC_OBJECT action, but on only the provided flow entrypoint.
//
// When epoint == EVOF_NOT_ENTRY_POINT, mtype == EXEC_OBJECT, and symbol == ActiveNewFlow,
// we're executing the program as if it was started
// from pressing start in optool, or running from cex, etc.
// Executing from test tool, flow tool, etc will set epoint to be something else.

bool utl_ghost_exec_unit_test_reset = false;

boolean
ghost_exec_object(BaseSymbol* symbol, ev_action mtype, evo_flow_entry_point epoint,
                  UNO_Shmoo* shmoo, const ShmooPoints& points)
{
    onExceptionCallback = HandleException;

    //static variable to record the recursive level (make it static per session)
    static int       recursive = 0;
    static pthread_t ctid      = pthread_self(); //current thread id


    if (!pthread_equal(ctid, pthread_self()) || utl_ghost_exec_unit_test_reset)
    {
        ctid                           = pthread_self(); //update current thread id
        recursive                      = 0;              //make it static per session
        utl_ghost_exec_unit_test_reset = false;          // reset the backdoor flag
    }
    recursive++; //bump the recursive level

    // Collect resource info (user/sys time, memory use, context switches, etc)
    if (TR_DEBUG(GHOST, BIT_3, 0))
    {
        rusage perf_struct;
        int    result = getrusage(RUSAGE_SELF, &perf_struct);
        if (result != 0)
            fprintf(stderr, "GhostEXEC_OBJECT: rusage() failed\n");

        TR_DEBUG3(GHOST, BIT_3, 0, "Ghost EXEC_OBJECT vol sw %d invol sw %d time %f",
                  perf_struct.ru_nvcsw, perf_struct.ru_nivcsw, ev_GetTime());
    }

    SharedMemory::lock shmLock;

    EV_CURTP->InitExecuteTime(); // moved to here by Spr LTXun18068

    Region_Timer rt("Ev_exec: EXEC_OBJECT & PRELOAD",
                    __FILE__, __LINE__, 0);

    // Tell UTLDriverManager the state of ExtendedValidation.
    // Must be done at the beginning of test.
    bool mode = EV_CURTP->GetExtendedValidationMode();
    UTL_DRIVER_MANAGER::SetExtendedValidation(mode);

    boolean rval         = FALSE;
    int     power_status = 1;
    EVX_MSG msg_local(getEvExecDev(EV_CURTP->GetHead() + 1));

    EVO_Bin::SetAdjustBinCounts(TRUE);

    globalILQAContext.reset();

    // don't issue start/stop if in a PUT, that will be handled at a higher level
    if (!(shmoo && shmoo->GetCharToolTest()) && // for a unit test
        !(EV_CURTP->get_profiler_mode() == EVX_PROFILER_PROGRAM && EV_CURTP->get_profiler_enable_statistics()))
        mtp_run_start(msg_local, &power_status);

    TIMESTAMP("EV_ExecServer:EXEC_OBJECT - "
              "Acquire TPA/SHM semaphore & init timers");

    TR_DEBUG0(GHOST, BIT_1, 0,
              " Message type = EXEC_OBJECT");
    TR_DEBUG1(GHOST, BIT_1, 0,
              " ChangeFlags = 0x%08X",
              EV_CURTP->TestChangeFlags(0xFFFFFFFF));

    ev_SiteInfo ilqaResetSites;

    if (symbol != NULL)
    {
        if (mtype == EXEC_PRELOAD)
        {
            int bit = 1;
            for (int tpa = 0; tpa < ev_max_tpa; tpa++, bit <<= 1)
                if (tr_sp->s_tpa & bit)
                {
                    evRegisterProgName(tpa);
                }
        }

        if (!EV_CURTP->GetCurExecutionNo())
        {
            // Get the current time and set it as the   lot start time
            const char* cur_time = EV_NS(tr_gettime());
            EV_CURTP->SetOpTime(cur_time);
        }

        Expr::StrobePersistance(PERSIST_DEVICE);

        // Setting of Dlog Sampling Flag now done in ev_test_event.

        TIMESTAMP("EV_ExecServer:EXEC_OBJECT - Datalog stuff");
        evGetTester(mtype);
        TIMESTAMP("EV_ExecServer:EXEC_OBJECT - "
                  "evGetTester()");
        TR_DEBUG1(GHOST, BIT_1, 0,
                  "Executing = %s",
                  symbol->Id());

        EVO_PatSetup::CheckAndBindPatterns(TRUE);
        TIMESTAMP("EV_ExecServer:EXEC_OBJECT - PMBindPatterns()");
        boolean foccalrun = FALSE;

        int selSiteCnt = EV_CURTP->GetSelectedSites().NumberOfSites();

        // to skip execution if no sites enabled at SOT
        bool hasSitesAtSOT = !(mtype == EXEC_OBJECT && epoint == EVOF_NOT_ENTRY_POINT && NotAtBreakpoint() && selSiteCnt == 0);

        // Some of the calls within this block are duplicated in the
        // else section due to IMA.
        // Examples are ev_PH_start_of_test and ev_PH_end_of_test.
        if (hasSitesAtSOT && TestForChange())
        {
            stgcore::SubflowSync::setSelectedSites(selSiteCnt);

            // This is an RAII safe mechanism to clear the ILQA running flag
            // if we do run ILQA. It does not set the flag
            // - use the SetRunning method on the object to set the flag.
            // This scope should include the start and end datalog events
            // for ILQA. These are currently done by
            std::shared_ptr<RunningQAContext> ilqa_context = std::make_shared<RunningQAContext>();

            try
            {

                BaseSymbol* ILQA_SubFlow = NULL;
                // If we're these, then we're executing from a normal execution
                bool IsOnStartFlow = mtype == EXEC_OBJECT && epoint == EVOF_NOT_ENTRY_POINT && symbol == EV_CURTP->GetActiveNewFlow();

                // This keeps track of whether we are running with sampling or not
                SamplingContext sampling_context;

                // For ILQA Retests, we need to restore the run mode to the previous runmode
                // after ILQA retest completes
                RetestContext retest_context;

                if (IsOnStartFlow)
                {
                    UTL_LimitTable* limitTable = static_cast<UTL_LimitTable*>(EV_CURTP->GetActiveLimitTable());
                    if (limitTable)
                    {
                        if (EV_CURTP->GetQAMode() == EVX_QA_100PCT)
                        {
                            symbol = limitTable->GetQASubFlow();
                            ilqa_context->Set100PCQARunning();
                        }
                        else if (EV_CURTP->GetQAMode() == EVX_QA_INLINE && (tr_sp && tr_sp->isInstanced()))
                            limitTable->CheckAndThrowUnsupportedMIUFeatures();

                        // Set that we're in the sampling context
                        if ((EV_CURTP->GetSamplingEnable() && limitTable->IsSamplingEnabled())
                            || (EV_CURTP->GetSkippingEnable() && limitTable->IsSkippingEnabled()))
                        {
                            //limitTable->DecrementCounts();
                            sampling_context.set();
                        }
                    }
                }

                EV_TESTPROGSTATE CachedState = EV_CURTP->GetState();

                TIMESTAMP("EV_ExecServer:EXEC_OBJECT - "
                          "TestForChange()");

                if (mtype == EXEC_OBJECT)
                {
                    EV_CURTP->NotifyState(EV_TP_RUNNING);
                }

                boolean LicenseGood = TRUE;
                if ((EV_CURTP->IsDiagProg() != EV_DEVICE_PROG) && (NumLoadedAdapterboards > 0))
                {
                    char buff[1024];
                    LicenseGood = FALSE;
                    sprintf(buff, "Test program configured in %s diagnostic mode but %d Adapterboard objects were loaded from the ASCII.\nThe use of Adapterboard objects in diagnostic programs is prohibited.\nThe test program will not execute!", EV_NS(ev_EV_DIAG_PROG_MODE_toName(EV_CURTP->IsDiagProg())), NumLoadedAdapterboards);
                    tr_error_handler(ERR_EVERROR, GHOST, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
                }
                LicenseGood &= evTestForLicense(mtype);
                if (evR_debugger_nest_level == 1)
                {
                    if (evR_nest_level == 1) // only when not at a breakpoint
                    {
                        EV_CURTP->GetEnabledSites() = EV_CURTP->GetSelectedSites();
                        EV_CURTP->GetActiveSites()  = EV_CURTP->GetEnabledSites();
                        UTL_ResyncUnisonSites();

                        UTLPrepareExec(mtype);

                        EV_CURTP->CheckAndUnjamDlogFilters(); // Check and UnJam any DlogN expressions
                        ev_PH_start_of_test();
                        ev_test_event(symbol->GetName());
                        // Reset plot tool caches
                        extern void DAClearDataCache();    // from DAServerMessages.cpp
                        extern void ClearFinderPlotData(); // from utl_DataPlot.h
                        DAClearDataCache();
                        ClearFinderPlotData();

                        TIMESTAMP("EV_ExecServer:EXEC_OBJECT - "
                                  "ev_test_event()");
                        EVO_Flow* flow = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();
                        if (flow != NULL)
                        {
                            flow->BeforeExec();
                        }
                    }
                    // Must be run after DLog opened
                    DoGhost_CheckRunCal(symbol, power_status, LicenseGood);
                }

                // Start of EVX_PROFILER_PROGRAM profiling
                // This is the heart of ghost_exec_object, where the object actually gets executed
                {
                    // Wraps this code block with the profiler startup/done calls and support for PUT
                    WholeProgramProfilerWrapper profiler;

                    //Gate the call to ev_tems_test_event the same way
                    // ev_test_event is gated above.

                    if ((evR_debugger_nest_level == 1) && (evR_nest_level == 1))
                    {
                        ev_tems_test_event(symbol->GetName());
                    }

                    if (mtype == EXEC_OBJECT) //i.e. 'On-Demand'
                    {
                        // running on start, might need to do ILQA
                        if (IsOnStartFlow)
                        {
                            rval = DoGhost_EXEC_OBJECT(symbol, epoint, power_status, LicenseGood, shmoo, points);

                            // Currently, rval always returns true...
                            // but if it stops returning true for some reason, we can check it here

                            // When a critical error happens during exec object:
                            //   in production mode, reset_flag is set to EVs_RUNTIME_ERROR
                            //   in engineering mode, exception is thrown
                            if (rval && tr_sp->reset_flag == EVs_RUN_MODE)
                            {
                                // This will check if ILQA is enabled,
                                // and whether we should run it now.
                                // If we should, it returns the ILQA subflow,
                                // otherwise NULL.
                                auto info    = DoGhost_CheckIfWillRunILQASubFlow();
                                ILQA_SubFlow = info.ilqaSubflow;
                                if (ILQA_SubFlow)
                                {
                                    // Send production flow datalog event
                                    ev_PH_end_of_test();
                                    ev_end_test_event(symbol->GetName());

                                    ilqa_context->SaveSites();

                                    // Set sites to the non-failing sites
                                    // Do this before enabling QA context as the QA context
                                    // switches the bins in the Flow to the QA set.
                                    EV_CURTP->GetSelectedSites() = info.ilqaSites;
                                    UTL_ResyncUnisonSites();
                                    selSiteCnt = EV_CURTP->GetSelectedSites().NumberOfSites();
                                    stgcore::SubflowSync::setSelectedSites(selSiteCnt);
                                    ilqa_context->ilqaSites = info.ilqaSites;

                                    // Sets that we're running QA into EV_CURTP,
                                    // get with EV_CURTP->GetInlineQARunning
                                    // this will be reset once the scope containing
                                    // ilqa_context is left, which will happen after the
                                    // end of test event for ILQA/etc.
                                    ilqa_context->SetILQARunning();

                                    // Send the start of test event for the ILQA subflow
                                    // the ev_end_test_event below will send the
                                    // end event for ILQA if ILQA_SubFlow is not null

                                    EV_CURTP->SetRunMode(EV_TP_TEST);
                                    ev_test_event(ILQA_SubFlow->GetName());
                                    ev_tems_test_event(ILQA_SubFlow->GetName());
                                    EVO_Flow* flow = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();
                                    // BeforeExec is done outside because there was risk in moving it into DoGhost_EXEC_OBJECT
                                    // Ideally, it should be in there... but up above there is code between BeforeExec and
                                    // the production run that should not happen again during ILQA.
                                    if (flow)
                                        flow->BeforeExec();
                                    rval = DoGhost_EXEC_OBJECT(ILQA_SubFlow, epoint, power_status, LicenseGood, shmoo, points);

                                    // The following code does ILQA retests for a failed ILQA bin
                                    // This behavior is that if the limit table has the retest count set >0,
                                    // we will retest the ILQA execution up to that many times or until the bin passes
                                    if (flow && tr_sp->reset_flag == EVs_RUN_MODE)
                                    {
                                        DoGhost_RETEST_ILQA(ILQA_SubFlow, epoint, power_status, LicenseGood, flow, shmoo, points, ilqa_context->ilqaSites);
                                        CheckAndOverrideILQABin(flow);
                                    }
                                }
                            }
                        }
                        else
                        {
                            rval = DoGhost_EXEC_OBJECT(symbol, epoint, power_status, LicenseGood, shmoo, points);
                        }
                    }
                    else if (mtype == EXEC_PRELOAD) //EXEC_PRELOAD
                        DoGhost_EXEC_PRELOAD(symbol);

                } // End of EVX_PROFILER_PROGRAM profiling


                if (NotAtBreakpoint())
                {
                    ilqa_context->RestoreSites();

                    EV_CURTP->GetEnabledSites() = EV_CURTP->GetSelectedSites();
                    EV_CURTP->GetActiveSites()  = EV_CURTP->GetEnabledSites();
                    boolean ProdTest            = boolean((EV_CURTP->GetActiveNewFlow() == symbol) && (mtype == EXEC_OBJECT));
                    reset_endOfTestEventHappened();
                    if (IsILQARunning || Is100PCQARunning || ProdTest)
                    {
                        if (tr_sp->reset_flag == EVs_RUN_MODE)
                        {
                            EVO_Flow* flow = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();

                            {
                                UseCombinedBinsContext binsContext;
                                EnsureAllSitesHaveBin(flow);
                            }
                            if (!ILQA_SubFlow)
                                ev_PH_end_of_test();

                            if (EV_CURTP->isShowAllExecTime() == false)
                                EV_CURTP->CalculateExecuteTime();

                            if (mtype == EXEC_OBJECT)
                            {
                                // This sets UseCombinedBins on EVO_Flow for the duration of notifying clients
                                UseCombinedBinsContext binsContext;
                                NotifyClientsTestResult(flow);
                            }

                            if ((flow != NULL) && (flow->GetEntryPoint(EVOF_ON_AFTER_BIN) != NULL)) // Now run the after bin flow
                                flow->ExecuteEvent(EVOF_ON_AFTER_BIN);
                            ev_check_bin_overflow(flow);
                        }
                    }
                    else if (EV_CURTP->isShowAllExecTime() == false)
                        EV_CURTP->CalculateExecuteTime(); // if run from other than optool/EVXA

                    // If ILQA is running,
                    ilqa_context->SetILQASites();
                    // If we ran ILQA, we already had an end of test for symbol
                    // and need to do an end of test for ILQA here
                    ev_end_test_event(ILQA_SubFlow ? ILQA_SubFlow->GetName() : symbol->GetName());

                    // Set back to the previous run mode in case ILQA changed it to RETEST
                    retest_context.reset();

                    // Let's decrement the sampling counters here:
                    ilqa_context->RestoreSites(); // put back all sites before we come in here.
                    UTL_LimitTable* limitTable = static_cast<UTL_LimitTable*>(EV_CURTP->GetActiveLimitTable());
                    if (limitTable != NULL)
                    {
                        if ((EV_CURTP->GetSamplingEnable()) && (limitTable->IsSamplingEnabled()))
                        {
                            ev_SiteInfo& SelectedSites = EV_CURTP->GetSelectedSites();
                            limitTable->DecrementCounts(SelectedSites.NumberOfSites());

                            // Reset Limit per site fails
                            limitTable->ResetPerSiteFails();
                        }
                    }

                    if (tr_sp->reset_flag == EVs_RUN_MODE)
                        EV_CURTP->NotifyState(EV_TP_READY);
                    else if (IsILQARunning)
                        // this is when error occurs in production mode during ilqa running
                        ilqaResetSites = ilqa_context->ilqaSites;

                    TIMESTAMP("EV_ExecServer:EXEC_OBJECT - Datalog processing (end event, print, flush, restart)");
                }
                else if (AtBreakpoint()) // 4-25-94 VG
                {
                    EV_CURTP->NotifyState(CachedState); // CachedState could be EV_TP_BREAK or EV_TP_CADENCE_BREAK
                }
            }
            catch (std::exception&)
            {
                // save to the global context to use during reset
                if (IsILQARunning)
                    globalILQAContext = ilqa_context;

                throw;
            }
        } //if TestForChange()
        else
        {
            EV_CURTP->NotifyState(EV_TP_RUNNING);
            
            // have to notify miuserver that this module is not running
            // or else the server could wait on a module that skips over execution
            // of the OnStart subflow.  Handles normal execution
            stgcore::SubflowSync::setSelectedSites(0);
            // Additionally, have to make the client wait until miuserver notifies all instances to continue
            // Setting client to "Running" allows "executEndExecutionCallbacks" to wait for the miuserver notification to continue
            stgcore::SubflowSync::SubflowSyncPublisherImpl::instance()->SetProgMode(stgcore::SubflowSync::ProgramMode::Running);
            stgcore::GhostCallbacks::instance().executeEndExecutionCallbacks();
            
            // If we are in instance mode and even if no sites are selected, we still need to keep of the total sites tested in sync between all clients
            // Calling DoGhostInstanced_CheckIfWillRunILQASubFlow will manage that
            if (NotAtBreakpoint())
            {
                if (tr_sp->isInstanced() && DoGhostInstanced_CheckIfWillRunILQASubFlow().ilqaSubflow)
                {
                    stgcore::SubflowSync::setSelectedSites(0);
                    // Additionally, have to make the client wait until miuserver notifies all instances to continue
                    // Setting client to "Running" allows "executEndExecutionCallbacks" to wait for the miuserver notification to continue
                    stgcore::SubflowSync::SubflowSyncPublisherImpl::instance()->SetProgMode(stgcore::SubflowSync::ProgramMode::Running);
                    stgcore::GhostCallbacks::instance().executeEndExecutionCallbacks();
                }
            }

            //didn't pass TestForChange (e.g. loadboard does not load)
            if (EV_CURTP->GetDoTestFilter() == 1)
                EV_CURTP->SetDoTestFilter(0); //clear the in test flag for envif to start next test

            EVO_Flow* flow = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();
            NotifyClientsTestResult(flow);

            // For Instancing reasons These calls still need to be executed even if no
            // sites are present. The calls within this block are also called
            // above in the block for hasSitesAtSOT for the normal execution case..
            if (NotAtBreakpoint())
            {
                if (mtype == EXEC_OBJECT)
                {
                    // Need these calls to update UnisonSites to no sites.
                    EV_CURTP->GetEnabledSites() = EV_CURTP->GetSelectedSites();
                    EV_CURTP->GetActiveSites()  = EV_CURTP->GetEnabledSites();
                    UTL_ResyncUnisonSites();
                    EV_CURTP->CheckAndUnjamDlogFilters(); // Check and UnJam any DlogN expressions
                    ev_PH_start_of_test();
                    ev_test_event(symbol->GetName());
                    ev_tems_test_event(symbol->GetName());

                    boolean LicenseGood = TRUE; // no need to check license for testing zero sites.

                    // Must be run after DLog opened
                    DoGhost_CheckRunCal(symbol, power_status, LicenseGood);
                    ev_PH_end_of_test();
                }
            }
            if (tr_sp->reset_flag == EVs_RUN_MODE)
                EV_CURTP->NotifyState(EV_TP_READY);
        }

        symbol->Notify(symbol->GetType(),
                       EV_CURTP->GetProgNumber());
        TIMESTAMP_STROBE("EV_ExecServer:EXEC_OBJECT - Notify()");
        // tell which test prog this message is for
        EV_CURTP->Stage2()->IncHardwareTC();
        EV_CURTP->GlobalUpdate(EV_GLOBAL_REFRESH,
                               symbol->GetType());
        if ((tr_sp->reset_flag == EVs_RUN_MODE) && (evR_debugger_nest_level <= 1))
            EV_CURTP->Notify(EV_END_OF_TEST, 0); /* Removed Bin as per VG - .MED. */
        if (DisplayP != NULL)
            XFlush(DisplayP);
        TIMESTAMP("EV_ExecServer:EXEC_OBJECT - GlobalUpdate()");
        evReleaseTester(TRUE, mtype, TRUE);  // TRUE process_utl_events
        TIMESTAMP("EV_ExecServer:EXEC_OBJECT - evReleaseTester()");
    } //if (symbol != NULL)

    if (mtype == EXEC_PRELOAD)
        EV_CURTP->SetNextSerial(-1); /* Make next serial match selected sites */

    if (EV_CURTP->isShowAllExecTime())
        EV_CURTP->CalculateExecuteTime(); // this has to be before mtp_run_done

    // don't issue start/stop if in a PUT, that will be handled at a higher level
    if (!(shmoo && shmoo->GetCharToolTest()) && // for a unit test
        !(EV_CURTP->get_profiler_mode() == EVX_PROFILER_PROGRAM && EV_CURTP->get_profiler_enable_statistics()))
        mtp_run_done(msg_local);

    //check if a reset occured while in here.
    //if it did then execute reset. - note: we will do reset only at the outest recursive level
    if ((tr_sp->reset_flag != EVs_RUN_MODE || evtc_is_resetting) && recursive == 1)
    {
        TR_DEBUG0(GHOST, BIT_0, 0, "ghost_exec_object() finish reset.");

        // setup ilqa context if reset happened during ilqa running
        RunningQAContext qaCxt;
        if (ilqaResetSites.NumberOfSites() > 0)
        {
            qaCxt.ilqaSites = ilqaResetSites;
            qaCxt.SaveSites();
            qaCxt.SetILQARunning();
            qaCxt.SetILQASites();
        }

        GhostShowReset = FinishReset(GhostShowReset);
        // This will finish all reset actions and reset loop
    }

    //note: if this function has any other exit path, recursive needs to be decreased before exit
    recursive--; //decrease the recursive level (after the reset check)

    EV_CURTP->ResetChangeFlags(EVG_FLOW_FIRST_EXEC);

    return rval;
}

//-------------------------------------------------------------------------------
// diana, SPR149843 - moved this code from GhostDispatch into this new function
// so I can call it from a unit test. It is exactly what was in the EXEC_PROGRAM_LOAD
// case element except for the bug fix to call GetActiveNewFlow a second time after
// ExecProgramConfig is called. Other than that all I did was to clean it up a
// little and remove all the commented out code.
void doExecuteProgramLoad()
{
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("doExecuteProgramLoad - start");
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("doExecuteProgramLoad - catch");

    EVO_Flow* flow = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();
    if (flow != NULL)
    {
        flow->ExecProgramConfig();

        // ExecProgramConfig might have changed the active flow, so get it again
        flow = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();
    }

    if (TestForChange())
    {
        TIMESTAMP("EV_ExecServer:EXEC_PROGRAM_LOAD - TestForChange()");
        ev_check_for_datalog();

        if (flow != NULL)
        {
            // Visits all TestMethods Start_up routines & Process on load flow
            flow->ExecPrep();
            TIMESTAMP("EV_ExecServer:EXEC_PROGRAM_LOAD: - ExecPrep()");
            evm_FundementalMid::DoAction(evm_FundementalMid::Mid_ProgramLoad, IamEIMProc);
            TIMESTAMP("EV_ExecServer:EXEC_OBJECT - Mid::DoAction(Mid_ProgramLoad)");
        }
        // Indicate whether or not the load completed execution.
        tr_sp->load_executed = (tr_sp->reset_flag == EVs_RUN_MODE);
    }
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("doExecuteProgramLoad - end");
}


int EV_CadenceJobs(IPC_MSG& msg_arg)
{
    // Clear the tc global error status for new cadence job
    tc_glb_err = STS_OK;

    int rval = 0;
    STS sts;

    DSP_HDR* read_header = msg_arg.rhdr();

    // If a reset is in progress, ignore all messages from Cadence. this probably won't happen at all (yufeng 12/13/2004)
    if (tr_sp)
    {
        switch (tr_sp->reset_flag)
        {
        case EVs_SOFT_RESET:
        case EVs_HARD_RESET:
        case EVs_RESET_TEST_MODE:
            msg_arg.close_read(sts);
            return rval;
        }
    }

    //check if any of the proc info stuff has an error
    if (read_header->status == MTP_PROC_INFO_ERORR)
    {
        TEXT error_msg[BUFSIZ] = "";
        msg_arg.read_data(error_msg, read_header->len, sts);
        msg_arg.close_read(sts);
        fprintf(stderr, "EV_CadenceJobs Proc Info Error: %s\n", error_msg);
        return rval;
    }

    pr(P_LOG, "*** Command to EV_CadenceJobs in Unison session, [%d]\n");

    switch (read_header->cmd)
    {

    case MTP_RESET_SYSTEM_HARDWARE: {
        SharedMemory::lock shmLock;
        unsigned int       reset_flags = 0;
        sts.clear();
        msg_arg.read_data(&reset_flags, sizeof(reset_flags), sts);
        sts.clear();
        msg_arg.close_read(sts);
        ev_RTLS_sys_resources rflags = (ev_RTLS_sys_resources)reset_flags;
        exec_hw_reset(rflags);
    }
    break;

    case TC_INQ_CMDF: {
        TC_R_INQ_CMDF_T cmdf_t_obj, *cmdf_t;
        cmdf_t = &cmdf_t_obj;

        msg_arg.close_read(sts);

        // Fill the TC_R_INQ_CMDF_T struct and send back
        strcpy(cmdf_t->sys_pwr_up, sys_pwr_up);
        strcpy(cmdf_t->user_pwr_up, user_pwr_up);
        strcpy(cmdf_t->sys_reboot, "");  //?
        strcpy(cmdf_t->user_reboot, ""); //?

        sts.clear();
        msg_arg.reply(STS_OK, sts);
        if (!sts.ok())
            printf("Error replying to TC_INQ_CMDF command: %s\n", sts.msg());
        sts.clear();
        msg_arg.write_data(cmdf_t, (sizeof(TC_R_INQ_CMDF_T)), sts);
        msg_arg.close_write(sts);
    }
    break;

    case TC_SET_SYS_P: //set sys_pwr_up (old tcif command, from cex)
    {
        TC_SET_CMDF_T* p = (TC_SET_CMDF_T*)(((DSP_MSG*)read_header)->data);
        strcpy(sys_pwr_up, p->cmdf);
        msg_arg.reply(STS_OK, sts);
        msg_arg.close_write(sts);
    }
    break;

    case TC_SET_USER_P: //set user_pwr_up (old tcif command)
    {
        TC_SET_CMDF_T* p = (TC_SET_CMDF_T*)(((DSP_MSG*)read_header)->data);
        strcpy(user_pwr_up, p->cmdf);
        printf("Set user_pwr_up to : %s\n", user_pwr_up);
        msg_arg.reply(STS_OK, sts);
        msg_arg.close_write(sts);
    }
    break;

    case TC_INQ_DEBUG: {
        TC_R_INQ_DEBUG_T debug_t_obj, *debug_t;
        debug_t = &debug_t_obj;

        msg_arg.close_read(sts);

        // Fill TC_R_INQ_DEBUG_T struct and send back
        debug_t->debug_session = NO;
        debug_t->debug_id      = 0;

        debug_t->tell_dbg_of_reboot = NO;
        if (debug_t->debug_session)
        {
            char* tp_name = (char*)evx_get_active_cad_tp();
            if (strlen(tp_name) > MAX_PATH_LEN)
                tp_name[MAX_PATH_LEN] = '\0';
            strcpy(debug_t->debug_tp, tp_name);
            debug_t->len = walign(strlen(debug_t->debug_tp) + 1);
        }
        else
            debug_t->len = 0;
        sts.clear();
        msg_arg.reply(STS_OK, sts);
        if (!sts.ok())
            printf("Error replying to TC_INQ_DEBUG command: %s\n", sts.msg());
        sts.clear();
        msg_arg.write_data(debug_t, (sizeof(TC_R_INQ_DEBUG_HDR) + debug_t->len), sts);
        msg_arg.close_write(sts);
    }
    break;

    case TC_INQ_TC_STATUS: {
        TC_R_INQ_TC_STS_T tc_sts_obj, *tc_sts;
        tc_sts = &tc_sts_obj;

        msg_arg.close_read(sts);

        // Fill the TC_R_INQ_TC_STS_T struct and send it back
        tc_sts->tc_on           = 1;                // Always on
        tc_sts->tc_alive        = 1;                // Always alive
        tc_sts->tc_running      = envision_running; // Is tc running?
        tc_sts->enable_timeouts = 0;                // N/A
        tc_sts->dbus_timeout    = 0;                // N/A
        tc_sts->tc_timeout      = 0;                // N/A
        tc_sts->locked          = 0;                // Never locked

        // Is debugger up and running?
        tc_sts->debug_session = 0;

        sts.clear();
        msg_arg.reply(STS_OK, sts);
        if (!sts.ok())
            printf("Error replying to TC_INQ_TC_STATUS command: %s\n", sts.msg());
        sts.clear();
        msg_arg.write_data(tc_sts, (sizeof(TC_R_INQ_TC_STS_T)), sts);
        msg_arg.close_write(sts);
    }
    break;

    case TC_INQ_DIGITAL_BASELINE: {
        msg_arg.close_read(sts);
        sts.clear();
        msg_arg.reply(STS_OK, sts);

        int dig_baseline = (int)vx_baseline;
        msg_arg.write(&dig_baseline, sizeof(dig_baseline), sts);
        msg_arg.close_write(sts);
    }
    break;

    case CMD_DEBUG_MSGS: {
        boolean debug_msg_cmd_req;

        msg_arg.read_data(&debug_msg_cmd_req, sizeof(boolean), sts, YES);
        if (!sts.ok())
            fprintf(stderr, "Error reading CMD_DEBUG_MSG flag : %s\n", sts.msg());
        sts.clear();
        msg_arg.close_read(sts);

        // Turn debug messages on or off for evtc
        if (debug_msg_cmd_req)
        {
            debug_msg     = TRUE;
            divert_to_std = TRUE;
        }
        else
        {
            debug_msg     = FALSE;
            divert_to_std = FALSE;
        }

        sts.clear();
        msg_arg.reply(STS_OK, sts);
        if (!sts.ok())
            printf("Error replying to CMD_DEBUG_MSGS command: %s\n", sts.msg());
        sts.clear();
        msg_arg.close_write(sts);
    }
    break;

    case CMD_DEBUG: {
        boolean debug_cmd_req;

        msg_arg.read_data(&debug_cmd_req, sizeof(boolean), sts, YES);
        if (!sts.ok())
            fprintf(stderr, "Error reading CMD_DEBUG flag : %s\n", sts.msg());
        sts.clear();
        msg_arg.close_read(sts);

        // Turn debugging on or off for evtc
        if (debug_cmd_req)
        {
            debug_g       = TRUE;
            divert_to_std = TRUE;
        }
        else
        {
            debug_g       = FALSE;
            divert_to_std = FALSE;
        }

        sts.clear();
        msg_arg.reply(STS_OK, sts);
        if (!sts.ok())
            printf("Error replying to CMD_DEBUG command: %s\n", sts.msg());
        sts.clear();
        msg_arg.close_write(sts);
    }
    break;

    case TC_HALT: {

        cntrl_q_sts_val        = INTP_HALT;
        extm_global_abort_flag = INTP_HALT;
    }
    break;

    default: {
        ev_set_msgin(&msg_arg);
        ibuf = *(DSP_MSG*)read_header;

        // We didn't match any TCIF type commands, so try the TC to see if
        // any of those match.
        if (dbus_disp(&ibuf) == false)
        {
            tr_error_handler(CONTINUE, CADENCE, TR, "EVX_UNEXPECTED_COMMAND",
                             0, __FILE__, __LINE__, dsp_cmd_text(read_header->cmd), read_header->cmd);
            rval = FALSE;
        }
    }
    break;
    }

    return rval;
}

extern bool ghostExecShmoo(BaseSymbol* flownode, UNO_Shmoo* shmoo, ShmooPoints points);

namespace {
    // Exception safe code used in doExecuteShmooTestGroup below
    struct CleanupShmooExec
    {
        CleanupShmooExec()
            : savedActiveFlowNode(NULL)
        {
            // save active flownode if not at a breakpoint & contains test object
            if (evR_nest_level == 1 && evR_debugger_nest_level == 1)
            {
                SharedMemory::lock shmLock;
                EVO_FlowNode*      activeFN = EV_CURTP->GetActiveEVOFlowNode();
                if (activeFN)
                {
                    BaseSymbol* fnExecObj = activeFN->GetExecuteObj();
                    if (fnExecObj && EVT_OBJ_IS_TEST(fnExecObj))
                        savedActiveFlowNode = activeFN;
                }
            }
        }
        ~CleanupShmooExec()
        {
            // restore active flownode and its context to what was there prior to this execution
            if (evR_nest_level == 1 && evR_debugger_nest_level == 1 && savedActiveFlowNode)
            {
                SharedMemory::lock shmLock;
                EVO_FlowNode*      activeFN = EV_CURTP->GetActiveEVOFlowNode();
                if (activeFN != savedActiveFlowNode)
                {
                    EV_CURTP->SetActiveEVOFlowNode(savedActiveFlowNode);
                    savedActiveFlowNode->ExecSpec();
                    BaseSymbol* fnExecObj = savedActiveFlowNode->GetExecuteObj();
                    ((EVO_Test*)fnExecObj)->ExecMasks();
                }
            }
        }
        EVO_FlowNode* savedActiveFlowNode;
    };

    struct SetEndOfTestAndReadyWhenDone
    {
        ~SetEndOfTestAndReadyWhenDone()
        {
            EV_CURTP->Notify(EV_END_OF_TEST, 0);
            EV_CURTP->NotifyState(EV_TP_READY);
        }
    };
}

// this is copied from EV_GhostDispatch() to execute a TestGroup for the shmoo
bool doExecuteShmooTestGroup(UNO_Shmoo* shmoo, const ShmooPoints& points)
{
    EVO_SharedFlowNode* testGrp  = (shmoo ? shmoo->GetTestGroup() : 0);
    EVO_FlowNode*       flownode = (testGrp ? testGrp->GetFirstFlowNode() : 0);
    if (!flownode)
        return false;

    onExceptionCallback = HandleException;

    if (evR_nest_level <= 1 && evR_debugger_nest_level <= 1)
    {
        OutputToPH = FALSE; // treat as executing from a tool
    }

    CleanupShmooExec cleanup;

    bool ret = false;
    try
    {
        ret = ghostExecShmoo(flownode, shmoo, points);
    }
    catch (std::exception& exception)
    {
        HandleException(&exception);
        // Rethrow for CharTool, allows MarginShmooExecute.cpp to notify
        // char tool if an error occurred
        throw;
    }
    catch (...)
    {
        HandleException(0);
        // Rethrow for CharTool
        throw;
    }

    return ret;
}

// For the entry points that support instancing APIs, param4 will designate whether the entry point should 
// be run with the instancing APIs enabled. The APIs will only be enabled if the call to the entry point
// API came from miuserver.
namespace {
void updateinstanceExecutionFlag(msgstruct localmsg)
{
    if (localmsg.param4 != 0 && tr_sp && tr_sp->isInstanced())
        tr_sp->instanceExecution = true;  // this command came from miuserver through one of the XXXXInstanced() uxi APIs
    else
        tr_sp->instanceExecution = false; // this command came from a legacy API or we aren't in instancing mode or uxi is connected to an instance
}
}

// TODO: Check each action for exception safety. Pay special attention to the
// actions which execute user code. Exceptions could cause issues with keeping
// the system in sync, especially while at a breakpoint. See SPR187672
int EV_GhostDispatch(IPC_MSG& msg_arg)
{
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - start");
    onExceptionCallback = HandleException;

    int rval = 0;

    int dst = msg_arg.rhdr()->dest;


    msgstruct localmsg;

    STS     sts;
    boolean syncronous = FALSE;

    sts.clear();
    msg_arg.read_data(&localmsg, sizeof(localmsg), sts);
    EV_ASSERT1(sts.ok() == TRUE, "Error in read_data: %s", sts.msg());

    sts.clear();
    msg_arg.read_data(&syncronous, sizeof(syncronous), sts);
    EV_ASSERT1(sts.ok() == TRUE, "Error in read_data: %s", sts.msg());

    //process the EXEC_DIE command before anything else, before any code that may require shared memory or semaphore
    if (localmsg.mtype == EXEC_DIE)
    {
        pr(P_LOG, "Execution thread received EXEC_DIE, throw exception!\n");
        //throw an thread cancel exception, let the upper level catch it exit,
        throw LTXC::Exception::ResetExecution();
        //return 0; //early return, this should not matter because 'throw' won't return
    }
    else if (envision_cleanedup)
    {
        //if session has cleaned up, after EXEC_DIE command for the next session, the
        //first command it receives should be EXEC_PROGRAM_LOAD)
        pr(P_LOG, "Error: unexpected command (%s)%d (shift: %d) received when session is over!\n",
           EV_Name_ev_action((ev_action)(localmsg.mtype)), localmsg.mtype, (int)localmsg.mtype - (int)EXEC_PROGRAM_LOAD);
    }
    else if (envision_cleanedup)
    {
        //if session has cleaned up, after EXEC_DIE command for the next session, the
        //first command it receives should be EXEC_PROGRAM_LOAD)
        pr(P_LOG, "Error: unexpected command (%s)%d received when session is over!\n",
           EV_Name_ev_action((ev_action)(localmsg.mtype)), localmsg.mtype);
    }

    TR_DEBUG1(GHOST, BIT_1, FALSE,
              "Got an envision job, syncronous = %d",
              syncronous);

    //always log the command to help debug (during runtime we don't expect to get many commands)
    pr(P_LOG, "evtc ev_GhostDispatch got command (%s)%d(shift: %d), synchronous is %s.\n",
       EV_Name_ev_action((ev_action)(localmsg.mtype)), localmsg.mtype, (int)localmsg.mtype - (int)EXEC_PROGRAM_LOAD, syncronous ? "TRUE" : "FALSE");

    //ev_GhostStack ghost_stack(localmsg, evR_nest_level, tr_sp->reset_flag, foreman, __FILE__,__LINE__);

    TIMESTAMP_MASTER("EV_ExecServer: Received Message");
    sender_id  = localmsg.sender_id;
    command_id = localmsg.command_id;

    if ((evR_nest_level <= 1) && (evR_debugger_nest_level <= 1))
    {
        if (sender_id > 1)
            OutputToPH = TRUE;
        // tool's send_id is always 1
        else
            OutputToPH = FALSE;
        TR_DEBUG2(GHOST, BIT_0, 0,
                  "level <= 1 OutputToPH = %d, sender_id = %d\n",
                  OutputToPH, sender_id);
    }

    TR_DEBUG2(GHOST, BIT_0, 0,
              "OutputToPH = %d, sender_id = %d\n",
              OutputToPH, sender_id);

    TIMESTAMP("EV_ExecServer: Signal handling");

    TR_DEBUG1(GHOST, BIT_0, 0,
              "\tGOT A MESSAGE... level = %d\n", (int)evR_nest_level);

    TR_DEBUG0(GHOST, BIT_1, FALSE, "Got a GhostDispatch");
    // Save the current active flow so it can be restored
    // This is only done at nest level 1, i.e. not at break points, etc. and only if
    // the flownode contains a test object.
    EVO_FlowNode* savedActiveFlowNode = NULL;
    if (evR_nest_level == 1 && evR_debugger_nest_level == 1)
    {
        SharedMemory::lock shmLock;
        EVO_FlowNode*      activeFN = EV_CURTP->GetActiveEVOFlowNode();
        if (activeFN != NULL)
        {
            BaseSymbol* fnExecObj = activeFN->GetExecuteObj();
            if (fnExecObj != NULL && EVT_OBJ_IS_TEST(fnExecObj))
                savedActiveFlowNode = activeFN;
        }
    }

    //Important: this scope is put here intentionally to make evtc release the TPA semaphore
    //before reply to the coming command, otherwise the tpa sempahore destructor will get called
    //when this function returns, which the client (e.g. envif) may have got the reply already
    //and removed tpa semaphore
    try
    {

        //the destructor of this object will be fired at the end of this function, tpa
        //semaphore (hence tpa process) needs to exist for this to work. // Nope, removed in SPR159972
        // acquire TPA semaphore
        TIMESTAMP("EV_ExecServer: Acquire TPA semaphore");
        ev_RunTime.SetLastPatSetup((EVO_PatSetup*)NULL, true);
        // Insure waveform loading happens
        // start of test program

        sts.clear();


        // SPR 162503
        stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - processing msg");

        switch (localmsg.mtype)
        {
        case EXEC_PLOT_RESTORE: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_PLOT_RESTORE");

            Region_Timer rt("Ev_exec: EXEC_PLOT_RESTORE", __FILE__,
                            __LINE__, 0);
            SharedMemory::lock shmLock;
            TIMESTAMP("EV_ExecServer:EXEC_PLOT_RESTORE - "
                      "Acquire TPA/SHM semaphore & init timers");
            TR_DEBUG0(GHOST, BIT_1, 0,
                      " Message type = EXEC_PLOT_RESTORE");
            UNO_Shmoo::RestoreLastSinglePoint();
        }
        break;

        case EXEC_PRELOAD:
        case EXEC_OBJECT: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_PRELOAD or EXEC_OBJECT");

            // if AutoProfiler is in WholeProgram mode and enable statistics is on
            // then loop the runs for the Sample Size that was requested
            int numLoops = 1;
            if (EV_CURTP->get_profiler_mode() == EVX_PROFILER_PROGRAM && EV_CURTP->get_profiler_enable_statistics())
            {
                // make sure we are executing the whole program
                // e.g. don't want to loop if someone pressed execute in TestTool
                BaseSymbol* symbol = (BaseSymbol*)localmsg.data.dref();
                if (symbol == EV_CURTP->GetActiveNewFlow())
                    numLoops = EV_CURTP->get_profiler_sample_size();
            }
            ProfilerControl::PUTControl::setup();

            struct ResetPUT
            {
                ~ResetPUT()
                {
                    ProfilerControl::PUTControl::reset();
                }
            } resetter;

            EVX_MSG msg_local(getEvExecDev(EV_CURTP->GetHead() + 1));
            if (numLoops > 1)
            {
                SharedMemory::lock shmLock;
                mtp_run_start(msg_local, 0);
            }

            for (int runs = 0; runs < numLoops; runs++)
            {
                updateinstanceExecutionFlag(localmsg); // update instanceExecution flag before executing the object and incrementing the run numbers
                {
                    // New global run number for FlowNodes to use like a transaction count
                    SharedMemory::lock shmLock;
                    EV_CURTP->IncrementRunNumber();
                }
                ghostExecutionOfObject(localmsg);
            }
            if (numLoops > 1)
            {
                SharedMemory::lock shmLock;
                mtp_run_done(msg_local);
            }
            {
                static bool firstRun = true;
                if (firstRun)
                {
                    stgcore::Licensing::CheckAndWarnAboutExpiringLicenses();
                    firstRun = false;
                }
            }
        }
        break;
        case EXEC_BREAK_DEBUG: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_BREAK_DEBUG");

            Region_Timer       rt("Ev_exec: EXEC_BREAK_DEBUG", __FILE__,
                            __LINE__, 0);
            SharedMemory::lock shmLock;
            TR_DEBUG0(GHOST, BIT_1, 0,
                      " Message type = EXEC_BREAK_DEBUG");
            // enter command line debugger
            {
                rval = 1; // force and exit from the server loop
                // continue from break
            }
        }
        break;
        case EXEC_CONTINUE_NEXT:
            // stop on the next UBlock Breakpoint
            UUT_Block::stopOnNextBreakpoint = true;
            // Continue on to the EXEC_CONTINUE case. The omission of break is deliberate
        case EXEC_CONTINUE: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_CONTINUE");

            Region_Timer rt("Ev_exec: EXEC_CONTINUE", __FILE__,
                            __LINE__, 0);
            SharedMemory::lock shmLock;
            TR_DEBUG0(GHOST, BIT_1, 0,
                      " Message type = EXEC_CONTINUE");

            //also update new proggram state, from breakpoint to running
            //this is for the envision tools to update display in case it continues from envision
            //breakpoint and next hit a cadence breakpoint, their state should be updated.

            if (EV_CURTP->GetState() != EV_TP_READY)
            {
                EV_CURTP->SetState(EV_TP_RUNNING);
                EV_CURTP->Notify(EV_TP_NT_SHOW_STATE, 0, 0);
            }
            rval = 1; // force an exit from the server loop
        }
        break;
        case EXEC_RESET:
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_RESET"); //SPR163953

            TR_DEBUG2(GHOST, BIT_1, 0,
                      " Message type = EXEC_RESET tr_sp->reset_flag = %d(%d)",
                      tr_sp->reset_flag, EVs_RUN_MODE);
            // WARNING: It is advised to not put any reset actions
            // in this place. The recursive breakpoint system
            // requires that the tr_sp -> reset_flag flag not be
            // changed until after the breakpoint nesting has been
            // flushed. Any reset actions will be processed in the
            // FinishReset () function defined above. Normally, any
            // reset type actions should be put there. .MED.


            //note: in the new process model, the execution thread will get this command only if hit
            //a breakpoint or cadence fault and user does reset, the command is sent from the main thread,
            //it should check tr_sp->reset_flag, if it is not EVs_RUN_MODE, it should break out of this
            //server loop
            if (tr_sp->reset_flag != EVs_RUN_MODE)
            {
                rval = 1; //force exit from the server loop (FinishReset will be done later)
                          //otherwise don't do anything
            }

            break;
        case EXEC_HW_RESET: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_HW_RESET");

            SharedMemory::lock    shmLock;
            ev_RTLS_sys_resources reset_data = (ev_RTLS_sys_resources)localmsg.param1;
            exec_hw_reset(reset_data);
            //notify optool
            EV_CURTP->EVXStateNotification(EVX_PROGRAM_READY, "reset complete");
        }
        break;
        case EXEC_DELETE_TPO:
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_DELETE_TPO");

            TR_DEBUG0(GHOST, BIT_1, 0,
                      " Message type = EXEC_DELETE_TPO");
            // send a delete test context to the TPA
            {
                Region_Timer rt("Ev_exec: EXEC_DELETE_TPO", __FILE__,
                                __LINE__, 0);

                SharedMemory::lock shmLock;

                int bit = 1;
                for (int tpa = 0; tpa < ev_max_tpa; tpa++, bit <<= 1)
                    if (tr_sp->s_tpa & bit)
                        evReleaseProgName(tpa);

                //generate SUBLOT and LOT summary, close dlog files
                dlog_unload_event();

                //note: now EvTC is a tester process, we don't cleanup it on program unload
                evm_FundementalMid::DoAction(evm_FundementalMid::Mid_ProgramUnLoad, IamEIMProc);
                evm_FundementalMid::DoAction(evm_FundementalMid::Mid_ProcessEnd, IamEIMProc);

                TR_DEBUG0(GHOST, BIT_1, 0,
                          "  Ghost Deleted the TPA test context. ");

                TR_DEBUG0(GHOST, BIT_10, FALSE,
                          "EvTC execution thread Going Now .... ghost_cleanup() is called");
                tr_sp->change_keys[EVg_GHOST_ONLINE] = FALSE;

                //save the last Gghost_pid_index
                Last_Gghost_pid_index = tr_sp->Gghost_pid_index;

                //cleanup envision stuff and terminate the execution thread,

                //close all the opened evso files to prepare for the next session, this will increase
                //load time for the next program
                UnitTestInfo::closeAllLibs(); // closing all UnitTest Dynamic-linked

                // Declaration is in /vobs/ltx_mtp/mtplib/evxLDLibPath.cxx
                void resetENVDebugLibrary(void);
                resetENVDebugLibrary();

                //note: We can not terminate the execution thread until all other session processes
                //are terminated (i.e. should be just before envif terminate)

                ghost_cleanup(); //this will do whatever the old Ev_exec do when exit, but now it's per session

                //save the tr_sp->reset_flag before detach the shared memory segments            //saved_reset_flag = tr_sp->reset_flag;

                //declare envision has already cleaned up so if later the whole process
                //terminate, ghost_cleanup knows not to clean up again
                envision_cleanedup = TRUE;

                //close the execution thread output
                close_exec_output();

                EV_DlogBase::unloadProgram();
            }
            break;

        case EXEC_QDIAG:
            // Quick diagnostic
            {
            }
            break;
        case EXEC_HWDRIVER:
            // pattern edit HW driver
            {
                stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_HWDRIVER");

                Region_Timer rt("Ev_exec: EXEC_HWDRIVER", __FILE__,
                                __LINE__, 0);
                TR_DEBUG0(GHOST, BIT_1, 0,
                          " Message type = EXEC_HWDRIVER");
            }
            break;
        case EXEC_HWTOOL:
            // Hardware Tool
            {
                stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_HWTOOL");

                SharedMemory::lock shmLock;
                BaseSymbol*        symbol = (BaseSymbol*)localmsg.data.dref();
                if (symbol != NULL)
                {
                    if (EV_CURTP->IsUserTypeProgram()) // normal test program loaded
                        evGetTester();
                    else
                    { // diagnostic program loaded, set the TPA context to suit the selected test head
                        int error    = 0;
                        ev_InContext = TRUE;
                    }
                    if (TestForChange())
                    {
                        struct SaveRestoreActiveSitesData
                        {
                            SaveRestoreActiveSitesData()
                            {
                                if ((evR_nest_level > 1) || (evR_debugger_nest_level > 1))
                                {
                                    old_active_sites = EV_CURTP->GetActiveSites();
                                    set_active_sites(EV_CURTP->GetDisplayableSite());
                                }
                            }
                            ~SaveRestoreActiveSitesData()
                            {
                                if ((evR_nest_level > 1) || (evR_debugger_nest_level > 1))
                                    set_active_sites(old_active_sites);
                            }
                        };
                        SaveRestoreActiveSitesData saveRestoreActiveSitesData;
                        UTL_ExecuteHardwareTool(symbol->GetFullName());
                    }
                    evReleaseTester(FALSE);
                }
            }
            break;
        case EXEC_UNISON_IDE: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_UNISON_IDE");

            Region_Timer rt("Ev_exec: EXEC_UNISON_IDE", __FILE__, __LINE__, 0);
            TR_DEBUG0(GHOST, BIT_17, 0, "Message type = EXEC_UNISON_IDE");
            SharedMemory::lock shmLock;
            UTL_IDEData*       data = (UTL_IDEData*)localmsg.data.dref();
            if (data != NULL)
            {
                TR_DEBUG1(GHOST, BIT_17, 0, "EXEC_UNISON_IDE data = %lx", data); // 32_to_64_porting
                data->Execute();
            }
            TR_DEBUG0(GHOST, BIT_17, 0, "Message type = EXEC_UNISON_IDE done.");
        }
        break;
        case EXEC_GDTTOOL: // GDT Tool execution
        {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_GDTTOOL");

            Region_Timer rt("Ev_exec: EXEC_GDTOOL", __FILE__, __LINE__, 0);
            TR_DEBUG0(GHOST, BIT_1, 0, "Message type = EXEC_GDTOOL");
            SharedMemory::lock shmLock;
            BaseSymbol*        symbol = (BaseSymbol*)localmsg.data.dref();
            if (symbol != NULL)
            {
                if (EV_CURTP->IsUserTypeProgram()) // normal test program loaded
                    evGetTester();
                else
                { // diagnostic program loaded, set the TPA context to suit the selected test head
                    int error    = 0;
                    ev_InContext = TRUE;
                }
                TR_DEBUG1(GHOST, BIT_1, 0, "Executing = %s", symbol->Id());
                if (TestForChange())
                {
                    (void)symbol->Execute();
                }
                evReleaseTester(FALSE);
            }
        }
        break;
        case EXEC_FLOWNODE:
            // FlowNode executive
            {
                stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_FLOWNODE");

                int test_head = EV_CURTP->GetHead() + 1;

                EVX_MSG msg_inner(getEvExecDev(test_head));

                SharedMemory::lock shmLock;

                mtp_run_start(msg_inner, 0);

                Region_Timer rt("Ev_exec: EXEC_FLOWNODE", __FILE__,
                                __LINE__, 0);
                TR_DEBUG0(GHOST, BIT_1, 0,
                          " Message type = EXEC_FLOWNODE");

                EV_ASSERT0(FALSE, "exec of old FlowNode called in ev_exec");
                mtp_run_done(msg_inner);
            }
            break;
        case EXEC_PARAM_CHECK: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_PARAM_CHECK");

            SharedMemory::lock shmLock;

            if (EV_CURTP->TestChangeFlags(EVG_FLOW_FIRST_EXEC))
            {
                const char* errMsg = "Parameter Check cannot be executed before first program execution.";
                // resolve hasn't happened yet, we cannot param check
                tr_error_handler(ERR_ADVISORY, LOAD_CONFIG, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errMsg);
                break;
            }
            int test_head = EV_CURTP->GetHead() + 1;

            EVX_MSG msg_inner(getEvExecDev(test_head));

            mtp_run_start(msg_inner, 0);

            Region_Timer rt("Ev_exec: EXEC_PARAM_CHECK", __FILE__,
                            __LINE__, 0);
            TR_DEBUG0(GHOST, BIT_1, 0,
                      " Message type = EXEC_PARAM_CHECK");
            EVO_FlowNode* fn = (EVO_FlowNode*)localmsg.data.dref();
            EV_ASSERT0((fn != NULL),
                       "NULL FlowNode pointer passed to EXEC_PARAM_CHECK in ev_exec");

            EVO_TestContext test_context(fn, (int)localmsg.param1,
                                         (evm_BaseTestMethod::TMFunction)localmsg.param2);
            fn->ParamCheckRun();
            // Tell FlowNode to do param check
            BaseSymbol* symbol = fn->GetExecuteObj();
            if (symbol != NULL)
            {
                symbol->Notify(symbol->GetType(),
                               EV_CURTP->GetProgNumber());
            }
            mtp_run_done(msg_inner);
        }
        break;
        case EXEC_OUTPUT_CHANGE: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_OUTPUT_CHANGE");

            Region_Timer rt("Ev_exec: EXEC_OUTPUT_CHANGE",
                            __FILE__, __LINE__, 0);
            SharedMemory::lock shmLock;
            ev_add_output();
        }
        break;
        case EXEC_DLMID_CHANGE: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_DLMID_CHANGE");

            Region_Timer rt("Ev_exec: EXEC_DLMID_CHANGE", __FILE__,
                            __LINE__, 0);
            SharedMemory::lock shmLock;
            ev_connect_dlmid();
        }
        break;
        case EXEC_REMOVE_DATALOG: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_REMOVE_DATALOG");

            Region_Timer rt("Ev_exec: EXEC_REMOVE_DATALOG", __FILE__,
                            __LINE__, 0);
            SharedMemory::lock shmLock;
            ev_remove_datalog(localmsg.param1);
        }
        break;
        case EXEC_PROGRAM_LOAD: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_PROGRAM_LOAD");

            Region_Timer                rt("Ev_exec: EXEC_PROGRAM_LOAD", __FILE__,
                            __LINE__, 0);
            AssureToTellClientsLoadDone final;

            int     test_head = EV_CURTP->GetHead() + 1;
            EVX_MSG msg_inner(getEvExecDev(test_head));

            SharedMemory::lock shmLock;

            ev_RunTime.Zap(TRUE); // Initialize the RunTime object at program load.

            int power_status = 1;
            mtp_run_start(msg_inner, &power_status);


            NumLoadedAdapterboards = TR_GetNumOfNames(EV_LOADBOARD);

            int bit = 1;
            for (int tpa = 0; tpa < ev_max_tpa; tpa++, bit <<= 1)
                if (tr_sp->s_tpa & bit)
                    evRegisterProgName(tpa);
            EV_CURTP->SetChangeFlags(EVG_FLOW_FIRST_EXEC); /* tells flow to pre-load patterns when executed */
            evGetTester();

            //Initialize the delay manager
            UTLEnableAnonymousSystemDelays();

            GdtLoadActions((int)localmsg.mtype); // gdts perform on load actions 114293

            // if (dignostic program under new architecture)
            if (EV_CURTP->IsDiagProg() == UDSBoardUser || EV_CURTP->IsDiagProg() == UDSEngDev)
            { // if the diag adapter board has not yet been created, create it.
                if (TR_FindSymbol(diagAdapterBoardName) == NULL)
                    UTLDiagAdapterBoardAutogen(); // auto-generate adapterboard and pin groups for diagnostics.
                UTLLoadUDSTasks();
            }

            // diana, SPR149843 - moved this code into a function so I can call it from a unit test
            doExecuteProgramLoad();
            EV_CURTP->GlobalUpdate(EV_GLOBAL_REFRESH, EV_NEW_FLOW); // refresh tools
            evReleaseTester(TRUE, EXEC_PROGRAM_LOAD);
            TIMESTAMP("EV_ExecServer:EXEC_PROGRAM_LOAD - evReleaseTester()");
            // Initial creation of pattern objects from pattern map is deferred here to
            // take into account user changes to pattern map expressions via on-load flow.
            EV_CURTP->SetNextSerial(-1); /* Make next serial match selected sites */
            EV_CURTP->NotifyState(EV_TP_READY);
            mtp_run_done(msg_inner);

            stgcore::Licensing::CheckAndWarnAboutExpiringLicenses();
            ev_program_load_event(false, true, false);

            // set tr_sp such that OnLoadFlow has executed
            // tell clients program load done.
            // handled by popper for exception support:  TellClientsLoadDone().

            if (power_status == 0) // During the program load it was found that the DUT power is OFF
                tr_sp->DutPowerDuringProgramLoad = FALSE;
        }
        break;

        case EXEC_START_OF_WAFER: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_START_OF_WAFER");

            Region_Timer rt("Ev_exec: EXEC_START_OF_WAFER",
                            __FILE__, __LINE__, 0);

            SharedMemory::lock shmLock;
            updateinstanceExecutionFlag(localmsg);

            EVX_MSG msg_local(getEvExecDev(EV_CURTP->GetHead() + 1));

            BaseSharedString* wafer_id = (BaseSharedString*)localmsg.data.dref();
            if (wafer_id != NULL)
            {
                EV_CURTP->SetWaferId(wafer_id->GetString());
                EV_CURTP->SetNextWaferId(wafer_id->GetString());
            }
            delete wafer_id;

            ev_start_of_wafer_event();
        }
        break;
        case EXEC_END_OF_WAFER: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_END_OF_WAFER");

            Region_Timer rt("Ev_exec: EXEC_END_OF_WAFER", __FILE__,
                            __LINE__, 0);

            SharedMemory::lock shmLock;

            updateinstanceExecutionFlag(localmsg);
            EVX_MSG msg_local(getEvExecDev(EV_CURTP->GetHead() + 1));

            EV_CURTP->EndOfWafer();
            EVO_WaferDescriptor* WaferDes = (EVO_WaferDescriptor*)EV_CURTP->GetActiveWaferMap();
            if (WaferDes != NULL)
            {
                if (get_execfp(IO_WMAP) != NULL)
                    UTLDatalogMethod::DoCollection("EndOfWafer"); // SPR142005
            }

            // Automatic Sublot Summary has to come AFTER EndOfWafer dlog
            // event for STDF datalog records to be in the proper order...

            // First set the summary switches...
            EV_CURTP->SetClearFinal(FALSE);  // Don't clear lot counters...
            EV_CURTP->SetUpdateFinal(TRUE);  // ...add Sublot totals to Lot counts...
            EV_CURTP->SetClearPartial(TRUE); // ...and clear Sublot counts.


            // Set flag so Summary dlog event will close the dlog file if the file frequency
            // is set to one file per wafer...
            UTLDatalogMethod::SetEndOfWaferFlag(true);

            // Now generate the actual summary...
            ev_summary_event(EV_OUTPUT_PARTIAL, false);

            // get ready for next wafer...
            EV_CURTP->IncrementNextWaferId();
            UTLDatalogMethod::SetEndOfWaferFlag(false);
            ev_set_end_of_wafer_event_flag(false);


            EV_CURTP->EVXStateNotification(EVX_PROGRAM_WAFER_END, "End Of Wafer Complete");
            SendProductionNotifyEvent(ProductionNotifyEvent::WaferEnded);
        }
        break;
        case EXEC_START_OF_LOT: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_START_OF_LOT");

            Region_Timer rt("Ev_exec: EXEC_START_OF_LOT", __FILE__, __LINE__, 0);


            SharedMemory::lock shmLock;

            updateinstanceExecutionFlag(localmsg);
            EVX_MSG msg_local(getEvExecDev(EV_CURTP->GetHead() + 1));
            mtp_run_start(msg_local, 0);

            BaseSharedString* lot_id = (BaseSharedString*)localmsg.data.dref();
            if (lot_id != NULL)
            {
                EV_CURTP->SetLotId(lot_id->GetString());
                EV_CURTP->SetNextLotId(lot_id->GetString());
            }
            delete lot_id;

            EV_CURTP->StartOfLot();
            EV_CURTP->UpdateLotId(); // use NextWaferId as WaferId.
            ev_update_start_of_lot(true);

            mtp_run_done(msg_local);
            EV_CURTP->EVXStateNotification(EVX_PROGRAM_LOT_START, "Start Of Lot Complete");
        }
        break;
        case EXEC_END_OF_LOT: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_END_OF_LOT"); //SPR163953

            Region_Timer       rt("Ev_exec: EXEC_END_OF_LOT", __FILE__, __LINE__, 0);
            SharedMemory::lock shmLock;

            updateinstanceExecutionFlag(localmsg);
            EVX_MSG msg_local(getEvExecDev(EV_CURTP->GetHead() + 1));
            mtp_run_start(msg_local, 0);

            EV_CURTP->EndOfLot();

            // Now generate the final lot summary if requested... Should we always do this?
            if ((boolean)localmsg.param1 == TRUE) // check for do_final_summary option
            {
                // First set the summary switches...
                EV_CURTP->SetClearFinal(TRUE);   // ...clear lot counters
                EV_CURTP->SetUpdateFinal(TRUE);  // ...add Sublot totals to Lot counts
                EV_CURTP->SetClearPartial(TRUE); // ...and clear Sublot counts
                ev_summary_event(EV_OUTPUT_FINAL, false);
            }

            // get ready for next lot...

            mtp_run_done(msg_local);
            EV_CURTP->EVXStateNotification(EVX_PROGRAM_LOT_END, "End Of Lot Complete");
            SendProductionNotifyEvent(ProductionNotifyEvent::LotEnded);
        }
        break;
        case EXEC_SUMMARY: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_SUMMARY");

            Region_Timer rt("Ev_exec: EXEC_SUMMARY", __FILE__,
                            __LINE__, 0);
            SharedMemory::lock shmLock;
            updateinstanceExecutionFlag(localmsg);
            EV_CURTP->ResetQACounters(); // reset ILQA for summary

            UTL_LimitTable* limitTable = static_cast<UTL_LimitTable*>(EV_CURTP->GetActiveLimitTable());
            if (limitTable)
                limitTable->ResetCounter();
            try
            {
                ev_summary_event((ev_summary_param1)(localmsg.param1), false);
            }
            catch (...)
            {
                // Send the StateNotifcation even if an exception was thrown.
                EV_CURTP->EVXStateNotification(EVX_SUMMARY_COMPLETE, "Summary Event Complete");
                SendProductionNotifyEvent(ProductionNotifyEvent::SummaryEnded);
                throw;
            }

            EV_CURTP->EVXStateNotification(EVX_SUMMARY_COMPLETE, "Summary Event Complete");
            SendProductionNotifyEvent(ProductionNotifyEvent::SummaryEnded);
        }
        break;
        case EXEC_RECAPTURE_RTLS: {
        }
        break;
        case EXEC_RECALIBRATION: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_RECALIBRATION");

            Region_Timer rt("Ev_exec: EXEC_RECALIBRATION", __FILE__,
                            __LINE__, 0);
            SharedMemory::lock shmLock;
            if (evR_debugger_nest_level == 1)
            {
                if ((evR_nest_level == 1)
                    && (!EVO_TestProgData::GetTestProgData()->StandardCalOnly()))
                {

                    if (((tr_sp->hwp_to_hw)
                         || (TR_DEBUG(TIMING_CAL, BIT_31, FALSE)))
                        && (TestForChange()))
                    {
                        EVO_Flow* flow = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();
                        if (flow != NULL)
                        {
                            //call mtp_run_start and then mtp_run_done so the rest of the
                            //system knows it's running
                            int     pwr_sts = PWR_STS_OK;
                            EVX_MSG msg_local(getEvExecDev(EV_CURTP->GetHead() + 1));
                            mtp_run_start(msg_local, &pwr_sts);
                            if (evR_nest_level == 1) // only when not at a breakpoint
                            {
                                EV_CURTP->GetEnabledSites() = EV_CURTP->GetSelectedSites();
                                if (flow != NULL)
                                {
                                    flow->BeforeExec();
                                }
                            }
                            // Moved the Calibration logic to $ms/4gl/class/NewFlow/NewFlowWalk.cxx
                            // under new method RunCalibration().
                            // Let's check for power faults here.
                            check_tester_power_status(pwr_sts);
                            EV_CURTP->BumpDriverCacheVersion();
                            EV_CURTP->BumpLengthCacheVersion();
                            flow->RunCalibration();
                            mtp_run_done(msg_local);
                        }

                        EVO_Calibration::UpdateCompositeCalTables();
                    }
                }
                else if (EVO_TestProgData::GetTestProgData()->StandardCalOnly())
                {
                    tr_error_handler(ERR_ADVISORY, TIMING_CAL, TR, "STANDARD_CAL_ENABLED", 0, __FILE__, __LINE__);
                    EV_CURTP->EVXStateNotification(EVX_PROGRAM_CALIBRATING_DONE, "Calibrating Done");
                }
            }

            EV_CURTP->GlobalUpdate(EV_GLOBAL_REFRESH,
                                   EV_NEW_FLOW);
        }
        break;
        case EXEC_CONFIG_UPDATE:
            // Config Tool hardware update request
            {
                stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_CONFIG_UPDATE");
                //exec_config_update();
            }
            break;
        case STUFF_OUTPUTREF_STRINGS: {
            EV_CURTP->UpdateOutputRefDisplayStrings();
        }
        break;
        case EXEC_DELETE_METHOD_PTR:
            // Delete method in Ev_exec
            {
                stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_DELETE_METHOD_PTR");

                Region_Timer rt("Ev_exec: EXEC_DELETE_METHOD_PTR",
                                __FILE__, __LINE__, 0);
                TR_DEBUG0(GHOST, BIT_1, 0,
                          " Message type = EXEC_DELETE_METHOD_PTR");
                evm_BaseMethod* method_ptr = (evm_BaseMethod*)localmsg.data.dref();
                delete method_ptr;
            }
            break;
        case EXEC_FOREMAN:
            // noop. Functionality figured out at startup now.
            {
                stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_FOREMAN");
            }
            break;
        case EXEC_TEST_FLOW_ENTRYPOINT: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_TEST_FLOW_ENTRYPOIN");

            // This command behaves just like an on_start EXEC_OBJ call, but it
            // only results in the execution of the specified flow entry point event.
            // Since it uses the same code base as a normal program run, (ie. ghost_exec_obj)
            // datalogging and binning are supported. (This is not the case with the
            // EXEC_FLOW_ENTRYPOINT if the program has not already been run once.)
            BaseSymbol* flow = EV_CURTP->GetActiveFlow();

            if (flow == NULL)
                flow = EV_CURTP->GetActiveNewFlow(); // try to extract a NewFlow, if there
                                                     // isn't one, we're no worse off.
            if (flow != NULL)
            {
                updateinstanceExecutionFlag(localmsg);
                ghostExecutionOfObject(localmsg, flow, EXEC_OBJECT, true);
            }
            else
            {
                EV_CURTP->EVXStateNotification(EVX_PROGRAM_READY, ""); // spr 90304
            }
        }
        break;
        case EXEC_FLOW_ENTRYPOINT: {
            //SPR163953
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_FLOW_ENTRYPOINT");

            Region_Timer rt("Ev_exec: EXEC_FLOW_ENTRYPOINT",
                            __FILE__, __LINE__, 0);
            SharedMemory::lock shmLock;
            EVO_Flow*          flow = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();
            if (flow != NULL)
            {
                EV_SharedMemory::AllocDumpStack(false, false);
                int test_head = EV_CURTP->GetHead() + 1;

                try
                {
                    EVX_MSG msg_inner(getEvExecDev(test_head));
                    mtp_run_start(msg_inner, 0);
                    evGetTester();
                    EV_CURTP->GetEnabledSites() = EV_CURTP->GetSelectedSites();
                    EV_CURTP->NotifyState(EV_TP_RUNNING);
                    evo_flow_entry_point epoint = (evo_flow_entry_point)localmsg.param1;
                    TR_DEBUG1(GHOST, BIT_1, 0, "EXEC_FLOW_ENTRYPOINT flow=%d", epoint);
                    updateinstanceExecutionFlag(localmsg);
                    flow->ExecuteEvent(epoint);
                    EV_CURTP->GlobalUpdate(EV_GLOBAL_REFRESH,
                                           flow->GetType());
                    EV_CURTP->Notify(EV_END_OF_TEST, 0); //remove bin.
                    if (DisplayP != NULL)
                        XFlush(DisplayP);
                    if ((evR_nest_level <= 1) && (evR_debugger_nest_level <= 1))
                    {
                        ev_end_test_event(flow->GetName());
                        EV_CURTP->NotifyState(EV_TP_READY);
                    }
                    stgcore::GhostCallbacks::instance().executeEndExecutionCallbacks();
                    
                    // This was requested by TSSI. They need to differentiate between normal
                    // EOT and reset for the purpose of Virtual Test. The simulation needs
                    // to continue running past the end of the test and the customer (AMS)
                    // wants to be able to stop it by pressing the Reset button.
                    // This particular case is when Reset is hit while the program is not running.
                    if (epoint == EVOF_ON_RESET)
                        UTL_ProcessEvent(UTL_RESET_TEST_EVENT);
                    mtp_run_done(msg_inner);
                    EV_SharedMemory::AllocDumpStack(true, false);
                }
                catch (...)
                {
                    // Send the StateNotifcation even if an exception was thrown.
                    EV_CURTP->EVXStateNotification(EVX_PROGRAM_READY, "");
                    stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_FLOW_ENTRYPOINT: throw");
                    throw;
                }
            }
            else
            {
                EV_CURTP->EVXStateNotification(EVX_PROGRAM_READY, ""); // spr 90304
            }
        }
        break;
        case EXEC_FLOW_ENTRYPOINT_WITH_RESET: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_FLOW_ENTRYPOINT_WITH_RESET");

            Region_Timer rt("Ev_exec: EXEC_FLOW_ENTRYPOINT_WITH_RESET",
                            __FILE__, __LINE__, 0);

            // Similar to EXEC_FLOW_ENTRYPOINT added evReleaseTester() for system reset
            SharedMemory::lock shmLock;
            EVO_Flow*          flow = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();
            if (flow != NULL)
            {
                int test_head = EV_CURTP->GetHead() + 1;

                try
                {
                    EVX_MSG msg_inner(getEvExecDev(test_head));
                    mtp_run_start(msg_inner, 0);
                    evGetTester(EXEC_OBJECT);
                    EV_CURTP->GetEnabledSites() = EV_CURTP->GetSelectedSites();
                    EV_CURTP->NotifyState(EV_TP_RUNNING);
                    evo_flow_entry_point epoint = (evo_flow_entry_point)localmsg.param1;
                    TR_DEBUG1(GHOST, BIT_1, 0, "EXEC_FLOW_ENTRYPOINT_WITH_RESET flow=%d", epoint);
                    flow->ExecuteEvent(epoint);
                    EV_CURTP->GlobalUpdate(EV_GLOBAL_REFRESH,
                                           flow->GetType());
                    EV_CURTP->Notify(EV_END_OF_TEST, 0); //remove bin.
                    if (DisplayP != NULL)
                        XFlush(DisplayP);
                    if ((evR_nest_level <= 1) && (evR_debugger_nest_level <= 1))
                    {
                        ev_end_test_event(flow->GetName());
                        EV_CURTP->NotifyState(EV_TP_READY);
                    }
                    evReleaseTester(TRUE, EXEC_OBJECT);
                    mtp_run_done(msg_inner);
                }
                catch (...)
                {
                    // Send the StateNotifcation even if an exception was thrown.
                    EV_CURTP->EVXStateNotification(EVX_PROGRAM_READY, "");
                    stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_FLOW_ENTRYPOINT_WITH_RESET: throw");
                    throw;
                }
            }
            else
            {
                EV_CURTP->EVXStateNotification(EVX_PROGRAM_READY, ""); // spr 90304
            }
        }
        break;
        case EXEC_GENERIC_PATTERN_TRANSLATE: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_GENERIC_PATTERN_TRANSLATE"); //SPR163953

            Region_Timer       rt("Ev_exec: EXEC_GENERIC_PATTERN_TRANSLATE",
                            __FILE__, __LINE__, 0);
            SharedMemory::lock shmLock;
            TR_DEBUG0(GHOST, BIT_1, 0, " Message type = EXEC_GENERIC_PATTERN_TRANSLATE");
            EVO_TIPattern* tipat = (EVO_TIPattern*)localmsg.data.dref();

            if (tipat != NULL)
            {
                int status = tipat->Translate();
            }
        }
        break;
        case EXEC_GENERIC_PATTERN_TRANSLATE_VEC: {
            Region_Timer       rt("Ev_exec: EXEC_GENERIC_PATTERN_TRANSLATE_VEC",
                            __FILE__, __LINE__, 0);
            SharedMemory::lock shmLock;
            TR_DEBUG0(GHOST, BIT_1, 0, " Message type = EXEC_GENERIC_PATTERN_TRANSLATE");
            EVO_TIPattern*      tipat = (EVO_TIPattern*)localmsg.data.dref();
            UTL_TranslationType type  = (UTL_TranslationType)localmsg.param1;
            int                 vec   = localmsg.param2;
            int                 segid = localmsg.param3;

            if (tipat != NULL)
            {
                int status = tipat->TranslateVector(type, vec, segid);
            }
        }
        break;
        case EXEC_PATTERN_SETUP: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_PATTERN_SETUP");

            Region_Timer       rt("Ev_exec: EXEC_PATTERN_SETUP",
                            __FILE__, __LINE__, 0);
            SharedMemory::lock shmLock;
            TR_DEBUG0(GHOST, BIT_1, 0, " Message type = EXEC_PATTERN_SETUP");
            EVO_TIPattern* tipat = (EVO_TIPattern*)localmsg.data.dref();

            if (tipat != NULL)
            {
                tipat->TranslateGenericPattern();
            }
        }
        case EXEC_AUTOPROFILER:
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_AUTOPROFILER");

            void processing_profiler(msgstruct & msg); // in AutoProfiler.cxx
            processing_profiler((msgstruct&)localmsg);
            break;
        case EXEC_DLL_METHOD:
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_DLL_METHOD");

            sts.clear();
            msg_arg.close_read(sts);
            if (localmsg.param4) // Foreman asks for the evsopath to be sent
                sending_all_open_evsofile((IPC_MSG*)&msg_arg, 1);
            else
            {
                SharedMemory::lock shmLock;
                processing_dll_method_Ev_exec(localmsg);
            }
            break;
        case EXEC_EXPR_ACTION: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_EXPR_ACTION");

            ev_ExprTransport* ep = (ev_ExprTransport*)localmsg.data.dref();
            if (ep != NULL)
            {
                SharedMemory::lock shmLock;
                (void)ep->Execute();
                EV_CURTP->GlobalUpdate();
            }
        }
        break;
        case EXEC_CUSTOM_ACTION: {

            struct SaveRestoreRuntimeData
            {
                SaveRestoreRuntimeData() { backup = ev_RunTime; }
                ~SaveRestoreRuntimeData() { ev_RunTime = backup; }

                EVR_RuntimeData backup;
            };
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_CUSTOM_ACTION"); // SPR163953

            ev_ObjectDataTransport* odt = (ev_ObjectDataTransport*)localmsg.data.dref();
            if (odt != NULL)
            {
                SharedMemory::lock shmLock;
                TestForChange();
                {
                    SaveRestoreRuntimeData backup;
                    odt->ExecuteSync();
                }
            }
        }
        break;
        case EXEC_BEFORE_CAL_DONE: // evtc can continue now that EIM_Proc finished Before Cal stuff.
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_BEFORE_CAL_DONE");

            sts.clear();
            msg_arg.close_read(sts);
            rval = 1; // force an exit from the polling server loop.
            break;

        case EXEC_AFTER_CAL_DONE: // evtc can continue now that EIM_Proc finished After Cal stuff.
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_AFTER_CAL_DONE");

            sts.clear();
            msg_arg.close_read(sts);
            rval = 1; // force an exit from the polling server loop.
            break;

        case EXEC_FUNCTION_CALL: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_FUNCTION_CALL");

            SetEndOfTestAndReadyWhenDone scopedEvent;
            SharedMemory::lock           shmLock;

            Region_Timer rt("Ev_exec: EXEC_FUNCTION_CALL", __FILE__, __LINE__, 0);

            EV_CURTP->NotifyState(EV_TP_RUNNING);
            EV_CURTP->Notify(EV_START_OF_TEST, 0, 0);

            // use BaseSymbol so I don't have to include UTL_FunctionCall and this is
            // going to call the BaseSymbol Execute function anyway
            BaseSymbol* funcCall = (BaseSymbol*)localmsg.data.dref();
            funcCall->Execute();
        }
        break;
        case PREPARE_RECORD_FFF: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - PREPARE_RECORD_FFF");

            SharedMemory::lock    shmLock;
            UTL_FocusFrequencies* ffObj = EV_CURTP->GetFocusFrequencyObject();
            if (ffObj != NULL)
                ffObj->PrepareToRecord();
        }
        break;
        case SAVE_FFF: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - SAFE_FFF");

            SharedMemory::lock    shmLock;
            UTL_FocusFrequencies* ffObj  = EV_CURTP->GetFocusFrequencyObject();
            bool                  status = false;
            if (ffObj != NULL)
            {
                BaseSharedString* temp     = (BaseSharedString*)localmsg.data.dref();
                const char*       fileName = temp->GetString();

                if (fileName && fileName[0] != '\0')
                    status = ffObj->SaveFocusFreqFile(fileName);
            }
            sts.clear();
            msg_arg.write_data(&status, sizeof(status), sts);
            sts.clear();
            msg_arg.close_write(sts);
        }
        break;
        case TERMINATE_RECORD_FFF: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - TERMINATE_RECORD_FFF");

            SharedMemory::lock    shmLock;
            UTL_FocusFrequencies* ffObj = EV_CURTP->GetFocusFrequencyObject();
            if (ffObj != NULL)
                ffObj->TerminateRecording();
        }
        break;
        case LOAD_UDS_SETUPLIST: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - LOAD_UDS_SETUPLIST");

            SharedMemory::lock shmLock;

            Region_Timer      rt("EV_GhostDispatch: LOAD_SETUPLIST", __FILE__, __LINE__, 0);
            BaseSharedString* temp = (BaseSharedString*)localmsg.data.dref();
            if (temp != NULL)
            {
                const char* filename = temp->GetString();
                if (filename && *filename != '\0')
                    UTLLoadUDSSetupListFile(filename);
            }
        }
        break;
        case LOAD_UDS_SETUP_XMLFILES: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - LOAD_UDS_XMLSETUPLIST");

            SetEndOfTestAndReadyWhenDone scopedEvent;
            SharedMemory::lock           shmLock;

            Region_Timer      rt("EV_GhostDispatch: LOAD_SETUP_XMLFILES", __FILE__, __LINE__, 0);
            BaseSharedString* temp = (BaseSharedString*)localmsg.data.dref();
            if (temp != NULL)
            {
                const char* userRole = temp->GetString();
                if (userRole && *userRole != '\0')
                {
                    // if the diag adapter board has not yet been created, create it.
                    if (TR_FindSymbol(diagAdapterBoardName) == NULL)
                    {
                        // Is this the right place to set Done = true?  It's not
                        // really done until we create the Diag loadboard, but
                        // the Diag loadboard requires it to be true, or it won't call
                        // Loadboard::ResolveAndLoad.
                        EV_CURTP->setObjectAccessInitDone(true);
                        UTLDiagAdapterBoardAutogen(); // auto-generate adapterboard and pin groups for diagnostics.
                        UTLLoadUDSTasks();
                    }
                    UTLLoadUDSSetupXML(userRole);
                }
            }
        }
        break;
        case UNLOAD_UDS_LIBRARY: {
            // Unload DCV libraries (will be reloaded automatically next run)  163665
            UDS::UDIAGS_ControlLayer* controlLayer = UDS::UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
            controlLayer->ReloadLibraries();

            //~ EV_CURTP->Notify(EV_END_OF_TEST, 0);
            EV_CURTP->NotifyState(EV_TP_READY);
        }
        break;
        case EXEC_SMC_COMMAND: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_SMC_COMMAND");

            SharedMemory::lock shmLock;

            Region_Timer                 rt("EV_GhostDispatch: EXEC_SMC_COMMAND", __FILE__, __LINE__, 0);
            SetEndOfTestAndReadyWhenDone scopedEvent;
            UDS::UDIAGS_ControlLayer*    controlLayer = UDS::UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
            int                          configPin    = EV_CURTP->GetUDSGlobalOptions()->GetConfigPin();
            UTL::PinML                   pinExpr      = UTL_GetPinMLFromPgid(configPin);
            int                          index        = EV_CURTP->GetUDSGlobalTaskList()->GetExecutionIndex(); // can be either task index or action index
            struct SaveRestoreExecModeData
            {
                SaveRestoreExecModeData()
                {
                    if (tr_sp)
                    {
                        save_exec_mode       = tr_sp->run_mode_flag;
                        tr_sp->run_mode_flag = EVx_EXEC_RUN;
                    }
                    else
                        save_exec_mode = EVx_EXEC_IDLE;
                }
                ~SaveRestoreExecModeData()
                {
                    if (tr_sp)
                        tr_sp->run_mode_flag = save_exec_mode;
                }
                evx_exec_modes save_exec_mode;
            };
            SaveRestoreExecModeData saveRestoreExecModeData;

            controlLayer->SetConfiguredPins(pinExpr);
            //bool status = false;
            int action = (int)localmsg.param1; // what need to do
            switch (action)
            {
            case SMC_INIT_TASK:
                stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - SMC_INIT_TASK");

                // Don't notify for Initialize:  SMC+ will hang during
                // "initialize tasks".
                controlLayer->Initialize(index);
                // Notify for end-of-test / tp_ready is necessary, or SMC+ will
                // hang at launch.  This is handled after the switch stmt.
                break;
            case SMC_EXECUTE_TASK:
                stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - SMC_EXECUTE_TASK");

                set_program_running();
                // ExecuteTask is synchronous.  It does not return until the
                // task is finished.
                /*status =*/controlLayer->ExecuteTask(index);
                set_program_not_running();
                break;
            case SMC_UPDATE_TASK:
                stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - SMC_UPDATE_TASK");

                /*status =*/controlLayer->Update(index);
                break;
            case SMC_EXECUTE_ACTION:
                stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - SMC_EXECUTE_ACTION");

                set_program_running();
                /*status =*/controlLayer->ExecuteAction(index);
                set_program_not_running();
                break;
            }
        }
        break;

        case EXEC_TRANSLATE_UTEST_ASCII: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_TRANSLATE_UTEST_ASCII");

            SharedMemory::lock shmLock;
            UTL_UTest::TranslateAscii((UTL_UTest*)localmsg.data.dref());
        }
        break;

        case EXEC_TRANSLATE_TESTGROUP_ASCII: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_TRANSLATE_TESTGROUP_ASCII");

            SharedMemory::lock shmLock;
            UTL_UTest::TranslateTestGroupAscii();
        }
        break;

        case EXEC_SHMOO_CLEANUP: {
            SharedMemory::lock shmLock;
            UNO_Shmoo*         shmoo = static_cast<UNO_Shmoo*>(localmsg.data.dref());
            if (shmoo)
                shmoo->Cleanup();
        }
        break;

        case EXEC_LOAD_SEARCH_PATH_LIBS: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_LOAD_SEARCH_PATH_LIBS");

            SharedMemory::lock shmLock;
            EV_CURTP->loadLastSearchPath(); // load libraries from the last search path
            EV_CURTP->Notify(EV_TP_NT_ENDLIBCOMPILE, 1);
        }
        break;

        case EXEC_UNISON_DEBUG_DUMP: {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_UNISON_DEBUG_DUMP");

            BaseSymbol* obj_to_dump = (BaseSymbol*)localmsg.data.dref();
            if (obj_to_dump != NULL)
            {
                SharedMemory::lock shmLock;
                obj_to_dump->DebugDump(stdout, 0, NULL);
                fflush(stdout);
            }
        }
        break;
        case EXEC_UNISON_VERIFY_PATTERN: {
            BaseSymbol* obj_to_verify = (BaseSymbol*)localmsg.data.dref();
            if (obj_to_verify != NULL)
            {
                SharedMemory::lock Get;
                if (obj_to_verify->GetType() == EV_TI_PATTERN)
                {
                    EVO_TIPattern* tipat = (EVO_TIPattern*)obj_to_verify;
                    tipat->VerifyPattern();
                }
            }
        }
        break;

        case EXEC_DUMP_VSA: {
            VirtualSegmentAllocator::DebugDumpAll(stdout, 0);
            fflush(stdout);
        }
        break;
        case EXEC_DESTRUCT_PATTERN: // sbadalya 157757 06-01-2015
        {
            UTL_PatternTask(UTL_DestructPattern, localmsg.param1);
        }
        break;
        case EXEC_DESTRUCT_PATTERNLV: // sbadalya 157757 06-01-2015
        {
            UTL_PatternTask(UTL_DestructPatternLV, localmsg.param1);
        }
        break;
        case EXEC_REMAP_PATTERN: {
            SharedMemory::lock shmLock;
            UTL_PatternTask(UTL_RemapPattern, localmsg.param1);
        }
        break;

        case EXEC_OBJECT_PROCESSOR: {
            SharedMemory::lock shmLock;

            BaseSharedString* temp = (BaseSharedString*)localmsg.data.dref();
            const char*       cmd  = temp->GetString();
            int               ExecObjectProcessor(const char* cmd);
            ExecObjectProcessor(cmd);
        }
        break;
        default:
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - UNKNOWN GHOST PROCESS EXEC TYPE");

            fprintf(stderr,
                    "%s, %d: UNKNOWN GHOST PROCESS EXEC TYPE %s! (%d)\n",
                    __FILE__, __LINE__,
                    EV_Name_ev_action((ev_action)(localmsg.mtype)),
                    localmsg.mtype);
            break;
        } // end of switch

        //Important: this scope is put here intentionally to caused evtc release the tpa semaphore
        //it acquired at the beginning before reply to the client synchrnous command.
    }
    // TODO: Why are these exception handlers here? These exceptions should be handled
    // in the MTP_Server loop code. Filed SPR187673
    catch (std::exception& exception)
    {
        HandleException(&exception);
    }
    catch (...)
    {
        HandleException(0);
    }
    LTXC::Cosmos::BaseException::clearException();

    // Restore active flownode and its context to what was there prior to this execution
    if (evR_nest_level == 1 && evR_debugger_nest_level == 1 && savedActiveFlowNode != NULL)
    {
        SharedMemory::lock shmLock;
        EVO_FlowNode*      activeFN = EV_CURTP->GetActiveEVOFlowNode();
        if (activeFN != savedActiveFlowNode)
        {
            EV_CURTP->SetActiveEVOFlowNode(savedActiveFlowNode);

            // put the flownode and its test back into context -- we know the exec object
            // is a test because the active flownode is only saved for that case
            savedActiveFlowNode->ExecSpec();
            BaseSymbol* fnExecObj = savedActiveFlowNode->GetExecuteObj();
            ((EVO_Test*)fnExecObj)->ExecMasks();
        }
    }

    TIMESTAMP("EV_ExecServer:EXEC_OBJECT - switch msg.type");
    if (DisplayP != NULL)
        XFlush(DisplayP);
    TIMESTAMP_SUMMARY;
    if (syncronous == TRUE)
    // if we're not in run mode, then we're not really done until the finish
    // reset happens.
    {
        if ((tr_sp && tr_sp->reset_flag == EVs_RUN_MODE) /* || ((!tr_sp) && saved_reset_flag == EVs_RUN_MODE)*/)
        {
            sync_reply = FALSE;
            sts.clear();
            msg_arg.reply(STS_OK, sts);
            sts.clear();
            msg_arg.write_data(&syncronous, sizeof(syncronous), sts);
            sts.clear();
            msg_arg.close_write(sts);
        }
        else
        {
            sync_reply     = TRUE;
            sync_reply_hdr = *(msg_arg.rhdr());
            sync_reply_ipc = msg_arg.rd_ipc();
        }
    }

    // If the command was EXEC_PROGRAM_UNLOAD then exit the process.
    if (true == UnloadingFlag)
    {
        stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - preExit()");
        preExit();
        stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - exit(0)");
        exit(0);
    }

    stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - end" + std::string((rval == 1) ? ": force exit from the server loop" : ""));
    return rval;
}


static int
EV_ServerLoopCondition(int return_status)
{
    if (!tr_sp)
        return 1; //session ended
    else if (tr_sp->reset_flag != EVs_RUN_MODE)
        return 1;
    else if (return_status != 0)
        return 1;
    return 0;
}


extern std::atomic<bool> execThreadStop;

void ServerLoop()
{
    // I don't think this while loop is necessary, maybe
    // remove when process model is refactored

    while (tr_sp && !execThreadStop)
    {
        LTXServiceMask exec_thread_services(eEv_execOT_1);
        exec_thread_services = exec_thread_services | LTXServiceMask(eDataAnalysis) | // add the eDataAnalysis service
                               LTXServiceMask(uipcExecThread);                        // for uipc exec thread
        if (!tr_sp->hwp_to_hw)
            exec_thread_services = exec_thread_services | LTXServiceMask(eTm); //get eTm service
        //use dynamic memory because thread stack may be corrupted once in cleanup handler
        MTP_Server_ServerLoop* evtc_server_loop = new MTP_Server_ServerLoop(exec_thread_services | LTXServiceMask(eTc), EV_ServerLoopCondition);
        tr_sp->change_keys[EVg_GHOST_ONLINE]    = TRUE;
        // signal ot that Ghost has fired up, do this only when it's about to go into server
        // loop, but before that, let's check if there's reset pending, if yes, finish it
        evR_nest_level          = 1;
        evR_debugger_nest_level = 1;
        if (tr_sp->reset_flag != EVs_RUN_MODE || evtc_is_resetting)
        {
            TR_DEBUG0(GHOST, BIT_0, 0, "EV_ExecServer() finish reset.");
            //in this FinishReset, we've created the top level server loop already, so if there's any inner
            //server loop done inside FinishReset, it should work ok.
            GhostShowReset = FinishReset(GhostShowReset);
            // This will finish all reset actions and reset loop
        }

        evtc_server_loop->Start_ServerLoop();
        //job is done, delete it, which normally will never happen
        delete evtc_server_loop;
    }
}

static EVP_INTERFACE_MODE CalcIFMode(bool is_self_suff, bool is_not_self_suff)
{
    if (is_self_suff)
    {
        if (is_not_self_suff)
            return EVP_ALL_INTERFACE_MODE;
        return EVP_3RD_PARTY_MODE;
    }
    else if (is_not_self_suff)
        return EVP_INTERNAL_MODE;
    return EVP_NO_INTERFACE_MODE;
}

int EV_ServerMain(int init) //init tells if this is a fresh session start up or a hard reset (new execution thread start_
    // use this as the main entrypoint into the server loop. Do stuff here that
    // should only happen once.
{
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_ServerMain - start");
    onExceptionCallback = HandleException;
    sending_all_open_evsofile();

    evR_nest_level          = 1;
    evR_debugger_nest_level = 1;
    TR_DEBUG0(GHOST, BIT_7, FALSE, "EV_ServerMain() - Resetting breakpoint.");
    TR_DEBUG0(GHOST, BIT_0, FALSE,
              "\tMaking a socket to accept connections");

    // a local msg buffer to remember each msg in breakpoint
    // session
    TR_DEBUG0(GHOST, BIT_0, 0, "ENTER EV_ExecServer()");

    TR_DEBUG0(GHOST, BIT_1, FALSE, "setting up services");
    { // Ev_exec for test programs
        if (init)
        {
            bool ss = false, nss = false, dss = false, dnss = false;
            UTL_GetSelfSufficency(ss, nss);
            UTL_GetDigitalSelfSufficiency(dss, dnss);
            EV_CURTP->SetIFModes(CalcIFMode(ss, nss), CalcIFMode(dss, dnss));
            if (ss && (nss == FALSE))
            {
                evG_DisableCalReload(0);
                evG_DisableCalReload(1);
            }
            EV_CURTP->SetAtBreakPoint(FALSE);
        }
        if (init)
            ev_ghost_header();

        {
            SharedMemory::lock shmLock;
            EV_CURTP->SetDoTestFilter(0);
        }


        GhostShowReset = TRUE;
    }

    ServerLoop();

    stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_ServerMain - end");
    return 0;
}
