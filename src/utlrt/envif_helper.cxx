/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1998. All rights reserved.

	envif_helper.cxx

	envif - enVision interface to/from the tester processes for
	enVision++.  This program spawns the other enVision processes and
	tools.

	Created: Jim Panopulos  March 19, 1998

	Purpose: This file has the code that came from enVision and is used in enVision++
	for the envif process.  Most of it came from ev_central.

	Example:

	Performance:

	Bugs:	None known.

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:
           07-23-98  rst  Exit the envif when user hits "ABORT" button in the
                          ObjectProcessor.
           05-02-00  yux  Pass -eng flag to ObjectProcessor if in Enginneering               

 ***************************************************************************/

//#include <c_varieties.h>
//#include <sys/time.h>
//#include <stropts.h>
#include "utlrt.h"
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <sys/param.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <strings.h>
#include <errno.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <signal.h>
#include <TestProg.hxx>
#include <Device.hxx>
#include <GhostExec.hxx>
#include <wnid.hxx>
#include <central_msg.hxx>
#include <StdCache.hxx>
#include <filestuff.h>
//#include <cmrpc.hxx>
#include <mtplib/mtp_client.hxx>    
#include <mtplib/nicif_client.hxx>
#include <mtplib/enVaccessLib_Client.hxx>
#include <Profiler/Region_Timer.hxx>
#include <Profiler/ProfilerSetup.hxx>
#include <object_load.hxx>
#include "include/util.h"
#include "include/enVaccessLib.hxx"

#define EV_CONFIG_LB_NAME "ev_config_loadboard"

//
/******************************************************************************
Global Variables
******************************************************************************/

/*******************************************************************************
*******************************************************************************/
extern boolean envifWindowDisplay;      // from envif_init.cxx
extern boolean envifStopServerFlag;     // from envif.cxx
extern NICIF_CLIENT *nicif_client;      // Defined in envif_init.cxx
extern EVX_OPERATION_MODE led_op_mode;  // from envif_init.cxx
extern struct timeval timeout;          // from envif.cxx
extern boolean envifHandleChildExit;    // from envif_signals.cxx
/********************************************************************************
********************************************************************************/

extern int16 command_id;              // command number of the received command



// following routines are in ev_central_com.cxx
void central_do_delete(EV_MsgHeader *);
void central_do_quit();
void central_do_mid(EV_MsgHeader *, char *);
void central_do_ot();
void central_do_tp(EV_MsgHeader *, char *);
void central_do_start(EV_MsgHeader *, char *);
void central_do_foreman_quit(EV_MsgHeader *);
void process_window_notify(EV_MsgHeader *, char *);
void UpdateSelSites (const ev_PackedSiteInfo &);


// external funcitons
void envifDoHandleChildExit();	// from envif_signals.cxx
void WaitForObjectProcessorDone();

EXTERN_FUNCTION( int getrusage, (int, struct rusage *));
extern double ev_GetTime();
bool envif_instanceExecutionPending=false;
boolean envif_test_start_pending=0;
boolean envif_retest_start_pending=0;

/*****************************************************************
          communication definitions
 ****************************************************************/
EXTERN_FUNCTION ( int remove,(const char *filename) );
EXTERN_FUNCTION (int getdtablesize,(void));

// TOTAL_FD_NEEDED = total connections from enVision processes 
#define TOTAL_FD_NEEDED   50          
int pollfds[TOTAL_FD_NEEDED];
int central_fd;
char autoload_eva[PATH_MAX];         // file to autoload on command line

/*   EXTERNAL VARIABLES  */

#define EVA_FILE_ID_STRING "enVision"
static EV_StdCacheHeader *evC_local_cache = NULL;
void central_cleanup(int,int code = 0,sigcontext *scp=0, char *addr=0);


/********************************************************************
********************************************************************/
struct last_hard_reset_ty
{
    int progno;    // which tp did last hard reset
    int time;      // when tp did last hard reset
};

