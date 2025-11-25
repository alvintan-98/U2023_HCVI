/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1998. All rights reserved.

	envif.cxx

	envif - enVision interface to/from the tester processes for
	enVision++.  This program spawns the other enVision processes and
	tools.

	Created: Jim Panopulos  March 19, 1998

	Purpose: envif is the server for the session (test program loaded) processes.
	envif will receive messages from clients (operatorTool, Qterm, etc) and act
	accordingly.

	Example:

	Performance:

	Bugs:	None known.

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:
       01-19-99  rst  Adding Region_Timer.
       01-20-99  rst  Adding to_transfer_autoprofiler() for auto-profile when
                      -profile is given to ltx_main()

 ***************************************************************************/
#include "object_load.hxx"
#include "utlrt.h"
#include "UTLErrorHandlerSA.hxx"
#include "thread_exception.hxx"
#include <sys/resource.h>
#include <fcntl.h>

#include <mtplib/mtp_client.hxx>
#include <mtplib/eal_server.hxx>
#include <mtplib/envif_server.hxx>
#include <include/cmds.h>
#include <TestProg.hxx>
#include "common_code.hxx"
#include <mtplib/mtbf_log.hxx>
#include <stdlib.h>
#include <include/util.h>

#include <Profiler/Region_Timer.hxx>
#include <motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <Xm/Xm.h>
#include <envif.hxx>
#include <stdio.h>

// CosmLib includes.
#include "cosmlib/file/FileUtil.h"
#include "comm_utils/TraceLog.h"
#include "comm_utils/TesterHost.h"
#include <system_error>
#include "uxi/Uxi.h"
#include "uxi/TesterHost.h"
#include "uxi/ProgramNotifyPublisher.h"

#include <uxi/UxiDefs.h>
#include <vector>
#include <string>
#include <filesystem>
#include <mutex>
#include <atomic>

#include "optionscfg/Options.h"

#include "InstanceLicensing.h"
#include "stgcore/licensing/client/Check.h"
#include "stgcore/licensing/client/Licensing.h"

#include "instancing_utilities/SlotsAndSegments.h"

namespace
{
    bool InitOptionsCfg()
    {
        stgcore::CustomerConfigOptions::AddProgramPath();
        return true;
    }
    bool dummy __attribute__((used)) = InitOptionsCfg();
}
LICENSE_CHECK("licenses for utlrt");

#include "ProgramSessionImpl.h"
#include "DatalogManagerImpl.h"
#include "ProductionImpl.h"
#include "UnisonifStrmImpl.h"
#include "ObjectsImpl.h"
#include "ProgramEvents.h"
#include "TestToolDebugSessionImpl.h"
#include "ExternalEquipmentManagerImpl.h"
#include "ProfilerImpl.h"
#include "crash_handler/CrashHandler.h"

#include "EncryptionLogging.h"
#include "encryption/EncryptionInterface.h"
#include "SubflowSyncPublisherImpl.h"


using namespace std;
namespace fs = std::filesystem;


// All our work is in LTXC.  This is the only namespace that should be global to whole file.
using namespace LTXC;

extern atomic<bool> utlrtDoneInitializing;

namespace stgcore {
    void InitializeEvFmon();
}

//********External Variables**************************

int ev_i_am_envif = 1;  // used to delete shmem and sem.
int envifLockFilePtr = -1;  // envif's lock file for 2 head mode.
boolean envifStopServerFlag = FALSE;  //used to break out of nested server
const int envifMaxPids = 100;
int envifChildPid[envifMaxPids];
ENVIF_EXIT_TYPE exit_type = ENVIF_EXIT_DEFAULT;

extern boolean envifWindowDisplay; // from envif_init.cxx
extern int envifDebug;  // from envif_init.cxx
extern int numEnvifPids; // from envif_signals.cxx
extern const char *envifNoTestProg; // from envif_init.cxx

Display *DisplayP = NULL;  // for update queue purpose JT 12-1-98
Window WindowID = 0;

struct timeval timeout;

// We are the server for TesterSessions.

static Uipc::LocalServer *uxiProgramServer = 0;
static Uipc::LocalServer *utlProgramServer = 0;
static Uipc::LocalServer *syncServer = 0;

extern "C" { static void do_at_exit(); } // to be executed when envif exits

//for socket communication used in the thread
static SOCK_IPC envifServerSock;
pthread_t envif_main_tid    = 0;
pthread_t envif_msg_tid     = 0;
void start_envif_msg_thread();
void destroy_envif_server();

//********Functions in other envif files***************

void initEnvironment();                // In envif_init.cxx
void envifInit(int argc, char** argv); // In envif_init.cxx
void envifFinishInit();                // In envif_init.cxx
void initialize_cadence_pid( void );    // in EAL/enVaccessLib_Tool.cxx
int EV_ServerLoopCondition(int);  // in envif_helper.cxx

