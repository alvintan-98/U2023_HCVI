/***************************************************************************


 ***************************************************************************/
#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/resource.h>
#include <sys/times.h>
#include <errno.h>
#include <ctype.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <tr_sw_test.h>
#include <TestProg.hxx>
#include <sys/stat.h>
#include <sys/file.h>
#include <fcntl.h>
#include <include/tc_main.ph>
#include <thread_common.hxx>
#include <alloca.h>
#include <tester_struct.h>
#include <server_vector.h>
#include <evxa/EVXA.hxx>
#include <dlog/EV_DlogBase.hxx>
#include <etic/SubmitEtic.hxx>
#include <mtplib/mtp_client.hxx>
#include <ev_CriticalRegion.hxx>
#include <EVO_Search.hxx>
#include <mtplib/tcid.hxx>
#include <Profiler/ProfilerControl.hxx>
#include <dll_method.hxx>
#include <dlfcn.h>
#include <UnisonErrors.h>
#include "EncryptionLogging.h"

#include <filesystem>

#include "include/filename.hxx"
#include "classlib/tester.hxx"
 
#include "uxi/UxiIf.h"
#include "UTLErrorHandler.hxx"
#include "comm_utils/TraceLog.h"


// CosmLib includes.
#include "cosmlib/file/FileUtil.h"
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cap/worker/server/CapServer.h"
#include "cap/worker/capconnect/RootNavigator.h"

#include "dev/PluginManager.h"

#include "stgcore/licensing/client/Check.h"
#include "stgcore/licensing/client/Licensing.h"
#include "phase_exec_lib/ExpiringLicenseCheck.h"
#include "encryption/EncryptionInterface.h"

#include <boost/filesystem.hpp>
#include "comm_utils/TesterHost.h"
#include "single_instance/SingleInstance.h"

#include "stgcore/licensing/server/InstanceContext.h"

// All our work is in LTXC.  This is the only namespace that should be global to whole file.
using namespace LTXC;

namespace fs = std::filesystem;

extern const char *GetTesterDir(const char *tester_name);

/* Static member initialization */
boolean ev_CriticalRegion::enter_flag	  = ev_False;
boolean ev_CriticalRegion::reset_flag	  = ev_False;
int ev_CriticalRegion::nest_level	  = 0;
EV_EXIT_FUNC ev_CriticalRegion::exit_func = NULL;

EVX_SESSION_TYPE chkSessionType = EVX_NO_SESSION_TYPE;
EVX_SESSION_TYPE testSessionType = EVX_NO_SESSION_TYPE;

extern Display* DisplayP;

extern void DAClearDataCache();

namespace
{
    // Init the licensing UIPC server and Encryption key server:
    bool StartLS()
    {
        stgcore::Encryption::StartServer();
        stgcore::Encryption::SetImportKeyNotificationCallback(std::function<void()>([&]()
        { 
            stgcore::Encryption::log("loaded an encrypted program: ", true);
        }));
        stgcore::Encryption::SetRemoteDebugNotificationCallback(std::function<void(bool)>([&](bool remoteDebug) 
        { 
            stgcore::Encryption::log(std::string(remoteDebug?"enabled":"disabled") + " remote debug for " + EV_CURTP->GetProgName());
            SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
            if (tryShmLock)
            {
                EV_CURTP->GlobalUpdate();
                if (DisplayP !=NULL)
                    XFlush(DisplayP);
            }
            // if we are ending remote debug, we want to clear the cached data for data analysis
            if (!remoteDebug)
                DAClearDataCache();
        }));
        stgcore::Encryption::SetRemoteDebugTimingOutCallback( 
            std::function<bool(std::string)>([](std::string time) -> bool { return (UTL_ReportError(UTL_ERR_GENERIC_YES_NO_DIALOG, ("The remote debug session will expire at " +time+ ". Would you like to extend the session?").c_str()) == UTL_ERR_DIALOG_ANSWER_YES)?true:false;}),
            std::function<void()>([&]()
            { 
                if (LTXC::WaitingOnErrorResponse::isWaiting())
                {
                    const char* tester_name = getenv("LTX_TESTER");
                    std::unique_ptr<LTXC::Uipc::RemoteServer> m_remoteServer = std::unique_ptr<LTXC::Uipc::RemoteServer>(new LTXC::Uipc::RemoteServer(tester_name, "UxiTesterSession"));
                    std::unique_ptr<LTXC::Uxi::ErrorPublisher> m_publisher = std::unique_ptr<LTXC::Uxi::ErrorPublisher>(new LTXC::Uxi::ErrorPublisher(*m_remoteServer, "ErrorPublisher"));
                    m_publisher->Respond(Uxi::ErrorButton::No, -1, -1);
                    LTXC::WaitingOnErrorResponse::wait(std::chrono::seconds(10)); // wait to exit error
                }   
            })
        );

        // set licensing check in ultrt for Encryption::Import function call that requires a license check
        // gets called in LoadFile.cxx
        stgcore::Encryption::SetLicenseCheckoutCallback([&](bool development) {
            std::string feature;
            stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
            if (development)
                feature = stgcore::Licensing::details::obfuscate("Encrypt-Dev").str();
            else
                feature = stgcore::Licensing::details::obfuscate("Encrypt-Prod").str();

            return stgcore::Licensing::TestAndCheckout(feature, 1, true);
        });

        return true;
    }
    bool dummy = StartLS();
}