// last_hard_reset remembers which tp did most recent hard reset.
// If a reset command was received within 5 seconds of the last
// hard reset, this reset command will be flushed out.
// This is to prevent an impatient user who pushes the reset button
// too many times.

static last_hard_reset_ty last_hard_reset = {-1,0};



/********************************************************************
********************************************************************/
class evC_SimCoords {
private:
    int Counter;
    int NumCoords;
    boolean DoStart;
    boolean DoEnd;
    int XCoords[4096];
    int YCoords[4096];
public:
    evC_SimCoords ();
    ~evC_SimCoords ();
 
    boolean StartOfWafer () const;
    boolean EndOfWafer () const;
    void SetNextCoord ();
 
    void Resync (boolean);
};
 
evC_SimCoords SimCoords;

evC_SimCoords::
evC_SimCoords () : Counter (0), NumCoords (0), DoStart (FALSE), DoEnd (FALSE)
{
    memset (XCoords, char (0), sizeof (XCoords));
    memset (YCoords, char (0), sizeof (YCoords));
}
 
evC_SimCoords::
~evC_SimCoords ()
{
    NumCoords = 0;
}
 
boolean evC_SimCoords::
StartOfWafer () const
{
    if (DoStart) {
        ((evC_SimCoords *) this) -> DoStart = FALSE;
        return TRUE;
    }
    return FALSE;
} 

boolean evC_SimCoords::
EndOfWafer () const
{
    if (DoEnd) {
        ((evC_SimCoords *) this) -> DoEnd = FALSE;
        ((evC_SimCoords *) this) -> DoStart = TRUE;
        return TRUE;
    }
    return FALSE;
}

void evC_SimCoords::
SetNextCoord ()
{
    if (NumCoords > 0) {
        ev_SiteInfo &SelectedSites = EV_CURTP -> GetOverallSelectedSites ();
        ev_SiteIterator Iter (SelectedSites);
        for (int site = Iter.Start (); Iter.Done () == FALSE; site = Iter.Next (
)) {
            if (Counter < NumCoords)
                EV_CURTP -> SetWaferCoords (XCoords[Counter], YCoords[Counter], site);
            else
                EV_CURTP -> SetWaferCoords (ev_NoWaferCoord, ev_NoWaferCoord, site);

            Counter++;
        }
        if (Counter >= NumCoords) {
            Counter = 0;
            DoEnd = TRUE;
        }
    }
}

#define EVc_MAX_LENGTH          1024
#define EVc_SIM_FILE_NAME       "enVisionCoords.def"
#define EVc_AC_DELIMITERS       "\t ,(\n\\"

void evC_SimCoords::
Resync (boolean ResetOnly)
{
    TEXT string[20] = "";
    NumCoords = 0;
    DoStart = DoEnd = FALSE;
    if ((tr_sp->mode != EV_TestModeHW) && (ResetOnly == FALSE)) {
        char buff[EVc_MAX_LENGTH];
        const char *path = EV_CURTP -> GetAioDefaultPath ();
        if (path != NULL)
            sprintf (buff, "%s/%s", EV_NS(path), EV_NS(EVc_SIM_FILE_NAME));
        else
            sprintf (buff, "%s", EV_NS(EVc_SIM_FILE_NAME));
        FILE *fp = fopen (buff, "r");
        char* l;
        if (fp != NULL) {
            while (fgets (buff, EVc_MAX_LENGTH, fp) != NULL) {
                char *tok = strtok_r (buff, EVc_AC_DELIMITERS, &l);
                if ((tok != NULL) && (tok[0] != '#')) {
                    int XC = atoi (tok);
                    if ((tok = strtok_r (NULL, EVc_AC_DELIMITERS, &l)) != NULL) {
                        YCoords[NumCoords] = atoi (tok);
                        XCoords[NumCoords++] = XC;
                    }
                }
            }
            fclose (fp);
        }
    }
}


