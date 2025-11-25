////////////////////////////////////////////////////////////////////////////////
///// TERMINATOR.C // This program
//////////////////// 
//
// Revision History:
// ~~~~~~~~~~~~~~~~~
//   07-06-17     apage  Clean up from improper merge
//   03-11-19     phu    SPR 62456: simplified/cleaned up inspect()
//   01-02-23     yam    LTXun11455: Modified inspect() for sun_tc
//   00-03-23     jhj    LTXun09821: Added call to rm_shm.
//   99-11-29     bji    Added -purify, -purecov, -quantify, -setdisplay
//   99-10-28     bji    Added -user_name switch to print username in log files
//   99-08-24     yux    Correct the errors in the arguments processing function
//   99-05-28     alam   Added signals and handleTerm() function.
//   99-05-18     alam   Added -crash, -hang and -comment switches
//                       Robustness/MTBF			 
//   98-04-10     zim    Ripped out Apollo stuff, added handling of new
//                       enVision++ nic processes.
//   96-04-26     bnk    Added new nic process, pif.
//   96-03-16     alam   Added support for Qterm
//   09-Jan-95    dano   Split from nicmond.
////////////////////////////////////////////////////////////////////////////////

////////// Includes:
#include <stdarg.h>
#include <pwd.h>
#include <sys/param.h>
 
#include "include/util.h"
#include "include/build_version.h"
#include "include/ltx_names.h"
#include "classlib/hstring.hxx"
#include "classlib/tester.hxx"
#include "include/strlib.h"
#include "include/string.hxx"
#include "mtplib/mtbf_log.hxx"
#include <stdlib.h>
#include <fstream>
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/file/FileUtil.h"
#include <iostream>
#include <sstream>

#include "nic_cmds.h"
using namespace std;

////////// Defines:
#define RETRIES 4  //note: important, make this bigger than the nicmond cleanup time (10 sec) - yux 04/07/2003
#define PSPATH "/bin/ps"      // Absolute path to SYS V ps command.
#define STR_BUFF_SIZE 512

////////// Global Vars:

// ADD NEW NIC PROCESS NAMES HERE >>>
// To make terminator as nearly release-independent as possible, this
// list should contain the superset of nic process names from ALL Synchro
// 5.x and enVision++ software revisions.  Thus as new revisions are
// released, new process names may be added here but processes should
// never be removed...

// added dsp_rcv (dpro simulator) here because sometimes it will not be cleaned up
// added the old process model processes (Ev_exec, tcif and tc) back in case user
// use this new OS to kill tester which is started from old release - yux 05/08/2003
// Note: added "dlog", "Ev_exec", "pifcomm", "qterm_1" , "qterm_2","ev_interrupt_daemon", "tcif", "tc",
// only to support PMOS restart tester kills non-PMOS tester - yux 01/07/2004
static const char *nicNames[] = { "nicif", "devif", "evxio", "dlog",
                            "Ev_exec", "pifcomm", "qterm_1" , "qterm_2",
                            "ev_interrupt_daemon", "tcif", "tc", "tad",
                            "utlinv", "utlrt", "evtc", "faproc", "tpa_server", "dsp_rcv", "imaserver_startup" };

// The following enumeration controls what gets printed to stderr depending on
// if the '-verbose' switch was specified.  Only errors and a terse set of
// status messages get printed when the '-verbose' switch is not passed in.
enum printRestrictions { eAlways=0, eVerboseOnly, eVerboseOnlyNoTimeStamp };
// The following enumeration contains all types of systems started by nicmond.
enum sysTypes { eSimulator=0, eTester };
enum sysTypes whatItIs = eSimulator; // Will be set with type of system.  Default is sim.

static char testerName[MAX_PNAME]=SIMULATOR; // Default.
static char logname[MAX_PNAME]; //User name
static char *ltx_path = (char *) ltx_transform_path("/opt/ltx/ltx_os");

static char setdisplay[MAX_PNAME];

