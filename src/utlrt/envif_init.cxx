/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1998. All rights reserved.

	envif_init.cxx

	envif - Unison interface to/from the tester processes for
	Unison.  This program spawns the other enVision processes and
	tools.

	Created: Jim Panopulos  March 19, 1998

	Purpose: This file has the routines that take care of envif starting up.
	the argument parsing and startup decisions are here.

	here's a list of StateNotifications in this file:
        programChange(EVX_PROGRAM_LOADED)



	Example:

	Performance:

	Bugs:	None known. 

	Limitations & Side effects:
 
	Coding and Maintenance Information:

	History:
	98-05-26	Shah Alam	Modified  envifFinishInit() to set the op_mode
        98-10-01 Julie T. Add flag for things to do before and after load when
                          command line argument is given.  Modified envifInit to
                          recognize more command line arguments.  And also add
                          routines to do the appropriate things according to the
                          command line argument given before and after load
//  03/18/99  JT Add debug flag setting for Led
        99-09-15 jhj      LTXun04604: Added Enhanced Test Tool.
        00-02-21 jhj      LTXun07690: Made derivation of IPC keys consistent.
        00-03-23 jhj      LTXun09821: Guaranteed blank.tp is a unique filename.
// 03-16-07  JT  Add -cadence and -unison to command line parsing.  -cadence
//               indicates existing model and -unison indicates new utl model
***************************************************************************/

#include <unistd.h>
#include <stdio.h>
#include <sys/types.h>
#include <fcntl.h>
#include <nic/nic_cmds.h>
#include <mtplib/nicif_client.hxx>
#include <mtplib/faproc_client.hxx>
#include <mtplib/mtp_client.hxx>
#include <mtplib/mtbf_log.hxx>
#include <mtplib/enVaccessLib_Client.hxx>
#include <evxa/ProgramControl.hxx>
#include <enVaccessLib.hxx>
#include "include/GhostExec.hxx"
#include <mtplib/tcid.hxx>
#include "object_load.hxx"

#include <Profiler/Region_Timer.hxx>
#include "include/util.h"
#include "include/strlib_subs.h"

#include <UTL_UDSTaskDescription.h>

#include <time.h>
#include <sstream>
#include <memory>
#include "stgcore/licensing/client/Check.h"
#include <boost/filesystem.hpp>
#include "ProgramSessionImpl.h"
#include "comm_utils/TesterHost.h"
#include "comm_utils/TraceLog.h"

#include "comm_utils/ProcessInfo.h"
#include <atomic>

/*************************************************************************
global variables
*************************************************************************/
boolean envifRestartFlag = FALSE;
NICIF_CLIENT *nicif_client = NULL;    // used by envif_signals also.
const char *envifNoTestProg = "Untitled"; // name of New test program
bool envifNewProgram = false; // indicating new program for UNISON session
boolean envifHardwareEnvision = FALSE;  // force enVision to hw mode.
boolean envifSimulateEnvision = FALSE;  // force enVision to sim mode.
int envifDebug = 0;  // debug flag for runtime output.
bool runDiagMode = false;  // if true smcplus will be spawn instead of biTool
EVX_SESSION_TYPE tmpSession = EVX_NO_SESSION_TYPE;
bool envifFromOicu = false;

// Matches definition in nicmond
#define MAXARGS 30  // Arbitrary maximum number of arguments.

// flags for tpaflag, storedstate, and paramcheck; in this exact order
static short beforeLoad[3] = { -1, -1, -1 };
// flags for axis, bin, capture, configuration, package, expression, flow,
// hardware, levels, log, method, microflow, objectmanager, pattern,
// patternsequence, photo, plotdata, plotview, spec, test, trigger, wafermap,
// waveform, waveformcell, datalog, override, and etest; in this exact order
static short afterLoad[27] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                               -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                               -1, -1, -1, -1, -1, -1, -1 };
EVX_OPERATION_MODE led_op_mode; //hold op_mode for led.

boolean compile_method = FALSE;

static char utlrtPath[MAX_PNAME]; 
static char *utlrtArgs[MAXARGS];
static int  utlrtArgCount;

static char evrtPath[MAX_PNAME]; 
static char *evrtArgs[MAXARGS];
static int  evrtArgCount;
static int  evrtPid;
static const std::string ExtInterfaceFile("__ExternalInterface.uno");

/**************************************************************************
external globals
***************************************************************************/
extern boolean envifStopServerFlag;     // from envif.cxx

/**************************************************************************
external functions
***************************************************************************/
boolean envif_spawn_ghost();            // In envif_children.cxx
boolean envif_start_evtc_exec();      //in envif_children.cxx
void spawnTool(const char * toolName, int iconFlag=0);  // In envif_children.cxx
void evxInitEnvironment(const char * testerName, char *envString = NULL); // In mtplib/envision_environment.cxx
void create_tcif_semaphore(); //In envif_children.cxx
boolean isSessionRunning(int other_head); //In envif_signals.cxx
void envifCloseLockFilePtr(); // In envif.cxx.
void spawnGUITool( EVX_Tool xtool, int iconFlag=0); //88214 In envif_children.cxx
extern void addEnvifChildPid(int pid);
extern int utlrt_main(int argc, char **argv);
void overLoadDatalogs(); // to overload the datalog settings with those found in user_data
void ev_program_load_event(bool doModeCheck, bool isLoad = false, bool isStart = false);

//
// Wait for utlrt to complete initializing. The signal flags can come in if the message thread
// receives an abort load message
static void waitForUTLRT()
{
    extern std::atomic<bool> utlrtDoneInitializing; 
    bool exitLoop = false;
    static struct timespec stime = {0, 100000000}; // 0.1 second

    while (exitLoop == false)
    {
        if (utlrtDoneInitializing)
            exitLoop = true;
        else
            nanosleep(&stime, 0);
    }
}

/************************************************************************************
log_current_user logs the name and info about the current user to the tester_log file
*************************************************************************************/
void log_current_user()
{
   STS sts;
   const char *name;
   int sendhead = tr_sp->test_head; // if test_head is 0 - head 1 active, else head 2
   if (sendhead == 0) sendhead = 1;
   else sendhead = 2;
   name = getenv("USER");
   if (name == NULL)
     name = getenv("LOGNAME");
   if (name == NULL)
     name = "user";
   log_event(tr_sp->tester_name, "user", (char *)(led_op_mode == EVX_PRODUCTION_MODE?"prod":"eng"), name, "", &sts, sendhead);

}

/*************************************************************************
initEnvrionment initializes the Unison environment variables.
*************************************************************************/
void initEnvironment()
{
   Region_Timer rt( "envif_setEnvironment", __FILE__, __LINE__, 0 );

   void checkCurrentWorkingDirectory( void );
   checkCurrentWorkingDirectory();
   // call evxInitEnvironment to set the environment variables.
   // This code is in mtplib now so other programs can also set
   // the environment.

   void updateENVDebugLibrary( int the_reset = 0 );
   updateENVDebugLibrary();

   TEXT string[20] = "";
   char envString[PATH_MAX];
   evxInitEnvironment(tr_sp->tester_name, envString);
   time_str(string);

   //delete all the env printout, what's the point, waste of time! - yux 10/09/2003
}



/*************************************************************************
getNicifSocket returns the SOCK_IPC for nicif
*************************************************************************/
SOCK_IPC * getNicifSocket()
{
   Region_Timer rt( "getNicifSocket", __FILE__, __LINE__, 0 );
  LTXService service = eNicif;
  STS  sts;
  TEXT string[20] = "";
  time_str(string);
  static SOCK_IPC *nic_sock = MTP_Client::GetSocket(service,sts);
  if (!sts.ok()) {
     time_str(string);
     fprintf(stderr,"%s Error getNicifSocket: getting nicif socket: %s\n",string,sts.msg());
     return NULL;
  }
  return nic_sock;
}



/**************************************************************************
setupNicifClient() returns a NICIF_CLIENT pointer that can be used to talk 
to nicif.
**************************************************************************/
NICIF_CLIENT * setupNicifClient(SOCK_IPC *nicif_sock)
{
   Region_Timer rt( "setupNicifClient", __FILE__, __LINE__, 0 );
  int head = tr_sp->test_head+1;  // cadence takes 1 or 2 as test head
  STS  sts;
  TEXT string[20] = "";
  time_str(string);
  NICIF_CLIENT *nic_client =  new NICIF_CLIENT(nicif_sock,head,sts);
  if (!sts.ok()) {
     time_str(string);
     fprintf(stderr,"%s Error setupNicifClient: %s\n",string,sts.msg());
     return NULL;
  }
  return nic_client;
}

