//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// ProgramControlSingle.cxx  --  
// 
// History:
// Date       Name   Comments
// ---------- ----   ----------------------------------------------------------
// 2007-07-27  M.Holman SPR:108357 Fixed writeln which was not formatting data.
// 2002-08-02 daj    LTXun22497 - Modified load() to check to see if the
//                   programName is an absolute path, and if not, call
//                   full_path_mount() to get an absolute path.  Removed
//                   an unused variable that was prompting a compile warning.
// 2002-05-07 daj    LTXun20865 - Overloaded waitForNotification() with a
//                   drain_sockets flag, so that during a load with the
//                   EVXA::WAIT flag, we can listen to all of the state
//                   notification sockets and flush any other ones while
//                   waiting for the load to complete.
//
// 02-04-25  ming  ALIGNMENT project: Removed MODEV related stuff.
// 01-10-16  ming  LTXun17353: addClient() changed to handle default dataviewer differently.
// 00-12-15  stp   Added get/set SampleFreqForStream() function
//                 Added get/setTestIdForStream()
//                 Added get/setDatalogFileFreq()  
// 00-01-04  bji   Added findDlogIndex/findDlogMethod methods
// 00-10-12  bji   Added addDlogClient method for direct dlog/IO connections
// 00-07-21  bji   Added translate_expr_string as part of the STDF Improvements
// 00-04-06  alam  Added support for object_name in startTool()
// 00-03-03  jhj   LTXun07690: Moved setting of tester_mode to tester startup.
// 99-11-16  stp   Added missing parameter sts in EAL_delClient() call. 
// 99-10-18  yux   Rename chechProgramChanged() to isEnvisionProgramChanged()
//                 for Envision and add isCadenceProgramChanged() for Cadence.
// 99-09-15  jhj   LTXun04604: Added Enhanced Test Tool.
// 99-08-10  yux   in all the functions which take "char *rval" as a temporary
//                 var, delete it before return the static HString to prevent MLK
// 99-05-04  alam  Added EIM_PROC API
// 99-04-27  alam  Added readln()/writeln() methods for I/O to streams
// 98-11-11  alam  Added the fault check APIs
// 09/25/98  JT    add another parameter for propagating all unrecognized
//                 command line arguments to envif when load or newProgram
// 12/04/98  RT    add autocompile in the overlay
// 11/18/02  avi   added VerifyPattern APIs.	
// 2006-07-04 msh  SPR:109291 - Fixed ProgramControlSingle::GetLoadedPatterns(): was
//                 using delete where it should have been delete [] and went one
//                 past the end of an array.
// 2007-03-16 JT   Modify startEnvif to check /opt/ltx/config/SessionConfig file
//                 whether which model, cadence or unison, to create for new
//                 program, and to check when loading whether the program is
//                 cadence or unison.  Then add either -cadence or -unison, for
//                 cadence test program or for unison test program respectively,
//                 to the command line argument to envif.  Envif supposed to
//                 send out a state notification after parsing the command line.
// 
// 2010-05-14 tasatrya 
//                 SPR129113. Add functionality to EVXA needed to support OIC in Unison 1.0.
//
//////////////////////////////////////////////////////////////////////

#include "ProgramControlSingle.hxx"

#include <pwd.h>
#include <sys/param.h>
#include <sys/wait.h>
#include <stdarg.h>
#include <sys/stat.h>

#include "include/calendar.hxx"
#include "include/cmds.h"

#ifdef UNUSED_CADENCE
#include "mtplib/led_client.hxx"
#endif // UNUSED_CADENCE
#include "mtplib/mtp_client.hxx"

#include "EVXAInternalStatusSingle.hxx"
#include "ConnectionImplSingle.hxx"
#include "mtplib/eim_proc_client.hxx"
#include "StateNotificationSingle.hxx"
#include "../evxa/ProgramControl.hxx"

#define NUM_OF_EQUIPMENT    2


template<class... Args>
inline void log_event(Args&& ...args) {}

/* External functions */
void evxInitEnvironment(const char * testerName, char *envString = NULL);
EVXAStatus appendLdLibraryPathSingle(); // defined in EVXA.cxx
EVXAStatus appendPathSingle(); // defined in EVXA.cxx

extern pid_t utlrt_pid;


// Create a structure to hold a data id coming from state notifications to be 
// used by ProgramControlSingle functions.
struct wd {
  int data_id;
} ProgramControlSingleWaitData;

/*
//The constructor and destructor of the structure ProgramControlBinInfoStructSingle to get the bin information to the client

ProgramControlBinInfoStructSingle::ProgramControlBinInfoStructSingle(): d_no_bin_objs(0),d_bin_name(0),d_bin_count(0),d_hwbin(0),d_swbin(0),d_bin_type(0)
{
    //constructor 
}

ProgramControlBinInfoStructSingle::~ProgramControlBinInfoStructSingle()
{
    if(d_bin_name)
    {
        for (int i = 0; i < d_no_bin_objs; i++)
            if (d_bin_name[i])
                delete [] d_bin_name[i]; // free all bin names first
           
	delete []d_bin_name;  // now free the array
	d_bin_name = NULL;
    }	
    if(d_bin_count)
    {
	delete []d_bin_count;
	d_bin_count=0;
    }
    if(d_hwbin)
    {
	delete []d_hwbin;
	d_hwbin=0;
    }
    if(d_swbin)
    {
	delete []d_swbin;
	d_swbin=0;
    }
    if(d_bin_type)
    {
        for (int i = 0; i < d_no_bin_objs; i++)
            if (d_bin_type[i])
                delete [] d_bin_type[i]; // free array elements first
        
	delete []d_bin_type; // free the array
	d_bin_type=NULL;
    }
}
*/

class InternalStateNotificationSingle : public StateNotificationSingle
{
private:
    int d_programStateChanged;
    EVX_PROGRAM_STATE d_state;
    int d_programRunDone;
    EVXA_ULONG d_exit_code;

public:
    InternalStateNotificationSingle(const TestheadConnectionSingle &cxn)
        : StateNotificationSingle(cxn),
          d_programStateChanged(0),
          d_state(MAX_EVX_PROGRAM_STATE),
          d_programRunDone(0),
	  d_exit_code(0)
        {
        }

    ~InternalStateNotificationSingle()
        {
        }
    
    void programChange(const EVX_PROGRAM_STATE state, const char *text_msg)
        {
        d_state = state;
	
	// some states now have data in the string that needs to be stripped out.
	switch (state)
	  {
	  case EVX_PROGRAM_WAIT_DATA:
	    if (text_msg != NULL)
	      ProgramControlSingleWaitData.data_id = atoi (text_msg);
	    break;
#ifdef UNUSED_CADENCE
             case EVX_PROGRAM_CAD:
                MTP_Client::SetSessionType( EVX_CADENCE_SESSION_TYPE );
                break;
#endif // UNUSED_CADENCE
             case EVX_PROGRAM_UTL:
                MTP_Client::SetSessionType( EVX_UNISON_SESSION_TYPE );
                break;
             case EVX_PROGRAM_NONE:
             case EVX_PROGRAM_UNLOADED:
             case EVX_ENVISION_UNLOADED:
                MTP_Client::SetSessionType( EVX_NO_SESSION_TYPE );
                break;

	  default:
	    break;
	  };
        }

    void programRunDone(const int, int site[], int dnum[], int sw_bin[],
			int hw_bin[], int pass[], EVXA_ULONG dsp_status)
        {
        d_programRunDone = 1;
	d_exit_code = 0;

	// Reclaim any unused memory for the virtual calls.
	if (site)
	    delete [] site;
	if (dnum)
	    delete [] dnum;
	if (sw_bin)
	    delete [] sw_bin;
	if (hw_bin)
	    delete [] hw_bin;
	if (pass)
	    delete [] pass;
        //yux: dereference
        site = dnum = sw_bin = hw_bin = pass = NULL;

	d_exit_code = dsp_status;
	
        }

    EVXA_ULONG getExitCode()
        {
        return ( d_exit_code );
	}

    void resetProgramRunDone()
        {
        d_programRunDone = 0;
        }

    int gotState(EVX_PROGRAM_STATE state)
        {
        return (state == d_state);
        }

    int runDone()
        {
        return (d_programRunDone);
        }
};


enum ENVIF_MODE {
    NEW,
    LOAD
};

class ProgramControlSingle_i
{
public:
    ProgramControlSingle_i(const TestheadConnectionSingle& cxn);
    ~ProgramControlSingle_i();

    EVXAStatus initEnvifEnv();
    EVXAStatus setLoadTimeUserData();
    /**
     * EVXAStatus ProgramControlSingle_i::startEnvif(ENVIF_MODE envifMode, DISPLAY_MODE displayMode, char** arguments, const char *programName)
     * If this is a .vti file, run -nodisplay.
     *
     * if (strstr(programName, ".vti") == (programName+strlen(programName)-4)) 
     *
     *
     * @param envifMode
     * @param displayMode
     * @param arguments     list of unrecognized command line from
     *                      optool that needs to propagate to envif
     * @param programName
     * 
     * @return EVXAStatus  the status from trying to fork and exec
     *         the envif process. Envif should be located at
     *         $LTXHOME/sun4/customer/bin/envif.
     */   
    EVXAStatus startEnvif(ENVIF_MODE envifMode,
                          DISPLAY_MODE displayMode,
                          const char **arguments = 0,            // JT 09/25/98
                          const char *programName = 0,
                          EVX_SESSION_TYPE sessionType = EVX_NO_SESSION_TYPE);

    EVXAStatus getEnvifCommandLine(ENVIF_MODE& envifMode,
                          DISPLAY_MODE& displayMode,
                          const char **&arguments,
                          const char* programName,
                          EVX_SESSION_TYPE& sessionType,
                          char* path1, const char** argv);
    EVXAStatus abortLoad();

      bool isSessionNewUnison(); // according to SessionConfig file
      void readSessionConfigFile();
      EVX_SESSION_TYPE  getSessionNew();

    const char *envHeadString();

    void openNotification();
    void closeNotification()
        {
        if (d_stateNotification)
            {
            delete d_stateNotification;
            d_stateNotification = 0;
            }
        }
    EVXAStatus waitForNotification(EVX_PROGRAM_STATE *states = 0, int waitTime = 0);
    EVXAStatus waitForNotificationAllSockets(EVX_PROGRAM_STATE *states);
    EVXAStatus waitForOneNotification(EVX_PROGRAM_STATE state, int waitTime = 0)
        {
        EVX_PROGRAM_STATE states[] = { state, MAX_EVX_PROGRAM_STATE };
        return waitForNotification (states, waitTime);
        }
    
    EVXAStatus getStatus() const;
    const char *getStatusBuffer() const;
    EVXAStatus clearStatus();

    NICIF_CLIENT *nicif() { return (d_cxn->d_impl->nicif()); }
    EAL_CLIENT *eal() { return (d_cxn->d_impl->eal()); }
    EIM_PROC_CLIENT *eimproc() { return (d_eimproc); }
#ifdef UNUSED_CADENCE
    LED_CLIENT *led() { return (d_led); }
#endif // UNUSED_CADENCE
    STS &sts() { return (d_status->sts()); }

    EVX_TESTER_MODE get_tester_mode (void)
    {
        static EVX_TESTER_MODE mode = INVALID_TESTER_MODE;
        nicif()->get_tester_mode (mode, sts());
        return mode;
    }

    int isTester() { return (get_tester_mode() == EVX_HW_MODE); }

#ifdef UNUSED_CADENCE
    int isCadenceProgramChanged();
#endif // UNUSED_CADENCE
    
    TestheadConnectionSingle *d_cxn;
    long d_windowId;
    EVXAInternalStatusSingle *d_status;
    EIM_PROC_CLIENT *d_eimproc;
#ifdef UNUSED_CADENCE
    SOCK_IPC *ledServer;
    LED_CLIENT *d_led;
#endif // UNUSED_CADENCE
    
    HString d_userInfo;
    HString d_programName;
    HString d_programPath;
    HString d_userName;
    HString d_userId;
    HString d_startTime;
    HString d_display;

    HString d_expression;
    HString d_comments;
    HString d_lotInfo;
    HString d_performance;
    HString d_profilerName;
    HString d_profilerPath;

    InternalStateNotificationSingle *d_stateNotification;

    EVXA_ULONG d_exit_code;
    
    char **d_eimMethodNames;
    int d_numEimMethodNames;

    int *d_selectedSites;
    int *d_loadedSites;
    int *d_selectedSitesM;
    int *d_loadedSitesM;

    OpVarStruct *d_opVarList;
    
    HString d_envHead;

    static int s_loadTimeout;
    static int s_unloadTimeout;
    static const char *s_evx_tool_names[];

    HString d_logStringData;
    char **d_loaded_patterns;
    int d_num_loaded_patterns; 

    EVX_SESSION_TYPE my_sessionNew;    // 0 for Cadence, 1 for Unison, 2 for both
    EVX_SESSION_TYPE my_sessionDefault;// 0 for Cadence, 1 for Unison

	// for compatability with OIC in Unison 1.0
    const char *m_EquipObjName;
    const char *m_eqipment_list[NUM_OF_EQUIPMENT];
};

int ProgramControlSingle_i::s_loadTimeout = 600;
int ProgramControlSingle_i::s_unloadTimeout = 600;

// enVision++ tool names.  This array is provided as a convenience to allow
// clients to display informational messages when tools are launched, etc.
// This array should be kept in synch with the EVX_Tool enum type
// definition in EVX_Types.hxx.
const char *ProgramControlSingle_i::s_evx_tool_names[] = {
    "axisTool",
    "binTool",
    "configurationTool",
    "dataviewer",
    "packageTool",
    "errorTool",
    "expressionTool",
    "flowTool",
    "hardwareTool",
    "levelsTool",
    "logTool",
    "methodTool",
    "MicroFlowTool",
    "objectManagerTool",
    "operatorTool",
    "patternTool",
    "patternEditTool",
    "photoTool",
    "plotDataTool",
    "plotViewTool",
    "patternSequenceTool",
    "specTool",
    "C++TestTool",
    "triggerTool",
    "varyTool",
    "waveformCaptureTool",
    "wafermapTool",
    "waveformTool",
    "waveformCellTool",
    "pinStateTool",
    "marginTool",
    "expressionContextTool",
    "breakTool",
    "memoryTool",
    "bitmapTool",
    "TestTool",
    "reserved",
    "patternDebugTool", // 74288 5-30-03 VG
    "graphicalDebugTool", // 107227 6-17-06 VG
    "patternSetupTool", // 112108 01-16-07 MEM
    "TestTool",           // 118619, 127124_
    "spareTool10",
    "led",
    "local_editor",
    "last_tool"
};
    
//-h- ProgramControlSingle_i::ProgramControlSingle_i(const TestheadConnection& cxn)
// 
//       cxn - The TestheadConnection object to copy from.
//
//
ProgramControlSingle_i::ProgramControlSingle_i(const TestheadConnectionSingle& cxn)
    : d_cxn(new TestheadConnectionSingle(cxn)),
      d_windowId(0),
      d_status(d_cxn->d_impl->status()),
#ifdef UNUSED_CADENCE
      ledServer(0),
      d_led(0),
#endif // UNUSED_CADENCE
      d_stateNotification(0),
      d_eimMethodNames(0),
      d_numEimMethodNames(0),
      d_selectedSites(0),
      d_loadedSites(0),
      d_selectedSitesM(0),
      d_loadedSitesM(0),
      d_opVarList(0),
      d_loaded_patterns(NULL),
      d_num_loaded_patterns(0),
      my_sessionNew( EVX_NO_SESSION_TYPE ),
      my_sessionDefault( EVX_NO_SESSION_TYPE )
    {
      // Try to initialize EIM_Proc connection
      // If this fails the API's will try to 
      // initialize as well.
      STS sts;
      d_eimproc = new EIM_PROC_CLIENT((char *)d_cxn->getName(), d_cxn->getHead(),sts);
      if (!sts.ok())
	{
	  delete d_eimproc;
	  d_eimproc = NULL;
	}
      m_EquipObjName = m_eqipment_list[0];
      m_eqipment_list[0] = "Manual";
      m_eqipment_list[1] = "Manual Continuous";
    }


//-h- ProgramControlSingle_i::~ProgramControlSingle_i()
// 
//
ProgramControlSingle_i::~ProgramControlSingle_i()
    {
    d_status = 0;
    delete d_cxn;
    if (d_eimMethodNames)
      {
	for (int ii = 0; ii < d_numEimMethodNames; ii++)
	  delete [] d_eimMethodNames[ii];
	delete [] d_eimMethodNames;
	d_eimMethodNames = 0;
      }
    if(d_selectedSites)
      {
	delete []d_selectedSites;
	d_selectedSites = 0;
      }
    if(d_loadedSites)
      {
	delete []d_loadedSites;
	d_loadedSites = 0;
      }
    if(d_selectedSitesM)
      {
	delete []d_selectedSitesM;
	d_selectedSitesM = 0;
      }
    if(d_loadedSitesM)
      {
	delete []d_loadedSitesM;
	d_loadedSitesM = 0;
      }
    if (d_eimproc)
	{
	delete d_eimproc;
	d_eimproc = 0;
	}
#ifdef UNUSED_CADENCE
    if (ledServer)
        {
        delete ledServer;
        ledServer = 0;
        }
    if (d_led)
        {
        delete d_led;
        d_led = 0;
        }
#endif // UNUSED_CADENCE
     if(d_loaded_patterns)
        {
	  for(int j = 0;j < d_num_loaded_patterns ; j++)
          {
	      delete[]  d_loaded_patterns[j];
          }
	  delete [] d_loaded_patterns;
	  d_loaded_patterns = 0;
	}
    }