static int verbose=FALSE;          // Verbosity level.
static int crash_report=FALSE;     // TRUE if -crash is specified
static int hang_report=FALSE;      // TRUE if -hang is specified
static int comment_report=FALSE;   // TRUE if -comment is specified
static int qterm_file_found = NO;
int comment_report_generate=FALSE;
HString comment_string;

#define MIN_UNLOAD_WAIT_TIME 10
#define DEF_UNLOAD_WAIT_TIME 10
static int unloadWaitTime = DEF_UNLOAD_WAIT_TIME;

////////// Prototypes: 
static void procArgs(int, char *argv[]);
enum sysTypes setSysType(void);
static void check_qterm_file();
static void log(enum printRestrictions pr, const char *format, ...);
static int destroy(int pid, int signal);
static int inspect(const char *processName);
static BOOL processMatched(char *actualProcName, const char *procName); 
static BOOL killGem = FALSE;

bool    LtxSoftwareUnitTest = false;

//extern "C"
//    {
//    extern int gethostname (char *, int);
//    }


////////// Functions:

extern const char *GetTesterDir(const char *testerName);

static bool IsIma()
{
	std::string filename = GetTesterDir(testerName);
	filename += "/pwrup/ima.cfg";

	struct stat buf;
	return stat(filename.c_str(), &buf) == 0;
}

static void procArgs(int argc, char *argv[])
    {
    int arg_err = 0;
    int str_len;
    
    for (argv++; --argc; argv++)
        {
	str_len = strlen(*argv);
        if ((str_len>1)&&(!strncmp(*argv, "-tester",str_len)))
            {
            if (argc <= 1)
		{
		arg_err++;      // argument missing
		fprintf(stderr, "TERMINATOR>> Error: argument missing for -tester\n");
		}
	    else
		{
		argc--; argv++;
		strcpy(testerName, *argv);
		comment_report = FALSE;
		}
            }


	
        else if ((str_len>1)&&(!strncmp(*argv, "-ltx_path",str_len)))
            {
            if (argc <= 1)
                {
                arg_err++;      // argument missing
                fprintf(stderr, "TERMINATOR>> Error: argument missing for -ltx_path\n");
                }
            else
                {
                argc--; argv++;
                if (ltx_path)
                    delete [] ltx_path; //ltx_transform_path uses new[]
	        ltx_path = str_make(*argv); //use str_make, which use new[]
	        comment_report = FALSE;
                }
            }

	else if ((str_len>1)&&(!strncmp(*argv, "-user_name", str_len)))
	    {
            if (argc <= 1)
                {
                arg_err++;      // argument missing
                fprintf(stderr, "TERMINATOR>> Error: argument missing for -user_name\n");        
		}
	    else
	        {
                argc--;
		strcpy(logname, *++argv);
		comment_report = FALSE;
	        }
	    }

       else if ((str_len>1)&&(!strncmp(*argv, "-setdisplay", str_len)))
            {
            if (argc <= 1)
                {
                arg_err++;      // argument missing
                fprintf(stderr, "TERMINATOR>> Error: argument missing for -setdisplay\n");    
		}
	    else
	        {
                argc--;
		strcpy(setdisplay, *++argv);
 	        comment_report=FALSE;
                }
	    }

        else if ((str_len>1)&&(!strncmp(*argv, "-verbose",str_len)))
	    {
            verbose=TRUE;
	    comment_report = FALSE;
	    }
	else if ((str_len>2)&&(!strncmp(*argv, "-crash",str_len)))
	    {
            crash_report=TRUE;
	    comment_report = FALSE;
	    }

	else if ((str_len>2)&&(!strncmp(*argv, "-hang",str_len)))
	    {
            hang_report=TRUE;
	    comment_report = FALSE;
	    }

	else if ((str_len>4)&&(!strncmp(*argv, "-killgem",str_len)))
	    {
            killGem=TRUE;
	    }

	else if ((str_len>3)&&(!strncmp(*argv, "-unload_timeout",str_len)))
	    {
	    if (argc <= 1)
		{
		fprintf(stderr, "Warning: seconds argument missing for -unload_timeout, ignoring.\n");
		}
	    else
		{
		argc--;
                unloadWaitTime = atoi(*++argv);
                if (unloadWaitTime < MIN_UNLOAD_WAIT_TIME)
                    {
                    fprintf(stderr, "Warning: invalid seconds argument (%d) for -unload_timeout, ignoring.\n", unloadWaitTime);
                    unloadWaitTime = DEF_UNLOAD_WAIT_TIME;
                    }
 	        comment_report = FALSE;
		}
	    }

	else if ((str_len>2)&&(!strncmp(*argv, "-comment",str_len)))
	    {
            if (argc <= 1)
		{
		arg_err++;      // argument missing
		fprintf(stderr, "TERMINATOR>> Error: argument missing for -comment\n");
		}
	    else
		{
		comment_report=TRUE;
		comment_report_generate=TRUE;
		argc--;
		comment_string += (*++argv);
		comment_string += " ";
		}
	    }
	else if (comment_report)
	    {
	    comment_string += *argv;
	    comment_string += " ";
	    }

        //ignore unknown arguments, these may be nicmond options
	//passed from restart_tester
       
        }
    if (arg_err)
	{
	fprintf(stderr, "Usage:\n  terminator -t testsim [-v] [-cr | -ha] [-killgem] [-co Some comments] [-unload_timeout seconds]\n");
	fprintf(stderr, "Options:\n");
	fprintf(stderr, "  -l[tx_path] pathName\n");
	fprintf(stderr, "      - Use pathName instead of the default '/opt/ltx/ltx_os'.\n");
	fprintf(stderr, "  -t testsim\n");
	fprintf(stderr, "      - Specify the testsim to terminate.\n");
	fprintf(stderr, "  -v[erbose]\n");
	fprintf(stderr, "      - Maximum verbosity.\n");
	fprintf(stderr, "  -cr[ash]\n");
        fprintf(stderr, "      - Generate crash report in the tester_log file.\n");
	fprintf(stderr, "  -ha[ng]\n");
        fprintf(stderr, "      - Generate hang report in the tester_log file.\n");
	fprintf(stderr, "  -co[mment] Some comments\n");
        fprintf(stderr, "      - Enter the comments in the tester_log_detail file.\n");
	fprintf(stderr, "  -un[load_timeout] seconds\n");
        fprintf(stderr, "      - Wait <seconds> to unload test program, defaults to %d.\n", DEF_UNLOAD_WAIT_TIME);
	fprintf(stderr, "  -killgem\n");
        fprintf(stderr, "      - Kill gem process\n");
	exit(1);
	}
    }