extern int getTcid();
void init_exec_fp();
void init_exec_out();
void ev_install_dlmid();

void unison_init_exec_out(const char *tester_name, int head); // hnalband: SPR145566 - Defined in ghost_output.cpp.

extern Display *DisplayP;
extern Window WindowID;

extern int ev_process_id;
/* Must include target_name.h to get TARGET_NAME              */

 /* The following extern ints are used as optional flags that may be set by the tr_main() program.
    Since these are global variables, they are linked at ld time, therefore the tr_main() can set
    these variables and they are accessable to sur_main() even before tr_main() has been executed.
    If tr_main() does not define these variables, they are extracted from a library (globals.cxx),
    where their values are initialized to 0. */

int ev_i_am_ghost = 1; // tell sur_main to do initialization for ghost
int ev_i_am_evtc = 1; //signal that I'm evtc process, it's special because it is MT
// These two aren't valid until after parse_args
int ev_i_am_evrt = 0; //signal that I'm evtc process, it's special because it is MT
int ev_i_am_utlrt = 1; //signal that I'm evtc process, it's special because it is MT
char *unison_tester_name = NULL; // hnalband: SPR145566 - Get it from argv and use in main_thread for connecting to execout.
boolean unison_connect_to_dataviewer = false; // hnalband: SPR145566 - Used/changed in main_thread.cxx. Is used to determain should unison_init_exec_out() be called or no. 

extern int no_testprog;		       /* for some processes which don't need test program to be
				          initialized */

extern int tcid_arg;                   /* Passed in from envif... parsed in tc_get_args */
extern int progno_arg;

void ev_tester_init (int argc, char **argv, int TestHead, boolean init_mem); /*, EV_CM_RESPONSE * ptr = NULL ); */
void ev_tester_fini ();

/////////////////////////////////////////////////////////////////////////////////////////
// Important:
// handle evtc I/O redirect:
//  1. Normal mode, if evtc can write to /dev/console, that's where it's I/O goes
//  2. If evtc can not open /dev/console, it's I/O is suppressed
//  3. When there's a session (from session starts, to session ends), it's I/O is redirected
//     to envision I/O streams
//
// If evtc I/O is suppressed, it will save it's real I/O and just for TPA process it will
// revert to use it's original I/O (so if /dev/console is not OK, tpa will use the default
// xterm where evtc starts)

static const char *evtc_out = NULL; //where evtc output is redirected
static int orig_stdout = -1, orig_stderr = -1; //save the original stdout/stderr

//a local variable record the tpa child process pid, this will be the pid for
//the xterm that starts tpa if it is started from xterm, otherwise it will be
//the pid for tpa process itself
static int tpa_pid = 0;
extern BOOL show_sim_pads; //defined in tc_main.c
static int tpa_xterm = 0;


/***************************************************************************
explicitly add definition of semun
****************************************************************************/
union semun {
     int val;
     struct semid_ds *buf;
     ushort *array;
};


#include <mtplib/evx_arch_name.hxx>
#include <linux/version.h>

/******************************************************************************
 * Initialize Uipc connections with tools
 * ****************************************************************************/
static void init_tool_server()
{

#if LINUX_VERSION_CODE >= KERNEL_VERSION(3,10,0)
    std::string fullPath = LTXC::Cosmos::FileUtil::getArchPath() + "/lib64/libubi_impl.so";
    if (!dlopen (fullPath.c_str(), RTLD_NOW))
    {
        ostringstream errMsg;
        errMsg << "Failed to open tool communication library. Tools may not be functional." << endl;
        errMsg << dlerror();
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
    }
#endif

}

/******************************************************************************
init_test_prog_members initializes Test Object data output expressions.
*******************************************************************************/
static void init_test_prog_members()
{
  SharedMemory::lock shmLock;
  EV_CURTP->ghost_pid	= getpid();
  EV_CURTP->SetHead(tr_sp->test_head);
  char *targetName = getenv("TARGET_NAME");
  EV_CURTP->set_expr("TestProgData.TargetName", targetName!=NULL?targetName:"");
}