//-h- EVXAStatus ProgramControlSingle_i::setLoadTimeUserData() 
// 
// 
//
EVXAStatus ProgramControlSingle_i::setLoadTimeUserData()
    {
    // Get the userName from passwd info.
    uid_t uid = getuid();
    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *passwd_info;

    rc = getpwuid_r(uid, &password, buf_passw, 1024, &passwd_info);

    if (passwd_info == NULL)
    {
        if (rc != 0)
            errno = rc;
        d_userName = "";
    }
    else
    d_userName = passwd_info->pw_name;

    // Set userName.
    nicif()->set_user_name(d_userName.data(), sts());
    if (!d_status->ok()) { return (getStatus()); }

    // Get the current time.
    Calendar date;
    char buf[MAXPATHLEN];
    strcpy(buf, date.get_cstring());
    // Strip the ending \n off the returned string.
    *(strchr(buf, '\n')) = '\0';
    d_startTime = buf;
    
    // Set startTime.
    nicif()->set_start_time(d_startTime.data(), sts());
    if (!d_status->ok()) { return (getStatus()); }

    // Get the display from the environment.
    d_display = getenv("DISPLAY");

    // Set display.
    nicif()->set_display(d_display.data(), sts());
    if (!d_status->ok()) { return (getStatus()); }

    // Set program running to no (?).
    nicif()->set_program_running(NO, sts());
    
    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle_i::initEnvifEnv() 
// 
// 
//
EVXAStatus ProgramControlSingle_i::initEnvifEnv()
    {
       updateENVDebugLibrary();

    // Set up the $LD_LIBRARY_PATH. Usually this call will not do anything unless the current $LD_LIBRARY_PATH was changed
    if ( appendLdLibraryPathSingle() != EVXA::OK )
        {
        d_status->set(EVXASingle::getStatus(), EVXASingle::getStatusBuffer());
        return (getStatus());
        }

    // Set up the $PATH to include necessary enVision paths. Usually this call will not do anything unless the current $LD_LIBRARY_PATH was changed
    if ( appendPathSingle() != EVXA::OK )
        {
        d_status->set(EVXASingle::getStatus(), EVXASingle::getStatusBuffer());
        return (getStatus());
        }
    
    return (getStatus());
    }

// Read the /opt/ltx/config/SessionConfig file, content of SessionConfig file
// should be as follows:
// SessionNew = <Cadence, Unison, or Both>
// SessionDefault = <Cadence or Unison>
// When SessionNew is "Cadence" or "Unison", that's the default new program will
// be created as such.  When SessionNew is "Both", SessionDefault will determine
// what will the default new program be.
// However when there's no SessionNew clause, SessionDefault clause will
// determine the default new program type.
// This function only read once and set member variable my_sessionNew to 0 for
// Cadence, 1 for Unison and 2 for Both, and set my_sessionDefault to 0 for
// Cadence and 1 for Unison.  If the clause isn't found, the member variable is
// left to -1.  Notes: also look at isSessionNewUnison().
void ProgramControlSingle_i::readSessionConfigFile()
{
   static bool once = false;
   if( once == true ) return;

   const char* filename = "/opt/ltx/config/SessionConfig";
   if( access( filename, F_OK & R_OK ) == -1 ) return;

   char  buffer[2048] = "";
   FILE* file = NULL;
   char* after = NULL;
   int   length, ii;

   sprintf( buffer, "strings %s | grep SessionNew", filename );
   file = popen( buffer, "r" );
   memset( buffer, 0, sizeof( buffer ));
   if( file && fgets( buffer, 2048, file )) // get SessionNew config
   {
      after = strstr( buffer, "SessionNew" );
      if( after )
      {
         after += strlen( "SessionNew" );
         length = strlen( after );
         ii = 0;
         while(( ii < length ) && ( after[ii] != '=' )) ii++;
         while(( ii < length ) && (( after[ii] != 'C' ) && 
                                   ( after[ii] != 'U' ) && 
                                   ( after[ii] != 'B' )))
            ii++;
         if( ii < length )
         {
#ifdef UNUSED_CADENCE
            if( strncmp( after+ii, "Cadence", strlen( "Cadence" )) == 0 )
               my_sessionNew = EVX_CADENCE_SESSION_TYPE;
            else
#endif // UNUSED_CADENCE
            if( strncmp( after+ii, "Unison", strlen( "Unison" )) == 0 )
               my_sessionNew = EVX_UNISON_SESSION_TYPE;
#ifdef UNUSED_CADENCE
            else if( strncmp( after+ii, "Both", strlen( "Both" )) == 0 )
               my_sessionNew = EVX_BOTH_SESSION_TYPES;
#endif // UNUSED_CADENCE
         }
      }
   }

   sprintf( buffer, "strings %s | grep SessionDefault", filename );
   file = popen( buffer, "r" );
   memset( buffer, 0, sizeof( buffer ));
   if( file && fgets( buffer, 2048, file )) // get SessionDefault config
   {
      after = strstr( buffer, "SessionDefault" );
      if( after )
      {
         after += strlen( "SessionDefault" );
         length = strlen( after );
         ii = 0;
         while(( ii < length ) && ( after[ii] != '=' )) ii++;
         while(( ii < length ) && (( after[ii] != 'C' ) && 
                                   ( after[ii] != 'U' )))
            ii++;
         if( ii < length )
         {
#ifdef UNUSED_CADENCE
            if( strncmp( after+ii, "Cadence", strlen( "Cadence" )) == 0 )
               my_sessionDefault = EVX_CADENCE_SESSION_TYPE;
            else
#endif // UNUSED_CADENCE
            if( strncmp( after+ii, "Unison", strlen( "Unison" )) == 0 )
               my_sessionDefault = EVX_UNISON_SESSION_TYPE;
         }
      }
      pclose( file );
   }
   once = true;
}

// This will look into the config and determine whether the new program should
// be unison or not.
bool ProgramControlSingle_i::isSessionNewUnison()
{
   readSessionConfigFile(); // will only read once
#ifdef UNUSED_CADENCE
   if( my_sessionNew == EVX_BOTH_SESSION_TYPES ) // both
      return( my_sessionDefault == EVX_UNISON_SESSION_TYPE ? true : false );
   else
#endif // UNUSED_CADENCE
   if( my_sessionNew != EVX_NO_SESSION_TYPE )
      return( my_sessionNew == EVX_UNISON_SESSION_TYPE ? true : false );
   else // no SessionNew config
      return( my_sessionDefault == EVX_UNISON_SESSION_TYPE ? true : false );
}

EVX_SESSION_TYPE ProgramControlSingle_i::getSessionNew()
{
   readSessionConfigFile(); // will only read once
   return my_sessionNew;
}

//-h- EVXAStatus ProgramControlSingle_i::startEnvif(ENVIF_MODE envifMode, DISPLAY_MODE displayMode, char** arguments, const char *programName, EVX_SESSION_TYPE sessionType)
// If this is a .vti file, run -nodisplay. if (strstr(programName, ".vti") == (programName+strlen(programName)-4)) 
// 
//       envifMode    -
//       arguments    - list of unrecognized command line from optool that needs
//                      to propagate to envif
//       displayMode  -
//       *programName -
//       sessionType  - -1 means determine by the programName file, 0 means Cadence, 1 means UTL
// 
//  Returns the status from trying to fork and exec the envif process.
//  Envif should be located at $LTXHOME/sun4/customer/bin/envif.
// 
EVXAStatus ProgramControlSingle_i::startEnvif(ENVIF_MODE envifMode,
                                        DISPLAY_MODE displayMode,
                                        const char *arguments[],
                                        const char *programName,
                                        EVX_SESSION_TYPE sessionType)
    {          
    const int MAX_ENVIF_ARGS = 100;
    const char *argv[MAX_ENVIF_ARGS];
    char path_[1024];
    getEnvifCommandLine(envifMode, displayMode, arguments, programName, sessionType, path_, argv);
    HString path = path_;

    //cache the previous envif pid, for next start, check the previous envif, if it is still there, wait till it
    //finishes.
    //Note it's very tricky here:
    // 1. since we have checked for isProgramLoaded before start envif, so the timing window here
    //    is very small, probably shouldn't be more than 1 second, ideally we should use nanosleep,
    //    but that requires us to link with the real-time library (-lrt), we don't want to force that
    //    since this library is for customer use as well as internal use.
    //    Since this is used mostly for program (cal/ck) looping, sleep 1 second before each load
    //    is acceptable.
    // 2. when the next client application starts, this cached pid may not be set yet, for example,
    //    user used optool to load and unload, then start another optool or cex to load another,
    //    we can not detect that condition here, but we probably don't care that much(e.g. if user
    //    use cex to loop load/run/unload, there's a setup time for cex process to start and connect
    //    to the tester, the old envif will most likely be terminated during the time)
    // 3. there's possibility this cached old envif pid is not really the pid for the previous envif
    //    anymore (e.g. if optool unloaded program and then kept idle for a long time, this pid may
    //    be reused by another process, so for safety, we have a limit to check at most 15 seconds
    //    here (which should be more than enough)
    static const int WAIT_LIMIT = 15 ;
    if (utlrt_pid != (pid_t)0)
    {
        int sleeps = 0;
        int result, status;
        //if the old one exists, wait

        // We could probably make use of the waitpid return value here + checking status in the while loop...
        // But the status can be multiple things: exited cleanly, exited via signal, core dumped, etc.
        // Easier to just reap then check kill.

        TEMP_FAILURE_RETRY(waitpid(utlrt_pid, &status, WNOHANG));
        while (((result = TEMP_FAILURE_RETRY(kill(utlrt_pid, 0))) == 0) && (sleeps++ < WAIT_LIMIT))
        {
            TEMP_FAILURE_RETRY(waitpid(utlrt_pid, &status, WNOHANG));
            sleep(1);
        }
    }
    
    // Fork for the command.
    pid_t pid = fork();


    // Child process, construct the arg list and exec envif.
    if (pid == 0)
        {
        if (execv(path, const_cast<char *const *>(argv)))
            {
            HString execvError;
            execvError  = "ProgramControlSingle::startEnvif(): failed to exec ";
            execvError += path;
            perror(execvError.data()); 
            exit(1);
            }
        }

    else if (pid == (pid_t)-1)
        {
        d_status->set(EVXA::FORK_FAILED, "Failed to fork() %s",
                      path.data());
        return (getStatus());
        }
    else
        utlrt_pid = pid;
    
    // if we get here, we're still in the parent process.  Save the pid in
    // case we need to kill envif later on (e.g., to abort the load).
    nicif()->set_envif_pid(pid, sts());
    return (getStatus());
    }

EVXAStatus ProgramControlSingle_i::getEnvifCommandLine(ENVIF_MODE& envifMode,
                                        DISPLAY_MODE& displayMode,
                                        const char **&arguments,
                                        const char* programName,
                                        EVX_SESSION_TYPE& sessionType,
                                        char* path1, const char **argv)
{
    //Append .purify/purecov/quantify if specified for tool

    // Get the env variables to see if we will be using purify stuff
    // Check if the tool needs to be run purified, purecov, or quantified
    const char *tool = "utlrt";

    // initialize environments required for envif.
    // Do this for every load since the environments might be changed (by the application)
    // between sessions.
    if (initEnvifEnv() != EVXA::OK) {
        //d_status->set(EVXA::BAD_STATUS, "Failed to initialize enVision environments.");
        return(getStatus());
    }

    // Check for envif using $LTXPATH.
    HString path = path1;
    /*HString */path = EVXA::searchLtxpath(tool);

    if (path.empty()) {
        d_status->set(EVXA::FILE_NOT_FOUND, "File not found: envif.");
        return(getStatus());
    }

    // Check for envif at that location.
    if (access(path, F_OK) == -1) {
        d_status->set(EVXA::FILE_NOT_FOUND, "File does not exist: %s",
                      path.data());
        return(getStatus());
    }

    // Check for an executable envif at that location.
    if (access(path, X_OK) == -1) {
        d_status->set(EVXA::FILE_NOT_EXECUTABLE,
                      "File is not executable: %s", path.data());
        return(getStatus());
    }

    int simulate = 1;
    // If on a tester, send -hardware.
    if ((isTester())) {
        simulate = 0;
    }

    // Construct the arg list
    //it's funny that MAX_ARGS is defined as a macro(32)
//    const int MAX_ENVIF_ARGS = 100;
//    char *argv[MAX_ENVIF_ARGS];
    int argc = 0;

    argv[argc++] = tool;
    argv[argc++] = "+z"; //allocate a separate tcid for each session
    argv[argc++] = "-tname";
    argv[argc++] = d_cxn->getName();
    argv[argc++] = "-head";
    argv[argc++] = envHeadString();
    if (displayMode == EVXA::NO_DISPLAY) {
        argv[argc++] = "-nodisplay";
    }
    switch (envifMode) {
    case (LOAD):
        argv[argc++] = "-load";
        argv[argc++] = programName;
        break;
    case (NEW):
        argv[argc++] = "-new";
        argv[argc++] = programName;
        break;
    };
    if (simulate) {
        argv[argc++] = "-simulate";
    }
    else {
        argv[argc++] = "-hardware";
    }

    if (sessionType == EVX_NO_SESSION_TYPE)
    {
#ifdef UNUSED_CADENCE
        if (envifMode == LOAD)
            sessionType = ProgramControlSingle::isProgramUnison( programName ) ?
                          EVX_UNISON_SESSION_TYPE : EVX_CADENCE_SESSION_TYPE;
        else if (envifMode == NEW)
            sessionType = isSessionNewUnison() ? EVX_UNISON_SESSION_TYPE : EVX_CADENCE_SESSION_TYPE;
#else
        sessionType = EVX_UNISON_SESSION_TYPE;
#endif // UNUSED_CADENCE
    }


    if (sessionType == EVX_UNISON_SESSION_TYPE)
        argv[argc++] = "-unison";
    else
        argv[argc++] = "-cadence";

    if (arguments != 0) {  // JT 09-24-98
        int ii = 0;
        while (arguments[ii] != 0) argv[ argc++ ] = arguments[ii++];
    }
    argv[argc++] = 0;
    return(getStatus());
}

//-h- EVXAStatus ProgramControlSingle_i::abortLoad()
// 
// abortLoad() sends the CMD_ENVIF_ABORT_LOAD to envif.
// Return the status of the action.
//
EVXAStatus ProgramControlSingle_i::abortLoad()
    {
    SOCK_IPC envifClient((char *)d_cxn->getName(), eEnvifServer, sts());
    
    if (!sts().ok())
        {
        d_status->set(EVXA::CONNECT_NOT_ALLOW, "%s", sts().msg());
        return (getStatus());
        }

    int command = CMD_ENVIF_ABORT_LOAD;
    
    if (write(envifClient.sid(), &command, sizeof(command)) != sizeof(command))
        {
        d_status->set(EVXA::UNIX_ERR, "Cannot write CMD_ENVIF_ABORT_LOAD to envif");
        return (getStatus());
        }

    nicif()->set_envif_pid(-1, sts());
    return (getStatus());
    }


//-h- ProgramControlSingle_i::envHeadString() 
// 
// 
//
const char *ProgramControlSingle_i::envHeadString()
    {
    char buf[MAXPATHLEN];
    sprintf(buf, "%d", (d_cxn->getHead() - 1));
    d_envHead = buf;
        return (d_envHead);
    }


//-h- void ProgramControlSingle_i::openNotification() 
// 
// 
//
void ProgramControlSingle_i::openNotification()
    {
    d_stateNotification = new InternalStateNotificationSingle(*d_cxn);    
    return;
    }

//-h- EVXAStatus ProgramControlSingle_i::waitForNotification(EVX_PROGRAM_STATE *states, int waitTime)
// 
//       *states - If not 0, then an array or states ending in
//                 MAX_EVX_PROGRAM_STATE.
// 
//       waitTime - Time to wait before select times out (seconds)
//                  (0 means wait forever)
// 
//
EVXAStatus ProgramControlSingle_i::waitForNotification(EVX_PROGRAM_STATE *states, int waitTime)
    {
    int fd = d_stateNotification->getSocketId();
    
    fd_set readSet;
    FD_ZERO(&readSet);
    FD_SET(fd, &readSet);

    struct timeval timeout, start_time, end_time;
    timeout.tv_sec = waitTime;
    timeout.tv_usec = 0;
    struct timeval *timeoutp = (waitTime > 0) ? &timeout : NULL;

    int done = 0;
    while (!done)
        {
        // Wait for some action on the notification socket.
        if (timeoutp) gettimeofday (&start_time, NULL);
        int nready = select(fd+1, &readSet, 0, 0, timeoutp);
        if (nready < 0)
            {
            d_status->set(EVXA::SELECT_FAILED,
                          "select() call failed while waiting for state notification");
            closeNotification();
            return (getStatus());
            }
        else if (nready == 0)
            {
            d_status->set(EVXA::CONNECTION_TIMEDOUT,
                          "select() call timed out while waiting for state notification");
            closeNotification();
            return (getStatus());
            }

        // Call the state notification method to respond to the socket, which
        //  will call the appropriate virtual method for the notification.
        if (d_stateNotification->respond(fd) != EVXA::OK)
            {
            closeNotification();
            return (getStatus());
            }

        // If we're not waiting for any states, we're waiting for a run done.
        if (!states)
            {
            // If we got a run done, reset the run done flag and we're done.
            if (d_stateNotification->runDone())
                {
                d_stateNotification->resetProgramRunDone();
                done = 1;
                }
            }
        else
            {
            // Loop through the states that we're waiting for.  If any match,
            //  we're done.
            for (int i=0; (states[i] != MAX_EVX_PROGRAM_STATE); i++)
                {
                if (d_stateNotification->gotState(states[i]))
                    {
                    done = 1;
                    }
                }
            }

        // If we have a timeout, but did not receive one of the notifications
        // we were waiting for, reduce the timeout by the elapsed time.
        if (timeoutp && !done)
            {
            gettimeofday (&end_time, NULL);
            if (end_time.tv_usec < start_time.tv_usec)
                {
                end_time.tv_sec--;
                end_time.tv_usec += 1000000;
                }
            timeoutp->tv_sec  -= end_time.tv_sec  - start_time.tv_sec;
            timeoutp->tv_usec -= end_time.tv_usec - start_time.tv_usec;
            if (timeoutp->tv_usec < 0)
                {
                timeoutp->tv_sec--;
                timeoutp->tv_usec += 1000000;
                }
            if (timeoutp->tv_sec < 0)
                {
                timeoutp->tv_sec  = 0;
                timeoutp->tv_usec = 0;
                }
            }
        }

    d_exit_code = d_stateNotification->getExitCode();

    closeNotification();
    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle_i::waitForNotificationAllSockets(EVX_PROGRAM_STATE *states)
// 
//       *states - If not 0, then an array or states ending in
//                 MAX_EVX_PROGRAM_STATE.
// 
//
EVXAStatus ProgramControlSingle_i::waitForNotificationAllSockets(EVX_PROGRAM_STATE *states)
    {
    fd_set *initReadSet;
    fd_set *readSet = new fd_set;

    // Initialize the initial fd_set.
    initReadSet = d_stateNotification->getAllSocketIds();

    int done = 0;
    int i = 0;
    while (!done)
        {
        // Reset the read set (there may be a faster way to do this).
        FD_ZERO(readSet);
        for (i=0; i<OPEN_MAX; i++) {
            if (FD_ISSET(i, initReadSet)) {
                FD_SET(i, readSet);
            }
        }

        // Wait for some action on the notification socket(s).
        if (select(OPEN_MAX, readSet, 0, 0, 0) == -1)
            {
            d_status->set(EVXA::SELECT_FAILED,
                          "select() call failed while waiting for state notification");
            delete d_stateNotification;
            d_stateNotification = 0;
            return (getStatus());
            }

        for (i=0; i<OPEN_MAX; i++) {
            if (FD_ISSET(i, readSet)) {
                // Call the state notification method to respond to the socket,
                //  which will call the appropriate virtual method for the
                //  notification.
                if (d_stateNotification->respond(i) != EVXA::OK)
                    {
                        delete d_stateNotification;
                        d_stateNotification = 0;
                        return (getStatus());
                    }
            }
        }

        // If we're not waiting for any states, we're waiting for a run done.
        if (!states)
            {
            // If we got a run done, reset the run done flag and we're done.
            if (d_stateNotification->runDone())
                {
                d_stateNotification->resetProgramRunDone();
                done = 1;
                }
            }
        else
            {
            // Loop through the states that we're waiting for.  If any match,
            //  we're done.
            for (i=0; (states[i] != MAX_EVX_PROGRAM_STATE); i++)
                {
                if (d_stateNotification->gotState(states[i]))
                    {
                    done = 1;
                    }
                }
            }
        }

    d_exit_code = d_stateNotification->getExitCode();

    delete d_stateNotification;
    d_stateNotification = 0;

    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle_i::getStatus() const
// 
// 
//
EVXAStatus ProgramControlSingle_i::getStatus() const
    {
    // ConnectionImpl::getStatus()
    return (d_cxn->d_impl->getStatus());
    }


//-h- const char *ProgramControlSingle_i::getStatusBuffer() const
// 
// 
//
const char *ProgramControlSingle_i::getStatusBuffer() const
    {
    // ConnectionImpl::getStatusBuffer()
    return (d_cxn->d_impl->getStatusBuffer());
    }


//-h- EVXAStatus ProgramControlSingle_i::clearStatus() 
// 
// 
//
EVXAStatus ProgramControlSingle_i::clearStatus()
    {
    // ConnectionImpl::clearStatus()
    return (d_cxn->d_impl->clearStatus());
    }

#ifdef UNUSED_CADENCE
int ProgramControlSingle_i::isCadenceProgramChanged()
    {
    STS sts;
    if (!d_led)
        {
        //fprintf(stderr, "connecting to led ...\n");
        if (!ledServer)
            {
            //create the LED_CLIENT
            sts.clear();
            ledServer = new SOCK_IPC((char *)d_cxn->getName(),getCadenceSer(d_cxn->getHead()),sts);
            if (!sts.ok())
                {
                fprintf(stderr, "Can't create connection socket to led(tester: %s, head: %d): %s\n",
                        (char *)d_cxn->getName(), d_cxn->getHead(), sts.msg());
                if (ledServer)    delete ledServer;
                ledServer = NULL;
                return 0;
                }
            }
        sts.clear();
        d_led = new LED_CLIENT(ledServer, d_cxn->getHead(), sts);
        if (!sts.ok())
            {
            fprintf(stderr, "Can't create LED_CLIENT: %s\n", sts.msg());
            if (d_led)    delete d_led;
            d_led = NULL;
            return 0;
            }
        }
    //fprintf(stderr, "Connected with led.\n");

    if (d_led)
        {
        BOOL changed = NO;
        d_led->isCadenceProgramChanged(changed, sts);
        if (!sts.ok())
            {
            fprintf(stderr, "Error communicating with led: %s\n", sts.msg());
            return 0;
            }
        return changed ? 1 : 0;
        }
    fprintf(stderr, "Unable to perform command: LED_CLIENT is not started!\n");
    return 0;
    }
#endif // UNUSED_CADENCE

//-h- ProgramControlSingle::ProgramControlSingle(const TestheadConnection& cxn) 
// 
//       cxn - The TestheadConnection object to copy from.
// 
ProgramControlSingle::ProgramControlSingle(const TestheadConnectionSingle& cxn)
    : d_impl(new ProgramControlSingle_i(cxn))
    {
    }


//-h- ProgramControlSingle::~ProgramControlSingle() 
// 
// 
ProgramControlSingle::~ProgramControlSingle()
    {
    delete d_impl;
    }


//-h- void setWindowId(long int windowId) 
// 
//       windowId - The application window id.
// 
//
void ProgramControlSingle::setWindowId(long windowId)
    {
    d_impl->d_windowId = windowId;
    return;
    }

//-h- TestheadConnection *getTestheadConnection()
// 
//     Returns a pointer to the TestheadConnection object
// 
//
TestheadConnectionSingle *ProgramControlSingle::getTestheadConnection()
    {
    return (d_impl->d_cxn);
    }

//-h- long int getWindowId() 
// 
// 
//
long ProgramControlSingle::getWindowId()
    {
    return (d_impl->d_windowId);
    }


//-h- EVXAStatus ProgramControlSingle::setOperationMode() 
// 
// 
//
EVXAStatus ProgramControlSingle::setOperationMode(EVX_OPERATION_MODE mode)
    {
    return (d_impl->d_cxn->setOperationMode(mode));
    }


//-h- const char *ProgramControlSingle::getUserInfo() const
// 
// 
//
const char *ProgramControlSingle::getUserInfo() const
    {
    return (d_impl->d_cxn->getUserInfo());
    }

EVX_SESSION_TYPE ProgramControlSingle::getSessionConfig() const
{
   return d_impl->getSessionNew();
}

//-h- EVXAStatus ProgramControlSingle::setProgramName ()
//
// This routine changes the the TestProgData ObjName expression and informs
// nicif of the change, effectively renaming the test program. 
//
EVXAStatus ProgramControlSingle::setProgramName(char* name)
{
  if(name == NULL || strlen(name) == 0)
      {
      d_impl->d_status->set( EVXA::NO_FILE_NAME, "No name is given" );
      }
  else if (strlen(name) > MAXPATHLEN)
      d_impl->d_status->set( EVXA::NAME_TOO_LONG, "Name too long" );
  else
      {
      // Change the program name according to nicif
      d_impl->nicif()->set_program_name(name, d_impl->sts());
      if (!d_impl->d_status->ok())
          return (getStatus());
      
      // Change the program name according to TestProgData
      setExpression("TestProgData.ObjName", name);
      }
  
  return(getStatus());
}

//-h- const char *ProgramControlSingle::getProgramName() const
// 
// Returns a string with the program name.
//
const char *ProgramControlSingle::getProgramName() const
    {
    return (d_impl->d_cxn->getProgramName());
    }


//-h- const char *ProgramControlSingle::getProgramPath() const
// 
// 
//
const char *ProgramControlSingle::getProgramPath() const
    {
    return (d_impl->d_cxn->getProgramPath());
    }


//-h- const char *ProgramControlSingle::setProgramPath() const
// 
// 
//
EVXAStatus ProgramControlSingle::setProgramPath(const char *path)
    {
    return (d_impl->d_cxn->setProgramPath(path));
    }


//-h- const char *ProgramControlSingle::getUserName() const
// 
// 
//
const char *ProgramControlSingle::getUserName() const
    {
    return (d_impl->d_cxn->getUserName());
    }


//-h- const char *ProgramControlSingle::getUserId() const
// 
// 
//
const char *ProgramControlSingle::getUserId() const
    {
    return (d_impl->d_cxn->getUserId());
    }


//-h- const char *ProgramControlSingle::getStartTime() const
// 
// 
//
const char *ProgramControlSingle::getStartTime() const
    {
    return (d_impl->d_cxn->getStartTime());
    }


// -h- void ProgramControlSingle::resetDigitalSystem(int test_head, unsigned long flags)
//
//
void ProgramControlSingle::resetDigitalSystem(EVXA_ULONG flags)
    {
    d_impl->eal()->EAL_reset_digital_system(flags, d_impl->sts());
    }


//-h- const char *ProgramControlSingle::getDisplay() const
// 
// 
//
const char *ProgramControlSingle::getDisplay() const
    {
    return (d_impl->d_cxn->getDisplay());
    }
    

//-h- int ProgramControlSingle::isProgramLoaded() const 
// 
// 
//
int ProgramControlSingle::isProgramLoaded() const
    {
    return (d_impl->d_cxn->isProgramLoaded());
    }
    

//-h- int ProgramControlSingle::isEnvisionLoaded() const 
// 
// 
//
int ProgramControlSingle::isEnvisionLoaded() const
    {
    return (d_impl->d_cxn->isEnvisionLoaded());
    }


//-h- int ProgramControlSingle::isTesterLoaded() const 
// 
// Return 1 if a program is loaded on any head on the tester, else return 0.
//
int ProgramControlSingle::isTesterLoaded() const
    {
    return (d_impl->d_cxn->isTesterLoaded());
    }
    

//-h- int ProgramControlSingle::isProgramRunning() const 
// 
// 
//
int ProgramControlSingle::isProgramRunning() const
    {
    return (d_impl->d_cxn->isProgramRunning());
    }

//-h- int ProgramControlSingle::isLedRunning() const
//
//
//
int ProgramControlSingle::isLedRunning() const
    {
    return (d_impl->d_cxn->isLedRunning());
    }


//-h- int ProgramControlSingle::isGemRunning() const
//
//
//
int ProgramControlSingle::isGemRunning() const
    {
    return (d_impl->d_cxn->isGemRunning());
    }

GemControlMode ProgramControlSingle::getGemControlMode() const
    {
        return GemLocal;//temporary, to replace getTSEMControlMode 
    }


bool ProgramControlSingle::isSessionTypeUnison() const
{
    EVX_SESSION_TYPE type = EVX_NO_SESSION_TYPE;
    d_impl->nicif()->get_session_type(type, d_impl->sts());
    return( type == EVX_UNISON_SESSION_TYPE ? true : false );
}

bool ProgramControlSingle::isProgramLoadDone()
{
    bool result = false;
    if (isProgramLoaded()) {
	EVX_LOAD_STATUS load_status = EVX_LOAD_NO_INFO;
	char *load_status_string = (char *)0;
	d_impl->nicif()->get_program_load_status(load_status,
						 load_status_string,
						 d_impl->sts());
	if (EVX_LOAD_SUCCEEDED == load_status)
	    result = true;
    }
    return result;
}

EVXAStatus ProgramControlSingle::setFailLimitOpVar(const char* failLimit)
    {
	
	int num_opvars =  getNumOpVars();
	
    OpVarStruct *opVarList = getOpVarList();
	for (int i = 0; i < num_opvars; i++) 
	{
	   if (!strcmp(opVarList[i].name,"PrintMaxFails"))
	   {
           strcpy(opVarList[i].value_expression, failLimit);
		   EVXAStatus set_failed = EVXA::OK;
           set_failed = setOpVarList(opVarList, num_opvars);
		   if (set_failed != EVXA::OK)
		      fprintf(stderr, "setFailLimitOpVar: setExpression failed\n");
		   return (set_failed);
	   }

	}
	// TODO:  Print this message only when running in diag mode.  Until we
	// figure out how to do that, don't print it at all.
	//fprintf(stderr, "The opvar PrintMaxFails does not exist.\n");
	return (EVXA::NOT_EXIST);
	}


const char *ProgramControlSingle::getFailLimitOpVar()
    {
	
	int num_opvars =  getNumOpVars();
	
    OpVarStruct *opVarList = getOpVarList();
	for (int i = 0; i < num_opvars; i++) 
	{
	   if (!strcmp(opVarList[i].name,"PrintMaxFails"))
	   {
           return (opVarList[i].value_expression);
	   }

	}
	return (NULL);
	}


const char *ProgramControlSingle::getMaxLineOpVar()
    {
	
	int num_opvars =  getNumOpVars();
	
    OpVarStruct *opVarList = getOpVarList();
	for (int i = 0; i < num_opvars; i++) 
	{
	   if (!strcmp(opVarList[i].name,"MaxLinesDisplayed"))
	   {
           return (opVarList[i].value_expression);
	   }

	}
	return (NULL);
	}


EVXAStatus ProgramControlSingle::setMaxLineOpVar(const char* maxLine)
    {
	
	int num_opvars =  getNumOpVars();
	
    OpVarStruct *opVarList = getOpVarList();
	for (int i = 0; i < num_opvars; i++) 
	{
	   if (!strcmp(opVarList[i].name,"MaxLinesDisplayed"))
	   {
           strcpy(opVarList[i].value_expression, maxLine);
		   EVXAStatus set_failed = EVXA::OK;
           set_failed = setOpVarList(opVarList, num_opvars);
		   if (set_failed != EVXA::OK)
		      fprintf(stderr, "setMaxLineOpVar: setExpression failed\n");
		   return (set_failed);
	   }

	}
	// TODO:  Print this message only when running in diag mode.  Until we
	// figure out how to do that, don't print it at all.
	//fprintf(stderr, "The opvar MaxLinesDisplayed does not exist.\n");
	return (EVXA::NOT_EXIST);
	}

//-h- EVXAStatus ProgramControlSingle::newProgram(const char* programName, WAIT_MODE waitMode, DISPLAY_MODE displayMode, char** commandLineArgs) 
// 
//       programName - name of new program
//       waitMode    - Flag whether to wait for the action to complete
//                     before returning (defaults to EVXA::WAIT).
//       displayMode -
//       commandLineArgs - command line arguments not recognized in optool, so
//                         need to propagate to envif
// 
//
EVXAStatus ProgramControlSingle::newProgram(const char* programName,
                                      WAIT_MODE waitMode,
                                      DISPLAY_MODE displayMode,
                                      const char **commandLineArgs)
    {
    // Set userName, startTime, and display.
    d_impl->setLoadTimeUserData();
    
    // Start envif with a new program.
    d_impl->startEnvif(NEW, displayMode, commandLineArgs, programName); // JT 11-12-98

    // If the wait mode is set to no wait, don't wait for the action to
    //  complete.
    if (waitMode == EVXA::NO_WAIT)
        {
        return (getStatus());
        }

    // Poll nicif to see when envif has put up the load status.
    //  envif MUST set EVX_LOAD_FAILED on unsuccessful load.
    EVX_LOAD_STATUS load_status = EVX_LOAD_NO_INFO;
    char *load_status_string = (char *)0;
    int sleepTime = 0;
    while ((load_status == EVX_LOAD_NO_INFO) &&
           (sleepTime < d_impl->s_loadTimeout))
        {
        sleep(5);
        sleepTime += 5;

        d_impl->nicif()->get_program_load_status(load_status,
                                                 load_status_string,
                                                 d_impl->sts());
        }

    if (load_status == EVX_LOAD_NO_INFO)
        {
        d_impl->d_status->set(EVXA::LOAD_FAILED,
                              "Timed out waiting for confirmation of load");
        }

    if (load_status == EVX_LOAD_FAILED)
        {
        d_impl->d_status->set(EVXA::LOAD_FAILED, "%s", load_status_string);
        }
    
    delete [] load_status_string;
    
    return (getStatus());
    }

//-h- EVXAStatus ProgramControlSingle::newProgram(const char* programName, WAIT_MODE waitMode, DISPLAY_MODE displayMode, char** commandLineArgs, EVX_SESSION_TYPE sessionType) 
// 
//       programName - name of new program
//       waitMode    - Flag whether to wait for the action to complete
//                     before returning (defaults to EVXA::WAIT).
//       displayMode -
//       commandLineArgs - command line arguments not recognized in optool, so
//                         need to propagate to envif
// 
//
EVXAStatus ProgramControlSingle::newProgram(EVX_SESSION_TYPE sessionType,
                                      const char* programName,
                                      WAIT_MODE waitMode,
                                      DISPLAY_MODE displayMode,
                                      const char **commandLineArgs)
    {
    // Set userName, startTime, and display.
    d_impl->setLoadTimeUserData();
    
    // Start envif with a new program.
    d_impl->startEnvif(NEW, displayMode, commandLineArgs, programName, sessionType); // JT 11-12-98
    

    // If the wait mode is set to no wait, don't wait for the action to
    //  complete.
    if (waitMode == EVXA::NO_WAIT)
        {
        return (getStatus());
        }

    // Poll nicif to see when envif has put up the load status.
    //  envif MUST set EVX_LOAD_FAILED on unsuccessful load.
    EVX_LOAD_STATUS load_status = EVX_LOAD_NO_INFO;
    char *load_status_string = (char *)0;
    int sleepTime = 0;
    while ((load_status == EVX_LOAD_NO_INFO) &&
           (sleepTime < d_impl->s_loadTimeout))
        {
        sleep(5);
        sleepTime += 5;

        d_impl->nicif()->get_program_load_status(load_status,
                                                 load_status_string,
                                                 d_impl->sts());
        }

    if (load_status == EVX_LOAD_NO_INFO)
        {
        d_impl->d_status->set(EVXA::LOAD_FAILED,
                              "Timed out waiting for confirmation of load");
        }

    if (load_status == EVX_LOAD_FAILED)
        {
        d_impl->d_status->set(EVXA::LOAD_FAILED, "%s", load_status_string);
        }
    
    delete [] load_status_string;
    
    return (getStatus());
    }



//-h- EVXAStatus ProgramControlSingle::abortLoad();
//
EVXAStatus ProgramControlSingle::abortLoad(WAIT_MODE waitMode, int waitTime)
    {
    STS sts;
    
    // Let's log the abort load request
    const char* testerName = getTestheadConnection()->getName();
    log_event((TEXT *)d_impl->d_cxn->getName(), "abort", "request",
              EVXASingle::getApplicationName((char*)testerName),
              "", &sts, d_impl->d_cxn->getHead());
    
    // Clear the program name and path
    d_impl->d_programName.clear();
    d_impl->d_programPath.clear();

    if (waitMode == EVXA::WAIT)
        {
        d_impl->openNotification();
        }

    if (d_impl->abortLoad() != EVXA::OK) // perform the abortLoad
        {
        return (getStatus());  // internal abortLoad() failed
        }

    if (waitMode == EVXA::NO_WAIT)
        {
        return (getStatus());
        }
    
    // Wait for EVX_PROGRAM_UNLOADED.
    d_impl->waitForOneNotification(EVX_PROGRAM_UNLOADED, waitTime);

    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::save(const char *programName, WAIT_MODE waitMode) 
// 
//       *programName -
//       waitMode     - Whether or not to wait for the action to complete
//                      before returnind (defaults to WAIT).
// 
//
EVXAStatus ProgramControlSingle::save(const char *programName, WAIT_MODE waitMode)
    {
    d_impl->d_programName = programName;
    char buf[MAXNAMELEN];
    strcpy(buf, d_impl->d_programName);

    if (waitMode == EVXA::WAIT)
        {
        d_impl->openNotification();
        }

    // Check for a writable at that location first (if file exists).
    bool new_file = (access(buf, F_OK) == 0 ? false : true);   
    if ((new_file == false) && (access(buf, W_OK) == -1))
        {   
        d_impl->d_status->set(EVXA::SAVE_FAILED,
                              "No write permission allowed: \n   %s", buf);
        return (getStatus());
        }
    FILE *fp = fopen(buf, "a");
    if ( fp == NULL )
      {
        d_impl->d_status->set(EVXA::SAVE_FAILED,
                              "No such file or directory:\n   %s", buf);
        return (getStatus());
      }
    fclose(fp);
    if (new_file == true)
    {
	unlink(buf);
    }
        
    d_impl->eal()->EAL_save_filename(buf, 0, d_impl->sts());

    return(getStatus());
    }

EVXAStatus ProgramControlSingle::RemoveEngrTools(WAIT_MODE waitMode)
    {
       d_impl->eal()->EAL_KillEngineerModeTools(d_impl->sts());

       return (getStatus());
    }

//-h- EVXAStatus ProgramControlSingle::overlay(const char *programName, int the_autocompile, int auto_bins, int extref, WAIT_MODE waitmode ) 
// 
//       *programName - The program to overlay.
// 
//
EVXAStatus ProgramControlSingle::overlay(const char *programName, int the_autocompile, int auto_bins, int extref, WAIT_MODE waitMode)
    {
    // First thing first, clear the status
    clearStatus();
    
    STS sts;
    
    // Let's log the abort load request
    const char* testerName = getTestheadConnection()->getName();
    log_event((TEXT *)d_impl->d_cxn->getName(), "overlay", "request",
              EVXASingle::getApplicationName((char*)testerName),
              "", &sts, d_impl->d_cxn->getHead());
    
    // Check for the file at that location.
    if (access(programName, F_OK) == -1)
        {
        d_impl->d_status->set(EVXA::FILE_NOT_FOUND,
                              "File not found: %s", programName);
        return (getStatus());
        }

    // Check for a readable at that location.
    if (access(programName, R_OK) == -1)
        {
        d_impl->d_status->set(EVXA::FILE_NOT_READABLE,
                              "File not readable: %s", programName);
        return (getStatus());
        }


    if (waitMode == EVXA::WAIT)
        {
        d_impl->openNotification();
        }
    
    char buf[MAXNAMELEN];
    strcpy(buf, programName);

    d_impl->eal()->EAL_overlay_filename(buf, the_autocompile, auto_bins, extref, d_impl->sts());

    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::start(WAIT_MODE waitMode) const 
// 
//       waitMode     - Whether or not to wait for the action to complete
//                      before returnind (defaults to WAIT).
// 
//
EVXAStatus ProgramControlSingle::start(WAIT_MODE waitMode) const
    {

    // Only start the execution if the program is ready (i.e., program is loaded in the tester).
    // Hack, currently the only way to detect if a program is ready is to check for the program
    // name.  The program name is available only after the program has been completely loaded.
    // The program name is cleared when the program has been completely unloaded.
    // This is a hack.  A better way would be to provide a new method probably called isProgramLoading()
    // and/or getProgramStatus() to assist us in determining the exect state of the test program.
    d_impl->d_status->clear();  // clear the status
    if (!isProgramLoaded()) // program not yet loaded
        {
        d_impl->d_status->set(EVXA::NO_PROGRAM_LOADED, "No program is loaded yet");
        return (getStatus());
        }

    const char *pname = getProgramName();
    if (!pname || strlen(pname) == 0) // no program name
        {
        d_impl->d_status->set(EVXA::PROGRAM_NOT_READY, "Program is not ready");
        return (getStatus());
        }
    
    d_impl->eal()->EAL_test(d_impl->sts());
    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::restart(WAIT_MODE waitMode) const 
// 
//       waitMode     - Whether or not to wait for the action to complete
//                      before returnind (defaults to WAIT).
// 
//
EVXAStatus ProgramControlSingle::restart(WAIT_MODE waitMode) const
    {

    // Only start the execution if the program is ready (i.e., program is loaded in the tester).
    // Hack, currently the only way to detect if a program is ready is to check for the program
    // name.  The program name is available only after the program has been completely loaded.
    // The program name is cleared when the program has been completely unloaded.
    // This is a hack.  A better way would be to provide a new method probably called isProgramLoading()
    // and/or getProgramStatus() to assist us in determining the exect state of the test program.
    d_impl->d_status->clear();  // clear the status
    if (!isProgramLoaded()) // program not yet loaded
        {
        d_impl->d_status->set(EVXA::NO_PROGRAM_LOADED, "No program is loaded yet");
        return (getStatus());
        }

    const char *pname = getProgramName();
    if (!pname || strlen(pname) == 0) // no program name
        {
        d_impl->d_status->set(EVXA::PROGRAM_NOT_READY, "Program is not ready");
        return (getStatus());
        }
    
    d_impl->eal()->EAL_retest(d_impl->sts());
    return (getStatus());
    }

//-h- EVXAStatus ProgramControlSingle::pause()
// 
//   Pause is valid only when program is loaded
//
EVXAStatus ProgramControlSingle::pause()
    {
    // clear the previous status first
    clearStatus();
    
    if (!isProgramLoaded())
        {
        d_impl->sts().error(STS_ERROR, "ProgramControlSingle::pause() failed: no program is loaded.\n");
        return (getStatus());
        }

    // Ok to proceed further
    int retVal = isTesterPaused();

    switch (retVal)
	{
	case -1: // error in isTesterPaused()
	    break;
	case 0:  // not yet in PAUSE state
	    d_impl->eal()->EAL_pause(d_impl->sts());
	    break;
	case 1:  // already in PAUSE state
    	    d_impl->sts().error(STS_ERROR, "ProgramControlSingle::pause() tester is already in PAUSE state.\n");
	    break;
	default:
	    d_impl->sts().error(STS_ERROR, "ProgramControlSingle::pause() internal error. Unknown switch value: %d\n", retVal);
        }
    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::resume()
// 
// 
//
EVXAStatus ProgramControlSingle::resume()
    {
    // clear the previous status first
    clearStatus();
    
    if (!isProgramLoaded())
        {
        d_impl->sts().error(STS_ERROR, "ProgramControlSingle::resume() failed: no program is loaded.\n");
        return (getStatus());
        }
    
    int retVal = isTesterPaused();

    switch (retVal)
	{
	case -1: // error in isTesterPaused()
	    break;
	case 0:  // not in PAUSE state
	    d_impl->sts().error(STS_ERROR, "ProgramControlSingle::resume() tester is NOT in PAUSE state.\n");
	    break;
	case 1:  // in PAUSE state
    	    d_impl->eal()->EAL_resume(d_impl->sts());
	    break;
	default:
	    d_impl->sts().error(STS_ERROR, "ProgramControlSingle::pause() internal error. Unknown switch value: %d\n", retVal);
        }
    return (getStatus());
    }


//-h- int ProgramControlSingle::isTesterPaused()
// 
// 
//
int ProgramControlSingle::isTesterPaused()
    {
    // clear the previous status first
    clearStatus();
    
    if (!isProgramLoaded())
        {
        d_impl->sts().error(STS_ERROR, "ProgramControlSingle::resume() failed: no program is loaded.\n");
        return 0;
        }

    return (d_impl->eal()->EAL_isTesterPaused(d_impl->sts()));
    }

//-h- EVXAStatus ProgramControlSingle::reset() const 
// 
// 
//
EVXAStatus ProgramControlSingle::reset(const char* reason)
    {
    //this implmentation did not go through nicif so we don't use the internal status (which is
    //an indication of nicif connection)
    STS sts;

    // SPR 90258: need to log the reset request event 
    const char* testerName = getTestheadConnection()->getName();
    log_event((TEXT *)d_impl->d_cxn->getName(), "reset", "request",
              EVXASingle::getApplicationName((char*)testerName),
              reason ? reason : (char *)"",
              &sts, d_impl->d_cxn->getHead());
    
    if (!sts.ok())
        fprintf(stderr, "Error: log_event() failed: %s\n", sts.msg());


    //for reset, we want the command to go directly to evtc (main thread) instead of having
    //to go through any other intermediate process (like envif or nicif)
    sts.clear();
    //can not use static here to maintain persisten connection because once restart tester,
    //the client may be still running but tester is gone (evtc is gone) so the socket connection
    //is gone but the pointer is not NULL, besides that, since we are doing a reset operation
    //here, maintain a persistent connection does not really buy us anything - yufeng 02/01/2005
    SOCK_IPC *evtcMainSock = NULL; 
    static IPC_MSG reset_msg; //make it static to avoid construct/destruct
    if (evtcMainSock == NULL)
        {
        if (testerName)
            evtcMainSock = new SOCK_IPC((char *)testerName, eEvTC_main, sts);
        }
    if (evtcMainSock)
        {
        //set the reset command (DEV_TCIF is evtc main, since we write to evtc main directly, the
        //dest information does not matter)
        reset_msg.write_msg(evtcMainSock, DEV_TCIF, MTP_SOFT_RESET, 1, STS_OK, sts);
        reset_msg.close_write(sts);
        delete evtcMainSock; //always delete it
        }
    else
        {
        sts.error("Can not connect to evtc process!");
        //we can set the status error message so client can report error message correctly
        d_impl->sts().error("Can not make connection or write reset command to evtc!");
        }

    //can not use the internal status because we talk to evtc directly (bypass nicif/envif)
    return (sts.ok()? EVXA::OK : EVXA::BAD_STATUS);
    }


//-h- int ProgramControlSingle::checkReset()
// 
// checks to see if a reset occured
//
int ProgramControlSingle::checkReset()
    {
    BOOL resetOccured = NO;
    d_impl->eal()->EAL_check_reset(resetOccured, d_impl->sts());
    return resetOccured ? 1 : 0;
    }


//-h- EVXAStatus ProgramControlSingle::halt() 
// 
// 
//
EVXAStatus ProgramControlSingle::halt(const char* reason)
    {
    return (reset(reason));
    }


//-h- EVX_Filter ProgramControlSingle::getBreak() 
// 
// 
//
EVX_Filter ProgramControlSingle::getBreak()
    {
    EVX_Filter filter = EVX_FilterOff;
    d_impl->eal()->EAL_get_break(filter, d_impl->sts());
    return (filter);
    }


//-h- EVXAStatus ProgramControlSingle::setBreak(EVX_Filter filter) 
// 
//       filter -
// 
//
EVXAStatus ProgramControlSingle::setBreak(EVX_Filter filter)
    {
    d_impl->eal()->EAL_set_break(filter, d_impl->sts());
    return (getStatus());
    }


//-h- list<string> ProgramControlSingle::getBreakpointList() 
// 
//       name -
// 
//
EVX_BREAKPOINT_LIST ProgramControlSingle::getBreakpointList() {
    EVX_BREAKPOINT_LIST blist;
    d_impl->eal()->EAL_getBreakpointList( blist, d_impl->sts() );
    return blist;
}


//-h- bool ProgramControlSingle::getBreakpointStatus( const char *name ) 
// 
//       name -
// 
//
BOOL ProgramControlSingle::getBreakpointStatus( const char *name ) { 
    BOOL selected;
    d_impl->eal()->EAL_getBreakpointStatus( name, selected, d_impl->sts() );
    return selected;
}


//-h- EVXAStatus ProgramControlSingle::setBreakpointStatus( const char *name, bool enable ) 
// 
//       name -
//       active -
// 
//
EVXAStatus ProgramControlSingle::setBreakpointStatus( const char *name, BOOL selected ) { 
    d_impl->eal()->EAL_setBreakpointStatus( name, selected, d_impl->sts() );
    return (getStatus());
}


//-h- std::string ProgramControlSingle::getBreakpointState()
// 
//
std::string ProgramControlSingle::getBreakpointState()
{
    std::string state;
    d_impl->eal()->EAL_getBreakpointState(state, d_impl->sts());
    return state;
}


//-h- EVX_Filter ProgramControlSingle::getTrace() 
// 
// 
//
EVX_Filter ProgramControlSingle::getTrace()
    {
    EVX_Filter filter = EVX_FilterOff;
    d_impl->eal()->EAL_get_trace(filter, d_impl->sts());
    return (filter);
    }


//-h- EVXAStatus ProgramControlSingle::setTrace(EVX_Filter filter) 
// 
//       filter -
// 
//
EVXAStatus ProgramControlSingle::setTrace(EVX_Filter filter)
    {
    d_impl->eal()->EAL_set_trace(filter, d_impl->sts());
    return (getStatus());
    }


//-h- EVX_Filter ProgramControlSingle::getDatalog() 
// 
// 
//
EVX_Filter ProgramControlSingle::getDatalog()
    {
    EVX_Filter filter = EVX_FilterOff;
    d_impl->eal()->EAL_get_datalog(filter, d_impl->sts());
    return (filter);
    }


//-h- EVXAStatus ProgramControlSingle::setDatalog(EVX_Filter filter) 
// 
//       filter -
// 
//
EVXAStatus ProgramControlSingle::setDatalog(EVX_Filter filter)
    {
    d_impl->eal()->EAL_set_datalog(filter, d_impl->sts());
    return (getStatus());
    }


//-h- EVX_Filter ProgramControlSingle::getOverride() 
// 
// 
//
EVX_Filter ProgramControlSingle::getOverride()
    {
    EVX_Filter filter = EVX_FilterOff;
    d_impl->eal()->EAL_get_override(filter, d_impl->sts());
    return (filter);
    }


//-h- EVXAStatus ProgramControlSingle::setOverride(EVX_Filter filter) 
// 
//       filter -
// 
//
EVXAStatus ProgramControlSingle::setOverride(EVX_Filter filter)
    {
    d_impl->eal()->EAL_set_override(filter, d_impl->sts());
    return (getStatus());
    }


//-h- EVX_FlowPolicy ProgramControlSingle::getFlowPolicy() 
// 
// 
//
EVX_FlowPolicy ProgramControlSingle::getFlowPolicy()
    {
    EVX_Filter override = getOverride();
    const char *fast_bin = getExpression("TestProgData.evFastBinning", EVX_SHOW_VALUE);
    EVX_FlowPolicy policy = EVX_FlowPolicyRunToEnd;

    switch (override)
        {
        case EVX_FilterOff :
            if (fast_bin && (strcmp(fast_bin, "TRUE") == 0))
                policy = EVX_FlowPolicyFastBin;
            else
                policy = EVX_FlowPolicyRunToEnd;
            break;
        case EVX_FilterOn :
            policy = EVX_FlowPolicyOverrideFails;
            break;
        case EVX_FilterTrigger :
            policy = EVX_FlowPolicyOverrideTrigger;
            break;
	default :
	    break;
        }

    return (policy);
    }


//-h- EVXAStatus ProgramControlSingle::setFlowPolicy(EVX_FlowPolicy policy) 
// 
//       policy -
// 
//
EVXAStatus ProgramControlSingle::setFlowPolicy(EVX_FlowPolicy policy)
    {
    EVX_Filter override;
    const char *fast_bin;

    switch (policy)
        {
        case EVX_FlowPolicyRunToEnd :
            override = EVX_FilterOff;
            fast_bin = "FALSE";
            break;
        case EVX_FlowPolicyOverrideFails :
            override = EVX_FilterOn;
            fast_bin = "FALSE";
            break;
        case EVX_FlowPolicyOverrideTrigger :
            override = EVX_FilterTrigger;
            fast_bin = "FALSE";
            break;
        default : // EVX_FlowPolicyFastBin
            override = EVX_FilterOff;
            fast_bin = "TRUE";
        }

    setExpression ("TestProgData.evFastBinning", fast_bin);
#ifdef UNUSED_CADENCE
    setOverride (override);
#endif // UNUSED_CADENCE
    return (getStatus());
    }


//-h- const char *ProgramControlSingle::getExpression(const char *exprName,
//                                              EVX_EXPR_DISPLAY_MODE displayMode) 
// 
//       *exprName   -
//       displayMode -
// 
//
const char *ProgramControlSingle::getExpression(const char *exprName,
                                          EVX_EXPR_DISPLAY_MODE displayMode)
    {
    BOOL rpcStatus = TRUE;
    ev_ExprDisplayMode evDisplayMode = (ev_ExprDisplayMode)displayMode;
    char *rval = 0;
    d_impl->eal()->EAL_get_expression(rpcStatus, exprName, evDisplayMode,
                                      rval, d_impl->sts());
    d_impl->d_expression = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (d_impl->d_expression);
    }


//-h- EVXAStatus ProgramControlSingle::setExpression(const char *exprName,
//                                             const char *exprValue) 
// 
//       *exprName  -
//       *exprValue -
// 
//
EVXAStatus ProgramControlSingle::setExpression(const char *exprName,
                                         const char *exprValue)
    {
    BOOL rpcStatus = TRUE;
    d_impl->eal()->EAL_set_expression(rpcStatus, exprName, exprValue,
                                      d_impl->sts());
    return (getStatus());
    }


//-h- const char *ProgramControlSingle::getComments(EVX_COMMENT_TYPE commentType) 
// 
//       commentType -
// 
//
const char *ProgramControlSingle::getComments(EVX_COMMENT_TYPE commentType)
    {
    char *rval = 0;
    d_impl->eal()->EAL_get_comments(rval, commentType, d_impl->sts());
    d_impl->d_comments = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (d_impl->d_comments);
    }


//-h- EVXAStatus ProgramControlSingle::setComments(EVX_COMMENT_TYPE commentType,
//                                           const char *comments) 
// 
//       commentType -
//       *comments   -
// 
//
EVXAStatus ProgramControlSingle::setComments(EVX_COMMENT_TYPE commentType,
                                       const char *comments)
    {
    d_impl->eal()->EAL_set_comments(commentType, comments, d_impl->sts());
    return (getStatus());
    }


//-h- int ProgramControlSingle::getNumberCounters() 
// 
// 
//
int ProgramControlSingle::getNumberCounters()
    {
    int rval = 0;
    d_impl->eal()->EAL_get_number_counters(rval, d_impl->sts());
    return (rval);
    }


//-h- int ProgramControlSingle::getCounterValue(int counterNumber) 
// 
//       counterNumber -
// 
//
int ProgramControlSingle::getCounterValue(int counterNumber)
    {
    int rval = 0;
    d_impl->eal()->EAL_get_counter_value(rval, counterNumber, d_impl->sts());
    return (rval);
    }


//-h- EVXAStatus ProgramControlSingle::setCounterValue(int counterNumber,
//                                               int counterValue) 
// 
//       counterNumber -
//       counterValue  -
// 
//
EVXAStatus ProgramControlSingle::setCounterValue(int counterNumber, int counterValue)
    {
    d_impl->eal()->EAL_set_counter_value(counterNumber, counterValue,
                                         d_impl->sts());
    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::resetAllCounters() 
// 
// 
//
EVXAStatus ProgramControlSingle::resetAllCounters()
    {
    d_impl->eal()->EAL_reset_all_counters(d_impl->sts());
    return (getStatus());
    }


//-h- const char *ProgramControlSingle::getLotInformation(EVX_LOTINFO_TYPE lotInfoType) 
// 
//       lotInfoType -
// 
//
const char *ProgramControlSingle::getLotInformation(EVX_LOTINFO_TYPE lotInfoType)
    {
    char *rval = 0;
    d_impl->eal()->EAL_get_lot_information(rval, lotInfoType, d_impl->sts());
    d_impl->d_lotInfo = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (d_impl->d_lotInfo);
    }


//-h- EVXAStatus ProgramControlSingle::setLotInformation(EVX_LOTINFO_TYPE lotInfoType, const char *info) 
// 
//       lotInfoType -
//       *info       -
// 
//
EVXAStatus ProgramControlSingle::setLotInformation(EVX_LOTINFO_TYPE lotInfoType,
                                             const char *info)
    {
    d_impl->eal()->EAL_set_lot_information(lotInfoType, info, d_impl->sts());
    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::resetAllLotInformation() 
// 
// 
//
EVXAStatus ProgramControlSingle::resetAllLotInformation()
    {
    d_impl->eal()->EAL_reset_all_lot_information(d_impl->sts());
    return (getStatus());
    }

EVXAStatus ProgramControlSingle::setLotRetest(bool is_retest_lot, const std::vector<int> &retest_hwbins)
    {
    d_impl->eal()->EAL_SetLotRetest(is_retest_lot, retest_hwbins, d_impl->sts());
    return ( getStatus() );
    }

EVXAStatus ProgramControlSingle::getLotRetest(bool &is_retest_lot, std::vector<int> &retest_hwbins)
    {
    d_impl->eal()->EAL_GetLotRetest(is_retest_lot, retest_hwbins, d_impl->sts());
    return ( getStatus() );
    }

EVXAStatus ProgramControlSingle::setLotRetest(bool is_retest_lot, const std::vector<std::string> &retest_binnames)
    {
    d_impl->eal()->EAL_SetLotRetest(is_retest_lot, retest_binnames, d_impl->sts());
    return ( getStatus() );
    }

EVXAStatus ProgramControlSingle::getLotRetest(bool &is_retest_lot, std::vector<std::string> &retest_binnames)
    {
    d_impl->eal()->EAL_GetLotRetest(is_retest_lot, retest_binnames, d_impl->sts());
    return ( getStatus() );
    }

//-h- int ProgramControlSingle::getPerformanceState(EVX_PERFORMANCE_STATE state) 
// 
//       state -
// 
//
int ProgramControlSingle::getPerformanceState(EVX_PERFORMANCE_STATE state)
    {
    int rval = 0;
    d_impl->eal()->EAL_get_performance_state(rval, state, d_impl->sts());
    return (rval);
    }


//-h- EVXAStatus ProgramControlSingle::setPerformanceState(EVX_PERFORMANCE_STATE state,
//                                                   int stateValue) 
// 
//       state      -
//       stateValue -
// 
//
EVXAStatus ProgramControlSingle::setPerformanceState(EVX_PERFORMANCE_STATE state,
                                               int stateValue)
    {
    d_impl->eal()->EAL_set_performance_state(state, stateValue, d_impl->sts());
    return (getStatus());
    }


//-h- const char *ProgramControlSingle::getPerformanceString(EVX_PERFORMANCE_TYPE perfType) 
// 
//       perfType -
// 
//
const char *ProgramControlSingle::getPerformanceString(EVX_PERFORMANCE_TYPE perfType)
    {
    char *rval = 0;
    d_impl->eal()->EAL_get_performance_string(rval, perfType, d_impl->sts());
    d_impl->d_performance = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (d_impl->d_performance);
    }


//-h- EVXAStatus ProgramControlSingle::updatePerformance() 
// 
// 
//
EVXAStatus ProgramControlSingle::updatePerformance()
    {
    d_impl->eal()->EAL_update_performance(d_impl->sts());
    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::profilerStart(int doTc, int doTpa) 
// 
//       doTc  -
//       doTpa -
// 
//
EVXAStatus ProgramControlSingle::profilerStart(int doTpa, int doTc)
    {
    d_impl->eal()->EAL_profiler_start(doTpa, doTc, d_impl->sts());
    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::profilerStop() 
// 
// 
//
EVXAStatus ProgramControlSingle::profilerStop()
    {
    d_impl->eal()->EAL_profiler_stop(d_impl->sts());
    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::profilerTransfer(const char *profileName) 
// 
//       *profileName -
// 
//
EVXAStatus ProgramControlSingle::profilerTransfer(const char *profileName)
    {
    d_impl->eal()->EAL_profiler_transfer((char *)profileName, d_impl->sts());
    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::profilerReset() 
// 
// 
//
EVXAStatus ProgramControlSingle::profilerReset()
    {
    d_impl->eal()->EAL_profiler_reset(d_impl->sts());
    return (getStatus());
    }

EVXAStatus ProgramControlSingle::startNautoProfiling( const char* the_path,
						int         the_program,
						int         the_level,
						int         the_wfc,
						int         the_html,
						WAIT_MODE   waitMode )
{
   if( the_path && the_path[0] ) setProfilerPath( the_path );
   setProfilerMode( the_program ? EVX_PROFILER_PROGRAM : EVX_PROFILER_TEST );
   setProfilerLevel(( boolean )the_level );
   setProfilerWFC(( boolean )the_wfc );
   setProfilerHTML(( boolean )the_html );
   EVXAStatus status = start( waitMode );
   setProfilerMode( EVX_PROFILER_OFF );
   return status;
}

const envDbgData& ProgramControlSingle::ENVDebugOption( int the_nums, const char* the_option[],
                                                  bool the_syntax )
{
   static envDbgData data;
   d_impl->eal()->EAL_ENVDebugOption( the_nums, the_option, the_syntax, data, d_impl->sts() );
   return( data );
}

//-h- int ProgramControlSingle::getProfilerTpaState() 
// 
// 
//
int ProgramControlSingle::getProfilerTpaState()
    {
    int rval = 0;
    d_impl->eal()->EAL_get_profiler_TPA_state(rval, d_impl->sts());
    return (rval);
    }


//-h- EVXAStatus ProgramControlSingle::setProfilerTpaState(int state) 
// 
//       state -
// 
//
EVXAStatus ProgramControlSingle::setProfilerTpaState(int state)
    {
    int tcState = getProfilerTcState();
    
    d_impl->eal()->EAL_set_TPA_TC(state, tcState, d_impl->sts());
    return (getStatus());
    }


//-h- int ProgramControlSingle::getProfilerTcState() 
// 
// 
//
int ProgramControlSingle::getProfilerTcState()
    {
    int rval = 0;
    d_impl->eal()->EAL_get_profiler_TC_state(rval, d_impl->sts());
    return (rval);
    }


//-h- EVXAStatus ProgramControlSingle::setProfilerTcState(int state) 
// 
//       state -
// 
//
EVXAStatus ProgramControlSingle::setProfilerTcState(int state)
    {
    int tpaState = getProfilerTpaState();
    
    d_impl->eal()->EAL_set_TPA_TC(tpaState, state, d_impl->sts());
    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::setProfilerState(int tpaState, int tcState) 
// 
//       tpaState -
//       tcState  -
// 
//
EVXAStatus ProgramControlSingle::setProfilerState(int tpaState, int tcState)
    {
    d_impl->eal()->EAL_set_TPA_TC(tpaState, tcState, d_impl->sts());
    return (getStatus());
    }


//-h- int ProgramControlSingle::getProfilerMode() 
// 
// 
//
EVX_PROFILER_MODE ProgramControlSingle::getProfilerMode()
    {
    EVX_PROFILER_MODE rval = EVX_PROFILER_OFF;
    d_impl->eal()->EAL_get_profiler_mode(rval, d_impl->sts());
    return (rval);
    }


//-h- EVXAStatus ProgramControlSingle::setProfilerMode(int mode) 
// 
//       mode -
// 
//
EVXAStatus ProgramControlSingle::setProfilerMode(EVX_PROFILER_MODE mode)
    {
    d_impl->eal()->EAL_set_profiler_mode(mode, d_impl->sts());
    return (getStatus());
    }


//-h- const char *ProgramControlSingle::getProfilerName() 
// 
// 
//
const char *ProgramControlSingle::getProfilerName()
    {
    char *rval = 0;
    d_impl->eal()->EAL_get_profiler_name(rval, d_impl->sts());
    d_impl->d_profilerName = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (d_impl->d_profilerName);
    }


//-h- const char *ProgramControlSingle::getProfilerPath() 
// 
// 
//
const char *ProgramControlSingle::getProfilerPath()
    {
    char *rval = 0;
    d_impl->eal()->EAL_get_profiler_path(rval, d_impl->sts());
    d_impl->d_profilerPath = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (d_impl->d_profilerPath);
    }

//-h- EVXAStatus ProgramControlSingle::setProfilerName(const char *name) 
// 
//       *name -
// 
//
EVXAStatus ProgramControlSingle::setProfilerName(const char *name)
    {
    d_impl->eal()->EAL_set_profiler_name(name, d_impl->sts());
    return (getStatus());
    }

//-h- EVXAStatus ProgramControlSingle::setProfilerPath(const char *path) 
// 
//       *path -
// 
//
EVXAStatus ProgramControlSingle::setProfilerPath(const char *path)
    {
    d_impl->eal()->EAL_set_profiler_path(path, d_impl->sts());
    return (getStatus());
    }

//-h- booleanProgramControlSingle::getProfilerLevel() 
boolean ProgramControlSingle::getProfilerLevel()
    {
    boolean rval = FALSE;
    d_impl->eal()->EAL_get_profiler_level(rval, d_impl->sts());
    return (rval);
    }

//-h- booleanProgramControlSingle::getProfilerMakecsv() 
boolean ProgramControlSingle::getProfilerMakecsv()
    {
    boolean rval = FALSE;
    d_impl->eal()->EAL_get_profiler_makecsv(rval, d_impl->sts());
    return (rval);
    }


//-h- booleanProgramControlSingle::getProfilerWFC() 
boolean ProgramControlSingle::getProfilerWFC()
    {
    boolean rval = FALSE;
    d_impl->eal()->EAL_get_profiler_wfc(rval, d_impl->sts());
    return (rval);
    }

//-h- booleanProgramControlSingle::getProfilerHTML() 
boolean ProgramControlSingle::getProfilerHTML()
    {
    boolean rval = FALSE;
    d_impl->eal()->EAL_get_profiler_html(rval, d_impl->sts());
    return (rval);
    }

unsigned int ProgramControlSingle::getProfilerPresentation()
    {
    unsigned int rval = FALSE;
    d_impl->eal()->EAL_get_profiler_presentation(rval, d_impl->sts());
    return (rval);
    }

//-h- EVXAStatus ProgramControlSingle::setProfilerLevel() 
EVXAStatus ProgramControlSingle::setProfilerLevel( boolean the_value )
    {
    d_impl->eal()->EAL_set_profiler_level(the_value, d_impl->sts());
    return (getStatus());
    }

//-h- EVXAStatus ProgramControlSingle::setProfilerMakecsv() 
EVXAStatus ProgramControlSingle::setProfilerMakecsv( boolean the_value )
    {
    d_impl->eal()->EAL_set_profiler_makecsv(the_value, d_impl->sts());
    return (getStatus());
    }

//-h- booleanProgramControlSingle::setProfilerWFC() 
EVXAStatus ProgramControlSingle::setProfilerWFC( boolean the_value )
    {
    d_impl->eal()->EAL_set_profiler_wfc(the_value, d_impl->sts());
    return (getStatus());
    }

//-h- booleanProgramControlSingle::setProfilerHTML() 
EVXAStatus ProgramControlSingle::setProfilerHTML( boolean the_value )
    {
    d_impl->eal()->EAL_set_profiler_html(the_value, d_impl->sts());
    return (getStatus());
    }

EVXAStatus ProgramControlSingle::setProfilerPresentation( unsigned int the_value )
    {
    d_impl->eal()->EAL_set_profiler_presentation(the_value, d_impl->sts());
    return (getStatus());
    }

bool ProgramControlSingle::getProfilerEnableStats()
{
  bool rval = FALSE;
  d_impl->eal()->EAL_get_profiler_enable_stats(rval, d_impl->sts());
  return (rval);

}

EVXAStatus ProgramControlSingle::setProfilerEnableStats(bool val)
{
  d_impl->eal()->EAL_set_profiler_enable_stats(val, d_impl->sts());
  return (getStatus());
}

int ProgramControlSingle::getProfilerSampleSize()
{
  int rval = FALSE;
  d_impl->eal()->EAL_get_profiler_sample_size(rval, d_impl->sts());
  return (rval);

}

EVXAStatus ProgramControlSingle::setProfilerSampleSize(int val)
{
  d_impl->eal()->EAL_set_profiler_sample_size(val, d_impl->sts());
  return (getStatus());

}


//-h- bool ProgramControlSingle::getShowAllExecTime()
bool ProgramControlSingle::getShowAllExecTime( void )
{
   bool rval = false;
   d_impl->eal()->EAL_get_ShowAllExecTime( rval, d_impl->sts() );
   return( rval );
}

//-h- bool ProgramControlSingle::setShowAllExecTime()
EVXAStatus ProgramControlSingle::setShowAllExecTime( bool the_value )
{
   d_impl->eal()->EAL_set_ShowAllExecTime( the_value, d_impl->sts() );
   return( getStatus() );
}

// BSB 150549 11-20-2013 TransientDetect support
//-h- bool ProgramControlSingle::getTransientDetect()
bool ProgramControlSingle::getTransientDetect( const char *paramNam )
{
    bool value;
    d_impl->eal()->EAL_get_TransientDetect( paramNam, value, d_impl->sts() );
    return value;
}

// BSB 150549 11-20-2013 TransientDetect support
//-h- bool ProgramControlSingle::setTransientDetect()
EVXAStatus ProgramControlSingle::setTransientDetect( const char *paramNam, bool value )
{
    d_impl->eal()->EAL_set_TransientDetect( paramNam, value, d_impl->sts() );
    return (getStatus());
}

//-h- EVXAStatus ProgramControlSingle::recalibrateTester() 
// 
// 
//
EVXAStatus ProgramControlSingle::recalibrateTester()
    {
    d_impl->eal()->EAL_recalibrate_tester(d_impl->sts());
    return (getStatus());
    }


//-h- int getNumActiveObjects(EVX_ACTIVEOBJECT_TYPE type) 
// 
//       type -
// 
//
int ProgramControlSingle::getNumActiveObjects(EVX_ACTIVEOBJECT_TYPE type)
    {
    int num = 0;
    d_impl->eal()->EAL_get_num_active_objects(num, type, d_impl->sts() );    
    return (num);
    }


//-h- const char *returnActiveObjects(EVX_ACTIVEOBJECT_TYPE type, int activeObject) 
// 
//       type         -
//       activeObject -
// 
//
const char *ProgramControlSingle::returnActiveObjects(EVX_ACTIVEOBJECT_TYPE type, int activeObject)
    {
    static HString objectName;
    char *rval = 0;
    d_impl->eal()->EAL_return_active_objects(rval, type, activeObject, d_impl->sts());
    objectName = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (objectName);
    }


//-h- const char *getActiveObject(EVX_ACTIVEOBJECT_TYPE type) 
// 
//       type -
// 
//
const char *ProgramControlSingle::getActiveObject(EVX_ACTIVEOBJECT_TYPE type)
    {
    static HString objectName;
    char *rval = 0;
    d_impl->eal()->EAL_get_active_object(rval, type, d_impl->sts());
    objectName = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (objectName);
    }


//-h- EVXAStatus setActiveObject(EVX_ACTIVEOBJECT_TYPE type, const char* objectName) 
// 
//       type       -
//       objectName -
// 
//
EVXAStatus ProgramControlSingle::setActiveObject(EVX_ACTIVEOBJECT_TYPE type, const char* objectName)
    {
    d_impl->eal()->EAL_set_active_object(type, objectName, d_impl->sts());
    return (getStatus());
    }


//-h- const char *getSampleFreq() 
// 
// 
//
const char *ProgramControlSingle::getSampleFreq()
    {
    static HString freq;
    char *rval = 0;
    d_impl->eal()->EAL_get_sample_freq(rval, d_impl->sts());
    freq = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (freq);
    }

//-h- const char *getSampleFreqForStream(int dlogIndex) 
// 
// 
//
const char *ProgramControlSingle::getSampleFreqForStream(int dlogIndex)
    {
    static HString freq;
    char *rval = 0;
    d_impl->eal()->EAL_get_sample_freq_for_dlog(dlogIndex, rval, d_impl->sts());
    freq = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (freq);
    }

//-h- EVXAStatus setSampleFreq(const char *freq) 
// 
//       *freq -
// 
//
EVXAStatus ProgramControlSingle::setSampleFreq(const char *freq)
    {
    d_impl->eal()->EAL_set_sample_freq(freq, d_impl->sts());
    return (getStatus());
    }

//-h- EVXAStatus setSampleFreqForStream(int dlogIndex, const char *freq) 
// 
//       *freq -
// 
//
EVXAStatus ProgramControlSingle::setSampleFreqForStream(int dlogIndex, const char *freq)
    {
    d_impl->eal()->EAL_set_sample_freq_for_dlog(dlogIndex, freq, d_impl->sts());
    return (getStatus());
    }


//-h- EVXAStatus setTestIdForStream(int dlogIndex, const char *freq) 
// 
//       *freq -
// 
//
EVXAStatus ProgramControlSingle::setTestIdForStream(int dlogIndex, const char *freq)
{
    d_impl->eal()->EAL_set_testid_for_dlog(dlogIndex, freq, d_impl->sts());
    return (getStatus());
}

//-h- const char *getTestIdForStream(int dlogIndex) 
// 
// 
//
const char *ProgramControlSingle::getTestIdForStream(int dlogIndex, int displayMode)
{
    static HString testid;
    char *rval = 0;
    d_impl->eal()->EAL_get_testid_for_dlog(dlogIndex, displayMode, rval, d_impl->sts());
    testid = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (testid);
}

//-h- EVXAStatus setDatalogFileFreq(int dlogIndex, const char *freq) 
// 
//       *freq -
// 
//
EVXAStatus ProgramControlSingle::setDatalogFileFreq(int dlogIndex, const char *ffreq)
{
    d_impl->eal()->EAL_set_file_freq_for_dlog(dlogIndex, ffreq, d_impl->sts());
    return (getStatus());
}

//-h- const char *getDatalogFileFreq(int dlogIndex) 
// 
// 
//
const char *ProgramControlSingle::getDatalogFileFreq(int dlogIndex, int displayMode)
{
    static HString filefreq;
    char *rval = 0;
    d_impl->eal()->EAL_get_file_freq_for_dlog(dlogIndex, displayMode, rval, d_impl->sts());
    filefreq = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (filefreq);
}


//-h- EVXAStatus setDatalogFileDestination(int dlogIndex, const char* fdest, int DisplayMode) 
// 
//       dlogIndex       for Datalog Index (stream)
//       *fdest -        File destination to set inside DatalogObject 
//
//
EVXAStatus ProgramControlSingle::setDatalogFileDestination(int dlogIndex, const char *fdest)
{
    d_impl->eal()->EAL_set_file_dest_for_dlog(dlogIndex, fdest, d_impl->sts());
    return (getStatus());
}

//-h- const char *getDatalogFileDestination(int dlogIndex, int displayMode) 
// 
//       dlogIndex   -
//       displayMode -
// 
//
const char *ProgramControlSingle::getDatalogFileDestination(int dlogIndex, int displayMode)
    {
    static HString datalogFileDst;
    char *rval = 0;
    d_impl->eal()->EAL_get_file_dest_for_dlog(dlogIndex, displayMode, rval, d_impl->sts());
    datalogFileDst = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (datalogFileDst);
    }

//
EVXAStatus ProgramControlSingle::setDatalogType(int dlogIndex, const char *type)
{
    d_impl->eal()->EAL_set_type_for_dlog(dlogIndex, type, d_impl->sts());
    return (getStatus());
}

//
const char *ProgramControlSingle::getDatalogType(int dlogIndex)
{
    static HString type;
    char *rval = 0;
    d_impl->eal()->EAL_get_type_for_dlog(dlogIndex, rval, d_impl->sts());
    type = rval;
    if (rval) delete [] rval;
    return (type);
}

//-h- const char *getFunctionFailcount() 
// 
// 
//
const char *ProgramControlSingle::getFunctionFailcount()
    {
    static HString failcountValue;
    char *rval = 0;
    d_impl->eal()->EAL_get_function_failcount(rval, d_impl->sts());
    failcountValue = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (failcountValue);
    }


//-h- EVXAStatus setFunctionFailcount(const char *failcountValue) 
// 
//       *failcountValue -
// 
//
EVXAStatus ProgramControlSingle::setFunctionFailcount(const char *failcountValue)
    {
    d_impl->eal()->EAL_set_function_failcount(failcountValue, d_impl->sts());
    return (getStatus());
    }


//-h- const char *getScanFailcount() 
// 
// 
//
const char *ProgramControlSingle::getScanFailcount()
    {
    static HString failcountValue;
    char *rval = 0;
    d_impl->eal()->EAL_get_scan_failcount(rval, d_impl->sts());
    failcountValue = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (failcountValue);
    }


//-h- EVXAStatus setScanFailcount(const char *failcountValue) 
// 
//       *failcountValue -
// 
//
EVXAStatus ProgramControlSingle::setScanFailcount(const char *failcountValue)
    {
    d_impl->eal()->EAL_set_scan_failcount(failcountValue, d_impl->sts());
    return (getStatus());
    }


//-h- const char *getBeforeFailcount() 
// 
// 
//
const char *ProgramControlSingle::getBeforeFailcount()
    {
    static HString failcountValue;
    char *rval = 0;
    d_impl->eal()->EAL_get_before_failcount(rval, d_impl->sts());
    failcountValue = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (failcountValue);
    }


//-h- EVXAStatus setBeforeFailcount(const char *failcountValue) 
// 
//       *failcountValue -
// 
//
EVXAStatus ProgramControlSingle::setBeforeFailcount(const char *failcountValue)
    {
    d_impl->eal()->EAL_set_before_failcount(failcountValue, d_impl->sts());
    return (getStatus());
    }


//-h- const char *getAfterFailcount() 
// 
// 
//
const char *ProgramControlSingle::getAfterFailcount()
    {
    static HString failcountValue;
    char *rval = 0;
    d_impl->eal()->EAL_get_after_failcount(rval, d_impl->sts());
    failcountValue = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (failcountValue);
    }


//-h- EVXAStatus setAfterFailcount(const char *failcountValue) 
// 
//       *failcountValue -
// 
//
EVXAStatus ProgramControlSingle::setAfterFailcount(const char *failcountValue)
    {
    d_impl->eal()->EAL_set_after_failcount(failcountValue, d_impl->sts());
    return (getStatus());
    }


//-h- int getDefaultDatalog() 
// 
// 
//
int ProgramControlSingle::getDefaultDatalog()
    {
    int datalogState = 0;
    d_impl->eal()->EAL_get_default_datalog(datalogState, d_impl->sts());
    return (datalogState);
    }


//-h- EVXAStatus setDefaultDatalog(int onOff, int immBuffer) 
// 
//       onOff     -
//       immBuffer -
// 
//
EVXAStatus ProgramControlSingle::setDefaultDatalog(int onOff, int immBuffer)
    {
    d_impl->eal()->EAL_set_default_datalog(onOff, immBuffer, d_impl->sts());
    return (getStatus());
    }


//-h- int getDefaultDatalogBefore() 
// 
// 
//
int ProgramControlSingle::getDefaultDatalogBefore()
    {
    int datalogState = 0;
    d_impl->eal()->EAL_get_default_datalog_before(datalogState, d_impl->sts());
    return (datalogState);
    }


//-h- const char *getDatalogString(int dlogRow, int dlogCol, int displayMode) 
// 
//       dlogRow     - Dlog index  0-9
//       dlogCol     - 1 for immediate, 2 for buffered, 0 for enable_expr
//       displayMode -
// 
//
const char *ProgramControlSingle::getDatalogString(int dlogRow, int dlogCol, int displayMode)
    {
    static HString datalogString;
    char *rval = 0;
    d_impl->eal()->EAL_get_datalog_string(rval, dlogRow, dlogCol, displayMode, d_impl->sts());// Original returns const char *
    datalogString = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (datalogString);
    }


//-h- EVXAStatus setDatalogString(int dlogRow, int dlogCol, const char *dlogString) 
// 
//       dlogRow     - Dlog index  0-9               
//       dlogCol     - 1 for immediate, 2 for buffered, 0 for enable_expr
//       *dlogString - 
// 
//       setDatalogString(-1, -1, "EXEC_OUTPUT_CHANGE") asserts changes
//
EVXAStatus ProgramControlSingle::setDatalogString(int dlogRow, int dlogCol, const char *dlogString)
    {
    d_impl->eal()->EAL_set_datalog_string(dlogRow, dlogCol, dlogString, d_impl->sts());
    return (getStatus());
    }


//-h- int getNumDatalogs() 
// 
// 
//
int ProgramControlSingle::getNumDatalogs()
    {
    int numDatalogs = 0;
    d_impl->eal()->EAL_get_num_datalogs(numDatalogs, d_impl->sts());
    return (numDatalogs);
    }


//-h- int ProgramControlSingle::getNumDatalogFormats() 
// 
// 
//
int ProgramControlSingle::getNumDatalogFormats()
    {
    int numDatalogFormats = 0;
    d_impl->eal()->EAL_get_num_dlog_format(numDatalogFormats, d_impl->sts());
    return (numDatalogFormats);
    }


//-h- const char *ProgramControlSingle::getDatalogFormat(int number) 
// 
//       number -
// 
//
const char *ProgramControlSingle::getDatalogFormat(int number)
    {
    static HString datalogFormat;
    char *rval = 0;
    d_impl->eal()->EAL_get_dlog_format(rval, number, d_impl->sts());
    datalogFormat = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (datalogFormat);
    }

//-h- int ProgramControlSingle::getNumDatalogAttributes(int row, int column)
// 
//       row -
//       column -
// 
//
int ProgramControlSingle::getNumDatalogAttributes(int column)
    {
    int numDatalogAttributes;
    d_impl->eal()->EAL_get_num_dlog_attributes(numDatalogAttributes, column, d_impl->sts());
    return (numDatalogAttributes);
    }


//-h- const char *ProgramControlSingle::getDlogAttributeString(int row, int column, int attribute)
// 
//       row -
//       column -
//       attribute -
// 
//
const char *ProgramControlSingle::getDlogAttributeString(int column, int attribute)
    {
    static HString attributeString;
    char *rval = 0;
    d_impl->eal()->EAL_get_dlog_attribute_string ( rval, column, attribute, d_impl->sts());
    attributeString = rval;
    if (rval)
        delete [] rval;
    return (attributeString);
    }


// void ProgramControlSingle::setDlogAttribute(int row, int column, int attribute, bool value)
//       row -
//       column -
//       attribute -
//       value -
// 
//
void ProgramControlSingle::setDlogAttribute(int column, int attribute, bool value)
    {
    d_impl->eal()->EAL_set_dlog_attribute ( column, attribute, value, d_impl->sts());
    }


//-h- int getNumEimMethods() 
// 
// 
//
int ProgramControlSingle::getNumEimMethods()
    {
    int numEimMethods = 0;
    d_impl->eal()->EAL_get_num_EIM_methods(numEimMethods, d_impl->sts());
    return (numEimMethods);
    }


//-h- const char *getEimMethod(int number) 
// 
//       number -
// 
//
const char *ProgramControlSingle::getEimMethod(int number)
    {
    static HString eimMethod;
    char *rval = 0;
    d_impl->eal()->EAL_get_EIM_method(rval, number, d_impl->sts());
    eimMethod = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (eimMethod);
    }


//-h- int getNumEimObjects() 
// 
// 
//
int ProgramControlSingle::getNumEimObjects()
    {
    int numObjects = 0;
    d_impl->eal()->EAL_get_num_EIM_objects(numObjects, d_impl->sts());
    return (numObjects);
    }


//-h- const char *getEimObject(int objectNum) 
// 
//       objectNum -
// 
//
const char *ProgramControlSingle::getEimObject(int objectNum)
    {
    static HString objectName;
    char *rval = 0;
    d_impl->eal()->EAL_get_EIM_object(rval, objectNum, d_impl->sts());
    objectName = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (objectName);
    }


//-h- int ProgramControlSingle::getNumCurrentEimMethods(const char *objectName) 
// 
//       *objectName -
// 
//
int ProgramControlSingle::getNumCurrentEimMethods(const char *objectName)
    {
    int numCurrentMethods = 0;
    d_impl->eal()->EAL_get_num_current_EIM_methods(numCurrentMethods,
                                                   (char *)objectName,
                                                   d_impl->sts());
    return (numCurrentMethods);
    }


//-h- EVXAStatus ProgramControlSingle::deleteEimObject(const char *objectName) 
// 
//       *objectName -
// 
//
EVXAStatus ProgramControlSingle::deleteEimObject(const char *objectName)
    {
    d_impl->eal()->EAL_delete_EIM_object((char *)objectName, d_impl->sts());
    return (getStatus());
    }




//-h- const char *getEimSelected(const char *objectName, int eimNum) 
// 
//       eimNum -
// 
//
const char *ProgramControlSingle::getEimSelected(const char *objectName, int eimNum)
    {
    static HString eim;
    char *rval = 0;
    d_impl->eal()->EAL_get_EIM_selected(rval,
                                        (char *)objectName,
                                        eimNum,
                                        d_impl->sts());
    eim = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (eim);
    }


//-h- EVXAStatus ProgramControlSingle::setEimCurrentObject(const char *objectName)
// 
//     *objectName - Name of the EIM Object symbol.
// 
//
EVXAStatus ProgramControlSingle::setEimCurrentObject(const char *objectName)
    {
    d_impl->eal()->EAL_set_EIM_current_object(objectName, d_impl->sts());
    return (getStatus());
    }


//-h- const char * ProgramControlSingle::getEimCurrentObject() 
// 
// 
//
const char *ProgramControlSingle::getEimCurrentObject()
    {
    static HString objectName;
    char *rval = 0;
    d_impl->eal()->EAL_get_EIM_current_object(rval, d_impl->sts());
    objectName = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (objectName);
    }


//-h- const char **ProgramControlSingle::getEimCurrentMethods() 
// 
// 
//
const char **ProgramControlSingle::getEimCurrentMethods()
    {
    const char *currentObject = getEimCurrentObject();
    const int numCurrentMethods = getNumCurrentEimMethods(currentObject);
    
    if (d_impl->d_eimMethodNames)
      {
	for (int ii = 0; ii < d_impl->d_numEimMethodNames; ii++)
	  delete [] d_impl->d_eimMethodNames[ii];
        delete [] d_impl->d_eimMethodNames;
        d_impl->d_eimMethodNames = 0;
      }

    d_impl->d_numEimMethodNames = numCurrentMethods;
    d_impl->d_eimMethodNames = new char*[numCurrentMethods+1];
    d_impl->eal()->EAL_get_EIM_current_methods(d_impl->d_eimMethodNames,
                                               numCurrentMethods,
                                               d_impl->sts());
    d_impl->d_eimMethodNames[numCurrentMethods] = 0;
    
    return ((const char **)d_impl->d_eimMethodNames);
    }


EVXAStatus ProgramControlSingle::insertEim(const char *s1, const char *s2)
    {
    d_impl->eal()->EAL_insert_EIM((char *)s1, (char *)s2, d_impl->sts());
    return (getStatus());
    }


EVXAStatus ProgramControlSingle::deleteEim(const char *s1, const char *s2)
    {
    d_impl->eal()->EAL_delete_EIM((char *)s1, (char *)s2, d_impl->sts());
    return (getStatus());
    }


EVXAStatus ProgramControlSingle::examineEim(const char *s)
    {
    d_impl->eal()->EAL_examine_EIM(s, d_impl->sts());
    return (getStatus());
    }


EVXAStatus ProgramControlSingle::loadEim()
    {
    d_impl->eal()->EAL_load_EIM(d_impl->sts());
    return (getStatus());
    }


EVXAStatus ProgramControlSingle::saveEim()
    {
    d_impl->eal()->EAL_save_EIM(d_impl->sts());
    return (getStatus());
    }


//-h- ON_OFF_TYPE ProgramControlSingle::getSummary(EVX_SUMMARY_TYPE summaryType) 
// 
//       summaryType -
// 
//
ON_OFF_TYPE ProgramControlSingle::getSummary(EVX_SUMMARY_TYPE summaryType)
    {
    boolean rval = FALSE;
    d_impl->eal()->EAL_get_summary(rval, summaryType, d_impl->sts());
    if (rval)
        {
        return EVXA::ON;
        }
    else
        {
        return EVXA::OFF;
        }
    }


//-h- EVXAStatus ProgramControlSingle::setSummary(EVX_SUMMARY_TYPE summaryType,
//                                          ON_OFF_TYPE onOff) 
// 
//       summaryType -
//       onOff       -
// 
//
EVXAStatus ProgramControlSingle::setSummary(EVX_SUMMARY_TYPE summaryType,
                                      ON_OFF_TYPE onOff)
    {
    boolean val;
    if (onOff == EVXA::ON)
        {
        val = TRUE;
        }
    else
        {
        val = FALSE;
        }
    d_impl->eal()->EAL_set_summary(summaryType, val, d_impl->sts());
    return(getStatus());
    }

//-h- EVXAStatus ProgramControlSingle::setSummaryType(EVX_SUMMARY_QA_PROD summaryType) 
// 
//       summaryType - Production, ILQA, or Combined
// 
//
EVXAStatus ProgramControlSingle::setSummaryType(EVX_SUMMARY_QA_PROD summaryType)
    {
    d_impl->eal()->EAL_set_summary_type(summaryType, d_impl->sts());
    return(getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::outputPartialSummary() 
// 
// 
//
EVXAStatus ProgramControlSingle::outputPartialSummary(WAIT_MODE waitMode)
    {
    d_impl->eal()->EAL_output_partial_summary(d_impl->sts());
    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::outputFinalSummary() 
// 
// 
//
EVXAStatus ProgramControlSingle::outputFinalSummary(WAIT_MODE waitMode)
    {
    d_impl->eal()->EAL_output_final_summary(d_impl->sts());
    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::clearPartialSummary() 
// 
// 
//
EVXAStatus ProgramControlSingle::clearPartialSummary(WAIT_MODE waitMode)
    {
    d_impl->eal()->EAL_clear_partial_summary(d_impl->sts());
    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::clearFinalSummary() 
// 
// 
//
EVXAStatus ProgramControlSingle::clearFinalSummary(WAIT_MODE waitMode)
    {
    d_impl->eal()->EAL_clear_final_summary(d_impl->sts());
    return (getStatus());
    }

EVX_LOT_TYPE_SUMMARY ProgramControlSingle::getLotTypeSummary( void )
{
   EVX_LOT_TYPE_SUMMARY lotType = EVX_LOT_SUMMARY;
   d_impl->eal()->EAL_getLotTypeSummary( lotType, d_impl->sts() );
   return lotType;
}

EVXAStatus ProgramControlSingle::setLotTypeSummary( EVX_LOT_TYPE_SUMMARY the_type )
{
   d_impl->eal()->EAL_setLotTypeSummary( the_type, d_impl->sts() );
   return( getStatus() );
}

//-h- const char *ProgramControlSingle::getTestId(EVX_TESTID_TYPE type) 
// 
//       type -
// 
//
const char *ProgramControlSingle::getTestId(EVX_TESTID_TYPE type)
    {
    static HString testId;
    char *rval = 0;
    d_impl->eal()->EAL_get_testID(rval, type, d_impl->sts());
    testId = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (testId);
    }


//-h- EVXAStatus ProgramControlSingle::setTestId(EVX_TESTID_TYPE type, const char *id) 
// 
//       type -
//       *id  -
// 
//
EVXAStatus ProgramControlSingle::setTestId(EVX_TESTID_TYPE type, const char *id)
    {
    d_impl->eal()->EAL_set_testID(type, id, d_impl->sts());

    return (getStatus());
    }


//-h- int ProgramControlSingle::getTestIdInt(EVX_TESTID_INT_TYPE type) 
// 
//       type -
// 
//
int ProgramControlSingle::getTestIdInt(EVX_TESTID_INT_TYPE type)
    {
    int testIdInt = 0;
    d_impl->eal()->EAL_get_testID_int(testIdInt, type, d_impl->sts());

    return (testIdInt);
    }


//-h- EVXAStatus ProgramControlSingle::setTestIdInt(EVX_TESTID_INT_TYPE type, int val) 
// 
//       type -
//       val  -
// 
//
EVXAStatus ProgramControlSingle::setTestIdInt(EVX_TESTID_INT_TYPE type, int val)
    {
    d_impl->eal()->EAL_set_testID_int(type, val, d_impl->sts());
    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::formatNextMajorIdDefault(char *buffer, int bufferLen) 
// 
//       *buffer   -
//       bufferLen -
// 
//
EVXAStatus ProgramControlSingle::formatNextMajorIdDefault(char *buffer, int bufferLen)
    {
    d_impl->eal()->EAL_format_next_major_ID_default(buffer, bufferLen,
                                                    d_impl->sts());
    return (getStatus());
    }


//-h- EVX_TESTID_DATATYPE ProgramControlSingle::getMajorIdType() 
// 
// 
//
EVX_TESTID_DATATYPE ProgramControlSingle::getMajorIdType()
    {
    EVX_TESTID_DATATYPE type = EVX_IllegalType;
    d_impl->eal()->EAL_get_major_ID_type(type, d_impl->sts());

    return (type);
    }


//-h- EVX_TESTID_DATATYPE ProgramControlSingle::getMinorIdType() 
// 
// 
//
EVX_TESTID_DATATYPE ProgramControlSingle::getMinorIdType()
    {
    EVX_TESTID_DATATYPE type = EVX_IllegalType;
    d_impl->eal()->EAL_get_minor_ID_type(type, d_impl->sts());

    return (type);
    }


//-h- EVX_TESTID_INTEGERMODE ProgramControlSingle::getTestIdMode() 
// 
// 
//
EVX_TESTID_INTEGERMODE ProgramControlSingle::getTestIdMode()
    {
    EVX_TESTID_INTEGERMODE mode = EVX_IllegalMode;
    d_impl->eal()->EAL_get_testID_mode(mode, d_impl->sts());

    return (mode);
    }


//-h- EVXAStatus ProgramControlSingle::setTestIdMode(EVX_TESTID_INTEGERMODE mode) 
// 
//       mode -
// 
//
EVXAStatus ProgramControlSingle::setTestIdMode(EVX_TESTID_INTEGERMODE mode)
    {
    d_impl->eal()->EAL_set_testID_mode(mode, d_impl->sts());
    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::insertOpVar(const char *name) 
// 
//       *name -
// 
//
EVXAStatus ProgramControlSingle::insertOpVar(const char *name)
    {
    d_impl->eal()->EAL_insert_OpVar(name, d_impl->sts());

    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::insertOpVar(int row) 
// 
//       row -
// 
//
EVXAStatus ProgramControlSingle::insertOpVar(int row)
    {
    d_impl->eal()->EAL_insert_OpVar_int(row, d_impl->sts());

    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::deleteOpVar(const char *name) 
// 
//       *name -
// 
//
EVXAStatus ProgramControlSingle::deleteOpVar(const char *name)
    {
    d_impl->eal()->EAL_delete_OpVar(name, d_impl->sts());

    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::deleteOpVar(int row) 
// 
//       row -
// 
//
EVXAStatus ProgramControlSingle::deleteOpVar(int row)
    {
    d_impl->eal()->EAL_delete_OpVar_int(row, d_impl->sts());

    return (getStatus());
    }


//-h- int ProgramControlSingle::getNumOpVars() 
// 
// 
//
int ProgramControlSingle::getNumOpVars()
    {
    int numOpVars = 0;
    d_impl->eal()->EAL_num_OpVar(numOpVars, d_impl->sts());

    return (numOpVars);
    }


//-h- OpVarStruct *ProgramControlSingle::getOpVar(const char *name) 
// 
//       *name -
// 
//
OpVarStruct *ProgramControlSingle::getOpVar(const char *name)
    {
    static OpVarStruct *opVar = new OpVarStruct;
    d_impl->eal()->EAL_get_OpVar_Name(opVar, name, d_impl->sts());

    return (opVar);
    }


//-h- OpVarStruct *ProgramControlSingle::getOpVar(int row) 
// 
//       row -
// 
//
OpVarStruct *ProgramControlSingle::getOpVar(int row)
    {
    static OpVarStruct *opVar = new OpVarStruct;
    d_impl->eal()->EAL_get_OpVar_Row(opVar, row, d_impl->sts());

    return (opVar);
    }


//-h- EVXAStatus ProgramControlSingle::setOpVar(const char *name, OpVarStruct *ov) 
// 
//       *name -
//       *ov   -
// 
//
EVXAStatus ProgramControlSingle::setOpVar(const char *name, OpVarStruct *opVar)
    {
    d_impl->eal()->EAL_set_OpVar_Name(name, opVar, d_impl->sts());

    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::setOpVar(int rowID, OpVarStruct *ov) 
// 
//       rowID -
//       *ov   -
// 
//
EVXAStatus ProgramControlSingle::setOpVar(int row, OpVarStruct *opVar)
    {
    d_impl->eal()->EAL_set_OpVar_Row(row, opVar, d_impl->sts());

    return (getStatus());
    }


//-h- OpVarStruct *ProgramControlSingle::getOpVarList() 
// 
// 
//
OpVarStruct *ProgramControlSingle::getOpVarList() 
    {
    int numOpVars;
    d_impl->eal()->EAL_get_OpVar_list(d_impl->d_opVarList,
                                      numOpVars,
                                      d_impl->sts());

    return (d_impl->d_opVarList);
    }


//-h- EVXAStatus ProgramControlSingle::setOpVarList( OpVarStruct *ovlist) 
// 
//       *ovlist -
// 
//
EVXAStatus ProgramControlSingle::setOpVarList(OpVarStruct *opVarList, int length)
    {
    d_impl->eal()->EAL_set_OpVar_list(opVarList, length, d_impl->sts());

    return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::startTool(EVX_Tool tool) 
// 
//       tool - The tool to start (enum is in EVX_Types.hxx).
//
// Returns the status from having envif start the tool that is passed in.
//
EVXAStatus ProgramControlSingle::startTool(EVX_Tool tool, EVXA_LONG wid,
                                     char* tool_name, char* display_name, char* object_name )
    {
    // Set the window id.
    if (wid)
        {
        setWindowId(wid);
        }

    long windowId = getWindowId();
    
    if (windowId == 0)
        {
        d_impl->d_status->set(EVXA::NO_WINDOW_ID, "No window id set.");
        return (d_impl->d_cxn->getStatus());
        }

    // Set the tool name.
    char toolName[ 2048 ] = "";
    if( tool_name && tool_name[0] ) strcpy( toolName, tool_name );

    // Set the display.
    char display[MAXPATHLEN];
    strcpy(display, getDisplay());

    if( display_name && display_name[0] ) strcpy( display, display_name );

    // Set the object name.
    char objectName[ 2048 ] = "";
    if( object_name && object_name[0] ) strcpy( objectName, object_name );

    // Start the tool.
    d_impl->eal()->EAL_spawn_tool(tool, windowId, toolName,
                                  display, objectName, d_impl->sts());

    return (d_impl->d_cxn->getStatus());
    }


//-h- void ProgramControlSingle::printer(char *printer) 
// 
//       *printer -
// 
//
void ProgramControlSingle::printer(char *printer)
    {
    d_impl->d_cxn->d_impl->printer(printer);
    return;
    }


//-h- void ProgramControlSingle::statusCmdf(CMDF_STATUS *status) 
// 
//       *status -
// 
//
void ProgramControlSingle::statusCmdf(CMDF_STATUS *status)
    {
    d_impl->d_cxn->d_impl->statusCmdf(status);
    return;
    }


//-h- void ProgramControlSingle::statusDebug(DEBUG_STATUS *status) 
// 
//       *status -
// 
//
void ProgramControlSingle::statusDebug(DEBUG_STATUS *status)
    {
    d_impl->d_cxn->d_impl->statusDebug(status);
    return;
    }


//-h- void ProgramControlSingle::statusPrinter(PRINTER_STATUS *status) 
// 
//       *status -
// 
//
void ProgramControlSingle::statusPrinter(PRINTER_STATUS *status)
    {
    d_impl->d_cxn->d_impl->statusPrinter(status);
    return;
    }

//-h- void ProgramControlSingle::setTimeout(int time) 
// 
//       time -
// 
//
void ProgramControlSingle::setTimeout(int time)
    {
    d_impl->d_cxn->d_impl->setTimeout(time);
    return;
    }


//-h- EVXAStatus ProgramControlSingle::getStatus() const
// 
// 
//
EVXAStatus ProgramControlSingle::getStatus() const
    {
    return (d_impl->getStatus());
    }


//-h- const char *ProgramControlSingle::getStatusBuffer() const
// 
// 
//
const char *ProgramControlSingle::getStatusBuffer() const
    {
    return (d_impl->getStatusBuffer());
    }


//-h- EVXAStatus ProgramControlSingle::clearStatus() 
// 
// 
//
EVXAStatus ProgramControlSingle::clearStatus()
    {
    return (d_impl->clearStatus());
    }




//-h- EVXAStatus setStartOfWafer(const char * waferId)
//
//    
//
EVXAStatus ProgramControlSingle::setStartOfWafer(const char *waferId)
    {
      d_impl->eal()->EAL_StartOfWafer(waferId, d_impl->sts());
      return (getStatus());
    }



//-h- EVXAStatus setEndOfWafer()
EVXAStatus ProgramControlSingle::setEndOfWafer() 
    {
      d_impl->eal()->EAL_EndOfWafer(d_impl->sts());
      return (getStatus());
    }


//-h- EVXAStatus setStartOfLot()
EVXAStatus ProgramControlSingle::setStartOfLot(const char *lot_id)
    {
      d_impl->eal()->EAL_StartOfLot(lot_id, d_impl->sts());
      return (getStatus());
    }


//-h- EVXAStatus setEndOfLot()
EVXAStatus ProgramControlSingle::setEndOfLot(boolean do_final_summary)
    {
      d_impl->eal()->EAL_EndOfLot(do_final_summary, d_impl->sts());
      return (getStatus());
    }


//-h- EVXAStatus setSelectedSites(int array_size, int * site_array)
//
//
//
EVXAStatus ProgramControlSingle::setSelectedSites(int array_size, int *site_array) 
    {
      d_impl->eal()->EAL_SetSelectedSites(array_size, site_array, d_impl->sts());
      return (getStatus());
    }


//-h- EVXAStatus setLoadedSites(int array_size, int * site_array
//
//
//
EVXAStatus ProgramControlSingle::setLoadedSites(int array_size, int *site_array) 
    {
      d_impl->eal()->EAL_SetLoadedSites(array_size, site_array, d_impl->sts());
      return (getStatus());
    }



//-h- int getNumberOfSelectedSites()
//
//
//
int ProgramControlSingle::getNumberOfSelectedSites() 
   {
   int numberOfSites = 0;
   d_impl->eal()->EAL_GetNumberOfSelectedSites(numberOfSites, d_impl->sts());

   return (numberOfSites);
   }




//-h- int getNumberOfloadedSites()
//
//
//
int ProgramControlSingle::getNumberOfLoadedSites() 
    {
      int numberOfSites = 0;
      d_impl->eal()->EAL_GetNumberOfLoadedSites(numberOfSites, d_impl->sts());

      return (numberOfSites);
    }



//-h- int getNumberOfloadedSitesModule()
//
//
//
int ProgramControlSingle::getNumberOfLoadedSitesModule() 
    {
      int numberOfSites = 0;
      d_impl->eal()->EAL_GetNumberOfLoadedSitesModule(numberOfSites, d_impl->sts());

      return (numberOfSites);
    }



//-h- int * ProgramControlSingle::getSelectedSites()
//
//
//
int *ProgramControlSingle::getSelectedSites() 
    {
      static int numSelectedSites = 0;

      if(numSelectedSites != 0) 
	{
	  delete []d_impl->d_selectedSites;
	  d_impl->d_selectedSites = 0;
	  numSelectedSites = 0;
	}
  
      numSelectedSites = getNumberOfSelectedSites();
      d_impl->d_selectedSites = new int[numSelectedSites];
      d_impl->eal()->EAL_GetSelectedSites(numSelectedSites, 
					d_impl->d_selectedSites,
					d_impl->sts());
 
      return ((int *)d_impl->d_selectedSites);
    }




//-h- int *ProgramControlSingle::getLoadedSites()
//
//
//
int *ProgramControlSingle::getLoadedSites() 
    {
      static int numLoadedSites = 0;

      if(numLoadedSites != 0) 
	{
	  delete []d_impl->d_loadedSites;
	  d_impl->d_loadedSites = 0;
	  numLoadedSites = 0;
	}
  
      numLoadedSites = getNumberOfLoadedSites();
      d_impl->d_loadedSites = new int[numLoadedSites];
      d_impl->eal()->EAL_GetLoadedSites(numLoadedSites, 
					d_impl->d_loadedSites,
					d_impl->sts());
 
      return ((int *)d_impl->d_loadedSites);
    }
   


//-h- int *ProgramControlSingle::getLoadedSitesModule()
//
//
//
int *ProgramControlSingle::getLoadedSitesModule() 
    {
      static int numLoadedSitesM = 0;

      if(numLoadedSitesM != 0) 
	{
	  delete []d_impl->d_loadedSitesM;
	  d_impl->d_loadedSitesM = 0;
	  numLoadedSitesM = 0;
	}
  
      numLoadedSitesM = getNumberOfLoadedSitesModule();
      d_impl->d_loadedSitesM = new int[numLoadedSitesM];
      d_impl->eal()->EAL_GetLoadedSitesModule(numLoadedSitesM, 
					d_impl->d_loadedSitesM,
					d_impl->sts());
 
      return ((int *)d_impl->d_loadedSitesM);
    }
   


//-h- EVXAStatus ProgramControlSingle::setWaferCoords(int array_size, int *site_array, int *x_coord_array, int *y_coord_array)
//
//
//
EVXAStatus ProgramControlSingle::setWaferCoords(int array_size, int *site_array, int *x_coord_array, int *y_coord_array) 
    {
      d_impl->eal()->EAL_SetWaferCoords(array_size, site_array, x_coord_array, y_coord_array, d_impl->sts());
      return (getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::getWaferCoords(int array_size, int *site_array, int *x_coord_array, int *y_coord_array)
//
//
//
EVXAStatus ProgramControlSingle::getWaferCoords(int array_size, int *site_array, int *x_coord_array, int *y_coord_array) 
    {
      d_impl->eal()->EAL_GetWaferCoords(array_size, site_array, x_coord_array, y_coord_array, d_impl->sts());
      return (getStatus());
    }


//------------------------------------------------------------------------------
EVXAStatus ProgramControlSingle::spawning_iostream( EV_IO_TYPE  the_io_type,
                                              const char* the_client,
                                              const char* the_toolname )
{
   if(( the_io_type == EV_IO_TYPE_SOCKET ) &&
      (( the_toolname == 0 ) || ( the_toolname[0] == 0 )))
   {
      d_impl->d_status->set( EVXA::UNKNOWN_TOOL,
                             "No socket base application given for the evxio" );
      return getStatus();
   }

   char  argument[ 4096 ] = "";  // full argument line
   char* argv[ 10 ]       = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   int   argc             = 0;

   if( the_io_type == EV_IO_TYPE_SOCKET )
   {
      argv[ argc ] = new char[ strlen( the_toolname ) + 1 ];
      strcpy( argv[ argc ], the_toolname );
      argc++;
   }
   else
   {
      const char* toolname = "dataviewer";
      argv[ argc ] = new char[ strlen( toolname ) + 1 ];
      strcpy( argv[ argc ], toolname );
      argc++;
   }

   if( the_client && the_client[0] )
   {
      const char* name = "-name";
      argv[ argc ] = new char[ strlen( name ) + 1 ];
      strcpy( argv[ argc ], name );
      argc++;

      argv[ argc ] = new char[ strlen( the_client ) + 1 ];
      strcpy( argv[ argc ], the_client );
      argc++;
   }

   const char* tester_name = d_impl->d_cxn->getName();
   if( tester_name && tester_name[0] )
   {
      const char* sim_tester = "-tester";
      argv[ argc ] = new char[ strlen( sim_tester ) + 1 ];
      strcpy( argv[ argc ], sim_tester );
      argc++;

      argv[ argc ] = new char[ strlen( tester_name ) + 1 ];
      strcpy( argv[ argc ], tester_name );
      argc++;
   }

   if (strncmp(argv[0], "dataviewer", 10) == 0)
   {
       int head_num = d_impl->d_cxn->getHead();
       if (head_num >= 0)
       {
           char head_str[3];
           sprintf(head_str, "%d", head_num);
           
           const char* sim_head = "-head";
           argv[ argc ] = new char[ strlen( sim_head ) + 1 ];
           strcpy( argv[ argc ], sim_head );
           argc++;

           argv[ argc ] = new char[ strlen( head_str ) + 1 ];
           strcpy( argv[ argc ], head_str );
           argc++;
       }
   }

   argv[ argc ] = 0;
   EVXAStatus status      = EVXA::OK;
   
   // always start optool default dataViewers locally, NOT through envif!
   // (Otherwise they may show up on the wrong display - SPR LTXun04707)
   if(the_io_type == EV_IO_TYPE_DATAVIEWER
      && (strstr(the_client, "DataViewerDefault") == the_client))
   {
       clearStatus();
       pid_t pid;
       status = EVXASingle::startTool( argv, &pid );
   }
   else
   {
       strcpy(argument, argv[0]);
       for (int i = 1; i < argc; i++)
       {
           strcat(argument, " ");
           strcat(argument, argv[i]);
       }

       int        prog_loaded = isProgramLoaded();
       if( prog_loaded )    // program is loaded already -- so envif is running
           status = startTool( EVX_dataviewer, 1, argument );

       if( !prog_loaded || ( prog_loaded && ( status != EVXA::OK ) &&
                             !isProgramLoaded() ))   // envif is not running
       {
           clearStatus();
           pid_t pid;
           status = EVXASingle::startTool( argv, &pid );
       }
   }

   for( int ii = 0; ii < argc; ii++ ) delete[] argv[ ii ];

   if( status != EVXA::OK )
      ( d_impl->sts() ).error( STS_ERROR, d_impl->d_cxn->getStatusBuffer() );

   return status;
} // ProgramControlSingle::spawning_iostream */

EVXAStatus ProgramControlSingle::addClient( char*             the_client,
                                      EV_IO_TYPE        the_io_type,
                                      EV_IO_FLUSH       the_flush_type,
                                      EVXA_ULONG        the_stream_list,
                                      char*             the_socket_path,
                                      const char        the_display_name[] )
{
   // add client to evxio -- if successful and need to spawn dv or apps, spawn.
   // If unable to spawn, delete the client from evxio.
   if( d_impl->d_cxn->addClient( the_client, the_io_type,
                                 the_flush_type,
                                 the_stream_list,
                                 the_socket_path,
                                 the_display_name ) != EVXA::OK )
      ( d_impl->sts() ).error( STS_ERROR, d_impl->d_cxn->getStatusBuffer() );

   else
   {
      EVXAStatus status = EVXA::OK;
      if(( the_io_type == EV_IO_TYPE_DATAVIEWER ) || ( the_io_type == EV_IO_TYPE_SOCKET ))
      {
         status = spawning_iostream( the_io_type, the_client, the_socket_path );
         if( status != EVXA::OK )
         {
            clearStatus();
            d_impl->d_cxn->deleteClient( the_client, the_io_type );
            return status;
         }
      }

      if(( status == EVXA::OK ) && isProgramLoaded() &&
         ( strstr(the_client, "DataViewerDefault") != the_client ) )
          d_impl->eal()->EAL_addClient( the_client, the_io_type, d_impl->sts());
   }

   return( d_impl->d_cxn->getStatus() );
} // ProgramControlSingle::addClient */

// Alternate version to be used when client names may contain system and/or
// environment variables to be translated.  The translated client name is
// passed back in the "client_name" argument.  This version also allows the
// caller to specify whether an existing file should be backed up or just
// overwritten.
EVXAStatus ProgramControlSingle::addClient( char*             the_client,
                                      EV_IO_TYPE        the_io_type,
                                      EV_IO_FLUSH       the_flush_type,
                                      EVXA_ULONG        the_stream_list,
                                      char*             the_socket_path,
                                      const char        the_display_name[],
                                      char*&            client_name,
                                      boolean           create_backup )
{ 
   EVXAStatus status = EVXA::OK;
   char backup_name[MAXPATHLEN+1];
   boolean backup_done = FALSE;

   // Translate/format the client buffer. If the_client
   // to be translated is NULL, assume that client name 
   // contains the pre-translated client name.
   if(the_client)
     client_name = translate_expr_string(the_client);

   if (*client_name == '\0')   // translated string is empty
   {
       d_impl->d_status->set( EVXA::BAD_STATUS,
                             "Invalid client name" );
       status = getStatus();
   }
   else if (the_io_type == EV_IO_TYPE_FILE)
   {
       // This file checking and backup code should probably be moved to
       // evxio/fileio to avoid duplication (e.g. in optool/ss_streams.cxx).
       
       // if backup flag set, check to see if the file already exists and back 
       // it up, otherwise just go ahead and overwrite it...

       if (create_backup)
       {
           if (strlen(client_name) <= (MAXPATHLEN - 7))
           {
               if (access(client_name, F_OK) == 0)
               {
                   int count = 1;

                   do
                   {
                       sprintf(backup_name, "%s.bak.%02d", client_name, count++);
                   }
                   while(access(backup_name, F_OK) == 0);

                   if(rename(client_name, backup_name) != 0)
                   {
                       char szError[1024];
                       d_impl->d_status->set( EVXA::BACKUP_FAILED,
                                              "Unable to create backup file: %s",
                                              strerror_r(errno, szError, 1024));
                       status = getStatus();
                   }
                   else
                       backup_done = TRUE;
               }
           }
           else
           {
               d_impl->d_status->set( EVXA::BACKUP_FAILED,
                                      "Unable to create backup for file %s",
                                      client_name);
               status = getStatus();
           }
       }
   }
   if (status == EVXA::OK)
   {
       // call the original version of addClient with the new name...
       status = addClient( client_name,
                           the_io_type,
                           the_flush_type,
                           the_stream_list,
                           the_socket_path,
                           the_display_name );
       
       if (status == EVXA::OK && backup_done)
       {
           d_impl->d_status->set( EVXA::BACKUP_OK,
                                  "Created backup file %s",
                                  backup_name);
       }
   }
   return status;
} // ProgramControlSingle::addClient */

EVXAStatus ProgramControlSingle::delClient( char*       the_client,
                                      EV_IO_TYPE  the_io_type )
{
   pid_t pid = ( pid_t )d_impl->d_cxn->getClientPid( the_client, the_io_type );
   if( d_impl->d_cxn->deleteClient( the_client, the_io_type ) != EVXA::OK )
      ( d_impl->sts() ).error( STS_ERROR, d_impl->d_cxn->getStatusBuffer() );
   else
   {
      if(( the_io_type == EV_IO_TYPE_DATAVIEWER ) || ( the_io_type == EV_IO_TYPE_SOCKET ))
         if( pid && ( EVXASingle::killTool( pid ) != EVXA::OK ))
            ( d_impl->sts() ).error( STS_ERROR, d_impl->d_cxn->getStatusBuffer() );

      if( isProgramLoaded())
         d_impl->eal()->EAL_delClient( the_client, the_io_type, d_impl->sts());
   }

   // If this was an STDF dlog file opened with a temporary extension ("_open"), we need to
   // rename it.
   // Admittedly, handling special cases like this in a low-level library method is pretty
   // ugly, but that's the only way we can be sure that the file will be properly renamed
   // even if the client delete isn't the result of a dlog event (for example, if it's
   // deleted automatically on program unload).

   if (the_io_type == EV_IO_TYPE_FILE)
   {
       char *suffix = strrchr(the_client, '.');
       int len = strlen(the_client);

       if (len > MAXPATHLEN)
           len = MAXPATHLEN;

       if (suffix
           && (len > 9)
           && ((strncmp(suffix, ".std", 4) == 0) || (strncmp(suffix, ".txt", 4) == 0))
           && (strncmp(&the_client[len - 5], "_open", 5) == 0))
       {
           char final_fname[MAXPATHLEN+1];
           strncpy(final_fname, the_client, len);
           final_fname[len-5] = '\0';  // truncate the "_open"

           // back-up the file if it already exists...
           if(access(final_fname, F_OK) == 0)
           {
               char backup_name[MAXPATHLEN+1];
               int count = 1;

               // Make sure there's enough room to add the backup suffix...
               if (strlen(final_fname) <= (MAXPATHLEN - 7))
               {
                   do
                   {
                       sprintf(backup_name, "%s.bak.%02d", final_fname, count++);
                   }
                   while(access(backup_name, F_OK) == 0);
           
                   if(rename(final_fname, backup_name) != 0)
                   {
                       char szError[1024];
                       d_impl->d_status->set( EVXA::BACKUP_FAILED,
                                              "Unable to create backup file: %s",
                                              strerror_r(errno, szError, 1024));
                   }
               }
               else  // Backup file name too long...
               {
                   d_impl->d_status->set( EVXA::BACKUP_FAILED,
                                          "Unable to create backup for file %s",
                                          final_fname);
               }
           }

           if(rename(the_client, final_fname) != 0)
           {
               char szError[1024];
               d_impl->d_status->set( EVXA::BAD_STATUS,
                                      "Unable to save file %s: %s",
                                      final_fname, strerror_r(errno, szError, 1024));
           }
       }
   }
   return( getStatus() );
} // ProgramControlSingle::delClient */


//-h- EVXAStatus ProgramControlSingle::readln(const char *prompt, const int reply_size, char *reply)
//
//	prompt     - message to printout to stdout and ocsout streams
//      reply_size - size of the reply buffer
//	reply      - the response from dataviewer/qterm etc. will be copied
//                   into this buffer. The caller must allocate the buffer.
//	
//
EVXAStatus ProgramControlSingle::readln(const char *prompt, const int reply_size, char *reply)
    {

    d_impl->d_cxn->readln(prompt, reply_size, reply);
    return (d_impl->d_cxn->getStatus());
    
    }

//-h- EVXAStatus TestheadConnection::writeln(long unsigned int streamList,
//                                           const char *format, ...)
//
//	streamList - list of streams to write into
//      format     - var arg message to write into the specified streams
//	
//
EVXAStatus ProgramControlSingle::writeln(EVXA_ULONG streamList, const char *format, ...)
{
    if (!format)
    {   d_impl->d_status->set(EVXA::ILLEGAL_NULL_PTR, "ProgramControlSingle::writeln(): NULL format parameter");
        return getStatus();
    }
    const size_t buf_len = BUFSIZ; // alias in case we ever want to increase the buffer size 
    char buf[buf_len];
    va_list ap;
    va_start(ap, format);
    int n = vsnprintf(buf, buf_len, format, ap);
    va_end(ap);
    if (n < 0)
    {   d_impl->d_status->set(EVXA::EVXIO_ERR, "ProgramControlSingle::writeln(): Formatting error", n);
        return getStatus();
    }
    if ((size_t)n >= buf_len)
    {   d_impl->d_status->set(EVXA::EVXIO_ERR, "ProgramControlSingle::writeln(): Truncated: writing %d chars; max is %d chars", n, buf_len-1);
    }
    return d_impl->d_cxn->writestr(streamList, buf);
}

EVXAStatus ProgramControlSingle::prepend_LTXPATH( char* the_path )
{
   d_impl->eal()->EAL_prepend_LTXPATH( the_path, d_impl->sts() );
   return( getStatus() );
} // ProgramControlSingle::prepend_LTXPATH */

//-h- EVXAStatus ProgramControlSingle::setFaultCheck(int state)
//
//    Sets the state of the fault check in shared memory.
//    Also, returns the status of the command.
//
EVXAStatus ProgramControlSingle::setFaultCheck(int state)
    {
    d_impl->eal()->EAL_SetFaultCheck(state, d_impl->sts());
    return(getStatus());
    }

//-h- int  ProgramControlSingle::getFaultCheck(void) const
//
//    Returns the state of the fault check setting in shared memory
//
int ProgramControlSingle::getFaultCheck(void) const
    {
    boolean state = 0;
    d_impl->eal()->EAL_GetFaultCheck(state, d_impl->sts());
    return (state);
    }

#ifdef UNUSED_CADENCE
//-h- void  ProgramControlSingle::raiseCadenceDebugger(void)
//
//    OUCH! This is an extremely ugly hack to allow LED to be deiconified.
//    Opens a direct socket connection to LED and sends the command to raise
//    its window.  We shouldn't be directly connecting to LED here, but this
//    will have to do until we can find a cleaner way (that works!) to get the
//    command there (routing it through nicif or whatever).  This function has
//    been included in the ProgramControlSingle class because LED will normally only
//    be running when a program is loaded.
//
void ProgramControlSingle::raiseCadenceDebugger(void)
    {
    SOCK_IPC led_socket;
    int head = d_impl->d_cxn->getHead();
    LTXService service = getCadenceSer(head);
    IPC_MSG msg;
    STS sts;
    const char* tester_name = d_impl->d_cxn->getName();
    if( tester_name && tester_name[0] )
        {
        led_socket.setup((char *)tester_name, service, sts);;
        if (sts.ok())
            {
            msg.write_msg(&led_socket, getCadenceDev(head), POP_PROC, head,
                          STS_OK, sts);
            msg.close_write(sts);
            led_socket.close();
            }
        }
    }
#endif // UNUSED_CADENCE


//-h- EVXAStatus ProgramControlSingle::executeTestFlow(evo_flow_entry_point flow_entry_point)
//
//  executes the flow_entry_point subflow of current main flow.
//  This version of executeFlow supports datalog/binning.
//
EVXAStatus ProgramControlSingle::executeTestFlow(evo_flow_entry_point flow_entry_point, WAIT_MODE waitMode)
    {
    d_impl->eal()->EAL_execute_test_flow(flow_entry_point, d_impl->sts());
    return(getStatus());
    }


//-h- EVXAStatus ProgramControlSingle::executeFlow(evo_flow_entry_point flow_entry_point)
//
//  executes the flow_entry_point subflow of current main flow.
//  Used for Cadence compatibility.
//
EVXAStatus ProgramControlSingle::executeFlow(evo_flow_entry_point flow_entry_point, WAIT_MODE waitMode)
    {
    d_impl->eal()->EAL_execute_flow(flow_entry_point, d_impl->sts());
    return(getStatus());
    }

//-h- EVXAStatus ProgramControlSingle::executeFlowWithReset(evo_flow_entry_point flow_entry_point)
//
//  executes the flow_entry_point subflow of current main flow.
//  Used for Cadence compatibility. The executeFlow function that executes by MINIDIAG is not 
//  doing the system reset. To solve the problem, added new function similar to executeFlowWithReset 
//  function with system_reset.

EVXAStatus ProgramControlSingle::executeFlowWithReset(evo_flow_entry_point flow_entry_point, WAIT_MODE waitMode)
    {
    d_impl->eal()->EAL_execute_flow_with_reset(flow_entry_point, d_impl->sts());
    return(getStatus());
    }

//------------------------------------------------------------------------------
EVXAStatus ProgramControlSingle::SetForcePatternReload( boolean the_new_value,
                                                  boolean the_flow_level_scope )
{
   d_impl->eal()->EAL_SetForcePatternReload( the_new_value,
                                             the_flow_level_scope,
                                             d_impl->sts() );
   return getStatus();
}

//------------------------------------------------------------------------------
EVP_OverrideMode ProgramControlSingle::GetForcePatternReload( boolean the_flow_level_scope )
{
   EVP_OverrideMode mode = EVP_NoState;
   d_impl->eal()->EAL_GetForcePatternReload( mode, the_flow_level_scope,
                                             d_impl->sts() );
   return mode;
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControlSingle::SetSkipPatternLoad( boolean the_new_value )
{
   d_impl->eal()->EAL_SetSkipPatternLoad( the_new_value,
                                          d_impl->sts() );
   return getStatus();
}

//------------------------------------------------------------------------------
int ProgramControlSingle::GetSkipPatternLoad( void )
{
   boolean rval = FALSE;
   d_impl->eal()->EAL_GetSkipPatternLoad( rval, d_impl->sts() );
   return rval ? 1 : 0;
}

//------------------------------------------------------------------------------
//-h- EVXAStatus sendConnectEimProc(int port_number, char *eim_name)
//
//    wrapper for EIM_PROC_CLIENT RPC
//
EVXAStatus ProgramControlSingle::sendConnectEimProc(int port_number, char *eim_name)
{
  //try to connect to EIM_Proc
  if (d_impl->d_eimproc == NULL) 
    {
      STS sts;
      d_impl->d_eimproc = new EIM_PROC_CLIENT((char *)d_impl->d_cxn->getName(), d_impl->d_cxn->getHead(),sts);
      if (!sts.ok())
	{
	  fprintf(stderr, "sendConnectEImProc function failed\n");
	  delete d_impl->d_eimproc;
	  d_impl->d_eimproc = NULL;
	}
    }    
  
  if (d_impl->d_eimproc)
    d_impl->d_eimproc->sendConnectEimProc(port_number,eim_name,d_impl->sts());
  else
    (d_impl->sts()).error(STS_ERROR,"EIM_Proc doesn't seem to be running.\n");
  return (getStatus());
    
}

//-h- EVXAStatus sendExtIntfCommand(ExtIntfPort port_type, int address, char *commandData,
//                                 int responseNeeded, int fid)
//
//    wrapper for EIM_PROC_CLIENT RPC	
//
EVXAStatus ProgramControlSingle::sendExtIntfCommand(ExtIntfPort port_type, int address, char *commandData,
					      int responseNeeded, int fid)
{
  //try to connect to EIM_Proc
  if (d_impl->d_eimproc == NULL) 
    {
      STS sts;
      d_impl->d_eimproc = new EIM_PROC_CLIENT((char *)d_impl->d_cxn->getName(), d_impl->d_cxn->getHead(),sts);
      if (!sts.ok())
	{
	  delete d_impl->d_eimproc;
	  d_impl->d_eimproc = NULL;
	}
    }

  if (d_impl->d_eimproc)
    d_impl->d_eimproc->sendExtIntfCommand(port_type,address,commandData,responseNeeded,fid,d_impl->sts());
  else
    (d_impl->sts()).error(STS_ERROR,"EIM_Proc doesn't seem to be running.\n");
  return (getStatus());
	
}

//-h- EVXAStatus getExtIntfData(ExtIntfPort port_type, int address, char *responseData, int fid)
//
//    wrapper for EIM_PROC_CLIENT RPC	    
//
EVXAStatus ProgramControlSingle::getExtIntfData(ExtIntfPort port_type, int address, char *responseData, int fid)
{
  //try to connect to EIM_Proc
  if (d_impl->d_eimproc == NULL) 
    {
      STS sts;
      d_impl->d_eimproc = new EIM_PROC_CLIENT((char *)d_impl->d_cxn->getName(), d_impl->d_cxn->getHead(),sts);
      if (!sts.ok())
	{
	  delete d_impl->d_eimproc;
	  d_impl->d_eimproc = NULL;
	}
    }

  if (d_impl->d_eimproc)
    d_impl->d_eimproc->getExtIntfData(port_type,address,responseData, fid,d_impl->sts());
  else
    (d_impl->sts()).error(STS_ERROR,"EIM_Proc doesn't seem to be running.\n");
  return (getStatus());
    
}


//-h-int ProgramControlSingle::isEnvisionProgramChanged()
// 
// checks to see if the test program has changed
//
int ProgramControlSingle::isEnvisionProgramChanged()
    {
    BOOL changeOccured = NO;
    d_impl->eal()->EAL_check_program_changed(changeOccured, d_impl->sts());
    return changeOccured ? 1 : 0;
    }


//-h- EVXAStatus sendObjmanAbort(EVX_OBJMAN_ABORT_TYPE obj_action)
//
//    send an abort command to ObjectManager	    
//
EVXAStatus ProgramControlSingle::sendObjectmanAbort(EVX_OBJMAN_ABORT_TYPE obj_action)
{
  d_impl->eal()->EAL_objman_abort((int)obj_action, d_impl->sts());
  return(getStatus());
}


//-h- EVXAStatus returnExitCode()
//
//    if we still have the pointer to the internal state notification, then
//    return the tcif exit code, otherwise fall back to getStatus()    
//
EVXAStatus ProgramControlSingle::returnExitCode(BOOL raw_data)
{

  if ( raw_data && d_impl->d_exit_code)
      return ( (EVXAStatus) d_impl->d_exit_code );
  else if ( !raw_data && d_impl->d_exit_code )
      return ( EVXASingle::getExitCode(d_impl->d_exit_code) );
  else
     return (getStatus());
}

//-h- char * ProgramControlSingle::GetBinName(int soft_bin_num)
//
// returns the bin name of a given software bin number.
// If multiple bin names correspond to a given bin number
// then the bin names are semicolin delimited.
const char * ProgramControlSingle::GetBinName(int soft_bin_num)
{
  static HString bin_name;
  char *rval = 0;

  d_impl->eal()->EAL_get_bin_name(rval, soft_bin_num, d_impl->sts());
  if (rval)
    {
      bin_name = rval;
      delete [] rval;
    }
  else
    bin_name = "";

  return bin_name;
}


//-h- int ProgramControlSingle::GetMaxBinObjects()
//
// returns the maximum bin objects.
// This is used in getting the bin info .

int ProgramControlSingle::GetMaxBinObjects()
{
    int bin_objects = 0;
    d_impl->eal()->EAL_get_max_bin_objects(bin_objects,d_impl->sts());
    return bin_objects;
}


//-h- EVXAStatus ProgramControlSingle::GetBinInfo()
//
// returns the bin information.

EVXAStatus ProgramControlSingle::GetBinInfo(ProgramControlBinInfoStruct *&binPtr)
{
     static struct ProgramControlBinInfoStruct binInfo;
     clearStatus();
     
     if (binInfo.d_no_bin_objs != 0) {
       if(binInfo.d_bin_name)
	 {
	   for(int ii=0;ii < binInfo.d_no_bin_objs;ii++)
              {
                  if (binInfo.d_bin_name[ii])
                  {
                      delete  [] binInfo.d_bin_name[ii];
                      binInfo.d_bin_name[ii]=NULL;
                  }
              }
	   delete [] binInfo.d_bin_name;
	 }

       if(binInfo.d_bin_count)
	 {
	   delete [] binInfo.d_bin_count;
	   binInfo.d_bin_count= NULL;
	 }
     
       if(binInfo.d_hwbin)
	 {
	   delete [] binInfo.d_hwbin;
	   binInfo.d_hwbin = NULL; 
	 }

       if(binInfo.d_swbin)
	 {
	   delete [] binInfo.d_swbin;
	   binInfo.d_swbin = NULL;
	 }

       if(binInfo.d_bin_type)
	 {
	   for(int jj=0; jj < binInfo.d_no_bin_objs;jj++)
             {
                 if (binInfo.d_bin_type[jj])
                 {
                     delete  [] binInfo.d_bin_type[jj];
                     binInfo.d_bin_type[jj]=NULL;
                 }
	     }
	   delete [] binInfo.d_bin_type;
	 }
     }

     // Get the number of bin objects and create new binInfo.
     binInfo.d_no_bin_objs = GetMaxBinObjects();
     if (getStatus() != EVXA::OK)
         return (getStatus());

     clearStatus();
     binInfo.d_bin_name = new char*[binInfo.d_no_bin_objs];
     binInfo.d_bin_count = new int[binInfo.d_no_bin_objs];
     binInfo.d_hwbin = new int[binInfo.d_no_bin_objs];
     binInfo.d_swbin = new int[binInfo.d_no_bin_objs];
     binInfo.d_bin_type = new char*[binInfo.d_no_bin_objs];

     for (int i =0;i< binInfo.d_no_bin_objs;i++) //Arrays initialized to a default NULL
     {
	 binInfo.d_bin_name[i] = NULL; // will be created in EAL_get_bin_info()
	 binInfo.d_bin_count[i] = -1;
	 binInfo.d_hwbin[i] = -1;
	 binInfo.d_swbin[i] = -1;
	 binInfo.d_bin_type[i] = NULL; // will be created in EAL_get_bin_info()
     }
    
     //call the function
      d_impl->eal()->EAL_get_bin_info(binInfo.d_no_bin_objs,binInfo.d_bin_name, binInfo.d_bin_count,binInfo.d_hwbin, binInfo.d_swbin, binInfo.d_bin_type, d_impl->sts());

     //assign local to the binPtr
     binPtr = &binInfo;

     return (getStatus());
}

//-h- bool ProgramControl::GetBinCounts(const std::string &bin_name, const unsigned long site, 
//                                      unsigned long &count, unsigned long &totalCount)
//
//			if site==0 then binCount is for all sites
//
bool ProgramControlSingle::getBinCounts(const std::string &bin_name, const EVXA_ULONG site, 
                                  EVXA_ULONG &count, EVXA_ULONG &totalCount)
{
    bool result = false;
    unsigned int countint, totalCountint;
    result = d_impl->eal()->EAL_get_bin_counts(bin_name, site, countint, totalCountint, 
					       d_impl->sts());
    count = countint;
    totalCount = totalCountint;
    return result;	
}


//-h- int ProgramControlSingle::VerifyPattern(char *pat_name)
//
// This function takes in a pattern name as an argument and returns
// the status of that pattern after running a pattern verify on it.
// -1 = Function call failed
// 0 = Pattern loaded corectly 
// 1 = Pattern not loaded correctly
// 2 = Pattern not loaded.
//
// setupProgramControlSingleWaitData() needs to be called before this in ProgramControl.
// getProgramControlSingleWaitData() needs to be called after this in ProgramControl..
int ProgramControlSingle::VerifyPattern(const char *pat_name,boolean enable_log)
{
    d_impl->eal()->EAL_verify_pattern(pat_name, enable_log , d_impl->sts());
    return 1;
}

///////////////////////////////////////////////////////////////////// 
//-h- int ProgramControlSingle::VerifyPatterns(boolean enable_log)
//
// This function runs pattern verify on all loaded patterns.
// Uses StateNotification to return result since this call can take
// a long time.
// -1 = function call failed
// 0 = All patterns loaded correctly
// 1 = At least one pattern not loaded correctly.
// 2 = Found no loaded patterns.
//
// setupProgramControlSingleWaitData() needs to be called before this in ProgramControl.
// getProgramControlSingleWaitData() needs to be called after this in ProgramControl..
///////////////////////////////////////////////////////////////////// 

int ProgramControlSingle::VerifyPatterns(boolean enable_log)
{
    d_impl->eal()->EAL_verify_patterns(enable_log, d_impl->sts());

    return 1;
}


///////////////////////////////////////////////////////////////////// 
//-h- int ProgramControlSingle::GetNumLoadedPatterns()
//
// This function returns the total number of loaded patterns.
//
///////////////////////////////////////////////////////////////////// 

int ProgramControlSingle::GetNumLoadedPatterns()
{
    int num_loaded_pats = -1;
    d_impl->eal()->EAL_get_num_loaded_patterns(num_loaded_pats,d_impl->sts());
    return num_loaded_pats;
}

///////////////////////////////////////////////////////////////////// 
//-h- int ProgramControlSingle::GetLoadedPatterns()
//
// This function returns the total number of loaded patterns.
//
///////////////////////////////////////////////////////////////////// 

const char** ProgramControlSingle::GetLoadedPatterns()
{
  if (d_impl->d_loaded_patterns)
  {
     for(int ii=0; ii< d_impl->d_num_loaded_patterns; ii++)
     {
       delete[]  d_impl->d_loaded_patterns[ii];
    }
     delete [] d_impl->d_loaded_patterns;
  }
  int num_loaded_pats = GetNumLoadedPatterns();
  d_impl->d_num_loaded_patterns = num_loaded_pats;
  d_impl->d_loaded_patterns = new char*[num_loaded_pats];
  
  for(int j= 0; j < num_loaded_pats; j++)
  {
     d_impl->d_loaded_patterns[j] = new char[BUFSIZ];
     d_impl->d_loaded_patterns[j][0] = '\0';
  }
  //Call the EAL function
  d_impl->eal()->EAL_get_loaded_patterns(num_loaded_pats, d_impl->d_loaded_patterns, d_impl->sts());
  return ((const char **)(d_impl->d_loaded_patterns));
}



//-h- char * ProgramControlSingle::translate_expr_string(char *)
//
// This function takes in a pointer to the client variable and translates it 
// appropriately, returning a pointer to the translated string (static local buffer)

char* ProgramControlSingle::translate_expr_string(char* the_client)
{
  const char *TESTPROGDATA = "TestProgData.";
  
  static char client_buffer[MAXPATHLEN+1];
  char expr_name[MAXPATHLEN+1];
  char scratch_buffer[MAXPATHLEN+1];
  
  char* ptr1 = client_buffer;
  char* ptr2 = NULL;
  const char *expr = NULL; 

  int diff = 0;

  strncpy(client_buffer, the_client, MAXPATHLEN);
  client_buffer[MAXPATHLEN] = '\0';

  // SPR 94186: Support working directory (".") translations at this level
  if((client_buffer[0] == '.') && (expr = getenv("PWD")))
    {
      strcpy(scratch_buffer, &client_buffer[1]);
      sprintf(client_buffer, "%s%s", expr, scratch_buffer);
    }
  
  // Check for '${variable}' strings and translate as needed
  while((ptr1 = strstr(client_buffer, "${")))
    {
      ptr2 = strstr(ptr1, "}");

      // The input has a "${", but no trailing "}". Bail!
      if(ptr2 == NULL)
        {
          fprintf(stderr, "WARNING: Found '${' but missing trailing '}' in string translation.(ltx/evxa)\n");
          break;
        }

      // Grab the expr name
      if (ptr2 > ptr1)
        diff = (ptr2 - ptr1);
      else
        diff = (ptr1 - ptr2);
      
      diff = diff - 2;  // Ignore the "${" characters
      strncpy(expr_name, ptr1+2, diff);
      expr_name[diff] = '\0';      

      // Expression values can only be queried if a program is loaded.
      clearStatus();
      if (isProgramLoaded())
        {
          clearStatus();
          // First, see if this is a normal expression.
          expr = (char*)getExpression(expr_name, EVX_SHOW_VALUE);
          if (!expr || *expr == '\0')
            {
              // getExpression failed.  Now try it with the "TestProgData." prefix...
              sprintf(scratch_buffer, "%s%s", TESTPROGDATA, expr_name);
              expr = (char*)getExpression(scratch_buffer, EVX_SHOW_VALUE);
            }
        }
      
      if (!expr || *expr == '\0')
        {
          // getExpression failed again.  See if the string is an environment variable...
          expr = getenv(expr_name);
        }	      
      
      // Hack alert!! This function is usually called via UserDlog.evso/evtc. 
      // In this scope, HEAD is not defined as an env variable, although the
      // cals/chks still use $HEAD in their expression string. Since we only 
      // support 1 head moving forward, set this to 1 always.
      if(!expr && strcmp(expr_name, "HEAD")==0)
        expr = "1";
      
      // Copy the converted contents into the translated buffer
      sprintf(scratch_buffer, "%s%s", expr ? expr : "", (ptr2+1));
      strcpy(ptr1, scratch_buffer);

      ptr1 = strstr(client_buffer, "${");      
    }

  // SPR 74855: Remove any spaces in the string before returning 
  // This string will eventually be used to open a file client.
  ptr1 = client_buffer;
  while((ptr2 = strchr(ptr1, ' ')))
    {
      // Handle if this is the last character
      if(*(ptr2+1) == '\0')
        *ptr2 = '\0';
      else
        strcpy(ptr2, ptr2 + 1);
    }

  return(client_buffer);
}

//-h- ProgramControlSingle::findDlogMethod(char* datalogger_name)
//
// This method will determine if a dlog formatting method currently exists
// and returns either the dlog_index it exists in or "-1" to indicate that 
// the method was not found. 
//
int ProgramControlSingle::findDlogMethod(const char* datalogger_name)
{

char* string_found;
int i, found_flag = 0;
int dlogindex = -1;

// Search the immediate row for the datalogger_name, set index if found
 for (i = 0; (i<10) && (!found_flag) ; i++)
   {
     string_found = (char*)getDatalogString( i, 1, 0 ); // Immediate is column 1
     if ((string_found) && (strcmp(datalogger_name, string_found) == 0))
       {
	 dlogindex = i;          
	 found_flag = 1;
       }
   }
 
 // If not found, search the buffered row, set index if found
 if (strcmp(string_found, "") == 0)
   {
     for (i = 0; (i<10) && (!found_flag); i++)
       {
	 string_found = (char*)getDatalogString( i, 2, 0 ); // Buffered is column 2
	 if ((string_found) && (strcmp(datalogger_name, string_found) == 0))
	   {
	     dlogindex = i;
	     found_flag = 1;
	   }
       }
   }
 
 return(dlogindex);

}

//-h- ProgramControlSingle::findDlogIndex(char* datalogger_name)
//
// This method searches for a valid dlog index in the following way:
// 
// 1. Search the immediate row for the datalogger_name, returns this index if found
// 2. If not found, search the buffered row, returns this index if found
// 3. If still not found, find first empty spot in both immediate and buffered, return index if found
// 4. Return "-1" to indicate failure to find any free dlog induces
//
int ProgramControlSingle::findDlogIndex(const char* datalogger_name)
{
  char* string_found;
  int i, found_flag = 0, dlogindex = -1;

  if (strcmp(datalogger_name, "") != 0)
    {
      dlogindex = findDlogMethod(datalogger_name);
      if (dlogindex >= 0)
        found_flag = 1;
    }
  
  // If still not found, find first empty spot in both immediate and buffered, set index if found
  for (i = 0; (i<10) && (!found_flag) ; i++)
    {
      string_found = (char*)getDatalogString( i, 1, 0 ); // Immediate is column 1
      if ((strcmp(string_found, "") == 0))
        {
          string_found = (char*)getDatalogString( i, 2, 0 ); // Buffered is column 2
          if ((strcmp(string_found, "") == 0))
            {
              dlogindex = i;
              found_flag = 1;
            }
        }
    }

  if (!found_flag)
    return(-1); // Found no valid indexes
  else 
    return(dlogindex);

}


//-h- ProgramControlSingle::addDlogClient(char* datalogger_name, char* client_name, EV_IO_TYPE io_type, 
//                                EV_IO_FLUSH flush_type, char* socket_path, char display_name[], 
//                                int buffered, char* enable_exp)
//    
// This method initiates a datalog/IO Streams client connection
//
// datalogger_name - name of the datalogger used (ex. "STDFV4_BinaryDL, enVision_AsciiDL")
// client_name, io_type, flush_type, socket_path, display_name - all passed to addClient
// buffered - toggles the use of buffered mode on or off (1, 0), defaults to off
// enable_exp - defaults to "Dlog:FilterOn"
//
// If only the datalogger_name is passed in, the datalogger will be enabled, but no 
// clients will be added.

EVXAStatus ProgramControlSingle::addDlogClient(char* datalogger_name, char* client_name, EV_IO_TYPE io_type, \
                                         EV_IO_FLUSH flush_type, char* socket_path, const char display_name[], \
                                         int buffered, const char* enable_exp)

{
  int dlogindex, dl_column, check;

  EVXA_ULONG streams;
  EVXA_ULONG dlusern;  // DLUSERn defined in EVX_Streams.hxx
  
  // Find the dlog index
  dlogindex = findDlogIndex(datalogger_name);

  // If we have nowhere to work, exit with bad status
  if (dlogindex == -1)
    return(EVXA::BAD_STATUS); // all full!

  // For this index, set the correct value of dlusern
  switch(dlogindex)
    {  
    case 0: dlusern = DLUSER0; break;
    case 1: dlusern = DLUSER1; break;
    case 2: dlusern = DLUSER2; break;
    case 3: dlusern = DLUSER3; break;
    case 4: dlusern = DLUSER4; break;
    case 5: dlusern = DLUSER5; break;
    case 6: dlusern = DLUSER6; break;
    case 7: dlusern = DLUSER7; break;
    case 8: dlusern = DLUSER8; break;
    case 9: dlusern = DLUSER9; break;
      
    default: return(EVXA::BAD_STATUS); // Incorrect index!
    }

  // Set the correct dlog strings to that index
  if (buffered)
    dl_column = 2;
  else  dl_column = 1;

  setDatalogString(dlogindex, 0, enable_exp);  
  setDatalogString(dlogindex, dl_column, datalogger_name);
  setDatalogString( -1, -1,  "EXEC_OUTPUT_CHANGE");   // applies changes

  if(client_name != NULL)
    {
      // We now have the index, and the dlog strings are set
      // time to add the client connection
      
      // Initialize the correct stream list
      streams = dlusern;
      
      // Check to see if the client already exists
      check = d_impl->d_cxn->checkForClient(client_name, io_type);
      
      if (check)
        {
          // update client streams
          streams = d_impl->d_cxn->getStreams(client_name, io_type);
          streams |= dlusern;                    
          d_impl->d_cxn->setStreams(client_name, io_type, streams);
        }
      
      // Call addClient with the new stream
      addClient(client_name, io_type, flush_type, streams, socket_path, display_name);
    }

  return(getStatus());
  
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
int ProgramControlSingle::getMainBackgroundResults( void ) const
{ return d_impl->eal()->EAL_getMainBackgroundResults( d_impl->sts() ); }

//------------------------------------------------------------------------------
void ProgramControlSingle::enableMainBackgroundResults( void )
{ d_impl->eal()->EAL_enableMainBackgroundResults( d_impl->sts() ); }

//------------------------------------------------------------------------------
void ProgramControlSingle::disableMainBackgroundResults( void )
{ d_impl->eal()->EAL_disableMainBackgroundResults( d_impl->sts() ); }

//------------------------------------------------------------------------------
int ProgramControlSingle::isLogDefined( const char* the_name ) const
{
   return d_impl->eal()->EAL_isLogDefined( the_name, d_impl->sts() );
} // ProgramControlSingle::isLogDefined */

//------------------------------------------------------------------------------
int ProgramControlSingle::LogNumColumns( const char* the_name ) const
{
   return d_impl->eal()->EAL_LogNumColumns( the_name, d_impl->sts() );
} // ProgramControlSingle::LogNumColumns */

//------------------------------------------------------------------------------
int ProgramControlSingle::LogNumRows( const char* the_name, int the_col ) const
{
   return d_impl->eal()->EAL_LogNumRows( the_name, the_col, d_impl->sts() );
} // ProgramControlSingle::LogNumRows */

//------------------------------------------------------------------------------
int ProgramControlSingle::LogGetIntData( const char* the_name, int the_col, int the_row,
				   int         the_site ) const
{
   return d_impl->eal()->EAL_LogGetIntData( the_name, the_col, the_row, the_site,
					    d_impl->sts() );
} // ProgramControlSingle::LogGetIntData */

//------------------------------------------------------------------------------
double ProgramControlSingle::LogGetDoubleData( const char* the_name, int the_col,
					 int         the_row,  int the_site ) const
{
   return d_impl->eal()->EAL_LogGetDoubleData( the_name, the_col, the_row, the_site,
					       d_impl->sts() );
} // ProgramControlSingle::LogGetDoubleData */

//------------------------------------------------------------------------------
char* ProgramControlSingle::LogGetStringData( const char* the_name, int the_col,
                                        int         the_row,  int the_site ) const
{
   char* value = 0;
   d_impl->eal()->EAL_LogGetStringData( the_name, the_col, the_row, the_site,
					value, d_impl->sts() );
   d_impl->d_logStringData = value;
   if( value ) delete[] value;
   const char* rst = d_impl->d_logStringData;
   return(( char* )rst );
} // ProgramControlSingle::LogGetStringData */

//------------------------------------------------------------------------------
int ProgramControlSingle::LogGetData( const char* the_name,      int the_col,
				int         the_storage[], int the_storage_size,
				int         the_site ) const
{
   return d_impl->eal()->EAL_LogGetData( the_name, the_col, the_storage,
					 the_storage_size, the_site,
					 d_impl->sts() );
} // ProgramControlSingle::LogGetData */

//------------------------------------------------------------------------------
int ProgramControlSingle::LogGetData( const char* the_name,      int the_col,
				double      the_storage[], int the_storage_size,
				int         the_site ) const
{
   return d_impl->eal()->EAL_LogGetData( the_name, the_col, the_storage,
					 the_storage_size, the_site,
					 d_impl->sts() );
} // ProgramControlSingle::LogGetData */

//------------------------------------------------------------------------------
int ProgramControlSingle::LogGetData( const char* the_name,      int the_col,
				char*       the_storage[], int the_storage_size,
				int         the_site ) const
{
   return d_impl->eal()->EAL_LogGetData( the_name, the_col, the_storage,
					 the_storage_size, the_site,
					 d_impl->sts() );
} // ProgramControlSingle::LogGetData */

//------------------------------------------------------------------------------
EVXAStatus ProgramControlSingle::LogSetData( const char* the_name, int the_col,
				       int         the_row,  int the_data,
				       int         the_site )
{
   d_impl->eal()->EAL_LogSetData( the_name, the_col, the_row, the_data, the_site,
				  d_impl->sts() );
   return( getStatus() );
} // ProgramControlSingle::LogSetData */

//------------------------------------------------------------------------------
EVXAStatus ProgramControlSingle::LogSetData( const char* the_name, int    the_col,
				       int         the_row,  double the_data,
				       int         the_site )
{
   d_impl->eal()->EAL_LogSetData( the_name, the_col, the_row, the_data, the_site,
				  d_impl->sts() );
   return( getStatus() );
} // ProgramControlSingle::LogSetData */

//------------------------------------------------------------------------------
EVXAStatus ProgramControlSingle::LogSetData( const char* the_name, int   the_col,
				       int         the_row,  char* the_data,
				       int         the_site )
{
   d_impl->eal()->EAL_LogSetData( the_name, the_col, the_row, the_data, the_site,
				  d_impl->sts() );
   return( getStatus() );
} // ProgramControlSingle::LogSetData */

//------------------------------------------------------------------------------
EVXAStatus ProgramControlSingle::LogResetData( const char* the_name )
{
   d_impl->eal()->EAL_LogResetData( the_name, d_impl->sts() );
   return( getStatus() );
} // ProgramControlSingle::LogResetData */


//------------------------------------------------------------------------------
//-h- int ProgramControlSingle::ConvertToAutobase ()
//
// This function takes in convert_user_mode (convert default to autobase, user to autobase or both to autobase)
// as an argument and returns the number of PatternSequence object's converted.
// -1 = Function call failed
// 0 = No PatternSequence object converted
// n = 'n' number of PatternSequence BasePeriod mode convertd to AutoConfig
int ProgramControlSingle::ConvertToAutobase (EVX_CONVERT_USER_MODE convert_user_mode)
{
    d_impl->eal()->EAL_convert_to_autobase (convert_user_mode, d_impl->sts());
    return 1;
}

//------------------------------------------------------------------------------
//-h- int ProgramControlSingle::ProgramValidate ()
//
// This function takes in validate (type of validation to be done), header_type
// (on, off, on_error) and abort_mode (continue or abort) as an argument and
// returns error status.
// 1 = No error encountered
// 0 = Error encountered (or no objects for validate found)
int ProgramControlSingle::ProgramValidate (EVC_ProgramValidation validate,
				     EVC_HeaderType header_type,
				     EVC_AbortMode abort_mode)
{
     d_impl->eal()->EAL_program_validate (validate, header_type, abort_mode, d_impl->sts());
    return 1;
}


//------------------------------------------------------------------------------
//
// This function takes will set the given equipment list in envif so other 
// tools can access it.
EVXAStatus ProgramControlSingle::setCuriEquipList (std::vector<std::string> equipList)
{
    d_impl->eal()->EAL_SetCuriEquipList( equipList, d_impl->sts() );
    return( getStatus() );
  
}

//------------------------------------------------------------------------------
//
// This function returns the number of robots available from CURI.
int ProgramControlSingle::getNumberOfRobotNames ()
{
    int num_robots = 0;
    d_impl->eal()->EAL_GetNumberOfRobots(num_robots, d_impl->sts());
    return num_robots;
}

//------------------------------------------------------------------------------
//
// This function retreives the robot names from envif.  
// The list of names is returned as a vector of strings.
EVXAStatus ProgramControlSingle::getRobotNames (std::vector<std::string> &robotList)
{
    d_impl->eal()->EAL_GetRobotNames(robotList, d_impl->sts());
    return ( getStatus() );
}

//------------------------------------------------------------------------------
//
// This function retreives the robot name at a given index.  
std::string ProgramControlSingle::getRobotName (int index)
{
    std::string temp_str("");
    d_impl->eal()->EAL_GetRobotName(index, temp_str, d_impl->sts()); 
    return temp_str;
}

//------------------------------------------------------------------------------
//-h- EVXAStatus ProgramControl::deleteRobotEquip ()
//
// This function deletes the curi equipment from the given container
EVXAStatus ProgramControlSingle::deleteRobotEquip (const std::string equipObjectName, const std::string equipName)
{
    d_impl->eal()->EAL_DeleteCuriEquip(equipObjectName, equipName, d_impl->sts()); 
    return ( getStatus() );
}

//------------------------------------------------------------------------------
//
// This function inserts the curi equipment into the given container
EVXAStatus ProgramControlSingle::insertRobotEquip (const std::string equipObjectName, const std::string equipName)
{
    d_impl->eal()->EAL_InsertCuriEquip(equipObjectName, equipName, d_impl->sts()); 
    return ( getStatus() );
}

//------------------------------------------------------------------------------
//
// This function deletes the curi equipment from the given container
EVXAStatus ProgramControlSingle::deleteRobotOptions (const std::string equipObjectName, const std::vector<std::string> optionNames)
{
    d_impl->eal()->EAL_DeleteRobotOptions(equipObjectName, optionNames, d_impl->sts()); 
    return ( getStatus() );
}

//------------------------------------------------------------------------------
//
// This function inserts the curi equipment options into the given container
EVXAStatus ProgramControlSingle::setRobotOptions (const std::string equipObjectName, const std::vector<std::string> optionNames, const std::vector<std::string> optionValues)
{
    d_impl->eal()->EAL_SetRobotOptions(equipObjectName, optionNames, optionValues, d_impl->sts()); 
    return ( getStatus() );
}


//------------------------------------------------------------------------------
//
// This function returns the curi equipment from the given container
std::string ProgramControlSingle::getRobotEquipFromObject (const std::string equipObjectName)
{   
    std::string temp_str("");
    d_impl->eal()->EAL_GetRobotEquipFromObject(equipObjectName, temp_str, d_impl->sts()); 
    return temp_str;
}

//------------------------------------------------------------------------------
//
// This function returns the options from the given container
EVXAStatus ProgramControlSingle::getRobotOptionsFromObject (const std::string equipObjectName, std::vector<std::string> &optionNames, std::vector<std::string> &optionValues)
{
    d_impl->eal()->EAL_GetRobotOptionsFromObject(equipObjectName, optionNames, optionValues, d_impl->sts()); 
    return ( getStatus() );
}


//------------------------------------------------------------------------------
// 
// This function sets the given equipObjectName as the Active External Interface Object
EVXAStatus ProgramControlSingle::setActiveExtInterfaceObject(const std::string equipObjectName)
{
    d_impl->eal()->EAL_SetActiveExtInterfaceObject(equipObjectName, d_impl->sts());
    return (getStatus());
}


//------------------------------------------------------------------------------
// 
// This function returns the name of the Active External Interface Object.
std::string ProgramControlSingle::getActiveExtInterfaceObject()
{
    std::string temp_str("");
    d_impl->eal()->EAL_GetActiveExtInterfaceObject(temp_str, d_impl->sts());
    return temp_str;
}


//------------------------------------------------------------------------------
// 
// This function deletes the given External Interface Object.
EVXAStatus ProgramControlSingle::deleteEquipObject(const std::string equipObjectName)
{
    d_impl->eal()->EAL_DeleteEquipObject(equipObjectName, d_impl->sts());
    return (getStatus());
}

//------------------------------------------------------------------------------
// 
// This function creates the given External Interface Object.
EVXAStatus ProgramControlSingle::insertEquipObject(const std::string equipObjectName)
{
    d_impl->eal()->EAL_InsertEquipObject(equipObjectName, d_impl->sts());
    return (getStatus());
}

//------------------------------------------------------------------------------
// 
// This function returns the number of extinterface objects in shared memory.
int ProgramControlSingle::getNumExtInterfaceObjects()
{
    int num_objects = 0;
    d_impl->eal()->EAL_GetNumExtInterfaceObjects(num_objects, d_impl->sts());
    return num_objects;
}

//------------------------------------------------------------------------------
// 
// This function returns the ExtInterface object at at the given index..
std::string ProgramControlSingle::getExtInterfaceName(int number)
{
    std::string objectName("");
    d_impl->eal()->EAL_GetExtInterfaceName(number, objectName, d_impl->sts());
    return objectName;
}

//------------------------------------------------------------------------------
//-h- EVXAStatus getExtInterfaceNames() 
// 
// This function returns the all ExtInterface objects in shared memory in in objectlist.
EVXAStatus ProgramControlSingle::getExtInterfaceNames(std::vector<std::string> &objectList)
{
    d_impl->eal()->EAL_GetExtInterfaceNames(objectList, d_impl->sts());
    return (getStatus());
}


EVXAStatus ProgramControlSingle::getTestExecType(TestExecType& type)
{
    type = TestExecUtl;
    return EVXA::OK;
}

EVXAStatus ProgramControlSingle::enableBinToolRunning(bool /*enable*/)
{
    return EVXA::OK;
}

EVXAStatus ProgramControlSingle::enableErrorToolRunning(bool /*enable*/)
{
    return EVXA::OK;
}


EVXAStatus ProgramControlSingle::getEnvifCommandLine(int& envifMode,
                      DISPLAY_MODE& displayMode,
                      const char **&arguments,
                      const char *programName,
                      EVX_SESSION_TYPE& sessionType,
                      char* path1, const char **argv, char* simName)
{
    strcpy(simName, (char *)d_impl->d_cxn->getName());
    ENVIF_MODE em = (ENVIF_MODE)envifMode;
    EVXAStatus status = (d_impl->getEnvifCommandLine(em, displayMode, arguments, programName, sessionType, path1, argv));
    envifMode = em;
    return status;
}

EVXAStatus ProgramControlSingle::setLTUserData(WAIT_MODE waitMode)
{
    d_impl->setLoadTimeUserData();
    if (!d_impl->d_status->ok())
    {
        return getStatus();
    }
    return EVXA::OK;
}

void ProgramControlSingle::openNotification()
{
    d_impl->openNotification();
}

void ProgramControlSingle::closeNotification()
{
    d_impl->closeNotification();
}

EVXAStatus ProgramControlSingle::waitForNotification(EVX_PROGRAM_STATE *states, int waitTime)
{
    return d_impl->waitForNotification(states, waitTime);
}

EVXAStatus ProgramControlSingle::waitForNotificationAllSockets(EVX_PROGRAM_STATE *states)
{
    return d_impl->waitForNotificationAllSockets(states);
}

void ProgramControlSingle::loadsWaitForNotifications()
{
    EVX_PROGRAM_STATE states[] = { EVX_PROGRAM_LOADED,
                                   EVX_PROGRAM_LOAD_FAILED,
                                   MAX_EVX_PROGRAM_STATE };

    if (d_impl->waitForNotificationAllSockets(states) != EVXA::OK)
        {
        d_impl->d_status->set(EVXA::LOAD_FAILED);
        }
}

bool ProgramControlSingle::checkSameUser(const char* service_file, const char* testerName)
{
    struct stat sfstat;
    stat((const char *)service_file, &sfstat); //call 'stat', not 'lstat'
    if (sfstat.st_uid != getuid()) //not the same user
    {
        char buf_passw[1024];
        int rc;
        struct passwd password;
        struct passwd *upass;

        rc = getpwuid_r(sfstat.st_uid, &password, buf_passw, 1024, &upass);

        if (upass == NULL)
        {
            if (rc != 0)
                errno = rc;
        }
        d_impl->d_status->set(EVXA::LOAD_FAILED,
                      "The current running tester '%s' was started by a different user '%s',"
                      " you don't have permission to load program, please restart tester!",
                      testerName, upass ? upass->pw_name : "unknown");
        return false;
    }
    return true;
}

EVXAStatus ProgramControlSingle::getDefaultFileFilter(const std::string& filterType, std::string& defaultFilter)
{ // logic somewhat copied from setProgramName(), added extra checks.

    if ((NULL == d_impl) || (NULL == d_impl->nicif())) {
        d_impl->d_status->set(EVXA::NO_NICIF, "No nicif present");
	return (getStatus());
    }

    d_impl->nicif()->get_default_file_filter(defaultFilter, defaultFilter, d_impl->sts());

    return (getStatus());
}

void ProgramControlSingle::setupProgramControlWaitData()
{
    ProgramControlSingleWaitData.data_id = -1;
}

int ProgramControlSingle::getProgramControlWaitData()
{
    int result = -1;
    if (ProgramControlSingleWaitData.data_id != -1)
	d_impl->eal()->EAL_get_int_data (ProgramControlSingleWaitData.data_id, result, d_impl->sts());
    return result;
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControlSingle::setWaferInformation(EVX_WAFER_UNIT unit, double wafer_size, double die_height, double die_width, double flat, unsigned int num_die)
{
    d_impl->eal()->EAL_setWaferInformation(unit, wafer_size, die_height, die_width, flat, num_die, d_impl->sts());
    return( getStatus() );
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControlSingle::setSubstrateInformation(const char *substrate_type, EVX_SUBSTRATE_UNIT unit, double wafer_size, double die_height, double die_width, unsigned num_x_die, unsigned num_y_die, double flat, unsigned num_die, EVX_SUBSTRATE_ORIGIN origin)
{
    d_impl->eal()->EAL_setSubstrateInformation(substrate_type, unit, wafer_size, die_height, die_width, num_x_die, num_y_die, flat, num_die, origin, d_impl->sts());
    return( getStatus() );
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControlSingle::setWaferCenterDie(int x, int y)
{
    d_impl->eal()->EAL_setWaferCenterDie(x, y, d_impl->sts());
    return( getStatus() );
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControlSingle::setWaferCoordDirection(bool left, bool up)
{ 
    d_impl->eal()->EAL_setWaferCoordDirection(left, up, d_impl->sts());
    return( getStatus() );
}


//------------------------------------------------------------------------------
EVXAStatus ProgramControlSingle::setWaferFirstDie(int x, int y)
{ 
    d_impl->eal()->EAL_setWaferFirstDie(x, y, d_impl->sts());
    return( getStatus() );
}


//------------------------------------------------------------------------------
EVXAStatus ProgramControlSingle::setWaferReferenceDie(int x, int y)
{
    d_impl->eal()->EAL_setWaferReferenceDie(x, y, d_impl->sts());
    return( getStatus() );
}

//------------------------------------------------------------------------------
//
// This function retreives the plugin directories that are used to find libraries.  
// The list of directories is returned as a vector of strings.
//
EVXAStatus ProgramControlSingle::getPluginList (std::vector<std::string> &pluginList)
{
    d_impl->eal()->EAL_getPluginList(pluginList, d_impl->sts());
    return ( getStatus() );
}


//------------------------------------------------------------------------------
EVX_QA_MODE ProgramControlSingle::getQAMode()
{
   EVX_QA_MODE ret = EVX_QA_INLINE;
   d_impl->eal()->EAL_getQAMode(ret, d_impl->sts());
   return ret;
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControlSingle::setQAMode(EVX_QA_MODE mode)
{
   d_impl->eal()->EAL_setQAMode(mode, d_impl->sts());
   return getStatus();
}

//------------------------------------------------------------------------------
unsigned ProgramControlSingle::getQARetestCount()
{
   unsigned ret = 0;
   d_impl->eal()->EAL_getQARetestCount(ret, d_impl->sts());
   return ret;
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControlSingle::setQARetestCount(unsigned retest_count)
{
   d_impl->eal()->EAL_setQARetestCount((EVXA_ULONG)retest_count, d_impl->sts());
   return getStatus();
}

//------------------------------------------------------------------------------
boolean ProgramControlSingle::getSamplingEnable()
{
   boolean ret = true;
   d_impl->eal()->EAL_getSamplingEnable(ret, d_impl->sts());
   return ret;
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControlSingle::setSamplingEnable(boolean enable)
{
   d_impl->eal()->EAL_setSamplingEnable(enable, d_impl->sts());
   return getStatus();
}

//------------------------------------------------------------------------------
boolean ProgramControlSingle::getSamplingEnable(int test_number)
{
   boolean enable = true;
   d_impl->eal()->EAL_getSamplingEnable(test_number, enable, d_impl->sts());
   return enable;
}

//------------------------------------------------------------------------------
int ProgramControlSingle::getSamplingStartAfter(int test_number)
{
   int start_after = 0;
   d_impl->eal()->EAL_getSamplingStartAfter(test_number, start_after, d_impl->sts());
   return start_after;
}
//------------------------------------------------------------------------------
int ProgramControlSingle::getSamplingInterval(int test_number)
{
   int interval = 1;
   d_impl->eal()->EAL_getSamplingInterval(test_number, interval, d_impl->sts());
   return interval;
}
//------------------------------------------------------------------------------
EVXAStatus ProgramControlSingle::setSkippingEnable(boolean enable)
{
   d_impl->eal()->EAL_setSkippingEnable(enable, d_impl->sts());
   return getStatus();
}

//------------------------------------------------------------------------------
boolean ProgramControlSingle::getSkipping(int test_number)
{
   boolean enable = true;
   d_impl->eal()->EAL_getSkipping(test_number, enable, d_impl->sts());
   return enable;
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControlSingle::setSkipping(int test_number,boolean enable)
{
   d_impl->eal()->EAL_setSkipping(test_number, enable, d_impl->sts());
   return getStatus();
}

//------------------------------------------------------------------------------
std::vector<int> ProgramControlSingle::getTestNumbers()
{
   std::vector<int> numbers;
   d_impl->eal()->EAL_getTestNumbers(numbers, d_impl->sts());
   return numbers;
}

//------------------------------------------------------------------------------
boolean ProgramControlSingle::getProtectedProgram()
{
   boolean ret = true;
   d_impl->eal()->EAL_getProtectedProgram(ret, d_impl->sts());
   return ret;
}


//-h- EVXAStatus ProgramControlSingle::setExpression(const char *exprName,
//                                             const char *exprValue) 
// 
//       *exprName  - Name of the expression
//       *exprValues - vector of per site values.  exprValues start at
//	              index 1 thru max number of selected sites + 1
// 
//
EVXAStatus ProgramControlSingle::setExpression(const std::string &exprName,
					       const std::vector<std::string> &exprValues)
{
    BOOL rpcStatus = TRUE;
    d_impl->eal()->EAL_set_expression(rpcStatus, exprName, exprValues,
                                      d_impl->sts());
    return (getStatus());
}


// end of file