extern void recordSelectFd(int size, const fd_set *fdset);


/*********************************************************
setupEnVisionScript is used to turn on shared memory bits
from a file, when envif is coming up, so tr_debugs can 
be observed in an automated fashion.  To use this,
simply put a file "SetupEnVisionScript" anlong LTXPATH,
a fill it with the statement id name ( as you would see
it in control_motif ) and a hex pattern for the bits
you want set, its that easy. 3-2-00 VG
*********************************************************/
extern const char* SETUP_ENVISION_SCRIPT; // in $ms/4gl/envdebug/ENVDebugOption.cxx
#include <envdebug/ENVDebugOption.hxx>
void setupEnVisionScript() // from LTXun01931 ot hangs in loading state. 1-4-99 VG
{
  char stid_str[512] = "";
  char buf[1024] = "";
  signed int value = 0;
  statement_id stid;
  char *presetup = (char *)tr_find_file( getenv("LTXPATH"), SETUP_ENVISION_SCRIPT);
  if ( presetup != NULL )
    {
      FILE *fp = fopen( presetup, "r" );
      if ( fp )
	{
           while( fgets( buf, 2000, fp ))
              if(( strstr( buf, ENVDebugOptionCallback::CmdName.getSafeString() ) == NULL ) &&
                 ( sscanf( buf, "%511s %lx", stid_str, (unsigned long*)&value ) == 2 ))    //SPR 161389 
	    {
	      stid = name_to_statement_id ( stid_str );
	      if (stid != 0)
		{
		  ev_sid_ptr->data[stid].DebugFlags = value;
		}
	    }
	  fclose(fp);
	}
    }
}

/*********************************************************
addEnvifChildPid is used to add pids of envif children
that do not have tr_main in them.
*********************************************************/
void addEnvifChildPid(int pid)
{
  if (numEnvifPids >= envifMaxPids) {
    TEXT string[20] = "";
    time_str(string);
    fprintf(stderr, "%s ERROR addEnvifChildPid max children reached.\n", string);
    return;
  }
  envifChildPid[numEnvifPids] = pid;
  numEnvifPids++;
}


/***********************************************************
initEnvifPidArray is used to initialize the values to 0
***********************************************************/
void initEnvifPidArray()
{
  for(int ii=0; ii<envifMaxPids; ii++) 
    envifChildPid[ii] = 0;
}


/***********************************************************
envifSetDisplay checks if DISPLAY variable is set.  If not
set then it sets it to :0.0.
***********************************************************/
void envifSetDisplay()
{
  char *displayVar = getenv("DISPLAY");
  TEXT string[20] = "";
  time_str(string);
  if(displayVar == NULL) { //set the display variable
    static char envifDisplayVar[PATH_MAX];
    sprintf(envifDisplayVar, "DISPLAY=:0.0");
    if(putenv(envifDisplayVar) != 0)
      fprintf(stderr, "ERROR envifSetDisplay putenv error: %s\n", envifDisplayVar);
  }
}


/************************************************************
envifInitLockFile is used so only one head can continue.
envif will try to create a file ptr for a file in /tmp.
The fcntl call is what blocks until the file descriptor is 
closed.
************************************************************/
void envifInitLockFile()
{
  char filename[PATH_MAX];
  TEXT string[20] = "";
  
  sprintf(filename,"/tmp/utlrtLockFile.%s", tr_sp->tester_name);
  int orig_mask = umask(0);  //open mask so file can be opened to the world.
  if((envifLockFilePtr = open(filename, O_RDWR | O_CREAT, 0666)) == -1) {
    perror(filename);
    time_str(string);
    fprintf(stderr, "%s Error utlrtInitLockFile open failed\n", string);
  }
  umask(orig_mask);  // restore old mask
  
  //now create lock to block until file is closed.
  struct flock lock;
  memset( &lock, 0, sizeof( lock ));
  lock.l_whence = 0;
  lock.l_len = 0;
  lock.l_start = 0;
  lock.l_type = F_WRLCK;
  
  if ((fcntl(envifLockFilePtr, F_SETLKW, &lock)) == -1) {
    perror(filename);
    time_str(string);
    fprintf(stderr, "%s Error unisonInitLockFile fcntl failed\n", string);
   }
}


/***********************************************************
envifCloseLockFilePtr is used to close the file ptr so the 
next envif can get it.  This should be called after the 
tester tcid and semaphore is created.
************************************************************/
void envifCloseLockFilePtr()
{
  if(envifLockFilePtr != -1)
    close(envifLockFilePtr);
  envifLockFilePtr = -1;

}