void LoadUnisonSystemEnumerations()
{
  if (chkSessionType == EVX_UNISON_SESSION_TYPE) {
    /* eventually we will get the library from here like this 
    const char *customerDir = getenv("CUSTOMER_DIR");
    EV_String fullPath(customerDir);
    fullPath += "/lib/libLTXCSystemEnums.un.so";
    link_dll_method("DummyMidName", fullPath.getString());
    */
    // for now it is with LTXMethods because that is where the Makefile puts it
    const char *customerDir = getenv("CUSTOMER_DIR");
    const char *archName = evx_arch_name();

#if LINUX_VERSION_CODE < KERNEL_VERSION(3,10,0)
    // if this file(utlrt_main.cpp) is built on CentOS6
    // and running in CentOS7, load from CentOS6 arch directory
    if (archName && strcmp(archName, "x86_64_linux_3.10.0") == 0) // CentOS 7
        archName  = "x86_64_linux_2.6.32";                        // CentOS 6
#endif

    EV_String fullPath(customerDir);
    fullPath += "/unison/ltx/methods/";
    if (archName != NULL)
      fullPath += archName;
    fullPath += "/libLTXCSystemEnums.un.so";

    fprintf(stderr, "Loading in system enumerations from: %s\n", fullPath.getString());
    link_dll_method("DummyMidName", fullPath.getString());

    EV_CURTP->SetExprSystemEnumsLoaded();
  }
}

