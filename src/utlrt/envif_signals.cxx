/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1998. All rights reserved.

	envif_signals.cxx

	envif - enVision interface to/from the tester processes for
	enVision++.  This program spawns the other enVision processes and
	tools.

	Created: Jim Panopulos  March 19, 1998

	Purpose: This file has the signal catching functions used by envif.

	Example:

	Performance:

	Bugs:	None known.

	Limitations & Side effects:

	Coding and Maintenance Information:

 ***************************************************************************/
#include "utlrt.h"
#include <TestProg.hxx>
#include <GhostExec.hxx>
#include <common_code.hxx>
#include <envif.hxx>
#include <stdlib.h>
#include <unistd.h>
#include <mtplib/nicif_client.hxx>
#include <mtplib/mtp_client.hxx>
#include <mtplib/evx_utils.hxx>
#include <mtplib/enVaccessLib_Client.hxx>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <mtplib/mtbf_log.hxx>
#include <wait.h>
#include <sys/wait.h>
#include <pthread.h>
#include <signal.h>
#include <mtplib/tcid.hxx>

#include <Profiler/Region_Timer.hxx>
#include <EAL/enVaccessLib_IOStream.hxx>
#include "include/util.h"
#include "include/strlib_subs.h"
#include "UtlDatalogMethod.h"
#include "crash_handler/CrashHandler.h"
#include "dlog/EV_DlogProgInfo.hxx"
#include "uipc/UipcLocalServer.h"

#include "thread_exception.hxx"

static int more_timeout = 1;
#include <ucontext.h>
#include "UTLErrorHandlerSA.hxx"
#include "cosmlib/exception/BaseException.h"
#include "thread_exception.hxx"
#include "comm_utils/TraceLog.h"

#include <boost/atomic.hpp>

#include <errno.h>

boost::atomic<bool> & utlrt_children_killed();

// To enable destructing the symbol table object for HUTs uncomment the following
// line. This was added to remove memory leaks which occur because pointers to symbols
// are in shared memory object, but these object do not get destructed in the HUT 
// environment, shared memory is simply removed during the unload.

// #define ENABLE_HUT_SYMBOL_TABLE_DESTRUCT 1

/***************************************************************************
external functions
***************************************************************************/
void envifInitLockFile(); // In envif.cxx
void envifCloseLockFilePtr(); // In envif.cxx
void destroy_envif_server(); // In envif.cxx
void remove_tpa_sem(); // In envif_tpaServer.cxx
void remove_tpa_shmem(); // In envif_tpaServer.cxx

/***************************************************************************
***************************************************************************/
void envif_cleanup(int sig, int code = 0, sigcontext *scp = 0, char *addr = 0);
boolean under_ltxhome();
void log_performance_data(int head, const char *leafName);
void remove_shmem(int);
void remove_cadence_process();
void kill_process(int pid, const char *processName = NULL);
void envifDoHandleChildExit();

bool TestForChange();
void mtp_run_start(EVX_MSG &msg_arg, int *power_status);
void evGetTester(ev_action action);
extern boolean GhostShowReset;
boolean FinishReset(boolean ShowReset);
void dlog_unload_event();
void evReleaseTester(boolean exec_system_reset, ev_action action = EV_BEGIN_ACTIONS, bool processUTLEvent = true);
void mtp_run_done(EVX_MSG &msg_arg);
extern boolean evtc_is_resetting;
void GdtLoadActions(int action);
void ev_program_load_event(bool doModeCheck, bool isLoad = false, bool isStart = false);
extern void stopEnvifServer();
extern void stopExecThread();

/**************************************************************************
***************************************************************************/
#define CHECK_PROCESS 0
#define PROCESS_IS_TOAST -1

/**************************************************************************
**************************************************************************/
int led_process_id = 0;
int numEnvifPids = 0;     
boolean envifHandleChildExit = FALSE; 	// Set TRUE if sigchild occured.
extern int envifChildPid[];       // defined in envif.cxx.   
extern char *tr_program_name;
extern NICIF_CLIENT *nicif_client;    // Defined in envif_init.cxxS
extern boolean envifStopServerFlag;  // Defined in envif.cxx
extern pthread_t envif_msg_tid; // Defined in envif.cxx
extern pthread_t envif_main_tid; // Defined in envif.xx
extern ENVIF_EXIT_TYPE exit_type; // defined in envif.cxx