////////////////////////////////////////////////////////////////////////////////
/*-h- enum sysTypes setSysType(void)
 *
 * Returns a proper value for an 'enum sysTypes' variable depending on whether
 * we are running a tester or a simulator.  Currently tests the 'testerName'
 * variable.
 */

enum sysTypes setSysType(void)
    {
    if (strcmp(&testerName[strlen(testerName)-3], "sim") == 0)
        return(eSimulator);
    else
        return(eTester);
    }


////////////////////////////////////////////////////////////////////////////////
/*-h- static void check_qterm_file()
 *
 *  This function checks to see if qterm was be enabled. Specifically,
 *  it looks in the file /ltx/testers/<tester>/user_data/qterm_enable.
 *
 */

static void check_qterm_file()
    {

    char qterm_file[BUFSIZ]="";

    sprintf (qterm_file,"%s/testers/%s/user_data/qterm_enable",ltx_path,testerName);
    
    //check if the file exists
    if (ltx_access (qterm_file,F_OK) == 0)
       qterm_file_found = YES;    
          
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
    if (pr==eAlways || ((pr==eVerboseOnly || pr==eVerboseOnlyNoTimeStamp) && verbose==TRUE))
        {
        //uncomment this to add time stamp to terminator messages
        /*if (pr != eVerboseOnlyNoTimeStamp)
            {
            static TEXT timestr[30] = "";
            time_str(timestr);
            fprintf(stderr, "%s ", timestr);
            }*/
        va_list ap;
        va_start(ap,format);
        vfprintf(stderr, format, ap); // Print to desktop
        va_end(ap);
        }
    }