//do envision session initialization - each program load starts a new envision session
//most of the code here is from the ltx_main() function in sur_main.cxx
//envif will pass the tcid and progno information
void envision_session_init(int tcid, int progno)
{
    EV_CURTP->EVXStateNotification(EVX_PROGRAM_LOAD_CONT, "35; Initializing Unison session"); 
    int shmemGlobalInitialization( int  the_tcid,
                                   bool the_init, // indicate shared memory initialized
                                   bool the_special_debug,
                                   bool the_special_break,
                                   bool the_debug,
                                   bool the_exit,
                                   bool the_evtc_init = false );
    shmemGlobalInitialization( tcid, false,
                               thread_args->Special_debug,
                               thread_args->Special_break,
                               thread_args->debug, 0, true );
    {
        //restore the saved Gghost_pid_index for this new execution thread
        extern int Last_Gghost_pid_index; //defined in Ghost.cxx
        if (Last_Gghost_pid_index > 0)
            tr_sp->Gghost_pid_index = Last_Gghost_pid_index;
    }

    
    //change to the session pwd (so "." will evaluate to the right value), this may fail
    char *cdir = (char *)getenv("EVX_CWD"); //changed to use a special env EVX_CWD set from envif
    if ((cdir != NULL) && (chdir(cdir) != 0))
    {
        //issue warning can not change working dir to CWD
        char buf_passw[1024];
        int rc;
        struct passwd password;
        struct passwd *upw;

        rc = getpwuid_r(getuid(), &password, buf_passw, 1024, &upw);

        if (upw == NULL)
        {
            if (rc != 0)
                 errno = rc;
        }
        char errmsg[1024] = "";
        char szError[1024];
        snprintf(errmsg, 1024, "utlrt error: can not set current working directory to '%s' (%s).\n"
                "please make sure the '%s' directory is accessible by user '%s'.\n"
                "Note if you don't have anything under the directory "
                "used by your current test program, you can just continue the loading process; "
                "otherwise please abort the loading process, change the permission of '%s' and "
                "try load again. You don't need to restart tester.",
                cdir, strerror_r(errno, szError, 1024), cdir, (upw && upw->pw_name) ? upw->pw_name : "unknown", cdir);
        tr_error_handler(CONTINUE, GHOST, TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
                         errmsg);
    }

    //open DISPLAY, used for Window_Notify
    //note: we have to change the meaning of DISPLAY env variable here: it is only used by
    //the TM simulators if to display in Xterm during pwrup; for each session, the DISPLAY should come
    //from envif to match the real DISPLAY of each session, otherwise the DISPLAY of the session
    //processes and evtc may mismatch and that can cause problem. - yux -05/30/2003

    //note: evtc display has to be the same as envif; they have to run on the same node; if envif opens
    //display on a different node, it's DISPLAY env variable has to be set, evtc will use the same display
    //so it can just get from the DISPLAY env variable
    const char *display = getenv("DISPLAY");
    //if the display name does not have host in it, add it
    if (!display)
    {
        display=":0.0"; //this will use the 
    }

    char full_display[266] = "";
    //get host name
    char host[256] = "";
    if (display[0] != ':')
    {
        snprintf(host, sizeof(host), "%s", display);
        host[strchr(host, ':') - host] = '\0';
        snprintf(full_display, sizeof(full_display), "%s", display);
    }
    else
    {
        gethostname(host, 256);
        snprintf(full_display, sizeof(full_display), "%s%s", host, display);
    }
        
    //debug
    //fprintf(stderr, "Open display: %s\n", full_display);
    //close old display, this is moved to the end of each session (in Ghost.cxx) - yux 02/17/2004
    //don't use the full name so X can choose the best communication if it's on the local default display
    //if display is the same from session to session, no need for open/close
    static char old_display[256] = ""; //256 should be big enough, use an array instead of pointer to be sure it's a real copy
    if (strcmp(old_display, display) != 0)
    {
        strncpy(old_display, display, 256); //save it
        if (DisplayP)
            XCloseDisplay(DisplayP);
        DisplayP = XOpenDisplay(display); //reopen X display for each session,
        if (DisplayP)
            WindowID  = DefaultRootWindow(DisplayP);
    }
    if (DisplayP != NULL)
    {
        void ev_setup_X11_error_handlers();
        ev_setup_X11_error_handlers();
    }
    
    /* Do special initialization for Ev_exec programs. */
    if (ev_i_am_ghost)
    {
        tr_sp -> execute_mode = (!using_sim) ? EVx_USING_HW : EVx_USING_SIM;
        if (!using_sim)
            tr_sp -> hwp_to_hw = TRUE;
    }


    /* Verify the initializations. */
    EV_ASSERT0 (!((tr_sp -> mode == EV_TestModeHW) && (tr_sp -> tcid == 0)), "mode=EV_TestModeHW, but tr_sp -> tcid == 0!");
    EV_ASSERT1 (!((tr_sp -> mode == EV_TestModeReleaseHW) && (tr_sp -> tcid == 0)),
                "mode=EV_TestModeReleaseHW, but tr_sp->tcid (%d) is 0", tr_sp -> tcid);

    // tr_sp is mapped, verify build ID, this is done for each session
    validateORbypass_BuildId_Check( ev_GetBuildId(), __FILE__, __LINE__, 1 ); //force recheck build ID at the beginning of each session
    
    /*------------------------------------------------------------------------------------------*
     * Other Initializations.                                                                   *
     *------------------------------------------------------------------------------------------*/

    //note: do not call ev_PidFileInitialize() here, because evtc is not a child process of
    //envif, it will not be killed when envif unload a test program - yux 11/15/2002

    //force the remapping of all shared memory for each execution thread restart
    {
    SharedMemory::lock shmLock;
    EV_SharedMemory::MapAll (TRUE);
    }

    ExprType dummy;		       /* Not used - but the constructor causes initialization for
				          static data members. */    
    
    //got tr_sp, can initialize sur_main_rtm
    //this is moved from ev_tester_init into here at the beginning of ltx_main
    sur_main_rtm.rtm_init ();	       /* initialize signals and semaphores */
    sur_main_rtm.is_child(); //declare this as a child (so tr_rtm_c::rtm_exit will not be called)
    
    //(note: it is not really a child process of envif, but we can think the execution thread as a child
    //process of envif as far as the shared memory stuff is concerned)
    
    /* final setup of symbol table. */
    {
        SharedMemory::lock shmLock;

        if (progno >= 0) {
            TR_SwitchTestProgram (progno);
            current_test_program -> SetChildPid ((int)getpid ());
        }
        else if (no_testprog != 1)
            TR_SwitchTestProgram (0);

        // if this is a unison session, this function loads in the System Enumerations
        LoadUnisonSystemEnumerations();

        // Tell TestProg to load in the data from TpraDetails
        current_test_program->LoadAddonsIntoSharedMemory();

        // tell PluginManger to load in the plugins
        LTXC::RunTime::PluginManager *manager = LTXC::RunTime::PluginManager::GetInstance();
        if (manager != NULL)
            manager->LoadPlugins();
    }

    /* Initializes configuration and other tester specific aspects. */
    ev_tester_init (0, NULL, tr_sp->test_head, FALSE /*, result */);

}			

//process-wide resource initialization, do this once per process at the
//starting of evtc
void evtc_process_init()
{
    //initialize X11 and X4 multi-thread support, this is not really required
    //since right now we only have one execution thread and only the execution
    //thread is dealing with X server, we do it here for two reasons:
    //1. we may add more execution thread in the near future and each separate
    //   execution thread may talk to X server
    //2. the execution thread is doing very minimum X calls so the impact is very small
    //first X11 MT support
    if (XInitThreads() == 0)
        fprintf(stderr, "Error: can not start X11 MT support!\n");
    //if (XtToolkitThreadInitialize() != True)
    //    fprintf(stderr, "Error: can not start Xt Intrinsics MT support!\n");
    
    init_exec_fp();

    Expr::SetProcessType(EXPR_PROC_EXEC);

    if (chkSessionType ==  EVX_UNISON_SESSION_TYPE)
        ProfilerControl::argumentTransfer( "utlrt_Init" );
    else
        ProfilerControl::argumentTransfer( "utlinv_Init" );
    
    { // display the patches in both Foreman and Ev_exec.
        const char* ev_GetCustomerPatches( void ); // in libcustomer_ev_exec.so
        const char* patch = ev_GetCustomerPatches();
        if( patch && patch[0] )
        {
            fprintf( stderr, "Customer's Patches:\n%s\n", patch );
            fprintf( stderr, "--------------------------------------------------\n" );
        }
    } // displaying_customer_patches */

}

