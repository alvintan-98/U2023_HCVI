///////////////////////////////////////////////////////////////////////////////
///// NICMOND.C // This program is a common parent for all of the NIC
////////////////// processes.
//
// Revision History:
// ~~~~~~~~~~~~~~~~~
//   07-06-17     apage  SPR108159  Switching the execution of a 'system' callout to a script
//                       to a user space function rather than a signal handler
//	 03-05-29	  dlr	 SPR 75161 make HWTC invalid choice in R11
//   02-08-30     ming   LTXun22948: Changed to set DISPLAY by default.
//   02-04-25     yux    removed the starting of tpa, now reboot dpro can be done in
//                       EvTC directly because it has access to digital registers
//   02-04-15     yux    removed pif. Changed tcif to be evtc
//   01-09-06     yux    Changed all ../customer to be customer because they are
//                       the same(links) but the later one will not cause
//                       confuse to expanding_path in dll_startup.cxx
//   01-08-17     ming   LTXun17586: -hwtc switch description added.
//   01-07-06     yux    Added start of special TPA process to reboot dpro for
//                       Fusion HF tester
//   01-04-23     ming   LTXun16350: Enable Eim for simulators.
//   01-01-18     vas    Added VX4 digital crate type
//   00-11-02     bkd    LTXun12628: fixed bug handling of -suntc if -suntc was
//                          last argument passed in to us
//   00-03-23     jhj    LTXun09821: Changed to call new rm_shm script.
//   00-02-18     jhj    LTXun07690: Changed EIM_PROC to allocate its own tcid.
//   00-01-10     jhj    LTXun07690: Changed to allow simulation of SUN TCs.
//   99-11-29     bji    Added -user_name, -purify, -purecov,
//                       -quantify, and -setdisplay from restart_tester
//   99-08-24     yux    Correct the errors in the arguments processing
//   99-05-28     alam   Added logging capabilities in handleTerm()
//   99-05-18     alam   Added -crash, -hang and -comment switches
//                       Robustness/MTBF
//   99-02-18     zim    Added creation of nic_host file.
//   98-10-06     cheil  Fixed bug with restart event in the tester_log. The
//                       os path being logged was incorrect when in a LTXHOME
//                       environment (bug id LTXun00590)
//   98-04-19     zim    Ripped out Apollo stuff, added handling of new
//                       enVision++ nic processes. General cleanup.
//   98-03-24     jrm    Modified to support new utlio process.
//   98-02-13     amit   Fixed a bug which sets the path for nic processes
//                       to the path specified by option -ltx_path if
//                       -ltx_path is used after -[ nic processes] option.
//   98-02-06     amit   Added on ability to set LTXHOME for nic processes
//   98-01-27     cheil  Modified access attributes to "tester_log" and
//                       ".log_defaults" files.
//   97-11-13     cheil  Added support to tester_log files.
//   97-10-02     bnk    Cleanup pifcomm.  Fixed for ltx_path and user
//                       specified path to point to pifcomm not pif.
//   97-03-17     lembo  Added several new signals to catch and handle.
//                       If nicmond dies then it terminates correctly.
//   96-12-02     willr  Changes so it uses pifcomm instead of pif
//   96-04-26     bnk    Added new nic process, pif.
//   96-04-18     rjn    SPR#8057: Added code in main to delete
//                         /ltx/testers/name/ports directory and create
//                         clean copy.
//   96-03-15     alam   Added support for Qterm
//   96-02-20     shm    Changed the wording of the terminating message.
//   11-Apr-95    dano   SPR 6867 - Change working directory to /tmp.
//   11-Apr-95    dano   Changed devif path to /ltx/com/devif_main.
//   95-Feb-21    rtp    If DISPLAY defined, pass it to the tcif
//                       -display will override it
//                       pass -nst[art_tm_sims] to tcif
//                       change ltx_testers path if -ltx_path
//   14-Feb-95    dano   Happy Valentine's and added -rmlink switch.  Removed
//                           ability to specify tc path (use tcif args instead).
//   95-Feb-07    rtp    Modified get args to take -di[splay_name] <display_name
//                       -ltx[_path] <ltx_path> -t[ester] -v[erbose]
//   23-Jan-95    dano   Modified for merge (use /ltx/com).  Added support for
//                           specifying the tc simulator's path.
//   10-Jan-95    dano   Split 'kill code' to 'terminator.c'.
//    6-Jan-95    dano   Removed message pad support (watch should handle the
//                           startup messages).
//   10-Oct-94    dano   Added message pad support.  Added capability to kill
//                           nicmond and other NIC processes.
//   30-Sep-94    dano   Made nicmond change childrens' names to indicate what
//                           tester they are running.
//   29-Sep-94    dano   Added '-nr' switch.
//   28-Sep-94    dano   Added handler support for SIGINT and SIGQUIT.
//   13-Sep-94    dano   Changed to use buildInfo().
//   27-Jan-94    dano   Created.
////////////////////////////////////////////////////////////////////////////////

////////// To Do:
// - See if we can get a -p equivalent working.  Remember we had trouble because
//   it was the status of the xterms, not the nic proceses, that nicmond was
//   watching.

////////// Includes:
#include <filesystem>
#include <fstream>
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <errno.h>
#include <sys/errno.h>
#include <sys/file.h>
#include <stdarg.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <netdb.h>
#include <pwd.h>
#include <sys/param.h>
#include <sstream>

#include "include/util.h"
#include "include/build_version.h"
#include "include/calendar.hxx"
#include "include/ltx_names.h"
#include "include/strlib.h"
#include "classlib/hstring.hxx"
#include "classlib/tester.hxx"
#include "mtplib/mtbf_log.hxx"
#include "mtplib/mtp_find_file.hxx"
#include "mtplib/evxLDLibPath.hxx"
#include "nic_util.h"
#include "nic_cmds.h"
#include <boost/filesystem.hpp>
#include <boost/xpressive/xpressive.hpp>
#include <boost/interprocess/sync/named_recursive_mutex.hpp>
#include <string>
#include <atomic>
/***********hnalband: SPR164770*************/
#include <evxa/EVXA.hxx>
#include "cosmlib/file/FileUtil.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cap/worker/server/CapServer.h"
#include "cap/worker/capconnect/RootNavigator.h"
#include <thread_common.hxx>
#include <mtplib/mtp_client.hxx>
#include <include/tc_main.ph>
#include <ev_CriticalRegion.hxx>
#include "optionscfg/Options.h"
/******************************************/
#include <ErrorPublisherImpl.h>
#include <StatePublisherImpl.h>
#include <StreamPublisherImpl.h>
#include <IOStreamManagerImpl.h>
#include <TesterSessionImpl.h>

#include "comm_utils/TesterHost.h"
#include "comm_utils/TraceLog.h"
#include "CmiServerMonitor.h"

#include "single_instance/SingleInstance.h"


using namespace std;
//hnalband: SPR164770
using namespace LTXC;
namespace xpr = boost::xpressive;

namespace fs = std::filesystem;

////////// Defines:
#define MAXARGS 30  // Arbitrary maximum number of arguments.
#define RETRIES 10
#define STR_BUFF_SIZE 512

// license environemnt variables
#define MAXVARS 50
#define MAXLINE MAXNAMELEN+MAXPATHLEN

#define ltxenv_file "ltx_tester_environment"
//#define XTERM  "/usr/vue/bin/xterm"
//#define RM     "/usr/bin/rm"
//#define LN     "/usr/ucb/ln"  // not used?
#define PSPATH "/bin/ps"      // Absolute path to SYS V ps command.

#define ROOT_UID 0 //super user uid
#define CHECK_PROCESS 0
#define PROCESS_IS_TOAST -1

////////// Global Vars:

// The following enumeration controls what gets printed to stderr depending on
// if the '-verbose' switch was set.  Typically, only errors and a terse set
// of status messages get printed when the '-verbose' switch is not passed in.
enum printRestrictions { eAlways=0, eVerboseOnly, eVerboseOnlyNoTimeStamp };

// The following enumeration contains all types of systems started by nicmond.
typedef enum { eSimulator=0, eTester} sysTypes;

sysTypes whatItIs = eSimulator; // Will be set with type of system.  Default is sim.

extern void utlnicMain(int argc, char *argv[]);
extern void utlioMain(int argc, char *argv[]);

extern void recordSelectFd(int size, const fd_set *fdset);

//hnalband: SPR164770
extern int tcid_arg;                   /* Passed in from envif... parsed in tc_get_args */
extern pid_t envif_pid[3];

extern atomic_bool utlnic_ready;

/********************************************************************************************************/ 
/*hnalband: SPR164770*/
/*Do not need all these but can should keep not to get undefined reference errors from libevtc_thread.so*/
/********************************************************************************************************/
boolean ev_CriticalRegion::enter_flag	  = ev_False;
boolean ev_CriticalRegion::reset_flag	  = ev_False;
int ev_CriticalRegion::nest_level	  = 0;
EV_EXIT_FUNC ev_CriticalRegion::exit_func = NULL;

char *unison_tester_name = NULL;
boolean unison_connect_to_dataviewer = false;


void envision_session_init(int, int)
{
}

void envision_evtc_exec_init()
{
}

int tr_main(int, char**)
{
    return 0;
}

void preExit()
{
}


/***************************************************************************/

///////////////////////////////////////////////////////////////////////////////
// The following enumeration and arrays define the NIC processes that nicmond
// will spawn.  To add a NIC process, add an entry in the enum definition,
// then add appropriate initializations for the nicNames and nicPaths arrays
// to the initProcInfo function.
//
// NOTE: The ordering of this enumeration determines the startup sequence of
// the processes.  Since utlnic and utlio are used to manage communication
// between the other processes, they should be started first.
//
//  - make utlnic the first one to start
enum { cNicif=0, cUtlio, cInterrupt,
       cQterm_1, cQterm_2, cUtlInv, cUtlrt, cFaproc, cTad, MAXCHILDREN };

// Initializations of the following arrays have been moved to the initProcInfo
// function to avoid the need to keep the array declarations in synch...
static char *nicNames[MAXCHILDREN];
static char *nicPaths[MAXCHILDREN];

// Initialization of global variables sent through restart_tester TesterOptions
static char logname[MAX_PNAME]="";
static char extm_path[MAX_PNAME]="";
static char cxvar_path[MAX_PNAME]="";
static char extm_dbg[100]="";//should be a number so 100 chars more than enough
static char setdisplay[MAX_PNAME]="";
// zim 4/98 - Replaced the old "...Args" arrays and "...Count" variables for
// each child process with the following arrays.  This will allow the argument
// lists to be accessed while looping over the child processes...
static char *nicArgs[MAXCHILDREN][MAXARGS];
static int nicArgCounts[MAXCHILDREN];

// pids of child processes.  Zero usually indicates a dead process...
static int pid[MAXCHILDREN];
static int gempid = 0;

// If TRUE don't start the process...
static int dontStartMe[MAXCHILDREN];

// Turn on Debug switch for the process
static int debugMe[MAXCHILDREN];

//
// end of process information arrays
///////////////////////////////////////////////////////////////////////////////

static char *ltx_path = (char *) ltx_transform_path("/opt/ltx/ltx_os");
static char *ltx_com  = (char *) ltx_transform_path("/opt/ltx/ltx_os/com");
static char *ltx_bin  = (char *) ltx_transform_path("/opt/ltx/ltx_os/customer/bin");
//static char *ltx_lib_hss  = (char *) ltx_transform_path("/opt/ltx/ltx_os/lib");
static const char *ltx_lib_hss  = "/opt/EDTpcd";

//envision library - also check the "tester type" sub dir
static const char *ltx_env_lib  = "customer/lib";
//cadence library - also check the sim/tester sub dir
static const char *ltx_cad_lib  = "lib";
static const char *ltx_cx_lib = "ovi/lib";

static const char* testertype = NULL;
static FILE *logfp;        // Log file.
static const char *ltx_defaults = ltx_transform_path("/opt/ltx/ltx_os/defaults");
static char *gem_ppdir = NULL;

static char testerName[MAX_PNAME]=SIMULATOR, // Default.
            hostName[256]="",
            hostfileName[MAX_PNAME];