/*************************************************************
envifSwitchLogFile now creates a log file 
$LTXHOME/testers/<tester_name>/log/utlrt_1.log for the log file.
This routine finds the matching /opt/ltx/utlrt.tcid.log file 
and renames it.
***************************************************************/
void envifSwitchLogFile()
{
  char filename[FILENAME_MAX];
  char newName[FILENAME_MAX];

  boolean foundFile = FALSE; 

  // find the utlrt.log file for this session.
  sprintf(filename, "/opt/ltx/utlrt.%d.log",tr_sp->tcid);

  snprintf(newName, FILENAME_MAX, "%s/testers/%s/log/utlrt_1.log", EV_NS(getenv("LTXHOME")), EV_NS(tr_sp->tester_name));
  FILE *p1 = fopen(newName, "r");
  if(p1 != NULL) { // file exists
    char bakName[FILENAME_MAX];
    snprintf(bakName, sizeof(bakName), "%s.bak", newName);
    rename(newName, bakName);
    chmod(bakName, 00666);  
    fclose(p1);
  }
}

void preExit()
{
	exit_type = ENVIF_UNLOAD;

        if (stgcore::Encryption::IsProtectedProgram())
            stgcore::Encryption::log("unloaded an encrypted program: ", true);

	// Always call this directly, otherwise the underlying code we care about
	// may have already destructed (thus causing segment violations.)
        
	extern void envif_cleanup( int sig, int code, sigcontext *scp,char *addr);
	envif_cleanup(0, 0, 0, 0);
}

 
/***********************************************************************
  This is the envif Command Server Function.
  When envif receives a message this routine is called.  The socket 
  creation is hidden at this layer, all we know is a message has been
  sent to envif.  mtp_client and mtp_server has the code that handles
  the wrapping.
***********************************************************************/
int EV_EnvifCommandServer(IPC_MSG &msg)
{
  // This function looks at DSP_HDR and switches on the command found
  // in the header.  envif specific comands are handled in this switch
  // statement while all other commands are passed to eal_server for
  // action.

  DSP_HDR *hdr = msg.rhdr();

  // Most of the commands are handled by eal_server and this is the
  // default condition.
  // This switch statement are for envif specific commands.  When the 
  // commands are implemented the switch statement will grow.

  TEXT string[20] = "";

    switch (hdr->cmd)
    {

  case CMD_ENVIF_RELEASE_RESOURCES:
  {  // exit envif when this command is given
    STS sts;

    BOOL led_prompt = TRUE;
        msg.read(led_prompt, sts);

    // reply to socket connection
    sts.clear();
        msg.reply(STS_OK, sts);
        if (!sts.ok())
        {
            time_str(string);
            fprintf(stderr, "%s Error replying to RELEASE RESOURCES command: %s\n",
                    string, sts.msg());
      }

    // send result back to client
    BOOL bool_result = FALSE;
        msg.write_data(&bool_result, sizeof(bool_result), sts);
    msg.close_write(sts);

    // This is how envif exits.
        UtlrtSignals::exitMainLoop();
        break;
    }
     
  default:
    if (rpc_handler_eal(msg))
	envif_rpc_handler(msg);
    break;
  }
  msg.close_read();
    
  // Ends up back in select after finishing up call.
  return 0;
}