void UpdateSimulateCoords (boolean ResetOnly)
{
  SimCoords.Resync (ResetOnly);
}



/********************************************************************
********************************************************************/
int check_tp_file(char *filename)
{
   Region_Timer rt( "check_tp_file", __FILE__, __LINE__, 0 );

    int rval = EV_TP_FAIL;

    if (filename != NULL) {
        FILE *tmp = fopen (filename, "r");   // test file access capability 
        if (tmp != NULL) {

            char buf[sizeof (EVA_FILE_ID_STRING)];

            memset (buf, (char)0, sizeof (buf));
            fread (buf, sizeof (char), sizeof (buf), tmp);
            fclose (tmp);
            if (strncmp (buf, EVA_FILE_ID_STRING, sizeof (buf) - 1) == 0) {
                rval = EV_TP_SUCCESS;
            }
            else
            {
                int current_cell =0;
                evC_local_cache = new EV_StdCacheHeader ();
                if (evC_local_cache -> LoadHeader (filename)) {
                    if (evC_local_cache -> GetCacheType () == evC_TestProgram)
                        rval = EV_TP_CACHE;
                }
            }

            // the check for enVision Ascii file and TP Cache has been done. 
            // If there are no matches, check for
            // BRIDGE files i.e. files with filename suffixes. 
            if (rval == EV_TP_FAIL ) {      // no matches yet
              const char *f_name = file_part(filename);
              int file_len = strlen(f_name);
              int ii;
              for (ii = 0; (ii < file_len) && (f_name[ii] != '.'); ii++); 
              if ((ii < file_len) && (f_name[ii+1] != 0))
                // a suffix actually exist 
                rval = EV_TP_BRIDGE;
            }
        }
    }

    return(rval);
}

//------------------------------------------------------------------------------
void RunObjectProcessor( const char* the_argv, int the_autocompile = 0, int auto_bins = 0, int extref = 0 )
{
   Region_Timer rt( "spawn_ObjectProcessor", __FILE__, __LINE__, 0 );

   TEXT str_buffer[20] = "";

   ObjectProcess::set_EAL_addClient_ptr(EAL_addClient);
   ObjectProcess::set_EAL_spawn_tool_ptr(EAL_spawn_tool);

   const char* ObjProc  = ObjectProcessProcessName_Args( the_autocompile, auto_bins, extref );

   char args[2048] = "";
   strcpy(args, the_argv);
   strcat(args, " ");
   strcat(args, ObjProc);

   if( ProfilerControl::isArgumentEnabled() )
   {
	   strcat(args, " ");
	   strcat(args, ProfilerControl::ArgumentName);

      if( ProfilerControl::argumentFileGiven() )
	   {
		   strcat(args, " ");
		   strcat(args, ProfilerControl::argumentFilename());
	   }
   }

   //pass operation mode to ObjectProcessor
   if (led_op_mode != EVX_PRODUCTION_MODE)
       strcat(args, " -eng");

   //??ObjectProcessorLauncher(args);
   ExecObjectProcessor(args);
} // RunObjectProcessor */

/********************************************************************
    ev_load(command_arg) : command_arg is a command line argument to the
        process ObjectProcessor
 ********************************************************************/
boolean ev_load (char *command_arg, int autocompile = 0, int auto_bins = 0, int extref = 0 )
{
  char prog_name[200] = "";
  TEXT str_buffer[20] = "";
  STS sts;  
  Region_Timer rt( "ev_load", __FILE__, __LINE__, 0 );

  RunObjectProcessor(( const char* )command_arg,
                                         autocompile, auto_bins, extref );

  SetBlockNotify(FALSE);	// reset the window notify block flag

  // Set the program info in nicif
  // get the test program name from TestProg object
  // diana, 9/10/04, spr 91693 - add semaphore to ensure that all the segments are mapped
  {
    SharedMemory::lock shmLock;
    sprintf(prog_name, "%s", EV_NS(EV_CURTP->GetProgName()));
  }
  time_str(str_buffer);
  sts.clear();
  nicif_client->set_program_name(EV_NS(prog_name), sts);
  if (!sts.ok())
      {
      time_str(str_buffer);
      fprintf(stderr,"%s Error envifLoadProgram set_program_name: %s\n",str_buffer,sts.msg());
      }

  return TRUE;
}