static int noResurrect=FALSE, // Force nicmond to not restart children.
           verbose=FALSE,     // Verbosity level.
           removeLink=FALSE,  // Remove /ltx/testers link when done if true.

           newUtlioPath=FALSE,     	  // TRUE if utlio path is user-specified.
           newInterruptPath=FALSE, 	  // TRUE if interrupt path is user-specified.
           newQterm_1Path=FALSE,   	  // TRUE if qterm_1 path is user-specified.
           newQterm_2Path=FALSE,   	  // TRUE if qterm_2 path is user-specified.
           newFaprocPath=FALSE,       	  // TRUE if faproc path is user-specified.
           newEvTcPath=FALSE,      	  // TRUE if evtc path is user-specified.
           newUtlrtPath=FALSE,      	  // TRUE if utlrt path is user-specified.
           newGemPath=FALSE,      	  // TRUE if gem path is user-specified.
           newTadPath=FALSE,        	  // TRUE if tad path is user-specified
           crash_report=FALSE,     	  // TRUE if -crash is specified
           hang_report=FALSE,      	  // TRUE if -hang is specified
           comment_report=FALSE,    	  // TRUE if -comment is specified, used to track the switch
           comment_report_generate=FALSE, // TRUE if -comment is specified, used to generate report
           cx_tester=FALSE;               // TRUE if -cx is specified

HString comment_string;            //comment to write to the log file

static int watchFD=STDERR_FILENO; // FD to print to the desktop.
static int process_gem_config_file = TRUE;  // Need to process gem_config file

//qterm related globals
static char qterm_1_port[128]="ILLEGAL_1",qterm_2_port[128]="ILLEGAL_2";

//for socket communication with terminator
static SOCK_IPC nicSock;
static pthread_t nic_main_tid;
static pthread_t nic_server_tid;
void start_nicmond_server_thread();
static void destroy_nicmond_server();

////////// Prototypes:
static void initProcInfo();
static void procArgs(int, char *argv[]);
static void allocCopy(char **dest, const char *source);
static int getNicProcLTXPATH(char **dest, char *name);
static void copyArg(char *args[], const char *source, int *count);
static void loadArgs(const char *in, char *args[], int *count);
static void log(enum printRestrictions, const char *format, ...);
static void check_path();
static void check_ld_library_path();
static void check_ltx_environment();
static void check_environment();
static void check_gem_env();
static void PrintArgs();
static void cleanup_session();
static void cleanup_externalbus();
static bool checkDirPresent(const char* dirPath);
extern "C" { static void cleanup(); }
extern "C" void cleanup_utlnic(int exitStatus, int dumpCore, bool doExit);


///////////////////////////////////////////////////////////////

    /*-h- static void PrintArgs()
 *
 *  This function prints all available switches
 */

static void    PrintArgs()
{

    fprintf(stderr, "Usage:\n  utlmon <options> <tester>\n");
    fprintf(stderr, "Options:\n");
    fprintf(stderr, "  -t[ester] testerName\n");
    fprintf(stderr, "      - Set the tester name to testerName.  This will also add the flags\n");
    fprintf(stderr, "        '-t testerName' to the invokation arguments for each NIC process.\n");
    fprintf(stderr, "        The default is 'sim'.\n");
    fprintf(stderr, "  -nst[art_tm_sims]\n");
    fprintf(stderr, "      - Do not start the TM simulators automatically.\n");
    fprintf(stderr, "  -ltx[_path] /ltx pathName\n");
    fprintf(stderr, "      - Use pathName instead of the default '/ltx' for the path to each NIC process.\n");
    fprintf(stderr, "  -dis[play_name] Xterm display name\n");
    fprintf(stderr, "      - Display pads on this display, not the host.\n");
    fprintf(stderr, "  -v[erbose]\n");
    fprintf(stderr, "      - Maximum verbosity.\n");
    fprintf(stderr, "  -nr\n");
    fprintf(stderr, "      - Force utlmon to not resurrect killed children.\n");
    fprintf(stderr, "  -rmlink\n");
    fprintf(stderr, "      - Force utlmon to remove /ltx/testers link when exiting.\n");
    fprintf(stderr, "  -[utlnic | utlio | interrupt | faproc | utlinv | utlrt | tad ] [path]\n");
    fprintf(stderr, "      - Specify alternate path for nic processes (default /ltx/com).\n");
    fprintf(stderr, "        Example: \"utlmon -utlio /user/fonzie/temp/utlio\".\n");
    fprintf(stderr, "  -[utlnic | utlio | dlog | interrupt | faproc | utlinv | utlrt | tad ]a[rgs] <\"> [arg] <arg> <arg> <...> <\">\n");
    fprintf(stderr, "      - Specify additional arguments to pass to child processes.  Multiple\n");
    fprintf(stderr, "        arguments must be quoted.  Example: 'utlmon -utlnica \"-x -g -q\" '\n");
    fprintf(stderr, "        passes the ficticious arguments -x, -g, and -q to utlnic.\n");
    fprintf(stderr, "  -n[utlnic | utlio | dlog | interrupt | faproc | utlinv | utlrt | tad ]\n");
    fprintf(stderr, "      - Specify that a particular nic process should not be started by\n");
    fprintf(stderr, "        utlmon.  Example: 'utlmon -nutlinv' will start everything except\n");
    fprintf(stderr, "        the utlinv.\n");
    fprintf(stderr, "  -cr[ash]\n");
    fprintf(stderr, "      - Generate crash report in the tester_log file.\n");
    fprintf(stderr, "  -ha[ng]\n");
    fprintf(stderr, "      - Generate hang report in the tester_log file.\n");
    fprintf(stderr, "  -co[mment] \"Some comments\"\n");
    fprintf(stderr, "      - Enter the comments in the tester_log_detail file.\n");
    fprintf(stderr, "  -extm_path Path to extm directory for debugging purposes \n");
    fprintf(stderr, "  -extm_ddg Debug value to pass to tc_sun \n");
    fprintf(stderr, "      - Must be a number. Will open extm_wrappers.dbg \n");
    fprintf(stderr, "        and set extm_dbg flag in wrappers\n");
}


////////////////////////////////////////////////////////////////////////////////
/*-h- static void allocCopy(char **dest, char *source)
 *
 *  Allocate memory and copy a string from 'source' to 'dest'.
 */

static void allocCopy(char **dest, const char *source)
    {
    if ((*dest = (char *)realloc(*dest, strlen(source)+1)) == NULL)
        {
        log(eAlways, "utlmon:Error: Can't allocate memory.  Bye.\n");
        exit(1);
        }
    strcpy(*dest,source);
    }


static void newCopy(char **dest, const char *source)
{
	delete [] *dest;
	*dest = new char[strlen(source)+1];

    strcpy(*dest, source);
}


////////////////////////////////////////////////////////////////////////////////

/*-h- static void initProcInfo()
 *
 *  This function fills the nicName and nicPath arrays with the process names
 * and default paths for the programs to be executed by each child process.
 */

//no need to setup default path, - yux 11/22/2002
static void initProcInfo()
    {
    for(int i = 0; i < MAXCHILDREN; i++)
      {
        // command-line args will be added starting at array element 1.
        // (process name will be placed in element 0 later on.)
        nicArgCounts[i] = 1;
        dontStartMe[i] = FALSE;
        debugMe[i] = FALSE;
      }

    // Don't autostart the utlrt
    dontStartMe[cUtlrt] = TRUE;

    allocCopy(&(nicNames[cNicif]), "utlnic");
    allocCopy(&(nicNames[cUtlio]), "utlio");
    allocCopy(&(nicNames[cInterrupt]), "ev_interrupt_daemon");
    allocCopy(&(nicNames[cQterm_1]), "qterm_1");
    allocCopy(&(nicNames[cQterm_2]), "qterm_2");
    allocCopy(&(nicNames[cFaproc]), "faproc");
    allocCopy(&(nicNames[cUtlInv]), "utlinv");
    allocCopy(&(nicNames[cUtlrt]), "utlrt");
    allocCopy(&(nicNames[cTad]), "tad" );
    }



static int handleTermFlag = 0 ; /**<   \var flag indicating cleanup/terminator handler should be called */
static int handleTermSignal = 0 ; /**< \var signal that invoked the cleanup handler */
static int handleTermPidSrc = 0 ; /**< \var signal was sent from this process */

/*-h- static void handleTerm(int signal)
 *
 *  Below is the signal handler.  It exits with the signal
 *  number passed to the calling program via the exit() call.
 */
extern "C"
{

static void handleTerm(int signal, siginfo_t* sig_info, void *)
{
  // flag the main loop to call handleTerm
  // rather than try and execute alot of code from within a
  // signal handler
  //
  // not the best way, but the simplest way of patching this up
  // until we get a mandate to fix this properly
  remove( (std::string("/tmp/ltxc_crash_logs/")+testerName+"_TotalView.txt").c_str() );
  handleTermFlag = 1 ;
  handleTermSignal = signal ; // save the signal that invoked us
  if( sig_info != NULL )
    handleTermPidSrc = sig_info->si_pid ; // save the pid that killed us
  else
    handleTermPidSrc = getpid() ; // was a signal sent to ourselves
}

/**
 * When the program receives a signal, this routine will be
 * called after the 'wait' system call is interrupted.  Some
 * system calls DO NOT work the same way(or at all) when called
 * from the context of a signal handler, rather than being
 * called from the executing user process
 * @param signal
 */
static void handleTerm_routine(int signal)  // Don't need to pass in signal ??
    {
      handleTermFlag = 0 ; // reset the flag

    int i = 0,j = 0;
    char tmp[PATH_MAX] {}, buffer[PATH_MAX] {};
    string comment;
    STS sts {};

    log(eVerboseOnlyNoTimeStamp, "\n"); //new line before the timestamp

      // extract the name of executable that sent us the termination signal
      snprintf(tmp, sizeof(tmp), "/proc/%d/exe", handleTermPidSrc) ;
			// SPR 163790
			size_t readSize = readlink(tmp, buffer, sizeof(buffer) );
			if ( readSize == -1)
      {
        char szError[1024];
        log(eAlways, "utlmon reading of %s for readlink failed errno = %d(%s)\n", tmp, errno, strerror_r(errno, szError, 1024)) ;
      }
      else
			{
				buffer[readSize] = 0x0;
        log(eAlways, "utlmon %d process %s(%d) sent signal %d\n", getpid(), buffer, handleTermPidSrc, handleTermSignal) ;
			}

    //also use the function to handle terminating on command
    if (signal >= 0)
        log(eVerboseOnly, "utlmon: Just caught signal [%d].  Killing children then exiting.\n",
            signal);
    else //command on socket
        {
        log(eVerboseOnly, "utlmon: Just got terminate command. Killing children then exiting.\n");
        //kill the main thread first, otherwise it will handle child termination
        pthread_cancel(nic_main_tid);
        pthread_join(nic_main_tid, (void **)0);
        }

    if (signal >= 0 && signal != SIGTERM)
	{
	//add logging capabilities
        char *sig_buf = (char *)evx_signal_name(signal);

	log_event(testerName, "crash", sig_buf, "utlmon", ltx_path, &sts);
	if (!sts.ok())
	    log(eAlways, "%s\n",sts.msg());

	sts.clear();
	comment = string("utlmon received ") + sig_buf + " signal from " + to_string(handleTermPidSrc) + "(" + buffer + ")";
	char *sb_info = short_build_info();
	log_event_detail(testerName, "utlmon", (TEXT*)(sb_info ? sb_info : "no_build_info"), NULL, comment.c_str(), &sts, logname);
	if (!sts.ok())
	    log(eAlways, "%s\n",sts.msg());
	}

    // First, try to clean up the program session if one stil exists
    cleanup_session();
	cleanup_utlnic(0, false, false);

    //kill all children
    int status = 0; // status of child
    for (j=0;j<MAXCHILDREN;j++)
        {
        // Note: We only want to kill a child if it is still alive and valid (ie. not a zombie)
        // The order of the checks here is important!
        // First, we would like to kill a child that was spawned by nicmond.
        // Second, check if the target child is alive and can be killed with a signal.
        if (pid[j]>0 && kill(pid[j],CHECK_PROCESS ) != PROCESS_IS_TOAST)
            kill(pid[j],SIGTERM);
        }

    log(eVerboseOnly, "utlmon:Waiting for processes to die...\n");
    log(eVerboseOnly, "(waiting up to 10 seconds ");
    //3 second does not seem to be enough, we can wait 10 second here, and in terminator.c, do not wait
    BOOL wait = FALSE;
    for (i = 0; i < 10; i++)
        {
        wait = FALSE; //for each loop check
        for (j=0;j<MAXCHILDREN;j++)
            {
            if (pid[j]>0) // Only try test a child if it is still alive.
                {
                // call waitpid() here to check on the child status and to free it if it becomes zombie!!!
                if (waitpid(pid[j], &status, WNOHANG) != pid[j] && kill(pid[j], CHECK_PROCESS ) != PROCESS_IS_TOAST) //this child still alive, wait 1 second and try again
                    {
                    wait = TRUE;
                    break;
                    }
                }
            }
        if (wait)
            {
            sleep(1);
            log(eVerboseOnlyNoTimeStamp, ". ");
            }
        else
            break; //done
        }

    // After 10 seconds have passed, it there is still some processes alive as indicated in wait status
    // we need to hard kill those processes. Left over shared memory associated with these processes
    // will be removed later.
    if (wait)
        for (j=0;j<MAXCHILDREN;j++)
            if (pid[j]>0 && kill(pid[j], CHECK_PROCESS ) != PROCESS_IS_TOAST)
                {
                //log(eVerboseOnlyNoTimeStamp, "\nchild (%d) did not just want to die. Hard kill it with SIGKILL.\n", pid[j]);
                kill(pid[j], SIGKILL);
                }

    log(eVerboseOnlyNoTimeStamp, " done!)\n");

    //make sure all children processes die before cleanup the tester/simulator stuff
    if (hostfileName[0] != '\0')
        {
        if (unlink(hostfileName) != 0)
            {
            char szError[1024];
            log(eVerboseOnly, "\nutlmon:Warning: Could not remove hostname file (%s).\n     Error: %s.\n",
                hostfileName, strerror_r(errno, szError, 1024));
            }
        }

    if (signal < 0) //message
        {
        //close server
        destroy_nicmond_server();
        }

    if ((whatItIs == eSimulator) && removeLink)
        {
        //removed the code in nicmond to remove the simulator link, which is done in 'restart_tester' script at the end
        //of kill only, the reason is after nicmond terminates, terminator itself (or some child process if hasn't died yet)
        //may still needs to refer to the simulator, if we removed the link here, it may generate error messages says can not
        //access the simulator.
        //the only problem with removing the code here is that if nicmond terminates not because of restart tester (-k), but
        //because user kill it directly (using sinal etc), the simulator link will not be removed, but since we don't support
        //that, shouldn't be a big issue. - yux 04/09/2004
        /*snprintf(string, sizeof(string), RM" %s/testers/%s", ltxhome(), testerName);
        log(eVerboseOnly, "utlmon:Attempting to remove $LTXHOME/testers/%s link. Running [%s]\n",
            testerName, string);
            system(string);    // Remove tester link
        */
        }

    //this message is moved into terminator.c after where everything is cleaned up
    //log(eAlways, "\n%s %s terminated on node: %s.\n", (whatItIs ? "Tester" : "Simulator"),
    //    testerName, hostName);

    if (signal >= 0)
        {
        //join the other thread, note we won't predict which thread will get the signal
        if (pthread_equal(pthread_self(), nic_main_tid))
            {
            pthread_cancel(nic_server_tid);
            pthread_join(nic_server_tid, (void **)0);
            }
        else
            {
            pthread_cancel(nic_main_tid);
            pthread_join(nic_main_tid, (void **)0);
            }
	log(eAlways, "utlmon exitting from signal %d\n", signal) ;
        exit(signal);
        }
    //if it's not on signal, don't exit, let the caller exit

    log(eAlways, "utlmon exitting\n") ;
    }
}