//do envision initialization for the execution thread (similar to tr_main() of the old Ev_exec)
//call this at the beginning of the execution thread
//IMPORTANT!!!
//note: we should remember to cleanup all global data that is per session in the old process
//model.
//note: this function initialize the execution thread for stuffs that depend on shared memory existence
//for those stuff that does not depend on per session but rather a per-process resource, it should be
//initialize only once at the starting of the process
extern int OcenterDebug; //support old debug through ObjectCenter - not sure if still used

void envision_evtc_exec_init()
{
    //init EV_CURTP members
    init_test_prog_members();    

    if ( !OcenterDebug )
    {
        // hnalband: SPR145566 - This is so the process can display messages as it use to into dataviewer if the environment variable is not set.
        if (unison_connect_to_dataviewer == false)
        {
            unison_init_exec_out(unison_tester_name, 0);
        }

        init_exec_out();  // initialize output communications
    }
    
    //in case this is a hard reset, hide the reset flag, do all the initialization, then restore the flag
    evS_reset_modes old_reset_flag = tr_sp->reset_flag;

    SharedMemory::lock shmLock;

    //actually we wouldn't have any tpa running, so why do this?
    int tpa_bit = 1;
    for (int tpa = 0; tpa < MAX_TPA; tpa++, tpa_bit <<= 1)
        if (tr_sp->s_tpa & tpa_bit)
            ev_tpa_resume(tpa);
    
    tr_sp->reset_flag = EVs_RUN_MODE;
    //Expr::SetProcessType(EXPR_PROC_EXEC); //moved to process-wide initialization

// Moved to UTLSystemSupport.cxx, UTL_InitXSSystemDriver (case UTL_XS_SYSTEM_DRIVER_INIT_TPA:)
//     evD_config_init();  // reinitialize dynamic config and ev_hwcs (use shared memory)

    int installing_expression_enums( void );
    installing_expression_enums();

    const char* ev_GetCustomerPatches_BuildId( void );
    validate_patch_lib( ev_GetCustomerPatches_BuildId(),
                        "libcustomer_ev_exec.so", __FILE__, __LINE__, 1 );

    const char* ev_GetDebugLibraryBuildId( void );
    validate_patch_lib( ev_GetDebugLibraryBuildId(), "libexec_debug.so",
                        __FILE__, __LINE__, 1 );

    int install_method_configuration_N_library( boolean );
    install_method_configuration_N_library( FALSE );

    InitDLMethodPtrArray();	
    
    ev_install_dlmid();
    EV_DlogBase::SetDlogSamplingFlag(TRUE);
    //	EV_DlogBase::InstallDefaultDlog(EV_CURTP->GetDefaultDlogBefore());
    tr_sp->reset_flag              = EVs_RUN_MODE;
    
    EVe_SubmitEtic::SubmitAllEtics();
    


    //added from the latest ev_exec.cxx of ENVISION
    EVO_Search::active_axis_search_n_replace();
    
    tr_sp->reset_flag = old_reset_flag; //for hard reset, restore the old flag    

    //re-initialize the function table
    //we don't need to do this explicitly here, the system will take care of that
    //void tr_init_func_table (boolean); //see 4gl/base/expr/func_parm_stack.cxx
    //tr_init_func_table(False);
    //then goes into server loop

    EV_CURTP->setObjectAccessInitDone( true );
    init_tool_server();

    stgcore::Licensing::SetExpiringLicenseCallbackForDevelopment(stgcore::Licensing::CheckAndWarnAboutExpiringLicenses);
}



//function prototypes - defined in sur_main.cxx
void ev_PidFileInitialize ();

/***************************************************************************
			help()
 ***************************************************************************/
static void
help (const char *prog_name)
{
    printf ("%s options:\n", EV_NS(prog_name));
    printf ("\t+A   : TS host name\n");
    printf ("\t+B   : Display the Build date\n");
    printf ("\t+C # : Select a test program context\n");
    printf ("\t+D # : Turn on debug bits\n");
    printf ("\t+D { debug | break } id# bits : Turn on debug bits for id# { numeric not string} \n");
    printf ("\t+F   : This is a foreman process\n");
    printf ("\t+I   : Re-initialize the shared memory.\n");
    printf ("\t+O   : No Ev_exec_out process, Useful when using ObjectCenter for Debug\n");
    printf ("\t+RI  : Run as an interactive SW regression test.\n");
    printf ("\t+RS  : Run as an SW regression test on simulator.\n");
    printf ("\t+RT  : Run as an SW regression test on tester.\n");
    printf ("\t+T   : Run the software consistency tests.\n");
    printf ("\t+W   : Save ConnectTool window id to tr_sp.\n");
    printf ("\t+V   : Verbose - used during regression tests only.\n");
    printf ("\t+P # : make this process use test program number #.\n");
}				       /* help() */