/********************************************************************/
void envifLoadSearchPaths()
{
  Region_Timer rt("envifLoadSearchPaths", __FILE__, __LINE__, 0);

  // load .un.so and .unl files in search paths
  RunObjectProcessor("-lsp");
  WaitForObjectProcessorDone();

 SetBlockNotify(FALSE);       // reset the window notify block flag
  
  // check load_flag to determine if load is successfull or not
  if (tr_sp->load_mode_flag == EVx_LOAD_ABORT) {
      TEXT buf[20] = "";
      time_str(buf);
      fprintf(stderr, "%s Exiting envif because user hits \"ABORT\" button"
              " in the ObjectProcessor\n", buf);
      exit(0);
  }
}


/********************************************************************
    load_tp(data) : data contains the first_time flag and filename
 ********************************************************************/
void envif_load_tp(char *m_data, int autocompile, int auto_bins, int extref )
{
 double inittime = 0; // used to hold the start time for loading 
						 // cache programs.
 int checkfile = 0;
 int current_tp = 0;
 char *data = m_data;
 int msg_key = 0;
 int msgid	 = 0;
 TEXT str_buffer[20] = "";
 {
   SharedMemory::lock shmLock;
   Region_Timer rt( "envif_load_tp", __FILE__, __LINE__, 0 );
   time_str(str_buffer);

   if (data == NULL ||  strlen(data) < 4) {
       return;
   }

   // 1. Check test program state, can only load a test program when
   //    current test program is in ready state

   if ( EV_CURTP->GetState() != EV_TP_READY) {
       tr_error_handler(CONTINUE,EV_CENTRAL,TR,"BAD_TP_STATE",0,
                              __FILE__,__LINE__);
       return;
   }

   msg_key	  = EV_CURTP->msg_key;
   msgid	  = EV_CURTP->msgid;
   EV_CURTP->setObjectAccessInitDone( false );
   if (data[1] == 'g'|| data[1] == 'o')  {
      // -g option don't neet to deal with test program object and
      // Ev_exec
      EV_CURTP->NotifyState(EV_TP_LOADING);
      memset(tr_sp->central_buf,(char)0,PATH_MAX);  // save filename to ot for display
      strcpy(tr_sp->central_buf,data+3); // first three characters are flags
      ev_load(data, autocompile, auto_bins, extref );
   }
   else
   {
   // Set the test program path and directory
   EV_CURTP->SetDir(data+3);
   checkfile = check_tp_file(data+3); 
   current_tp = EV_CURTP->GetProgNumber();

   boolean OldZipperCacheState = boolean (EV_CURTP -> TestChangeFlags (
                EVG_USE_ZIPPER_CACHE) != 0);

   // 3. Notify everybody LOADING, in this state, tools should not
   //    try to do anything with Ev_exec or shared memory

   EV_CURTP->NotifyState(EV_TP_LOADING);
   
   memset(tr_sp->central_buf,(char)0,PATH_MAX);  // save filename to ot for display
   strcpy(tr_sp->central_buf,data+3); // first three characters are flags
   ControlNotify(EV_LOAD_TP);
   // Send foreman the filename

   // 5. Cache tp specific tasks

   if ( checkfile == EV_TP_CACHE) {
       int num = EV_NumOfTestProgs();
       time_str(str_buffer);
       for (int ii = 0; ii < num; ii++)
       {
	   inittime = EV_CURTP ->GetTPCacheLoadTime ();
	   EV_Command(EXEC_DELETE_TPO); // tell Ghost The test program 
                                          // object is being deleted
	   sleep(1);
	   int jj = 0;
	   for ( jj = 0; jj < 120; jj++) {  // max wait for 2 minutes
			// wait for child to die
	       if (kill(EV_CURTP->ghost_pid,0) != -1) sleep(1);  
	       else break;
	   }
	   EV_CURTP->KillChildPid();
	   for ( jj = 0; jj < 120; jj++) {  // max wait for 2 minutes
	       if (EV_CURTP->CheckChildren() == TRUE) sleep(1);  
	       else break;
	   }
       }
   }
   else
   {
       SharedMemory::lock shmLock;
       EV_CURTP->InitTestProgLoadTime();
   }

   if (OldZipperCacheState)
        EV_CURTP -> SetChangeFlags (EVG_USE_ZIPPER_CACHE);
   else
       EV_CURTP -> ResetChangeFlags (EVG_USE_ZIPPER_CACHE);

   // 6. Load a test program
   ev_load(data, autocompile, auto_bins, extref );
   }
 }
    //??WaitForLoadProcessorDone();//SPR-159995

   {
	   SharedMemory::lock shmLock;

	   //check load_flag to determine if load is successfull or not
	   if(tr_sp->load_mode_flag == EVx_LOAD_ABORT)
	   {
		   time_str(str_buffer);
		   fprintf( stderr, "%s Exiting envif because user hits \"ABORT\" button"
               " in the ObjectProcessor\n", str_buffer);
		   exit( 0 );
	   }

	   if (data[1] == 'g'|| data[1] == 'o')
	   {
		   EV_CURTP->NotifyState(EV_TP_READY);  
		   EV_CURTP->setObjectAccessInitDone( true );
	   }
	   else
	   {
       tr_sp->reset_flag = EVs_RUN_MODE;
       if ( checkfile == EV_TP_CACHE ) { // File type is evc.
          {
              SharedMemory::lock shmLock;
              shmem_struct::BumpghostPid();
              EV_CURTP -> ClearChildPid();
          }
          EV_CURTP->msg_key = msg_key;
          EV_CURTP->msgid = msgid;

          //not sure exactly what the load tp cache is for, but this will be replaced with restart EvTC
          //execution thread
          //envif_spawn_ghost();
          EV_CURTP ->SetTPCacheLoadTime (inittime);
      }
      {
           SharedMemory::lock shmLock;
           // all cache or first load  need to register 
           //EV_CURTP->Register(my_sender_id,(unsigned long)tr_sp->central_port);
           EV_CURTP->NotifyState(EV_TP_READY);
           EV_CURTP->CalculateTestProgLoadTime();
           // OperatorTool needs p2 parameter for switching to this program.
           int tpno = EV_CURTP->GetProgNumber();
           ControlNotify(EV_END_LOAD_TP,tpno,TRUE,0);
           if (current_tp != tpno && checkfile != EV_TP_CACHE) {
               EV_CURTP->NotifyState(EV_TP_READY);  // It was EV_TP_LOADING
           }
	   UpdateSimulateCoords (FALSE);
           EV_CURTP->setObjectAccessInitDone( true );
		  }
	   }
   }
}