// Exit the process
void exitUtlmon()
{
    handleTerm(-1, NULL, NULL); //pass -1 because it's not a signal
}

////////////////////////////////////////////////////////////////////////////////
/*-h- static void copyArg (char *args[], char *source, int *count)
 *
 *  This function inserts the string 'source' into the argument
 *  list 'args'. It inserts it at index 'count'.  The argument
 *  at location 'count'+1 is initialized to (char *)0.  'count' is updated
 *  to reflect the additional arguments.
 */

static void copyArg (char *args[], const char *source, int *count)
    {
    if ((args[*count] = (char *)realloc(args[*count],strlen(source)+1)) == NULL)
        {
        log(eAlways, "utlmon:Error: Can't allocate memory (copyArg).  Bye.\n");
        exit(1);
        }
    strcpy(args[*count],source);
    (*count)++;
    args[*count]=(char *)0;
    }


////////////////////////////////////////////////////////////////////////////////
/*-h- static void loadArgs(char *in, char *args[], int *count)
 *
 *  This function breaks the string 'in' up into its component tokens.  Valid
 *  separators between tokens are the space character and the tab character.
 *  The tokens are inserted into the argument list 'args'.  'count' is updated
 *  to reflect the increased number of arguments.
 */

static void loadArgs(const char *in, char *args[], int *count)
    {
    char buf[200], *token;
    char* l;
    strcpy(buf,in);
    token=strtok_r(buf, " \t", &l);
    while (token != NULL)
        {
        copyArg(args, token, count);
        token=strtok_r(NULL, " \t", &l);
        }
    }


////////////////////////////////////////////////////////////////////////////////
/*-h- static int spawnChild(char *program, char *args[])
 *
 *    This function spawns a new program.  The path of the
 *  program to be run is passed in the string 'program'.  The
 *  argument list 'args' is passed to the program.
 *    Returns the pid of the child process.
 */

static int spawnChild(char *program, char *args[])
    {
    int tpid, j=1;

    log(eVerboseOnly, "utlmon:Running [ %s ", program);
    while (args[j]!=(char *)0)
        log(eVerboseOnlyNoTimeStamp, "%s ", args[j++]);
    log(eVerboseOnlyNoTimeStamp, "]\n");

    switch (tpid=fork())
        {
        case -1:                               // Error
            log(eAlways, "utlmon:Error: Can't fork child [%s].  Bye.\n", program);
            exit(1);
            // break;   //Unreachable
        case 0:                                 // Child
            //note here: evtc I/O redirection is moved into evtc code itself (in evtc_main.cxx)
            //this way we have better control where it's I/O goes
            execv(program,args);
            _exit(1);
            // break;    //Unreachable
        }
    return(tpid);
    }


void *utlnicThread(void *arg)
{
	int argc;
	for (argc = 0; nicArgs[cNicif][argc]; ++argc);
		;

	utlnicMain(argc, nicArgs[cNicif]);
	return 0;
}


void *utlioThread(void *arg)
{
	int argc;
	for (argc = 0; nicArgs[cUtlio][argc]; ++argc);
		;

	utlioMain(argc, nicArgs[cUtlio]);
	return 0;
}


//hnalband: SPR164770
extern bool init_thread();
void utlinvMain(int argc, char *argv[])
{
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << __LINE__ << " start" << endl;
    pthread_setname_np(pthread_self(), "utlinvMain");
    MTP_Client::SetSessionType(EVX_NO_SESSION_TYPE);
    tc_get_args(argc,argv);  // Need to get tester name etc anyways.

    EVXA::initEnv();  // This needs to be called before CUSTOMER_DIR is used.
    Cosmos::BaseException::defineProductName("UNISON");
    std::string custDir(Cosmos::EnvAccess::getStr("CUSTOMER_DIR","/ltx"));
    if (tcid_arg != 0) 
        Cosmos::FileUtil::setSessionId(tcid_arg);

    Cosmos::FileUtil::setSessionName(stgcore::CommUtils::TesterHost::getBaseTesterName(sim_tester_name));
    // Force $DMD to point to $CUSTOMER_DIR/SiteConfig
    Cosmos::EnvAccess::putStr((custDir+"/SiteConfig"),"DMD");

    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << __LINE__ << " single instance" << endl;
    {
        // Serialize the CapServer::Startup API as it eventually calls _resync and that causes significant delays if multiple processes are doing it at once
        stgcore::SingleInstance single(Cosmos::FileUtil::getSessionName() + " CapServer");
        while (!single.isSingle()) {
            stgcore::CommUtils::TraceLog::info(__FUNCTION__) << __LINE__ << " isSingle yet?" << endl;
            usleep(100000);
        }
        stgcore::CommUtils::TraceLog::info(__FUNCTION__) << __LINE__ << " Cap startup" << endl;
        Cosmos::CapServer::Startup();
        stgcore::CommUtils::TraceLog::info(__FUNCTION__) << __LINE__ << " After Cap startup" << endl;

        // Connect to cmi using the cmiServer config file
        // Same thing is done in utlrt utlrt_main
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
        }
    }

    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "starting CmiServerMonitor" << endl;
    CmiServerMonitor cmiServerMonitor;

    // wait for the utlnic thread to be ready
    while (!utlnic_ready)
        usleep(100000);

    main_thread();
}

void *utlinvThread(void *arg)
{
	int argc;
	for (argc = 0; nicArgs[cUtlInv][argc]; ++argc)
		;

	utlinvMain(argc, nicArgs[cUtlInv]);
	return 0;
}

////////////////////////////////////////////////////////////////////////////////
/*-h- static int getNicProcLTXPATH(char **dest, char *name)
 *
 *  This function search the LTXPATH environment variable represented pathes and
 *  see if the give 'name' file exist, if yes, copy the full path of name into *dest,
 *  and return 1, otherwise return 0
 */
static int getNicProcLTXPATH(char **dest, char *nicname)
    {
    //make a direct call to mtp_find_file, which search LTXPATH and then the passed in PATH
    //a static local storage for result
    static char result[PATH_MAX] = "";
    result[0] = '\0'; //always explicitly initialize it
    //pass "" instead of NULL to mtp_find_file because it requires
    mtp_find_file(result, nicname, "");
    if (*result)
        {
        allocCopy(dest, (char *)result);
        log(eVerboseOnly, "utlmon:Note: %s is started as %s (from LTXPATH)\n", nicname, *dest);
        return 1;
        }
    else
        return 0;
    }


//////////////////////////////////////////////////////////////////////////
/*-h- static void procArgs(int argc, char *argv[])
 *
 *  This function parses the argv list passed to it by main.
 */