/***************************************************************************
			main()
 ***************************************************************************/

pthread_args*
parse_args (int argc, char **argv)
{
    static pthread_args i_thread_args;
    int wait_on_start = 0;
    
    /*------------------------------------------------------------------------------------------*
     * Decode command line arguments.                                                           *
     *------------------------------------------------------------------------------------------*/

    testSessionType = MTP_Client::GetSessionType();
    
    /*========================== Unison Change ===================================*/
    if ((strcmp (argv[1], "-Unison")) == 0)
        {
        chkSessionType = EVX_UNISON_SESSION_TYPE;
        ev_i_am_utlrt = 1;
        ev_i_am_evtc = 0;
        }
    else if ((strcmp (argv[1], "-Powerup")) == 0)
        {  
        chkSessionType = EVX_NO_SESSION_TYPE;
        }
    else
    {
        fprintf (stderr, "Usage error: Session type is unknown\n");
        exit (1);
    }

    MTP_Client::SetSessionType(chkSessionType);

        /*========================== Unison Change ===================================*/
    if (chkSessionType == EVX_UNISON_SESSION_TYPE)
    {
        /* We'll hang here waiting for a debugger to connect that can reset the value
         * of wait_on_start to 0.
         */
        if(getenv("UTLRT_WAIT_ON_START") != NULL) {
            EV_CURTP->EVXStateNotification(EVX_PROGRAM_LOAD_CONT, "1; UTLRT_WAIT_ON_START is set, waiting...");
            wait_on_start = 1;
		}
        
        while (wait_on_start == 1)
        {
			fprintf( stderr, "UTLRT_WAIT_ON_START in process %d file %s line %d\n", getpid(), __FILE__, __LINE__);
			fflush( stderr );
            sleep (15);
        }
    }
    if (chkSessionType == EVX_NO_SESSION_TYPE)
    {
        /* We'll hang here waiting for a debugger to connect that can reset the value
         * of wait_on_start to 0.
         */
        if(getenv("EVTC_WAIT_ON_START") != NULL) 
            wait_on_start = 1;
        
        while (wait_on_start == 1)
        {
			fprintf( stderr, "EVTC_WAIT_ON_START in process %d file %s line %d\n", getpid(), __FILE__, __LINE__);
			fflush( stderr );
            sleep (15);
        }
    }
    /*=================== End of Unison Change ===================================*/
    

    /* Decode command line arguments */
    for (int arg_index = 1; arg_index < argc; arg_index++)
    {
        if (argv[arg_index][0] == '?')
            help (argv[0]);
        if (argv[arg_index][0] == '+')
        {
            switch (argv[arg_index][1])
            {
              case 'd':
              case 'D': // set sur_main debug bits
                {
                    char *num;

                    if (argv[arg_index][2] != '\0')
                        num = &argv[arg_index][2];
                    else if (arg_index + 1 < argc)
                        num = argv[++arg_index];
                    else
                    {
                        fprintf (stderr, "Usage error on +D option: +D [ {debug|break} id debug_bits] [ debug_bits ]\n");
                        exit (1);
                    }
                    if (!isdigit (*num) && (arg_index + 2 < argc))
                    {
                        if (strcmp (num, "debug"))
                            // not tr_debug
                        {
                            if (!strcmp (num, "break"))
                                // EV_BREAK stuff
                            {
                                i_thread_args.Special_break = atoi (argv[++arg_index]);
                                num = argv[++arg_index];
                            }
                        }
                        else
                            // tr_debug
                        {
                            i_thread_args.Special_debug = atoi (argv[++arg_index]);
                            num = argv[++arg_index];
                        }
                    }
                    i_thread_args.debug = (int) strtol (num, NULL, 16);
                    fprintf (stderr, "Debugging bits = %x\n", i_thread_args.debug);
                }
                break;

              default:
                // pass on option to tester_init
                break;
            }
        }
        else if (strcmp(argv[arg_index], "-tester") == 0) // hnalband: SPR145566
        {
            unison_tester_name = argv[arg_index+1];
        }
    } 

    return (&i_thread_args);
}

extern const char *GetTesterDir(const char *testerName);