/*******************************************************************
tell nicif that envif is going away.  Do this with the 
is_program_loaded call.
**********************************************************************/
void TellClientsEnvifExit(NICIF_CLIENT * nc)
{
   Region_Timer rt( "TellClientsEnvifExit", __FILE__, __LINE__, 0 );
  STS sts;
  TEXT string[20] = "";

  if (nc == NULL) {
    time_str(string);
    fprintf(stderr, "%s TellClientsEnvifExit: nic client = NULL.  Cannot talk with nicif\n",string);
  }
  else {

    // set envision loaded to NO
    sts.clear();
    nc->set_envision_loaded( NO, sts );
    if( !sts.ok() )
      {
       time_str(string);
       fprintf( stderr, "%s Error TellClientsEnvifExit set_envision_loaded: %s\n",string,
                sts.msg() );
      }

    // set program loaded to NO
    sts.clear();
    nc->set_program_loaded(NO, sts);
    if (!sts.ok())
      {
      time_str(string);
      fprintf(stderr, "%s Error TellClientsEnvifExit set_program_loaded: %s\n",string,sts.msg());
      }

    // set load status to EVX_LOAD_NO_INFO
    sts.clear();
    nc->set_program_load_status(EVX_LOAD_NO_INFO, "envif exiting", sts);
    if (!sts.ok())
      {
      time_str(string);
      fprintf(stderr, "%s Error TellClientsEnvifExit set_program_loaded_status: %s\n",string,sts.msg());
      }
    IOStreamList* stream = IOStreamList::instance();
    if( stream ) stream->unloading_iostream();
  }

    // Log "unload complete" event into the tester log file
    sts.clear();
    log_event(tr_sp->tester_name, "unload", "complete", leafname((char *)EV_NS(tr_sp->envif_filename)), (char *)EV_NS(tr_sp->envif_filename), &sts, tr_sp->test_head+1);
    if(!sts.ok()) {
      time_str(string);
      fprintf(stderr,"%s envif: Error: failed to log 'unload complete' event: %s\n", string, sts.msg());
    }

    EV_CURTP->EVXStateNotification(EVX_PROGRAM_UNLOADED,"Program unloaded"); 
}


/*********************************************************************
This function kills the target process by its pid.
It guarantees that the target process will be terminated if it exists
and is owned by the same user.
Arguments:
   pid         : pid of the target process to be terminated
   processName : optional and is used for logging purposes
**********************************************************************/
void kill_process(std::set<int> pidsToBeKilled)
{
  // Send SIGING to the processes
  for (auto pid : pidsToBeKilled)
     kill(pid, SIGINT);  // send it the message to terminate.

  using namespace std::chrono;
  seconds timeout(5);
  high_resolution_clock::time_point start_time = high_resolution_clock::now();  

  // Wait up to timeout for the processes to exit
  while (!pidsToBeKilled.empty() && ((high_resolution_clock::now() - start_time) < timeout))
  {
    this_thread::sleep_for(milliseconds(100));  // Don't want a busy loop

    auto pIter = pidsToBeKilled.begin();
    while (pIter != pidsToBeKilled.end())
    {
      int status = 0;
      int pid = *pIter;
      if (waitpid(pid, &status, WNOHANG) == pid) {
        pidsToBeKilled.erase(pid);
        pIter = pidsToBeKilled.begin();
      }
      else
        ++pIter;
    }
  }

  // Send SIGKILL to remaining processes
  for (auto pid : pidsToBeKilled)
    kill(pid, SIGKILL);
}

/*********************************************************************
this function kills the children that were spawned by envif.
**********************************************************************/
void kill_children()
{
  std::set<int> pidsToBeKilled;

  for (int ii = 0; ii < numEnvifPids; ii++)
    {  
      int pid = envifChildPid[ii];
    pidsToBeKilled.insert(pid);
      envifChildPid[ii] = 0;
    }
  numEnvifPids = 0;

  FILE *fp = NULL;
  char buf[PATH_MAX];
  int pid;
  TEXT string[20] = "";

  sprintf(buf, "%s.%d", EV_NS(tr_sp->PidFileName), tr_sp->tcid);
  fp = fopen(buf, "r");
  if (fp == NULL)
  {
    time_str(string);
    fprintf(stderr, "%s %s: Error - Can't open %s, can not kill children processes saved in the file.\n", string, EV_NS(tr_program_name), EV_NS(buf));
      //can not just exit, continue to kill other children
      return;
    }

  char filename[PATH_MAX];
  while (fscanf(fp, "%d %4095s", &pid, filename) != EOF)
  {
    if (pid > 0 && pid != getpid()) // make sure we dont kill ourselves...
      pidsToBeKilled.insert(pid);
  }
  
  fclose(fp);
  unlink(buf);

  kill_process(pidsToBeKilled);
}