/***************************************************************************
Register with nicif that envif is here.
****************************************************************************/
void  InformNicif(NICIF_CLIENT * nc)
{
   Region_Timer rt( "InformNicif", __FILE__, __LINE__, 0 );
  STS sts;
  TEXT string[20] =  "";

  // check to see if this is the 1st time an envif for this head
  // is talking with nicif.  
  sts.clear();
  BOOL pgm_loaded = NO;
  time_str(string);
  nc->is_program_loaded(pgm_loaded,sts);
  if (!sts.ok())
    {
      time_str(string);
      fprintf(stderr, "%s Error InformNicif is_program_loaded: %s\n",string,sts.msg());
    }
  time_str(string);

  // if a program is loaded then there has already been an envif started
  // for this head.  Usually this means do not allow another envif to start
  // for this head.  The exception is the envifRestartFlag is TRUE only if
  // envif was started with -restart argument.  This should only be used
  // if envif has died unexpectedly and the user needs to bring it back up
  // and used the same resources.  In this case if envifRestartFlag is TRUE
  // do not kill envif.
  if (pgm_loaded == YES) { // kill envif if program is already loaded
    if (envifRestartFlag != TRUE) {
      time_str(string);
      fprintf(stderr, "%s ERROR, InformNicif: envif already running on head %d\n", string,tr_sp->test_head+1);
      // Inform nicif that load failed
      sts.clear();
      time_str(string);
      fprintf(stderr, "%s InformNicif: telling nicif EVX_LOAD_FAILED\n",string);
      nc->set_program_load_status(EVX_LOAD_FAILED,"envif already running", sts);
      if (!sts.ok())
	{
	  time_str(string);
	  fprintf(stderr, "%s Error InformNicif set_program_load_status: %s\n",string,sts.msg());
	}

      exit(0);
    }
  } 
  else { // tell nicif that envif is here and set/get data from nicif
    // set program loaded to YES
    time_str(string);
    sts.clear();
    nc->set_program_loaded(YES, sts);
    if (!sts.ok())
      {
	time_str(string);
	fprintf(stderr, "%s Error InformNicif set_program_loaded: %s\n",string,sts.msg());
      }

    // set start time for nicif
    char startTime[20];
    sprintf(startTime, "%f", ev_GetTime());
    time_str(string);
    sts.clear();
    nc->set_start_time(startTime, sts);
    if (!sts.ok())
      {
	time_str(string);
	fprintf(stderr, "%s Error InformNicif set_start_time: %s\n",string,sts.msg());
      }
 
    // get what mode tester is running (hw or sim).
    sts.clear();
    EVX_TESTER_MODE tester_mode;
    nc->get_tester_mode(tester_mode, sts);
    if (!sts.ok())
      {
	time_str(string);
	fprintf(stderr, "%s Error InfomrNicif get_tester_mode: %s\n",string,sts.msg());
      }
    time_str(string);
    if (tester_mode==EVX_HW_MODE) {
      // check if envifSimulateEnvision is set.  If it isn't then switch to hw mode
      if (envifSimulateEnvision == FALSE) {
	time_str(string);
	tr_sp->mode = EV_TestModeHW;
	SetStoredStateStatus(TRUE); 
      }
      else {
	time_str(string);
	SetStoredStateStatus(FALSE);
      }
    }
    else {
      //check if envifHardwareEnvision is set to run enVision in HW mode (for STE).
      if (envifHardwareEnvision == TRUE) {
	time_str(string);
	tr_sp->mode = EV_TestModeHW;
	SetStoredStateStatus(TRUE);
      }
      else {
	SetStoredStateStatus(FALSE);
      }
    }

    // Generate State Notification for Program Loading
    EV_CURTP->EVXStateNotification(EVX_PROGRAM_LOADING,tr_sp->envif_filename); 
  }

  time_str(string);
}


/****************************************************************************
Get client information on each operatorTool that is up.
****************************************************************************/
void GetClientsFromNicif(NICIF_CLIENT *)
{
}

std::string uniqueTempFilename(std::string objectType)
{
    std::stringstream retStringStream;
    srand(time(NULL));
    int pseudoRandom = rand() % 1500;
    pseudoRandom = (pseudoRandom < 0) ? -pseudoRandom : pseudoRandom;
    retStringStream << "/tmp/";
    retStringStream << objectType;
    retStringStream << "_";
    retStringStream << getpid();
    retStringStream << "_";
    retStringStream << pseudoRandom;
    retStringStream << ".uno";

    return retStringStream.str();
}

std::string testProgWrapper(size_t startOfInternals, std::string &fileContents, bool findEndOfObject)
{
    std::string retString("");
    std::string testProgString = "__TestProg";
    std::string testProgName(EV_CURTP->GetProgName());
    size_t endOfThingsToWrap = findEndOfObject ? fileContents.find(';', startOfInternals) : std::string::npos;

    if (startOfInternals != std::string::npos)
        retString += fileContents.substr(0, startOfInternals);
    else
    {
        size_t safetyCheck = fileContents.find(';');
        if (safetyCheck == std::string::npos)
            return "";
        endOfThingsToWrap = safetyCheck + 1;
        retString += fileContents.substr(0, endOfThingsToWrap);
    }
    retString += "\n";
    retString += testProgString;
    retString += " ";
    retString += testProgName;
    retString += " {";
    retString += "\n";
    if (startOfInternals != std::string::npos)
    {
        if (endOfThingsToWrap == std::string::npos)
            retString += fileContents.substr(startOfInternals, std::string::npos);
        else
            if ((startOfInternals <= fileContents.length()) && (endOfThingsToWrap >= startOfInternals))
                retString += fileContents.substr(startOfInternals, (endOfThingsToWrap - startOfInternals) + 1);
    }
    retString += "\n";
    retString += "}";

    if ((endOfThingsToWrap != std::string::npos) && (endOfThingsToWrap + 1 < fileContents.length()))
        retString += fileContents.substr(endOfThingsToWrap + 1, std::string::npos);
    return retString;
}
  
/************************************************************************************
envifGetRobots sends a command to faproc to tell it to send it's list of current robots.
Once envif gets the robots it breaks out of it's loop and continues to load the program.
*************************************************************************************/
void envifGetRobots()
{
    STS sts;
    TEXT string[20] =  "";
    std::shared_ptr<FAPROC_CLIENT> fa_client = std::make_shared<FAPROC_CLIENT>((char*)stgcore::CommUtils::TesterHost::getBaseTesterName(tr_sp->tester_name).c_str(), tr_sp->test_head+1, sts);
    if (!sts.ok() || !fa_client) {
	time_str(string);
	fprintf(stderr,"%s Error envifGetRobots faproc=%p: %s\n",string,fa_client.get(),sts.msg());  //SPR 161389
	return;
    }
    std::vector<std::string> robotList;
    sts.clear();
    fa_client->get_equipment_list(robotList, sts);
    if (!sts.ok()) {
	time_str(string);
	fprintf(stderr,"%s Error get_equipment_list: %s\n",string,sts.msg());
	return;
    }
    EAL_SetCuriEquipList(robotList, sts);
}

/******************************************************************************
******************************************************************************/
bool envifLoadProgram(NICIF_CLIENT * nc)
{
  Region_Timer rt( "envifLoadProgram", __FILE__, __LINE__, 0 );
  STS sts;
  TEXT string[20] = "";
  char prog_name[200] = "";
  bool loadProgram = false;

  time_str(string);
  
  log_current_user();

  // initialize the TestProgData.OptoolMode variable
  SharedMemory::lock shmLock;
  EV_CURTP->set_expr("TestProgData.OptoolMode", led_op_mode==EVX_PRODUCTION_MODE?0:1);
  EV_CURTP->resetSearchPaths();
  
  // The above set_expr will block because Ev_exec is coming up and using shared memory.
  // Continue tester health monitoring after the call.
  if ((strcmp(tr_sp->envif_filename, envifNoTestProg)) &&
      (strcmp(tr_sp->envif_filename, "SystemDiagnostics"))) {
      // If there is a real program to load (not a "new" program, and not a UDS
      // diagnostic session), then try to load the file.
    if (tr_sp->envif_filename[0] != '\0') {
      time_str(string);
      
      ev_program_load_event(true, true, true);
      {
        SharedMemory::reverse_lock reverseShmLock;
      EAL_load_filename(tr_sp->envif_filename, (int)compile_method );
    }
    }
    else {
      time_str(string);
      fprintf(stderr, "%s ERROR envifLoadProgram <filename> not specified argument, exiting\n",string);
      exit(0);
    }

    // UXI based loads start utlrt as a child of utlmon, which puts utlrt cwd as /tmp
    // Not the best for some things like a CEX UXI-based relative SaveAs or maybe others...
    char cwd[2048] = "";
    char* currentWorkingDirectory = getcwd( cwd, 2047 );
    if (strcmp(currentWorkingDirectory, "/tmp") == 0)
    {
      boost::filesystem::path unaPath(tr_sp->envif_filename != NULL ? tr_sp->envif_filename : "");
      // ensure we have a path with a parent dir
      if (!unaPath.empty() && unaPath.has_parent_path())
        boost::filesystem::current_path(unaPath.parent_path());
    }

    // tell nicif program path
    sts.clear();
    nc->set_program_path(EV_NS(tr_sp->envif_filename), sts);
    if (!sts.ok())
      {
	time_str(string);
	fprintf(stderr,"%s Error envifLoadProgram set_program_path: %s\n",string,sts.msg());
      }
    loadProgram = true;
  } // if program to load
  else { // New selected so send event to tester log
        EV_CURTP->useDefaultSearchPath();
        if (!runDiagMode)
            envifLoadSearchPaths(); // load libraries in the default search paths
     envifNewProgram = true;
    int sendhead = tr_sp->test_head;  // if test_head is 0 - head 1 active, else head 2
    if (sendhead == 0) sendhead = 1;
    else sendhead = 2;

    log_event(tr_sp->tester_name, "load", "source", "(null)", (char *)EV_NS(tr_sp->envif_filename), &sts, sendhead);

    ev_program_load_event(true, true, true);

    if(!sts.ok())
      {
	time_str(string);
	fprintf(stderr, "%s ERROR log_event load: %s\n", string, sts.msg());
      }
    
    //tell nicif the program name
    sprintf(prog_name, "%s", EV_NS(EV_CURTP->GetProgName()));
    time_str(string);
    sts.clear();
    nc->set_program_name(EV_NS(prog_name), sts);
    if (!sts.ok())
      {
	time_str(string);
	fprintf(stderr,"%s Error envifLoadProgram set_program_name: %s\n",string,sts.msg());
      }
    ev_program_load_event(false, true, false);
  }

  // Log the load complete event. This means that we've finished the envif load event.
  // If this is the only load event logged, than it means that for some reason the load 
  // didn't happen correctly...
  if(tr_sp->load_mode_flag == EVx_LOAD_STOP)
  {
      log_event(tr_sp->tester_name, "load", "fail", leafname((char *)EV_NS(tr_sp->envif_filename)), \
            (char *)EV_NS(tr_sp->envif_filename),&sts);
      ev_program_load_event(false, true, false);
  } else
      log_event(tr_sp->tester_name, "load", "complete", leafname((char *)EV_NS(tr_sp->envif_filename)), \
            (char *)EV_NS(tr_sp->envif_filename),&sts);
  
  if(!sts.ok())
    {
      time_str(string);
      fprintf(stderr, "%s ERROR log_event load complete: %s\n", string, sts.msg());
    }

  return loadProgram;
}