#define MAX_EVOBJECTS 32000    
extern "C"  { // 90046 07-27-2004 MEM
int  tool_non_fatal_X11_errors (Display *dP, XErrorEvent *x_error )
{ 
   char msg[256];
   memset(msg, 0, sizeof(msg));

   if (dP && x_error) 
   {
      XGetErrorText ( dP, x_error->error_code, msg, sizeof(msg)-1 );
      if ( x_error->error_code == BadWindow && x_error->resourceid > 0 )
      {
          // clean up the bad windows as best as we can... otherwise we might 
          // have system performance issues.
         TR_DEBUG0 ( ENVIF,BIT_1,0,"tool_non_fatal_X11_errors() BadWindow detected.");

         SharedMemory::lock shmLock;
         int matched = False;

         matched = EV_CURTP->UnregisterAll ( x_error->resourceid ); // check testprog, both lists

         TR_DEBUG2 ( ENVIF,BIT_1,0,
           "tool_non_fatal_X11_errors() WindowID 0x%X %s in the TestProg", 
                        x_error->resourceid, (matched == TRUE) ? "was":"wasnt" );

         if ( matched == FALSE )                 // it wasn't in the testprog
         {                                       // we'll have to search the symboltable
            BaseSymbol *objects[MAX_EVOBJECTS];  // and check all the objects.
            int ii=0, num=0;
            //for ( ii = 0; ii<MAX_EVOBJECTS; ii++ ) objects[num] = NULL; // zip list 7-29-93 VG
            memset(objects, 0, MAX_EVOBJECTS*sizeof(BaseSymbol*));

            num = EV_GetObjectPtrList( objects, MAX_EVOBJECTS, EV_NOTHING, NULL, TRUE );
            TR_DEBUG1 ( ENVIF,BIT_1,0,
                 "tool_non_fatal_X11_errors() BadWindow scanning symbol table %d objects", num );
            for ( ii = 0; ii<num; ii++ )
            {
               if ( objects[ii] )
               { 
                  if ( objects[ii]->AmIRegistered( x_error->resourceid ) )
                  {
                     TR_DEBUG2 ( ENVIF,BIT_1,0,
                       "tool_non_fatal_X11_errors() WindowID 0x%X is in object %s, removing...", 
                        x_error->resourceid, objects[ii]->GetFullName()  );
                     objects[ii]->UnRegister( x_error->resourceid );
                     matched = True;
                  }
               }
            }
         }

         TR_DEBUG1 ( ENVIF,BIT_1,0,"tool_non_fatal_X11_errors() done with scan. matched = %d", matched );
         return ( 0 ); // we were may or may not have been successful in cleaning 
                       // up the bad window 
      }
      
      // we either didn't get a BadWindow or we weren't able to clean it up
      // all messages go to the tool's status bar.
      int msg_length = strlen(msg);
      const char *msg_format = " Display %X, Resource %X, Serial number %d, code %d:%d";
      int format_length = strlen(msg_format) + 51; // leave plenty of room for the additional
   }
   return 0;
}
}    //extern "C"
static void create_envif_server()
{
    STS sts;
    TEXT string[20] = "";

    Region_Timer rt( "create_envif_server", __FILE__, __LINE__, 0 );

    time_str(string);
    
    envifServerSock.make_connect_sock(eEnvifServer, sts);
    if (!sts.ok())
    {
        time_str(string);
        fprintf(stderr,"%s envif: ERROR - failed to create envif server socket: %s\n",
                string, sts.msg());
        exit(0);
    }
    envifServerSock.publish_service((NC_TEXT)EV_NS(tr_sp->tester_name), eEnvifServer, sts);
    if (!sts.ok())
    {
        time_str(string);
        fprintf(stderr,"%s envif: ERROR - failed to publish envif server service: %s\n",
                string, sts.msg());
        exit(0);
    }
    listen(envifServerSock.sid(), 5); //listen for client connection
}

void destroy_envif_server()
{
    STS sts;
    TEXT string[20] = "";

    time_str(string);
    
    envifServerSock.unpublish_service((NC_TEXT)EV_NS(tr_sp->tester_name), eEnvifServer, sts);
    if (!sts.ok())
    {
        time_str(string);
        fprintf(stderr,"%s envif: ERROR - failed to unpublish envif server socket: %s\n",
                string, sts.msg());
    }
    envifServerSock.close(sts);
    if (!sts.ok())
    {
        time_str(string);
        fprintf(stderr,"%s envif: ERROR - failed to close envif server socket: %s\n",
                string, sts.msg());
    }
}

static int handle_envif_server_client_msg(int clientFd)
{
    //read the command, process the command
    int command = 0; 
    int rd = 0;
    TEXT string[20] = "";
    int ret_sts = 0; 
    
    if ((rd = read(clientFd, &command, sizeof(int))) != sizeof(int))
    {
        if (rd == 0) //client disconnection
        {
        }
        else
        {
            char szError[1024];
            time_str(string);
            fprintf(stderr,"%s envif: error reading command from client! - %s\n",
                    string, strerror_r(errno, szError, 1024));
        }

        return -1; //error
    }

    switch (command)
    {
      case CMD_ENVIF_ABORT_LOAD:
        {
            // Don't interrupt any exit (crash, abort or unload) already in
            // progress.  The state notification generated when the
            // abort/unload is finished should take care of unblocking all
            // abort/unload requests.  2004-09-30 jhj (spr 93014)
            if (exit_type != ENVIF_EXIT_DEFAULT) break;

            STS sts;
            char *program_name = NULL;
            char program_path[PATH_MAX] = "";
            
            time_str(string);

            strcpy(program_path, tr_sp->envif_filename);
            
            if (strcmp(program_path, envifNoTestProg))
            {
                if ((program_name = strrchr(program_path, '/')) != NULL)
                    *program_name++ = '\0'; // null terminate
                else
                    program_name = program_path; 
            }
            
            // log the abort load event
            log_event((NC_TEXT)tr_sp->tester_name, (NC_TEXT)"load", (NC_TEXT)"abort", 
                      (NC_TEXT)(program_name ? program_name : "(null)"),
                      program_path, &sts, tr_sp->test_head + 1);
            
            if(!sts.ok())
            {
                time_str(string);
                fprintf(stderr, "%s envif: ERROR log_event for CMD_ENVIF_ABORT_LOAD: %s\n", string, sts.msg());
            }
            
            // Send StateNotification that ABORT_LOAD occurred.
            EV_CURTP->EVXStateNotification(EVX_PROGRAM_ABORT_LOAD,"Program Abort Load");

            // This pthread_kill will cause the main thread to throw an exception and clean up envif before exiting.
            pthread_kill(envif_main_tid, SIGUSR1);
            
            // No need to send a reply back
            ret_sts = 0;
            
            // Don't exit the thread.  Always let the main thread to
            // conditionally cancel/terminate this thread
            break;
        }
      default:
        time_str(string);
        fprintf(stderr,"%s envif_server_thread: bad command: %d\n", string, command);
        ret_sts =  -1; //error
    }

    return ret_sts;
}