static void oldGhostUnload()
{
					// SPR 162503
					stgcore::CommUtils::CrashHandler::getInstance()->addAction("EV_GhostDispatch - EXEC_PROGRAM_UNLOAD");

        SharedMemory::lock shmLock;

	// Set the datalog unload flag before the flow is executed.
	UTLDatalogMethod::SetUnloadFlag(true);

        ev_program_load_event(false, false, true);

        // EXEC_PROGRAM_UNLOAD can happen because of normal unload or because
        // of an abort load.  In either case, do not execute anything if there
        // is no active flow or if the program never completed
        // EXEC_PROGRAM_LOAD.  2004-08-25 jhj (spr 91255)
        EVO_Flow* flow = (EVO_Flow *)EV_CURTP->GetActiveNewFlow();
        if (flow != NULL && tr_sp->load_executed && TestForChange())
            {
            int test_head = EV_CURTP->GetHead() + 1;
            EVX_MSG msg_inner(getEvExecDev(test_head));
            mtp_run_start(msg_inner, 0);

            evGetTester(EXEC_PROGRAM_UNLOAD);  // set TPA server test context for active test head

            //send a program running notification so "reset" is possible (because it is running!)
            EV_CURTP->NotifyState(EV_TP_RUNNING);
            flow->ExecuteEvent(EVOF_ON_UNLOAD);

            //send the old unloading notification
            EV_CURTP->EVXStateNotification(EVX_PROGRAM_UNLOADING,"Program unloading");

	    dlog_unload_event();

            evReleaseTester(TRUE, EXEC_PROGRAM_UNLOAD);

            mtp_run_done(msg_inner);

	    GdtLoadActions (EXEC_PROGRAM_UNLOAD); // gdts perform on unload actions 114293

            EV_DlogProgInfo::ReleaseProgInfo();
            }
	 else   
            evReleaseTester(FALSE, EXEC_PROGRAM_UNLOAD);

          ev_program_load_event(false, false, false);
}

//-----------------------------------------------------------------------------
//
// Waits a while for a thread to go away. If it doesn't, then it will send
// the thread a SIGTERM signal.
//
//-----------------------------------------------------------------------------

static void waitAndKillThread(pthread_t tid)
{
    if (tid == 0)
      return;

    // Wait up to 3 seconds for the thread to stop running

    int waitTime = 30;

    while (--waitTime >= 0)
    {
        // Is the thread still running?

        if (pthread_kill(tid, 0) != 0)
            return;

        usleep(100000); // 0.1 second
    }
    // if it has not stopped in 3 seconds, it is hung. Since this is in called from the main thread which will exit the process when completed, just return.
}


extern "C" void exitSigCatcher(int the_sig);
extern pthread_t exec_tid;

/********************************************************************
 ********************************************************************/
void envif_cleanup(int sig, int code, sigcontext *scp, char *addr)
{
  //
  // The signal handlers convert crashed to exceptions, catch any that might
  // occur during shutdown
  try
  {
  int perf_sendhead = 0;

    // send the unload notifcation again in case not a normal exit
    EV_CURTP->EVXStateNotification(EVX_PROGRAM_UNLOADING, "Program unloading");
    
    //write to MTBF error logs
    if (exit_type == ENVIF_UNLOAD)
    { //This was a normal unload so write to tester_log
      STS sts;
      int sendhead = tr_sp->test_head + 1; // if test_head is 0 - head 1 active, else head 2
      log_event(tr_sp->tester_name, "unload", "source", leafname((char *)EV_NS(tr_sp->envif_filename)), (char *)EV_NS(tr_sp->envif_filename), &sts, sendhead);
    }
    oldGhostUnload();

    // Need to log performance data after evtc is told to unload.  This is
    // because the evtc will make sure any tool waiting for an error response
    // from error tool will get acknowledged and drop the shared memory
    // semaphore.  2004-07-29 jhj (for spr 89541)
    if (!under_ltxhome())
    {
        log_performance_data(perf_sendhead, leafname(tr_sp->envif_filename));
    }

#if defined(ENABLE_HUT_SYMBOL_TABLE_DESTRUCT)
    if(EV_CURTP->containsUtso()) {
        // This is an HUT unit test destruct the symbol table before removing shared memory
        // this prevents memory leaks when running valgrind on HUTs. (only HUTs will contain
        // utso files, test programs, AUT, FUT, VUT use application libarary files).
        SharedMemory::lock shmLock;
        EV_CURTP->GetSymbolTable().Destroy();
    }
#endif

    // send the envision_unloaded notifcation to application tools(i.e., EIM_Proc)
    EV_CURTP->EVXStateNotification(EVX_ENVISION_UNLOADED, "Envision unloaded");
      
      ev_reset_X11_error_handlers();   // send x errors to stdout

    // cleanup children processes.
	remove_cadence_process();
      kill_children();  //AAGH, Manson was here
    utlrt_children_killed() = true;

    // Tell clients envif is exiting. ideally this should be moved to the end
    // of the envif exit process but doing that has problem since we need the envif context
    // to do it - Yufeng 01/17/2004
      TellClientsEnvifExit(nicif_client);

  // By now evrt/utlrt should be gone, so reset the session type to -1
  // EVX_NO_SESSION_TYPE
    EV_CURTP->EVXStateNotification(EVX_PROGRAM_NONE, "Program unloading... no session type");
    MTP_Client::SetSessionType(EVX_NO_SESSION_TYPE);
    EV_CURTP->setSessionType(EVX_NO_SESSION_TYPE);

    stopEnvifServer();
    stopExecThread();

    LTXC::Uipc::LocalServer::requestShutdownAllServers();

    waitAndKillThread(envif_msg_tid);
    waitAndKillThread(exec_tid);

    destroy_envif_server();


    // Shutdown uipc servers so that we are not handling uipc requests when the process
    // exits.
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << " wait for shutdown all servers" << std::endl;
    LTXC::Uipc::LocalServer::waitForShutdownAllServers();
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << " after shutdown all servers" << std::endl;
    
  // Envif hangs on the pthread_join line when running auto sqa. The following call is being made
  // cex -tester $SYNCHRO_SIM -head 1 -command unload
    if (getenv("RUN_AUTO_SQA") == NULL)
    {
      pthread_join(envif_msg_tid, (void **)0);
  }
  }
  catch (exception& )
  {
  }
    // cleanup shmem.
    if( tr_sp )
    {
        int array1[] = { TPA_TO_TC_KEY_OFFSET, EXTM_STATUS_KEY_OFFSET };
        EV_SharedMemory::Destroy( tr_sp->sim_tcid, 2, array1 );
    }

    remove_shmem(tr_sp->tcid);

    // reap dead children that still exist
    envifDoHandleChildExit();
}

