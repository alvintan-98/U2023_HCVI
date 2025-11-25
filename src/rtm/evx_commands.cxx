
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module: evx_commands.cxx 

	Created: Jim Panopulos May 28, 1999

	Purpose: This files contain commands that make use of mtplib or evxa.
	The idea is that this file is used for enVision Tools to interface
	with evxa and mtplib.

	Example:

	Performance: 

	Bugs:

	Limitations & Side effects: 

	Coding and Maintenance Information: 

	History:

	    05-26-00    pal     Added a new function, tester_log_trace_dump()
	                        This creates/appends to the log file
				tester_log_trace. The information was once
				gathered by CrashMailer, but now report Crash
				Tool will gather it.
		

 ***************************************************************************/


#include <stdio.h>
#include <TestProg.hxx>
#include <evxa/ProgramControl.hxx>
#include <include/build_version.h>
#include <mtplib/mtbf_log.hxx>
#include <stdlib.h>
#include <include/ltx_names.h>
#include <include/calendar.hxx>

#include <thread_exception.hxx>

#include <errno.h>
#include <signal.h>

#if defined (PHASE_EXEC_LIB)
#endif

#define TESTER_LOG_TRACE  "tester_log_trace"
#define MAX_LOG_FILE_SIZE 120000


#if defined (PHASE_EXEC_LIB)
extern int ev_i_am_evtc;
extern int ev_i_am_evrt;
extern int ev_i_am_utlrt;
extern void exec_cleanup();
#include <pthread.h>
#endif

/***********************************************************
This function is used to perfrom a Ev_exec reset.
***********************************************************/
void
ev_reset_exec(const char* reason)
{
#if defined (PHASE_EXEC_LIB)
	if (ev_i_am_utlrt)
		throw LTXC::Exception::ResetExecution();	// Don't bother to execute the reset of this function.
#endif

  {
    // release semaphore to unblock envif, if necessary
    SharedMemory::reverse_lock reverseShmLock;
  	ProgramControl *program = EV_CURTP ? (EV_CURTP->GetProgramControlPtr()) : NULL;

  	if (program != NULL)
  	{
  #if defined (PHASE_EXEC_LIB)
  		if (ev_i_am_evtc || ev_i_am_evrt)
  		{
  			//set the flag and wait for the main thread to reap it
  			//moved this ahead to avoid a race condition
  			extern boolean evtc_exec_dying;
  			evtc_exec_dying = TRUE;
  		}
  #endif
  		program->reset(reason);
  	}
  	else
  		fprintf(stderr, "ev_reset_exec: Cannot execute reset\n");
  }

	//if this called from evtc execution itself (which means user clicked on 'reset' from errorTool
	//while the execution stopped on severe errors), the reset operation should kill the execution
	//thread to prevent itself from doing more stuff which can cause other errors
#if defined (PHASE_EXEC_LIB)
	if (ev_i_am_evtc || ev_i_am_evrt)
	{
		//note: can not just call pthread_exit, throw an exception to cause thread stack unwind and then
		//thread terminate, this works on any compiler
		throw LTXC::Exception::ResetExecution();
	}
#endif
}

/************************************************************
This function is used to call tf_dump_debuug_log() and
ev_RtlsLogTrace.  These were once called by crashmailer, but
are now needed by reportcrashtool.

The information will be saved in a file in the user_data
directory called tester_log_trace.  If the file gets to large
we will back it up and start a new one.
************************************************************/

VOID tester_log_trace_dump(TEXT *tester_name)
    {                                   
    FILE     *tester_log_trace;
    TEXT     tester_log_trace_file[MAX_PNAME];
    Calendar cal;
    TEXT     cmd[MAX_PNAME];
    struct stat buffer2;
                                                
    //Build complete file name                          
    sprintf(tester_log_trace_file,                           
	    "%s/%s/user_data/%s",          
	    LTX_TESTERS,
	    tester_name,
	    TESTER_LOG_TRACE);            
                                                         
    //Try to open tester_log_trace file for reading        
    tester_log_trace = ltxhome_fopen(tester_log_trace_file, "r");          
                                                         
    //Check if the file exists                         
    if (tester_log_trace != NULL)                                            
	{                                               
	//It is there already  
	//Close log file for now... We'll reopen it later  
	 fclose(tester_log_trace);                          

        //If the buffer is too large, back it up, and make a new one
	if (!ltx_stat(tester_log_trace_file, &buffer2) && (buffer2.st_size>MAX_LOG_FILE_SIZE))
	    {
	    tester_log_trace=openLog(tester_log_trace_file);
	    snprintf(cmd, sizeof(cmd), "/bin/rm %s", tester_log_trace_file);
	    
        system( cmd ); // run command

	    printf("\nBacking up and removing log_trace file to conserve disk space: \nLocation of backed up file:\n%s.bak.\n\n",tester_log_trace_file);
	    }      	     
	}
	
    //Now open file for appending                      
    //(it doesn't matter if the file exists or not)     
    tester_log_trace = ltxhome_fopen(tester_log_trace_file, "a");

    if (!tester_log_trace)
	{
	fprintf(stderr, "Could not create file at %s\n", tester_log_trace_file);
	return;
	}
	
    //write the start tag/date before appending
    fprintf(tester_log_trace, "\n*************************************************\n");
    fprintf(tester_log_trace, "***** Date : [%s]\n", cal.get_string((char*)"%Y-%m-%d"));
    fprintf(tester_log_trace, "***** Time : [%s]\n", cal.get_string((char*)"%H:%M:%S"));
    fprintf(tester_log_trace, "*************************************************\n");
    
    tr_dump_debug_log(tester_log_trace);           // Call the debug log dump

	
    //All finished with the tester_log file                    
    fclose(tester_log_trace);
	
    //make the file read/writable by others
    ltx_chmod(tester_log_trace_file, S_IRWXU | S_IRWXG | S_IRWXO);

    }