///////////////////////////////////////////////////////////////////////////////////
/*-h- static int destroy(int pid, int signal)
 *
 *  This function takes a process id, 'pid', and makes a certain number of attempts
 *  to kill it with signal 'signal'.
 *
 *  Changes to the return value:
 *
 *  It returns 1 if it successfully terminates
 *  return 0 if nothing happens (i.e. process does not exist or permission problem)
 *  return -1 if has problem killing it
 */
static int destroy(int pid, int signal)
{
  int k ;
  int retries = 600 ; // keep trying for 1 minute

  if (kill(pid, signal)) {
    // signalling the process failed
    if( errno == ESRCH ) 
      return 1 ; // someone got to it before we did, but it's gone anyway
    char szError[1024]; 
    log(eVerboseOnlyNoTimeStamp, "\n\tError: Cannot kill process %d (%s).\n", pid, strerror_r(errno, szError, 1024));
    if ( errno == EPERM)
      return 0;
    else
      return -1;
  }

  for (k = 0; k < 600 ; k++)  // Retry 'RETRIES' times.
    {
      if (kill(pid, 0) && (errno == ESRCH) ) {     // Poll for process death.
        log(eAlways, "terminator killed pid = %d with %d\n", pid, signal) ;
        return 1 ;
      }
      // Check for zombie status
      string procFileName("/proc/" + to_string(pid) + "/status");
      ifstream procFileStream(procFileName);
      while (procFileStream.good() && !procFileStream.eof())
      {
          static char lineBuf[80];
          procFileStream.getline(lineBuf, 80);
          // Find the process state
          if (strncmp(lineBuf, "State:", 6) == 0)
          {
            // check state for zombie status
            if (strchr(lineBuf, 'Z')) // process is a zombie, stop waiting for it to die
            {
                log(eAlways, "terminator killed pid = %d with %d\n", pid, signal) ;
                return 1;
            }
            else                      // process is not a zombie
                break;
          }
      }
      log(eVerboseOnly, ".");
      usleep(100000);           // Wait a .1 sec before retrying.
    }
  return -1 ; // 1 if successful -1 if not failed
        
}

//try to kill the running nicmond by sending a command via a socket to eNicmond service
//return 0 if OK, -1 for fail.
static int destroy_nicmond_by_msg()
    {
    int result = nicmond_cmd (testerName, TERMINATE_NICMOND_CMD, RETRIES);
    switch (result)
        {
        case NICMOND_CMD_SOCKET_FAIL :
            log(eVerboseOnly, "\nCan not create socket connection to running utlmon\n");
            break;
        case NICMOND_CMD_WRITE_FAIL :
            log(eAlways, "\nCan not write terminate command to utlmon\n");
            break;
        case NICMOND_CMD_READ_FAIL :
            log(eAlways, "\nCan not read terminate reply from utlmon\n");
            break;
        }

    //log(eVerboseOnly, "  result = %d\n", result);
    return ((result == NICMOND_CMD_OK) ? 0 : -1);
    }

///////////////////////////////////////////////////////////////////////////////////
/*-h- static int inspect(char *processName)
 *
 *  This function searches a ps listing for any processes that contain the 
 *  substring 'processName' in their names.  If it finds any, it tries to 
 *  kill them with a SIGTERM.  If this does not work, it resorts to a kill
 *  with SIGKILL.  If the process still cannot be destroyed, it aborts the
 *  program.  Returns FALSE if it doesn't kill any processes, TRUE if it does.
 */