// Returns true if the path passed in is under LTXHOME, otherwise false.
boolean under_ltxhome ()
{
    // If the path contains the value of LTXHOME the loaded program is
    // on of ours

    // SPR 75927, must check the string
    const char *dirPath = EV_CURTP->GetDir();
    if(dirPath && strcmp(dirPath, ""))
        {
        char *progPath = (char *)ltx_transform_path(dirPath);
        char *ltxHomePath = (char *)EV_NS(getenv("LTXHOME"));
        if ( strstr(progPath, ltxHomePath)) {
            delete [] progPath;
            return TRUE;
        } else {
            delete [] progPath;
            return FALSE;
        }
        }
    return FALSE;
}



// LTXun24073 - This routine sends the same information that is in OpTool's
// performance dialog box to the tester log file using log_event_arrary.
// Parameters:
//     head     - test head in use
//     leafname - leafname of the loaded program
void log_performance_data(int head, const char *leafName)
{
    TEXT string[20] = "";
    STS  sts;
    const TEXT *performanceData;
    const INT NUM_STRINGS = 10; // This is the number of EVX_PERFORMANCE_TYPE strings

    // The number of lines in the performance data will be 1 line for each of the
    // EVX_PERFORMANCE_TYPEs and one line for each site in the program.
    TEXT eventArray[ev_MaxSite+NUM_STRINGS][LOG_EVENT_MAX_SIZE+1];
    TEXT typeArray[ev_MaxSite+NUM_STRINGS][LOG_TYPE_MAX_SIZE+1];
    TEXT prognameArray[ev_MaxSite+NUM_STRINGS][LOG_OBJECT_MAX_SIZE+1];
    TEXT performDataTruncated[ev_MaxSite+NUM_STRINGS][LOG_PATH_MAX_SIZE+1];

    EVX_PERFORMANCE_TYPE performanceStrings[NUM_STRINGS] = {
        EVX_PerformanceSMSize,
        EVX_PerformanceVMSize,
        EVX_PerformanceProgramSize,
        EVX_PerformanceStoredStates,
        EVX_PerformanceProgramLoad,
        EVX_PerformancePatternLoad,
        EVX_PerformanceTimingResolve,
        EVX_PerformanceFocusCalibration,
        EVX_Performance1stExecution,
        EVX_PerformanceExecution,
    };

    // These strings go into the "type" column of the tester log and are
    // contstrained to the LOG_TYPE_MAX_SIZE.
    TEXT stringTrans[NUM_STRINGS][LOG_TYPE_MAX_SIZE+1] = {
        "shMemAlloc",
        "virtMemSz",
        "ProgramSz",
        "StoredSts",
        "TPLoadTm",
        "PtnLoadTm",
        "TmResolveTm",
        "FocusCalTm",
        "1stExecTm",
        "ExecTms",
    };

    int numLines = 0; // Updated in loop when item added to performDataTrucated array
    for (int i = 0; i < NUM_STRINGS; i++) {
        performanceData = EAL_get_performance_string (performanceStrings[i], sts);
        if (!sts.ok()) {
            time_str(string);
            fprintf(stderr, 
                    "%s ERROR log_event perform can't get performance string %s: %s\n",
                    string, stringTrans[i], sts.msg());
        } else {
            if (performanceStrings[i] == EVX_PerformanceExecution) {

                int   length = strlen(performanceData);
                int   strPlace = 0;
                int   pos;

                for (pos=0; pos<length; pos++) {
                    if (performanceData[pos] == '\n') {
                        // The other 3 arrays are the same for all execution lines
                        strcpy(eventArray[numLines], "perform");
                        strcpy(typeArray[numLines], stringTrans[i]);
                        strncpy(prognameArray[numLines],EV_NS(leafName), LOG_OBJECT_MAX_SIZE);
                        prognameArray[numLines][LOG_OBJECT_MAX_SIZE] = '\0';

                        performDataTruncated[numLines][strPlace++] = '\0';
                        strPlace = 0;
                        numLines++;
                        continue;
                    }
                    // Get rid of any leading white space
                    if (strPlace == 0) {
                        while ((performanceData[pos] == ' ') || (performanceData[pos] == '\t'))
                            pos++;
                    }

                    performDataTruncated[numLines][strPlace++] = performanceData[pos];
                }

            } else {
                // All other data is one concise string, just put it into the array
                strcpy(eventArray[numLines], "perform");
                strcpy(typeArray[numLines], stringTrans[i]);
                strncpy(prognameArray[numLines],EV_NS(leafName), LOG_OBJECT_MAX_SIZE);
                prognameArray[numLines][LOG_OBJECT_MAX_SIZE] = '\0';

                // Get rid of any leading white space 
                int pos = 0;
                char *start = (char *)performanceData;
                while ((performanceData[pos] == ' ') || (performanceData[pos] == '\t')) {
                    start++;
                    pos++;
                }

                strncpy(performDataTruncated[numLines], start, LOG_PATH_MAX_SIZE);
                performDataTruncated[numLines++][LOG_PATH_MAX_SIZE] = '\0';
            }
        }
    }

    log_event_array(tr_sp->tester_name, numLines, eventArray, typeArray,
                    prognameArray,
                    performDataTruncated, &sts, head);
    if(!sts.ok()) {
        time_str(string);
        fprintf(stderr, "%s ERROR log_event perform data: %s\n", string, sts.msg());
    }
}