int utlrt_main(int argc, char **argv)
{
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << std::endl;
    // Totalview 2020 supports showing thread names
    pthread_setname_np(pthread_self(), "utlrt_main");

    EVX_SESSION_TYPE tmp_session_type = EVX_NO_SESSION_TYPE;
    //redirect evtc I/O
    //first try /dev/console
#ifdef DEBUG
    /* if debug build then it is OK to dump messages to stdout to console */
    evtc_out = "/dev/console";
#else
    /* If not debug build, then suppress printf to console */
    evtc_out = "/dev/null";
#endif

    //get my thread id, used in cancel (the main process thread id)
    top_tid = pthread_self();
    
    //fprintf(stderr, "Declare this process as RTM child!\n");
    sur_main_rtm.is_child(); //declare this as a child (so tr_rtm_c::rtm_exit will not be called)
    //(note: it is not really a child process of envif, but we can think the execution thread as a child
    //process of envif as far as the shared memory stuff is concerned)

    //set the maximum number of file descriptors to be 128, the default 64 may not be enough
    struct rlimit tlimit;
    getrlimit (RLIMIT_NOFILE, &tlimit);
    if (tlimit.rlim_cur < 128)
    {
        tlimit.rlim_cur = 128;
        if (tlimit.rlim_max < 128) //this won't happen, just in case
            tlimit.rlim_cur = tlimit.rlim_max;
    }
    if (setrlimit (RLIMIT_NOFILE, &tlimit) != 0)
    {
        char szError[1024];
        fprintf(stderr, "Error: can not change the max number of open file descriptors to 128 - %s\n",
                strerror_r(errno, szError, 1024));
    }
    
    const char *evtc_rstack_limit_env = getenv("LTX_EVTC_RSTACK_STACK_SIZE") ;
    rlim_t rstack_size = 100 * 1024 * 1024 ;

    if( evtc_rstack_limit_env != NULL ) {
        rstack_size = atol(evtc_rstack_limit_env) ;
    }

    if( rstack_size > 0 ) {
        getrlimit (RLIMIT_STACK, &tlimit);
        if(tlimit.rlim_max < rstack_size) { // 100 MB in bytes
            fprintf(stderr, "Error: the hard limit of the max stack size is less than %dMB\n", (int)(rstack_size/(1024*1024)));
        }
        if(tlimit.rlim_cur < rstack_size) { // try anyway
            tlimit.rlim_cur = rstack_size;
            if(setrlimit (RLIMIT_STACK, &tlimit) != 0) {
                char szError[1024];
                fprintf(stderr, "Error: can not change the max stack size to %dMB - %s\n", 
                        (int)(rstack_size/(1024*1024)),
                        strerror_r(errno, szError, 1024));
            }
        }
    }


    //fprintf(stderr, "Test if enable auto profiler!\n");
    ProfilerControl::argumentEnable( argc, ( const char** )argv );

    //more initialization stuff before starting the threads
    //fprintf(stderr, "Get process pid and install new handler!\n");
    ev_process_id = getpid();
    // store the process id of this process for later viewing.
    
    tr_program_name = argv[0];

    //get common thread arguments (envision side arguments)   
    thread_args =  parse_args(argc,argv);

    tc_get_args(argc,argv);  // Need to get tester name etc anyways.

    setenv("LTX_TESTER", sim_tester_name, 1);

	// Setup Cosmos info prior to starting CapServer.
    EVXA::initEnv();  // This needs to be called before CUSTOMER_DIR is used.
    Cosmos::BaseException::defineProductName("UNISON");
    std::string custDir(Cosmos::EnvAccess::getStr("CUSTOMER_DIR","/ltx"));
    if (tcid_arg != 0) 
        Cosmos::FileUtil::setSessionId(tcid_arg);

    if (sim_tester_name != 0) 
        Cosmos::FileUtil::setSessionName(stgcore::CommUtils::TesterHost::getBaseTesterName(sim_tester_name));

    // Force $DMD to point to $CUSTOMER_DIR/SiteConfig
    string value = custDir+"/SiteConfig";
    setenv("DMD", value.c_str(), 1);

    {
        stgcore::SingleInstance single(Cosmos::FileUtil::getSessionName() + " CapServer");
        while (!single.isSingle()) {
            stgcore::CommUtils::TraceLog::info(__FUNCTION__) << __LINE__ << " isSingle yet?" << endl;
            usleep(100000);
        }
        Cosmos::CapServer::Startup(Cosmos::CapServer::ProgSrv);
    }

    // Connect to cmi using the cmiServer config file
    // Same thing is done in utlmon utlinvMain
    try
    {
        fs::path cmiConfig = Cosmos::FileUtil::getSessionRootPath();
        cmiConfig /= "ports/cmiServer";
        if (fs::exists(cmiConfig))
        {
            stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "found cmiServer ports file " << cmiConfig << " - establishing cap session leader" << endl;
            for(size_t it = 0; it < 10; ++it)
            {
                if (Cosmos::CapConnect::RootNavigator::establishSessionLeaderFromConfigPath(cmiConfig) && Cosmos::CapConnect::RootNavigator::accessSessionLeader().valid())
                    break;
                stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "failed to establish leader try " << it << endl;
                usleep(100000);
            }
        } else {
            stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "!WARNING! did not found cmiServer ports file " << cmiConfig << " - detecting session leader may be slow!" << endl;
        }
    } catch(std::exception& ex){
        stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "!ERROR! saw exception " << ex.what() << endl;
    }
    // Cosmos::CapServer::Startup(ev_i_am_evtc ? Cosmos::CapServer::SessSrv : Cosmos::CapServer::ProgSrv);

    //deal with stdout/stderr output
    int fd = -1; //init to bad #

	std::string coutFile(Cosmos::EnvAccess::getStr("UTL_COUT_STARTUP"));
	if (!coutFile.empty()) {
		std::stringstream cname;
		cname <<coutFile<<"."<<Cosmos::ProcessInfo::getProcessName()
			  <<"_"<<Cosmos::ProcessInfo::getProcessId();
		fd = open(cname.str().c_str(), O_RDWR | O_NOCTTY | O_CREAT, 0666);	
	}
	else if (using_sim) {
		//for simulator to use console, it is required that the owner of the simulator
		//matches the owner of /dev/console; for tester, don't care
        FILENAME console((NC_TEXT)"/dev/console");
        char sim_owner[1024] = {""};
        GetSimTesterOwner(sim_tester_name, sim_owner);
        if (console.owner() != sim_owner)
            fd = -1; //don't use it
        else
            fd = open(evtc_out, O_RDWR | O_NOCTTY);
    }
    else
        fd = open(evtc_out, O_RDWR | O_NOCTTY);

    if (fd < 0) { //suppress it
        evtc_out = "/dev/null";
        fd = open(evtc_out, O_RDWR | O_NOCTTY);
    }

    if (fd >= 0)
    {
        orig_stdout = dup(1);
        dup2(fd, 1);
        orig_stderr = dup(2);
        dup2(fd, 2);
        close(fd);
    }
    
    //initialize envision environment - this is done once for the entire process
    //Note: this only initialize the non-session specific envionment, for env variables like HOME,
    //when the process runs as tester process (e.g. evtc), the process is owned by user "ltx" and
    //HOME is not set (it also doesn't make sense).
    void updateENVDebugLibrary( int the_reset = 0 );
    updateENVDebugLibrary( 1 );

    if (ev_i_am_evrt || ev_i_am_utlrt)
    {
        //--------------------------------------------------------------------------
        // Attach to, and initialize shared memory. This initializes tr_sp and what
        // it points to.
        //--------------------------------------------------------------------------
        // Attach to (and initialize if necessary) the shared memory segment.
        {
			SharedMemory::lock shmLock;
            boolean new_segment = FALSE;
            tr_sp = ( shmem_struct* )tr_get_shmem_ptr( SHMEM_BASE( tcid_arg ) + BASE_KEY_OFFSET,
                                                       sizeof( shmem_struct ),
                                                       &new_segment );
            if( tr_sp == NULL )
                {
                tr_error_handler( ERR_FATAL, GHOST, TR, "SHMEM_INITIALIZED_FAILED",
                                  0, __FILE__, __LINE__, EV_NS( tr_program_name ));
                exit( 1 );
                }
            if( new_segment )
                tr_sp->Init( tcid_arg );
        
        }
        
        //envision_session_init(tcid_arg, progno_arg);
        /* Initialize the ev_ts structure */
        {
			SharedMemory::lock shmLock;
            boolean new_ev_ts_segment;
            ev_ts = (tester_struct *) tr_get_shmem_ptr (SHMEM_BASE (tcid_arg) + CONFIG_KEY_OFFSET, sizeof (tester_struct), &new_ev_ts_segment);
            if (ev_ts == NULL) {
                fprintf (stderr, "%s: ERROR - could not attach to or create shared memory! [%s,%d]\n", EV_NS(tr_program_name), EV_NS(__FILE__), __LINE__);
                fprintf (stderr, "\tWrong sized shared memory may exist from a previous build.\n");
                exit (1);
            }
            
            if (new_ev_ts_segment) {
                ev_ts -> Init ();
            }
        }
    }

    //do evtc process-wide initialization - these are stuff from the old Ev_exec process initialization
    //but do not depend on the existance of shared memory
    evtc_process_init();

    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "start main thread" << std::endl;
	main_thread();

/*??
    if (server)
	{
		server->requestShutdown();
		server->waitForShutdown();
	}
*/
    return 0;
}