/***************************************************************************
getSimTesterType returns sim_tester_type based on tester name.
***************************************************************************/
int getSimTesterType()
{
   Region_Timer rt( "getSimTesterType", __FILE__, __LINE__, 0 );
  char tester_name[PATH_MAX];

  strncpy(tester_name, EV_NS(getenv("LTXHOME")), PATH_MAX); 
  if(tester_name != NULL) {
    char *temp = strrchr(tester_name, '/');
    if(temp != NULL) {
      temp++;
  
      if(!strcmp(temp, "DNT"))
	return EVs_FHF;
  
      if(!strcmp(temp, "D50"))
	return EVs_D50;
    }
  }
  // default
  return EVs_FHF;
}
  


/****************************************************************************
envifInitShmem initializes shmem_struct for this process.
****************************************************************************/
void envifInitShmem()
{
  Region_Timer rt( "envifInitShmem", __FILE__, __LINE__, 0 );
  tr_sp->tpa_map[0] = 0;
  strcpy(tr_sp->envif_filename, "");
  
  //Initialize simulator tester type based on compile time.
  tr_sp->sim_tester_type = getSimTesterType();

  //Initialize load flag to ok.
  tr_sp->load_mode_flag = EVx_LOAD_OK;
  
  // Used to indicate whether or not the load completed execution.
  // 2004-08-25 jhj (spr 91255)
  tr_sp->load_executed = FALSE;

  //Initialize the envif_pid
  tr_sp->envif_pid = getpid();

  //Initialize the is_paused
  tr_sp->is_paused = FALSE;
}


/*******************************************************************************
arguments passed to envif:
argv[0] = envif
argv[1] = -tname
argv[2] = tester name
argv[3] = -head
argv[4] = head number
argv[5] = -load OR -new OR -smcplus
argv[6] = filename OR programName (if -new)
argv[7] = -hardware  force Unison processes to start in
           hardware mode.
argv[8] = -restart  if this argument is passed then envif does not
           check with nicif to see if there is already an envif 
           running for this head.  It is intended to be able to 
           restart envif if it has died without creating new 
           shared memory.
argv[9] = -nodisplay  if this argument is passed then start children
           processes displayless
argv[10] = -simulate  force Unison processes to start in
           simulate mode.
argv[11] = -debug  turns on runtime debug print statements.
argv[12] = -cadence or -unison indicates whether the existing model -- evrt --
           or the new model -- utlrt -- is running

Notes: not necessary in this order.  Also the following commands are allowed:
       -paramcheck off|on, -tpaflag load|demand,
       -datalog on|off|fail, -storedstate off|on,
       -axis, -bin, -capture, -configuration, -package, -expression, -flow,
       -hardware, -levels, -log, -method, -microflow, -objectmanager, -pattern,
       -patternsequence, -photo, -plotdata, -plotview, -spec, -test, -trigger,
       -wafermap, -waveform, -waveformcell, -compile

       ************************************************************************/