void kill_engineer_mode_tools()
{
   Region_Timer rt( "kill_engineer_mode_tools", __FILE__, __LINE__, 0 );
  FILE *fp = NULL;
  char buf[PATH_MAX];
  int pid;
  TEXT string[20] = "";

  sprintf(buf,"%s.%d", EV_NS(tr_sp->PidFileName), tr_sp->tcid );
  fp = fopen(buf,"r");
  if (fp == NULL)
    {
      time_str(string);
      fprintf(stderr,"%s %s: Can't open %s, Error: %s.\nWarning: Cannot determine engineering tools. Close them manually.\n", string, EV_NS(tr_program_name),EV_NS(buf), strerror(errno));
      return;
    }

  int counter = 0, kill_counter = 0;
  char filename[PATH_MAX];
  std::map<std::string, int> pids;
  std::set<int> parent_pids;
  while (fscanf(fp,"%d %4095s",&pid,filename) != EOF)
    {
      if ((strcmp( filename, tr_program_name) != 0 ) // make sure we dont kill ourselves...
          &&(strcmp(filename,"utlrt") != 0) // tr_program_name is invoked name which can be different than name in pid file
          &&(strcmp(filename,"binTool") != 0)
          &&(strcmp(filename,"configurationTool") !=0)
          &&(strcmp(filename,"wafermapTool") !=0)
          &&(strcmp(filename,"logTool") !=0))
         
	{
          if(strcmp(filename,"flowTool") ==0)
            parent_pids.insert(pid);
          else
            pids[filename] = pid;
        }
     }
  if (parent_pids.size() > 0)
    {
      kill_process(parent_pids);
      sleep(1);
    }
  for(auto it1 = pids.begin(); it1 != pids.end(); ++it1)
    {
        pid = it1 -> second;
        {
	  if ( pid <= 0 ) 
	    signal(SIGINT, SIG_IGN);
	  
	  if (kill(pid, CHECK_PROCESS) == PROCESS_IS_TOAST ) // is the target process still alive ?
	    { // check if process still exists
	      TR_DEBUG3(ENVIF, BIT_4, 0, "kill_children() Process %d is %s(%d), process is GONE ",
			counter, filename, pid );
	    }
	  else // yes the process is alive, we need to kill it.
	    {
	      TR_DEBUG3(ENVIF, BIT_4, 0, "kill_engineer_mode_tools() Process %d is %s(%d), sending SIGINT",
			counter, filename, pid  );
	      kill(pid, SIGINT);  // send it the message to terminate.
	      
	      // exit status of child process
	      int status = 0;

	      // give it a chance to die before continuing....
	      
	      kill_counter = 0; // init kill counter
	      // NOTE: we must check the return status just in case we're doing an orderly shutdown
	      while ( kill ( pid, CHECK_PROCESS ) != PROCESS_IS_TOAST && // recheck to see if its dead yet
		      waitpid( pid, &status, WNOHANG ) != pid )          // Check for return status just in case
		{
		  TR_DEBUG4(ENVIF, BIT_4, 0, "kill_engineer_mode_tools() %s(%d) count %d - %d",
			    filename, pid, counter,  kill_counter  );
		  if ( kill_counter > 5 * more_timeout ) // its not dying quickly, enough, give it 5 seconds, one at a time.
		    {
		      sleep(1); // Let the tool have a chance to get the semaphore and die a dignified death.
		    }
		  kill_counter++;
		  if ( kill_counter > 10 * more_timeout )  // weve had enough, this thing aint dying
		    {
		      time_str(string);
		      fprintf(stderr, "%s in PidFileName loop: '%s' (%d) didn't shut down, sending KILL.\n", string, EV_NS(filename), pid );  
		      kill(pid, SIGKILL);   // send it a die-o-gram.
		      break;
		    }
		}
	    }
	}
      counter++; // how many programs had been spawned in the session.
    }
  fclose(fp);
}