static void procArgs(int argc, char *argv[])
    {
    char path[MAX_PNAME];
    int i=0;
    int arg_err = 0;
    int str_len;
    BOOL ltx_path_given = FALSE;

    // currentNicProc indicates which (if any) child process' arguments are
    // currently being processed.  -1 indicates that current argument is a
    // recognized nicmond option and not a child process argument...
    int currentNicProc = -1;

    int arg_num = argc;  //keep record of the original # of arguments

    for (argv++; --argc; argv++,i++)
        {
        str_len = strlen(*argv);
        if (strcmp(*argv, "-nutlnic")==0)
            {
            dontStartMe[cNicif]=TRUE;

            // reset currentNicProc to indicate that we aren't parsing a child
            // process' arguments...
            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if (strcmp(*argv, "-nutlio")==0)
            {
            dontStartMe[cUtlio]=TRUE;
            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if (strcmp(*argv, "-ninterrupt")==0)
            {
            dontStartMe[cInterrupt]=TRUE;
            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if (strcmp(*argv, "-nutlinv")==0)
            {
            dontStartMe[cUtlInv]=TRUE;
            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if (strcmp(*argv, "-nutlrt")==0)
            {
            dontStartMe[cUtlrt]=TRUE;
            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if (strcmp(*argv, "-nqterm_1")==0)
            {
            dontStartMe[cQterm_1]=TRUE;
            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if (strcmp(*argv, "-nqterm_2")==0)
            {
            dontStartMe[cQterm_2]=TRUE;
            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if (strcmp(*argv, "-nfaproc")==0)
            {
            dontStartMe[cFaproc]=TRUE;
            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if (strcmp(*argv, "-ntad")==0)
            {
            dontStartMe[cTad]=TRUE;
            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if (strcmp(*argv, "-nr")==0)
            {
            noResurrect=TRUE;
            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if (strcmp(*argv, "-dfaproc")==0)
            {
            debugMe[cFaproc]=TRUE;
            }
        else if (strcmp(*argv, "-help")==0)
            {
                PrintArgs();
                exit(1);
            }
        else if (strcmp(*argv, "-rmlink")==0)
            {
            removeLink=TRUE;
            currentNicProc = -1;
            comment_report=FALSE;
            }

        else if ((str_len>1)&&(!strncmp(*argv, "-verbose", str_len)))
            {
            verbose=TRUE;
            currentNicProc = -1;
            comment_report=FALSE;
            }

        else if ((str_len>3)&&(!strncmp(*argv, "-nstart_tm_sims", 4 )))
            {
            loadArgs("-nstart_tm_sims", nicArgs[cUtlInv], &(nicArgCounts[cUtlInv]));
            // Tell utlrt that there aren't any tm sims
            loadArgs("-nstart_tm_sims", nicArgs[cUtlrt], &(nicArgCounts[cUtlrt]));
            currentNicProc = -1;
            comment_report=FALSE;
            }
        // If -cx argument we must start evtc with -cx args
        else if (strcmp(*argv, "-cx")==0)
            {
            cx_tester = TRUE;
            loadArgs("-cx", nicArgs[cUtlInv], &(nicArgCounts[cUtlInv]));
            // Not entirely sure what this does, but lets assume utlrt needs it.
            loadArgs("-cx", nicArgs[cUtlrt], &(nicArgCounts[cUtlrt]));
            currentNicProc = -1;
            comment_report=FALSE;
            }

//  Check for an argument after the option

        else if (( argc < 2 ) && (currentNicProc == -1) && (comment_report == FALSE))
            {
            if (!strncmp(*argv, "-", 1))
                {
                fprintf(stderr, "UTLMON>> Error: Option without argument: %s\n", *argv);
                arg_err++;
                }
            else
                {
                fprintf(stderr, "UTLMON>> Assuming -tester %s\n", *argv);
                strcpy(testerName, *argv);
                testertype = "FX1";		// Unison abandoned the tester type but was implemented within the FX1 tester type
                }
            }
        else if ((str_len>1)&&(!strncmp(*argv, "-tester", str_len)))
            {
            argc--;
            strcpy(testerName, *++argv);
            testertype = "FX1";		// Unison abandoned the tester type but was implemented within the FX1 tester type
            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if ((str_len>1)&&(!strncmp(*argv, "-user_name", str_len)))
            {
            argc--;
            strcpy(logname, *++argv);
            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if ((str_len>1)&&(!strncmp(*argv, "-extm_path", str_len)))
            {
            argc--;
            strcpy(extm_path, *++argv);
            currentNicProc = -1;
            comment_report=FALSE;
            }

        else if ((str_len>1)&&(!strncmp(*argv, "-cxvar_path", str_len)))
            {
            argc--;
            strcpy(cxvar_path, *++argv);
            currentNicProc = -1;
            comment_report=FALSE;
            }

        else if ((str_len>1)&&(!strncmp(*argv, "-extm_dbg", str_len)))
            {
            argc--;
            strcpy(extm_dbg, *++argv);
            currentNicProc = -1;
            comment_report=FALSE;
            }

        else if ((str_len>1)&&(!strncmp(*argv, "-setdisplay", str_len)))
            {
            argc--;
            strcpy(setdisplay, *++argv);
            //this specifies the X server
            loadArgs("-setdisplay", nicArgs[cUtlInv], &(nicArgCounts[cUtlInv]));
            loadArgs( (*argv), nicArgs[cUtlInv], &(nicArgCounts[cUtlInv]));

            loadArgs("-setdisplay", nicArgs[cUtlrt], &(nicArgCounts[cUtlrt]));
            loadArgs( (*argv), nicArgs[cUtlrt], &(nicArgCounts[cUtlrt]));

            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if ((str_len>3)&&(!strncmp(*argv, "-display_name", str_len)))
            {
            argc--;
            //this specifies the X term display name for the simulators
            loadArgs("-display_name", nicArgs[cUtlInv], &(nicArgCounts[cUtlInv]));
            loadArgs( (*++argv), nicArgs[cUtlInv], &(nicArgCounts[cUtlInv]));

            loadArgs("-display_name", nicArgs[cUtlrt], &(nicArgCounts[cUtlrt]));
            loadArgs( (*argv), nicArgs[cUtlrt], &(nicArgCounts[cUtlrt]));

            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if ((str_len>3)&&(!strncmp(*argv, "-ltx_path", str_len)))
            {
            ltx_path_given = TRUE;
            argc--;
            newCopy(&ltx_path, (*++argv));

            //convert it to be real path, in case user changes OS while a different tester is
            //running, it won't be affected the running tester
            char real_ltx_path[PATH_MAX] = "";
	    int ct = 0;
            //added check for full path link, we don't care for relative path link (i.e. link to a
            //file under the same directory, e.g. VX500->DNT under /opt/ltx/ltx_os)
            if (((ct = readlink(ltx_path, real_ltx_path, PATH_MAX)) > 0) && (*real_ltx_path == '/'))
                {
		real_ltx_path[ct] = '\0'; //null terminate it since readlink is not POSIX standard (may not be portable)
                newCopy(&ltx_path, real_ltx_path); //real path, not just link
                }
            loadArgs("-ltx_path", nicArgs[cUtlInv], &(nicArgCounts[cUtlInv]));
            loadArgs(  ltx_path,  nicArgs[cUtlInv], &(nicArgCounts[cUtlInv]));

            loadArgs("-ltx_path", nicArgs[cUtlrt], &(nicArgCounts[cUtlrt]));
            loadArgs(  ltx_path,  nicArgs[cUtlrt], &(nicArgCounts[cUtlrt]));

            snprintf(path, sizeof(path), "%s/testers", ltx_path );
            newCopy(&LTX_TESTERS, path );

            snprintf(path, sizeof(path), "%s/com", ltx_path );
            newCopy(&ltx_com, path );

            snprintf(path, sizeof(path), "%s/customer/bin", ltx_path );
            newCopy(&ltx_bin, path );

            //ltx_lib is setup separately now

            currentNicProc = -1;
            comment_report=FALSE;
            }

        else if (strcmp(*argv, "-utlio")==0)
            {
            argc--;
            allocCopy(&nicPaths[cUtlio], (*++argv));
            newUtlioPath=TRUE;
            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if (strcmp(*argv, "-interrupt")==0)
            {
            argc--;
            allocCopy(&nicPaths[cInterrupt], (*++argv));
            newInterruptPath=TRUE;
            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if (strcmp(*argv, "-utlinv")==0)
            {
            argc--;
            allocCopy(&nicPaths[cUtlInv], (*++argv));
            newEvTcPath=TRUE;
            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if (strcmp(*argv, "-utlrt")==0)
            {
            argc--;
            allocCopy(&nicPaths[cUtlrt], (*++argv));
            newUtlrtPath=TRUE;
            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if (strcmp(*argv, "-tad")==0)
            {
            argc--;
            allocCopy(&nicPaths[cTad], (*++argv));
            newTadPath=TRUE;
            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if (strcmp(*argv, "-qterm_1")==0)
            {
            argc--;
            allocCopy(&nicPaths[cQterm_1], (*++argv));
            newQterm_1Path=TRUE;
            currentNicProc = -1;
            comment_report=FALSE;
            }
        else if (strcmp(*argv, "-qterm_2")==0)
            {
            argc--;
            allocCopy(&nicPaths[cQterm_2], (*++argv));
            newQterm_2Path=TRUE;
            currentNicProc = -1;
            comment_report=FALSE;
            }

        else if (strcmp(*argv, "-faproc")==0)
            {
            argc--;
            allocCopy(&nicPaths[cFaproc], (*++argv));
            newFaprocPath=TRUE;
            currentNicProc = -1;
            comment_report=FALSE;
            }

        else if (strcmp(*argv, "-ppdir")==0)
	    {
	    argc--;
	    allocCopy(&gem_ppdir, (*++argv));
	    currentNicProc = -1;
	    comment_report=FALSE;
	    }
        else if ((str_len>6)&&(!strncmp(*argv, "-utlnicargs", str_len)))
            {
            argc--;
            loadArgs(*++argv, nicArgs[cNicif], &(nicArgCounts[cNicif]));
            currentNicProc = cNicif;
            comment_report=FALSE;
            }
        else if ((str_len>6)&&(!strncmp(*argv, "-utlioargs", str_len)))
            {
            argc--;
            loadArgs(*++argv, nicArgs[cUtlio], &(nicArgCounts[cUtlio]));
            currentNicProc = cUtlio;
            comment_report=FALSE;
            }
        else if ((str_len>5)&&(!strncmp(*argv, "-interruptargs", str_len)))
            {
            argc--;
            loadArgs(*++argv, nicArgs[cInterrupt], &(nicArgCounts[cInterrupt]));
            currentNicProc = cInterrupt;
            comment_report=FALSE;
            }
        else if ((str_len>5)&&(!strncmp(*argv, "-utlinvargs", str_len)))
            {
            argc--;
            loadArgs(*++argv, nicArgs[cUtlInv], &(nicArgCounts[cUtlInv]));
            currentNicProc = cUtlInv;
            comment_report=FALSE;
            }
        else if ((str_len>5)&&(!strncmp(*argv, "-utlrtargs", str_len)))
            {
            argc--;
            loadArgs(*++argv, nicArgs[cUtlrt], &(nicArgCounts[cUtlrt]));
            currentNicProc = cUtlrt;
            comment_report=FALSE;
            }
        else if ((str_len>4)&&(!strncmp(*argv, "-tadargs", str_len)))
            {
            argc--;
            loadArgs(*++argv, nicArgs[cTad], &(nicArgCounts[cTad]));
            currentNicProc = cTad;
            comment_report=FALSE;
            }
        else if ((str_len>8)&&(!strncmp(*argv, "-qterm_1args", str_len)))
            {
            argc--;
            loadArgs(*++argv, nicArgs[cQterm_1], &(nicArgCounts[cQterm_1]));
            currentNicProc = cQterm_1;
            comment_report=FALSE;
            }
        else if ((str_len>8)&&(!strncmp(*argv, "-qterm_2args", str_len)))
            {
            argc--;
            loadArgs(*++argv, nicArgs[cQterm_2], &(nicArgCounts[cQterm_2]));
            currentNicProc = cQterm_2;
            comment_report=FALSE;
            }
        else if ((str_len>5)&&(!strncmp(*argv, "-faprocargs", str_len)))
            {
            argc--;
            loadArgs(*++argv, nicArgs[cFaproc], &(nicArgCounts[cFaproc]));
            currentNicProc = cFaproc;
            comment_report=FALSE;
            }
	else if ((str_len>2)&&(!strncmp(*argv, "-crash",str_len)))
	    {
            crash_report=TRUE;
	    currentNicProc = -1;
	    comment_report=FALSE;
	    }

	else if ((str_len>2)&&(!strncmp(*argv, "-hang",str_len)))
	    {
            hang_report=TRUE;
	    currentNicProc = -1;
	    comment_report=FALSE;
	    }

	else if ((str_len>2)&&(!strncmp(*argv, "-comment",str_len)))
	    {
	    if (i+1 >= arg_num)
		{
		arg_err++;      // argument missing
		fprintf(stderr, "UTLMON>> Error: argument missing for -comment\n");
		}
	    else
		{
		comment_report=TRUE;
		comment_report_generate=TRUE;
		argc--;
		comment_string += (*++argv);
		comment_string += " ";
		}
	    currentNicProc = -1;
	   }

        else if (currentNicProc != -1)
            {
            // if the current argument is not recognized as part of a valid
            // nicmond option, but the last argument processed was part of a
            // child process option, we assume that the current argument
            // should be passed on to that child process as well...
            loadArgs(*argv, nicArgs[currentNicProc],
                     &(nicArgCounts[currentNicProc]));
            }
	else if (comment_report)
	    {
	    comment_string += *argv;
	    comment_string += " ";
	    }
        else if (!strncmp(*argv, "-", 1))
            {
            arg_err++;      // Unknown option
            fprintf(stderr, "UTLMON>> Error: Unknown option: %s\n", *argv);
            }
        else                // Unknown argument.
            {
            arg_err++;
            fprintf(stderr, "UTLMON>> Error: Argument without option: %s\n", *argv);
            }
        }

    if ( arg_err )
        {
        PrintArgs();
        exit(1);
        }

    //take care of ltx_path
    if (!ltx_path_given)
        {
        //convert it to be real path, in case user changes OS while a different tester is
        //running, it won't be affected the running tester
	char real_ltx_path[PATH_MAX] = "";
	int ct = 0;
        //added check for full path link, we don't care for relative path link (i.e. link to a
        //file under the same directory, e.g. VX500->DNT under /opt/ltx/ltx_os)
        if (((ct = readlink(ltx_path, real_ltx_path, PATH_MAX)) > 0) && (*real_ltx_path == '/'))
            {
	    real_ltx_path[ct] = '\0'; //null terminate it since readlink is not POSIX standard (may not be portable)
            newCopy(&ltx_path, real_ltx_path); //real path, not just link
            }

        loadArgs("-ltx_path", nicArgs[cUtlInv], &(nicArgCounts[cUtlInv]));
        loadArgs(  ltx_path,  nicArgs[cUtlInv], &(nicArgCounts[cUtlInv]));

        loadArgs("-ltx_path", nicArgs[cUtlrt], &(nicArgCounts[cUtlrt]));
        loadArgs(  ltx_path,  nicArgs[cUtlrt], &(nicArgCounts[cUtlrt]));

        snprintf(path, sizeof(path), "%s/testers", ltx_path );
        allocCopy(&LTX_TESTERS, path );

        snprintf(path, sizeof(path), "%s/com", ltx_path );
        allocCopy(&ltx_com, path );

        snprintf(path, sizeof(path), "%s/customer/bin", ltx_path );
        allocCopy(&ltx_bin, path );

        }
    }


///////////////////////////////////////////////////////////////////////////////////
/*-h- static void log(TEXT *format, ...)
 *
 *    This function takes a variable number of parameters that are formatted exactly
 *  like the printf function.  Under normal circumstances, output is delivered to
 *  both stderr and the log file.  If the '-log' switch is specified, stderr is
 *  redirected to the log file anyway.  We must check for this case and not write
 *  again to the log file if it is true.
 *    The enumeration printRestrictions determines under what conditions a message
 *  is printed to the desktop.  If the value passed in is eVerboseOnly, then messages
 *  will be printed there only if the -verbose switch was passed in.
 *
 */
static void log(enum printRestrictions pr, const char *format, ...)
    {
    va_list ap;
    TEXT string[1024] = "";
    INT len = 0;

    if(pr != eVerboseOnlyNoTimeStamp)
      {
        time_str(string);
        strcat(string, " ");
        len = strlen(string);
      }
    else len = 0;

    va_start(ap,format);
    vsnprintf(&string[len], 1024 - len - 1, format, ap); //use vsnprintf instead of vsprintf
    va_end(ap);

    if (logfp)
        fprintf(logfp, string); // Stuff is printed to log file regardless of printRestrictions.

    if (pr==eAlways || ((pr==eVerboseOnly || pr==eVerboseOnlyNoTimeStamp) && verbose==TRUE))
        write(watchFD, string, strlen(string)); // Print to desktop
    }


////////////////////////////////////////////////////////////////////////////////
/*-h- enum sysTypes getSysType(void)
 *
 * Returns a proper value for an 'enum sysTypes' variable depending on whether
 * we are running a tester or a simulator.  Currently tests the 'testerName'
 * variable.
 */
static sysTypes getSysType(void)
    {
    if (strcmp(&testerName[strlen(testerName)-3], "sim") == 0)
        return eSimulator;
    else
        return(eTester);
    }


////////////////////////////////////////////////////////////////////////////////
/*-h- static void check_path()
 *
 *  This function checks to see if the path environment variable has the
 *  pathname specified in ltx_bin and ltx_com. If it does not, it adds it.
 *
 */

static void check_path()
    {
    char *evp = NULL;
    char variable_path[MAXPATHLEN];
    const char *envVariable = "PATH";
    //note: the static here is important for putenv to work
    static char path_path[MAXPATHLEN+5];

    evp = getenv(envVariable);
    strncpy(variable_path, ((evp) ? evp : "\0"), MAXPATHLEN-2);

    // check for ltx_bin existence...
    if (!strstr(variable_path, ltx_bin))
        {
        if (((int)strlen(variable_path) + (int)strlen(ltx_bin) + 1) > MAXPATHLEN)
            {
            log (eAlways,"Can not add %s to %s, line too long\n",
                 ltx_bin, envVariable);
            return;
            }

        if (variable_path[0])
            strcat(variable_path, ":");
        strcat(variable_path, ltx_bin);

        log (eVerboseOnly,
             "Adding %s to %s environment variable\n",
             ltx_bin, envVariable);

        //add customer/bin/<DNT> to path
        if (((int)strlen(variable_path) + (int)strlen(ltx_bin) + (int)strlen(testertype) + 2) > MAXPATHLEN)
            {
            log (eAlways,"Can not add %s/%s to %s, line too long\n",
                 ltx_bin, testertype, envVariable);
            return;
            }

        strcat(variable_path, ":");
        strcat(variable_path, ltx_bin);
        strcat(variable_path, "/");
        strcat(variable_path, testertype);

        log (eVerboseOnly,
             "Adding %s/%s to %s environment variable\n",
             ltx_bin, testertype, envVariable);
        }

    // check for ltx_com existence...
    if (!strstr(variable_path, ltx_com))
        {
        if (((int)strlen(variable_path) + (int)strlen(ltx_com) + 1) > MAXPATHLEN)
            {
            log (eAlways,"Can not add %s to %s, line too long\n",
                 ltx_com, envVariable);
            return;
            }

        if (variable_path[0])
            strcat(variable_path, ":");
        strcat(variable_path, ltx_com);

        log (eVerboseOnly,
             "Adding %s to %s environment variable\n",
             ltx_com, envVariable);
        }

    // Set the PATH env variable
    log (eVerboseOnly, "Setting env var %s to %s\n",envVariable, variable_path);
    snprintf(path_path, sizeof(path_path), "%s=%s", envVariable, variable_path);
    if (putenv(path_path))
        {
	log (eAlways,"putenv() failed for %s\n", envVariable);
	return;
        }
    }

////////////////////////////////////////////////////////////////////////////////
/*-h- static void check_ld_library_path()
 *
 *  This function checks to see if the ld_library_path environment variable has
 *  the pathname specified in ltx_lib. If it does not, it adds it.
 *
 */

static void check_ld_library_path()
    {
       void updateENVDebugLibrary( int the_reset = 0 );
       updateENVDebugLibrary();

       int num = 4;
       const char** extra_library = new const char*[num];
       extra_library[0] = ltx_lib_hss;

       char ltx_lib[MAXPATHLEN] = "";
       snprintf( ltx_lib, sizeof(ltx_lib), "%s/%s", ltx_path, ltx_cx_lib );
       extra_library[1] = ltx_lib;

       char extm_var[MAXPATHLEN] = "";
       if (extm_path[0])
          snprintf( extm_var, sizeof(extm_var), "%s/%s", extm_path, ltx_cx_lib );
       else
          snprintf( extm_var, sizeof(extm_var), "%s/extm/%s", ltx_path, ltx_cx_lib );
       extra_library[2] = extm_var;

       char* gw_path = getenv( "GW_PATH" );
       char  gw_var[MAXPATHLEN] = "";
       snprintf( gw_var, sizeof(gw_var), "%s/vendor/gw", ltx_path );
       extra_library[3] = (( gw_path && gw_path[0] ) ? gw_path : gw_var );

       const char* err = settingEnVisionLDLibraryPath( ltx_path, testertype, num,
                                                       extra_library,
                                                       1 );

       if( err && err[0] ) log( eAlways, "%s\n", err );
       delete[] extra_library;
    }

////////////////////////////////////////////////////////////////////////////////
/*-h- static void check_ltx_environment()
 *
 *  This function reads the "envVariable Value" entries in the $LTXHOME/site
 *  /ltx_environment file and sets the specified environment variable to the
 *  specified value. There is a max of MAXVARS for now.
 *
 */

static void check_ltx_environment()
    {
    FILE *efp = NULL;
    int vc = 0;
    char line[MAXLINE];
    char *var_token, *val_token, *evp;
    char ltxenv_path[MAXPATHLEN];
    //note: the static here is important for putenv to work
    static char envvars[MAXVARS][MAXLINE];

    snprintf(ltxenv_path, sizeof(ltxenv_path), "%s/site/%s", ltx_path, ltxenv_file);

    char* l;
    if ((efp = ltxhome_fopen(ltxenv_path, "r")) != NULL)
        {
        log (eVerboseOnly, "Using environment variables specified in file %s\n", ltxenv_path);
        while ((fgets(line, MAXLINE - 1, efp) != NULL) && vc < MAXVARS)
            {
            if ((var_token = strtok_r(line, " \t\n", &l)))
                {
                if ((val_token = strtok_r(NULL, " \t\n", &l)))
                    {
                    if (strcmp(var_token, "--") != 0)
                        {
                        if ((evp = getenv(var_token)) == NULL)
                            {
                            snprintf(envvars[vc], sizeof(envvars[vc]), "%s=%s", var_token, val_token);
                            log (eVerboseOnly,
                                 "Setting environment variable %s to %s\n", var_token, val_token);
                            if (putenv(envvars[vc]))
                                log (eAlways,"putenv() failed for %s\n", var_token);
                            vc++;
                            }
                        else
                            log (eVerboseOnly,
                                 "Environment variable %s already set to %s\n", var_token, evp);
                        }
                    }
                }
            }
        fclose (efp);
        }
    }


////////////////////////////////////////////////////////////////////////////////
/*-h- static void check_extm_path()
 *
 *  This function sets the LTX_EXTMLIB path environment variable needed by tc
 *
 */

static void check_extm_path()
    {
    char *evp =NULL;

    //See if restart_tester invoked with -extm_path argument
    //If so, need to set LTX_EXTMLIB so TC can open correct wrappers
    if (strcmp(extm_path, "") != 0)
        {
        static char extmname[MAXHOSTNAMELEN] = "";
        snprintf(extmname, sizeof(extmname), "LTX_EXTMLIB=%s", extm_path);
        putenv(extmname);
        log (eAlways,
            "Environment variable LTX_EXTMLIB being set to %s\n",extm_path);
        }
    else
        {
        //If LTX_EXTMLIB is allready set, need to add it to
        //extm_path so it will be added to LD_LIBRARY_PATH
        evp=getenv("LTX_EXTMLIB");
        if(evp)
            strncpy(extm_path,evp,MAX_PNAME);
        }
    }

////////////////////////////////////////////////////////////////////////////////
/*-h- static void check_cxvar_path()
 *
 *  This function sets the LTX_CXVARFILE path environment variable needed by tc
 *
 */

static void check_cxvar_path()
    {
char *evp =NULL;

    //See if restart_tester invoked with -cxvar_path argument
    //If so, need to set LTX_CXVARFILE so TC will work correctly with CX tester
    if (strcmp(cxvar_path, "") != 0)
        {
        static char cxvarname[MAXHOSTNAMELEN] = "";
        snprintf(cxvarname, sizeof(cxvarname), "LTX_CXVARFILE=%s", cxvar_path);
        putenv(cxvarname);
        log (eAlways,
            "Environment variable LTX_CXVARFILE being set to %s\n",cxvar_path);
        }
    }


static void check_gem_env()
    {
    char *evp = NULL;
    static char ppdir[MAXPATHLEN]; // max ppdir length is 35 characters (see gem_main.cpp)
    static char gw_path[MAXPATHLEN]; // equivalent to /ltx/vendor/gw
    char envName[24];

    // Check and set GEM_PPDIR env
    if (gem_ppdir)  // if -ppdir is specified, set GEM_PPDIR to this value
        {
        strcpy(envName, "GEM_PPDIR");
        snprintf(ppdir, sizeof(ppdir), "%s=%s", envName, gem_ppdir);
        log (eVerboseOnly, "Setting environment %s\n", ppdir);
        if (putenv(ppdir))
            log (eAlways,"putenv() failed for %s\n", ppdir);
        }

    // Set GW_PATH if not defined
    strcpy(envName, "GW_PATH");
    if ((evp = getenv(envName)) == NULL)
        {
        snprintf(gw_path, sizeof(gw_path), "%s=%s/vendor/gw", envName, ltx_path);
        log (eVerboseOnly, "Setting environment %s\n", gw_path);
        if (putenv(gw_path))
            log (eAlways,"putenv() failed for %s\n", gw_path);
        }
    }

////////////////////////////////////////////////////////////////////////////////
/*-h- static void check_extm_dbg()
 *
 *  This function sets the LTX_EXTMDBG path environment variable needed by tc
 *
 */

static void check_extm_dbg()
    {

    if (strcmp(extm_dbg, "") != 0)
        {
        static char extmdbg[128] = "";
        snprintf(extmdbg, sizeof(extmdbg), "LTX_EXTMDBG=%s", extm_dbg);
        putenv(extmdbg);
        log (eAlways,
               "Environment variable LTX_EXTMDBG being set to %s\n",extm_dbg);
	}
    }
////////////////////////////////////////////////////////////////////////////////
/*-h- static void check_environment()
 *
 *  This function makes sure that the "ltx" user environment is set correctly
 *  before we start tester processes.
 *
 */

static void check_environment()
    {
    log (eVerboseOnly, "\nChecking ltx tester environment\n");

    // check to see if .../customer/bin is in PATH
    check_path();

    // check if LTX_EXTMLIB needs to be set or is set,
    // Must do this before call to check_ld_library_path
    // so extm_path will be set up and added to LD_LIBRARY_PATH if
    //necessary RJN
    check_extm_path();

    // check for LTX_CXVARFILE (needed for CX tester)
    check_cxvar_path();

    // check to see if .../customer/lib is in LD_LIBRARY_PATH
    check_ld_library_path();

    // set any site specific environment variables found in $LTXHOME/site/ltx_tester_environment
    check_ltx_environment();

    // check if LTX_EXTMDBG needs to be set, needed by tc
    check_extm_dbg();

    // check and set environmnets required by gem
    check_gem_env();
    }

////////////////////////////////////////////////////////////////////////////////
/*-h- static void add_info_to_tester_log()
 *
 *  This function logs information to the tester log.
 *
 */

static void add_info_to_tester_log()
    {

    STS sts;


    // Log crash/hang into tester_log files
    if (crash_report)
	{
	log_event(testerName,"crash","os","manual_log",ltx_path,&sts);
	if (!sts.ok())
	    fprintf(stderr,sts.msg());
	}
    else if (hang_report)
	{
	log_event(testerName,"hang","os","manual_log",ltx_path,&sts);
	if (!sts.ok())
	    fprintf(stderr,sts.msg());
	}

    // Always Log restart into tester_log files
    sts.clear();
    log_event(testerName,"restart","os",short_build_info(),ltx_path,&sts);
    if (!sts.ok())
	fprintf(stderr,sts.msg());

    // Log the node info
    sts.clear();
    char node_info[LOG_PATH_MAX_SIZE+1];
    if (LOG_PATH_MAX_SIZE < snprintf(node_info, LOG_PATH_MAX_SIZE+1, "%s %s",  get_node_info(),
                                     get_memory_and_processor_info()))
        {
            node_info[LOG_PATH_MAX_SIZE]= '\0';
        }
        log_event(testerName,"node","info",get_sys_release_info(), node_info, &sts);
    if (!sts.ok())
        fprintf(stderr,sts.msg());

    // Log comments
    sts.clear();
    if (comment_report_generate)
	log_event_detail(testerName,"restart_tester",short_build_info(),
			 "Consult trace back entry for the offending process",
			 (char *)comment_string.data(),&sts,logname);
    if (!sts.ok())
	fprintf(stderr,sts.msg());


    }

/**
 * For some reason the 'signal' routine in linux 2.4 arranges
 * for the signal to be delivered and for the handler to be
 * called, BUT the wait system call is not 'interrupted'.  We're
 * trying NOT to execute code in signal handlers that should be
 * handled during normal execution, and need the wait call to be
 * 'interuptable'(failing, but setting errno=EINTR).  Possibly
 * because the 'signal' wrapper routine specifies that system
 * calls be 'restarted' instead of failing.
 *
 * TODO move this to a common library so other processes may use
 * this.  If you find yourself looking at this for another
 * application, please do so if it has not been done so already
 * rather than copy/paste this code.
 *
 * @param sig  signal number
 * @param handler routine to invoke to handle the signal
 */
int set_signal_action(int sig, void (*handler)(int, siginfo_t *, void *))
{
  struct sigaction the_action ;

  memset(&the_action, 0, sizeof(the_action)) ;
  the_action.sa_sigaction = handler ;

  the_action.sa_flags |= SA_SIGINFO ; // give us the extra info that lets us get the process that killed us

  return sigaction(sig, &the_action, NULL) ;
}


////////////////////////////////////////////////////////////////////////////////
/*-h- main(int argc, char *argv[])
 *
 *  Init log file, spawn children and wait for them to die.  Depending on how
 *  they die, possibly restart them.
 */

int main(int argc, char *argv[])
    {
    //make sure utlmon will never be able to run as super user (root)
    if (getuid() == ROOT_UID)
        {
        fprintf(stderr, "UtlMon: Tester not started - Tester running as root is not supported!\n");
        exit(1);
        }

    nic_main_tid = pthread_self(); //get the main thread id

    int wait_on_start = (getenv("UTLMON_WAIT_ON_START") != NULL);

    while (wait_on_start == 1)
    {
        sleep (1);
    }

    cleanup_externalbus();
        char *display = NULL;
    int deadChild, index;
    //    killAll=FALSE  // Flag to indicate if we need to kill all of the NIC.
    Calendar cal;
    char string[MAX_PNAME]=" "; //owner[256]=""
    char dirString[MAX_PNAME]=" "; //owner[256]=""
    FILE *hostfile = NULL;

    int status = 0;

    setbuf(stdout, NULL); //dano

    set_signal_action(SIGTERM, handleTerm); // Allow this process to catch signal 15 (terminate).
    set_signal_action(SIGINT, handleTerm);  // Allow this process to catch sigINT (usually C-c).
    set_signal_action(SIGQUIT, handleTerm); // Allow this process to catch sigQUIT (usually C-\).
    set_signal_action(SIGABRT, handleTerm); // Allow this process to catch sigABRT (Abnormal termination).
    set_signal_action(SIGBUS, handleTerm);  // Allow this process to catch sigBUS (Hardware Fault).
    set_signal_action(SIGFPE, handleTerm);  // Allow this process to catch sigFPE (Arithmetic exception).
    set_signal_action(SIGILL, handleTerm);  // Allow this process to catch sigILL (Illegal hardware instr).
    set_signal_action(SIGSEGV, handleTerm); // Allow this process to catch sigSEGV (Segmentation violation).
    set_signal_action(SIGSYS, handleTerm);  // Allow this process to catch sigSYS (Invalid system call).

    close(STDIN_FILENO);

    display = getenv( "DISPLAY" );
    if ( display )
        {
        //if ( display[0] != ':' )    // put this -display in first
        //    {                       // procArgs may overrid
        //    loadArgs("-display", nicArgs[cUtlInv], &(nicArgCounts[cUtlInv]));
        //    loadArgs( display, nicArgs[cUtlInv], &(nicArgCounts[cUtlInv]));
        //    }
        //DON'T DO THIS: if DISPLAY is set for NICMOND, evtc is it's child process, it will
        //get the SAME DISPLAY environment variable anyway
        }

    chdir("/tmp"); // rbreed starts nicmond with its working directory as "/".
                   // NIC processes are not able to write their core files here
                   // if they dump.  Switch to /tmp where they can.

    initProcInfo();     // initialize process information arrays

    /* Tell each process which one it is */
    loadArgs("-Powerup", nicArgs[cUtlInv], &(nicArgCounts[cUtlInv]));
    loadArgs("-Unison", nicArgs[cUtlrt], &(nicArgCounts[cUtlrt]));

    procArgs(argc, argv);  // Parse command line args
    atexit(cleanup);


    // LTX_TESTER is set as environment variable so that it can be used by all other processes related with this tester
        //note: the static here is important for putenv to work
        static char nicmond_testerName[256] = "";
        snprintf(nicmond_testerName, sizeof(nicmond_testerName), "LTX_TESTER=%s", testerName);
        if (putenv(nicmond_testerName))
            log (eAlways,"putenv() failed for LTX_TESTER");
        remove( (std::string("/tmp/ltxc_crash_logs/")+testerName+"_TotalView.txt").c_str() );

    // Initialize the trace log
    // TODO: until we fix the logic in the trace log, set the environment variable to force it to use the tester link
    std::error_code ec;
    std::string testerLink = std::string(LTX_TESTERS) + "/" + std::string(testerName);
    std::string testerPath = fs::read_symlink(testerLink, ec).string();
    setenv ("LTXC_TRACELOG_DIR", (testerPath + "/log").c_str(), 1);
    
    stgcore::CommUtils::TraceLog::setTester(testerName);
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "Set tester name to: " << testerName << endl;
    // read the symlink for /opt/ltx/testers/<testerName> using std::filesystem
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "testerPath: " << testerPath << endl;

    // Start our Uxi servers
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "Starting Uipc servers" << endl;
    Uipc::LocalServer testerServer;
    ErrorPublisherImpl::instance()->CreateErrorLog(testerName);
    testerServer.serve(ErrorPublisherImpl::instance(),    "ErrorPublisher");
    testerServer.serve(StreamPublisherImpl::instance(),   "StreamPublisher");
    testerServer.serve(new IOStreamManagerImpl(testerName), "IOStreamManager");
    testerServer.serve(Uxi::getStatePublisherServant(),   "StatePublisher");
    testerServer.serve(new TesterSessionImpl(testerName), "TesterSession");
    testerServer.publishService(testerName, "UxiTesterSession");
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "Uipc servers published" << endl;
    // no point reporting progress before this since they can't subscribe to the notifications
    LTXC::Uxi::StatePublisherImpl::programLoadProgress(0, "Starting Unison");

    //set TESTER environment variable for evtc, if it is started standalone, it needs to set it itself
    if (testertype)
        {
        //note: the static here is important for putenv to work
        static char tester_env[128] = "";
        snprintf(tester_env, sizeof(tester_env), "TESTER=%s", testertype);
        if (putenv(tester_env))
            log (eAlways,"putenv() failed for TESTER");
        }

    whatItIs=getSysType(); // This code was placed in a function so if the
                           // the decision mechanism changes, the code
                           // modifications will be localized (request by jec).

    // Set the value of LTXHOME
    //note: the static here is important for putenv to work
    static char ltxhome_path[MAX_PNAME] = "";
    snprintf(ltxhome_path, sizeof(ltxhome_path), "LTXHOME=%s",ltx_path);
    putenv(ltxhome_path);

    // Check the environment
    check_environment();

    // Log the crash, hang, restart and node information to the tester log
    add_info_to_tester_log();

    int sys_result ;

    //Delete the ports directory to get rid of any garbage
	snprintf(dirString, sizeof(dirString), "%s/%s/ports",LTX_TESTERS, testerName);
        std::string dir = LTX_TESTERS;
        dir += "/";
        dir += testerName;
        dir += "/ports";
        boost::filesystem::remove_all(dir);
        
	bool dir_present = checkDirPresent(dirString);
	if (dir_present) 
	{
	    log(eAlways, "\nutlmon: Could not delete ports directory: [%s].\n",dirString);
	}
	else 
	{
    //And create new ports directory
        mode_t old_mask = umask(0); //allow rwx permission
        snprintf(string, sizeof(string), "%s/%s/ports",LTX_TESTERS, testerName);
    if ( mkdir ( string, 0777 ) && (errno != EEXIST))
            {
            umask(old_mask);

            log(eAlways, "\nutlmon:Error: Could not create ports directory: [%s].  Bye.\n",string);
            exit(1);
            }

        umask(old_mask); //revert to old mask
	}

    // Save the current hostname to a file so that restart_tester will know
    // where to run terminator to kill the tester...
    if (gethostname (hostName, MAXHOSTNAMELEN) != 0)
        {
        char szError[1024];
        fprintf(stderr, "\nutlmon:Warning: Could not determine hostname (%s).\n     Error: %s.\n",
                string, strerror_r(errno, szError, 1024));
        }
    else
        {
        snprintf(hostfileName, sizeof(hostfileName), "%s/%s/ports/utl_nic_host", LTX_TESTERS, testerName);
        if((hostfile = fopen(hostfileName, "w")) == NULL)
            {
            char szError[1024];
            fprintf(stderr, "\nutlmon:Warning: Could not open hostname file (%s).\n     Error: %s.\n",
                    string, strerror_r(errno, szError, 1024));
            }
        else
            {
            fprintf(hostfile, "%s\n", hostName);
            fclose(hostfile);
            }
        }

    snprintf(string, sizeof(string), "%s/%s/log/utlmon.log", LTX_TESTERS, testerName);
    if ((logfp=ltxhome_fopen(string,"w"))==NULL)
    {
        char szError[1024];
        fprintf(stderr, "\nutlmon:Warning: Could not open log file (%s).\n     Error: %s.\n",
                string, strerror_r(errno, szError, 1024));
    }
    else
        fchmod(fileno(logfp), 0666); //make it globally read/writable

    // The next chunk of code does the following: If the 'verbose' flag is set, stdout
    // is redirected to stderr, and stderr is left alone.  This way any messages gener-
    // ated by subshells will show up on the desktop or the shell that nicmond was run
    // from.  If the verbose flag is not set, then stdout and stderr are redirected to the
    // log file so subshell messages will go there rather than to the desktop.

    watchFD=STDERR_FILENO; // watchFD is the file descriptor for desktop messages.

    if (verbose)
        {
        close(STDOUT_FILENO);  // Redirect stdout to stderr.
        dup(STDERR_FILENO);
        }
    else
        {
        if (logfp)
            {
            close(STDOUT_FILENO);  // Redirect stdout and stderr to the log file.
            dup(fileno(logfp));       // This will catch errors generated by subshells and the like.
            watchFD=dup(STDERR_FILENO); // Save old stderr so we can print to
                                        // the desktop.
            // For enVision++ we are no longer redirecting stderr to the log file...
            // close(STDERR_FILENO);
            // dup(fileno(logfp)); // At this point, stderr and stdout are going to the log file.  The old
            } // stderr (which should print on the desktop) is contained if file descriptor 'watchFD'.
        }

    setbuf(stdout, NULL); // Make stdout unbuffered.

    if ( verbose )
        printf ( "hostName == %s\n", hostName);

    log(eVerboseOnly, "\nUtlMon[%s, node: %s]-\n%s\n", argv[0],
        hostName, buildInfo());

    log(eVerboseOnly, "Current Time: %d:%d.%d, Date: %d/%d/%d\n", cal.get_hour(), cal.get_minute(),
        cal.get_second(), cal.get_month(), cal.get_day(), cal.get_year());

    if ( verbose )
        if ( display )
            printf ( "getenv( DISPLAY ) == %s\n", display );

    if (!newEvTcPath) // No user-specified path for utlinv.
        {
        snprintf(string, sizeof(string), "%s/%s/utlinv", ltx_bin, testertype);
        //check LTXPATH first
        if (!getNicProcLTXPATH(&nicPaths[cUtlInv], nicNames[cUtlInv]))
            allocCopy(&nicPaths[cUtlInv], string);
        }

    if (!newUtlrtPath) // No user-specified path for utlrt.
        {
        snprintf(string, sizeof(string), "%s/%s/utlrt", ltx_bin, testertype);
        //check LTXPATH first
        if (!getNicProcLTXPATH(&nicPaths[cUtlrt], nicNames[cUtlrt]))
            allocCopy(&nicPaths[cUtlrt], string);
        }

    if(!newTadPath)
        {
        snprintf(string, sizeof(string), "%s/com/tad", ltx_path);

        if (!getNicProcLTXPATH(&nicPaths[cTad], nicNames[cTad]))
            allocCopy(&nicPaths[cTad], string);
        }

    if (!newUtlioPath) // No user-specified path for Utlio.
        {
        snprintf(string, sizeof(string), "%s/com/utlio_main", ltx_path);

        if (!getNicProcLTXPATH(&nicPaths[cUtlio], nicNames[cUtlio]))
            allocCopy(&nicPaths[cUtlio], string);
        }

    if (!newInterruptPath) // No user-specified path for interrupt_daemon
        {
        snprintf(string, sizeof(string), "%s/com/ev_interrupt_daemon", ltx_path);

        if (!getNicProcLTXPATH(&nicPaths[cInterrupt], nicNames[cInterrupt]))
            allocCopy(&nicPaths[cInterrupt], string);
        }

    if (!newQterm_1Path) // No user-specified path for qterm_1.
        {
        snprintf(string, sizeof(string), "%s/com/ltxio", ltx_path);
        if (!getNicProcLTXPATH(&nicPaths[cQterm_1], nicNames[cQterm_1]))
            allocCopy(&nicPaths[cQterm_1], string);
        }

    if (!newQterm_2Path) // No user-specified path for qterm_2.
        {
        snprintf(string, sizeof(string), "%s/com/ltxio", ltx_path);
        if (!getNicProcLTXPATH(&nicPaths[cQterm_2], nicNames[cQterm_2]))
            allocCopy(&nicPaths[cQterm_2], string);
        }

    if (!newFaprocPath) // No user-specified path for faproc
        {
        if (testertype != NULL)
            {
            snprintf(string, sizeof(string), "%s/com/faproc", ltx_path);
            if (!getNicProcLTXPATH(&nicPaths[cFaproc], nicNames[cFaproc]))
                allocCopy(&nicPaths[cFaproc], string);
            }
        }

    // read options before starting children
    auto cfgOptions = stgcore::CustomerConfigOptions::Parse();

    // Don't start ev_interrupt_daemon for now. Its not
    // needed yet.
    dontStartMe[cInterrupt] = TRUE;

    for (index = 0; index < MAXCHILDREN; index++)  // Make sure executables exist.
        if ((dontStartMe[index] == FALSE) && (index != cNicif) && (index != cUtlio) && (index != cUtlInv) //hnalband: SPR164770 - added check for cUtlInv
            && (ltx_access(nicPaths[index], X_OK)!=0))
            {
             log(eAlways, "\nutlmon:Error: Could not access [%s].  Bye. %d\n",
                nicPaths[index],index);
            exit(1);
             }

    snprintf(string, sizeof(string), "%s/%s", LTX_TESTERS, testerName); // See if valid tester.

    if (ltx_access(string, F_OK)!=0)
        {
        log(eAlways, "\nutlmon:Error: Could not access ltx_testers [%s].  Bye.\n", string);
        exit(1);
        }


    //disable qterm for R10.1
    //check if the qterm needs to started, if so initialize qterm_1 and qterm_2
    //check_qterm();
    dontStartMe[cQterm_1] = TRUE;
    dontStartMe[cQterm_2] = TRUE;

    // For each NIC process, make the name that will appear in a ps listing indicitive
    // of the tester that they are running.  Note that this argument _must_ be the first
    // in the argument list.

    for (index = 0; index < MAXCHILDREN; index++)
        {
        snprintf(string, sizeof(string), "%s-%s", nicNames[index], testerName);
        allocCopy(&(nicArgs[index][0]), string);
        if (index == cFaproc)
            {
            //we make faproc also accept "-tester <tester_name>" argument
            copyArg(nicArgs[index], "-t", &(nicArgCounts[index]));
            copyArg(nicArgs[index], testerName, &(nicArgCounts[index]));
            copyArg(nicArgs[index], "-c", &(nicArgCounts[index]));
	    if (debugMe[cFaproc] == TRUE)
	        {
		copyArg(nicArgs[index], "-d", &(nicArgCounts[index]));  // add debug output
		}
	    }
        else if (index == cInterrupt || index == cUtlInv || index == cUtlrt )
            {
            copyArg(nicArgs[index], "-tester", &(nicArgCounts[index]));
            copyArg(nicArgs[index], testerName, &(nicArgCounts[index]));
            }
        else
            {
            copyArg(nicArgs[index], "-t", &(nicArgCounts[index]));
            copyArg(nicArgs[index], testerName, &(nicArgCounts[index]));
            }
        }

    //qterm specific arguments
        copyArg(nicArgs[cQterm_1], "-hd", &(nicArgCounts[cQterm_1]));
        copyArg(nicArgs[cQterm_1], "1", &(nicArgCounts[cQterm_1]));
        copyArg(nicArgs[cQterm_1], "-qterm", &(nicArgCounts[cQterm_1]));
        copyArg(nicArgs[cQterm_1], "-port", &(nicArgCounts[cQterm_1]));
        copyArg(nicArgs[cQterm_1], qterm_1_port, &(nicArgCounts[cQterm_1]));
        copyArg(nicArgs[cQterm_2], "-hd", &(nicArgCounts[cQterm_2]));
        copyArg(nicArgs[cQterm_2], "2", &(nicArgCounts[cQterm_2]));
        copyArg(nicArgs[cQterm_2], "-qterm", &(nicArgCounts[cQterm_2]));
        copyArg(nicArgs[cQterm_2], "-port", &(nicArgCounts[cQterm_2]));
        copyArg(nicArgs[cQterm_2], qterm_2_port, &(nicArgCounts[cQterm_2]));

        /*if (whatItIs == eSimulator) // Rig utlinv's args for a simulator.
        {
        copyArg(nicArgs[cUtlInv], "-sim", &(nicArgCounts[cUtlInv]));
        }*/

    log(eVerboseOnlyNoTimeStamp, "--------------------------------------------------\n"); // Pretty print.


    // Set DISPLAY.
    static char displayhost[MAXHOSTNAMELEN+11] = "";
    if (*setdisplay) // restart_tester always passes this if it's set.
        {
        snprintf(displayhost,sizeof(displayhost),"DISPLAY=%s",setdisplay);
        putenv(displayhost);
        }
    else
        {
        snprintf(displayhost,sizeof(displayhost),"DISPLAY=:0.0");  //If there's nothing, default DISPLAY
        putenv(displayhost);
        }

    // Make sure nic processes can see the user name
    //note: the static here is important for putenv to work
    static char sendname[MAXHOSTNAMELEN] = "";
    snprintf(sendname, sizeof(sendname), "LOGNAME=%s", logname);
    putenv(sendname);
    //before start the child processes, start the server thread
    start_nicmond_server_thread();

    for (index = 0; index < MAXCHILDREN; index++) {
      if (!dontStartMe[index]) // Start up the children.
      {
        // Wait 11 secs before tester archive starts in case utlnic is hung
        // trying to create sync file  SPR 120804
        if (index == cTad)
        {
            // wait for the utlnic thread to be ready
            int timeout = 100;
            while (!utlnic_ready && (--timeout > 0))
                usleep(100000);
        }
        if (index == cUtlInv) {
          pthread_t tid;
          stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "Starting utlinvThread" << endl;
          pthread_create(&tid, 0, utlinvThread, 0);
        } else if (index == cNicif) {
          pthread_t tid;
          stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "Starting utlnicThread" << endl;
          pthread_create(&tid, 0, utlnicThread, 0);
        } else if (index == cUtlio) {
          pthread_t tid;
          stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "Starting utlioThread" << endl;
          pthread_create(&tid, 0, utlioThread, 0);
        } else {
          pid[index] = spawnChild(nicPaths[index], nicArgs[index]);
        }
      }
    }

    // The EVXA code (EVXA::restartTester) looks for the following text to
    // tell it that the restart process is complete.  DO NOT CHANGE THE TEXT
    // OF THIS MESSAGE WITHOUT ALSO UPDATING THE EVXA CODE!!!
    log(eAlways, "\nUnison %s %s started on %s.\n", (whatItIs == eTester) ? "Tester" : "Simulator",
        testerName, hostName);

    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "utlmon startup completed" << endl;
    do
        {
        if (logfp)
            fflush(logfp); // Flush to log file (makes tailing log file possible).

        if (handleTermFlag)
        {
            handleTerm_routine(handleTermSignal);
            continue;
        }

        deadChild=wait(&status);    // Wait for a child to die.

        if (handleTermFlag)
        {
            handleTerm_routine(handleTermSignal) ;
            continue;
        }

        if (deadChild <= 0)
            sleep(1);
        else
            {
            for (index=0; index < MAXCHILDREN; index++)// Search in Pid list for killed child.
                {
                if (pid[index]==deadChild)
                    break;
                }
            if (index == MAXCHILDREN)
              continue;
            /* tad process is a special case - we don't want it to be revived if returned
               as an effect of Tester Archive being disabled */
            if( index == cTad)
                {

                if( WIFSIGNALED(status) )
                    {
                    log(eVerboseOnly,
                        "utlmon: tad process was killed by uncaught signal %d. TRACE\n",
                        (WTERMSIG(status)) );
                    }
                else if( WIFEXITED(status) )
                    {
                    log(eVerboseOnly,
                        "utlmon: tad process exited normally, with status %d.  NO TRACE\n",
                        (WEXITSTATUS(status)));
                    pid[index]=0;
                    }
                else
                    {
                    log(eVerboseOnly, "utlmon:Child [%s] was killed under suspicious circumstances.  TRACE\n",
                        nicNames[index]);
                    }
                }
            else
                {
                if (WIFEXITED(status)) // If child called exit().
                    {
                    if (WEXITSTATUS(status)==0 || WEXITSTATUS(status)==SIGTERM)
                        {
                        log(eVerboseOnly,
                            "utlmon:Child [%s] exited normally, with status %d.  NO TRACE\n",
                            nicNames[index], (WEXITSTATUS(status)));
                        pid[index]=0; // Set pid to zero so we know it is dead.
                        }
                    else if (WEXITSTATUS(status)==1)
                        {
                        log(eVerboseOnly,
                            "utlmon:Child [%s] was reset by another NIC process.  NO TRACE\n",
                            nicNames[index]);
                        }
                    else if (WEXITSTATUS(status)>1)
                        {
                        log(eVerboseOnly,
                            "utlmon:Child [%s] caught signal %d and exited.  NO TRACE\n",
                            nicNames[index], WEXITSTATUS(status));
                        }
                    }
                else if (WIFSIGNALED(status)) // Else if child was killed by an uncaught signal.
                    {
                    log(eVerboseOnly,
                        "utlmon:Child [%s] was killed by uncaught signal %d.  TRACE\n",
                        nicNames[index], (WTERMSIG(status)));
                    }
                else // Else if child was killed by some mysterious way.
                    {
                    log(eVerboseOnly, "utlmon:Child [%s] was killed under suspicious circumstances.  TRACE\n",
                        nicNames[index]);
                    }
                }
            if (WCOREDUMP(status))
                {
                log(eVerboseOnly, "utlmon:Child [%s] exited with a core dump.\n", nicNames[index]);

                snprintf(string, sizeof(string), "/bin/rm -f %s/%s/log/%s*.core*",
                        LTX_TESTERS, testerName, nicNames[index]);
                system(string);

                cal.set();
                snprintf(string, sizeof(string), "mv core %s/%s/log/%s%d-%d-%d_%d:%d.core", LTX_TESTERS, testerName,
                        nicNames[index], cal.get_month(), cal.get_day(),
                        cal.get_year(), cal.get_hour(), cal.get_minute());

                sys_result = system(string);


                if (sys_result)
                    log(eVerboseOnly, "\nutlmon:Error moving core file.\n");

                snprintf(string, sizeof(string), "compress %s/%s/log/%s%d-%d-%d_%d:%d.core", LTX_TESTERS,
                        testerName, nicNames[index], cal.get_month(), cal.get_day(),
                        cal.get_year(), cal.get_hour(), cal.get_minute());

                sys_result = system(string);


                if (sys_result)
                    log(eVerboseOnly, "\nutlmon:Error compressing copied core file.\n");
                }
            }
        }
    while (1);  // Should be !handleTermFlag

    //this message is moved into terminator.c when everything is killed
    //log(eAlways, "\n%s %s terminated on node %s.\n", (whatItIs == eTester) ? "Tester" : "Simulator",
    //    testerName, hostName);

    if (logfp!=NULL)  // Close up.
        fclose(logfp);
    remove( (std::string("/tmp/ltxc_crash_logs/")+testerName+"_TotalView.txt").c_str() );
    return(0);
    }


static void create_nicmond_server()
    {
    STS sts;
    nicSock.make_connect_sock(eNicmond, sts);
    if (!sts.ok())
        {
        log(eAlways, "UtlMon: can not start tester - failed to create utlmon server socket:\n\t--> %s\n", sts.msg());
        exit(1); //exit when nothing is started yet
        }
    nicSock.publish_service(testerName, eNicmond, sts);
    if (!sts.ok())
        {
        log(eAlways, "UtlMon: can not start tester - failed to publish utlmon service:\n\t--> %s\n", sts.msg());
        exit(1);
        }
    listen(nicSock.sid(), 5); //listen for client connection
    }

static void destroy_nicmond_server()
    {
    STS sts;
    nicSock.unpublish_service(testerName, eNicmond, sts);
    if (!sts.ok())
        log(eAlways, "UtlMon: can not unpublish eNicmond service:\n\t--> %s\n", sts.msg());
    nicSock.close(sts);
    if (!sts.ok())
        log(eAlways, "UtlMon: can not closes eNicmonderver  service:\n\t--> %s\n", sts.msg());
    }

static int handle_nicmond_client_msg(int clientFd)
    {
    //read the command, process the command and reply
    int command = UNKNOWN_NICMOND_CMD;
    int rd = 0;
    if ((rd = read(clientFd, &command, sizeof(int))) != sizeof(int))
        {
        if (rd == 0) //client disconnection
            log(eVerboseOnly, "UtlMon: client sock (id = %d) closed!\n", clientFd);
        else
            {
            char szError[1024];
            log(eAlways, "UtlMon: error reading command from client! - %s\n", strerror_r(errno, szError, 1024));
            }
        //close this socket connection to protect itself
        close(clientFd);
        return -1; //error
        }
    //currently only support one command - TERMINATE
    if (command ==  TERMINATE_NICMOND_CMD)
        {
        //do terminating stuff
        handleTerm(-1, NULL, NULL); //pass -1 because it's not a signal
        //reply
        int OK = NICMOND_CMD_OK;
        write(clientFd, &OK, sizeof(OK));
        //log(eVerboseOnly, "UtlMon: terminated. Send %d reply to client!\n", OK);

        //close the client socket
        close(clientFd);

        //for this command, should terminate the process now
        //moved before remove tester/simulator link
        //destroy_nicmond_server();

        exit(0);
        //return 0; //good
        }
    else if (command ==  NICMOND_GET_UTLRT_ARGS)
        {
        //reply
        int OK = NICMOND_CMD_OK;
        write(clientFd, &OK, sizeof(OK));

        int loop, size;

        // Send the path....
        size = strlen(nicPaths[cUtlrt]);
        write(clientFd, &size, sizeof(int));

        write(clientFd, nicPaths[cUtlrt], size);

        // Send the number of args and then the args
        write(clientFd, &nicArgCounts[cUtlrt], sizeof(int));
        for (loop = 0; loop < nicArgCounts[cUtlrt]; loop++)
            {
            size = strlen(nicArgs[cUtlrt][loop]);
            write(clientFd, &size, sizeof(int));

            write(clientFd, nicArgs[cUtlrt][loop], size);
            }
        }
    else
        {
        //unknown command, close the connection
        log(eAlways, "UtlMon: got bad command: %d\n", command);
        close(clientFd);
        return -1; //error
        }

    return 0; // shuts up compiler
    }

extern "C"
{
static void* process_nicmond_client_msgs(void *)
    {
    int maxfd = nicSock.sid();
    int clifd = -1; //client socket connection fd
    int selStart = 0; //where to start check for socket connection in each loop
    int j = 0; //index
    fd_set selSet; //the set of fd to select
    fd_set tempSet; //temporary set used in select
    FD_ZERO(&selSet);
    FD_SET(nicSock.sid(), &selSet);

    while (1) //loop forever until terminate
        {
        if (clifd >= 0)
            {
            //each time add the new client into the select loop
            //actually we only expect one client
            FD_SET(clifd, &selSet);
            maxfd = (maxfd > clifd) ? maxfd : clifd;
            }

        //copy the fd set
        memcpy(&tempSet, &selSet, sizeof(fd_set));

        recordSelectFd(maxfd+1, &tempSet);
        if (select(maxfd+1, &tempSet, (fd_set *)0, (fd_set *)0, NULL) < 0)
            {
            char szError[1024];
            log(eVerboseOnly, "UtlMon: error doing select: %s\n", strerror_r(errno, szError, 1024));
            continue;
            }

        j = selStart;

        //use a round-robin loop for checking client connection
        do
            {
            j = (j + 1) % (maxfd + 1);

            if (FD_ISSET(j, &tempSet))
                {
                selStart = j; //record the next loop start check fd

                //figure out which socket is active
                if (j == nicSock.sid()) //server socket
                    {
                    clifd = accept(j, 0, 0);
                    if (clifd < 0)
                        {
                        char szError[1024];
                        log(eVerboseOnly, "UtlMon: failed to accept client connection: %s\n", strerror_r(errno, szError, 1024));
                        continue;
                        }
                    }
                else
                    {
                    clifd = -1; //so it won't be necessary to add the next loop

                    //client socket data commnuication, the protocol is very simple
                    //it accept a simple command and possiblly any data come with
                    //the command and returns a status
                    if (handle_nicmond_client_msg(j) != 0) //handle this client
                        {
                        //if error, clear this client
                        FD_CLR(j, &selSet);
                        }
                    }
                }
            } while (j != selStart);
        }

    return (void *)0;
    }
}

void start_nicmond_server_thread()
    {
    create_nicmond_server();
    pthread_create(&nic_server_tid, NULL, process_nicmond_client_msgs, NULL);
    }

////////////////////////////////////////////////////////////////////////////////
/* -h- static void cleanup_session()
 *
 * Attempts to clean up the program session resources.
 */
static void cleanup_session()
    {
    string path;
    string command;

    path = string(ltx_com) + "/stop_session";

    if (ltx_access(path.c_str(), X_OK)!=0)
        log(eVerboseOnly, "\nutlmon:Cannot execute %s\n", path.c_str());
    else
        {
        command = path + " " + testerName;
        if (verbose) command += " -verbose";
        log(eVerboseOnly, "\nutlmon:Executing [%s]\n", command.c_str());

        int sys_result = system(command.c_str()) ;

        if (sys_result)
            log(eVerboseOnly, "\nutlmon:Error executing '%s'.\n", command.c_str());
        }
    }


//-----------------------------------------------------------------------------
//
// Check if a process is still running by parsing the contents of its
// /proc/<pid>/stat file. I.e: the process exists and is not a zombie.
//
//-----------------------------------------------------------------------------

static bool isProcessRunning(pid_t pid)
{
    if (pid == -1)
        return false;   // Not a valid process id

#if GCC_VERSION < 40700
    string filename = "/proc/" + to_string((long long)pid) + "/stat";
#else
    string filename = "/proc/" + to_string(pid) + "/stat";
#endif
    ifstream file(filename);

    string line;
    getline(file, line);
    if (line.empty())
        return false;   // Process doesn't exist

    xpr::sregex rex = xpr::sregex::compile("^\\d+\\s+\\([^)]+\\)\\s+(\\S+)");
    xpr::smatch match;
    if (xpr::regex_search(line, match, rex))
    {
        return (match[1].str() != "Z"); // Zombie or not?
    }

    // Don't know what state the process is in

    return false;
}


////////////////////////////////////////////////////////////////////////////
/* static void cleanup()
 * This is a final cleanup of the tester.
 * This routine will perform the followings:
 * 1. remove leftover shared memory associated with this user
 */
static void cleanup()
    {
    // Don't try to clean up shared memory until utlrt has gone away

    while (isProcessRunning(envif_pid[1]))
        usleep(100000); // Poll every 0.1 seconds

    string path;
    string command;

    // 1. remove leftover shared memory
    path = string(ltx_com) + "/rm_shm";

    if (ltx_access(path.c_str(), X_OK) == 0)
        {
        //if OK, use this information, otherwise use "ltx"
        char buf_passw[1024];
        int rc;
        struct passwd password;
        struct passwd *pwd;

        rc = getpwuid_r(getuid(), &password, buf_passw, 1024, &pwd);

        if (pwd == NULL)
        {
            if (rc != 0)
                errno = rc;
        }
        command = path + " " + ((pwd && pwd->pw_name) ? (pwd->pw_name) : "`/usr/bin/whoami`");
        if (verbose) command+=" -verbose";
        int sys_result = system(command.c_str());
        }
    }

static bool checkDirPresent(const char* dirPath)
    {
    bool result = false;
    if (dirPath == NULL) return result;

    if (access(dirPath, F_OK) == 0) // dir present
	result =  true;

    return result;
    }

std::string getUserName() {
    const int BufLen = 1024*10;
    char buffer[BufLen];
    struct passwd pwd;
    struct passwd *result = NULL;

    getpwuid_r(getuid(), &pwd, buffer, BufLen, &result);
    if (result)
        return result->pw_name;

    return "unknown";
}

static void cleanup_externalbus()
{
    boost::filesystem::directory_iterator bdi("/dev/shm");
    std::string lookingfor(getUserName() + "." + "extbus");
    for ( ; bdi != boost::filesystem::directory_iterator(); ++bdi)
    {
        if (boost::filesystem::is_regular_file(*bdi))
        {
            const std::string fileName(bdi->path().filename().string());
            if (fileName.find(lookingfor) != std::string::npos)
            {
                boost::interprocess::named_recursive_mutex::remove(fileName.c_str());
            }
        }
    }
    }

// end of file