void envifInit(int argc, char** argv)
{
    Region_Timer rt("envifInit", __FILE__, __LINE__, 0);
    // initialize shared_memory that sur_main didn't do but is needed for this session
    envifInitShmem();

    envifRestartFlag = FALSE; // flag set if -restart argument passed.
    // set here again as well as when declared.

    TEXT string[20] = "";

    time_str(string);
    for (int ii = 0; ii < argc; ii++)
    {
        time_str(string);
    }

    boolean LoadNewCommand = FALSE; // either -load or -new or -smcplus need to be present, not both

    if (argc < 3)
    {
        time_str(string);
        exit(0); // can't really exit, need to cleanup shmem, etc.
    }

    int arg_cnt = 1;
    while (arg_cnt < argc) // parse command line arguments
    {
        if (argv[arg_cnt][0] == '-')
        {
            if (strcmp(argv[arg_cnt], "-tname") == 0) // found tester name
            {
                arg_cnt++;
                if (arg_cnt < argc)
                {
                    strcpy(tr_sp->tester_name, argv[arg_cnt]);
                    {
                        SharedMemory::lock shmLock;
                        EV_CURTP->SetTsName(tr_sp->tester_name); // SPR130343
                    }
                    setenv("LTX_TESTER", argv[arg_cnt], 1);
                }
            }
            else if (strcmp(argv[arg_cnt], "-instance") == 0) // Instance index
            {
                arg_cnt++;
                if (arg_cnt < argc)
                    tr_sp->instanceIndex = atoi(argv[arg_cnt]);
            }
            else if (strcmp(argv[arg_cnt], "-numInstance") == 0) // Instance count
            {
                arg_cnt++;
                if (arg_cnt < argc)
                {
                    tr_sp->instanceCount = atoi(argv[arg_cnt]);
                    if (tr_sp->isInstanced())
                    {
                        tr_sp->instanceExecution = true;
                    }
                }
            }
            else if (strcmp(argv[arg_cnt], "-instanceLoadParallel") == 0)
            {
                tr_sp->instanceLoadParallel = true;
            }
            else if (strcmp(argv[arg_cnt], "-noOnLoad") == 0) // Instance count
            {
                tr_sp->skipOnLoadFlow = true;
            }
            else if (strcmp(argv[arg_cnt], "-adapterBoard") == 0) // Default adapterboard override
            {
                arg_cnt++;
                if (arg_cnt < argc)
                    ObjectProcess::DefaultAdapterboard = argv[arg_cnt];
            }
            else if (strcmp(argv[arg_cnt], "-head") == 0) // head flag
            {
                arg_cnt++;
                if (arg_cnt < argc)
                {
                    int envif_head = atoi(argv[arg_cnt]);
                    if ((envif_head >= 0) && (envif_head <= 1))
                        tr_sp->test_head = envif_head;
                    else
                    {
                        time_str(string);
                        fprintf(stderr, "%s invalid test head: %d\n", string, envif_head);
                        exit(0);
                    }
                }
            }
            else if (strcmp(argv[arg_cnt], "-load") == 0)
            {
                if (LoadNewCommand == TRUE)
                {
                    time_str(string);
                    fprintf(stderr, "%s envif_init: error with -load argument, "
                                    "exiting\n",
                            string);
                    exit(0);
                }
                arg_cnt++;
                if (arg_cnt < argc)
                {
                    if ((argv[arg_cnt][0] == '-') || (argv[arg_cnt][0] == '@'))
                    {
                        time_str(string);
                        fprintf(stderr, "%s envif_init: error '-' as first letter "
                                        "of filename, exiting\n",
                                string);
                        exit(0);
                    }
                    strcpy(tr_sp->envif_filename, argv[arg_cnt]);
                    {
                        SharedMemory::lock shmLock;
                        EV_CURTP->SetAioDefaultFullFilename(argv[arg_cnt]);
                    }
                }
                LoadNewCommand = TRUE;
            }
            else if (strcmp(argv[arg_cnt], "-new") == 0) // new program
            {
                if (LoadNewCommand == TRUE)
                {
                    time_str(string);
                    fprintf(stderr, "%s envif_init: error with -new argument, "
                                    "exiting\n",
                            string);
                    exit(0);
                }
                arg_cnt++;
                if (arg_cnt < argc)
                {
                    SharedMemory::lock shmLock;
                    if ((argv[arg_cnt][0] == '-') || (argv[arg_cnt][0] == '@'))
                    {
                        time_str(string);
                        fprintf(stderr, "%s envif_init: error '-' as first letter "
                                        "of filename, exiting\n",
                                string);
                        exit(0);
                    }
                    EV_CURTP->SetProgName(EV_NS(argv[arg_cnt]));
                    BaseSymbol* obj = TR_FindSymbol(EVO_TestProgData::TestProgDataName,
                                                    EV_TEST_PROG);
                    if (obj)
                        EV_CURTP->SetFirstObjectInEva(*obj);
                }
                strcpy(tr_sp->envif_filename, envifNoTestProg);
                LoadNewCommand = TRUE;
            }                                                // new program
            else if (strcmp(argv[arg_cnt], "-smcplus") == 0) // UTL DIAG SMC+
            {
                if (LoadNewCommand == TRUE)
                {
                    time_str(string);
                    fprintf(stderr, "%s envif_init: error with -smcplus argument, "
                                    "exiting\n",
                            string);
                    exit(0);
                }
                arg_cnt++;
                if (arg_cnt < argc)
                {
                    SharedMemory::lock shmLock;
                    if ((argv[arg_cnt][0] == '-') || (argv[arg_cnt][0] == '@'))
                    {
                        time_str(string);
                        fprintf(stderr, "%s envif_init: error '-' as first letter "
                                        "of filename, exiting\n",
                                string);
                        exit(0);
                    }
                    EV_CURTP->SetProgName(EV_NS(argv[arg_cnt]));
                    BaseSymbol* obj = TR_FindSymbol(EVO_TestProgData::TestProgDataName,
                                                    EV_TEST_PROG);
                    if (obj)
                        EV_CURTP->SetFirstObjectInEva(*obj);
                }
                strcpy(tr_sp->envif_filename, "SystemDiagnostics");
                LoadNewCommand = TRUE;
                runDiagMode    = true;
            } // smcplus program
            else if (strcmp(argv[arg_cnt], "-hardware") == 0)
            { // Unison hardware
                envifHardwareEnvision = TRUE;
            }
            else if (strcmp(argv[arg_cnt], "-restart") == 0)
                envifRestartFlag = TRUE;
            else if (strcmp(argv[arg_cnt], "-forcePinsNull") == 0)
                EV_CURTP->SetForcePinsNull(true);
            else if (strcmp(argv[arg_cnt], "-noBinaries") == 0)
                EV_CURTP->SetLoadWithNoBinaries(true);
            else if (strcmp(argv[arg_cnt], "-oicu") == 0)
                envifFromOicu = true;
            else if (strcmp(argv[arg_cnt], "-nopattern") == 0)
            {
                //skip pattern load, debug info
                EV_CURTP->SetSkipPatternLoad(True);
            }
            else if (strcmp(argv[arg_cnt], "-simulate") == 0)
            { // Unison simulate mode flag
                envifSimulateEnvision = TRUE;
            }
            else if (strcmp(argv[arg_cnt], "-debug") == 0) // debug flag set
            {
                envifDebug = 1;
            }
            else if (strcmp(argv[arg_cnt], "-unison") == 0)
            {
                EV_CURTP->EVXStateNotification(EVX_PROGRAM_UTL, "Unison Model for Load and New Program");
                MTP_Client::SetSessionType(EVX_UNISON_SESSION_TYPE);
                EV_CURTP->setSessionType(EVX_UNISON_SESSION_TYPE);
            }
            else if (strcmp(argv[arg_cnt], "-tpaflag") == 0)
            {
                arg_cnt++;
                if (arg_cnt < argc)
                    if (strcmp(argv[arg_cnt], "load") == 0)
                        beforeLoad[0] = 0;
                    else if (strcmp(argv[arg_cnt], "demand") == 0)
                        beforeLoad[0] = 1;
            }
            else if (strcmp(argv[arg_cnt], "-storedstate") == 0)
            {
                arg_cnt++;
                if (arg_cnt < argc)
                    if (strcmp(argv[arg_cnt], "off") == 0)
                        beforeLoad[1] = 0;
                    else if (strcmp(argv[arg_cnt], "on") == 0)
                        beforeLoad[1] = 1;
            }
            else if (strcmp(argv[arg_cnt], "-paramcheck") == 0)
            {
                arg_cnt++;
                if (arg_cnt < argc)
                    if (strcmp(argv[arg_cnt], "off") == 0)
                        beforeLoad[2] = 0;
                    else if (strcmp(argv[arg_cnt], "tm") == 0)
                        beforeLoad[2] = 1;
                    else if (strcmp(argv[arg_cnt], "ex") == 0)
                        beforeLoad[2] = 2;
                    else if (strcmp(argv[arg_cnt], "on") == 0)
                        beforeLoad[2] = 3;
            }

            else if (strcmp(argv[arg_cnt], "-axis") == 0)
                afterLoad[0] = 1;
            else if (strcmp(argv[arg_cnt], "-capture") == 0)
                afterLoad[2] = 1;
            else if (strcmp(argv[arg_cnt], "-configuration") == 0)
                afterLoad[3] = 1;
            else if (strcmp(argv[arg_cnt], "-package") == 0)
                afterLoad[4] = 1;
            else if (strcmp(argv[arg_cnt], "-expression") == 0)
                afterLoad[5] = 1;
            else if (strcmp(argv[arg_cnt], "-flow") == 0)
                afterLoad[6] = 1;
            else if (strcmp(argv[arg_cnt], "-hardware") == 0)
                afterLoad[7] = 1;
            else if (strcmp(argv[arg_cnt], "-levels") == 0)
                afterLoad[8] = 1;
            else if (strcmp(argv[arg_cnt], "-log") == 0)
                afterLoad[9] = 1;
            else if (strcmp(argv[arg_cnt], "-method") == 0)
                afterLoad[10] = 1;
            else if (strcmp(argv[arg_cnt], "-microflow") == 0)
                afterLoad[11] = 1;
            else if (strcmp(argv[arg_cnt], "-objectmanager") == 0)
                afterLoad[12] = 1;
            else if (strcmp(argv[arg_cnt], "-pattern") == 0)
                afterLoad[13] = 1;
            else if (strcmp(argv[arg_cnt], "-patternsequence") == 0)
                afterLoad[14] = 1;
            else if (strcmp(argv[arg_cnt], "-photo") == 0)
                afterLoad[15] = 1;
            else if (strcmp(argv[arg_cnt], "-plotdata") == 0)
                afterLoad[16] = 1;
            else if (strcmp(argv[arg_cnt], "-plotview") == 0)
                afterLoad[17] = 1;
            else if (strcmp(argv[arg_cnt], "-spec") == 0)
                afterLoad[18] = 1;
            else if (strcmp(argv[arg_cnt], "-c++test") == 0)
                afterLoad[19] = 1;
            else if (strcmp(argv[arg_cnt], "-trigger") == 0)
                afterLoad[20] = 1;
            else if (strcmp(argv[arg_cnt], "-wafermap") == 0)
                afterLoad[21] = 1;
            else if (strcmp(argv[arg_cnt], "-waveform") == 0)
                afterLoad[22] = 1;
            else if (strcmp(argv[arg_cnt], "-waveformcell") == 0)
                afterLoad[23] = 1;
            else if (strcmp(argv[arg_cnt], "-test") == 0)
                afterLoad[26] = 1;
            else if (strcmp(argv[arg_cnt], "-datalog") == 0)
            {
                arg_cnt++;
                if (arg_cnt < argc)
                {
                    if (strcmp(argv[arg_cnt], "off") == 0)
                        afterLoad[24] = 0;
                    else if (strcmp(argv[arg_cnt], "on") == 0)
                        afterLoad[24] = 1;
                    else if (strcmp(argv[arg_cnt], "fail") == 0)
                        afterLoad[24] = 2;
                }
            }
            else if (strcmp(argv[arg_cnt], "-compile") == 0)
                compile_method = TRUE;
            else if (strcmp(argv[arg_cnt], "-NOTTC") == 0)
            {
                //boolean ev_exec_not_tc;
                //ev_exec_not_tc = FALSE;
            }
            else if (strcmp(argv[arg_cnt], "-role") == 0)
            {
                arg_cnt++;
                if (arg_cnt < argc)
                {
                    SharedMemory::lock          shmLock;
                    UDS::UTL_UDSGlobalOptions*  globalOptions  = EV_CURTP->GetUDSGlobalOptions();
                    UDS::UTL_UDSGlobalTaskList* globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
                    if (globalOptions)
                    {
                        UDS::DiagRoles diagrole = UDS::ROLE_UNDEFINED;
                        if (strcmp(argv[arg_cnt], "EngDev") == 0)
                            diagrole = UDS::ENG_DEV;
                        else if (strcmp(argv[arg_cnt], "BoardUser") == 0)
                            diagrole = UDS::BOARD_USER;
                        else if (strcmp(argv[arg_cnt], "ExtSysUser") == 0)
                            diagrole = UDS::EXT_SYS_USER;
                        else if (strcmp(argv[arg_cnt], "SysUser") == 0)
                            diagrole = UDS::SYS_USER;
                        else if (strcmp(argv[arg_cnt], "PMUser") == 0)
                            diagrole = UDS::PM_USER;

                        bool bInternalTesterLicense = true;
                        if (globalTaskList && (diagrole == UDS::ENG_DEV || diagrole == UDS::BOARD_USER))
                            bInternalTesterLicense = globalTaskList->IsInternalTester();

                        if (bInternalTesterLicense)
                            globalOptions->SetUserRole(diagrole);
                        else
                            globalOptions->SetUserRole(UDS::ROLE_UNDEFINED);
                    }
                }
            }
        }
        else if (argv[arg_cnt][0] == '@')
        {
            if (strcmp(argv[arg_cnt], "@tpaflag") == 0)
            {
                arg_cnt++;
                if (arg_cnt < argc)
                    if (strcmp(argv[arg_cnt], "load") == 0)
                        beforeLoad[0] = 0;
                    else if (strcmp(argv[arg_cnt], "demand") == 0)
                        beforeLoad[0] = 1;
            }
            else if (strcmp(argv[arg_cnt], "@storedstate") == 0)
            {
                arg_cnt++;
                if (arg_cnt < argc)
                    if (strcmp(argv[arg_cnt], "off") == 0)
                        beforeLoad[1] = 0;
                    else if (strcmp(argv[arg_cnt], "on") == 0)
                        beforeLoad[1] = 1;
            }
            else if (strcmp(argv[arg_cnt], "@paramcheck") == 0)
            {
                arg_cnt++;
                if (arg_cnt < argc)
                    if (strcmp(argv[arg_cnt], "off") == 0)
                        beforeLoad[2] = 0;
                    else if (strcmp(argv[arg_cnt], "tm") == 0)
                        beforeLoad[2] = 1;
                    else if (strcmp(argv[arg_cnt], "ex") == 0)
                        beforeLoad[2] = 2;
                    else if (strcmp(argv[arg_cnt], "on") == 0)
                        beforeLoad[2] = 3;
            }

            else if (strcmp(argv[arg_cnt], "@axis") == 0)
                afterLoad[0] = 1;
            else if (strcmp(argv[arg_cnt], "@capture") == 0)
                afterLoad[2] = 1;
            else if (strcmp(argv[arg_cnt], "@configuration") == 0)
                afterLoad[3] = 1;
            else if (strcmp(argv[arg_cnt], "@package") == 0)
                afterLoad[4] = 1;
            else if (strcmp(argv[arg_cnt], "@expression") == 0)
                afterLoad[5] = 1;
            else if (strcmp(argv[arg_cnt], "@flow") == 0)
                afterLoad[6] = 1;
            else if (strcmp(argv[arg_cnt], "@hardware") == 0)
                afterLoad[7] = 1;
            else if (strcmp(argv[arg_cnt], "@levels") == 0)
                afterLoad[8] = 1;
            else if (strcmp(argv[arg_cnt], "@log") == 0)
                afterLoad[9] = 1;
            else if (strcmp(argv[arg_cnt], "@method") == 0)
                afterLoad[10] = 1;
            else if (strcmp(argv[arg_cnt], "@microflow") == 0)
                afterLoad[11] = 1;
            else if (strcmp(argv[arg_cnt], "@objectmanager") == 0)
                afterLoad[12] = 1;
            else if (strcmp(argv[arg_cnt], "@pattern") == 0)
                afterLoad[13] = 1;
            else if (strcmp(argv[arg_cnt], "@patternsequence") == 0)
                afterLoad[14] = 1;
            else if (strcmp(argv[arg_cnt], "@photo") == 0)
                afterLoad[15] = 1;
            else if (strcmp(argv[arg_cnt], "@plotdata") == 0)
                afterLoad[16] = 1;
            else if (strcmp(argv[arg_cnt], "@plotview") == 0)
                afterLoad[17] = 1;
            else if (strcmp(argv[arg_cnt], "@spec") == 0)
                afterLoad[18] = 1;
            else if (strcmp(argv[arg_cnt], "@c++test") == 0)
                afterLoad[19] = 1;
            else if (strcmp(argv[arg_cnt], "@trigger") == 0)
                afterLoad[20] = 1;
            else if (strcmp(argv[arg_cnt], "@wafermap") == 0)
                afterLoad[21] = 1;
            else if (strcmp(argv[arg_cnt], "@waveform") == 0)
                afterLoad[22] = 1;
            else if (strcmp(argv[arg_cnt], "@waveformcell") == 0)
                afterLoad[23] = 1;
            else if (strcmp(argv[arg_cnt], "@test") == 0)
                afterLoad[26] = 1;
            else if (strcmp(argv[arg_cnt], "@datalog") == 0)
            {
                arg_cnt++;
                if (arg_cnt < argc)
                    if (strcmp(argv[arg_cnt], "off") == 0)
                        afterLoad[24] = 0;
                    else if (strcmp(argv[arg_cnt], "on") == 0)
                        afterLoad[24] = 1;
                    else if (strcmp(argv[arg_cnt], "fail") == 0)
                        afterLoad[24] = 2;
            }
        } // argv[arg_cnt][0] == '@'
        arg_cnt++;
    } // while( arg_cnt < argc )

    // Check to see if a program name or a new program was given
    if (LoadNewCommand == FALSE)
    {
        time_str(string);
        fprintf(stderr, "%s envifInit:  No program or new given, exiting\n", string);
        exit(0);
    }

    // check if environment variables are set.

    // check if SIMULATE_ENVISION is set
    if (getenv("SIMULATE_ENVISION") != NULL)
    {
        envifSimulateEnvision = TRUE;
    }

    // check if HARDWARE_ENVISION is set
    if (getenv("HARDWARE_ENVISION") != NULL)
    {
        envifHardwareEnvision = TRUE;
    }

    // check if ENVIF_DEBUG is set
    if (getenv("ENVIF_DEBUG") != NULL)
    {
        envifDebug = 1;
    }

    // As of the MIU project, errorTool and binTool are deprecated and no longer supported
    EV_CURTP->SetNoGUI(true);

    // Need to do parsing of local_options.cfg during the initialization of the
    // envif, because the program path has been set here.  The ParseAllControls() is
    // no longer done during the construction's of EV_CURTP due to the requirement
    // of where the program is loaded from.  SPR#123974
    SharedMemory::lock shmLock;
    EV_CURTP->ParseAllControls();
}