/*********************************************************************
notifyClientsSaveProgram notifies clients that a save has occured.
*********************************************************************/
void notifyClientsSaveProgram(NICIF_CLIENT *nc)
{
   Region_Timer rt( "notifyClientsSaveProgram", __FILE__, __LINE__, 0 );
  STS sts;
  TEXT str_buffer[20] = "";
 
  if (nc == NULL) {
    time_str(str_buffer);
    fprintf(stderr, "%s notifyClientsSaveProgram: nic client = NULL.  Cannot talk with nicif\n", str_buffer);
  }
  else {
    // set program path
    time_str(str_buffer);
    sts.clear();
    nc->set_program_path(EV_NS(tr_sp->envif_filename), sts);
    if (!sts.ok())
      {
      time_str(str_buffer);
      fprintf(stderr, "%s Error notifyClientsSaveProgram set_program_path: %s\n",str_buffer,sts.msg());
      }
  }
    time_str(str_buffer);
    EV_CURTP->EVXStateNotification(EVX_PROGRAM_SAVED,EV_NS(tr_sp->envif_filename));

}

  


/********************************************************************
    save_tp(data) : data is a command line to ObjectProcessor
 ********************************************************************/
void envif_save_tp( char *data)
{        
  Region_Timer rt( "envif_save_tp", __FILE__, __LINE__, 0 );
  TEXT str_buffer[20] = "";
  time_str(str_buffer);

  // data should be "-s filename", "-p objfilename" ,"-p 3 obj1 obj2 0bj3"
  // "-t filename" or "-s"
  if (data == NULL || strlen(data) < 4) return;
 
  // 1. set and notify the saving notify
  ControlNotify(EV_SAVE_TP);
  EV_TESTPROGSTATE old_state = EV_CURTP->GetState();
  EV_CURTP->NotifyState(EV_TP_SAVING);

  time_str(str_buffer);

  RunObjectProcessor(( const char* )data );
  WaitForObjectProcessorDone();

  time_str(str_buffer);
   
  // 3. set and notify the old state
  {
    SharedMemory::lock shmLock;
    
    tr_sp->reset_flag = EVs_RUN_MODE;
    EV_CURTP->changed = FALSE;
    if (data[1] != 'p')
      EV_CURTP->SetDir(data+3);
    EV_CURTP->NotifyState(old_state);

    time_str(str_buffer);
  
    ControlNotify(EV_END_SAVE_TP,0,0,0);
  
    //store the new filename in tr_sp
    if ((data != NULL) && (strlen(data) > 3))
      strcpy(tr_sp->envif_filename, data+3);
  }

  //Notify clients that the program was saved
  notifyClientsSaveProgram(nicif_client);
   
  time_str(str_buffer);
} // envif_save_tp