static int inspect(const char *processName)
    {
    int pid=0;
    BOOL found = FALSE; 
    char string[STR_BUFF_SIZE]="", temp[STR_BUFF_SIZE]="",
         temp2[STR_BUFF_SIZE], temp3[STR_BUFF_SIZE],
         owner[STR_BUFF_SIZE], actualProcName[STR_BUFF_SIZE]="";
    FILE *ptr=NULL; // File pointer for popen command.
    
    log(eVerboseOnly, "\nInspecting all %s%s processes running on this node ...\n",
        ((strcmp(processName, "utlmon") == 0) || (strcmp(processName, "nicmond") == 0)) ? "" : "other ", processName); // removed unused 3rd argument

    // Only search for nic processes that can be killed (i.e., owned by the
    // owner of this process)
    // change to search all processes filtered by tester name - yux -02/14/2004

    stringstream proclist;

    vector<unsigned int> pids = LTXC::Cosmos::ProcessInfo::getProcessIds(processName);
    for (int i = 0; i < pids.size(); ++i)
    {
        if (i != 0)
            proclist << ",";

        proclist << pids[i];
    }

    if (pids.size() == 0)
        {
        log(eVerboseOnly, "\n    No %s found associated with tester %s.\n", processName, testerName);        
        return(FALSE); 
        }

    //sprintf(string, PSPATH" -f -p %s", proclist); // don't need to get the full listing
    sprintf(string, PSPATH" -o user,pid,args -p %s", proclist.str().c_str()); // only interested in owner, pid, & args
    if ((ptr=popen(string, "r")) !=NULL ) // This one should give us a full listing of
        {                                 // just 'processName' processes.
        fgets(string, STR_BUFF_SIZE, ptr); // ignore the first line = ps header
                
        while (fgets(string, STR_BUFF_SIZE, ptr) != NULL)
             {
             sscanf(string, "%s %d %s", owner, &pid, actualProcName);

             if ( processMatched(strstr(string, actualProcName), processName ) )
                  {
                  found = TRUE; 
                  log(eVerboseOnly, "\nFound: %s\n        Owner: %s, pid: %d, tester: \"%s\"",
                      actualProcName, owner, pid, testerName);
                  log(eVerboseOnlyNoTimeStamp, "     KILLING...");
                  
                  if (destroy(pid, SIGTERM) <= 0)
                      {
                      if (errno == EPERM) //if permission problem
                          {
                          if (strcmp(processName, "utlmon") == 0)
                              {
                              log(eVerboseOnly, " Try kill utlmon using message ...\n");
                              if (destroy_nicmond_by_msg() == -1) //only need to try once
                                  {
                                  log(eVerboseOnly, " ... failed!\n");
                                  continue;
                                  }
                              }
                          else
                              {
                              log(eVerboseOnly, "You don't have permission to kill this process!\n");
                              continue;
                              }
                          }
                      else
                          {
                          log(eVerboseOnly, "\n         Process does not want to die, killing with SIGKILL...");
                          if (destroy(pid, SIGKILL) == -1)
                              {
                              log(eAlways, "\n\tError: Process '%s'\n", actualProcName);
                              log(eAlways, "will just not die.  The node may require rebooting.\n");
                              exit(1);
                              }
                          }
                      }
                  log(eVerboseOnly, "DESTROYED.\n");
                  }
             else // not very likely to happen, check if same tester different link name
                 {
                 char *targ = NULL; //tester name to check
                 sprintf(temp, "%s-", processName);
                 if (strstr(actualProcName, temp) != NULL) //check standard nic processes
                     {
                     strcpy(temp2, strstr(actualProcName, temp));
                     //let's get the teter for this process and check if they are the same
                     //tester (different link to the same tester)
                     targ = temp2 + strlen(processName) + 1; //pass the '-'
                     while (targ && *targ)
                         {
                         if (*targ == ' ' || *targ == '\t')
                             {
                             *targ = '\0'; //null terminate it to get string
                             break;
                             }
                         targ++;
                         }
                     targ = temp2 + strlen(processName) + 1; //re-adjust to get the tester name
                     }
                 else if (strncmp(actualProcName, processName, strlen(processName)) == 0) //check other non-standard processes
                     {
                     //let's get the teter for this process and check if they are the same
                     //tester (different link to the same tester)
                     BOOL done  = FALSE;
                     char* l;
                     targ = strtok_r(string, " \t\n", &l);
                     while (targ != NULL && done == FALSE)
                         {
                         if ((strcmp(targ, "-tester") == 0) || (strcmp(targ, "-t") == 0))
                             done = TRUE;
                         targ = strtok_r(NULL, " \t\n", &l);
                         }
                     }

                 //for both case, check if the tester name is an alias to the testerName given
                 if (targ && *targ) //found the tester
                     {
                     //get the leafname if it's fullpath
                     targ = const_cast<char *>(leafname(targ));
                     if (is_same_tester(ltx_path, targ, testerName)) //see classlib/tester.cxx
                         {
                         found = TRUE; 
                         log(eVerboseOnly, "\n    Found: %s\n        Owner: %s, pid: %d, tester: \"%s\" - Note: the same tester as \"%s\" ",
                             actualProcName, owner, pid, targ, testerName);
                         log(eVerboseOnlyNoTimeStamp, "     KILLING...");

                         if (destroy(pid, SIGTERM) <= 0) //also try SIGTERM first
                             {
                             if (errno == EPERM) //if permission problem
                                 {
                                 if (strcmp(processName, "utlmon") == 0)
                                     {
                                     log(eVerboseOnly, " Try kill utlmon using message ...\n");
                                     if (destroy_nicmond_by_msg() == -1) //only need to try once
                                         {
                                         log(eVerboseOnly, " ... failed!\n");
                                         continue;
                                         }
                                     }
                                 else
                                     {
                                     log(eVerboseOnly, "You don't have permission to kill this process!\n");
                                     continue;
                                     }
                                 }
                             else
                                 {
                                 log(eVerboseOnly, "\n         Process does not want to die, killing with SIGKILL...");
                                 if (destroy(pid, SIGKILL) == -1)
                                     {
                                     log(eAlways, "\n\tError: Process '%s'\n", actualProcName);
                                     log(eAlways, "will just not die.  The node may require rebooting.\n");
                                     exit(1);
                                     }
                                 }
                             }
                             
                         log(eVerboseOnly, "DESTROYED.\n");
                         }
                     }
                 }
             }
        
        //log(eVerboseOnly, "DESTROYED.\n"); //this is redundant
        pclose(ptr);
        }
    else
        {
        log(eAlways, "terminator:Error: Could not popen() for process listing.\n");
        exit(1);
        }
   
    if (found == FALSE)
        log(eVerboseOnly, "\n    No %s found associated with tester %s.\n", processName, testerName);
    else
        log(eVerboseOnly, "\n    All %s processes have been terminated in tester %s\n", processName, testerName);

    return found;
    }


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static bool isSessionRunning(const string &processName)
{
    vector<unsigned int> pids = LTXC::Cosmos::ProcessInfo::getProcessIds(processName);

    for (auto pid : pids)
    {
        string commandLine = LTXC::Cosmos::ProcessInfo::getCommandLine(pid);
        if (commandLine.find(testerName))
            return true;
    }

    return false;
}