/**********************************************************************
***********************************************************************/
void load_calibration_callback ( char *str )  // 5-6-93 VG
{
   Region_Timer rt( "load_calibration_callback", __FILE__, __LINE__, 0 );
    TR_DEBUG1(ENVIF,BIT_1,0,"enter load_calibration_callback(%s)", str );
    SharedMemory::lock shmLock;

    BaseSharedString *cal_name = new(BASE_SHMINFO) BaseSharedString(str);
    EV_Command(EXEC_RESTORE_CALFILE, cal_name);
    TR_DEBUG1(ENVIF,BIT_1,0,"exit  load_calibration_callback(%s)", str );
}
 

 
/**********************************************************************
**********************************************************************/
char * restore_cal_file_name()
{
   return( (char *)NULL );
}




/*************************************************************************
ExecuteOnLoadFlow should execute Pattern Loads and send a message to Ev_exec
to execute OnLoadFlow
**************************************************************************/
void ExecuteOnLoadFlow()
{
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << std::endl;
    Region_Timer rt("ExecuteOnLoadFlow", __FILE__, __LINE__, 0);
    {
        SharedMemory::lock shmLock;
        // If new test program, or if a diag session, or if instancing mode, then do not run OnLoadFlow.
        if ((!strcmp(tr_sp->envif_filename, envifNoTestProg)) || 
            (!strcmp(tr_sp->envif_filename, "SystemDiagnostics")))
        {
            const char* buffer = EV_CURTP->GetProgName();
            EV_CURTP->EVXStateNotification(EVX_PROGRAM_LOADED, buffer);
            return;
        }
    }
    {
        // Skipping the OnLoad flow for now, set a flag that says we are ready
        // to execute it.
        // TODO: Remove this after the corresponding code is gone from miuserver
        if (tr_sp->skipOnLoadFlow)
        {
            SharedMemory::lock shmLock;
            EV_CURTP->EVXStateNotification(EVX_PROGRAM_LOAD_CONT, "100; Ready to execute OnLoad flow");
            stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "Ready to execute OnLoad flow" << std::endl;
            ProgramSessionImpl::SetReadyForOnLoadFlow();
            // return;
        }
    }
    // Synchronize instances before OnLoad flow
    if (tr_sp->isInstanced()) {
        {
            SharedMemory::lock shmLock;
            EV_CURTP->EVXStateNotification(EVX_PROGRAM_LOAD_CONT, "100; Align before OnLoad flow");
        }
        stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "Alignment point before OnLoad flow" << std::endl;
        UTL::UTL_INSTANCE::SetTimeout(600); // make sure the timeout is long enough for all instances to reach this point
        UTL::UTL_INSTANCE::Align("UTL_SyncPointBeforeOnLoadFlow");
        UTL::UTL_INSTANCE::SetTimeout(3);    // reset the timeout to the default value
    }
    {
        if (tr_sp->load_mode_flag == EVx_LOAD_STOP)
        { // load was not successfull
            const char* buffer(nullptr);
            {
                SharedMemory::lock shmLock;
                buffer = EV_CURTP->GetProgName();
            }
            if (buffer == NULL)
                buffer = "";

            tr_error_handler(CONTINUE, ENVIF, TR, "PROGRAM_LOAD_NOGOOD", 0,
                             __FILE__, __LINE__);
            {
                SharedMemory::lock shmLock;
                EV_CURTP->EVXStateNotification(EVX_PROGRAM_LOADED, buffer);
            }
            return;
        }
    }
    char loadContString[PATH_MAX];
    sprintf(loadContString, "%d; OnLoadFlow begin execution", EVX_LOAD_CONT_DONE);
    EV_CURTP->EVXStateNotification(EVX_PROGRAM_LOAD_CONT, loadContString);
    EV_Command(EXEC_PROGRAM_LOAD);
}