void envifDoHandleChildExit()
{
  int status, childId;
  TEXT string[20] = "";
  while ( (childId = waitpid (0, &status, WNOHANG )) > 0 )  // LTXsj21484, 6-9-89 VG
    {
      if (WIFSIGNALED (status))
        {
	  time_str(string);
	  fprintf ( stderr, "%s Caught signal SIGCHLD %d terminated abnormally with signal %d\n",
		    string, childId, WTERMSIG (status));
        }
      else if (WIFSTOPPED (status))
        {
	  time_str(string);
	  fprintf ( stderr, "%s Caught signal SIGCHLD %d stopped with signal %d\n",
		    string, childId,  WSTOPSIG (status));
        }
      else if (!WIFEXITED (status))
	{
	  time_str(string);
	  fprintf ( stderr, "%s Caught signal SIGCHLD %d termination status unknown \n", string, childId );
	}	 
    }
    envifHandleChildExit = FALSE;

}

/***********************************************************************
childSigCatcher is the function that gets called for SIGCHLD signal
handling.  The function gets the signal, sets a flag and returns to
main program.
***********************************************************************/
extern "C" void childSigCatcher(int /* the_sig */);

void childSigCatcher(int /* the_sig */)
{
    envifHandleChildExit = TRUE;
}

/***********************************************************************
*  utlrtTermHandler is the function that gets called when a signal is
*   uncaught..
************************************************************************/
static std::mutex terminator_mutex;
void utlrtTermHandler()
{
    signal(SIGSEGV, SIG_DFL);
    signal(SIGABRT, SIG_DFL);

    //Only allow one thread into the terminate function
    std::lock_guard<std::mutex> lock( terminator_mutex );
    std::string errorMsg;
    ucontext_t context;
    getcontext(&context);
    void *caller_address = (void *)(context.uc_mcontext.gregs[REG_RIP]);
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("utlrtTermHandler");
    //Get the uncaught exception that caused std::terminate to be called
    bool isResetException = false;
    try {throw;}
    catch(const std::exception &exception)
    {
        isResetException = dynamic_cast<const LTXC::Exception::ResetExecution*>(&exception)?true:false;
        errorMsg += "\nUncaught exception: \n" + std::string(exception.what()) + "\n";
        stgcore::CommUtils::CrashHandler::getInstance()->addAction(exception.what());
    }
    catch(...) { stgcore::CommUtils::CrashHandler::getInstance()->addAction("catch(...)");}

    //Find the user library
    std::stringstream detail;
    LTXC::Cosmos::ErrorData::getStackTrace(detail);
    std::string userLibAdder;
    std::string line;
    while(detail >> line)
    {
        if(line.find("/tmp/") != std::string::npos)
        {
            detail >> line;
            userLibAdder = line.substr(1,line.size()-2);
            errorMsg += userLibAdder + "\n";
            break;
        }
    }
    //Get easy to read stack
    std::istringstream stack(LTXC::BacktraceSupport::GetStackStringSimple(caller_address));
    if(userLibAdder.empty())
    {
        //Didn't find a user library so print the full stack
        errorMsg += stack.str() + "\n";
    }
    else //We found a user library in the stack
    {
        errorMsg += "An uncaught exception occurred causing the Unison process to abort.\n";
        if (isResetException)
            errorMsg += "Unison API calls can throw exceptions. Please make sure that user threads and destructors are handling exceptions.\n";
        for (std::string line; std::getline(stack, line);)
        {
            size_t found = line.find(userLibAdder);
            if(found != std::string::npos)
            {
                errorMsg += line + "\n";
                if(std::getline(stack, line))
                    errorMsg += line + "\n";
                break;
            }
        }
    }
    errorMsg += "Terminating utlrt...\n\n";
    //Generate a crash log if crash logging is enabled
    stgcore::CommUtils::CrashHandler::getInstance()->dumpCrashLog(caller_address);
    //Passing UTL_ERR_GENERIC_CRITICAL to UTL_ReportError will cause abort() to be called
    std::cout << errorMsg << std::endl;
    //UTL_ReportError( UTL_ERR_GENERIC_WARNING,  errorMsg.c_str());
    abort();
}