static atomic<bool> envifServerStop(false);

void stopEnvifServer()
{
    envifServerStop = true;
}


static void* process_envif_server_client_msg(void *)
{
    // Totalview 2020 supports showing thread names
    pthread_setname_np(pthread_self(), "EnvifClientMsg");
    // block asynchronous signals for this thread, let the main thread
    // handle those signals.  However, do catch synchronous signals
    sigset_t sigBlockSet; // set to hold signal masks
    sigfillset(&sigBlockSet); // fill the set with all signals supported by the system

    // unblock signals we want to catch for this thread
    sigdelset(&sigBlockSet, SIGILL);
    sigdelset(&sigBlockSet, SIGFPE);
    sigdelset(&sigBlockSet, SIGBUS);
    sigdelset(&sigBlockSet, SIGSEGV);
    pthread_sigmask (SIG_BLOCK, &sigBlockSet, NULL); // activate the signals

    int maxfd = envifServerSock.sid();
    int clifd = -1; //client socket connection fd
    int selStart = 0; //where to start check for socket connection in each loop
    int j = 0; //index
    fd_set selSet; //the set of fd to select
    fd_set tempSet; //temporary set used in select
    FD_ZERO(&selSet);
    FD_SET(envifServerSock.sid(), &selSet);
    TEXT string[20] = "";

    while (!envifServerStop)    //loop forever until terminate
    {
        try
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

        // Timeout every second so we can check the envifServerStop flag

        struct timeval timeout = {1, 0};
        if (select(maxfd+1, &tempSet, (fd_set *)0, (fd_set *)0, &timeout) < 0)
        {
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
                if (j == envifServerSock.sid()) //server socket
                {
                    clifd = accept(j, 0, 0);
                    if (clifd < 0)
                    {
                        continue;
                    }
                }
                else
                {
                    clifd = -1; //so it won't be necessary to add the next loop

                    //handle this client
                    handle_envif_server_client_msg(j);

                    //This connection is intended to be a one time shot.
                    //So, close the connection after reading the client message
                    shutdown(j, SHUT_RDWR); // close() is ok also
                    FD_CLR(j, &selSet);
                }
            }
        } while (j != selStart);
    }
        catch (LTXC::Exception::CaughtSignal&)
        {
        }
    }

    return ((void *) 0);
}


void start_envif_msg_thread()
{
    Region_Timer rt( "start_envif_msg_thread", __FILE__, __LINE__, 0 );

    create_envif_server();
    pthread_create(&envif_msg_tid, NULL, process_envif_server_client_msg, NULL);
}


/**********************************************************************
 do_at_exit() is executed when envif exits.
 *********************************************************************/
static void do_at_exit()
{
  STS sts;
  TEXT string[20] = "";

  // Log session end event into the tester log
  sts.clear();
  //don't use tr_sp since the shared memory is already removed
  //envif should have saved a global copy of tester name and test head
  char *tester_name = getenv("LTX_TESTER");
  if (tester_name)
      log_event(tester_name, (NC_TEXT)"session", (NC_TEXT)"end", (NC_TEXT)"", (NC_TEXT)"", &sts, 1); //hard coded head 1
  else
      sts.error("Unable to get tester name!\n");
  if(!sts.ok()) {
     time_str(string);
     fprintf(stderr,"%s envif: Error: failed to log 'session end' event: %s\n", string, sts.msg());
  }
}

#define ENVIF_STACK_LIMIT_MB (32) // 32MB
#define ENVIF_STACK_LIMIT    (ENVIF_STACK_LIMIT_MB*1024*1024)

// Increase the stack size if we're not already large enough. If it is infinite, set it to our
// desired size because without doing this, the OS has to guess for trhead stacks.  It usually
// then guesses low, 2MB on linux.