/**************************************************************************
TellClientsLoadDone tells nicif that program load is compelete.
**************************************************************************/
void TellClientsLoadDone(NICIF_CLIENT * nc)
{
   Region_Timer rt( "TellClientsLoadDone", __FILE__, __LINE__, 0 );

  // tell nicif that the program is loaded
  STS sts;
  TEXT string[20] = "";
  time_str(string);
  sts.clear();
  nc->set_program_load_status(EVX_LOAD_SUCCEEDED,"No Feedback from load", sts);
  if (!sts.ok())
    {
      time_str(string);
      fprintf(stderr,"%s Error TellClientsLoadDone set_program_load_status: %s\n",string,sts.msg());
    }

}



/*************************************************************************
GetOpModeFromNicif gets operation mode fromm op_panel from the nicif
*************************************************************************/
EVX_OPERATION_MODE GetOpModeFromNicif(NICIF_CLIENT * nc)
{
   Region_Timer rt( "GetOpModeFromNicif", __FILE__, __LINE__, 0 );
  STS sts;
  EVX_OPERATION_MODE op_mode = EVX_ENGINEERING_MODE;
  TEXT string[20] = "";
  time_str(string);
  nc->get_operation_mode(op_mode, sts);
  EV_CURTP->setUserMode(op_mode);
  time_str(string);
  if (!sts.ok())
    {
      time_str(string);
      fprintf(stderr,"%s Error getOpModeFromNicif: %s\n",string,sts.msg());
    }
  return op_mode;
}
//------------------------------------------------------------------------------
// perform command line arguments that should be done after loading program
void commandLineAfterLoad()
{  // tool_name
   Region_Timer rt( "commandLineAfterLoad", __FILE__, __LINE__, 0 );
   if( afterLoad[0] == 1 ) spawnGUITool( EVX_axis );
//    if( afterLoad[1] == 1 ) spawnGUITool( EVX_bin );
   if( afterLoad[2] == 1 ) spawnGUITool( EVX_wf_capture );
   if( afterLoad[3] == 1 ) spawnGUITool( EVX_config );
   if( afterLoad[4] == 1 ) spawnGUITool( EVX_device );
   if( afterLoad[5] == 1 ) spawnGUITool( EVX_expr );
   if( afterLoad[6] == 1 ) spawnGUITool( EVX_flow );
   if( afterLoad[7] == 1 ) spawnGUITool( EVX_hardware );
   if( afterLoad[8] == 1 ) spawnGUITool( EVX_levels );
   if( afterLoad[9] == 1 ) spawnGUITool( EVX_log );
   if( afterLoad[10] == 1 ) spawnGUITool( EVX_method );
   if( afterLoad[11] == 1 ) spawnGUITool( EVX_microflow  );
   if( afterLoad[12] == 1 ) spawnGUITool( EVX_objectmanager );
   if( afterLoad[13] == 1 ) spawnGUITool( EVX_pattern );
   if( afterLoad[14] == 1 ) spawnGUITool( EVX_pseq );
//   if( afterLoad[15] == 1 ) spawnTool( "photoTool" );         //Remove photoTool, LTXun17147
   if( afterLoad[16] == 1 ) spawnGUITool( EVX_plot_data );
   if( afterLoad[17] == 1 ) spawnGUITool( EVX_plot_view2d );
   if( afterLoad[18] == 1 ) spawnGUITool( EVX_spec );
   if( afterLoad[19] == 1 ) spawnGUITool( EVX_test );
   if( afterLoad[20] == 1 ) spawnGUITool( EVX_trigger );
   if( afterLoad[21] == 1 ) spawnGUITool( EVX_wafer );
   if( afterLoad[22] == 1 ) spawnGUITool( EVX_waveform );
   if( afterLoad[23] == 1 ) spawnGUITool( EVX_wfcell );
   if( afterLoad[26] == 1 ) spawnGUITool( EVX_etest );

   // datalog
   if( afterLoad[24] == 0 ) EAL_set_datalog( EVX_FilterOff );
   else if( afterLoad[24] == 1 ) EAL_set_datalog( EVX_FilterOn );
   else if( afterLoad[24] == 2 ) EAL_set_datalog( EVX_FilterFail );
}


/***************************************************************************
create_tester_tcid get's a tcid for the tester from nicif
***************************************************************************/
void create_tester_tcid()
{
  Region_Timer rt( "create_tester_tcid", __FILE__, __LINE__, 0 );

  STS sts;
  TEXT string[20] = "";

  nicif_client->get_tester_tcid(tr_sp->tester_tcid, sts);
  if(!sts.ok())
    fprintf(stderr, "ERROR create_tester_tcid get_tester_tcid: %s\n", sts.msg());
  tr_sp->sim_tcid        = tr_sp->tester_tcid;
  tr_sp->tpa_hw_sem_key  = SHMEM_BASE(tr_sp->tester_tcid)+TPA_SEM_KEY_OFFSET;
  tr_sp->tpa_sim_sem_key = tr_sp->tpa_hw_sem_key;
  tr_sp->tcif_sem_key    = SHMEM_BASE(tr_sp->tester_tcid)+TCIF_SEM_KEY_OFFSET;
  time_str(string);
}


/************************************************************
envifInitErrLogFile checks to see if errlog.txt exists and
that it's size is less than the maximum allowed.  If it 
doesn't exist then it creates it.  If it does exist then
it checks to make sure the size is less than allowed.  If the
size is greater than allowed then it moves the file to
errlog.txt.bak.
***********************************************************/
void envifInitErrLogFile()
{
  char filename[FILENAME_MAX];
  boolean createFile = FALSE;
  const int MAX_FILE_SIZE = 10000000;
  struct stat buf;

  snprintf(filename, FILENAME_MAX, "%s/testers/%s/log/errlog.txt", EV_NS(getenv("LTXHOME")), EV_NS(tr_sp->tester_name));

  int orig_mask = umask(0);  //open mask so file can be opened to the world.

  if(access(filename, W_OK) == 0) { // file is writable
    //check size of file
    stat(filename, &buf);
    if((int)buf.st_size > MAX_FILE_SIZE) { // file to big so move to .bak
      char bakfile[FILENAME_MAX];
      //      char cmdbuf[2*FILENAME_MAX];
      snprintf(bakfile, FILENAME_MAX, "%s/testers/%s/log/errlog.txt.bak", EV_NS(getenv("LTXHOME")), EV_NS(tr_sp->tester_name));
      rename(filename, bakfile);
      chmod(bakfile, 00666);
      remove(filename);
      createFile = TRUE;
    }
  }
  else // file doesn't exist so create it
    createFile = TRUE;

  if(createFile == TRUE) {
    int fileptr = -1;
    if((fileptr = open(filename, O_RDWR | O_CREAT, 0666)) == -1) {
      perror(filename);
      fprintf(stderr, "Error errlog.txt open failed\n");
    }
    if(fileptr != -1)
      close(fileptr);
  }

   umask(orig_mask); // restore the old mask
}


/***********************************************************************************
envifInitErrorLog sets up the errlog.txt file if needed.  It's done here instead 
of in errorTool because envif can find out if another session is running.  If another
session is running then we don't want to change the file on the other session.
The next time the tester is started the we'll check if the file exists and the
size of the file.
************************************************************************************/
void envifInitErrorLog()
{
  //Initialize errlog.txt file
  envifInitErrLogFile();
}