////////////////////////////////////////////////////////////////////////////////

/* -h- static void stop_session()
 *
 * Attempts to unload the test program.
 */
static void stop_session()
{
    char path[MAXPATHLEN];
    STS sts;

    sprintf (path, "%s/com/cex", LTXC::Cosmos::FileUtil::getLatestArchPath().c_str());

    if (ltx_access(path, X_OK) != 0)
    {
        log (eVerboseOnly, "terminator:Cannot execute %s\n", path);
        log_event (testerName, "stop", "session", "cannot access cex", path, &sts);
    }
    else
    {
        char command[MAXPATHLEN];
        char result_buf[MAXPATHLEN];
        int result;

        snprintf (command, sizeof(command), "%s -tester %s -command stop_session -wait %d >/dev/null 2>&1", path, testerName, unloadWaitTime);
        log (eAlways, "Making sure no program is loaded.  This may take up to %d seconds.\n", unloadWaitTime);
        log (eVerboseOnly, "terminator:Executing [%s]\n", command);
        log (eAlways, "\n");
        result =  system(command);


        if (result < 0)
        {
            char szError[1024]; 
            sprintf (result_buf, "failed: %s", strerror_r(errno, szError, 1024));
            log_event (testerName, "stop", "session", result_buf, command, &sts);
        }
    }
}