/**************************************************************
This union needs to be defined explicitly for SYSV.
**************************************************************/
union semun {
   int val;
   struct semid_ds *buf;
   ushort *array;
};

 
/****************************************************************
remove shmem for this tcid
****************************************************************/
void remove_shmem(int tcid)
{
   Region_Timer rt( "remove_shmem", __FILE__, __LINE__, 0 );
   //note: TPA_TO_TC_KEY_OFFSET segment is created by evtc and should not be
   //removed here.
   // EXTM_STATUS_KEY_OFFSET is created by evtc and should not be removed here -
   // yux 11/18/2002
   int array[] = { TPA_TO_TC_KEY_OFFSET, EXTM_STATUS_KEY_OFFSET };
   EV_SharedMemory::Destroy( tcid, 2, array );

    // remove shmem semaphore as well
   int semid = 0;
   if((semid = semget(SHMEM_BASE(tcid), 1, 0)) != -1) {
      union semun s1;
      s1.val = 1;
      semctl(semid,0,IPC_RMID,s1);
   }

   // remove tcid-init semaphore -- always created by getTcid
   semid = semget( SHMEM_BASE( tcid ) + TCID_INIT_KEY_OFFSET, 1, 0 );
   if( semid != -1 )
   {
      semctl( semid, 0, IPC_RMID );
   }
   
    int sid;
    int ii = 0;
   // remove leftover message queues if any
   for(ii = SHMEM_BASE(tcid); ii < SHMEM_BASE(tcid+1); ii++)  {
        if ((sid = msgget(ii,0)) != -1) {
          shmctl(sid,IPC_RMID,0);
        }
    }
  
}


void checkCurrentWorkingDirectory( void )
{
   static char cwd[2048] = "";
   char* currentWorkingDirectory = getcwd( cwd, 2047 );
   if( currentWorkingDirectory == NULL )
   {
      extern SOCK_IPC* getNicifSocket( void );
      extern NICIF_CLIENT* setupNicifClient( SOCK_IPC* the_sock );
      extern void envifInitErrorLog( void );
      extern SOCK_IPC* getNicifSocket( void );

      SOCK_IPC*     sock = getNicifSocket();
      NICIF_CLIENT* ncif = setupNicifClient( sock );

      {
	 SharedMemory::lock shmLock;
	 EV_CURTP->EVXStateNotification( EVX_PROGRAM_UNLOADED, "Unloading -- No Current Working Directory" );
      }

      envifInitErrorLog();

      tr_error_handler( EVERROR, ENVIF, TR, "ERROR_1_STR", 0, __FILE__,
			__LINE__, "The current working directory cannot be "
			"accessed (where the Unison launched).  Unison "
			"will abort the session.  Please\n"
			"  1. exit Unison,\n"
			"  2. check your current working directory, and\n"
			"  3. restart Unison again." );
      
      utlrt_children_killed() = true;
      kill_children();
      TellClientsEnvifExit( nicif_client );
      exit( 0 );
   }
}