/***********************************************************************************
LoadAdditionalExtInterfaces will check if ExtInterface.uno exists in the user_data 
directory of the tester and if so it will load the contents of that file.
This will only occur if we are in production mode.
************************************************************************************/
void LoadAdditionalExtInterfaces()
{
    if (nicif_client == NULL) return;
    EVX_OPERATION_MODE op_mode = GetOpModeFromNicif(nicif_client);
    if ((op_mode == EVX_PRODUCTION_MODE) || (envifFromOicu == true))
    {
	std::string file_name ("/opt/ltx/testers/");
	file_name.append(tr_sp->tester_name);
	file_name.append("/user_data/");
	file_name.append(ExtInterfaceFile);
	std::vector<std::string> fileLocationsVector;
	fileLocationsVector.push_back(file_name);
	std::string site_data_file ("/opt/ltx/site/");
	site_data_file.append(ExtInterfaceFile);
	fileLocationsVector.push_back(site_data_file);
	std::ifstream fileStream;
	bool found = false;
	// check both the tester and site directories
	// silently exit if an empty file is encountered
	for (std::vector<std::string>::iterator locIter = fileLocationsVector.begin(); !found && (locIter != fileLocationsVector.end()); ++locIter)
	{
	    if (access(locIter->c_str(), F_OK) == 0)
	    {
		fileStream.open(locIter->c_str());
		if (!fileStream.good())
		    return;
		fileStream.seekg(0, fileStream.end);
		size_t len = fileStream.tellg();
		if (!len)
		    return;

		// find __ActiveExtInterface
		// wrap in __TestProg
		// don't wrap anything else
		// write to tmp file
		fileStream.seekg(0, fileStream.beg);
		char robotBuffer[len + 1];
		fileStream.read(robotBuffer, len);
		fileStream.close();
		robotBuffer[len] = '\0';
		std::string robotFileString(robotBuffer);
		size_t positionActiveRobot = robotFileString.find("__ActiveExtInterface");
		// now we will come up with a unique temp file name
		std::string tempFileName = uniqueTempFilename("__ExternalInterface");
		const char *constTempFileName = tempFileName.c_str();

		std::ofstream tempFile(constTempFileName);
		if (!tempFile.good())
			return;
		tempFile << testProgWrapper(positionActiveRobot, robotFileString, true);
		tempFile.close();
		char cmd_args[PATH_MAX];
		memset(cmd_args,0,PATH_MAX);
		sprintf(cmd_args, "-o %s -ignoreDupeError -overlayTestProg", constTempFileName);
		envif_load_tp(cmd_args, 0, 0, 0); // autocompile=0, auto_bins=0, extref=0

		// Print the the file was loaded
		ProgramControl *program = EV_CURTP->GetProgramControlPtr();
		if (program) {
		    TestheadConnection *testHead = program->getTestheadConnection();
		    if(testHead) {
			testHead->writeln(STDERR, "Loaded: %s\n", locIter->c_str());
		    }
		}
		found = true;
		if (access(constTempFileName, W_OK))
			return;
		unlink(constTempFileName);
		}
	}
	}
}

static void *startUtlrtSubThread(void *)
{
	int argc;
	for (argc = 0; utlrtArgs[argc]; ++argc)
		;

	utlrt_main(argc, utlrtArgs);	// Check return value ??

	return 0;
}



static bool abortLoadNoLicense = false;

LICENSE_FAILURE_HANDLER([](std::exception& ex) {
    abortLoadNoLicense = true;
    stgcore::Licensing::DisplayGUIError(ex);
    stgcore::CommUtils::TraceLog::error("licensing") << ex.what() << std::endl;
});

/************************************************************************************
envifFinishInit sets up communication with nicif and then spawns children and loads 
a test program
*************************************************************************************/
void envifFinishInit()
{
   Region_Timer rt( "envifFinishInit", __FILE__, __LINE__, 0 );
  stgcore::CommUtils::TraceLog::info(__FUNCTION__) << std::endl;
  int iconic = 1;  // pass to spawnTool for tool to start iconic
  TEXT string[20] = "";

  // setup socket to talk with nicif
  time_str(string);
  SOCK_IPC * nic_sock = getNicifSocket();
  if (nic_sock == NULL) {
    time_str(string);
    fprintf(stderr, "%s ERROR: initEnvif nic_sock = NULL.  Exiting...\n",string);
    exit(0);
  }
     
  // setup  to talk with nicif
  time_str(string);
  nicif_client =  setupNicifClient(nic_sock);
  if(nicif_client == NULL) {
    time_str(string);
    fprintf(stderr, "%s ERROR: initEnvif nicif_client = NULL.  Exiting...\n",string);
    exit(0);
  }

  // This registers the nicif server in utlmon to receive expression changed notifications
  // from the TestProgData object.
  {
    SharedMemory::lock shmLock;
    BaseSymbol* obj = TR_FindSymbol(EVO_TestProgData::TestProgDataName, EV_TEST_PROG);
    if (obj)
        obj->RegisterSocket(DEV_NICIF);
  }

  //Initialize errlog.txt file
  envifInitErrorLog();

  //create tester tcid.  This is used for tester processes such as
  //tpa_server (simulator) and tcif semaphore.
  create_tester_tcid();

  // If we failed to get the license earlier (See 'LTXC::Licensing::DisplayError' above)
  // Abort the load and exit with an error.
  if (abortLoadNoLicense)
  {
    EV_CURTP->EVXStateNotification(EVX_PROGRAM_LOAD_FAILED,"license not found");
    exit(1);
  }

  {
      //removed tcif semaphore - only one head support

      //Tell nicif that envif is here for this head
      InformNicif(nicif_client);

      //Get from nicif the display clients that want to talk with this envif
      GetClientsFromNicif(nicif_client);

      //Get operation mode from nicif
      led_op_mode = GetOpModeFromNicif(nicif_client);

      char loadContString[PATH_MAX];

      /***********************************************************************************/
      /*  Decide here whether to have evtc spawn exec threads, or to start utlrt         */
      /***********************************************************************************/
      // static char utlrtPath[MAX_PNAME];
      // static char *utlrtArgs[MAXARGS];
      // static int  utlrtArgCount;
      // static int  utlrtPid;

          int result, size, loop, tcid, prog_no;
          char* arg_ptr;
          int start_status;
          int command = NICMOND_GET_UTLRT_ARGS;
          STS sts;

          SOCK_IPC nicClient(tr_sp->tester_name, eNicmond, sts);

          if (!sts.ok())
              {
              time_str(string);
              fprintf(stderr, "%s envifInit: FAILED to get nicmond client\n",string);
              }
          
          time_str(string);
          
          if (write(nicClient.sid(), &command, sizeof(command)) != sizeof(command))
              {
              time_str(string);
              fprintf(stderr, "%s envifInit: FAILED to send nicmond command: %d\n",string, command);
              }

          result = nicClient.read_ready(sts);
          if (!sts.ok() || result != 1)
              {
              time_str(string);
              fprintf(stderr, "%s envifInit: FAILED to get nicmond command status: %d\n",string, result);
              }
 
          if ((read(nicClient.sid(), &result, sizeof(result)) != sizeof(result)) || (result != 1))
              {
              time_str(string);
              fprintf(stderr, "%s envifInit: FAILED to get nicmond return result: %d\n",string, result);
              }

          // set diag mode if Unison-UDS is present in the file header
          // Skip this step if this is a "new" program, or if it's an SMC+
          // diag session.  In either case, there is no .una file to read.
          if ((strcmp(tr_sp->envif_filename, envifNoTestProg)) &&
              (strcmp(tr_sp->envif_filename, "SystemDiagnostics"))) {
              FILE *file = fopen(tr_sp->envif_filename, "r");
              if (file) {
                   char buf[64];
                   if (fgets(buf, 64, file) && strstr(buf, "Unison-UDS"))
                      EV_CURTP->SetDiagProg(UDSHeadlinePresent);
                   fclose(file);
              }
          }
	  if (runDiagMode == true) { // Set diag mode if envif started up that way.
	      EV_CURTP->SetDiagProg(UDSHeadlinePresent);
	  }

      sprintf(loadContString, "%d; Unison execution start up A", EVX_EVEXEC_START);

          // Get the utlrt path
          read(nicClient.sid(), &size, sizeof(size));
          read(nicClient.sid(), utlrtPath, size);
          utlrtPath[size+1] = '\0';

          // Get the arg count
          read(nicClient.sid(), &utlrtArgCount, sizeof(utlrtArgCount));

          for (loop = 0; loop < utlrtArgCount; loop++)
              {
              read(nicClient.sid(), &size, sizeof(size));
              utlrtArgs[loop] = new char[size + 1];
              
              read(nicClient.sid(), utlrtArgs[loop], size);
              utlrtArgs[loop][size] = '\0';
              }
          loop = utlrtArgCount;
          utlrtArgs[loop] = new char[8];  // space for -tcid
          sprintf(utlrtArgs[loop], "-tcid");
          loop++;
          utlrtArgs[loop] = new char[4];  // space for number
          sprintf(utlrtArgs[loop], "%d", tr_sp->tcid );
          loop++;

          utlrtArgs[loop] = new char[12];  // space for -progno
          sprintf(utlrtArgs[loop], "-progno");
          loop++;
          utlrtArgs[loop] = new char[4];  // space for number
          sprintf(utlrtArgs[loop], "%d", EV_CURTP->GetProgNumber() );
          loop++;

          // added this so utlrt can initialize this info in TpraDetails
          const char *progPath = NULL;
          { 
            SharedMemory::lock shmLock;

            progPath = EV_CURTP->GetAioDefaultFullFilename();
          }
          if (progPath!= NULL) {
            utlrtArgs[loop] = new char[6];  // space for -prog
            sprintf(utlrtArgs[loop], "-prog");
            loop++;
            utlrtArgs[loop] = new char[strlen(progPath) + 1];
            sprintf(utlrtArgs[loop], "%s", progPath);
            loop++;
          }

          pthread_t utlrt_tid;
          stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "startUtlrtSubThread" << std::endl;
          pthread_create(&utlrt_tid, 0, startUtlrtSubThread, 0);

          if (envif_start_evtc_exec() == FALSE) exit (0); //Threads will start automatically
	  
	  // start utlrt and then wait for it be ready before this process continues.
      stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "wait for utlrt" << std::endl;
	  waitForUTLRT();
      stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "wait for utlrt done" << std::endl;
      
      if (!runDiagMode)
      {
          // get robot interfaces from faproc
        EV_CURTP->EVXStateNotification(EVX_PROGRAM_LOAD_CONT, "40; Getting external equipment list");
          envifGetRobots();
      }
      // else faproc doesn't run when SMC+ is running, so there are no robots
  
      // Load the given test program
      stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "before load program" << std::endl;
      bool newProg = !envifLoadProgram(nicif_client);
      stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "after load program" << std::endl;

      // Load robots from the ExternalInterface.uno file in addition to what came in from the test program.
      LoadAdditionalExtInterfaces();

      overLoadDatalogs();
      commandLineAfterLoad(); // perform command line arguments after load
  
      if (newProg)
      {
#if (DEBUG)
         printf( ".......... send command to load default dll because of NEW program\n" );
#endif
         sleep( 6 );
      }

      // Execute OnLoadFlow
      ExecuteOnLoadFlow();

      // start smc+
      if (runDiagMode == true)
      {
	  spawnGUITool( EVX_smcplus );

        // Spawn developer in dataviewer mode
        spawnGUITool(EVX_dataviewer);
      }

      // tell nicif program load completed
      stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "TellClientsLoadDone" << std::endl;
      TellClientsLoadDone(nicif_client);
  }
  
  //delete the envifLockFilePtr so the other head can continue
  envifCloseLockFilePtr();
  
  time_str(string);
}