/*************************************************************
This function is used to log MTBF errors into the log files.
*************************************************************/
void
ev_mtbfErrorLog(int sig, const TEXT *event, const TEXT *object_name, const TEXT *comment, boolean fatal, int (*trace_func)(const char *))
{
  if ( fatal == FALSE && sig == 0 ) return; // LTXun05067 tools reported as crashing with signal 0
  if ( sig == SIGINT ) return;  // ignore processing these signals too, they  
  if ( sig == SIGTERM ) return; // indicate normal tool exits.
  if ( sig == SIGCONT ) return; // LTXun06163 tools reporting crashing with SIGCONT

  char *tester_name = (tr_sp) ? (tr_sp->tester_name) : getenv("LTX_TESTER");
  if (!tester_name) //make sure no crash
      return;
  
  STS sts; 
  char *sig_buf = NULL;
  if(sig == 0)
      sig_buf = (char *)"ASSERT";
  else
      sig_buf = (char *)evx_signal_name(sig);
  char target_name[PATH_MAX] = "";
  char ltx_path[PATH_MAX] = "";

  // SPR 79150: 
  // NOTE: The environment variables used here are not set until after a program load.
  // evtc gets the environment from envif. If the variables are not found, we should log
  // the info in the same way as envif sets the info...

  char *tname = getenv("TARGET_NAME"); 
  if(tname != NULL)
    strncpy(target_name, tname, PATH_MAX);
  else
    strcpy(target_name, shortBuildInfo());

  char *troot = getenv("TESTER_ROOT");
  char *tester = getenv("TESTER");
  if((troot != NULL) && (tester != NULL))
    snprintf(ltx_path, sizeof(ltx_path), "%s/%s", troot, tester);
  else // Will be translated by log_event to actual OS
    strcpy(ltx_path, "/opt/ltx/ltx_os");
  
  char *new_event = NULL;
  if(event == NULL) {
    new_event = new char[10];
    strcpy(new_event, "None");
  }
  else {
    new_event = new char[strlen(event)+1];
    strcpy(new_event, event);
  }

  char *new_object = NULL;
  if(object_name == NULL) {
    new_object = new char[10];
    strcpy(new_object, "None");
  }
  else {
    new_object = new char[strlen(object_name)+1];
    strcpy(new_object, object_name);
  }

  char *new_comment = NULL;
  if(comment == NULL) {
    new_comment = new char[100];
    sprintf(new_comment, "%s Abnormal Exit %s (%d)", new_object, sig_buf, sig );
  }
  else {
    new_comment = new char[strlen(comment)+1];
    strcpy(new_comment, comment);
  }

  log_event(tester_name, new_event, sig_buf, new_object, ltx_path, &sts);
  if(!sts.ok()) 
  {
    tr_error_handler(ADVISORY, RTM, UNIX, sts.msg(), errno, __FILE__, __LINE__);  
    fprintf(stderr, "ERROR ev_mtbfErrorLog log_event %s %s: %s\n", object_name,sig_buf, sts.msg());
  }
    
  sts.clear();
  log_event_detail(tester_name, (TEXT *)object_name, target_name, NULL, new_comment, &sts, NULL, LOG_EVENT_TRACE_BACK, trace_func);
  if(!sts.ok())
  {
    tr_error_handler(ADVISORY, RTM, UNIX, sts.msg(), errno, __FILE__, __LINE__);  
    fprintf(stderr, "ERROR, ev_mtbfErrorLog log_event_detail %s %s: %s\n", object_name, sig_buf, sts.msg());
  }
  
  //  This function calls some things that CrashMailer used to call.  But now that reportCrashTool is
  //  around, we no longer use Crashmailer.  The log file thta gets created is gathered by RCT.
  tester_log_trace_dump(tester_name);

  delete [] new_event;
  delete [] new_object;
  delete [] new_comment;
}
	    