static void envifSetStackLimits() {
    struct rlimit my_slimit;

    // Memset this for safety
    memset( &my_slimit, 0, sizeof(my_slimit) );

    // Read in the limits
    getrlimit( RLIMIT_STACK, &my_slimit );

    // If our desired stack limit is above the current (or the current is unlimietd), we need
    // to set it.
    if( ENVIF_STACK_LIMIT > my_slimit.rlim_cur || my_slimit.rlim_cur == RLIM_INFINITY ) {

        // The desired stack limit is below the max, or the max is unlimited, set to the
        // desired limit
        if( ENVIF_STACK_LIMIT <= my_slimit.rlim_max || my_slimit.rlim_max == RLIM_INFINITY ) {
            my_slimit.rlim_cur = ENVIF_STACK_LIMIT;

        // Set it to the highest possible if the max is below the desired stack limit
        } else {
            my_slimit.rlim_cur = my_slimit.rlim_max;
        }
    }

    // Set the limit and error if we don't succeed
    if( setrlimit( RLIMIT_STACK, &my_slimit ) == -1 ) {
        char buf[1024];
        strerror_r( errno, buf, sizeof(buf) );
        fprintf( stderr,      "ENVIF Warning: Could not set stack limit to %dMB (%s)\n",
                 ENVIF_STACK_LIMIT_MB, buf );
    }

}


extern const char *GetTesterDir(const char *testerName);

namespace
{
  static void HandleException(std::exception *exception)
  {
    using namespace LTXC::Exception;
    CaughtSignal *caughtSig(dynamic_cast<CaughtSignal*>(exception));
    std::stringstream message;

    // What message do we need to display?

    if (exception == 0) {
      message << "An unknown exception has occurred.";
    }
    else if (caughtSig)	{
      message << caughtSig->what()	<< " A stack trackback has been stored in /tmp/ltxc_crash_logs";
    }
    else
    {
      message << exception->what();
    }

    // Now output the message (if there is one).
    if (!message.str().empty())
    {
      message << " The issue is likely to continue unless something is changed to correct it. ";
      message << " If you feel this issue is caused by a bug, please use /ltx/scripts/linperf (as root if possible) ";
      message << " to collect diagnostic data and contact your local support organization.";

      UTL_ReportError(UTL_ERR_GENERIC_WARNING, message.str().c_str());
    }
  }
}

namespace {
    // This won't be accessed before main / outside of this translation unit, so safe as a global variable:
    std::unique_ptr<stgcore::UtlrtInstanceLicense> instancingLicenseHolder;

    void initInstancingLC(std::string const& testerPath)
    {
        // LICENSING setup and instancing license check:
        // Load the new FNE license restriction file
        try
        {
            SharedMemory::lock shmLock;
            auto userDataPath = fs::path(testerPath) / "user_data";
            stgcore::Licensing::ConfigureUnisonPaths(EV_CURTP->GetAioDefaultPath() ?: "", userDataPath.string());
        }
        catch (std::exception&)
        {
            // Ignore exceptions for now - we may want to output them to errortool or a logfile.
        }

        // Tell licensing to disable expiration warnings for Development if configured:
        try
        {
            auto cfgOptions = stgcore::CustomerConfigOptions::Parse();
            if (cfgOptions.licensing.disable_expiration_warnings)
                stgcore::Licensing::DisableExpirationWarnings();
        }
        catch (std::exception&)
        {
        }
        
        // envifInit MUST be done before checking isInstanced as instanceCount is passed 
        // in as a command line arg
        if (tr_sp->isInstanced())
        {
            std::string programPath;
            {
                SharedMemory::lock shmLock;
                // This will have been set by envifInit for -load
                programPath = EV_CURTP->GetAioDefaultFullFilename() ?: "";
            }

            try
            {
                // If we're index 0, enable license logging to the tester dir
                if (tr_sp->instanceIndex == 0)
                {
                    auto baseTesterPath = stgcore::CommUtils::TesterHost::getBaseTesterPath(testerPath);
                    auto licenseLogPath = fs::path(baseTesterPath) / "log/license.csv";
                    stgcore::Licensing::SetLogProgramId(programPath);
                    stgcore::Licensing::SetLogFile(licenseLogPath.string());
                } else {
                    // Otherwise, if we are not instance 0, wait for the session log to be ready (or timeout after 1 second)
                    // This is because it's not guaranteed which utlrt will try and checkout the license first,
                    // but we want to log it, so instance 0 logging needs to be setup first
                    // We don't need to wait long here as if we don't log it, that's not the end of the world
                    // Preferably, we'd use an IPC semaphore or similar to line everything up here
                    for(size_t it = 0; it < 100 && !stgcore::Licensing::SessionLogReady(); ++it)
                        std::this_thread::sleep_for(10ms);
                }

                auto slotsAndSegments = stgcore::InstancingUtilities::GetSlotsAndSegmentsForAdapterBoard(programPath, ObjectProcess::DefaultAdapterboard);
                auto counts           = GetInstanceAndSlotCounts(slotsAndSegments);
                // License check for Instancing, done in every instance but against the .0's license API server
                instancingLicenseHolder = std::make_unique<stgcore::UtlrtInstanceLicense>(counts.instances, counts.uniqueSlots);

                // Generate the slots and segments data for UTLDriverManager
                auto instanceSlotsAndSegmentsData = stgcore::InstancingUtilities::GetInstanceActiveSharedSegmentData(slotsAndSegments, tr_sp->instanceIndex);
                stgcore::InstancingUtilities::SetGlobalInstanceActiveSharedSegmentData(std::move(instanceSlotsAndSegmentsData));
            }
            // If we get an ascii io or license error, exit early
            catch (std::exception& ex)
            {
                if (tr_sp->instanceIndex == 0)
                {
                    auto baseTesterName = stgcore::CommUtils::TesterHost::getBaseTesterName(testerPath);
                    LTXC::Uipc::RemoteServer sessionServer(baseTesterName, "UxiTesterSession");
                    LTXC::Uxi::ErrorPublisher publisher(sessionServer, "ErrorPublisher");
                    publisher.SendMessage(LTXC::Uxi::ErrorSeverity::Fatal, ex.what(), {});

                    LTXC::Uipc::RemoteServer hostServer(baseTesterName, "UxiHostSession");
                    LTXC::Uxi::TesterHost host(hostServer, "TesterHost");
                    host.Kill("");
                }
                exit(1);
            }
        }
    }
}