#include "thread_common.hxx" // has declarations for exec_tid and top_tid
namespace
{
// there is a tid_to_name() API in thread_common.hxx, but it's only for utlrt
// threads and I'm not sure it works anyway.
const char* threadName ()
{
  static char buf[80];

  if (pthread_equal(pthread_self(), envif_main_tid))
    return "envif main thread";
  else if (pthread_equal(pthread_self(), envif_msg_tid))
    return "envif message thread";
  else if (pthread_equal(pthread_self(), exec_tid))
    return "utlrt exec thread";
  else if (pthread_equal(pthread_self(), top_tid))
    return "utlrt main thread";
  else 
  {
    sprintf (buf, "Tid-%lx", pthread_self());
    return buf;
  }
}

//
// Handle process related signals
// SIGINT, SIGHUP, SIGQUIT, SIGABRT, SIGTERM
void UtlrtProcessSignalHandler(int sig_num, siginfo_t *, void *ucontext)
{
  STS sts;
  static char buf[80];
  snprintf (buf, sizeof(buf), "%s got sig %d", threadName(), sig_num);
  log_event(tr_sp->tester_name, "signal", EV_NS((char *)evx_signal_name(sig_num)), buf, __FUNCTION__, &sts);
  // SIGABRT is an abnormal termination, so lets log it.
  if (sig_num == SIGABRT)
  {
      // Dump the crash log
      void *caller_address = (void *)(static_cast<ucontext_t *>(ucontext)->uc_mcontext.gregs[REG_RIP]);
      stgcore::CommUtils::CrashHandler::getInstance()->addAction("utlrt received SIGABRT");
      stgcore::CommUtils::CrashHandler::getInstance()->dumpCrashLog(caller_address);
  }
  // Set a flag that will cause the main loop to exit
  UtlrtSignals::setReceivedSignal(sig_num);

  // Abort program load if we get these signals then
  if (UtlrtSignals::duringProgramLoad()) {
    if (envif_main_tid)
    {
        pthread_kill(envif_main_tid, SIGUSR1);
    }
  }
  else // send a reset to the exec thread
  {
    if (exec_tid)
    {
        pthread_kill(exec_tid, SIGUSR1);
    }
  }
}

//
// Convert signals to exceptions to be handled
// in the thread that generated them
// SIGBUS, SIGILL, SIGFPE, SIGSEGV
void UtlrtThreadSignalHandler(int sig_num, siginfo_t *info, void *ucontext)
{
    STS sts;
    static char buf[80];
    snprintf (buf, sizeof(buf), "%s got sig %d", threadName(), sig_num);
    log_event(tr_sp->tester_name, "signal", EV_NS((char *)evx_signal_name(sig_num)), buf, __FUNCTION__, &sts);
    if (sig_num == SIGUSR1) // this signal is reserved as a way to throw an exception in a thread
    {
      throw LTXC::Exception::ResetExecution();
    }
    else
    {
      // // Dump the crash log
      void *caller_address = (void *)(static_cast<ucontext_t *>(ucontext)->uc_mcontext.gregs[REG_RIP]);
      stgcore::CommUtils::CrashHandler::getInstance()->addAction("CRASH!");
      stgcore::CommUtils::CrashHandler::getInstance()->dumpCrashLog(caller_address);
      throw LTXC::Exception::CaughtSignal(sig_num);
    }
}

}

std::atomic<int> UtlrtSignals::m_receivedSignal(0);
std::atomic<bool> UtlrtSignals::m_duringProgramLoad(false);

void UtlrtSignals::installSignalHandler()
{

  std::set_terminate(utlrtTermHandler);
  stgcore::CommUtils::CrashHandler::getInstance()->setToolName("UTLRT");
  stgcore::CommUtils::CrashHandler::getInstance()->addAction("Launching UTLRT");
  stgcore::CommUtils::CrashHandler::getInstance()->enableCrashReporting(true);
  stgcore::CommUtils::CrashHandler::getInstance()->enableCoreDumps(false);
  stgcore::CommUtils::CrashHandler::getInstance()->setExitOnCrash(false);

  struct sigaction processAction, threadAction, childAction;

  processAction.sa_sigaction = UtlrtProcessSignalHandler;
  sigemptyset(&processAction.sa_mask);
  // use sa_sigaction
  processAction.sa_flags = SA_SIGINFO;
  sigaction(SIGINT, &processAction, NULL);
  sigaction(SIGHUP, &processAction, NULL);
  sigaction(SIGQUIT, &processAction, NULL);
  sigaction(SIGABRT, &processAction, NULL);
  sigaction(SIGTERM, &processAction, NULL);

  threadAction.sa_sigaction = UtlrtThreadSignalHandler;
  sigemptyset(&threadAction.sa_mask);
  // use sa_sigaction
  threadAction.sa_flags = SA_SIGINFO | SA_NODEFER;
  // Note: SIGHUP is normally a process targetted signal, but it's one that
  // will never happen in our signal. So it's being reserved as an interrupt
  // signal for threads.
  sigaction(SIGBUS, &threadAction, NULL);
  sigaction(SIGILL, &threadAction, NULL);
  sigaction(SIGFPE, &threadAction, NULL);
  sigaction(SIGSEGV, &threadAction, NULL);
  sigaction(SIGUSR1, &threadAction, NULL);

  // This has the effect of keeping the main server
  // loop alive until all children have exited.
  childAction.sa_handler = childSigCatcher;
  sigemptyset(&childAction.sa_mask);
  // don't mask signal after we get it once
  childAction.sa_flags = SA_NODEFER;
  sigaction(SIGCHLD, &childAction, NULL);
}

int UtlrtSignals::receivedSignal()
{
  return m_receivedSignal;
}

void UtlrtSignals::setReceivedSignal(int signum)
{
  m_receivedSignal = signum;
}

void UtlrtSignals::exitMainLoop()
{ 
  m_receivedSignal = SIGINT;
}

void UtlrtSignals::setDuringProgramLoad(bool duringProgramLoad) {
  m_duringProgramLoad = duringProgramLoad;
}
bool UtlrtSignals::duringProgramLoad() { return m_duringProgramLoad; }