/*-h- static void handleTerm(int signal)
 *
 *  Signal handler. Logs entries in the tester_log files.
 *
 */
extern "C" //make it extern "C" for signal stdc prototype
{
static void handleTerm(int signal)
    {
    //add logging capabilities
    char *sig_buf = (char *)evx_signal_name(signal);
    char comment[MAX_PNAME]="";
    STS sts;

    // Log all crashes except SIGTERM and SIGINT
    if (signal != SIGTERM && signal != SIGINT)
        { 
        log_event(testerName, "crash", sig_buf, "terminator", ltx_path, &sts);
        if (!sts.ok())
            log(eAlways, "%s\n",sts.msg());
        
        sts.clear();
        sprintf(comment,"terminator received %s signal",sig_buf);
        log_event_detail(testerName, "terminator",  short_build_info(), NULL, comment, &sts, logname);
        if (!sts.ok())
            log(eAlways, "%s\n",sts.msg());        
        }
    
    log(eAlways, "%s\n",comment);
    exit(signal);
    }
}

static BOOL processMatched(char *procArgs, const char *procName)
    {
    //this is the default -<testername> process format for nic processes
    //make it static and set it only once since it never changes
    static char default_tester_proc_fmt[256] = "";
    if (!*default_tester_proc_fmt)
        snprintf(default_tester_proc_fmt, sizeof(default_tester_proc_fmt), "-%s", testerName); 
    
    if (procArgs == NULL || procName == NULL)
        return FALSE;


    //make it simple, if 'procArgs' has the procName, "-t" and the tester name in it
    //we can safely declare this process matches
    char *mp = strstr(procArgs, procName); //match proc name first
    if (mp)
        {
        char *mta = strstr(mp + strlen(procName), "-t"); //match the "-t" switch forward
        if (mta && strstr(mta + 2, testerName)) //match the tester name argument forward
            return TRUE;
        else //check if a nic process matches the default -<testerName> format
            {
            if (strstr(mp + strlen(procName), default_tester_proc_fmt))
                return TRUE;
            }            
        }
    return FALSE; //otherwise fails
    }               


////////////////////////////////////////////////////////////////////////////////