std::optional<std::string_view> envif_do_test( EV_MsgHeader header, bool instanceExecution, evo_flow_entry_point epoint)
{
    Region_Timer rt("envif_do_test", __FILE__, __LINE__, 0);

    // 1. switch
    int cur_progno = header.progno;
    if (cur_progno == -1)
        return "Invalid program number";

    // 2. check state
    EV_TESTPROGSTATE state = EV_CURTP->GetState();
    if (state == EV_TP_RESET || state == EV_TP_LOADING)
    {
        return "Program is not ready to execute";
    }
    //
    // 3/25/04 RJN: Following was added to fix problem where Prober index time is less than DLOG time
    // and test start command from EIM is essentially thrown on the floor resulting in
    // the tester being hung and every process waiting in it's idle loop.
    // We set timeout so select statement will timeout and call loop_condition. In there, we will
    // test for the Ev_exec state and if it is EV_TP_READY, disable the timeout and call EAL_test
    // which will result in this code being called again.
    //
    else if (state == EV_TP_RUNNING)
    {
        MTP_Server_ServerLoop* top_loop = MTP_Server_ServerLoop::Get_MTP_Server();
        if (top_loop != NULL)
        {
            // Modified for new Process Model, MTP Server was redesigned.
            // MTP_Server_SetTimeout(0, 10000); //Set timeout to 10ms
            timeout.tv_sec  = 0;
            timeout.tv_usec = 10000;
            top_loop->Set_Timeout(&timeout);
        }
        envif_test_start_pending = 1;
        envif_instanceExecutionPending = instanceExecution;
        return "Program is already running";
    }

    SharedMemory::lock shmLock;

    // 2.5 check to see if we're Breakpointing
    // LTXsj22477 breakpoints in enVision++ not working correctly. 8-13-98 VG
    if ((EV_CURTP->GetState() == EV_TP_BREAK) && EV_CURTP->GetExecNestLevel() > 1)
    {
        EV_Command(EXEC_CONTINUE, BaseSharedObjectPtr::SHMNULL(), 0, 0, 0, (instanceExecution)?1:0);
        return std::nullopt;
    }


    if (EV_CURTP->GetDoTestFilter() == 1)
    {
        return "Program is already running";
    } // end if ...
    // 3. check loadboard
    Loadboard* lb = (Loadboard*)EV_CURTP->GetActiveLoadboard();
    if (lb == nullptr) return "Invalid active loadboard";

    if (strcmp(lb->GetName(), EV_CONFIG_LB_NAME) == 0)
    {
        tr_error_handler(CONTINUE, OPERATOR_TOOL, TR, "CONFIGLB", 0, __FILE__,
                         __LINE__);
        return "Invalid active loadboard";
    }

    // 3.5 LTXun00311 Implement Profiler automode
    if (EV_CURTP->get_profiler_mode() == 1) // do automode startup action
    {
        if (EV_CURTP->get_profiler_status() == (int)PROFILER_IDLE        // profiler is idle or
            || EV_CURTP->get_profiler_status() == (int)PROFILER_DAMAGED) // hard reset
        {
            ProfilerSetup::toReset();
            ProfilerSetup::toEnable(EV_CURTP->get_profiler_tctpa());
        }
    }

    // 4. check flow and send command
    if (SimCoords.StartOfWafer())
        EV_Command(EXEC_START_OF_WAFER, BaseSharedObjectPtr::SHMNULL(), 0, 0, 0, (instanceExecution)?1:0);
    SimCoords.SetNextCoord();


    BaseSymbol* flow = EV_CURTP->GetActiveFlow();
    if (flow == NULL) // 1-26-95 VG
    {
        flow = EV_CURTP->GetActiveNewFlow(); // try to extract a NewFlow, if there
    }                                        // isnt one there, were no worse off

    bool ran = false;
    if ((flow != NULL) && ((EV_CURTP->GetState() == EV_TP_READY) || (EV_CURTP->GetState() == EV_TP_BREAK)))
    {
        EV_CURTP->SetRunMode(EV_TP_TEST); // set test or retest flag

        STS sts;
        if (nicif_client)
            nicif_client->set_program_running(YES, sts);

        EV_CURTP->EVXStateNotification(EVX_PROGRAM_START, "Program Start of Test");

        EV_CURTP->SetDoTestFilter(1);

        if (epoint != EVOF_NOT_ENTRY_POINT)
        {
            // Execute Test Flow Entrypoint:
            // This command is in the same format as an EXEC_OBJECT command, only
            // it includes the extra entrypoint parameter.
            EV_Command(EXEC_TEST_FLOW_ENTRYPOINT, BaseSharedObjectPtr::SHMNULL(), 0, 0, epoint, (instanceExecution)?1:0);
        }
        else
        {
            // Issue a test command
            EV_Command(EXEC_OBJECT, *flow, 0, 0, 0, (instanceExecution)?1:0);
        }
        ran = true;
    }

    if (SimCoords.EndOfWafer())
        EV_Command(EXEC_END_OF_WAFER, BaseSharedObjectPtr::SHMNULL(), 0, 0, 0, (instanceExecution)?1:0);

    if (ran)
        return std::nullopt;
    return "Program is not ready to execute";

}//envif_do_test