/**********************************************************************
arguments passed to envif:
argv[0] = envif
argv[1] = -tname
argv[2] = tester name
argv[3] = -head
argv[4] = head number
argv[5] = -load
argv[6] = filename
argv[7] = -new
argv[8] = -restart
argv[9] = -NOTTC

**********************************************************************/

int tr_main(int argc, char** argv)
    {
    EV_CURTP->EVXStateNotification(EVX_PROGRAM_LOAD_CONT, "0; Unison program executive starting");

    try // catch signal exception that could be caused by the message thread receiving an ABORT_LOAD command
    {
        //bool in_hardware_mode = true;
    for (int zz = 1; zz < argc; zz++) {
	if ((argv[zz] != NULL) && (strcmp(argv[zz], "-simulate") == 0)) {


            //in_hardware_mode = false;
	    break;
	}
    }
    // Get the infrastructure type from unison_config
    // If the infrastructure type is DMD then use the diamond_tester_lock
        //char* tester_name = NULL;
    for (int zz = 1; zz < argc; zz++) {
	if ((argv[zz] != NULL) && (strcmp(argv[zz], "-tname") == 0)) {
	    if (argv[zz+1] != NULL) {
            //tester_name = argv[zz+1];



            }
            break;
	}
    }

    volatile int wait_on_start = 0;

    envif_main_tid = pthread_self(); //get the main thread id

    Expr::SetUnisonifThreadId(envif_main_tid);
    
    STS sts;
    TEXT string[20] = "";
    if( getenv("DEBUG_ENVIF") != NULL )
        {
        fprintf(stderr,"ENVIF PAUSED Waiting 10 sec... attach workshop?\n");
        sleep(10);
        }

    if(getenv("ENVIF_WAIT_ON_START") != NULL)
    {
        wait_on_start = 1;
        EV_CURTP->EVXStateNotification(EVX_PROGRAM_LOAD_CONT, "1; ENVIF_WAIT_ON_START is set, waiting...");
    }

    while (wait_on_start == 1)
        {
        sleep (1);
        }
    
    //Initialize envifPid Array
    initEnvifPidArray();

    // turn on our x error handlers. Note that we feed in our own nonfatal as we want to
    // try and clean up // 90046 07-27-2004 MEM
    ev_setup_X11_error_handlers(); // sets up the default error handlers.
    XSetErrorHandler ( tool_non_fatal_X11_errors ); // overwrite the default nonfatal.

    // Set the stack limits
    envifSetStackLimits();
    
    //Set display varible if needed
    envifSetDisplay();

    //
    // UIPC interface initialization
    /////////////////////////////////////////////////////////////////////////////////////////////
    // UXI API
    uxiProgramServer = new Uipc::LocalServer;
    uxiProgramServer->serve(new ProgramSessionImpl(), "ProgramSession");
    uxiProgramServer->serve(new DatalogManagerImpl(), "DatalogManager");
    uxiProgramServer->serve(new ProductionImpl(), "Production");
    uxiProgramServer->serve(new ObjectsImpl(), "Objects");
    uxiProgramServer->serve(new ExternalEquipmentManagerImpl(), "ExternalEquipmentManager");
    uxiProgramServer->serve(new ProfilerImpl, "Profiler");
    uxiProgramServer->serve(Uxi::getProgramEventsPublisher(), "Uxi::ProgramEventsPublisher");
    uxiProgramServer->serve(Uxi::ProgramNotifyPublisherSingleton::instance(), "ProgramNotifyPublisher");
    uxiProgramServer->publishService(tr_sp->tester_name, "UxiProgramSession");

    // Utility interfaces, internal to this Unison session only
    utlProgramServer = new Uipc::LocalServer;
    utlProgramServer->serve(new UnisonifIoStreamImpl(), "UnisonifIoStream");
    utlProgramServer->serve(new TestToolDebugSessionImpl(), "TestToolDebugSession");
    utlProgramServer->publishService(tr_sp->tester_name, "UtlProgramServer");

    // Initialize envif, parse arguments
    envifInit(argc, argv);

    // TODO: until we fix the logic in the trace log, set the environment variable to force it to use the tester link
    std::error_code ec;
    std::string testerPath = std::filesystem::read_symlink("/opt/ltx/testers/" + std::string(tr_sp->tester_name), ec).string();
    setenv ("LTXC_TRACELOG_DIR", (testerPath + "/log").c_str(), 1);
    stgcore::CommUtils::TraceLog::setTester(tr_sp->tester_name);
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "after parse arguments" << std::endl;

    // Initialize CrashHandler with application
    stgcore::CommUtils::CrashHandler::getInstance()->setTesterName(EV_NS(tr_sp->tester_name));

    // envifInit MUST be done before checking isInstanced as instanceCount is passed 
    // in as a command line arg
    if (tr_sp->isInstanced())
    {
        try
        {
            syncServer = new Uipc::LocalServer;
            syncServer->serve(stgcore::SubflowSync::SubflowSyncPublisherImpl::instance(), "SubflowSync");
            syncServer->publishService("SubflowSyncServer");
        }
        catch (std::exception& e)
        {
            time_str(string);
            fprintf(stderr,"%s envif: Error: failed to start server for MIU synchronization. Instance APIs may not work properly: %s\n", string, e.what());
        }
    }

    // Register a exit function with atexit()
    atexit(do_at_exit);

    initInstancingLC(testerPath);
    
    // Used to force the init to happen from the main thread so that PR_SET_PDEATHSIG works as expected, ie.
    // This causes ev_fmon to get a signal when the main() thread of utlrt exits, instead of the exec_thread, or some other thread
    // This is important as we need ev_fmon around until libraries are unloaded etc.
    stgcore::InitializeEvFmon();

    // Set signal catching routines
    // Enable these after the above initInstancingLC function as it might exit trigger signals on license failure
    UtlrtSignals::installSignalHandler();
    UtlrtSignals::setDuringProgramLoad(true);
    
    // Log session begin event into the tester log
    sts.clear();
    log_event(tr_sp->tester_name, "session", "begin", "", "", &sts, tr_sp->test_head+1);
    if(!sts.ok())
        {
        time_str(string);
            fprintf(stderr,"%s envif: Error: failed to log 'session begin' event: %s.\n", string, sts.msg());
        }

    // Initialize lock file ptr
    envifInitLockFile();
    
    // Switch Log file to tester and head specific
    envifSwitchLogFile();
    
    // Initialize enVision envrionment
    initEnvironment();
    
    // Force $DMD to point to $CUSTOMER_DIR/SiteConfig
    Cosmos::BaseException::defineProductName("UNISON");
    std::string custDir(Cosmos::FileUtil::getArchPath());
    std::string value = custDir+"/SiteConfig";
    setenv("DMD", value.c_str(), 1);

    // Start the envif server thread
    start_envif_msg_thread();
    
    // Initialize cadence procs
    initialize_cadence_pid();
    
    // Set up service to NICIF
    sts.clear();
    
    if (tr_sp->test_head == 0)
        MTP_Client::RegisterCallback(eEnvif_1, EV_EnvifCommandServer,sts);
    if(!sts.ok())
        {
        time_str(string);
            fprintf(stderr,"%s envif: ERROR RegisterCallback: %s\n", string, sts.msg());
        exit(0);
        }
    
    // LTXun09782 enhance debugging services in envif. 03-02-00 VG
    setupEnVisionScript();
    
    // Register with nicif and spawn children 
    envifFinishInit();
    
    ProfilerControl::argumentTransfer( "Envif_Init" );
        UtlrtSignals::setDuringProgramLoad(false);
    
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "enter server loop" << std::endl;
    //enter server loop
        struct timeval poll = {0, 100000};
        MTP_Server_ServerLoop loop_head1(LTXServiceMask(eEnvif_1), EV_ServerLoopCondition, &poll);
        // MTP_Server_ServerLoop loop_head1(EV_ServerLoopCondition, &poll);
        loop_head1.Set_Exception_Callback( HandleException); // This is the exception handling function that mtp_server will use
        loop_head1.Start_ServerLoop(DEV_ENVIF_1);
    }
    catch (...)
    {
        STS sts;
        log_event(tr_sp->tester_name, "exception", __FUNCTION__, "", "", &sts);
    }
    
    preExit();
    return 0;
}