int main(int argc, char *argv[])
    {
    char hostName[256]="";
    int j;

    //add signal handlers
    signal(SIGTERM, handleTerm); // Allow this process to catch signal 15 (terminate).
    signal(SIGINT, handleTerm);  // Allow this process to catch sigINT (usually C-c).
    signal(SIGQUIT, handleTerm); // Allow this process to catch sigQUIT (usually C-\).
    signal(SIGABRT, handleTerm); // Allow this process to catch sigABRT (Abnormal termination).
    signal(SIGBUS, handleTerm);  // Allow this process to catch sigBUS (Hardware Fault).
#ifndef LINUX_TARGET
    signal(SIGEMT, handleTerm);  // Allow this process to catch sigEMT (Hardware Fault).
#endif
    signal(SIGILL, handleTerm);  // Allow this process to catch sigILL (Illegal hardware instr).
    signal(SIGSEGV, handleTerm); // Allow this process to catch sigSEGV (Segmentation violation).
    signal(SIGSYS, handleTerm);  // Allow this process to catch sigSYS (Invalid system call).

    procArgs(argc, argv);  // Parse command line args.

    whatItIs = setSysType();

    STS sts;
    
    gethostname(hostName, 255); // Get current host name.

    // don't user cuserid - it lies if you "su" without "-"
    char me[256] = "unknown";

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
    if (pwd && pwd->pw_name && *(pwd->pw_name))
        strcpy (me, pwd->pw_name); // must save, or subsequent calls to getpwuid will overwrite
    
    log(eVerboseOnly, "\nTerminator[%s] - Runs as user %s\n%s\n", hostName, me, buildInfo());

    //check if user has permission to kill this tester (at the beginning)
    if (whatItIs == eTester)
        {
        char *terminfo = NULL;
        if (!kill_tester_permission_allowed(testerName, &terminfo))
            {
            //for tester there's no need to check the tester link, it should never be removed
            //stop tester permission denided, log event
            log_event(testerName, "stop", "denied", me, terminfo, &sts);
            if (!sts.ok())
                fprintf(stderr, sts.msg());
            log(eAlways, "Terminator - Error: you don't have permission to stop tester %s!\n", testerName);
            exit (100); //special exit status (checked by restart_tester script)
            }
        else
            {
            //allowed, log event
            log_event(testerName, "stop", "accepted", me, terminfo, &sts);
            if (!sts.ok())
                fprintf(stderr, sts.msg());
            }
        }
    
    //check if the tester/simulator link is removed already (only simulator link will be removed
    //but we don't need to treat them differently here)
    //try generate log events only if the tester link exists
    char tester_link[PATH_MAX] = "";
    sprintf(tester_link, "%s/testers/%s", ltx_path, testerName);
    if (access(tester_link, F_OK) == 0)
        {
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
        else if (!IsIma())
        {
            if (isSessionRunning("utlmon") || isSessionRunning("nicmond"))
                stop_session(); // only do this if not logging crash or hang
        }

        // Always Log stop into tester_log files
        sts.clear(); 
        log_event(testerName,"stop","os",short_build_info(),ltx_path,&sts);
        if (!sts.ok())
            fprintf(stderr,sts.msg());
    
        // Log comments
        sts.clear();
        if (comment_report_generate)
            log_event_detail(testerName,"terminator",short_build_info(),
                             "Consult trace back entry for the offending process",
                             (char *)comment_string.data(),&sts, logname);
        if (!sts.ok())
            fprintf(stderr,sts.msg());
        }
    else
        {
        //although the tester link is removed, there may still be processes related
        //with this tester, so it is still legitimate to run terminator, issue
        //a brief warning message in verbose mode only
        log(eVerboseOnly, "note: Running terminator although the %s link does not exist anymore!\n",
            (whatItIs == eSimulator) ? "simulator" : "tester");
        }
    
    //although qterm is disabled in R10.1 from nicmond, we leave the
    //check here so that qterms started by older releases can still
    //be killed.
    //check if qterm was enabled. (needed by inspect() to interpret ps command output)
    check_qterm_file ();
    
    //cleanup_ltx_session();

    //note here we only do inspect utlmon, the detail of wait for it's children processes die
    //etc is done internally in the nicmond.c code - yux 04/07/2003
    inspect("utlmon");
    inspect("nicmond");

    // now that utlmon has been killed, check to see if any of the child
    // NIC processes was left running...
    // note: since we have taken care of utlmon children processes directly in nicmond.c
    // exit code already, this code is no longer used for it's children processes. It is
    // used for any NIC process that's started for the same simulator but not started by nicmond,
    // this rarely happens, but just leave the code here in case - yux 04/07/2003
    for (j = 0; j < (signed)(sizeof(nicNames)/sizeof(char *)); j++)
        inspect(nicNames[j]);
    
    // if gem is running and we got -kill then kill the gem process.
    if (killGem == TRUE)
	inspect("cgem");

    // cleanup_tester_shm(); // performed by stop_session launched from nicmond

    if (ltx_path)
	delete [] ltx_path; //allocated using str_make (new[])
    
    log(eVerboseOnly, "*** terminator exiting normally ***\n");

    log(eAlways, "\n%s %s terminated on node: %s.\n", (whatItIs == eSimulator) ? "Simulator" : "Tester" ,
        testerName, hostName);
    //exit(0);
    return(0);
}

// end of file