void envif_do_retest( EV_MsgHeader header, bool instanceExecution)
{
   Region_Timer rt( "envif_do_retest", __FILE__, __LINE__, 0 );

    // 1. switch
    int cur_progno = header.progno;
    if (cur_progno == -1) return;

    // 2. check state
    EV_TESTPROGSTATE state = EV_CURTP->GetState();
    if (state == EV_TP_RESET || state == EV_TP_LOADING) {
        return;
    }

    SharedMemory::lock shmLock;
    // 3. check loadboard
    Loadboard *lb =(Loadboard *) EV_CURTP->GetActiveLoadboard();
    if (lb != NULL)  {
       if (strcmp(lb->GetName(),EV_CONFIG_LB_NAME) == 0)  {
           tr_error_handler(CONTINUE,OPERATOR_TOOL,TR,"CONFIGLB",0,__FILE__,
                            __LINE__);
           return;
       }
    }
    else  {
        return;
    }

    // 4. check flow and send command
    BaseSymbol *flow = EV_CURTP->GetActiveFlow();
    if ( flow == NULL ) // 1-26-95 VG
    { 
       flow = EV_CURTP->GetActiveNewFlow (); // try to extract a NewFlow, if there
    }                                        // isnt one there, were no worse off

    if ((flow != NULL) && ((EV_CURTP->GetState() == EV_TP_READY) ||
       (EV_CURTP->GetState() == EV_TP_BREAK))) {
        EV_CURTP->SetRunMode(EV_TP_RETEST);   // set test or retest flag

        STS sts;
        if (nicif_client)
            nicif_client->set_program_running(YES,sts);
 
        EV_CURTP->EVXStateNotification(EVX_PROGRAM_START,"Program Restart of Test");

        EV_Command(EXEC_OBJECT,*flow,0,0,0,(instanceExecution)?1:0);// issue test command
    }
    else if(EV_CURTP->GetState() == EV_TP_RUNNING){

        MTP_Server_ServerLoop *top_loop = MTP_Server_ServerLoop::Get_MTP_Server();
        if(top_loop != NULL)
          {
            // Modified for new Process Model, MTP Server was redesigned.
            //MTP_Server_SetTimeout(0, 10000); //Set timeout to 10ms
            timeout.tv_sec = 0;
            timeout.tv_usec = 10000;
            top_loop->Set_Timeout(&timeout);
          }

        envif_instanceExecutionPending = instanceExecution;
        envif_retest_start_pending=1;
        return;
    }


}