void overLoadDatalogs()
{
    if (nicif_client == NULL) return;
    EVX_OPERATION_MODE op_mode = GetOpModeFromNicif(nicif_client);
    if ((op_mode != EVX_PRODUCTION_MODE) && (envifFromOicu != true))
        return;
    std::vector<std::string> pathsToSearch;
    // need to check for existence in /opt/ltx/testers/{TESTER_NAME}/user_data/
    // -------or--------
    // /opt/ltx/site
    // -------or--------
    // test program directory
    // for __DatalogSetup.uno
    std::string pathToTestProgDatalog;
    {
        SharedMemory::lock shmLock;
        pathToTestProgDatalog = EV_CURTP->GetAioDefaultPath();
    }
    pathToTestProgDatalog += "/__DatalogSetup.uno";

    pathsToSearch.push_back(pathToTestProgDatalog);

    std::string pathToLocalDataLog("/opt/ltx/testers/");

    pathToLocalDataLog += std::string(tr_sp->tester_name) += std::string("/user_data/__DatalogSetup.uno");
    pathsToSearch.push_back(pathToLocalDataLog);

    std::string pathToSiteDatalog("/opt/ltx/site/__DatalogSetup.uno");
    pathsToSearch.push_back(pathToSiteDatalog);

    std::ifstream datalogFile;
    bool found = false;
    size_t len = 0;
    char *fileName = 0;
    for (std::vector<std::string>::iterator locationIter = pathsToSearch.begin(); !found && (locationIter != pathsToSearch.end()); ++locationIter)
    {
        // does the user have a LocalDatalog file?
        // if not, do nothing, like normal
        fileName = const_cast<char *>(locationIter->c_str());
        if (access(fileName, F_OK))
        {
            fileName = 0;
            continue;
        }
        datalogFile.open(const_cast<const char *>(fileName));
        if (!datalogFile.good())
        {
            datalogFile.close();
            break;
        }
        datalogFile.seekg(0, datalogFile.end);
        len = datalogFile.tellg();
        if (!len) // the datalog overlay file is empty, do nothing silently
            return;
        found = true;
    }
    datalogFile.seekg(0, datalogFile.beg);

    ProgramControl *program = EV_CURTP->GetProgramControlPtr();
    if (!program)
        return;
    TestheadConnection *testHead = program->getTestheadConnection();
    if (found == false)
    {
        if (fileName)
            testHead->writeln(STDERR, "Failed to load: %s\n", fileName);
        return;
    }
    char datalogBuffer[len + 1];
    datalogFile.read(datalogBuffer, len);
    datalogFile.close();
    datalogBuffer[len] = '\0';

    std::string datalogString(datalogBuffer);
    // check for "__DatalogObject" OR "__IOStreamList"
    std::string datalogObjectString("__DatalogObject");
    std::string ioStreamListString("__IOStreamList");
    std::string collectTestSummaryInfoString("__CollectTestSummaryInfo");
    std::string functionalFailsString("__FunctionalFails");
    size_t positionDatalogObject = datalogString.find(datalogObjectString);
    size_t positionIOStreamList = datalogString.find(ioStreamListString);
    // now check for "__CollectTestSummaryInfo" OR "__FunctionalFails"
    size_t positionFunctionalFail = datalogString.find(functionalFailsString);
    size_t positionCollectTestSummary = datalogString.find(collectTestSummaryInfoString);
    size_t position = ((positionDatalogObject > positionIOStreamList) && (positionIOStreamList != std::string::npos)) ? positionIOStreamList : positionDatalogObject;
    position = ((positionCollectTestSummary > position) && (position != std::string::npos)) ? position : positionCollectTestSummary;
    position = ((positionFunctionalFail > position) && (position != std::string::npos)) ? position : positionFunctionalFail;
    if (position == std::string::npos)
    {
        testHead->writeln(STDERR, "Invalid DatalogSetup file: %s\n", fileName);
        return;
    }

    // now we will come up with a unique temp file name
    std::string tempFileName = uniqueTempFilename("__DatalogSetup");
    const char *constTempFileName = tempFileName.c_str();

    std::ofstream tempFile(constTempFileName);
    if (!tempFile.good())
        return;

    tempFile << testProgWrapper(position, datalogString, false);
    tempFile.close();

    // if that file exists, delete all datalog objects
    // iterate through all datalog objects
    // if it exists delete it
    // warning :: don't delete datalog at row 9

    STS sts;
    size_t numDatalogs = EAL_get_num_datalogs(sts);
    size_t index = 0;
    for ( ; index < numDatalogs; ++index)
    {
        std::string dLogName(EAL_get_datalog_string(index, 1, 1, sts));
        if (dLogName.length() == 0)
        {
            dLogName = EAL_get_datalog_string(index, 2, 1, sts);
            if (dLogName.length() == 0)
                continue;
        }
        
        EAL_set_datalog_string(index, 2, "", sts);
        EAL_set_datalog_string(index, 1, "", sts);
        EAL_set_datalog_string(index, 0, "", sts);
        EAL_set_sample_freq_for_dlog(index, "", sts);
        EAL_set_testid_filter(index, "", sts);
        EAL_set_dlg_file_frequency(index, "", sts);
        EAL_set_dlg_file_destination(index, "", sts);
        
    }

/*
    // now we need to delete all clients as well
    long unsigned int ALL_DLOGS = DLUSER9 | DLUSER8 | DLUSER7 | DLUSER6 | DLUSER5 | DLUSER4 | DLUSER3 | DLUSER2 | DLUSER1 | DLUSER0;
    
    int numClients = testHead->getNumClients();
    int numFoundClients = 0;
    index = 0;
    char clientNameBuffer[MAX_CLIENT_NAME]; // 511 at the moment
    char pathNameBuffer[MAX_PNAME]; // 1025 at the moment
    EV_IO_TYPE ioType;
    EV_IO_FLUSH flushType;
    long unsigned int currentClientStreamList = 0;
    long curPID = 0;
    while (numFoundClients < numClients)
    {
        currentClientStreamList = 0;
        memset(clientNameBuffer, 0, MAX_CLIENT_NAME);
        testHead->getClient(index, clientNameBuffer, &ioType, &flushType, &currentClientStreamList, pathNameBuffer, &curPID);
        
        if (clientNameBuffer)
        {
            ++numFoundClients;
            currentClientStreamList &= ALL_DLOGS;
            if (currentClientStreamList != 0)
                testHead->deleteStreams(clientNameBuffer, ioType, currentClientStreamList);
        }
        ++index;
    }
*/
    char cmd_args[PATH_MAX];
    memset(cmd_args,0,PATH_MAX);
    sprintf(cmd_args, "-o %s -overlayTestProg", constTempFileName);
    envif_load_tp(cmd_args, 0, 0, 0); // autocompile=0, auto_bins=0, extref=0
    testHead->writeln(STDERR, "Loaded: %s\n", fileName);
    if (access(constTempFileName, W_OK))
        return;
    unlink(constTempFileName);
}