// Reset enVision. There are two different kinds of
// reset in enVision: Hard and Soft. A soft reset simply
// sets a flag (tr_sp->reset_flag=EVs_SOFT_RESET) 
void envif_do_reset(EV_MsgHeader /*header*/)
    {
    //note: in the new process model, envif does not have control about if
    //really do a reset, it only pass the command to the evtc main thread,
    //it's upto evtc to decide if it really needs a reset.

    //check reset flag first and do nothing if it's already set to be EVs_SOFT_RESET
    if (tr_sp->reset_flag == EVs_SOFT_RESET)
        {
        printf("A reset is already in progress, discard this reset request!\n");
        }
    else
        {
        EV_MsgToEvTCMain(EXEC_RESET); //send reset request to evtc main thread
        }

    
    }

/*********************************************************
EV_ServerLoopCondition is registered to be called if a select timeout
occurs in the idle loop.
*********************************************************/
int EV_ServerLoopCondition(int return_status)
{
    STS sts;

    // If any process directed quit signals were received, exit the server loop
    if (UtlrtSignals::receivedSignal() == SIGINT ||
        UtlrtSignals::receivedSignal() == SIGHUP ||
        UtlrtSignals::receivedSignal() == SIGQUIT ||
        UtlrtSignals::receivedSignal() == SIGABRT ||
        UtlrtSignals::receivedSignal() == SIGTERM)
        return 1;

    if (envifHandleChildExit == TRUE)
    {
        envifDoHandleChildExit();
    }
    if (envif_test_start_pending)
    {
        EV_TESTPROGSTATE state = EV_CURTP->GetState();
        if (state == EV_TP_READY)
        {
            envif_test_start_pending = 0;
            EAL_test(envif_instanceExecutionPending);
        }
    }
    if (envif_retest_start_pending)
    {
        EV_TESTPROGSTATE state = EV_CURTP->GetState();
        if (state == EV_TP_READY)
        {
            envif_retest_start_pending = 0;
            EAL_retest(envif_instanceExecutionPending, sts);
        }
    }


    return return_status;
}



