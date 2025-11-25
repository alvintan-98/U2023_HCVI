//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// ProgramControl.cxx  --  
// 
// History:
// Date       Name   Comments
// ---------- ----   ----------------------------------------------------------
// 2011-02-10 A.Gilligani SPR:133645 UOD OpTool Overlay File does not find new library files
//                 Added function: getDefaultFileFilter().
// 2010-05-14 tasatrya 
//                 SPR129113. Add functionality to EVXA needed to support OIC in Unison 1.0.
// 2007-03-16 JT   Modify startEnvif to check /opt/ltx/config/SessionConfig file
//                 whether which model, cadence or unison, to create for new
//                 program, and to check when loading whether the program is
//                 cadence or unison.  Then add either -cadence or -unison, for
//                 cadence test program or for unison test program respectively,
//                 to the command line argument to envif.  Envif supposed to
//                 send out a state notification after parsing the command line.
//
// 2007-07-27  M.Holman SPR:108357 Fixed writeln which was not formattin4g data.
// 2006-07-04 msh  SPR:109291 - Fixed ProgramControl::GetLoadedPatterns(): was
//                 using delete where it should have been delete [] and went one
//                 past the end of an array.
// 11/18/02  avi   added VerifyPattern APIs.	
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
// 00-10-12  bji   Added addDlogClient method for direct dlog/IO connectionsunsigned int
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
//
//////////////////////////////////////////////////////////////////////

#include <assert.h>
#include <sys/wait.h>
#include <sys/dir.h>
#include <sys/stat.h>
#include <stdarg.h>

#include "include/calendar.hxx"
#include "include/cmds.h"
#include "include/paths.h"


#include "mtplib/eim_proc_client.hxx"
#include "mtplib/faproc_client.hxx"

#include "mtplib/mtp_client.hxx"
#include "mtplib/cgem_client.hxx"
#include "mtplib/generate_notification.hxx"
#include "mtplib/generate_command_notification.hxx"

#include "evxa/EVXAInternalStatus.hxx"
#include "evxa/ConnectionImpl.hxx"

#include <sys/types.h>
#include <stdlib.h>
#include "evxa/ProgramControl.hxx"


#include "EVXAHelper.hxx"
#include "EVXAClientHelper.hxx"
#include <fcntl.h>
#include "../evxaSingle/ProgramControlSingle.hxx"
#include "tpra/tpra.h"
#include "cosmlib/file/FileUtil.h"
#include "cosmlib/process/ProcessInfo.h"
#include <fstream>
#include <sstream>

template<class... Args>
inline void log_event(Args&& ...args) {}

#include <filesystem>
#include <boost/process.hpp>

namespace fs = std::filesystem;
namespace bp = boost::process;

//#include "CmdDataModel/BinDefsBlock.h"
//#include "CmdDataModel/BinMapCol.h"
using namespace std;
#include <string>

#include "evxa/MutexSupport.hxx"

#define NUM_OF_EQUIPMENT    1

const EV_IO_FLUSH DFLT_FLUSH = EV_IO_FLUSH_TEST;

static const char* g_szNotApplicableForDmd = "Not appliable for Remote Interface";
static const char* g_szApplicableForDmdOnly = "Appliable only for Remote Interface";


pid_t utlrt_pid = 0;

namespace
{
    pid_t getUtlmonPid()
    {
        const char* testerName = getenv("LTX_TESTER");
        std::vector<unsigned int> utlmonPids = LTXC::Cosmos::ProcessInfo::getProcessIds("utlmon", true);
        for (pid_t utlmonPid : utlmonPids)
        {
            std::string utlmonCommandLine = LTXC::Cosmos::ProcessInfo::getCommandLine(utlmonPid);
            if (utlmonCommandLine.find(testerName) != std::string::npos)
                return utlmonPid;
        }
        return 0;
    }
}

// AddModulePrefix just convert any text into a format
//  "Module <module number>: <original text>"
//
char* AddModulePrefix(const int ndxModule, const char* szText, char* buffer)
    {
    sprintf(buffer, "Module %d: %s", ndxModule, szText);
    return buffer;
    }

const char* getCurTimeStr()
{
    time_t ltime;
    struct tm* today;

    time(&ltime);
    tm t;
    today = localtime_r(&ltime, &t);
    static char szBuf[64];
    strftime(szBuf, 63, "%m%d%Y%H%M%S", today);

    return szBuf;
}

const char* getCurTimeSaltStr()
{
    static char szBuf[256];
    static int salt = 0;
    sprintf(szBuf, "%s%02d", getCurTimeStr(), (salt++)%99);

    return szBuf;
}

std::string appendHeadNum(const std::string& fileName, unsigned int headNum)
{
    std::string ret = fileName;

    std::ostringstream ss;
    ss << "-" << headNum;

    std::string::size_type pos = ret.find_last_of(".");
    if (pos != std::string::npos) {
        ret.insert(pos, ss.str());
    }
    else {
        ret += ss.str();
    }
    return ret;
}

std::string appendCurTime(const std::string& fileName)
{
    std::string ret = fileName;

    std::string::size_type pos = ret.find_last_of(".");
    if (pos != std::string::npos) {
        ret.insert(pos, "_");
        ++ pos;
        ret.insert(pos, getCurTimeSaltStr());
    }
    else {
        ret += "_";
        ret += getCurTimeStr();
    }
    return ret;
}

std::string extractOrigName(const std::string& fileName)
{
    // if no room for _ima#, just return
    if (fileName.size() < 5)
        return fileName;

    std::string ret = fileName;

    std::string::size_type pos_ext = ret.rfind(".");

    // if no ext, then just assume dot at end for math purposes
    if (pos_ext == std::string::npos)
        pos_ext = fileName.size();
    // make sure we have enough length
    // and if we end with _ima#, then erase it
    // Simple enough without adding a regex lib
    //
    // The _ima# will likely never be found by this code. It is set by
    // DatalogManager for the filename opening and not set by the EVXA 
    // setDatalogFileDestination. But depending on when the EVXA getFilename is called, 
    // it might be there, so let's check for it.
    if (pos_ext >= 5 
        && fileName.substr(pos_ext-5, 4).compare("_ima") == 0
        && std::isdigit(fileName[pos_ext-1]) != 0)
    {    
        ret.erase(pos_ext-5, 5); // erase _ima#
    }
    return ret;
}

/* External functions */
void evxInitEnvironment(const char * testerName, char *envString = NULL);
EVXAStatus appendLdLibraryPath(); // defined in EVXA.cxx
EVXAStatus appendPath(); // defined in EVXA.cxx

enum PCWaitDataSelect {
    PC_verifyPattern = 0,
    PC_convertAutobase,
    PC_programValidate,
    PC_MaxWaitSelection
};


// Create a structure to hold a data id coming from state notifications to be 
// used by ProgramControl functions.
struct wd {
  int data_id;
} ProgramControlWaitData;

//The constructor and destructor of the structure ProgramControlBinInfoStruct to get the bin information to the client

ProgramControlBinInfoStruct::ProgramControlBinInfoStruct(): d_no_bin_objs(0),d_bin_name(0),d_bin_count(0),d_hwbin(0),d_swbin(0),d_bin_type(0)
{
    //constructor 
}

ProgramControlBinInfoStruct::~ProgramControlBinInfoStruct()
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


class InternalStateNotification : public StateNotification
{
private:
    int d_programStateChanged;
    EVX_PROGRAM_STATE d_state;
    EVX_STATE d_estate;
    int d_programRunDone;
    EVXA_ULONG d_exit_code;

public:
    InternalStateNotification(const TestheadConnection &cxn)
        : StateNotification(cxn),
          d_programStateChanged(0),
          d_state(MAX_EVX_PROGRAM_STATE),
          d_estate(MAX_EVX_STATE),
          d_programRunDone(0),
	  d_exit_code(0)
        {
        }

    ~InternalStateNotification()
        {
        }
    
    void programChange(const EVX_PROGRAM_STATE state, const char *text_msg)
        {
        d_state = state;
	d_estate = EVX_PROGRAM_CHANGE;

	// some states now have data in the string that needs to be stripped out.
	switch (state)
	  {
	  case EVX_PROGRAM_WAIT_DATA:
	    if (text_msg != NULL)
	      ProgramControlWaitData.data_id = atoi (text_msg);
	    break;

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
	d_estate = EVX_PROGRAM_RUN_DONE;
        d_programRunDone = 1;
	d_exit_code = 0;

	// Reclaim any unused memory for the virtual calls.
	if (site) {
	    delete [] site;
	    site = NULL;
	}
	if (dnum) {
	    delete [] dnum;
	    dnum = NULL;
	}
	if (sw_bin) {
	    delete [] sw_bin;
	    sw_bin = NULL;
	}
	if (hw_bin) {
	    delete [] hw_bin;
	    hw_bin = NULL;
	}
	if (pass) {
	    delete [] pass;
	    pass = NULL;
	}
 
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

    int gotEState(EVX_STATE state)
        {
        return (state == d_estate);
        }

    int runDone()
        {
        return (d_programRunDone);
        }
};


enum ENVIF_MODE {
    NEW,
    LOAD,
    SMCPLUS
};

class ProgramControl_i
{
public:
    ProgramControl_i(const TestheadConnection& cxn);
    ~ProgramControl_i();

    EVXAStatus initEnvifEnv();
    EVXAStatus setLoadTimeUserData();
    /**
     * EVXAStatus ProgramControl_i::startEnvif(ENVIF_MODE envifMode, DISPLAY_MODE displayMode, const char** arguments, const char *programName)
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
                        const char** arguments = 0,            // JT 09/25/98
                          const char *programName = 0,
                          EVX_SESSION_TYPE sessionType = EVX_NO_SESSION_TYPE);
    EVXAStatus abortLoad();

    bool checkForTpraAndRestart(const std::string& newName, const char **commandLineArgs);

    bool isSessionNewUnison();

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
    
    void setupProgramControlWaitData();
    int getProgramControlWaitData(PCWaitDataSelect pcselect);
    EVXAStatus getStatus() const;
    const char *getStatusBuffer() const;
    EVXAStatus clearStatus();

    NICIF_CLIENT *nicif() { return (d_cxn->d_impl->nicif()); }
    EAL_CLIENT *eal() { return (d_cxn->d_impl->eal()); }
    EIM_PROC_CLIENT *eimproc() 
    { 
	if (d_eimproc == NULL) {
	    STS sts;
	    d_eimproc = new EIM_PROC_CLIENT((char *)d_cxn->getName(), d_cxn->getHead(),sts);
	    if (!sts.ok())
	    {
		delete d_eimproc;
		d_eimproc = NULL;
	    }
	}
	return d_eimproc;
    }

    FAPROC_CLIENT *faproc() 
    { 
	if (d_faproc == NULL) {
	    STS sts;
	    sts.clear();
	    d_faproc = new FAPROC_CLIENT((char *)d_cxn->getName(), d_cxn->getHead(),sts);
	    if (!sts.ok())
	    {
		delete d_faproc;
		d_faproc = NULL;
	    }
	}
	return d_faproc;
    }

    CGEM_CLIENT *gemClient()
    {
	if (d_gem == NULL) {
	    STS sts;
	    sts.clear();
	    d_gem = new CGEM_CLIENT((char *)d_cxn->getName(), d_cxn->getHead(),sts);
	    if (!sts.ok())
	    {
		delete d_gem;
		d_gem = NULL;
	    }
	}
	return d_gem;
    }

    GenerateStateNotification *notifyClient()
    {
	if (d_notify == NULL) {
	    STS sts;
	    sts.clear();
	    d_notify = new GenerateStateNotification((char *)d_cxn->getName(), d_cxn->getHead(),sts);
	    if (!sts.ok())
	    {
		delete d_notify;
		d_notify = NULL;
	    }
	}
	return d_notify;
    }

    void initNotifyClients()
    {
        if (d_notify)
        {
            delete d_notify;
            d_notify = NULL;
        }
        if (d_cmdnotify)
        {
            delete d_cmdnotify;
            d_cmdnotify = NULL;
        }
    }

    GenerateCommandNotification *notifyCmdClient()
    {
	if (d_cmdnotify == NULL) {
	    STS sts;
	    sts.clear();
	    d_cmdnotify = new GenerateCommandNotification((char *)d_cxn->getName(), d_cxn->getHead(),sts);
	    if (!sts.ok())
	    {
		delete d_cmdnotify;
		d_cmdnotify = NULL;
	    }
	}
	return d_cmdnotify;
    }

    STS &sts() { return (d_status->sts()); }

    EVX_TESTER_MODE get_tester_mode (void)
    {
        static EVX_TESTER_MODE mode = INVALID_TESTER_MODE;
        nicif()->get_tester_mode (mode, sts());
        return mode;
    }

    int isTester() { return (get_tester_mode() == EVX_HW_MODE); }

    void checkAndParseKnownRecipe(const char *programPath, std::string &newName, ProgramControl *pCtrl);

    TestheadConnection *d_cxn;
    long d_windowId;
    EVXAInternalStatus *d_status;
    EIM_PROC_CLIENT *d_eimproc;
    FAPROC_CLIENT *d_faproc;
    CGEM_CLIENT *d_gem;
    GenerateStateNotification *d_notify;
    GenerateCommandNotification *d_cmdnotify;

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

    InternalStateNotification *d_stateNotification;

    EVXA_ULONG d_exit_code;
    
    char **d_eimMethodNames;
    int d_numEimMethodNames;

    int *d_selectedSites;
    int *d_loadedSites;

    OpVarStruct *d_opVarList;
    int d_numOpVars;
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
    bool m_bIMA;    // if m_bIMA == true - the IMA configuration is set
    std::vector<ProgramControlSingle*> m_ProgramControlSingleVec;

    std::string d_recipeExtension;
};

int ProgramControl_i::s_loadTimeout = 600;
int ProgramControl_i::s_unloadTimeout = 600;

// enVision++ tool names.  This array is provided as a convenience to allow
// clients to display informational messages when tools are launched, etc.
// This array should be kept in synch with the EVX_Tool enum type
// definition in EVX_Types.hxx.
const char *ProgramControl_i::s_evx_tool_names[] = {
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
    "awt", // 128415
    "realTimeStats", // 136707 MEM
    "smcplus",
    "last_tool"
};
    

//-h- ProgramControl_i::ProgramControl_i(const TestheadConnection& cxn)
// 
//       cxn - The TestheadConnection object to copy from.
//
//
ProgramControl_i::ProgramControl_i(const TestheadConnection& cxn)
    : d_cxn(new TestheadConnection(cxn)),
      d_windowId(0),
      d_status(d_cxn->d_impl->status()),
      d_faproc(NULL),
      d_eimproc(NULL), 
      d_gem(NULL),
      d_notify(0),
      d_cmdnotify(0),

      d_stateNotification(0),
      d_eimMethodNames(0),
      d_numEimMethodNames(0),
      d_selectedSites(0),
      d_loadedSites(0),
      d_opVarList(0),
      d_numOpVars(0),
      d_loaded_patterns(NULL),
      d_num_loaded_patterns(0),
      my_sessionNew( EVX_NO_SESSION_TYPE ),
      my_sessionDefault( EVX_NO_SESSION_TYPE ),
      d_recipeExtension(""),
      m_bIMA(false)
    {
    }


//-h- ProgramControl_i::~ProgramControl_i()
// 
//
ProgramControl_i::~ProgramControl_i()
    {
    d_status = 0;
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
    if (d_eimproc)
	{
	delete d_eimproc;
	d_eimproc = 0;
	}
    if (d_faproc)
	{
	delete d_faproc;
	d_faproc = 0;
	}
    if (d_gem)
        {
	delete d_gem;
	d_gem = 0;
	}
    if (d_notify)
        {
	delete d_notify;
	d_notify = NULL;
        }
    if (d_cmdnotify)
        {
	delete d_cmdnotify;
	d_cmdnotify = NULL;
        }

     if(d_loaded_patterns)
        {
	  for(int j = 0;j < d_num_loaded_patterns ; j++)
          {
	      delete[]  d_loaded_patterns[j];
          }
	  delete [] d_loaded_patterns;
	  d_loaded_patterns = 0;
	}
     if (d_cxn)
        {	
	delete d_cxn;
	d_cxn = NULL;
        }

    }


//-h- EVXAStatus ProgramControl_i::setLoadTimeUserData() 
// 
// 
//
EVXAStatus ProgramControl_i::setLoadTimeUserData()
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


//-h- EVXAStatus ProgramControl_i::initEnvifEnv() 
// 
// 
//
EVXAStatus ProgramControl_i::initEnvifEnv()
    {
       updateENVDebugLibrary();

    // Set up the $LD_LIBRARY_PATH. Usually this call will not do anything unless the current $LD_LIBRARY_PATH was changed
    if ( appendLdLibraryPath() != EVXA::OK )
        {
        d_status->set(EVXA::getStatus(), EVXA::getStatusBuffer());
        return (getStatus());
        }

    // Set up the $PATH to include necessary enVision paths. Usually this call will not do anything unless the current $LD_LIBRARY_PATH was changed
    if ( appendPath() != EVXA::OK )
        {
        d_status->set(EVXA::getStatus(), EVXA::getStatusBuffer());
        return (getStatus());
        }
    
    return (getStatus());
    }

// This will look into the config and determine whether the new program should
// be unison or not.
bool ProgramControl_i::isSessionNewUnison()
{
    return true;			// Will be qualified by tester type later, default to Unison presently
}

//-h- EVXAStatus ProgramControl_i::startEnvif(ENVIF_MODE envifMode, DISPLAY_MODE displayMode, const char** arguments, const char *programName, EVX_SESSION_TYPE sessionType)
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
EVXAStatus ProgramControl_i::startEnvif(ENVIF_MODE envifMode,
                                        DISPLAY_MODE displayMode,
                                        const char* arguments[],
                                        const char *programName,
                                        EVX_SESSION_TYPE sessionType)
    {
    //Append .purify/purecov/quantify if specified for tool

    // Get the env variables to see if we will be using purify stuff
    // Check if the tool needs to be run purified, purecov, or quantified

    std::string tool = (d_cxn->d_impl->getTesterVersion() >= 1709) ? "utlrt" : "unisonif";

    // initialize environments required for envif.
    // Do this for every load since the environments might be changed (by the application)
    // between sessions.
    if (initEnvifEnv() != EVXA::OK)
        {
        //d_status->set(EVXA::BAD_STATUS, "Failed to initialize enVision environments.");
        return (getStatus());
        }
    
        // Check for utlrt using $LTXPATH.
   std::string path = EVXA::searchLtxpath(tool.c_str());

    // Check for utlrt using $LTXPATH.
    
    if (path.empty())
        {
        d_status->set(EVXA::FILE_NOT_FOUND, "File not found: utlrt.");
        return (getStatus());
        }
        
    // Check for utlrt at that location.
    if (access(path.c_str(), F_OK) == -1)
        {
        d_status->set(EVXA::FILE_NOT_FOUND, "File does not exist: %s",
                      path.data());
        return (getStatus());
        }

    // Check for an executable utlrt at that location.
    if (access(path.c_str(), X_OK) == -1)
        {
        d_status->set(EVXA::FILE_NOT_EXECUTABLE,
                      "File is not executable: %s", path.data());
        return (getStatus());
        }

    int simulate = 1;
    // If on a tester, send -hardware.
    if ((isTester()))
        {
        simulate = 0;
        }

    // Construct the arg list
    //it's funny that MAX_ARGS is defined as a macro(32)
    // const int MAX_ENVIF_ARGS = 100;
    // char *argv[MAX_ENVIF_ARGS];
    std::vector<std::string> argv;
    // int argc = 0;

    argv.push_back("utlrt");
    argv.push_back("+z"); //allocate a separate tcid for each session
    argv.push_back("-tname");
    argv.push_back(d_cxn->getName());
    argv.push_back("-head");
    argv.push_back(envHeadString());
    if (displayMode == EVXA::NO_DISPLAY)
        {
	    argv.push_back("-nodisplay");
        }
    switch (envifMode) {
    case (LOAD):
        argv.push_back("-load");
        argv.push_back(programName);
        break;
    case (NEW):
        argv.push_back("-new");
        argv.push_back(programName);
        break;
    case (SMCPLUS):
        argv.push_back("-smcplus");
        argv.push_back( "SystemDiagnostics");
        break;
    };
    if (simulate)
        {
	    argv.push_back("-simulate");
        }
    else
        {
	    argv.push_back("-hardware");
        }

    std::string errMsg;
    if( sessionType == EVX_NO_SESSION_TYPE ) {
       if( envifMode == LOAD )
          sessionType = EVX_UNISON_SESSION_TYPE;
       else if(( envifMode == NEW ) || ( envifMode == SMCPLUS ))
	      sessionType = EVX_UNISON_SESSION_TYPE;
    }
 
    if (sessionType != EVX_UNISON_SESSION_TYPE) {			// should have been caught in the method calling this one
       d_status->set(EVXA::LOAD_FAILED, "%s: %s", errMsg.c_str(), programName);
       return (getStatus());
    }

    argv.push_back("-unison");

    if( arguments != 0 )  // JT 09-24-98
    {
       int ii = 0;
       while( arguments[ii] != 0 ) argv.push_back(arguments[ii++]);
    }

    // Make sure LD_LIBRARY_PATH contains the correct tmp directory to find
    // .un.so libraries. Unfortunately this needs to be set before starting
    // utlrt because a process cannot set its own LD_LIBRARY_PATH.
    // Note: Not needed for releases after U1909 build number 185200

    std::string tmp = "/tmp/UNSO.";
    tmp += d_cxn->getName();
    
    // Only add it if it's not already in the path.
    const char* tmp_char = tmp.c_str();
    if (access(tmp_char, R_OK | W_OK | X_OK) == -1) {
        if (mkdir(tmp_char, 0777) == 0)
            chmod(tmp_char, 0777);
    }
 
    std::string env = getenv("LD_LIBRARY_PATH");
    if (env.find(tmp) == std::string::npos)
    {
        env += ":" + tmp;
        setenv("LD_LIBRARY_PATH", env.c_str(), true);
    }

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
    //    be reused by another process, so for safety, we have a limit to check at most 3 seconds
    //    here (which should be more than enough)
    static const int WAIT_LIMIT = 120;
    if (utlrt_pid != (pid_t)0)
    {
        int sleeps = 0;
        int result, status ;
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
    auto result = LTXC::Cosmos::ProcessInfo::executeUnisonProcess(path.c_str(), argv);

    if (result.pid == (pid_t)-1)
        {
        d_status->set(EVXA::FORK_FAILED, "Failed to fork() %s",
                      path.data());
        return (getStatus());
        }
    else
        utlrt_pid = result.pid;

    if (simulate != 1)			// tester lock is not done in simulate mode
        {
        sleep(4);
        if (getpgid(result.pid) < 0)
	    {
            d_status->set(EVXA::NO_ENVIF, "Tester locked by another user or process.");
            return (getStatus());
	    }
        }
    
    // if we get here, we're still in the parent process.  Save the pid in
    // case we need to kill envif later on (e.g., to abort the load).
    nicif()->set_envif_pid(result.pid, sts());
    return (getStatus());
    }


//-h- EVXAStatus ProgramControl_i::abortLoad()
// 
// abortLoad() sends the CMD_ENVIF_ABORT_LOAD to envif.
// Return the status of the action.
//
EVXAStatus ProgramControl_i::abortLoad()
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


//-h- ProgramControl_i::envHeadString() 
// 
// 
//
const char *ProgramControl_i::envHeadString()
    {
    char buf[MAXPATHLEN];
    sprintf(buf, "%d", (d_cxn->getHead() - 1));
    d_envHead = buf;
        return (d_envHead);
    }


//-h- void ProgramControl_i::openNotification() 
// 
// 
//
void ProgramControl_i::openNotification()
    {
    d_stateNotification = new InternalStateNotification(*d_cxn);    
    return;
    }

//-h- EVXAStatus ProgramControl_i::waitForNotification(EVX_PROGRAM_STATE *states, int waitTime)
// 
//       *states - If not 0, then an array or states ending in
//                 MAX_EVX_PROGRAM_STATE.
// 
//       waitTime - Time to wait before select times out (seconds)
//                  (0 means wait forever)
// 
//
EVXAStatus ProgramControl_i::waitForNotification(EVX_PROGRAM_STATE *states, int waitTime)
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


//-h- EVXAStatus ProgramControl_i::waitForNotificationAllSockets(EVX_PROGRAM_STATE *states)
// 
//       *states - If not 0, then an array or states ending in
//                 MAX_EVX_PROGRAM_STATE.
// 
//
EVXAStatus ProgramControl_i::waitForNotificationAllSockets(EVX_PROGRAM_STATE *states)
    {
    fd_set *initReadSet;
    fd_set readSet;

    // Initialize the initial fd_set.
    initReadSet = d_stateNotification->getAllSocketIds();

    int done = 0;
    int i = 0;
    while (!done)
        {
        // Reset the read set (there may be a faster way to do this).
        FD_ZERO(&readSet);
        for (i=0; i<OPEN_MAX; i++) {
            if (FD_ISSET(i, initReadSet)) {
                FD_SET(i, &readSet);
            }
        }

        // Wait for some action on the notification socket(s).
        if (select(OPEN_MAX, &readSet, 0, 0, 0) == -1)
            {
            d_status->set(EVXA::SELECT_FAILED,
                          "select() call failed while waiting for state notification");
            delete d_stateNotification;
            d_stateNotification = 0;
            return (getStatus());
            }

        for (i=0; i<OPEN_MAX; i++) {
            if (FD_ISSET(i, &readSet)) {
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


//-h- EVXAStatus ProgramControl_i::setupProgramControlWaitData()
// 
//       
// 
//
void ProgramControl_i::setupProgramControlWaitData()
    {
    {
	ProgramControlWaitData.data_id = -1;
    }
    }

//-h- EVXAStatus ProgramControl_i::getProgramControlWaitData(PCWaitDataSelect pcselect)
// 
//       
// 
//
int ProgramControl_i::getProgramControlWaitData(PCWaitDataSelect pcselect)
    {
    {
	int result = -1;
	if (ProgramControlWaitData.data_id != -1)
	    eal()->EAL_get_int_data (ProgramControlWaitData.data_id, result, sts());
	return result;
    }
    }

//-h- EVXAStatus ProgramControl_i::getStatus() const
// 
// 
//
EVXAStatus ProgramControl_i::getStatus() const
    {
    // ConnectionImpl::getStatus()
    return (d_cxn->d_impl->getStatus());
    }


//-h- const char *ProgramControl_i::getStatusBuffer() const
// 
// 
//
const char *ProgramControl_i::getStatusBuffer() const
    {
    // ConnectionImpl::getStatusBuffer()
    return (d_cxn->d_impl->getStatusBuffer());
    }


//-h- EVXAStatus ProgramControl_i::clearStatus() 
// 
// 
//
EVXAStatus ProgramControl_i::clearStatus()
    {
    // ConnectionImpl::clearStatus()
    return (d_cxn->d_impl->clearStatus());
    }





//------------------------------------------------------------------------------
void ProgramControl_i::checkAndParseKnownRecipe(const char *programPath, std::string &newName, ProgramControl *pCtrl)
{
    if (!programPath) {
	d_status->set(EVXA::BAD_STATUS,"checkAndParseKnownRecipe: programPath is NULL.");	
	return;
    }

    // If programPath is a valid program type then stuff it into newName.
    // If not a valid type, then check to see if we have registered an extension for this file.
    // If so then send a CommandNotification for this file and wait for decoded state notification.
    // If there's an error, stuff the sts variable and return.

    char *ext_type = NULL;
    ext_type = (char *)strrchr(programPath, '.');
    int len = 0;
    if (ext_type)
	len = strlen(ext_type);
   
    bool good_ext = false;
    if ((len == 4) &&
	((strcmp(ext_type, ".una") == 0) ||
	(strcmp(ext_type, ".uno") == 0)))
	good_ext = true;

    if (good_ext) {
	newName.assign(programPath);
    }
    else {
	// Not a known extension so check if we were passed a stream of data
	// that can be parsed.
	// RecipdeDecodeAvailable will check if there is a client that can parse the stream.
	// If there is a client that can parse the stream then the RecipeDecode 
	// command notification is called automatically from inside utlnic. 
	// This is so the same client that said it can parse the stream receives the stream to parse.
	newName.clear();  // clear out the name since it's going to be handled elsewhere.
	bool result = false;
	if (notifyCmdClient()) {
	    d_cmdnotify->RecipeDecodeAvailable(programPath, result, sts());
	}
	if (result == false)
	    d_status->set(EVXA::BAD_STATUS,"checkAndParseKnownRecipe: RecipeDecode Not Available.");
    }	    
}

//
// Check for tpra and restart if necessary
bool ProgramControl_i::checkForTpraAndRestart(const std::string& newName, const char **commandLineArgs)
{
    std::string tpraFileName;
    std::shared_ptr<UTL::TPRA::TpraDetails> tpraDetails;

    // First check to see whether there is a -tpra in the command line arguments
    for (int index = 0; (commandLineArgs && commandLineArgs[index]); ++index)
    {
        if (!strcmp(commandLineArgs[index], "-tpra"))
        {
            tpraFileName = commandLineArgs[++index] ?: "";
            break;
        }
    }

    if (!tpraFileName.empty())
    {
        tpraDetails = std::make_shared<UTL::TPRA::TpraDetails>(tpraFileName);
        if (!tpraDetails->GetErrorString().empty())
        {
            d_status->set(EVXA::LOAD_FAILED, "Illegal Tpra file specified with -tpra option: %s", tpraFileName.c_str());
            return false;
        }
    }
    else // Check for a tpra file associated with the test program or a default TPRA file
    {
        std::string releaseName = LTXC::Cosmos::FileUtil::getTargetName();
        // Check the test program for an associated tpra file, else get the release default
        tpraFileName = UTL::TPRA::GetDefaultTPRAFile(releaseName, newName);
        if (!tpraFileName.empty())
        {
            tpraDetails = std::make_shared<UTL::TPRA::TpraDetails>(tpraFileName);
            if (!tpraDetails->GetErrorString().empty())
            {
                d_status->set(EVXA::LOAD_FAILED, "%s: %s", tpraDetails->GetErrorString().c_str(), newName.c_str());
                return false;
            }
        }
    }

    std::string runningVersion = d_cxn -> getTesterRevision() ?: "";
    std::string runningBuildNumber = d_cxn -> getTesterBuildNumber() ?: "";

    // Check tpraDetails against running release
    std::string desiredVersion = (tpraDetails && tpraDetails->Valid()) ? tpraDetails->GetVersion() : getenv("TARGET_NAME") ?: "";
    std::string desiredBuildNumber = (tpraDetails && tpraDetails->Valid()) ? tpraDetails->GetBuildNumber() : getenv("UTL_TPRA_BUILD_NUMBER") ?: "";

    // update ltxhome to match the release to be loaded
    EVXA::setLtxhome(desiredVersion.c_str(), nullptr, desiredBuildNumber.c_str());

    setenv("DEFAULT_TPRA_FILE", tpraFileName.c_str(), 1);

    // If the running version does not match the specified version, restart tester to the
    // correnct version.
    bool needsRestart = runningVersion != desiredVersion || runningBuildNumber != desiredBuildNumber;

    // Check if we need to restart because utlmon needs to be in a different container
    if(!needsRestart)
    {
        // We are need to run a program thats the same release/build number but we still need to check if the container needs to be changed
        fs::path path = fs::path(EVXA::getLtxhome()?:"").parent_path() / (std::getenv("ARCH_NAME")?:"") / "bin" / "run_in_container";
        pid_t utlmon_pid = getUtlmonPid();
        if (fs::exists(path) && utlmon_pid != 0)
        {
            std::string command =  path.string();
            std::vector<std::string> arguments = {"unrs", std::to_string(utlmon_pid)};
            bp::child process(command, arguments);
            process.wait();
            // If true we need utlmon to be running in another container image
            needsRestart = process.exit_code() == 0?false:true;
        }
    }
    else
    {   //
        // restart the tester with the requested version

        // remove the notify client, it's about to be disconnected
        initNotifyClients();  

        // restart utlmon and faproc
        std::string restartTesterArgs;
        if (tpraFileName.empty() || desiredBuildNumber.empty())
            restartTesterArgs = "-ltx_path " + LTXC::Cosmos::FileUtil::getReleaseArchPath(desiredVersion, desiredBuildNumber);
        else
            restartTesterArgs = "-tpra " + tpraFileName;
            
        if (d_cxn -> restartTester(restartTesterArgs.c_str()) != EVXA::OK)
        {
            d_status->set(EVXA::LOAD_FAILED, "Failed to reconnect to %s %s", desiredVersion.c_str(), desiredBuildNumber.c_str());
            return false;
        }

        // wait for tester to start up
        int timeout = 0;
        bool not_ready = true;
        while ((not_ready = (d_cxn->isTesterReady() == FALSE)) && ++timeout < 900)
            sleep(1);
        if (not_ready)
        {
            d_status->set(EVXA::LOAD_FAILED, "Timed out waiting for tester to start up.");
            return false;
        }
    }
    return true;
}

//-h- ProgramControl::ProgramControl(const TestheadConnection& cxn) 
// 
//       cxn - The TestheadConnection object to copy from.
// 
ProgramControl::ProgramControl(const TestheadConnection& cxn)
    : d_impl(new ProgramControl_i(cxn))
    {
    }

//-h- ProgramControl::~ProgramControl() 
// 
// 
ProgramControl::~ProgramControl()
    { EvxaMutex mutexLock(evxaMutex);
    delete d_impl;
    }


//-h- void setWindowId(long windowId) 
// 
//       windowId - The application window id.
// 
//
void ProgramControl::setWindowId(long windowId)
    { EvxaMutex mutexLock(evxaMutex);
    d_impl->d_windowId = windowId;

    return;
    }

//-h- TestheadConnection *getTestheadConnection()
// 
//     Returns a pointer to the TestheadConnection object
// 
//
TestheadConnection *ProgramControl::getTestheadConnection()
    { EvxaMutex mutexLock(evxaMutex);
    return (d_impl->d_cxn);
    }

//-h- long int getWindowId() 
// 
// 
//
long ProgramControl::getWindowId()
    { EvxaMutex mutexLock(evxaMutex);
    return (d_impl->d_windowId);
    }


//-h- EVXAStatus ProgramControl::setOperationMode() 
// 
// 
//
EVXAStatus ProgramControl::setOperationMode(EVX_OPERATION_MODE mode)
    { EvxaMutex mutexLock(evxaMutex);
    return (d_impl->d_cxn->setOperationMode(mode));

      return (getStatus()); 
    }


//-h- const char *ProgramControl::getUserInfo() const
// 
// 
//
const char *ProgramControl::getUserInfo() const
    { EvxaMutex mutexLock(evxaMutex);
    return (d_impl->d_cxn->getUserInfo());
    return NULL;
    }

EVX_SESSION_TYPE ProgramControl::getSessionConfig() const
{ EvxaMutex mutexLock(evxaMutex);
    EVX_SESSION_TYPE type = EVX_NO_SESSION_TYPE;
   	return EVX_UNISON_SESSION_TYPE;
}

//-h- EVXAStatus ProgramControl::setProgramName ()
//
// This routine changes the the TestProgData ObjName expression and informs
// nicif of the change, effectively renaming the test program. 
//
EVXAStatus ProgramControl::setProgramName(char* name)
{ EvxaMutex mutexLock(evxaMutex);
    {
  if(name == NULL || strlen(name) == 0)
      {
      d_impl->d_status->set( EVXA::NO_FILE_NAME, "No name is given" );
      }
  else if (strlen(name) > MAXPATHLEN)
      d_impl->d_status->set( EVXA::NAME_TOO_LONG, "Name too EVXA_LONG" );
  else
      {
      // Change the program name according to nicif
      d_impl->nicif()->set_program_name(name, d_impl->sts());
      if (!d_impl->d_status->ok())
          return (getStatus());
      
      // Change the program name according to TestProgData
      setExpression("TestProgData.ObjName", name);
      }
    }
  return(getStatus());
}

//-h- const char *ProgramControl::getProgramName() const
// 
// Returns a string with the program name.
//
const char *ProgramControl::getProgramName() const
    { EvxaMutex mutexLock(evxaMutex);
        return(d_impl->d_cxn->getProgramName());

    return NULL;
    }




//-h- const char *ProgramControl::getProgramPath() const
// 
// 
//
const char *ProgramControl::getProgramPath() const
    { EvxaMutex mutexLock(evxaMutex);
        return(d_impl->d_cxn->getProgramPath());

    return NULL;
    }


//-h- const char *ProgramControl::setProgramPath() const
// 
// 
//
EVXAStatus ProgramControl::setProgramPath(const char *path)
    { EvxaMutex mutexLock(evxaMutex);
    return (d_impl->d_cxn->setProgramPath(path));

    return (getStatus()); 
    }


//-h- const char *ProgramControl::getUserName() const
// 
// 
//
const char *ProgramControl::getUserName() const
    { EvxaMutex mutexLock(evxaMutex);
    return (d_impl->d_cxn->getUserName());
    return NULL;
    }


//-h- const char *ProgramControl::getUserId() const
// 
// 
//
const char *ProgramControl::getUserId() const
    { EvxaMutex mutexLock(evxaMutex);
    return (d_impl->d_cxn->getUserId());
    return NULL;
    }


//-h- const char *ProgramControl::getStartTime() const
// 
// 
//
const char *ProgramControl::getStartTime() const
    { EvxaMutex mutexLock(evxaMutex);

    return (d_impl->d_cxn->getStartTime());
    return NULL;
    }


// -h- void ProgramControl::resetDigitalSystem(int test_head, EVXA_ULONG flags)
//
//
void ProgramControl::resetDigitalSystem(EVXA_ULONG flags)
    { EvxaMutex mutexLock(evxaMutex);
    d_impl->eal()->EAL_reset_digital_system(flags, d_impl->sts());
    }


//-h- const char *ProgramControl::getDisplay() const
// 
// 
//
const char *ProgramControl::getDisplay() const
    { EvxaMutex mutexLock(evxaMutex);
    return (d_impl->d_cxn->getDisplay());
    return NULL;
    }
    

//-h- int ProgramControl::isProgramLoaded() const 
// 
// 
//
int ProgramControl::isProgramLoaded() const
    { EvxaMutex mutexLock(evxaMutex);
        return(d_impl->d_cxn->isProgramLoaded());

    return (0);
    }
    

//-h- int ProgramControl::isCadenceLoaded() const
// 
// 
//
int ProgramControl::isCadenceLoaded() const
    {
    return (0);
    }


//-h- int ProgramControl::isEnvisionLoaded() const 
// 
// 
//
//
int ProgramControl::isEnvisionLoaded() const
    { EvxaMutex mutexLock(evxaMutex);
        return(d_impl->d_cxn->isEnvisionLoaded());

    return (0);
    }


//-h- int ProgramControl::isTesterLoaded() const 
// 
// Return 1 if a program is loaded on any head on the tester, else return 0.
//
int ProgramControl::isTesterLoaded() const
    { EvxaMutex mutexLock(evxaMutex);
        return(d_impl->d_cxn->isTesterLoaded());

    return (0);
    }
    

//-h- int ProgramControl::isProgramRunning() const 
// 
// 
//
int ProgramControl::isProgramRunning() const
    { EvxaMutex mutexLock(evxaMutex);
        return(d_impl->d_cxn->isProgramRunning());

    return (0);
    }

//-h- int ProgramControl::isLedRunning() const
//
//
//
int ProgramControl::isLedRunning() const
    { EvxaMutex mutexLock(evxaMutex);
        return(d_impl->d_cxn->isLedRunning());

    return (0);
    }


//-h- int ProgramControl::isGemRunning() const
//
//
//
//
int ProgramControl::isGemRunning() const
    { EvxaMutex mutexLock(evxaMutex);
        return(d_impl->d_cxn->isGemRunning());

    return (0);
    }

GemControlMode ProgramControl::getGemControlMode() const
    { EvxaMutex mutexLock(evxaMutex);
    GemControlMode mode = GemLocal;
        return GemLocal;//temporary, to replace getTSEMControlMode 
    }

bool ProgramControl::isSessionTypeCadence() const
{
    return false;
}

bool ProgramControl::isSessionTypeUnison() const
{ EvxaMutex mutexLock(evxaMutex);
    {
    EVX_SESSION_TYPE type = EVX_NO_SESSION_TYPE;
    d_impl->nicif()->get_session_type(type, d_impl->sts());
    return( type == EVX_UNISON_SESSION_TYPE ? true : false );
}
    return false;

	}

EVXAStatus ProgramControl::setFailLimitOpVar(const char* failLimit)
    { EvxaMutex mutexLock(evxaMutex);
    {
	int num_opvars =  getNumOpVars();
	
    OpVarStruct *opVarList = getOpVarList();
	for (int i = 0; i < num_opvars; i++) 
	{
	   if (!strcmp(opVarList[i].name,"PrintMaxFails"))
	   {
            if (opVarList[i].value_expression)
                delete [] opVarList[i].value_expression;
            opVarList[i].value_expression = new char[strlen(failLimit) + 1];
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
    return(EVXA::NOT_EXIST);
}


const char *ProgramControl::getFailLimitOpVar()
    { EvxaMutex mutexLock(evxaMutex);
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
    }
	return (NULL);
	}

const char *ProgramControl::getMaxLineOpVar()
    { EvxaMutex mutexLock(evxaMutex);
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
	}
	return (NULL);
	}


EVXAStatus ProgramControl::setMaxLineOpVar(const char* maxLine)
    { EvxaMutex mutexLock(evxaMutex);
        {
	int num_opvars =  getNumOpVars();
	
    OpVarStruct *opVarList = getOpVarList();
	for (int i = 0; i < num_opvars; i++) 
	{
	   if (!strcmp(opVarList[i].name,"MaxLinesDisplayed"))
	   {
		if (opVarList[i].value_expression)
			delete [] opVarList[i].value_expression;
		opVarList[i].value_expression = new char[strlen(maxLine) + 1];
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
    return (getStatus());
    }

//-h- EVXAStatus ProgramControl::newProgram(const char* programName, WAIT_MODE waitMode, DISPLAY_MODE displayMode, char** commandLineArgs) 
// 
//       programName - name of new program
//       waitMode    - Flag whether to wait for the action to complete
//                     before returning (defaults to EVXA::WAIT).
//       displayMode -
//       commandLineArgs - command line arguments not recognized in optool, so
//                         need to propagate to envif
// 
//
EVXAStatus ProgramControl::newProgram(const char* programName,
                                      WAIT_MODE waitMode,
                                      DISPLAY_MODE displayMode,
                                      const char **commandLineArgs)
    { EvxaMutex mutexLock(evxaMutex);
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

//-h- EVXAStatus ProgramControl::newProgram(const char* programName, WAIT_MODE waitMode, DISPLAY_MODE displayMode, char** commandLineArgs, EVX_SESSION_TYPE sessionType) 
// 
//       programName - name of new program
//       waitMode    - Flag whether to wait for the action to complete
//                     before returning (defaults to EVXA::WAIT).
//       displayMode -
//       commandLineArgs - command line arguments not recognized in optool, so
//                         need to propagate to envif
// 
//
EVXAStatus ProgramControl::newProgram(EVX_SESSION_TYPE sessionType,
                                      const char* programName,
                                      WAIT_MODE waitMode,
                                      DISPLAY_MODE displayMode,
                                      const char **commandLineArgs)
    { EvxaMutex mutexLock(evxaMutex);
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
    }
    return (getStatus());
    }



//-h- EVXAStatus ProgramControl::newDiagnosticSession(const char* programName, WAIT_MODE waitMode, DISPLAY_MODE displayMode, char** commandLineArgs, EVX_SESSION_TYPE sessionType) 
// 
//       programName - name of new program
//       waitMode    - Flag whether to wait for the action to complete
//                     before returning (defaults to EVXA::WAIT).
//       displayMode -
//       commandLineArgs - command line arguments not recognized in optool, so
//                         need to propagate to envif
// 
//
EVXAStatus ProgramControl::newDiagnosticSession(EVX_SESSION_TYPE sessionType,
                                      const char* programName,
                                      WAIT_MODE waitMode,
                                      DISPLAY_MODE displayMode,
                                      const char** commandLineArgs)
{ EvxaMutex mutexLock(evxaMutex);
    {
	// Set userName, startTime, and display.
	d_impl->setLoadTimeUserData();
    
	// Start envif with a new program.
	d_impl->startEnvif(SMCPLUS, displayMode, commandLineArgs, programName, sessionType); // JT 11-12-98
    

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
    }
    return (getStatus());
}



//-h- EVXAStatus ProgramControl::load(const char *programName,
//                                    WAIT_MODE waitMode,
//                                    DISPLAY_MODE displayMode,
//                                    char** commandLineArgs)
//
//       *programName -
//       waitMode     - Whether or not to wait for the action to complete
//                      before returnind (defaults to WAIT).
//       displayMode  - Whether or not to start graphical tools on the display.
//       commandLineArgs - command line arguments not recognized in optool, so
//                         need to propagate to envif
//
//
EVXAStatus ProgramControl::load(const char* programName, WAIT_MODE waitMode,
                                DISPLAY_MODE displayMode, const char** commandLineArgs)
{
    EvxaMutex mutexLock(evxaMutex);

    STS sts;

    // Let's log the load request
    const char* testerName = getenv("LTX_TESTER");
    log_event((TEXT*)d_impl->d_cxn->getName(), "load", "request",
              EVXA::getApplicationName((char*)testerName),
              "", &sts, d_impl->d_cxn->getHead());

    //check session user against tester owner (tester process owner)
    std::vector<unsigned int> utlmonPids = LTXC::Cosmos::ProcessInfo::getProcessIds("utlmon", true);
    for (unsigned int utlmonPid : utlmonPids)
    {
        std::string utlmonCommandLine = LTXC::Cosmos::ProcessInfo::getCommandLine(utlmonPid);
        if (utlmonCommandLine.find(testerName) != std::string::npos)
        {
            uid_t ownerId = LTXC::Cosmos::ProcessInfo::getProcessOwner(utlmonPid);
            if (ownerId != getuid())            //not the same user
            {
                char           buf_passw[1024];
                struct passwd  password;
                struct passwd* upass = nullptr;

                getpwuid_r(ownerId, &password, buf_passw, 1024, &upass);
                d_impl->d_status->set(EVXA::LOAD_FAILED,
                                    "The current running tester '%s' was started by a different user '%s',"
                                    " you don't have permission to load program, please restart tester!",
                                    testerName, upass ? upass->pw_name : "unknown");
                return (getStatus());
            }
        }
    }

    // The programName passed to startEnvif should be an absolute path.
    static char programPath[FULL_PATH_LEN];
    strcpy(programPath, programName);
    if ((strchr(programName, '<') != programName) && (strchr(programName, '/') != programName))
    {
        char* full_path = full_path_mount((char*)programName);
        if (full_path != NULL)
        {
            strcpy(programPath, full_path);
        }
    }

    // Check if this is a known recipe type to load
    std::string newName("");
    d_impl->checkAndParseKnownRecipe(programPath, newName, this);
    if (!newName.empty())
    {
        EVXAClientHelper::SetLoadedProgram(true, this); //keep track that this process loaded the program.
        // If we are here then we have a program to load versus a recipe.
        // Check here if we are in IMA

        // Check to see if a program is already loaded.  We can't assume that this will
        // will be correctly checked for us, so we need our own failsafe.
        if (d_impl->d_cxn->isProgramLoaded())
        {
            d_impl->d_status->set(EVXA::PROGRAM_LOADED,
                                  "A program is already loaded.");
            return (getStatus());
        }

        // Check for the file at that location.
        if (access(newName.c_str(), F_OK) == -1)
        {
            d_impl->d_status->set(EVXA::FILE_NOT_FOUND,
                                  "File not found: %s", newName.c_str());
            return (getStatus());
        }

        // Check for a readable at that location.
        if (access(newName.c_str(), R_OK) == -1)
        {
            d_impl->d_status->set(EVXA::FILE_NOT_READABLE,
                                  "File not readable: %s", newName.c_str());
            return (getStatus());
        }

        // Check for tpra and restart if necessary
        // Use the passed in file name to be able to find the matching tpra file
        if (!d_impl->checkForTpraAndRestart((newName == programPath ? programName : newName), commandLineArgs))
            return (getStatus());

        // Set userName, startTime, and display.
        d_impl->setLoadTimeUserData();
        if (!d_impl->d_status->ok())
        {
            return getStatus();
        }

        if (waitMode == EVXA::WAIT)
        {
            d_impl->openNotification();
        }

        // Need to save the program name and path, which will be used
        // to log the abortLoad event.
        static char* pname;
        static char  dup_programPath[FULL_PATH_LEN];
        strcpy(dup_programPath, newName.c_str());
        pname = strrchr(dup_programPath, '/');
        if (pname)
        {
            *pname++              = '\0';
            d_impl->d_programName = pname;
            d_impl->d_programPath = dup_programPath;
        }

        // Start envif by loading the given program.            JT 09-24-98
        d_impl->startEnvif(LOAD, displayMode, commandLineArgs, newName.c_str());

        if (waitMode == EVXA::NO_WAIT)
        {
            return (getStatus());
        }

        // Wait for EVX_PROGRAM_LOADED or EVX_PROGRAM_LOAD_FAILED.
        EVX_PROGRAM_STATE states[] = {EVX_PROGRAM_LOADED,
                                      EVX_PROGRAM_LOAD_FAILED,
                                      MAX_EVX_PROGRAM_STATE};

        if (d_impl->waitForNotificationAllSockets(states) != EVXA::OK)
        {
            d_impl->d_status->set(EVXA::LOAD_FAILED);
        }
    }
    return (getStatus());
}

EVXAStatus ProgramControl::loadIMA(unsigned int module, const char *programName, WAIT_MODE waitMode,
                                DISPLAY_MODE displayMode, const char **commandLineArgs) 
    { EvxaMutex mutexLock(evxaMutex);
    STS sts;

  
    return(getStatus());
    }

//-h- EVXAStatus ProgramControl::abortLoad();
//
EVXAStatus ProgramControl::abortLoad(WAIT_MODE waitMode, int waitTime)
    { EvxaMutex mutexLock(evxaMutex);
    STS sts;
    {
    // Let's log the abort load request
    const char* testerName = getenv("LTX_TESTER");
    log_event((TEXT *)d_impl->d_cxn->getName(), "abort", "request",
              EVXA::getApplicationName((char*)testerName),
              "", &sts, d_impl->d_cxn->getHead());
    
    // Clear the program name and path
    d_impl->d_programName.clear();
    d_impl->d_programPath.clear();

    if (waitMode == EVXA::WAIT)
        {
        d_impl->openNotification();
        }

        if (d_impl->abortLoad() != EVXA::OK) 
        { // perform the abortLoad
            d_impl->closeNotification();
            return(getStatus());  // internal abortLoad() failed
        }

    if (waitMode == EVXA::NO_WAIT)
        {
            return(getStatus());
        }
    
    // Wait for EVX_PROGRAM_UNLOADED.
    d_impl->waitForOneNotification(EVX_PROGRAM_UNLOADED, waitTime);
    }
    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::save(const char *programName, WAIT_MODE waitMode) 
// 
//       *programName -
//       waitMode     - Whether or not to wait for the action to complete
//                      before returnind (defaults to WAIT).
// 
//
EVXAStatus ProgramControl::save(const char *programName, WAIT_MODE waitMode)
    { EvxaMutex mutexLock(evxaMutex);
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

    if (waitMode == EVXA::NO_WAIT)
        {
        return (getStatus());
        }
    
    // Wait for EVX_PROGRAM_SAVED.
    EVX_PROGRAM_STATE states[] = { EVX_PROGRAM_SAVED,
                                   MAX_EVX_PROGRAM_STATE };
    
    if (d_impl->waitForNotification(states) != EVXA::OK)
        {
        d_impl->d_status->set(EVXA::SAVE_FAILED);
        }
        return(getStatus());
    }
    return(getStatus());
    }

EVXAStatus ProgramControl::RemoveEngrTools(WAIT_MODE waitMode)
    { EvxaMutex mutexLock(evxaMutex);

    {
       if (waitMode == EVXA::WAIT)
           {
           d_impl->openNotification();
           }

       d_impl->eal()->EAL_KillEngineerModeTools(d_impl->sts());

       if (waitMode == EVXA::NO_WAIT)
           {
           return (getStatus());
           }
    }
    return(getStatus());
    }

//-h- EVXAStatus ProgramControl::unload(WAIT_MODE waitMode, int waitTime, boolean nosave)
// 
//       waitMode     - Whether or not to wait for the action to complete
//                      before returning (defaults to WAIT).
// 
//       waitTime     - Time to wait, in seconds if waitMode is EVXA::WAIT
//                      (0 means wait forever)
// 
//       dontSave     - Whether or not to prompt to save if Cadence is modified
// 
//
EVXAStatus ProgramControl::unload(WAIT_MODE waitMode, int waitTime, boolean dontSave)
    { EvxaMutex mutexLock(evxaMutex);
    {
    EVXAStatus status;
    time_t start_time = time(NULL);

    STS sts;  // use local sts
    // Let's log the unload request
    const char* testerName = getenv("LTX_TESTER");
    log_event((TEXT *)d_impl->d_cxn->getName(), "unload", "request",
              EVXA::getApplicationName((char*)testerName),
              "", &sts, d_impl->d_cxn->getHead());

    
    if (isProgramRunning())
        {
        d_impl->openNotification();
        reset("Resetting before unload because program is executing");
        if (d_impl->d_status->ok())
            {
            int reset_wait = (waitMode == EVXA::WAIT) ? waitTime : 20;
            status = d_impl->waitForOneNotification(EVX_PROGRAM_RESET_DONE, reset_wait);
            if (status == EVXA::CONNECTION_TIMEDOUT)
                {
                // reset didn't finish within timeout period
                d_impl->d_status->force(EVXA::TESTER_NOT_RESET, getStatusBuffer());
                return (getStatus());
                }
            else if (status != EVXA::OK)
                {
                // some other error while waiting for reset done
                return (getStatus());
                }
            }
        else
            {
            // sending reset command failed
            status = getStatus();
            if (status == EVXA::CONNECTION_TIMEDOUT)
                {
                d_impl->d_status->force(EVXA::NO_ENVIF, getStatusBuffer());
                status = getStatus();
                }
            d_impl->closeNotification();
            return status;
            }
        }
    else if (!d_impl->d_status->ok())
        {
        // sending program running command failed
        status = getStatus();
        if (status == EVXA::CONNECTION_TIMEDOUT)
            {
            d_impl->d_status->force(EVXA::NO_NICIF, getStatusBuffer());
            status = getStatus();
            }
        return status;
        }


    
    if (waitMode == EVXA::WAIT)
        {
        d_impl->openNotification();
        }
        
    d_impl->eal()->EAL_release_resources(!dontSave, d_impl->sts());
    if (!d_impl->d_status->ok())
        {
        status = getStatus();
        if (status == EVXA::CONNECTION_TIMEDOUT)
            {
            d_impl->d_status->force(EVXA::NO_ENVIF, getStatusBuffer());
            status = getStatus();
            }
        d_impl->closeNotification();
        return status;
        }

    // Reset all of the user data.
    //d_impl->resetLoadTimeUserData(); // Don't do this here. Let's nicif do it when unload is completed.

    if (waitMode == EVXA::NO_WAIT)
        {
        return (getStatus());
        }
    
    // Wait for EVX_PROGRAM_UNLOADED.
    if (waitTime > 0)
        {
        // only wait for time remaining, always giving at least 1 second
        waitTime -= (int)(time(NULL) - start_time);
        if (waitTime <= 0) waitTime = 1;
        }
    d_impl->waitForOneNotification(EVX_PROGRAM_UNLOADED, waitTime);

    d_impl->nicif()->set_envif_pid(-1, d_impl->sts());
    }
    return (getStatus());
    }
    

//-h- EVXAStatus ProgramControl::overlay(const char *programName) 
// 
//       *programName - The program to overlay.
// 
//
EVXAStatus ProgramControl::overlay(const char *programName )
{ EvxaMutex mutexLock(evxaMutex);
   return overlay( programName, 0, 0, 0, EVXA::WAIT );
}

//-h- EVXAStatus ProgramControl::overlay(const char *programName, int the_autocompile ) 
// 
//       *programName - The program to overlay.
// 
//
EVXAStatus ProgramControl::overlay(const char *programName, int the_autocompile)
{ EvxaMutex mutexLock(evxaMutex);
   return overlay( programName, the_autocompile, 0, 0, EVXA::WAIT );
}


//-h- EVXAStatus ProgramControl::overlay(const char *programName, int the_autocompile, int auto_bins, int extref ) 
// 
//       *programName - The program to overlay.
// 
//
EVXAStatus ProgramControl::overlay(const char *programName, int the_autocompile, int auto_bins, int extref )
{ EvxaMutex mutexLock(evxaMutex);
   return overlay( programName, the_autocompile, auto_bins, extref, EVXA::WAIT );
}


//-h- EVXAStatus ProgramControl::overlay(const char *programName, int the_autocompile, int auto_bins, int extref, WAIT_MODE waitmode ) 
// 
//       *programName - The program to overlay.
// 
//
EVXAStatus ProgramControl::overlay(const char *programName, int the_autocompile, int auto_bins, int extref, WAIT_MODE waitMode)
    { EvxaMutex mutexLock(evxaMutex);
    {
    // First thing first, clear the status
    clearStatus();
    
    STS sts;
    
    // Let's log the abort load request
    const char* testerName = getenv("LTX_TESTER");
    log_event((TEXT *)d_impl->d_cxn->getName(), "overlay", "request",
              EVXA::getApplicationName((char*)testerName),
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

    if ( !d_impl->sts().ok() )  // check the sts status directly
        return (getStatus());
    
    if (waitMode == EVXA::NO_WAIT)
        {
        return (getStatus());
        }

    // Wait for EVX_PROGRAM_READY or EVX_PROGRAM_LOAD_FAILED.
    EVX_PROGRAM_STATE states[] = { EVX_PROGRAM_READY,
                                   EVX_PROGRAM_LOAD_FAILED,
                                   MAX_EVX_PROGRAM_STATE };

    if (d_impl->waitForNotificationAllSockets(states) != EVXA::OK)
        {
        d_impl->d_status->set(EVXA::LOAD_FAILED);
        }
    }
    
    return (getStatus());
    }


//-h- EVXAStatus ProgramControl::start(WAIT_MODE waitMode) const 
// 
//       waitMode     - Whether or not to wait for the action to complete
//                      before returnind (defaults to WAIT).
// 
//
EVXAStatus ProgramControl::start(WAIT_MODE waitMode) const
    { EvxaMutex mutexLock(evxaMutex);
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
    
    if (waitMode == EVXA::WAIT)
        {
        d_impl->openNotification();
        }
        
    d_impl->eal()->EAL_test(d_impl->sts());

    if (waitMode == EVXA::NO_WAIT)
        {
        return (getStatus());
        }
    
    // Wait for run done.
    if (d_impl->waitForNotification() != EVXA::OK)
        {
        //d_impl->d_status->set(EVXA::UNLOAD_FAILED);
        }
    }
    return (getStatus());
    }


//-h- EVXAStatus ProgramControl::restart(WAIT_MODE waitMode) const 
// 
//       waitMode     - Whether or not to wait for the action to complete
//                      before returnind (defaults to WAIT).
// 
//
EVXAStatus ProgramControl::restart(WAIT_MODE waitMode) const
    { EvxaMutex mutexLock(evxaMutex);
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
    
    if (waitMode == EVXA::WAIT)
        {
        d_impl->openNotification();
        }
        
    d_impl->eal()->EAL_retest(d_impl->sts());

    if (waitMode == EVXA::NO_WAIT)
        {
        return (getStatus());
        }
    
    // Wait for run done.
    if (d_impl->waitForNotification() != EVXA::OK)
        {
        //d_impl->d_status->set(EVXA::UNLOAD_FAILED);
        }
    }
    return (getStatus());
    }

//-h- EVXAStatus ProgramControl::dmdPause()
// 
//   Pause is valid only when program is loaded and remote interface is used
//
EVXAStatus ProgramControl::dmdPause()
    { EvxaMutex mutexLock(evxaMutex);
        d_impl->d_status->clear();
        d_impl->d_status->set(EVXA::BAD_STATUS, g_szApplicableForDmdOnly);
        return d_impl->d_status->code();
	}


//-h- EVXAStatus ProgramControl::pause()
// 
//   Pause is valid only when program is loaded
//
EVXAStatus ProgramControl::pause()
    { EvxaMutex mutexLock(evxaMutex);
    {    // clear the previous status first
    clearStatus();
    
    if (!isProgramLoaded())
        {
        d_impl->sts().error(STS_ERROR, "ProgramControl::pause() failed: no program is loaded.\n");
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
    	    d_impl->sts().error(STS_ERROR, "ProgramControl::pause() tester is already in PAUSE state.\n");
	    break;
	default:
	    d_impl->sts().error(STS_ERROR, "ProgramControl::pause() internal error. Unknown switch value: %d\n", retVal);
        }
    }
    return (getStatus());
    }


//-h- EVXAStatus ProgramControl::dmdResume()
// 
// 
//
EVXAStatus ProgramControl::dmdResume()
    { EvxaMutex mutexLock(evxaMutex);
        d_impl->d_status->clear();
        d_impl->d_status->set(EVXA::BAD_STATUS, g_szApplicableForDmdOnly);
        return d_impl->d_status->code();
	}
//-h- EVXAStatus ProgramControl::resume()
// 
// 
//
EVXAStatus ProgramControl::resume()
    { EvxaMutex mutexLock(evxaMutex);
    {
    // clear the previous status first
    clearStatus();
    
    if (!isProgramLoaded())
        {
        d_impl->sts().error(STS_ERROR, "ProgramControl::resume() failed: no program is loaded.\n");
        return (getStatus());
        }
    
    int retVal = isTesterPaused();

    switch (retVal)
	{
	case -1: // error in isTesterPaused()
	    break;
	case 0:  // not in PAUSE state
	    d_impl->sts().error(STS_ERROR, "ProgramControl::resume() tester is NOT in PAUSE state.\n");
	    break;
	case 1:  // in PAUSE state
    	    d_impl->eal()->EAL_resume(d_impl->sts());
	    break;
	default:
	    d_impl->sts().error(STS_ERROR, "ProgramControl::pause() internal error. Unknown switch value: %d\n", retVal);
        }
    }
    return (getStatus());
    }


//-h- int ProgramControl::isTesterPaused()
// 
// 
//
int ProgramControl::isTesterPaused()
    { EvxaMutex mutexLock(evxaMutex);
    {    // clear the previous status first
    clearStatus();
    
    if (!isProgramLoaded())
        {
        d_impl->sts().error(STS_ERROR, "ProgramControl::resume() failed: no program is loaded.\n");
        return 0;
        }

    return (d_impl->eal()->EAL_isTesterPaused(d_impl->sts()));
    }
    return 0;
    }
    
//-h- EVXAStatus ProgramControl::dmdStop() const 
// 
// 
//
EVXAStatus ProgramControl::dmdStop()
    { EvxaMutex mutexLock(evxaMutex);
		d_impl->d_status->clear();
		d_impl->d_status->set(EVXA::BAD_STATUS, g_szApplicableForDmdOnly);
		return d_impl->d_status->code();
	}


//-h- EVXAStatus ProgramControl::reset() const 
// 
// 
//
EVXAStatus ProgramControl::reset(const char* reason)
    {
    {
    //this implmentation did not go through nicif so we don't use the internal status (which is
    //an indication of nicif connection)
    STS sts;

    // SPR 90258: need to log the reset request event 
    const char* testerName = getenv("LTX_TESTER");
    log_event((TEXT *)d_impl->d_cxn->getName(), "reset", "request",
              EVXA::getApplicationName((char*)testerName),
              reason ? reason : (char *)"",
              &sts, 1);
    
    if (!sts.ok())
        fprintf(stderr, "Error: log_event() failed: %s\n", sts.msg());

    //for reset, we want the command to go directly to evtc (main thread) instead of having
    //to go through any other intermediate process (like envif or nicif)
    sts.clear();
    //can not use static here to maintain persisten connection because once restart tester,
    //the client may be still running but tester is gone (evtc is gone) so the socket connection
    //is gone but the pointer is not NULL, besides that, since we are doing a reset operation
    //here, maintain a persistent connection does not really buy us anything - yufeng 02/01/2005
    if (testerName)
        {
        SOCK_IPC *evtcMainSock = new SOCK_IPC((char *)testerName, eEvTC_main, sts);

        //set the reset command (DEV_TCIF is evtc main, since we write to evtc main directly, the
        //dest information does not matter)
        IPC_MSG reset_msg;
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
    return EVXA::OK;
    }


//-h- int ProgramControl::checkReset()
// 
// checks to see if a reset occured
//
int ProgramControl::checkReset()
    { EvxaMutex mutexLock(evxaMutex);
    {
    BOOL resetOccured = NO;
    d_impl->eal()->EAL_check_reset(resetOccured, d_impl->sts());
    return resetOccured ? 1 : 0;
    }
    return 0;
    }


//-h- EVXAStatus ProgramControl::halt() 
// 
// 
//
EVXAStatus ProgramControl::halt(const char* reason)
    { EvxaMutex mutexLock(evxaMutex);
    return (reset(reason));

        return (getStatus()); 
    }


//-h- EVXAStatus ProgramControl::fault() const 
// 
// 
//
EVXAStatus ProgramControl::fault() const
    { EvxaMutex mutexLock(evxaMutex);
    return (getStatus());
    }


//-h- EVX_Filter ProgramControl::getBreak() 
// 
// 
//
EVX_Filter ProgramControl::getBreak()
    { EvxaMutex mutexLock(evxaMutex);
    EVX_Filter filter = EVX_FilterOff;
    d_impl->eal()->EAL_get_break(filter, d_impl->sts());

    return (filter);
    }


//-h- EVXAStatus ProgramControl::setBreak(EVX_Filter filter) 
// 
//       filter -
// 
//
EVXAStatus ProgramControl::setBreak(EVX_Filter filter)
    { EvxaMutex mutexLock(evxaMutex);
    d_impl->eal()->EAL_set_break(filter, d_impl->sts());

    return(getStatus());
    }


//-h- list<string> ProgramControl::getBreakpointList() 
// 
//       name -
// 
//
EVX_BREAKPOINT_LIST ProgramControl::getBreakpointList() { EvxaMutex mutexLock(evxaMutex);
    {
    EVX_BREAKPOINT_LIST blist;
    d_impl->eal()->EAL_getBreakpointList( blist, d_impl->sts() );
    return blist;
}
}


//-h- bool ProgramControl::getBreakpointStatus( const char *name ) 
// 
//       name -
// 
//
BOOL ProgramControl::getBreakpointStatus( const char *name ) { EvxaMutex mutexLock(evxaMutex); 
    {
    BOOL selected;
    d_impl->eal()->EAL_getBreakpointStatus( name, selected, d_impl->sts() );
    return selected;
}
}


//-h- EVXAStatus ProgramControl::setBreakpointStatus( const char *name, bool enable ) 
// 
//       name -
//       active -
// 
//
EVXAStatus ProgramControl::setBreakpointStatus( const char *name, BOOL selected ) 
    { EvxaMutex mutexLock(evxaMutex);
    d_impl->eal()->EAL_setBreakpointStatus( name, selected, d_impl->sts() );

    return(getStatus());
}


//-h- std::string ProgramControl::getBreakpointState()
// 
//
std::string ProgramControl::getBreakpointState()
{ EvxaMutex mutexLock(evxaMutex);
    {
    std::string state;
    d_impl->eal()->EAL_getBreakpointState(state, d_impl->sts());
    return state;
}
}


//-h- EVX_Filter ProgramControl::getTrace() 
// 
// 
//
EVX_Filter ProgramControl::getTrace()
    { EvxaMutex mutexLock(evxaMutex);
    EVX_Filter filter = EVX_FilterOff;
    {
    d_impl->eal()->EAL_get_trace(filter, d_impl->sts());
    return (filter);
    }
    }


//-h- EVXAStatus ProgramControl::setTrace(EVX_Filter filter) 
// 
//       filter -
// 
//
EVXAStatus ProgramControl::setTrace(EVX_Filter filter)
    { EvxaMutex mutexLock(evxaMutex);
    d_impl->eal()->EAL_set_trace(filter, d_impl->sts());

    return(getStatus());
    }


//-h- EVX_Filter ProgramControl::getDatalog() 
// 
// 
//
EVX_Filter ProgramControl::getDatalog()
    { EvxaMutex mutexLock(evxaMutex);
    EVX_Filter filter = EVX_FilterOff;
    {
    d_impl->eal()->EAL_get_datalog(filter, d_impl->sts());
    return (filter);
    }
    }


//-h- EVXAStatus ProgramControl::setDatalog(EVX_Filter filter) 
// 
//       filter -
// 
//
EVXAStatus ProgramControl::setDatalog(EVX_Filter filter)
    { EvxaMutex mutexLock(evxaMutex);
    d_impl->eal()->EAL_set_datalog(filter, d_impl->sts());

    return(getStatus());
    }


//-h- EVX_Filter ProgramControl::getOverride() 
// 
// 
//
EVX_Filter ProgramControl::getOverride()
    { EvxaMutex mutexLock(evxaMutex);
    EVX_Filter filter = EVX_FilterOff;
    {
    d_impl->eal()->EAL_get_override(filter, d_impl->sts());
    return (filter);
    }
    }


//-h- EVXAStatus ProgramControl::setOverride(EVX_Filter filter) 
// 
//       filter -
// 
//
EVXAStatus ProgramControl::setOverride(EVX_Filter filter)
    { EvxaMutex mutexLock(evxaMutex);
    d_impl->eal()->EAL_set_override(filter, d_impl->sts());

    return(getStatus());
    }


//-h- EVX_FlowPolicy ProgramControl::getFlowPolicy() 
// 
// 
//
EVX_FlowPolicy ProgramControl::getFlowPolicy()
    { EvxaMutex mutexLock(evxaMutex);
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
    }


//-h- EVXAStatus ProgramControl::setFlowPolicy(EVX_FlowPolicy policy) 
// 
//       policy -
// 
//
EVXAStatus ProgramControl::setFlowPolicy(EVX_FlowPolicy policy)
    { EvxaMutex mutexLock(evxaMutex);
    {
    EVX_Filter override;
    const char *fast_bin;

        switch (policy) {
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
    setOverride (override);
    }
    return(getStatus());
    }


//-h- const char *ProgramControl::getExpression(const char *exprName,
//                                              EVX_EXPR_DISPLAY_MODE displayMode) 
// 
//       *exprName   -
//       displayMode -
// 
//
const char *ProgramControl::getExpression(const char *exprName,
                                          EVX_EXPR_DISPLAY_MODE displayMode)
    { EvxaMutex mutexLock(evxaMutex);
    {
    BOOL rpcStatus = TRUE;
    ev_ExprDisplayMode evDisplayMode = (ev_ExprDisplayMode)displayMode;
    char *rval = 0;
    d_impl->eal()->EAL_get_expression(rpcStatus, exprName, evDisplayMode,
                                      rval, d_impl->sts());
    d_impl->d_expression = rval;
    //free memory to prevent MLK
        if (rval)
            delete [] rval;
    }
    return (d_impl->d_expression);
    }


//-h- EVXAStatus ProgramControl::setExpression(const char *exprName,
//                                             const char *exprValue) 
// 
//       *exprName  -
//       *exprValue -
// 
//
EVXAStatus ProgramControl::setExpression(const char *exprName,
                                         const char *exprValue)
    { EvxaMutex mutexLock(evxaMutex);
    {
    BOOL rpcStatus = TRUE;
    d_impl->eal()->EAL_set_expression(rpcStatus, exprName, exprValue,
                                      d_impl->sts());
    }
    return(getStatus());
    }


//-h- const char *ProgramControl::getComments(EVX_COMMENT_TYPE commentType) 
// 
//       commentType -
// 
//
const char *ProgramControl::getComments(EVX_COMMENT_TYPE commentType)
    { EvxaMutex mutexLock(evxaMutex);
    {
    char *rval = 0;
    d_impl->eal()->EAL_get_comments(rval, commentType, d_impl->sts());
    
    d_impl->d_comments = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    }
    return (d_impl->d_comments);
    }


//-h- EVXAStatus ProgramControl::setComments(EVX_COMMENT_TYPE commentType,
//                                           const char *comments) 
// 
//       commentType -
//       *comments   -
// 
//
EVXAStatus ProgramControl::setComments(EVX_COMMENT_TYPE commentType,
                                       const char *comments)
    { EvxaMutex mutexLock(evxaMutex);
    d_impl->eal()->EAL_set_comments(commentType, comments, d_impl->sts());

    return(getStatus());
    }


//-h- int ProgramControl::getNumberCounters() 
// 
// 
//
int ProgramControl::getNumberCounters()
    { EvxaMutex mutexLock(evxaMutex);
    int rval = 0;
    d_impl->eal()->EAL_get_number_counters(rval, d_impl->sts());

    return (rval);
    }


//-h- int ProgramControl::getCounterValue(int counterNumber) 
// 
//       counterNumber -
// 
//
int ProgramControl::getCounterValue(int counterNumber)
    { EvxaMutex mutexLock(evxaMutex);
    int rval = 0;
    d_impl->eal()->EAL_get_counter_value(rval, counterNumber, d_impl->sts());

    return (rval);
    }


//-h- EVXAStatus ProgramControl::setCounterValue(int counterNumber,
//                                               int counterValue) 
// 
//       counterNumber -
//       counterValue  -
// 
//
EVXAStatus ProgramControl::setCounterValue(int counterNumber, int counterValue)
    { EvxaMutex mutexLock(evxaMutex);
    {
    d_impl->eal()->EAL_set_counter_value(counterNumber, counterValue,
                                         d_impl->sts());
    }
    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::resetAllCounters() 
// 
// 
//
EVXAStatus ProgramControl::resetAllCounters()
    { EvxaMutex mutexLock(evxaMutex);
    d_impl->eal()->EAL_reset_all_counters(d_impl->sts());

    return(getStatus());
    }


//-h- const char *ProgramControl::getLotInformation(EVX_LOTINFO_TYPE lotInfoType) 
// 
//       lotInfoType -
// 
//
const char *ProgramControl::getLotInformation(EVX_LOTINFO_TYPE lotInfoType)
    { EvxaMutex mutexLock(evxaMutex);
    {
    char *rval = 0;
    d_impl->eal()->EAL_get_lot_information(rval, lotInfoType, d_impl->sts());
    d_impl->d_lotInfo = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
        return(d_impl->d_lotInfo);
    }
    return NULL;
    }


//-h- EVXAStatus ProgramControl::setLotInformation(EVX_LOTINFO_TYPE lotInfoType, const char *info) 
// 
//       lotInfoType -
//       *info       -
// 
//
EVXAStatus ProgramControl::setLotInformation(EVX_LOTINFO_TYPE lotInfoType,
                                             const char *info)
    { EvxaMutex mutexLock(evxaMutex);
    d_impl->eal()->EAL_set_lot_information(lotInfoType, info, d_impl->sts());

    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::resetAllLotInformation() 
// 
// 
//
EVXAStatus ProgramControl::resetAllLotInformation()
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_reset_all_lot_information(d_impl->sts());

    return(getStatus());
    }

EVXAStatus ProgramControl::setLotRetest(bool is_retest_lot, const std::vector<int> &retest_hwbins)
{
    if (d_impl->d_cxn->d_impl->getTesterVersion() >= 1709)
    {
        EvxaMutex mutexLock(evxaMutex);
        TestExecType type;
        getTestExecType(type);

        {
            d_impl->eal()->EAL_SetLotRetest(is_retest_lot, retest_hwbins, d_impl->sts());
        }
    }
    else
        d_impl->d_cxn->d_impl->d_status->set(EVXAStatus::NOT_EXIST, "ProgramControl::setLotRetest is not supported under this version of Unison");

    return ( getStatus() );
}

EVXAStatus ProgramControl::getLotRetest(bool &is_retest_lot, std::vector<int> &retest_hwbins)
{
    if (d_impl->d_cxn->d_impl->getTesterVersion() >= 1709)
    {
        EvxaMutex mutexLock(evxaMutex);
        TestExecType type;
        getTestExecType(type);
        {
            d_impl->eal()->EAL_GetLotRetest(is_retest_lot, retest_hwbins, d_impl->sts());
        }
    }
    else
        d_impl->d_cxn->d_impl->d_status->set(EVXAStatus::NOT_EXIST, "ProgramControl::getLotRetest is not supported under this version of Unison");
    return ( getStatus() );
}

EVXAStatus ProgramControl::setLotRetest(bool is_retest_lot, const std::vector<std::string> &retest_binnames)
{
    if (d_impl->d_cxn->d_impl->getTesterVersion() >= 1709)
    {
    EvxaMutex mutexLock(evxaMutex);
    {
        d_impl->eal()->EAL_SetLotRetest(is_retest_lot, retest_binnames, d_impl->sts());
    }
    }
    else
        d_impl->d_cxn->d_impl->d_status->set(EVXAStatus::NOT_EXIST, "ProgramControl::setLotRetest is not supported under this version of Unison");
    return ( getStatus() );
}

EVXAStatus ProgramControl::getLotRetest(bool &is_retest_lot, std::vector<std::string> &retest_binnames)
{
    if (d_impl->d_cxn->d_impl->getTesterVersion() >= 1709)
    {
        EvxaMutex mutexLock(evxaMutex);

        {
            d_impl->eal()->EAL_GetLotRetest(is_retest_lot, retest_binnames, d_impl->sts());
        }
    }
    else
        d_impl->d_cxn->d_impl->d_status->set(EVXAStatus::NOT_EXIST, "ProgramControl::setLotRetest is not supported under this version of Unison");
    return ( getStatus() );
}

//-h- int ProgramControl::getPerformanceState(EVX_PERFORMANCE_STATE state) 
// 
//       state -
// 
//
int ProgramControl::getPerformanceState(EVX_PERFORMANCE_STATE state)
    { EvxaMutex mutexLock(evxaMutex);
    int rval = 0;

    d_impl->eal()->EAL_get_performance_state(rval, state, d_impl->sts());

    return (rval);
    }


//-h- EVXAStatus ProgramControl::setPerformanceState(EVX_PERFORMANCE_STATE state,
//                                                   int stateValue) 
// 
//       state      -
//       stateValue -
// 
//
EVXAStatus ProgramControl::setPerformanceState(EVX_PERFORMANCE_STATE state,
                                               int stateValue)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_performance_state(state, stateValue, d_impl->sts());

    return(getStatus());
    }


//-h- const char *ProgramControl::getPerformanceString(EVX_PERFORMANCE_TYPE perfType) 
// 
//       perfType -
// 
//
const char *ProgramControl::getPerformanceString(EVX_PERFORMANCE_TYPE perfType)
    { EvxaMutex mutexLock(evxaMutex);

    {
    char *rval = 0;
    d_impl->eal()->EAL_get_performance_string(rval, perfType, d_impl->sts());
    d_impl->d_performance = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    }
    return (d_impl->d_performance);
    }


//-h- EVXAStatus ProgramControl::updatePerformance() 
// 
// 
//
EVXAStatus ProgramControl::updatePerformance()
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_update_performance(d_impl->sts());

    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::profilerStart(int doTc, int doTpa) 
// 
//       doTc  -
//       doTpa -
// 
//
EVXAStatus ProgramControl::profilerStart(int doTpa, int doTc)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_profiler_start(doTpa, doTc, d_impl->sts());

    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::profilerStop() 
// 
// 
//
EVXAStatus ProgramControl::profilerStop()
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_profiler_stop(d_impl->sts());

    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::profilerTransfer(const char *profileName) 
// 
//       *profileName -
// 
//
EVXAStatus ProgramControl::profilerTransfer(const char *profileName)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_profiler_transfer((char *)profileName, d_impl->sts());

    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::profilerReset() 
// 
// 
//
EVXAStatus ProgramControl::profilerReset()
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_profiler_reset(d_impl->sts());

    return(getStatus());
    }

EVXAStatus ProgramControl::startNautoProfiling( const char* the_path,
						int         the_program,
						int         the_level,
						int         the_wfc,
						int         the_html,
						WAIT_MODE   waitMode )
{ EvxaMutex mutexLock(evxaMutex);

    {
        if (the_path && the_path[0]) setProfilerPath( the_path );
   setProfilerMode( the_program ? EVX_PROFILER_PROGRAM : EVX_PROFILER_TEST );
   setProfilerLevel(( boolean )the_level );
   setProfilerWFC(( boolean )the_wfc );
   setProfilerHTML(( boolean )the_html );
   EVXAStatus status = start( waitMode );
   setProfilerMode( EVX_PROFILER_OFF );
   return status;
}
    return EVXA::OK;
    }

const envDbgData& ProgramControl::ENVDebugOption( int the_nums, const char* the_option[],
                                                  bool the_syntax )
{ EvxaMutex mutexLock(evxaMutex);
   static envDbgData data;
   d_impl->eal()->EAL_ENVDebugOption( the_nums, the_option, the_syntax, data, d_impl->sts() );
   return( data );
}

//-h- int ProgramControl::getProfilerTpaState() 
// 
// 
//
int ProgramControl::getProfilerTpaState()
    { EvxaMutex mutexLock(evxaMutex);
    int rval = 0;

    d_impl->eal()->EAL_get_profiler_TPA_state(rval, d_impl->sts());

    return (rval);
    }


//-h- EVXAStatus ProgramControl::setProfilerTpaState(int state) 
// 
//       state -
// 
//
EVXAStatus ProgramControl::setProfilerTpaState(int state)
    { EvxaMutex mutexLock(evxaMutex);

    {
    int tcState = getProfilerTcState();
    
    d_impl->eal()->EAL_set_TPA_TC(state, tcState, d_impl->sts());
    }
    return(getStatus());
    }


//-h- int ProgramControl::getProfilerTcState() 
// 
// 
//
int ProgramControl::getProfilerTcState()
    { EvxaMutex mutexLock(evxaMutex);
    int rval = 0;

    d_impl->eal()->EAL_get_profiler_TC_state(rval, d_impl->sts());

    return (rval);
    }


//-h- EVXAStatus ProgramControl::setProfilerTcState(int state) 
// 
//       state -
// 
//
EVXAStatus ProgramControl::setProfilerTcState(int state)
    { EvxaMutex mutexLock(evxaMutex);

    {
    int tpaState = getProfilerTpaState();
    
    d_impl->eal()->EAL_set_TPA_TC(tpaState, state, d_impl->sts());
    }
    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::setProfilerState(int tpaState, int tcState) 
// 
//       tpaState -
//       tcState  -
// 
//
EVXAStatus ProgramControl::setProfilerState(int tpaState, int tcState)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_TPA_TC(tpaState, tcState, d_impl->sts());

    return(getStatus());
    }


//-h- int ProgramControl::getProfilerMode() 
// 
// 
//
EVX_PROFILER_MODE ProgramControl::getProfilerMode()
    { EvxaMutex mutexLock(evxaMutex);
    EVX_PROFILER_MODE rval = EVX_PROFILER_OFF;

    d_impl->eal()->EAL_get_profiler_mode(rval, d_impl->sts());

    return (rval);
    }


//-h- EVXAStatus ProgramControl::setProfilerMode(int mode) 
// 
//       mode -
// 
//
EVXAStatus ProgramControl::setProfilerMode(EVX_PROFILER_MODE mode)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_profiler_mode(mode, d_impl->sts());

    return(getStatus());
    }


//-h- const char *ProgramControl::getProfilerName() 
// 
// 
//
const char *ProgramControl::getProfilerName()
    { EvxaMutex mutexLock(evxaMutex);

    {
    char *rval = 0;
    d_impl->eal()->EAL_get_profiler_name(rval, d_impl->sts());
    d_impl->d_profilerName = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    }
    return (d_impl->d_profilerName);
    }


//-h- const char *ProgramControl::getProfilerPath() 
// 
// 
//
const char *ProgramControl::getProfilerPath()
    { EvxaMutex mutexLock(evxaMutex);

    {
    char *rval = 0;
    d_impl->eal()->EAL_get_profiler_path(rval, d_impl->sts());
    d_impl->d_profilerPath = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    }
    return (d_impl->d_profilerPath);
    }

//-h- EVXAStatus ProgramControl::setProfilerName(const char *name) 
// 
//       *name -
// 
//
EVXAStatus ProgramControl::setProfilerName(const char *name)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_profiler_name(name, d_impl->sts());

    return(getStatus());
    }

//-h- EVXAStatus ProgramControl::setProfilerPath(const char *path) 
// 
//       *path -
// 
//
EVXAStatus ProgramControl::setProfilerPath(const char *path)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_profiler_path(path, d_impl->sts());

    return(getStatus());
    }

//-h- booleanProgramControl::getProfilerLevel() 
boolean ProgramControl::getProfilerLevel()
    { EvxaMutex mutexLock(evxaMutex);

    {
    boolean rval = FALSE;
    d_impl->eal()->EAL_get_profiler_level(rval, d_impl->sts());
    return (rval);
    }
    }

//-h- booleanProgramControl::getProfilerMakecsv() 
boolean ProgramControl::getProfilerMakecsv()
    { EvxaMutex mutexLock(evxaMutex);

    {
    boolean rval = FALSE;
    d_impl->eal()->EAL_get_profiler_makecsv(rval, d_impl->sts());
    return (rval);
    }
    }

//-h- booleanProgramControl::getProfilerWFC() 
boolean ProgramControl::getProfilerWFC()
    { EvxaMutex mutexLock(evxaMutex);

    {
    boolean rval = FALSE;
    d_impl->eal()->EAL_get_profiler_wfc(rval, d_impl->sts());
    return (rval);
    }
    }

//-h- booleanProgramControl::getProfilerHTML() 
boolean ProgramControl::getProfilerHTML()
    { EvxaMutex mutexLock(evxaMutex);

    {
    boolean rval = FALSE;
    d_impl->eal()->EAL_get_profiler_html(rval, d_impl->sts());
    return (rval);
    }
    }

unsigned int ProgramControl::getProfilerPresentation()
    { EvxaMutex mutexLock(evxaMutex);

    {
    unsigned int rval = FALSE;
    d_impl->eal()->EAL_get_profiler_presentation(rval, d_impl->sts());
    return (rval);
    }
    }

bool ProgramControl::getProfilerEnableStats()
{ 
  EvxaMutex mutexLock(evxaMutex);

    {
      bool rval = false;
      d_impl->eal()->EAL_get_profiler_enable_stats(rval, d_impl->sts());
      return (rval);
    }
}

EVXAStatus ProgramControl::setProfilerEnableStats( bool the_value )
{ 
  EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_profiler_enable_stats(the_value, d_impl->sts());

  return(getStatus());
}

int ProgramControl::getProfilerSampleSize()
{ 
  EvxaMutex mutexLock(evxaMutex);

    {
      int rval = false;
      d_impl->eal()->EAL_get_profiler_sample_size(rval, d_impl->sts());
      return (rval);
    }
}

EVXAStatus ProgramControl::setProfilerSampleSize( int the_value )
{ 
  EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_profiler_sample_size(the_value, d_impl->sts());

  return(getStatus());
}


//-h- EVXAStatus ProgramControl::setProfilerLevel() 
EVXAStatus ProgramControl::setProfilerLevel( boolean the_value )
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_profiler_level(the_value, d_impl->sts());

    return(getStatus());
    }

//-h- EVXAStatus ProgramControl::setProfilerMakecsv() 
EVXAStatus ProgramControl::setProfilerMakecsv( boolean the_value )
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_profiler_makecsv(the_value, d_impl->sts());

    return(getStatus());
    }

//-h- booleanProgramControl::setProfilerWFC() 
EVXAStatus ProgramControl::setProfilerWFC( boolean the_value )
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_profiler_wfc(the_value, d_impl->sts());

    return(getStatus());
    }

//-h- booleanProgramControl::setProfilerHTML() 
EVXAStatus ProgramControl::setProfilerHTML( boolean the_value )
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_profiler_html(the_value, d_impl->sts());

    return(getStatus());
    }

EVXAStatus ProgramControl::setProfilerPresentation( unsigned int the_value )
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_profiler_presentation(the_value, d_impl->sts());

    return(getStatus());
    }

//-h- bool ProgramControl::getShowAllExecTime()
bool ProgramControl::getShowAllExecTime( void )
{ EvxaMutex mutexLock(evxaMutex);
   bool rval = false;

   d_impl->eal()->EAL_get_ShowAllExecTime( rval, d_impl->sts() );

   return( rval );
}

//-h- bool ProgramControl::setShowAllExecTime()
EVXAStatus ProgramControl::setShowAllExecTime( bool the_value )
{ EvxaMutex mutexLock(evxaMutex);

   d_impl->eal()->EAL_set_ShowAllExecTime( the_value, d_impl->sts() );

   return( getStatus() );
}

// BSB 150549 11-20-2013 TransientDetect support
//-h- bool ProgramControl::getTransientDetect()
bool ProgramControl::getTransientDetect( const char *paramName )
{
    bool rval = false;
    if (d_impl->d_cxn->d_impl->getTesterVersion() >= 510)
    {
        EvxaMutex mutexLock(evxaMutex);

            d_impl->eal()->EAL_get_TransientDetect( paramName, rval, d_impl->sts() );
    }
    else
    {
        d_impl->d_cxn->d_impl->d_status->set(EVXAStatus::NOT_EXIST, "ProgramControl::getTransientDetect is not supported under this version of Unison");
    }
    return( rval );
}

// BSB 150549 11-20-2013 TransientDetect support
//-h- bool ProgramControl::setTransientDetect()
EVXAStatus ProgramControl::setTransientDetect(  const char *paramName, bool the_value )
{
    if (d_impl->d_cxn->d_impl->getTesterVersion() >= 510)
    {
        // first of all we should check if both flags not come true
        if (the_value == true)
        {
            bool bNextFlag = false;
            const char* pVoltageEnable = "VoltageEnable";
            const char* pCurrentEnable = "CurrentEnable";

            if (strcmp(paramName, pVoltageEnable) == 0)
            {
                bNextFlag = getTransientDetect(pCurrentEnable);
                clearStatus();
            }
            else if (strcmp(paramName, pCurrentEnable) == 0)
            {
                bNextFlag = getTransientDetect(pVoltageEnable);
                clearStatus();
            }

            if (bNextFlag)
            {
                // unable to set
                d_impl->sts().error(STS_ERROR,
                        "VoltageEnable and CurrentEnable flags can be enabled one at a time. Both can be disabled.\n");
                return (getStatus());
            }
        }

        EvxaMutex mutexLock(evxaMutex);

            d_impl->eal()->EAL_set_TransientDetect( paramName, the_value, d_impl->sts() );

        return(getStatus());
    }
    else
    {
        d_impl->d_cxn->d_impl->d_status->set(EVXAStatus::NOT_EXIST, "ProgramControl::setTransientDetect is not supported under this version of Unison");
        return (getStatus());
    }
}

//-h- EVXAStatus ProgramControl::recalibrateTester() 
// 
// 
//
EVXAStatus ProgramControl::recalibrateTester()
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_recalibrate_tester(d_impl->sts());

    return(getStatus());
    }


//-h- int getNumActiveObjects(EVX_ACTIVEOBJECT_TYPE type) 
// 
//       type -
// 
//
int ProgramControl::getNumActiveObjects(EVX_ACTIVEOBJECT_TYPE type)
    { EvxaMutex mutexLock(evxaMutex);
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
const char *ProgramControl::returnActiveObjects(EVX_ACTIVEOBJECT_TYPE type, int activeObject)
    { EvxaMutex mutexLock(evxaMutex);

    {
    static HString objectName;
    char *rval = 0;
    d_impl->eal()->EAL_return_active_objects(rval, type, activeObject, d_impl->sts());
    objectName = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (objectName);
    }
    }


//-h- const char *getActiveObject(EVX_ACTIVEOBJECT_TYPE type) 
// 
//       type -
// 
//
const char *ProgramControl::getActiveObject(EVX_ACTIVEOBJECT_TYPE type)
    { EvxaMutex mutexLock(evxaMutex);

    {
    static HString objectName;
    char *rval = 0;
    d_impl->eal()->EAL_get_active_object(rval, type, d_impl->sts());
    objectName = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (objectName);
    }
    }


//-h- EVXAStatus setActiveObject(EVX_ACTIVEOBJECT_TYPE type, const char* objectName) 
// 
//       type       -
//       objectName -
// 
//
EVXAStatus ProgramControl::setActiveObject(EVX_ACTIVEOBJECT_TYPE type, const char* objectName)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_active_object(type, objectName, d_impl->sts());

    return(getStatus());
    }


//-h- const char *getSampleFreq() 
// 
// 
//
const char *ProgramControl::getSampleFreq()
    { EvxaMutex mutexLock(evxaMutex);

    {
    static HString freq;
    char *rval = 0;
    d_impl->eal()->EAL_get_sample_freq(rval, d_impl->sts());
    freq = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (freq);
    }
    }

//-h- const char *getSampleFreqForStream(int dlogIndex) 
// 
// 
//
const char *ProgramControl::getSampleFreqForStream(int dlogIndex)
    { EvxaMutex mutexLock(evxaMutex);

    {
    static HString freq;
    char *rval = 0;
    d_impl->eal()->EAL_get_sample_freq_for_dlog(dlogIndex, rval, d_impl->sts());
    freq = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (freq);
    }
    }

//-h- EVXAStatus setSampleFreq(const char *freq) 
// 
//       *freq -
// 
//
EVXAStatus ProgramControl::setSampleFreq(const char *freq)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_sample_freq(freq, d_impl->sts());

    return(getStatus());
    }

//-h- EVXAStatus setSampleFreqForStream(int dlogIndex, const char *freq) 
// 
//       *freq -
// 
//
EVXAStatus ProgramControl::setSampleFreqForStream(int dlogIndex, const char *freq)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_sample_freq_for_dlog(dlogIndex, freq, d_impl->sts());

    return(getStatus());
    }


//-h- EVXAStatus setTestIdForStream(int dlogIndex, const char *freq) 
// 
//       *freq -
// 
//
EVXAStatus ProgramControl::setTestIdForStream(int dlogIndex, const char *freq)
{ EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_testid_for_dlog(dlogIndex, freq, d_impl->sts());

    return(getStatus());
}

//-h- const char *getTestIdForStream(int dlogIndex) 
// 
// 
//
const char *ProgramControl::getTestIdForStream(int dlogIndex, int displayMode)
{ EvxaMutex mutexLock(evxaMutex);

    {
    static HString testid;
    char *rval = 0;
    d_impl->eal()->EAL_get_testid_for_dlog(dlogIndex, displayMode, rval, d_impl->sts());
    testid = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (testid);
}
}

//-h- EVXAStatus setDatalogFileFreq(int dlogIndex, const char *freq) 
// 
//       *freq -
// 
//
EVXAStatus ProgramControl::setDatalogFileFreq(int dlogIndex, const char *ffreq)
{ EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_file_freq_for_dlog(dlogIndex, ffreq, d_impl->sts());

    return(getStatus());
}

//-h- const char *getDatalogFileFreq(int dlogIndex) 
// 
// 
//
const char *ProgramControl::getDatalogFileFreq(int dlogIndex, int displayMode)
{ EvxaMutex mutexLock(evxaMutex);

    {
    static HString filefreq;
    char *rval = 0;
    d_impl->eal()->EAL_get_file_freq_for_dlog(dlogIndex, displayMode, rval, d_impl->sts());
    filefreq = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (filefreq);
}
}


//-h- EVXAStatus setDatalogFileDestination(int dlogIndex, const char* fdest, int DisplayMode) 
// 
//       dlogIndex       for Datalog Index (stream)
//       *fdest -        File destination to set inside DatalogObject 
//
//
EVXAStatus ProgramControl::setDatalogFileDestination(int dlogIndex, const char *fdest)
{ EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_file_dest_for_dlog(dlogIndex, fdest, d_impl->sts());

    return(getStatus());
}

//-h- const char *getDatalogFileDestination(int dlogIndex, int displayMode) 
// 
//       dlogIndex   -
//       displayMode -
// 
//
const char *ProgramControl::getDatalogFileDestination(int dlogIndex, int displayMode)
    { EvxaMutex mutexLock(evxaMutex);

    {
    static HString datalogFileDst;
    char *rval = 0;
    d_impl->eal()->EAL_get_file_dest_for_dlog(dlogIndex, displayMode, rval, d_impl->sts());
    datalogFileDst = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (datalogFileDst);
    }
    }

// 
EVXAStatus ProgramControl::setDatalogType(int dlogIndex, const char *type)
{ EvxaMutex mutexLock(evxaMutex);

        d_impl->eal()->EAL_set_type_for_dlog(dlogIndex, type, d_impl->sts());

    return (getStatus());
}

//
const char *ProgramControl::getDatalogType(int dlogIndex)
{ EvxaMutex mutexLock(evxaMutex);

    {
        static HString type;
        char *rval = 0;
        d_impl->eal()->EAL_get_type_for_dlog(dlogIndex, rval, d_impl->sts());
        type = rval;
        if (rval) delete [] rval;
        return (type);
    }
}

//-h- const char *getFunctionFailcount() 
// 
// 
//
const char *ProgramControl::getFunctionFailcount()
    { EvxaMutex mutexLock(evxaMutex);

    {
    static HString failcountValue;
    char *rval = 0;
    d_impl->eal()->EAL_get_function_failcount(rval, d_impl->sts());
    failcountValue = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (failcountValue);
    }
    }


//-h- EVXAStatus setFunctionFailcount(const char *failcountValue) 
// 
//       *failcountValue -
// 
//
EVXAStatus ProgramControl::setFunctionFailcount(const char *failcountValue)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_function_failcount(failcountValue, d_impl->sts());

    return(getStatus());
    }


//-h- const char *getScanFailcount() 
// 
// 
//
const char *ProgramControl::getScanFailcount()
    { EvxaMutex mutexLock(evxaMutex);
    if (d_impl->d_cxn->d_impl->getTesterVersion() >= 520)
    {

        {
        static HString failcountValue;
        char *rval = 0;
        d_impl->eal()->EAL_get_scan_failcount(rval, d_impl->sts());
        failcountValue = rval;
        //free memory to prevent MLK
        if (rval)    delete [] rval;
        return (failcountValue);
        }
    }
    else
    {
        static HString emptyReturnValue;
        d_impl->d_cxn->d_impl->d_status->set(EVXAStatus::NOT_EXIST, "ProgramControl::getScanFailcount is not supported under this version of Unison");
        return (emptyReturnValue);
    }
    }


//-h- EVXAStatus setScanFailcount(const char *failcountValue) 
// 
//       *failcountValue -
// 
//
EVXAStatus ProgramControl::setScanFailcount(const char *failcountValue)
    { EvxaMutex mutexLock(evxaMutex);
    if (d_impl->d_cxn->d_impl->getTesterVersion() >= 520)
    {

        d_impl->eal()->EAL_set_scan_failcount(failcountValue, d_impl->sts());

        return(getStatus());
    }
    else
    {
        d_impl->d_cxn->d_impl->d_status->set(EVXAStatus::NOT_EXIST, "ProgramControl::setScanFailcount is not supported under this version of Unison");
        return (getStatus());
    }
    }

//-h- const char *getBeforeFailcount() 
// 
// 
//
const char *ProgramControl::getBeforeFailcount()
    { EvxaMutex mutexLock(evxaMutex);

    {
    static HString failcountValue;
    char *rval = 0;
    d_impl->eal()->EAL_get_before_failcount(rval, d_impl->sts());
    failcountValue = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (failcountValue);
    }
    }


//-h- EVXAStatus setBeforeFailcount(const char *failcountValue) 
// 
//       *failcountValue -
// 
//
EVXAStatus ProgramControl::setBeforeFailcount(const char *failcountValue)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_before_failcount(failcountValue, d_impl->sts());

    return(getStatus());
    }


//-h- const char *getAfterFailcount() 
// 
// 
//
const char *ProgramControl::getAfterFailcount()
    { EvxaMutex mutexLock(evxaMutex);

    {
    static HString failcountValue;
    char *rval = 0;
    d_impl->eal()->EAL_get_after_failcount(rval, d_impl->sts());
    failcountValue = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (failcountValue);
    }
    }


//-h- EVXAStatus setAfterFailcount(const char *failcountValue) 
// 
//       *failcountValue -
// 
//
EVXAStatus ProgramControl::setAfterFailcount(const char *failcountValue)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_after_failcount(failcountValue, d_impl->sts());

    return(getStatus());
    }


//-h- int getDefaultDatalog() 
// 
// 
//
int ProgramControl::getDefaultDatalog()
    { EvxaMutex mutexLock(evxaMutex);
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
EVXAStatus ProgramControl::setDefaultDatalog(int onOff, int immBuffer)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_default_datalog(onOff, immBuffer, d_impl->sts());

    return(getStatus());
    }


//-h- int getDefaultDatalogBefore() 
// 
// 
//
int ProgramControl::getDefaultDatalogBefore()
    { EvxaMutex mutexLock(evxaMutex);
    int datalogState = 0;

    d_impl->eal()->EAL_get_default_datalog_before(datalogState, d_impl->sts());

    return (datalogState);
    }


//-h- const char *getDatalogString(int dlogIndex, int select, int displayMode) 
// 
//       dlogIndex     - Dlog index  0-9
//       select     - 1 for immediate, 2 for buffered, 0 for enable_expr
//       displayMode -
// 
//
const char *ProgramControl::getDatalogString(int dlogIndex, int select, int displayMode)
    { EvxaMutex mutexLock(evxaMutex);

    {
    static HString datalogString;
    char *rval = 0;
    d_impl->eal()->EAL_get_datalog_string(rval, dlogIndex, select, displayMode, d_impl->sts());// Original returns const char *
    datalogString = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (datalogString);
    }
    }


//-h- EVXAStatus setDatalogString(int dlogIndex, int select, const char *dlogString) 
// 
//       dlogIndex     - Dlog index  0-9               
//       select     - 1 for immediate, 2 for buffered, 0 for enable_expr
//       *dlogString - 
// 
//       setDatalogString(-1, -1, "EXEC_OUTPUT_CHANGE") asserts changes
//
EVXAStatus ProgramControl::setDatalogString(int dlogIndex, int select, const char *dlogString)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_datalog_string(dlogIndex, select, dlogString, d_impl->sts());

    return(getStatus());
    }


//-h- int getNumDatalogs() 
// 
// 
//
int ProgramControl::getNumDatalogs()
    { EvxaMutex mutexLock(evxaMutex);

    {
    int numDatalogs = 0;
    d_impl->eal()->EAL_get_num_datalogs(numDatalogs, d_impl->sts());
    return (numDatalogs);
    }

    }


//-h- int ProgramControl::getNumDatalogFormats() 
// 
// 
//
int ProgramControl::getNumDatalogFormats()
    { EvxaMutex mutexLock(evxaMutex);

    {
    int numDatalogFormats = 0;
    d_impl->eal()->EAL_get_num_dlog_format(numDatalogFormats, d_impl->sts());
    return (numDatalogFormats);
    }
    }


//-h- const char *ProgramControl::getDatalogFormat(int number) 
// 
//       number -
// 
//
const char *ProgramControl::getDatalogFormat(int number)
    { EvxaMutex mutexLock(evxaMutex);

    {
    static HString datalogFormat;
    char *rval = 0;
    d_impl->eal()->EAL_get_dlog_format(rval, number, d_impl->sts());
    datalogFormat = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (datalogFormat);
    }
    }


//-h- int ProgramControl::getNumDatalogAttributes(int row, int column)
// 
//       row -
//       column -
// 
//
int ProgramControl::getNumDatalogAttributes(int column)
    { EvxaMutex mutexLock(evxaMutex);

        {
    int numDatalogAttributes;
    d_impl->eal()->EAL_get_num_dlog_attributes(numDatalogAttributes, column, d_impl->sts());
    return (numDatalogAttributes);
    }
    }


//-h- const char *ProgramControl::getDlogAttributeString(int row, int column, int attribute)
// 
//       row -
//       column -
//       attribute -
// 
//
const char *ProgramControl::getDlogAttributeString(int column, int attribute)
    { EvxaMutex mutexLock(evxaMutex);

        {
    static HString attributeString;
    char *rval = 0;
    d_impl->eal()->EAL_get_dlog_attribute_string ( rval, column, attribute, d_impl->sts());
    attributeString = rval;
    if (rval)
        delete [] rval;
    return (attributeString);
    }
    }


// void ProgramControl::setDlogAttribute(int row, int column, int attribute, bool value)
//       row -
//       column -
//       attribute -
//       value -
// 
//
void ProgramControl::setDlogAttribute(int column, int attribute, bool value)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_dlog_attribute ( column, attribute, value, d_impl->sts());
    }


//-h- int getNumEimMethods() 
// 
// 
//
int ProgramControl::getNumEimMethods()
    { EvxaMutex mutexLock(evxaMutex);

    {
    int numEimMethods = 0;
    d_impl->eal()->EAL_get_num_EIM_methods(numEimMethods, d_impl->sts());
    return (numEimMethods);
    }
    }


//-h- const char *getEimMethod(int number) 
// 
//       number -
// 
//
const char *ProgramControl::getEimMethod(int number)
    { EvxaMutex mutexLock(evxaMutex);

    {
    static HString eimMethod;
    char *rval = 0;
    d_impl->eal()->EAL_get_EIM_method(rval, number, d_impl->sts());
    eimMethod = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (eimMethod);
    }
    }


//-h- int getNumEimObjects() 
// 
// 
//
int ProgramControl::getNumEimObjects()
    { EvxaMutex mutexLock(evxaMutex);

    {
    int numObjects = 0;
    d_impl->eal()->EAL_get_num_EIM_objects(numObjects, d_impl->sts());
    return (numObjects);
    }
    }


//-h- const char *getEimObject(int objectNum) 
// 
//       objectNum -
// 
//
const char *ProgramControl::getEimObject(int objectNum)
    { EvxaMutex mutexLock(evxaMutex);

    {
    static HString objectName;
    char *rval = 0;
    d_impl->eal()->EAL_get_EIM_object(rval, objectNum, d_impl->sts());
    objectName = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (objectName);
    }
    }


//-h- int ProgramControl::getNumCurrentEimMethods(const char *objectName) 
// 
//       *objectName -
// 
//
int ProgramControl::getNumCurrentEimMethods(const char *objectName)
    { EvxaMutex mutexLock(evxaMutex);

    {
    int numCurrentMethods = 0;
    d_impl->eal()->EAL_get_num_current_EIM_methods(numCurrentMethods,
                                                   (char *)objectName,
                                                   d_impl->sts());
    return (numCurrentMethods);
    }
    }


//-h- EVXAStatus ProgramControl::deleteEimObject(const char *objectName) 
// 
//       *objectName -
// 
//
EVXAStatus ProgramControl::deleteEimObject(const char *objectName)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_delete_EIM_object((char *)objectName, d_impl->sts());

    return(getStatus());
    }




//-h- const char *getEimSelected(const char *objectName, int eimNum) 
// 
//       eimNum -
// 
//
const char *ProgramControl::getEimSelected(const char *objectName, int eimNum)
    { EvxaMutex mutexLock(evxaMutex);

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
    }


//-h- EVXAStatus ProgramControl::setEimCurrentObject(const char *objectName)
// 
//     *objectName - Name of the EIM Object symbol.
// 
//
EVXAStatus ProgramControl::setEimCurrentObject(const char *objectName)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_EIM_current_object(objectName, d_impl->sts());

    return(getStatus());
    }


//-h- const char * ProgramControl::getEimCurrentObject() 
// 
// 
//
const char *ProgramControl::getEimCurrentObject()
    { EvxaMutex mutexLock(evxaMutex);

    {
    static HString objectName;
    char *rval = 0;
    d_impl->eal()->EAL_get_EIM_current_object(rval, d_impl->sts());
    objectName = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (objectName);
    }
    }


//-h- const char **ProgramControl::getEimCurrentMethods() 
// 
// 
//
const char **ProgramControl::getEimCurrentMethods()
    { EvxaMutex mutexLock(evxaMutex);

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

	return 0;
    }


EVXAStatus ProgramControl::insertEim(const char *s1, const char *s2)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_insert_EIM((char *)s1, (char *)s2, d_impl->sts());

    return(getStatus());
    }


EVXAStatus ProgramControl::deleteEim(const char *s1, const char *s2)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_delete_EIM((char *)s1, (char *)s2, d_impl->sts());

    return(getStatus());
    }


EVXAStatus ProgramControl::examineEim(const char *s)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_examine_EIM(s, d_impl->sts());

    return(getStatus());
    }


EVXAStatus ProgramControl::loadEim()
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_load_EIM(d_impl->sts());

    return(getStatus());
    }


EVXAStatus ProgramControl::saveEim()
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_save_EIM(d_impl->sts());

    return (getStatus());
    }


//-h- ON_OFF_TYPE ProgramControl::getSummary(EVX_SUMMARY_TYPE summaryType) 
// 
//       summaryType -
// 
//
ON_OFF_TYPE ProgramControl::getSummary(EVX_SUMMARY_TYPE summaryType)
    { 
        EvxaMutex mutexLock(evxaMutex);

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
        return EVXA::OFF;
    }


//-h- EVXAStatus ProgramControl::setSummary(EVX_SUMMARY_TYPE summaryType,
//                                          ON_OFF_TYPE onOff) 
// 
//       summaryType -
//       onOff       -
// 
//
EVXAStatus ProgramControl::setSummary(EVX_SUMMARY_TYPE summaryType,
                                      ON_OFF_TYPE onOff)
    { EvxaMutex mutexLock(evxaMutex);

    {
    boolean val;
        if (onOff == EVXA::ON) {
        val = TRUE;
        }
        else {
        val = FALSE;
        }
    d_impl->eal()->EAL_set_summary(summaryType, val, d_impl->sts());
    }
    return(getStatus());
    }

//-h- EVXAStatus ProgramControl::setSummaryType(EVX_SUMMARY_TYPE summaryType) 
// 
//       summaryType - Production, ILQA, or Combined
// 
//
EVXAStatus ProgramControl::setSummaryType(EVX_SUMMARY_QA_PROD summaryType)
    { EvxaMutex mutexLock(evxaMutex);

        {
            d_impl->eal()->EAL_set_summary_type(summaryType, d_impl->sts());
    }
    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::outputPartialSummary() 
// 
// 
//
EVXAStatus ProgramControl::outputPartialSummary(WAIT_MODE waitMode)
    { EvxaMutex mutexLock(evxaMutex);

    {
        if (waitMode == EVXA::WAIT) {
          d_impl->openNotification();
        }
      
    d_impl->eal()->EAL_output_partial_summary(d_impl->sts());

        if (waitMode == EVXA::NO_WAIT) {
            return(getStatus());
        }

    // wait for EVX_SUMMARY_COMPLETE event from Ghost.cxx
    EVX_PROGRAM_STATE state[] = {EVX_SUMMARY_COMPLETE, 
				MAX_EVX_PROGRAM_STATE};
    d_impl->waitForNotification(state);


    EVXAStatus summaryStatus = getStatus();

    // LTXun24762 - Reset Lot Serial to 1 if we had a final sublot summary
        if (getSummary(EVX_UpdateFinal) == EVXA::ON)
      setLotInformation(EVX_LotNextSerial, "1");

    // Return the status of the summary, not the lot reset
        return(summaryStatus);
    }
    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::outputFinalSummary() 
// 
// 
//
EVXAStatus ProgramControl::outputFinalSummary(WAIT_MODE waitMode)
    { EvxaMutex mutexLock(evxaMutex);


    {
        if (waitMode == EVXA::WAIT) {
          d_impl->openNotification();
        }

    d_impl->eal()->EAL_output_final_summary(d_impl->sts());

        if (waitMode == EVXA::NO_WAIT) {
            return(getStatus());
      }
    
    // wait for EVX_SUMMARY_COMPLETE event from Ghost.cxx
    EVX_PROGRAM_STATE state[] = {EVX_SUMMARY_COMPLETE, 
                                 MAX_EVX_PROGRAM_STATE};
    d_impl->waitForNotification(state);
    

    EVXAStatus summaryStatus = getStatus();

    // LTXun24762 - Reset Lot Serial to 1 if we had a final lot summary
        if (getSummary(EVX_UpdateFinal) == EVXA::ON)
      setLotInformation(EVX_LotNextSerial, "1");

    // Return the status of the summary, not the lot reset
        return(summaryStatus);
    }
    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::clearPartialSummary() 
// 
// 
//
EVXAStatus ProgramControl::clearPartialSummary(WAIT_MODE waitMode)
    { EvxaMutex mutexLock(evxaMutex);

    {
        if (waitMode == EVXA::WAIT) {
          d_impl->openNotification();
        }

    d_impl->eal()->EAL_clear_partial_summary(d_impl->sts());

        if (waitMode == EVXA::NO_WAIT) {
            return(getStatus());
      }
    
    // wait for EVX_SUMMARY_COMPLETE event from Ghost.cxx
    EVX_PROGRAM_STATE state[] = {EVX_SUMMARY_COMPLETE, 
                                 MAX_EVX_PROGRAM_STATE};
    d_impl->waitForNotification(state);
    }
    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::clearFinalSummary() 
// 
// 
//
EVXAStatus ProgramControl::clearFinalSummary(WAIT_MODE waitMode)
    { EvxaMutex mutexLock(evxaMutex);

    {
        if (waitMode == EVXA::WAIT) {
          d_impl->openNotification();
        } 
      
    d_impl->eal()->EAL_clear_final_summary(d_impl->sts());

        if (waitMode == EVXA::NO_WAIT) {
            return(getStatus());
      }
    
    // wait for EVX_SUMMARY_COMPLETE event from Ghost.cxx
    EVX_PROGRAM_STATE state[] = {EVX_SUMMARY_COMPLETE, 
                                 MAX_EVX_PROGRAM_STATE};
    d_impl->waitForNotification(state);
    }
    return(getStatus());
    }

EVX_LOT_TYPE_SUMMARY ProgramControl::getLotTypeSummary( void )
{ EvxaMutex mutexLock(evxaMutex);

    {
   EVX_LOT_TYPE_SUMMARY lotType = EVX_LOT_SUMMARY;
   d_impl->eal()->EAL_getLotTypeSummary( lotType, d_impl->sts() );
   return lotType;
}
}

EVXAStatus ProgramControl::setLotTypeSummary( EVX_LOT_TYPE_SUMMARY the_type )
{ EvxaMutex mutexLock(evxaMutex);

   d_impl->eal()->EAL_setLotTypeSummary( the_type, d_impl->sts() );

   return( getStatus() );
}

//-h- const char *ProgramControl::getTestId(EVX_TESTID_TYPE type) 
// 
//       type -
// 
//
const char *ProgramControl::getTestId(EVX_TESTID_TYPE type)
    { EvxaMutex mutexLock(evxaMutex);

    {
    static HString testId;
    char *rval = 0;
    d_impl->eal()->EAL_get_testID(rval, type, d_impl->sts());
    testId = rval;
    //free memory to prevent MLK
    if (rval)    delete [] rval;
    return (testId);
    }
    }


//-h- EVXAStatus ProgramControl::setTestId(EVX_TESTID_TYPE type, const char *id) 
// 
//       type -
//       *id  -
// 
//
EVXAStatus ProgramControl::setTestId(EVX_TESTID_TYPE type, const char *id)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_testID(type, id, d_impl->sts());

    return(getStatus());
    }


//-h- int ProgramControl::getTestIdInt(EVX_TESTID_INT_TYPE type) 
// 
//       type -
// 
//
int ProgramControl::getTestIdInt(EVX_TESTID_INT_TYPE type)
    { EvxaMutex mutexLock(evxaMutex);

    {
    int testIdInt = 0;
    d_impl->eal()->EAL_get_testID_int(testIdInt, type, d_impl->sts());
    return (testIdInt);
    }
    }


//-h- EVXAStatus ProgramControl::setTestIdInt(EVX_TESTID_INT_TYPE type, int val) 
// 
//       type -
//       val  -
// 
//
EVXAStatus ProgramControl::setTestIdInt(EVX_TESTID_INT_TYPE type, int val)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_testID_int(type, val, d_impl->sts());

    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::formatNextMajorIdDefault(char *buffer, int bufferLen) 
// 
//       *buffer   -
//       bufferLen -
// 
//
EVXAStatus ProgramControl::formatNextMajorIdDefault(char *buffer, int bufferLen)
    { EvxaMutex mutexLock(evxaMutex);

    {
    d_impl->eal()->EAL_format_next_major_ID_default(buffer, bufferLen,
                                                    d_impl->sts());
    }

    return(getStatus());
    }


//-h- EVX_TESTID_DATATYPE ProgramControl::getMajorIdType() 
// 
// 
//
EVX_TESTID_DATATYPE ProgramControl::getMajorIdType()
    { EvxaMutex mutexLock(evxaMutex);

    {
    EVX_TESTID_DATATYPE type = EVX_IllegalType;
    d_impl->eal()->EAL_get_major_ID_type(type, d_impl->sts());
        return (type);
    }
    }


//-h- EVX_TESTID_DATATYPE ProgramControl::getMinorIdType() 
// 
// 
//
EVX_TESTID_DATATYPE ProgramControl::getMinorIdType()
    { EvxaMutex mutexLock(evxaMutex);

    {
    EVX_TESTID_DATATYPE type = EVX_IllegalType;
    d_impl->eal()->EAL_get_minor_ID_type(type, d_impl->sts());
        return (type);
    }
    }


//-h- EVX_TESTID_INTEGERMODE ProgramControl::getTestIdMode() 
// 
// 
//
EVX_TESTID_INTEGERMODE ProgramControl::getTestIdMode()
    { EvxaMutex mutexLock(evxaMutex);

    {
    EVX_TESTID_INTEGERMODE mode = EVX_IllegalMode;
    d_impl->eal()->EAL_get_testID_mode(mode, d_impl->sts());
    return (mode);
    }
    }


//-h- EVXAStatus ProgramControl::setTestIdMode(EVX_TESTID_INTEGERMODE mode) 
// 
//       mode -
// 
//
EVXAStatus ProgramControl::setTestIdMode(EVX_TESTID_INTEGERMODE mode)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_testID_mode(mode, d_impl->sts());

    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::insertOpVar(const char *name) 
// 
//       *name -
// 
//
EVXAStatus ProgramControl::insertOpVar(const char *name)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_insert_OpVar(name, d_impl->sts());

    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::insertOpVar(int row) 
// 
//       row -
// 
//
EVXAStatus ProgramControl::insertOpVar(int row)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_insert_OpVar_int(row, d_impl->sts());

    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::deleteOpVar(const char *name) 
// 
//       *name -
// 
//
EVXAStatus ProgramControl::deleteOpVar(const char *name)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_delete_OpVar(name, d_impl->sts());

    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::deleteOpVar(int row) 
// 
//       row -
// 
//
EVXAStatus ProgramControl::deleteOpVar(int row)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_delete_OpVar_int(row, d_impl->sts());

    return(getStatus());
    }


//-h- int ProgramControl::getNumOpVars() 
// 
// 
//
int ProgramControl::getNumOpVars()
    { EvxaMutex mutexLock(evxaMutex);

    {
    int numOpVars = 0;
    d_impl->eal()->EAL_num_OpVar(numOpVars, d_impl->sts());
    return (numOpVars);
    }
    }


//-h- OpVarStruct *ProgramControl::getOpVar(const char *name) 
// 
//       *name -
// 
//
OpVarStruct *ProgramControl::getOpVar(const char *name)
    { EvxaMutex mutexLock(evxaMutex);
    static OpVarStruct *opVar = new OpVarStruct({NULL, NULL, NULL, NULL, NULL, NULL, 0, 0, 0});

    d_impl->eal()->EAL_get_OpVar_Name(opVar, name, d_impl->sts());

    return (opVar);
    }


//-h- OpVarStruct *ProgramControl::getOpVar(int row) 
// 
//       row -
// 
//
OpVarStruct *ProgramControl::getOpVar(int row)
    { EvxaMutex mutexLock(evxaMutex);
    static OpVarStruct *opVar = new OpVarStruct;

    d_impl->eal()->EAL_get_OpVar_Row(opVar, row, d_impl->sts());

    return (opVar);
    }


//-h- EVXAStatus ProgramControl::setOpVar(const char *name, OpVarStruct *ov) 
// 
//       *name -
//       *ov   -
// 
//
EVXAStatus ProgramControl::setOpVar(const char *name, OpVarStruct *opVar)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_OpVar_Name(name, opVar, d_impl->sts());

    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::setOpVar(int rowID, OpVarStruct *ov) 
// 
//       rowID -
//       *ov   -
// 
//
EVXAStatus ProgramControl::setOpVar(int row, OpVarStruct *opVar)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_set_OpVar_Row(row, opVar, d_impl->sts());

    return(getStatus());
    }


//-h- OpVarStruct *ProgramControl::getOpVarList() 
// 
// 
//
OpVarStruct *ProgramControl::getOpVarList() 
    { EvxaMutex mutexLock(evxaMutex);

    {
    d_impl->eal()->EAL_get_OpVar_list(d_impl->d_opVarList,
                                      d_impl->d_numOpVars,
                                      d_impl->sts());
    }

    return (d_impl->d_opVarList);
    }


//-h- EVXAStatus ProgramControl::setOpVarList( OpVarStruct *ovlist) 
// 
//       *ovlist -
// 
//
EVXAStatus ProgramControl::setOpVarList(OpVarStruct *opVarList, int length)
    { EvxaMutex mutexLock(evxaMutex);

    {
	d_impl->openNotification();
	d_impl->eal()->EAL_set_OpVar_list(opVarList, length, d_impl->sts());
	// Wait for EVX_PROGRAM_SAVED.
	EVX_PROGRAM_STATE states[] = { EVX_PROGRAM_SET_OPVAR_DONE,
				       MAX_EVX_PROGRAM_STATE };
    
	if (d_impl->waitForNotification(states) != EVXA::OK)
        {
	    d_impl->d_status->set(EVXA::BAD_STATUS);
        }
    }
    return(getStatus());
    }


//-h- const char *ProgramControl::getToolName(EVX_Tool tool)
// 
//       tool - The tool whose name is to be returned
//
// Returns the name corresponding to the EVX_Tool enum type.
//
const char *ProgramControl::getToolName(EVX_Tool tool)
{ EvxaMutex mutexLock(evxaMutex);
    return d_impl->s_evx_tool_names[tool];
}


//-h- EVXAStatus ProgramControl::startTool(EVX_Tool tool) 
// 
//       tool - The tool to start (enum is in EVX_Types.hxx).
//
// Returns the status from having envif start the tool that is passed in.
//
EVXAStatus ProgramControl::startTool(EVX_Tool tool, EVXA_LONG wid,
                                     char* tool_name, char* display_name, char* object_name )
    { EvxaMutex mutexLock(evxaMutex);

    {
    // Set the window id.
        if (wid) {
        setWindowId(wid);
        }

    long windowId = getWindowId();
    
        if (windowId == 0) {
        d_impl->d_status->set(EVXA::NO_WINDOW_ID, "No window id set.");
            return(d_impl->d_cxn->getStatus());
        }

    // Set the tool name.
    char toolName[ 2048 ] = "";
        if (tool_name && tool_name[0]) strcpy( toolName, tool_name );

    // Set the display.
    char display[MAXPATHLEN];
    strcpy(display, getDisplay());

        if (display_name && display_name[0]) strcpy( display, display_name );

    // Set the object name.
    char objectName[ 2048 ] = "";
        if (object_name && object_name[0]) strcpy( objectName, object_name );

    // Protocol for this message changed between U4 and U1709. Make sure eal
    // knows which we are talking to.
    d_impl->eal()->set32Bit(d_impl->d_cxn->d_impl->getTesterVersion() < 1709);
    
    // Start the tool.
    d_impl->eal()->EAL_spawn_tool(tool, windowId, toolName,
                                  display, objectName, d_impl->sts());
    }

    return(d_impl->d_cxn->getStatus());
    }


//-h- void ProgramControl::printer(char *printer) 
// 
//       *printer -
// 
//
void ProgramControl::printer(char *printer)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->d_cxn->d_impl->printer(printer);

    return;
    }


//-h- void ProgramControl::statusCmdf(CMDF_STATUS *status) 
// 
//       *status -
// 
//
void ProgramControl::statusCmdf(CMDF_STATUS *status)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->d_cxn->d_impl->statusCmdf(status);

    return;
    }


//-h- void ProgramControl::statusDebug(DEBUG_STATUS *status) 
// 
//       *status -
// 
//
void ProgramControl::statusDebug(DEBUG_STATUS *status)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->d_cxn->d_impl->statusDebug(status);

    return;
    }


//-h- void ProgramControl::statusPrinter(PRINTER_STATUS *status) 
// 
//       *status -
// 
//
void ProgramControl::statusPrinter(PRINTER_STATUS *status)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->d_cxn->d_impl->statusPrinter(status);

    return;
    }


//-h- void ProgramControl::dbgEnd() 
// 
// 
//
void ProgramControl::dbgEnd()
    {
    d_impl->d_status->set(EVXA::BAD_STATUS, "function is no longer implemented");
    }


//-h- void ProgramControl::setTimeout(int time) 
// 
//       time -
// 
//
void ProgramControl::setTimeout(int time)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->d_cxn->d_impl->setTimeout(time);

    return;
    }


//-h- EVXAStatus ProgramControl::getStatus() const
// 
// 
//
EVXAStatus ProgramControl::getStatus() const
    { EvxaMutex mutexLock(evxaMutex);

    return (d_impl->getStatus());
    }


//-h- const char *ProgramControl::getStatusBuffer() const
// 
// 
//
const char *ProgramControl::getStatusBuffer() const
    { EvxaMutex mutexLock(evxaMutex);
    static char buffer[2000];


    {
    return (d_impl->getStatusBuffer());
    }



    }


//-h- EVXAStatus ProgramControl::clearStatus() 
// 
// 
//
EVXAStatus ProgramControl::clearStatus()
    { EvxaMutex mutexLock(evxaMutex);

        return(d_impl->clearStatus());

    return(d_impl->getStatus());
    }




//-h- EVXAStatus setStartOfWafer(const char * waferId)
//
//    
//
EVXAStatus ProgramControl::setStartOfWafer(const char *waferId)
    { EvxaMutex mutexLock(evxaMutex);

      d_impl->eal()->EAL_StartOfWafer(waferId, d_impl->sts());

    return(getStatus());
    }



//-h- EVXAStatus setEndOfWafer()
EVXAStatus ProgramControl::setEndOfWafer() 
    { EvxaMutex mutexLock(evxaMutex);

      d_impl->eal()->EAL_EndOfWafer(d_impl->sts());

    return(getStatus());
    }


//-h- EVXAStatus setEndOfWafer(WAIT_MODE waitMode)
EVXAStatus ProgramControl::setEndOfWafer(WAIT_MODE waitMode) 
    { EvxaMutex mutexLock(evxaMutex);
    if (d_impl->d_cxn->d_impl->getTesterVersion() >= 520)
    {
        if (waitMode == EVXA::NO_WAIT)
        {
        return setEndOfWafer();
        }

        {
            d_impl->openNotification();
        d_impl->eal()->EAL_EndOfWafer(d_impl->sts());

        // wait for EVX_PROGRAMWAFER_END event from Ghost.cxx
        EVX_PROGRAM_STATE state[] = {EVX_PROGRAM_WAFER_END, 
                        MAX_EVX_PROGRAM_STATE};
        d_impl->waitForNotification(state);
        return(getStatus());
        }
    }
    else
    {
        d_impl->d_cxn->d_impl->d_status->set(EVXAStatus::NOT_EXIST, "ProgramControl::setEndOfWafer is not supported under this version of Unison");
        return (getStatus());
    }
    }


//-h- EVXAStatus setStartOfLot()
EVXAStatus ProgramControl::setStartOfLot(const char *lot_id)
    { EvxaMutex mutexLock(evxaMutex);


      d_impl->eal()->EAL_StartOfLot(lot_id, d_impl->sts());

    return(getStatus());
    }


//-h- EVXAStatus setEndOfLot()
EVXAStatus ProgramControl::setEndOfLot(boolean do_final_summary)
    { EvxaMutex mutexLock(evxaMutex);


      d_impl->eal()->EAL_EndOfLot(do_final_summary, d_impl->sts());

    return(getStatus());
    }


//-h- EVXAStatus setEndOfLot(WAIT_MODE waitMode, boolean do_final_summary)
EVXAStatus ProgramControl::setEndOfLot(WAIT_MODE waitMode, boolean do_final_summary)
    { EvxaMutex mutexLock(evxaMutex);
    if (d_impl->d_cxn->d_impl->getTesterVersion() >= 520)
    {
        if (waitMode == EVXA::NO_WAIT)
        {
            return setEndOfLot(do_final_summary);
        }


        {
            d_impl->openNotification();
        d_impl->eal()->EAL_EndOfLot(do_final_summary, d_impl->sts());

        EVX_PROGRAM_STATE state[] = {EVX_PROGRAM_LOT_END, 
                        MAX_EVX_PROGRAM_STATE};
        d_impl->waitForNotification(state);
        return(getStatus());
        return(getStatus());
        }
    }
    else
    {
        d_impl->d_cxn->d_impl->d_status->set(EVXAStatus::NOT_EXIST, "ProgramControl::setEndOfLot is not supported under this version of Unison");
        return (getStatus());
    }

    }


//-h- EVXAStatus setSelectedSites(int array_size, int * site_array)
//
//
//
EVXAStatus ProgramControl::setSelectedSites(int array_size, int *site_array) 
    { EvxaMutex mutexLock(evxaMutex);

      d_impl->eal()->EAL_SetSelectedSites(array_size, site_array, d_impl->sts());

    return(getStatus());
    }


//-h- EVXAStatus setLoadedSites(int array_size, int * site_array
//
//
//
EVXAStatus ProgramControl::setLoadedSites(int array_size, int *site_array) 
    { EvxaMutex mutexLock(evxaMutex);


      d_impl->eal()->EAL_SetLoadedSites(array_size, site_array, d_impl->sts());

      return (getStatus());
    }



//-h- int getNumberOfSelectedSites()
//
//
//
int ProgramControl::getNumberOfSelectedSites() 
   { EvxaMutex mutexLock(evxaMutex);

        {
   int numberOfSites = 0;
   d_impl->eal()->EAL_GetNumberOfSelectedSites(numberOfSites, d_impl->sts());
        return(numberOfSites);
        }
    return(0);
   }



//-h- int getNumberOfloadedSites()
//
//
//
int ProgramControl::getNumberOfLoadedSites() 
    { EvxaMutex mutexLock(evxaMutex);


    {
      int numberOfSites = 0;
      d_impl->eal()->EAL_GetNumberOfLoadedSites(numberOfSites, d_impl->sts());
        return(numberOfSites);
    }

    return(0);
    }



//-h- int * ProgramControl::getSelectedSites()
//
//
//
int *ProgramControl::getSelectedSites() 
    { EvxaMutex mutexLock(evxaMutex);

      static int numSelectedSites = 0;

    if (numSelectedSites != 0)
	{
	  delete []d_impl->d_selectedSites;
	  d_impl->d_selectedSites = 0;
	  numSelectedSites = 0;
	}
  

    {
      numSelectedSites = getNumberOfSelectedSites();
      d_impl->d_selectedSites = new int[numSelectedSites];
      d_impl->eal()->EAL_GetSelectedSites(numSelectedSites, 
					d_impl->d_selectedSites,
					d_impl->sts());
    }
    return((int *)d_impl->d_selectedSites);
    }


//-h- int *ProgramControl::getLoadedSites()
//
//
//
int *ProgramControl::getLoadedSites() 
    { EvxaMutex mutexLock(evxaMutex);

      static int numLoadedSites = 0;

      if(numLoadedSites != 0) 
	{
	  delete []d_impl->d_loadedSites;
	  d_impl->d_loadedSites = 0;
	  numLoadedSites = 0;
	}

      {
      numLoadedSites = getNumberOfLoadedSites();
      d_impl->d_loadedSites = new int[numLoadedSites];
      d_impl->eal()->EAL_GetLoadedSites(numLoadedSites, 
					d_impl->d_loadedSites,
					d_impl->sts());
      }
      return ((int *)d_impl->d_loadedSites);
    }
   


//-h- EVXAStatus ProgramControl::setWaferCoords(int array_size, int *site_array, int *x_coord_array, int *y_coord_array)
//
//
//
EVXAStatus ProgramControl::setWaferCoords(int array_size, int *site_array, int *x_coord_array, int *y_coord_array) 
    { EvxaMutex mutexLock(evxaMutex);

      d_impl->eal()->EAL_SetWaferCoords(array_size, site_array, x_coord_array, y_coord_array, d_impl->sts());

    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::getWaferCoords(int array_size, int *site_array, int *x_coord_array, int *y_coord_array)
//
//
//
EVXAStatus ProgramControl::getWaferCoords(int array_size, int *site_array, int *x_coord_array, int *y_coord_array) 
    { EvxaMutex mutexLock(evxaMutex);

      d_impl->eal()->EAL_GetWaferCoords(array_size, site_array, x_coord_array, y_coord_array, d_impl->sts());

      return (getStatus());
    }


//------------------------------------------------------------------------------
EVXAStatus ProgramControl::spawning_iostream( EV_IO_TYPE  the_io_type,
                                              const char* the_client,
                                              const char* the_toolname )
{ EvxaMutex mutexLock(evxaMutex);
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
      const std::string latestArchPath = LTXC::Cosmos::FileUtil::getLatestArchPath();
    // special case for the DataViewerDefault stream client where it comes from optool
    // In this case, we want to pass in the full path to the executable
    // as EVXA::startTool gets used throughout Unison
      std::string toolname;
      if (the_client && the_client[0] && std::string(the_client).find("DataViewerDefault:") != std::string::npos)
        toolname = latestArchPath + "/com/dataviewer";
      else
        toolname = "dataviewer";

      argv[ argc ] = new char[ strlen( toolname.c_str() ) + 1 ];
      strcpy( argv[ argc ], toolname.c_str() );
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
           char head_str[11];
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
       status = EVXA::startTool( argv, &pid );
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
           status = EVXA::startTool( argv, &pid );
       }
   }

   for( int ii = 0; ii < argc; ii++ ) delete[] argv[ ii ];

   if( status != EVXA::OK )
      ( d_impl->sts() ).error( STS_ERROR, d_impl->d_cxn->getStatusBuffer() );

   return status;
} // ProgramControl::spawning_iostream */

EVXAStatus ProgramControl::addClient( char*             the_client,
                                      EV_IO_TYPE        the_io_type,
                                      EV_IO_FLUSH       the_flush_type,
                                      EVXA_ULONG        the_stream_list,
                                      char*             the_socket_path,
                                      const char        the_display_name[] )
{ EvxaMutex mutexLock(evxaMutex);

    {
   // add client to evxio -- if successful and need to spawn dv or apps, spawn.
   // If unable to spawn, delete the client from evxio.
        if (d_impl->d_cxn->addClient( the_client, the_io_type,
                                 the_flush_type,
                                 the_stream_list,
                                 the_socket_path,
                                      the_display_name ) != EVXA::OK)
      ( d_impl->sts() ).error( STS_ERROR, d_impl->d_cxn->getStatusBuffer() );

        else {
            EVXAStatus status = EVXA::OK;
            if (( the_io_type == EV_IO_TYPE_DATAVIEWER ) || ( the_io_type == EV_IO_TYPE_SOCKET )) {
         status = spawning_iostream( the_io_type, the_client, the_socket_path );
                if (status != EVXA::OK) {
            clearStatus();
            d_impl->d_cxn->deleteClient( the_client, the_io_type );
            return status;
         }
      }

            if (( status == EVXA::OK ) && isProgramLoaded() &&
                ( strstr(the_client, "DataViewerDefault") != the_client ))
          d_impl->eal()->EAL_addClient( the_client, the_io_type, d_impl->sts());
   }

    }
   return( d_impl->d_cxn->getStatus() );
} // ProgramControl::addClient */

// Alternate version to be used when client names may contain system and/or
// environment variables to be translated.  The translated client name is
// passed back in the "client_name" argument.  This version also allows the
// caller to specify whether an existing file should be backed up or just
// overwritten.
EVXAStatus ProgramControl::addClient( char*             the_client,
                                      EV_IO_TYPE        the_io_type,
                                      EV_IO_FLUSH       the_flush_type,
                                      EVXA_ULONG        the_stream_list,
                                      char*             the_socket_path,
                                      const char        the_display_name[],
                                      char*&            client_name,
                                      boolean           create_backup )
{ EvxaMutex mutexLock(evxaMutex); 

    {
   EVXAStatus status = EVXA::OK;
   char backup_name[MAXPATHLEN+1];
   boolean backup_done = FALSE;

   // Translate/format the client buffer. If the_client
   // to be translated is NULL, assume that client name 
   // contains the pre-translated client name.
        if (the_client)
     client_name = translate_expr_string(the_client);

        if (*client_name == '\0') {   // translated string is empty
       d_impl->d_status->set( EVXA::BAD_STATUS,
                             "Invalid client name" );
       status = getStatus();
   }
        else if (the_io_type == EV_IO_TYPE_FILE) {
       // This file checking and backup code should probably be moved to
       // evxio/fileio to avoid duplication (e.g. in optool/ss_streams.cxx).
       
       // if backup flag set, check to see if the file already exists and back 
       // it up, otherwise just go ahead and overwrite it...

	    bool isPipe = false;
	    struct stat l_stat;

	    if (stat(client_name, &l_stat) == 0) { // file exists, check if it is a pipe.
		if (S_ISFIFO(l_stat.st_mode)) isPipe = true;
	    }

	    if (create_backup && !isPipe) {
                if (strlen(client_name) <= (MAXPATHLEN - 7)) {
                    if (access(client_name, F_OK) == 0) {
                        int count = 1;
    
                        do {
                       sprintf(backup_name, "%s.bak.%02d", client_name, count++);
                   }
                        while (access(backup_name, F_OK) == 0);

                        if (rename(client_name, backup_name) != 0) {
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
                else {
               d_impl->d_status->set( EVXA::BACKUP_FAILED,
                                      "Unable to create backup for file %s",
                                      client_name);
               status = getStatus();
           }
       }
   }
        if (status == EVXA::OK) {
       // call the original version of addClient with the new name...
       status = addClient( client_name,
                           the_io_type,
                           the_flush_type,
                           the_stream_list,
                           the_socket_path,
                           the_display_name );
       
            if (status == EVXA::OK && backup_done) {
           d_impl->d_status->set( EVXA::BACKUP_OK,
                                  "Created backup file %s",
                                  backup_name);
       }
   }
   return status;
    }
    return(getStatus());
} // ProgramControl::addClient */

EVXAStatus ProgramControl::delClient( char*       the_client,
                                      EV_IO_TYPE  the_io_type )
{ EvxaMutex mutexLock(evxaMutex);

    {
   pid_t pid = ( pid_t )d_impl->d_cxn->getClientPid( the_client, the_io_type );
        if (d_impl->d_cxn->deleteClient( the_client, the_io_type ) != EVXA::OK)
      ( d_impl->sts() ).error( STS_ERROR, d_impl->d_cxn->getStatusBuffer() );
        else {
            if (( the_io_type == EV_IO_TYPE_DATAVIEWER ) || ( the_io_type == EV_IO_TYPE_SOCKET ))
                if (pid && ( EVXA::killTool( pid ) != EVXA::OK ))
                    ( d_impl->sts() ).error( STS_ERROR, d_impl->d_cxn->getStatusBuffer() );
    
            if (isProgramLoaded())
         d_impl->eal()->EAL_delClient( the_client, the_io_type, d_impl->sts());
   }

   // If this was an STDF dlog file opened with a temporary extension ("_open"), we need to
   // rename it.
   // Admittedly, handling special cases like this in a low-level library method is pretty
   // ugly, but that's the only way we can be sure that the file will be properly renamed
   // even if the client delete isn't the result of a dlog event (for example, if it's
   // deleted automatically on program unload).

        if (the_io_type == EV_IO_TYPE_FILE) {
       char *suffix = strrchr(the_client, '.');
       int len = strlen(the_client);

       if (len > MAXPATHLEN)
           len = MAXPATHLEN;

       if (suffix
           && (len > 9)
           && ((strncmp(suffix, ".std", 4) == 0) || (strncmp(suffix, ".txt", 4) == 0))
                && (strncmp(&the_client[len - 5], "_open", 5) == 0)) {
           char final_fname[MAXPATHLEN+1];

           // The stringop-overflow warning doesn't apply here as we checked the len above
           #pragma GCC diagnostic push
           #pragma GCC diagnostic ignored "-Wstringop-overflow"
           strncpy(final_fname, the_client, len);
           #pragma GCC diagnostic pop

           final_fname[len-5] = '\0';  // truncate the "_open"

           // back-up the file if it already exists...
                if (access(final_fname, F_OK) == 0) {
               char backup_name[MAXPATHLEN+1];
               int count = 1;

               // Make sure there's enough room to add the backup suffix...
                    if (strlen(final_fname) <= (MAXPATHLEN - 7)) {
                        do {
                       snprintf(backup_name, MAXPATHLEN+1, "%s.bak.%02d", final_fname, count++);
                   }
                        while (access(backup_name, F_OK) == 0);
           
                        if (rename(final_fname, backup_name) != 0) {
                            char szError[1024];
                            d_impl->d_status->set( EVXA::BACKUP_FAILED,
                                                   "Unable to create backup file: %s",
                                                   strerror_r(errno, szError, 1024));
                        }
                    }
                    else {  // Backup file name too long...
                   d_impl->d_status->set( EVXA::BACKUP_FAILED,
                                          "Unable to create backup for file %s",
                                          final_fname);
               }
           }

                if (rename(the_client, final_fname) != 0) {
               char szError[1024];
               d_impl->d_status->set( EVXA::BAD_STATUS,
                                      "Unable to save file %s: %s",
                                      final_fname, strerror_r(errno, szError, 1024));
           }
       }
   }
    }
   return( getStatus() );
} // ProgramControl::delClient */


//-h- EVXAStatus ProgramControl::readln(const char *prompt, const int reply_size, char *reply)
//
//	prompt     - message to printout to stdout and ocsout streams
//      reply_size - size of the reply buffer
//	reply      - the response from dataviewer/qterm etc. will be copied
//                   into this buffer. The caller must allocate the buffer.
//	
//
EVXAStatus ProgramControl::readln(const char *prompt, const int reply_size, char *reply)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->d_cxn->readln(prompt, reply_size, reply);

        return (d_impl->d_cxn->getStatus());
    }

EVXAStatus ProgramControl::readlnWithModule(int moduleId, const char *prompt, const int reply_size, char *reply)
{ EvxaMutex mutexLock(evxaMutex);

{
		return readln(prompt, reply_size, reply);
	}
    
    }

//-h- EVXAStatus TestheadConnection::writeln(long unsigned int streamList,
//                                           const char *format, ...)
//
//	streamList - list of streams to write into
//      format     - var arg message to write into the specified streams
//	
//
EVXAStatus ProgramControl::writeln(EVXA_ULONG streamList, const char *format, ...)
{ EvxaMutex mutexLock(evxaMutex);
  // SPR 163995 move the common declarations to the top
  const size_t buf_len = BUFSIZ; // alias in case we ever want to increase the buffer size
  char buf[buf_len];
  va_list ap;
    if (!format)
    {   d_impl->d_status->set(EVXA::ILLEGAL_NULL_PTR, "ProgramControl::writeln(): NULL format parameter");
        return getStatus();
    }
    va_start(ap, format);
    int n = vsnprintf(buf, buf_len, format, ap);
    va_end(ap);
    if (n < 0)
    {   d_impl->d_status->set(EVXA::EVXIO_ERR, "ProgramControl::writeln(): Formatting error", n);
        return getStatus();
    }
    if ((size_t)n >= buf_len)
    {   d_impl->d_status->set(EVXA::EVXIO_ERR, "ProgramControl::writeln(): Truncated: writing %d chars; max is %d chars", n, buf_len-1);
    }



{
    // SPR 163995 format is replaced by buf
    return d_impl->d_cxn->writestr(streamList, buf);
}

    return (getStatus()); 
}

EVXAStatus ProgramControl::writelnWithModule(int moduleId, EVXA_ULONG streamList, const char *format, ...)
{ EvxaMutex mutexLock(evxaMutex);

    if (!format)
    {   d_impl->d_status->set(EVXA::ILLEGAL_NULL_PTR, "ProgramControl::writeln(): NULL format parameter");
        return getStatus();
    }
    const size_t buf_len = BUFSIZ; // alias in case we ever want to increase the buffer size 
    char buf[buf_len];
    va_list ap;
    va_start(ap, format);
    int n = vsnprintf(buf, buf_len, format, ap);
    va_end(ap);
    if (n < 0)
    {   d_impl->d_status->set(EVXA::EVXIO_ERR, "ProgramControl::writeln(): Formatting error", n);
        return getStatus();
    }
    if ((size_t)n >= buf_len)
    {   d_impl->d_status->set(EVXA::EVXIO_ERR, "ProgramControl::writeln(): Truncated: writing %d chars; max is %d chars", n, buf_len-1);
    }

	

        {
        return writeln(streamList,"%s", buf);
    }   
}

EVXAStatus ProgramControl::prepend_LTXPATH( char* the_path )
{ EvxaMutex mutexLock(evxaMutex);

   d_impl->eal()->EAL_prepend_LTXPATH( the_path, d_impl->sts() );

   return( getStatus() );
} // ProgramControl::prepend_LTXPATH */

EVX_TESTER_MODE ProgramControl::get_tester_mode( void ) const
{ EvxaMutex mutexLock(evxaMutex);
   return d_impl->get_tester_mode();
}

//-h- EVXAStatus ProgramControl::setFaultCheck(int state)
//
//    Sets the state of the fault check in shared memory.
//    Also, returns the status of the command.
//
EVXAStatus ProgramControl::setFaultCheck(int state)
    { EvxaMutex mutexLock(evxaMutex);

    d_impl->eal()->EAL_SetFaultCheck(state, d_impl->sts());

    return(getStatus());
    }

//-h- int  ProgramControl::getFaultCheck(void) const
//
//    Returns the state of the fault check setting in shared memory
//
int ProgramControl::getFaultCheck(void) const
    { EvxaMutex mutexLock(evxaMutex);

    {
    boolean state = FALSE;
    d_impl->eal()->EAL_GetFaultCheck(state, d_impl->sts());
    return (state ? 1 : 0);
    }
    }

//-h- void  ProgramControl::raiseCadenceDebugger(void)
//
//    OUCH! This is an extremely ugly hack to allow LED to be deiconified.
//    Opens a direct socket connection to LED and sends the command to raise
//    its window.  We shouldn't be directly connecting to LED here, but this
//    will have to do until we can find a cleaner way (that works!) to get the
//    command there (routing it through nicif or whatever).  This function has
//    been included in the ProgramControl class because LED will normally only
//    be running when a program is loaded.
//
void ProgramControl::raiseCadenceDebugger(void)
    {

    }

//-h- EVXAStatus ProgramControl::executeTestFlow(evo_flow_entry_point flow_entry_point)
//
//  executes the flow_entry_point subflow of current main flow.
//  This version of executeFlow supports datalog/binning.
//
EVXAStatus ProgramControl::executeTestFlow(evo_flow_entry_point flow_entry_point, WAIT_MODE waitMode)
    { EvxaMutex mutexLock(evxaMutex);
    if (d_impl->d_cxn->d_impl->getTesterVersion() < 520 && flow_entry_point == EVOF_ON_END_OF_SITE)
    {
        d_impl->d_cxn->d_impl->d_status->set(EVXAStatus::NOT_EXIST, "ProgramControl::executeTestFlow error. Entry point EVOF_ON_END_OF_SITE is not supported in this version of Unison.");
        return getStatus();
    }


    {
        if (waitMode == EVXA::WAIT) {
        d_impl->openNotification();
        }

    d_impl->eal()->EAL_execute_test_flow(flow_entry_point, d_impl->sts());

        if (waitMode == EVXA::NO_WAIT) {
            return(getStatus());
        }
    
    // wait for EVX_PROGRAM_READY
    EVX_PROGRAM_STATE state[] = {EVX_PROGRAM_READY, 
				MAX_EVX_PROGRAM_STATE};
    d_impl->waitForNotification(state);
    }
    
    return(getStatus());
    }


//-h- EVXAStatus ProgramControl::executeFlow(evo_flow_entry_point flow_entry_point)
//
//  executes the flow_entry_point subflow of current main flow.
//  Used for Cadence compatibility.
//
EVXAStatus ProgramControl::executeFlow(evo_flow_entry_point flow_entry_point, WAIT_MODE waitMode)
    { EvxaMutex mutexLock(evxaMutex);

    {
        if (waitMode == EVXA::WAIT) {
        d_impl->openNotification();
        }

    d_impl->eal()->EAL_execute_flow(flow_entry_point, d_impl->sts());

        if (waitMode == EVXA::NO_WAIT) {
            return(getStatus());
        }
    
    // wait for EVX_PROGRAM_READY
    EVX_PROGRAM_STATE state[] = {EVX_PROGRAM_READY, 
				MAX_EVX_PROGRAM_STATE};
    d_impl->waitForNotification(state);
    }
    
    return(getStatus());
    }

//-h- EVXAStatus ProgramControl::executeFlowWithReset(evo_flow_entry_point flow_entry_point)
//
//  executes the flow_entry_point subflow of current main flow.
//  Used for Cadence compatibility. The executeFlow function that executes by MINIDIAG is not 
//  doing the system reset. To solve the problem, added new function similar to executeFlowWithReset 
//  function with system_reset.

EVXAStatus ProgramControl::executeFlowWithReset(evo_flow_entry_point flow_entry_point, WAIT_MODE waitMode)
    { EvxaMutex mutexLock(evxaMutex);

    {
        if (waitMode == EVXA::WAIT) {
        d_impl->openNotification();
        }

    d_impl->eal()->EAL_execute_flow_with_reset(flow_entry_point, d_impl->sts());

        if (waitMode == EVXA::NO_WAIT) {
            return(getStatus());
        }
    
    // wait for EVX_PROGRAM_READY
    EVX_PROGRAM_STATE state[] = {EVX_PROGRAM_READY, 
				MAX_EVX_PROGRAM_STATE};
    d_impl->waitForNotification(state);
    }
    
    return(getStatus());
    }

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::SetForcePatternReload( boolean the_new_value,
                                                  boolean the_flow_level_scope )
{ EvxaMutex mutexLock(evxaMutex);

    {
   d_impl->eal()->EAL_SetForcePatternReload( the_new_value,
                                             the_flow_level_scope,
                                             d_impl->sts() );
    }
   return getStatus();
}

//------------------------------------------------------------------------------
EVP_OverrideMode ProgramControl::GetForcePatternReload( boolean the_flow_level_scope )
{ EvxaMutex mutexLock(evxaMutex);

   {
   EVP_OverrideMode mode = EVP_NoState;
   d_impl->eal()->EAL_GetForcePatternReload( mode, the_flow_level_scope,
                                             d_impl->sts() );
   return mode;
}
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::SetSkipPatternLoad( boolean the_new_value )
{ EvxaMutex mutexLock(evxaMutex);

   d_impl->eal()->EAL_SetSkipPatternLoad( the_new_value,
                                          d_impl->sts() );
   return getStatus();
}

//------------------------------------------------------------------------------
int ProgramControl::GetSkipPatternLoad( void )
{ EvxaMutex mutexLock(evxaMutex);

    {
   boolean rval = FALSE;
   d_impl->eal()->EAL_GetSkipPatternLoad( rval, d_impl->sts() );
   return rval ? 1 : 0;
}
}

//------------------------------------------------------------------------------
//-h- EVXAStatus sendConnectEimProc(int port_number, char *eim_name)
//
//    wrapper for EIM_PROC_CLIENT RPC
//
EVXAStatus ProgramControl::sendConnectEimProc(int port_number, char *eim_name)
{ EvxaMutex mutexLock(evxaMutex);

    {
        //try to connect to EIM_Proc
        if (d_impl->d_eimproc == NULL) {
            STS sts;
            d_impl->d_eimproc = new EIM_PROC_CLIENT((char *)d_impl->d_cxn->getName(), d_impl->d_cxn->getHead(),sts);
            if (!sts.ok()) {
                fprintf(stderr, "sendConnectEImProc function failed\n");
                delete d_impl->d_eimproc;
                d_impl->d_eimproc = NULL;
            }
        }
    
        if (d_impl->d_eimproc)
    d_impl->d_eimproc->sendConnectEimProc(port_number,eim_name,d_impl->sts());
  else
    (d_impl->sts()).error(STS_ERROR,"EIM_Proc doesn't seem to be running.\n");
    }
    return(getStatus());
    
}

//-h- EVXAStatus sendExtIntfCommand(ExtIntfPort port_type, int address, char *commandData,
//                                 int responseNeeded, int fid)
//
//    wrapper for EIM_PROC_CLIENT RPC	
//
EVXAStatus ProgramControl::sendExtIntfCommand(ExtIntfPort port_type, int address, char *commandData,
					      int responseNeeded, int fid)
{ EvxaMutex mutexLock(evxaMutex);

    {
        //try to connect to EIM_Proc
        if (d_impl->d_eimproc == NULL) {
            STS sts;
            d_impl->d_eimproc = new EIM_PROC_CLIENT((char *)d_impl->d_cxn->getName(), d_impl->d_cxn->getHead(),sts);
            if (!sts.ok()) {
                delete d_impl->d_eimproc;
                d_impl->d_eimproc = NULL;
            }
        }
    
        if (d_impl->d_eimproc)
    d_impl->d_eimproc->sendExtIntfCommand(port_type,address,commandData,responseNeeded,fid,d_impl->sts());
  else
    (d_impl->sts()).error(STS_ERROR,"EIM_Proc doesn't seem to be running.\n");
    }
    return(getStatus());
	
}

//-h- EVXAStatus getExtIntfData(ExtIntfPort port_type, int address, char *responseData, int fid)
//
//    wrapper for EIM_PROC_CLIENT RPC	    
//
EVXAStatus ProgramControl::getExtIntfData(ExtIntfPort port_type, int address, char *responseData, int fid)
{ EvxaMutex mutexLock(evxaMutex);

    {
        //try to connect to EIM_Proc
        if (d_impl->d_eimproc == NULL) {
            STS sts;
            d_impl->d_eimproc = new EIM_PROC_CLIENT((char *)d_impl->d_cxn->getName(), d_impl->d_cxn->getHead(),sts);
            if (!sts.ok()) {
                delete d_impl->d_eimproc;
                d_impl->d_eimproc = NULL;
            }
        }
    
        if (d_impl->d_eimproc)
    d_impl->d_eimproc->getExtIntfData(port_type,address,responseData, fid,d_impl->sts());
  else
    (d_impl->sts()).error(STS_ERROR,"EIM_Proc doesn't seem to be running.\n");
    }
    return(getStatus());
    
}


//-h-int ProgramControl::isEnvisionProgramChanged()
// 
// checks to see if the test program has changed
//
int ProgramControl::isEnvisionProgramChanged()
    { EvxaMutex mutexLock(evxaMutex);

    {
    BOOL changeOccured = NO;
    d_impl->eal()->EAL_check_program_changed(changeOccured, d_impl->sts());
    return changeOccured ? 1 : 0;
    }
    }

//-h- int ProgramControl::isCadenceProgramChanged()
//
// checks to see if a cadence program is changed(while in debugger),
// it calls the implementation function in mtplib/utils.cxx
//
int ProgramControl::isCadenceProgramChanged()
    {

    return 0;
    }

//-h- EVXAStatus sendObjmanAbort(EVX_OBJMAN_ABORT_TYPE obj_action)
//
//    send an abort command to ObjectManager	    
//
EVXAStatus ProgramControl::sendObjectmanAbort(EVX_OBJMAN_ABORT_TYPE obj_action)
{ EvxaMutex mutexLock(evxaMutex);

  d_impl->eal()->EAL_objman_abort((int)obj_action, d_impl->sts());

  return(getStatus());
}


//-h- EVXAStatus returnExitCode()
//
//    if we still have the pointer to the internal state notification, then
//    return the tcif exit code, otherwise fall back to getStatus()    
//
EVXAStatus ProgramControl::returnExitCode(BOOL raw_data)
{ EvxaMutex mutexLock(evxaMutex);

    {
        if (raw_data && d_impl->d_exit_code)
            return( (EVXAStatus) d_impl->d_exit_code );
        else if (!raw_data && d_impl->d_exit_code)
            return( EVXA::getExitCode(d_impl->d_exit_code) );
        else
            return(getStatus());
    }
    return(getStatus());
}

//-h- char * ProgramControl::GetBinName(int soft_bin_num)
//
// returns the bin name of a given software bin number.
// If multiple bin names correspond to a given bin number
// then the bin names are semicolin delimited.
const char * ProgramControl::GetBinName(int soft_bin_num)
{ EvxaMutex mutexLock(evxaMutex);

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
    return "";
}


//-h- int ProgramControl::GetMaxBinObjects()
//
// returns the maximum bin objects.
// This is used in getting the bin info .

int ProgramControl::GetMaxBinObjects()
{ EvxaMutex mutexLock(evxaMutex);

    {
    int bin_objects = 0;
    d_impl->eal()->EAL_get_max_bin_objects(bin_objects,d_impl->sts());
    return bin_objects;
}
}


//-h- EVXAStatus ProgramControl::GetBinInfo()
//
// returns the bin information.
EVXAStatus ProgramControl::GetBinInfo(ProgramControlBinInfoStruct *&binPtr)
{ EvxaMutex mutexLock(evxaMutex);

    {
     static struct ProgramControlBinInfoStruct binInfo;
     clearStatus();
     
     if (binInfo.d_no_bin_objs != 0) {
            if (binInfo.d_bin_name) {
                for (int ii=0;ii < binInfo.d_no_bin_objs;ii++) {
                    if (binInfo.d_bin_name[ii]) {
                      delete  [] binInfo.d_bin_name[ii];
                      binInfo.d_bin_name[ii]=NULL;
                  }
              }
	   delete [] binInfo.d_bin_name;
	 }

            if (binInfo.d_bin_count) {
	   delete [] binInfo.d_bin_count;
	   binInfo.d_bin_count= NULL;
	 }
     
            if (binInfo.d_hwbin) {
	   delete [] binInfo.d_hwbin;
	   binInfo.d_hwbin = NULL; 
	 }

            if (binInfo.d_swbin) {
	   delete [] binInfo.d_swbin;
	   binInfo.d_swbin = NULL;
	 }

            if (binInfo.d_bin_type) {
                for (int jj=0; jj < binInfo.d_no_bin_objs;jj++) {
                    if (binInfo.d_bin_type[jj]) {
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
            return(getStatus());

     clearStatus();
     binInfo.d_bin_name = new char*[binInfo.d_no_bin_objs];
     binInfo.d_bin_count = new int[binInfo.d_no_bin_objs];
     binInfo.d_hwbin = new int[binInfo.d_no_bin_objs];
     binInfo.d_swbin = new int[binInfo.d_no_bin_objs];
     binInfo.d_bin_type = new char*[binInfo.d_no_bin_objs];

        for (int i =0;i< binInfo.d_no_bin_objs;i++) { //Arrays initialized to a default NULL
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
    }

    return(getStatus());
}


EVXAStatus ProgramControl::GetDmdHwBinInfo(ProgramControlBinInfoStruct*& ptrBin)
{ EvxaMutex mutexLock(evxaMutex);
	static struct ProgramControlBinInfoStruct hwBinInfo;


	return GetBinInfo(ptrBin);
}


EVXAStatus ProgramControl::GetDmdSwBinInfo(ProgramControlBinInfoStruct*& ptrBin)
{ EvxaMutex mutexLock(evxaMutex);
	static struct ProgramControlBinInfoStruct hwBinInfo;


	return GetBinInfo(ptrBin);
}


//-h- bool ProgramControl::GetBinCounts(const std::string &bin_name, const EVXA_ULONG site, 
//                                      EVXA_ULONG &count, EVXA_ULONG &totalCount)
//
//			if site==0 then binCount is for all sites
//
bool ProgramControl::getBinCounts(const std::string &bin_name, const EVXA_ULONG site, 
                                  EVXA_ULONG &count, EVXA_ULONG &totalCount)
{ EvxaMutex mutexLock(evxaMutex);
    int result = false;

    {
	result = d_impl->eal()->EAL_get_bin_counts(bin_name, static_cast<unsigned>(site), reinterpret_cast<unsigned&>(count), reinterpret_cast<unsigned&>(totalCount), 
                                           d_impl->sts());
    }
    return result;
}


EVXAStatus ProgramControl::getDmdFixtureCalFlags(const std::string& jobFile, std::string& strFlags)
{ EvxaMutex mutexLock(evxaMutex);
	strFlags.clear();

        d_impl->d_status->clear();
        d_impl->d_status->set(EVXA::BAD_STATUS, "getDmdFixtureCalFlags() should be called with Diamond test executive only");
        return d_impl->d_status->code();
}

//-h- int ProgramControl::VerifyPattern(char *pat_name)
//
// This function takes in a pattern name as an argument and returns
// the status of that pattern after running a pattern verify on it.
// -1 = Function call failed
// 0 = Pattern loaded corectly 
// 1 = Pattern not loaded correctly
// 2 = Pattern not loaded.

int ProgramControl::VerifyPattern(const char *pat_name, boolean enable_log)
{ EvxaMutex mutexLock(evxaMutex);

    {
	d_impl->setupProgramControlWaitData();

	// Setup StateNotification 
	d_impl->openNotification();

	d_impl->eal()->EAL_verify_pattern(pat_name, enable_log , d_impl->sts());

	// wait for EVX_PROGRAM_WAIT_INT_DATA state
	EVX_PROGRAM_STATE state[] = {EVX_PROGRAM_WAIT_DATA, 
				     MAX_EVX_PROGRAM_STATE};

	d_impl->waitForNotification(state);
   
	// Get the result back from the server
	int result = d_impl->getProgramControlWaitData(PC_verifyPattern);
	return result;
    }
}

///////////////////////////////////////////////////////////////////// 
//-h- int ProgramControl::VerifyPatterns(boolean enable_log)
//
// This function runs pattern verify on all loaded patterns.
// Uses StateNotification to return result since this call can take
// a long time.
// -1 = function call failed
// 0 = All patterns loaded correctly
// 1 = At least one pattern not loaded correctly.
// 2 = Found no loaded patterns.
///////////////////////////////////////////////////////////////////// 

int ProgramControl::VerifyPatterns(boolean enable_log)
{ EvxaMutex mutexLock(evxaMutex);

    {
	d_impl->setupProgramControlWaitData();

	// Setup StateNotification
	d_impl->openNotification();

	d_impl->eal()->EAL_verify_patterns(enable_log, d_impl->sts());

	// wait for EVX_PROGRAM_WAIT_INT_DATA state
	EVX_PROGRAM_STATE state[] = {EVX_PROGRAM_WAIT_DATA, 
				     MAX_EVX_PROGRAM_STATE};

	d_impl->waitForNotification(state);

 	// Get the result back from the server
	int result = d_impl->getProgramControlWaitData(PC_verifyPattern);
	return result;
    }
}


///////////////////////////////////////////////////////////////////// 
//-h- int ProgramControl::GetNumLoadedPatterns()
//
// This function returns the total number of loaded patterns.
//
///////////////////////////////////////////////////////////////////// 

int ProgramControl::GetNumLoadedPatterns()
{ EvxaMutex mutexLock(evxaMutex);

    {
    int num_loaded_pats = -1;
    d_impl->eal()->EAL_get_num_loaded_patterns(num_loaded_pats,d_impl->sts());
    return num_loaded_pats;
}
}

///////////////////////////////////////////////////////////////////// 
//-h- int ProgramControl::GetLoadedPatterns()
//
// This function returns the total number of loaded patterns.
//
///////////////////////////////////////////////////////////////////// 

const char** ProgramControl::GetLoadedPatterns()
{ EvxaMutex mutexLock(evxaMutex);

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
    }
  return ((const char **)(d_impl->d_loaded_patterns));
}



//-h- char * ProgramControl::translate_expr_string(char *)
//
// This function takes in a pointer to the client variable and translates it 
// appropriately, returning a pointer to the translated string (static local buffer)

char* ProgramControl::translate_expr_string(char* the_client)
{ EvxaMutex mutexLock(evxaMutex);
  const char *TESTPROGDATA = "TestProgData.";
  
  static char client_buffer[MAXPATHLEN+1 + 15]; // -Wformat-overflow fix
  char expr_name[MAXPATHLEN+1];
  char scratch_buffer[MAXPATHLEN+1 + 15]; // -Wformat-overflow fix
  
  char* ptr1 = client_buffer;
  char* ptr2 = NULL;
  char* expr = NULL; 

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
	  expr = (char *)"1";
      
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

//-h- ProgramControl::findDlogMethod(char* datalogger_name)
//
// This method will determine if a dlog formatting method currently exists
// and returns either the dlog_index it exists in or "-1" to indicate that 
// the method was not found. 
//
static bool check_for_summary_only(int is_datalog, int is_summary, const char *attr_name)
{
  static int summary_only_len = strlen("ASCIISummaryOnly");
  if ((attr_name) && (strncmp(attr_name, "ASCIISummaryOnly", summary_only_len) == 0))
    {
      if (is_datalog && (strcmp(attr_name, "ASCIISummaryOnly:Disabled") == 0))
        return true;
      else if (is_summary && (strcmp(attr_name, "ASCIISummaryOnly:Enabled") == 0))
        return true;
    }
  return false;
}

int ProgramControl::findDlogMethod(const char* datalogger_name)
{ EvxaMutex mutexLock(evxaMutex);

    {
char* string_found;
int i, found_flag = 0;
int dlogindex = -1;
bool is_LTXC_Datalog = false, is_LTXC_Summary = false;

  std::string dlog_name = datalogger_name;
  if (d_impl->d_cxn->d_impl->getTesterVersion() >= 1909)
  {
      int pos = dlog_name.find("LTXC_Datalog:");
      if (pos >= 0)
      {
          dlog_name.replace(pos, strlen("LTXC_Datalog"), "UnisonDatalog");
          is_LTXC_Datalog = true;
      }
      else
      {
          int pos = dlog_name.find("LTXC_Summary:");
          if (pos >= 0)
            {
              dlog_name.replace(pos, strlen("LTXC_Summary"), "UnisonDatalog");
              is_LTXC_Summary = true;
            }
      }
  }

// Search the immediate row for the dlog_name, set index if found
 for (i = 0; (i<10) && (!found_flag) ; i++)
   {
     string_found = (char*)getDatalogString( i, 1, 0 ); // Immediate is column 1
     if ((string_found) && (dlog_name == string_found))
       {
         if (is_LTXC_Datalog || is_LTXC_Summary) // Need to check that the ASCIISummaryOnly flag matches also
           {
             int nattr = getNumDatalogAttributes(i);
             for (int z = 0; (z<nattr); z++)
               {
                 const char *attr_name = getDlogAttributeString(i, z);
                 if (check_for_summary_only(is_LTXC_Datalog, is_LTXC_Summary, attr_name))
                   {
                     dlogindex = i;          
                     found_flag = 1;
                     break;
                   }
               }
           }
         else
           {
             dlogindex = i;          
             found_flag = 1;
           }
       }
   }
 
 // If not found, search the buffered row, set index if found
 if (strcmp(string_found, "") == 0)
   {
     for (i = 0; (i<10) && (!found_flag); i++)
       {
	 string_found = (char*)getDatalogString( i, 2, 0 ); // Buffered is column 2
         if ((string_found) && (dlog_name == string_found))
           {
             if (is_LTXC_Datalog || is_LTXC_Summary) // Need to check that the ASCIISummaryOnly flag matches also
               {
                 int nattr = getNumDatalogAttributes(i);
                 for (int z = 0; (z<nattr); z++)
                   {
                     const char *attr_name = getDlogAttributeString(i, z);
                     if (check_for_summary_only(is_LTXC_Datalog, is_LTXC_Summary, attr_name))
                       {
                         dlogindex = i;          
                         found_flag = 1;
                         break;
                       }
                   }
               }
             else
               {
                 dlogindex = i;          
                 found_flag = 1;
               }
           }
       }
   }
 
 return(dlogindex);
    }
}

//-h- ProgramControl::findDlogIndex(char* datalogger_name)
//
// This method searches for a valid dlog index in the following way:
// 
// 1. Search the immediate row for the datalogger_name, returns this index if found
// 2. If not found, search the buffered row, returns this index if found
// 3. If still not found, find first empty spot in both immediate and buffered, return index if found
// 4. Return "-1" to indicate failure to find any free dlog induces
//
int ProgramControl::findDlogIndex(const char* datalogger_name)
{ EvxaMutex mutexLock(evxaMutex);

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
}


//-h- ProgramControl::addDlogClient(char* datalogger_name, char* client_name, EV_IO_TYPE io_type, 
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

EVXAStatus ProgramControl::addDlogClient(char* datalogger_name, char* client_name, EV_IO_TYPE io_type, \
                                         EV_IO_FLUSH flush_type, char* socket_path, const char display_name[], \
                                         int buffered, const char* enable_exp)

{ EvxaMutex mutexLock(evxaMutex);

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
    }

  return(getStatus());
  
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
int ProgramControl::getMainBackgroundResults( void ) const
{ EvxaMutex mutexLock(evxaMutex);

        return d_impl->eal()->EAL_getMainBackgroundResults( d_impl->sts() );
}

//------------------------------------------------------------------------------
void ProgramControl::enableMainBackgroundResults( void )
{ EvxaMutex mutexLock(evxaMutex);

        d_impl->eal()->EAL_enableMainBackgroundResults( d_impl->sts() );
}

//------------------------------------------------------------------------------
void ProgramControl::disableMainBackgroundResults( void )
{ EvxaMutex mutexLock(evxaMutex);

        d_impl->eal()->EAL_disableMainBackgroundResults( d_impl->sts() );
}

//------------------------------------------------------------------------------
int ProgramControl::isLogDefined( const char* the_name ) const
{ EvxaMutex mutexLock(evxaMutex);

   return d_impl->eal()->EAL_isLogDefined( the_name, d_impl->sts() );
} // ProgramControl::isLogDefined */

//------------------------------------------------------------------------------
int ProgramControl::LogNumColumns( const char* the_name ) const
{ EvxaMutex mutexLock(evxaMutex);

   return d_impl->eal()->EAL_LogNumColumns( the_name, d_impl->sts() );
} // ProgramControl::LogNumColumns */

//------------------------------------------------------------------------------
int ProgramControl::LogNumRows( const char* the_name, int the_col ) const
{ EvxaMutex mutexLock(evxaMutex);

   return d_impl->eal()->EAL_LogNumRows( the_name, the_col, d_impl->sts() );
} // ProgramControl::LogNumRows */

//------------------------------------------------------------------------------
int ProgramControl::LogGetIntData( const char* the_name, int the_col, int the_row,
				   int         the_site ) const
{ EvxaMutex mutexLock(evxaMutex);

	return d_impl->eal()->EAL_LogGetIntData( the_name, the_col, the_row, the_site,
					    d_impl->sts() );
    return -1;
} // ProgramControl::LogGetIntData */

//------------------------------------------------------------------------------
double ProgramControl::LogGetDoubleData( const char* the_name, int the_col,
					 int         the_row,  int the_site ) const
{ EvxaMutex mutexLock(evxaMutex);

	return d_impl->eal()->EAL_LogGetDoubleData( the_name, the_col, the_row, the_site,
					       d_impl->sts() );

    return TR_NO_FLOAT;
} // ProgramControl::LogGetDoubleData */

//------------------------------------------------------------------------------
char* ProgramControl::LogGetStringData( const char* the_name, int the_col,
                                        int         the_row,  int the_site ) const
{ EvxaMutex mutexLock(evxaMutex);

    {
	char* value = 0;
	d_impl->eal()->EAL_LogGetStringData( the_name, the_col, the_row, the_site,
					     value, d_impl->sts() );
	d_impl->d_logStringData = value;
	if( value ) delete[] value;
    }
   const char* rst = d_impl->d_logStringData;
   return(( char* )rst );
} // ProgramControl::LogGetStringData */

//------------------------------------------------------------------------------
int ProgramControl::LogGetData( const char* the_name,      int the_col,
				int         the_storage[], int the_storage_size,
				int         the_site ) const
{ EvxaMutex mutexLock(evxaMutex);

    {
        return d_impl->eal()->EAL_LogGetData( the_name, the_col, the_storage,
                     the_storage_size, the_site,
                     d_impl->sts() );
    }
    return 0;
} // ProgramControl::LogGetData */

//------------------------------------------------------------------------------
int ProgramControl::LogGetData( const char* the_name,      int the_col,
				double      the_storage[], int the_storage_size,
				int         the_site ) const
{ EvxaMutex mutexLock(evxaMutex);

    {
        return d_impl->eal()->EAL_LogGetData( the_name, the_col, the_storage,
					 the_storage_size, the_site,
					 d_impl->sts() );
    }
    return 0;
} // ProgramControl::LogGetData */

//------------------------------------------------------------------------------
int ProgramControl::LogGetData( const char* the_name,      int the_col,
				char*       the_storage[], int the_storage_size,
				int         the_site ) const
{ EvxaMutex mutexLock(evxaMutex);

    {
        return d_impl->eal()->EAL_LogGetData( the_name, the_col, the_storage,
					 the_storage_size, the_site,
					 d_impl->sts() );
    }
    return 0;
} // ProgramControl::LogGetData */

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::LogSetData( const char* the_name, int the_col,
				       int         the_row,  int the_data,
				       int         the_site )
{ EvxaMutex mutexLock(evxaMutex);

        d_impl->eal()->EAL_LogSetData( the_name, the_col, the_row, the_data, the_site,
				  d_impl->sts() );

   return( getStatus() );
} // ProgramControl::LogSetData */

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::LogSetData( const char* the_name, int    the_col,
				       int         the_row,  double the_data,
				       int         the_site )
{ EvxaMutex mutexLock(evxaMutex);

        d_impl->eal()->EAL_LogSetData( the_name, the_col, the_row, the_data, the_site,
				  d_impl->sts() );

   return( getStatus() );
} // ProgramControl::LogSetData */

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::LogSetData( const char* the_name, int   the_col,
				       int         the_row,  char* the_data,
				       int         the_site )
{ EvxaMutex mutexLock(evxaMutex);

        d_impl->eal()->EAL_LogSetData( the_name, the_col, the_row, the_data, the_site,
				  d_impl->sts() );

   return( getStatus() );
} // ProgramControl::LogSetData */

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::LogResetData( const char* the_name )
{ EvxaMutex mutexLock(evxaMutex);

   d_impl->eal()->EAL_LogResetData( the_name, d_impl->sts() );

   return( getStatus() );
} // ProgramControl::LogResetData */


//------------------------------------------------------------------------------
//-h- int ProgramControl::ConvertToAutobase ()
//
// This function takes in convert_user_mode (convert default to autobase, user to autobase or both to autobase)
// as an argument and returns the number of PatternSequence object's converted.
// -1 = Function call failed
// 0 = No PatternSequence object converted
// n = 'n' number of PatternSequence BasePeriod mode convertd to AutoConfig
int ProgramControl::ConvertToAutobase (EVX_CONVERT_USER_MODE convert_user_mode)
{ EvxaMutex mutexLock(evxaMutex);

    {
	d_impl->setupProgramControlWaitData();

	// Setup StateNotification 
	d_impl->openNotification();

	d_impl->eal()->EAL_convert_to_autobase (convert_user_mode, d_impl->sts());

	// wait for EVX_PROGRAM_WAIT_INT_DATA state
	EVX_PROGRAM_STATE state[] = {EVX_PROGRAM_WAIT_DATA, 
				     MAX_EVX_PROGRAM_STATE};

	d_impl->waitForNotification(state);
   
	// Get the result back from the server
	int result = d_impl->getProgramControlWaitData(PC_convertAutobase);
	return result;
    }
}

//------------------------------------------------------------------------------
//-h- int ProgramControl::ProgramValidate ()
//
// This function takes in validate (type of validation to be done), header_type
// (on, off, on_error) and abort_mode (continue or abort) as an argument and
// returns error status.
// 1 = No error encountered
// 0 = Error encountered (or no objects for validate found)
int ProgramControl::ProgramValidate (EVC_ProgramValidation validate,
				     EVC_HeaderType header_type,
				     EVC_AbortMode abort_mode)
{ EvxaMutex mutexLock(evxaMutex);

    {
	d_impl->setupProgramControlWaitData();

	// Setup StateNotification 
	d_impl->openNotification();

	d_impl->eal()->EAL_program_validate (validate, header_type, abort_mode, d_impl->sts());

	// wait for EVX_PROGRAM_WAIT_INT_DATA state
	EVX_PROGRAM_STATE state[] = {EVX_PROGRAM_WAIT_DATA, 
				     MAX_EVX_PROGRAM_STATE};

	d_impl->waitForNotification(state);
   
 	// Get the result back from the server
	int result = d_impl->getProgramControlWaitData(PC_programValidate);
	return result;
    }
    return 0;
}

//------------------------------------------------------------------------------
EVX_STATE ProgramControl::tester_health_tester_state( void )
{ EvxaMutex mutexLock(evxaMutex);
    return MAX_EVX_STATE;
}

//------------------------------------------------------------------------------
EVX_PROGRAM_STATE ProgramControl::tester_health_program_state( void )
{ EvxaMutex mutexLock(evxaMutex);
    return MAX_EVX_PROGRAM_STATE;
}

//------------------------------------------------------------------------------
void ProgramControl::tester_health_total_crashes( int &num_crit_crash, 
						  int &num_non_crit_crash )
{ EvxaMutex mutexLock(evxaMutex);
    num_crit_crash = 0;
    num_non_crit_crash = 0;
}

//------------------------------------------------------------------------------
boolean ProgramControl::tester_health_critical_processes_up( void )
{ EvxaMutex mutexLock(evxaMutex);
    return true;
}

//------------------------------------------------------------------------------
char* ProgramControl::tester_health_critical_processes_hung( EVX_PROCESS_HEALTH_STATE &process_state )
{ EvxaMutex mutexLock(evxaMutex);
   return (char*)"NOT HUNG";
}

//------------------------------------------------------------------------------
void ProgramControl::tester_health_dump( void )
{ EvxaMutex mutexLock(evxaMutex);
}

//------------------------------------------------------------------------------
// determine whether the programName given is unison. To be unison, the
// program file extension has to be either una, uno, or uds and the header on
// the first line of the file has to be Unison or Unison-UDS.
bool ProgramControl::isProgramUnison(const char *programName, std::string &errMsg)
{ EvxaMutex mutexLock(evxaMutex);
    if (isUnisonFileExt(programName)) {
        FILE *file = fopen(programName, "r");
        if (file) {
            char buf[64];
            bool valid = (fgets(buf, 64, file) && isUnisonHeader(buf));
            fclose(file);
            if (valid)
                return true;
        }
        errMsg = "Invalid Unison file headline";
    }
    else
        errMsg = "Invalid Unison file name extension";

    return false;
}

//------------------------------------------------------------------------------
bool ProgramControl::isUnisonFileExt(const char *filename)
{ EvxaMutex mutexLock(evxaMutex);
   if (!filename || !filename[0])
       return false;

   const char *ext = strrchr(filename, '.');
   if (!ext)
       return false;

   if (strcmp(ext, ".una") == 0 || strcmp(ext, ".uno") == 0 || strcmp(ext, ".uds") == 0)
       return true;

   // backup files
    const char *num = strstr(filename, ".una.bak.");
    if (!num)   num = strstr(filename, ".uno.bak.");
    if (!num)   num = strstr(filename, ".uds.bak.");

    // check if the last part is number e.g. .una.bak.01
    if (num) {
        num += strlen(".una.bak.");
        return (strspn(num, "0123456789") == strlen(num));
    }

    return false;
}

//------------------------------------------------------------------------------
bool ProgramControl::isUnisonHeader(const char *str)
{ EvxaMutex mutexLock(evxaMutex);
    const char *unison    = "Unison:";
    const char *unisonUds = "Unison-UDS:";

    return (strncmp(str, unison, strlen(unison)) == 0 ||
            strncmp(str, unisonUds, strlen(unisonUds))  == 0 ||
            isUnisonNoRevHeader(str));
}

//------------------------------------------------------------------------------
bool ProgramControl::isUnisonNoRevHeader(const char *str)
{ EvxaMutex mutexLock(evxaMutex);
    const char *unison    = "Unison;";
    const char *unisonUds = "Unison-UDS;";

    return (strncmp(str, unison, strlen(unison)) == 0 ||
            strncmp(str, unisonUds, strlen(unisonUds)) == 0);
}


//------------------------------------------------------------------------------
//-h- EVXAStatus ProgramControl::setCuriEquipList ()
//
// This function takes will set the given equipment list in envif so other 
// tools can access it.
EVXAStatus ProgramControl::setCuriEquipList (const std::vector<std::string> &equipList)
{ EvxaMutex mutexLock(evxaMutex);

    {
    d_impl->eal()->EAL_SetCuriEquipList( equipList, d_impl->sts() );
    }
    return( getStatus() );
  
}

//------------------------------------------------------------------------------
//-h- int ProgramControl::getNumberOfRobots ()
//
// This function returns the number of robots available from CURI.
int ProgramControl::getNumberOfRobotNames ()
{ EvxaMutex mutexLock(evxaMutex);
    int num_robots = 0;


        {
    d_impl->eal()->EAL_GetNumberOfRobots(num_robots, d_impl->sts());
        }

    return num_robots; 
}


//------------------------------------------------------------------------------
//-h- EVXAStatus ProgramControl::getRobotNames ()
//
// This function retreives the robot names from envif.  
// The list of names is returned as a vector of strings.
EVXAStatus ProgramControl::getRobotNames (std::vector<std::string> &robotList)
{ EvxaMutex mutexLock(evxaMutex);

        {
    d_impl->eal()->EAL_GetRobotNames(robotList, d_impl->sts());
        }
    return ( getStatus() );
}

//------------------------------------------------------------------------------
//-h- std::string ProgramControl::getRobotName ()
//
// This function retreives the robot name at a given index.  
std::string ProgramControl::getRobotName (int index)
{ EvxaMutex mutexLock(evxaMutex);
    std::string temp_str("");


        {
    d_impl->eal()->EAL_GetRobotName(index, temp_str, d_impl->sts()); 
        }
    return temp_str;
}

//------------------------------------------------------------------------------
//-h- EVXAStatus ProgramControl::deleteRobotEquip ()
//
// This function deletes the curi equipment from the given container
EVXAStatus ProgramControl::deleteRobotEquip (const std::string &equipObjectName, const std::string &equipName)
{ EvxaMutex mutexLock(evxaMutex);

        {
    d_impl->eal()->EAL_DeleteCuriEquip(equipObjectName, equipName, d_impl->sts()); 
        }
    return ( getStatus() );
}

//------------------------------------------------------------------------------
//-h- EVXAStatus ProgramControl::insertRobotEquip ()
//
// This function inserts the curi equipment into the given container
EVXAStatus ProgramControl::insertRobotEquip (const std::string &equipObjectName, const std::string &equipName)
{ EvxaMutex mutexLock(evxaMutex);

        {
    d_impl->eal()->EAL_InsertCuriEquip(equipObjectName, equipName, d_impl->sts()); 
        }
    return ( getStatus() );
}

//------------------------------------------------------------------------------
//-h- EVXAStatus ProgramControl::deleteRobotOptions ()
//
// This function deletes the curi equipment from the given container
EVXAStatus ProgramControl::deleteRobotOptions (const std::string &equipObjectName, const std::vector<std::string> &optionNames)
{ EvxaMutex mutexLock(evxaMutex);

        {
    d_impl->eal()->EAL_DeleteRobotOptions(equipObjectName, optionNames, d_impl->sts()); 
        }
    return ( getStatus() );
}

//------------------------------------------------------------------------------
//-h- EVXAStatus ProgramControl::setRobotOptions ()
//
// This function inserts the curi equipment options into the given container
EVXAStatus ProgramControl::setRobotOptions (const std::string &equipObjectName, const std::vector<std::string> &optionNames, const std::vector<std::string> &optionValues)
{ EvxaMutex mutexLock(evxaMutex);

        {
    d_impl->eal()->EAL_SetRobotOptions(equipObjectName, optionNames, optionValues, d_impl->sts()); 
        }
    return ( getStatus() );
}


//------------------------------------------------------------------------------
//-h- std::string ProgramControl::getRobotEquipFromObj ()
//
// This function returns the curi equipment from the given container
std::string ProgramControl::getRobotEquipFromObject (const std::string &equipObjectName)
{ EvxaMutex mutexLock(evxaMutex);   
    std::string temp_str("");

        {
    d_impl->eal()->EAL_GetRobotEquipFromObject(equipObjectName, temp_str, d_impl->sts()); 
        }
    return temp_str;
}

//------------------------------------------------------------------------------
//-h- EVXAStatus ProgramControl::getRobotOptionsFromObj ()
//
// This function returns the options from the given container
EVXAStatus ProgramControl::getRobotOptionsFromObject (const std::string &equipObjectName, std::vector<std::string> &optionNames, std::vector<std::string> &optionValues)
{ EvxaMutex mutexLock(evxaMutex);

        {
    d_impl->eal()->EAL_GetRobotOptionsFromObject(equipObjectName, optionNames, optionValues, d_impl->sts()); 
        }
    return ( getStatus() );
}


//------------------------------------------------------------------------------
//-h- std::string setActiveExtInterfaceObject() 
// 
// This function sets the given equipObjectName as the Active External Interface Object
EVXAStatus ProgramControl::setActiveExtInterfaceObject(const std::string &equipObjectName)
{ EvxaMutex mutexLock(evxaMutex);

        {
    d_impl->eal()->EAL_SetActiveExtInterfaceObject(equipObjectName, d_impl->sts());
        }
    return (getStatus());
}


//------------------------------------------------------------------------------
//-h- EVXAStatus getActiveExtInterfaceObject() 
// 
// This function returns the name of the Active External Interface Object.
std::string ProgramControl::getActiveExtInterfaceObject()
{ EvxaMutex mutexLock(evxaMutex);
    std::string temp_str("");


        {
    d_impl->eal()->EAL_GetActiveExtInterfaceObject(temp_str, d_impl->sts());
        }
    return temp_str;
}


//------------------------------------------------------------------------------
//-h- EVXAStatus deleteEquipObject() 
// 
// This function deletes the given External Interface Object.
EVXAStatus ProgramControl::deleteEquipObject(const std::string &equipObjectName)
{ EvxaMutex mutexLock(evxaMutex);

        {
    d_impl->eal()->EAL_DeleteEquipObject(equipObjectName, d_impl->sts());
        }
    return (getStatus());
}

//------------------------------------------------------------------------------
//-h- EVXAStatus insertEquipObject() 
// 
// This function creates the given External Interface Object.
EVXAStatus ProgramControl::insertEquipObject(const std::string &equipObjectName)
{ EvxaMutex mutexLock(evxaMutex);

        {
    d_impl->eal()->EAL_InsertEquipObject(equipObjectName, d_impl->sts());
        }
    return (getStatus());
}

//------------------------------------------------------------------------------
//-h- EVXAStatus getNumExtInterfaceObjects() 
// 
// This function returns the number of extinterface objects in shared memory.
int ProgramControl::getNumExtInterfaceObjects()
{ EvxaMutex mutexLock(evxaMutex);
    int num_objects = 0;


        {
    d_impl->eal()->EAL_GetNumExtInterfaceObjects(num_objects, d_impl->sts());
        }
    return num_objects;
}

//------------------------------------------------------------------------------
//-h- EVXAStatus getExtInterfaceName() 
// 
// This function returns the ExtInterface object at at the given index..
std::string ProgramControl::getExtInterfaceName(int number)
{ EvxaMutex mutexLock(evxaMutex);
    std::string objectName("");


        {
    d_impl->eal()->EAL_GetExtInterfaceName(number, objectName, d_impl->sts());
        }
    return objectName;
}

//------------------------------------------------------------------------------
//-h- EVXAStatus getExtInterfaceNames() 
// 
// This function returns the all ExtInterface objects in shared memory in in objectlist.
EVXAStatus ProgramControl::getExtInterfaceNames(std::vector<std::string> &objectList)
{ EvxaMutex mutexLock(evxaMutex);

        {
    d_impl->eal()->EAL_GetExtInterfaceNames(objectList, d_impl->sts());
        }
    return (getStatus());
}

//------------------------------------------------------------------------------
//-h- EVXAStatus invoke() 
// 
// This function sends an invoke command string to faproc.
EVXAStatus ProgramControl::faprocInvoke(const std::string &command)
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->faproc())
	d_impl->d_faproc->invoke(command,d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"invoke (command): cannot connect to faproc.\n");
    return (getStatus());
}

//------------------------------------------------------------------------------
//-h- EVXAStatus invoke() 
// 
// This function sends an invoke command string plus site to faproc.
EVXAStatus ProgramControl::faprocInvoke(const std::string &command, const EVXA_ULONG site)
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->faproc())
	d_impl->d_faproc->invoke(command, site, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"invoke (command, site): cannot connect to faproc.\n");
    return (getStatus());
}

//------------------------------------------------------------------------------
//-h- EVXAStatus invoke() 
// 
// This function sends an invoke command string plus param to faproc.
EVXAStatus ProgramControl::faprocInvoke(const std::string &command, const std::string &param)
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->faproc())
	d_impl->d_faproc->invoke(command, param, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"invoke (command, param): cannot connect to faproc.\n");
    return (getStatus());
}


//------------------------------------------------------------------------------
//-h- EVXAStatus invoke() 
// 
// This function sends an invoke command string plus param plus site to faproc.
EVXAStatus ProgramControl::faprocInvoke(const std::string &command, const std::string &param, const EVXA_ULONG site) 
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->faproc()) {
	d_impl->d_faproc->invoke(command, param, site, d_impl->sts());
    }
    else
	(d_impl->sts()).error(STS_ERROR,"invoke (command, param, site): cannot connect to faproc.\n");
    return (getStatus());
}

//------------------------------------------------------------------------------
//-h- EVXAStatus set() 
// 
// This function sends a set EVXA_LONG to faproc.
EVXAStatus ProgramControl::faprocSet(const std::string &token, const EVXA_LONG value)
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->faproc())
	d_impl->d_faproc->set(token, value, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"set (EVXA_LONG value): cannot connect to faproc.\n");
    return (getStatus());
}

//------------------------------------------------------------------------------
//-h- EVXAStatus set() 
// 
// This function sends a set EVXA_LONG plus site to faproc.
EVXAStatus ProgramControl::faprocSet(const std::string &token, const EVXA_LONG value, const EVXA_ULONG site)
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->faproc())
	d_impl->d_faproc->set(token, value, site, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"set (EVXA_LONG value, site): cannot connect to faproc.\n");
    return (getStatus());
}
 
//------------------------------------------------------------------------------
//-h- EVXAStatus set() 
// 
// This function sends a set string to faproc.
EVXAStatus ProgramControl::faprocSet(const std::string &token, const std::string &value)
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->faproc())
	d_impl->d_faproc->set(token, value, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"set (string value): cannot connect to faproc.\n");
    return (getStatus());
}


//------------------------------------------------------------------------------
//-h- EVXAStatus set() 
// 
// This function sends a set string plus site to faproc.
EVXAStatus ProgramControl::faprocSet(const std::string &token, const std::string &value, const EVXA_ULONG site)
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->faproc())
	d_impl->d_faproc->set(token, value, site, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"set (string value, site): cannot connect to faproc.\n");
    return (getStatus());
}

//------------------------------------------------------------------------------
//-h- EVXAStatus get() 
// 
// This function returns a string value from faproc.
EVXAStatus ProgramControl::faprocGet(const std::string &token, std::string &value)
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->faproc())
	d_impl->d_faproc->get(token, value, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"get (string value): cannot connect to faproc.\n");
    return (getStatus());
}

//------------------------------------------------------------------------------
//-h- EVXAStatus get() 
// 
// This function returns a string value for a site from faproc.
EVXAStatus ProgramControl::faprocGet(const std::string &token, const EVXA_ULONG site, std::string &value)
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->faproc())
	d_impl->d_faproc->get(token, site, value, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"get (string value, site): cannot connect to faproc.\n");
    return (getStatus());
}

//------------------------------------------------------------------------------
//-h- EVXAStatus get() 
// 
// This function returns a EVXA_LONG value from faproc.
EVXAStatus ProgramControl::faprocGet(const std::string &token, EVXA_LONG &value)
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->faproc())
	d_impl->d_faproc->get(token, reinterpret_cast<int&>(value), d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"get (EVXA_LONG value): cannot connect to faproc.\n");
    return (getStatus());
}

//------------------------------------------------------------------------------
//-h- EVXAStatus get() 
// 
// This function returns a EVXA_LONG value for a site from faproc.
EVXAStatus ProgramControl::faprocGet(const std::string &token, const EVXA_ULONG site, EVXA_LONG &value)
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->faproc())
	d_impl->d_faproc->get(token, static_cast<unsigned>(site), reinterpret_cast<int&>(value), d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"get (EVXA_LONG value, site): cannot connect to faproc.\n");
    return (getStatus());
}
 

//------------------------------------------------------------------------------
//-h- EVXAStatus get() 
// 
// This function tells faproc to initialize it's equipment.
EVXAStatus ProgramControl::faprocGetEquipmentList(std::vector<std::string> &equipList)
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->faproc())
	d_impl->d_faproc->get_equipment_list(equipList, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,": faprocGetEquipmentList cannot connect to faproc.\n");
    return (getStatus());
}


EVXAStatus ProgramControl::faprocSetServerConnection(const EVX_FAPROC_SERVER_CONNECTION connection)
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->faproc())
	d_impl->d_faproc->set_server_connection(connection, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,": faprocSetServerConnection cannot connect to faproc.\n");
    return (getStatus());
}

EVXAStatus ProgramControl::faprocLoadUserLibrary(const std::string &libName, const int priority)
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->faproc())
	d_impl->d_faproc->load_user_library(libName, priority, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,": faprocLoadUserLibrary cannot connect to faproc.\n");
    return (getStatus());
}

EVXAStatus ProgramControl::faprocUnloadUserLibrary(const std::string &libName)
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->faproc())
	d_impl->d_faproc->unload_user_library(libName, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,": faprocUnloadUserLibrary cannot connect to faproc.\n");
    return (getStatus());
}

EVXAStatus ProgramControl::faprocGetUserLibraryList(std::vector<std::string> &libList)
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->faproc())
	d_impl->d_faproc->get_user_library_list(libList, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,": faprocGetUserLibraryList cannot connect to faproc.\n");
    return (getStatus());
}

EVXAStatus ProgramControl::faprocSendCommand(const std::string &command, const std::string &s_param1, const EVXA_ULONG l_param2, const bool b_param3)  
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->faproc())
	d_impl->d_faproc->send_command(command, s_param1, l_param2, b_param3, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,": faprocGetUserLibraryList cannot connect to faproc.\n");
    return (getStatus());

}

EVXAStatus ProgramControl::setCwd(const char* path)
{ EvxaMutex mutexLock(evxaMutex);
        d_impl->d_status->clear();
        d_impl->d_status->set(EVXA::BAD_STATUS, "setCwd() should be called with Diamond test executive only");
        return d_impl->d_status->code();
}

EVXAStatus ProgramControl::clearAlarm(bool rearm)
{ EvxaMutex mutexLock(evxaMutex);
        d_impl->d_status->clear();
        d_impl->d_status->set(EVXA::BAD_STATUS, "clearAlarm() should be called with Diamond test executive only");
        return d_impl->d_status->code();
}

EVXAStatus ProgramControl::setRealTimeDatalogDisplayWidth(unsigned int width)
{ EvxaMutex mutexLock(evxaMutex);
        d_impl->d_status->clear();
        d_impl->d_status->set(EVXA::BAD_STATUS, "setRealTimeDatalogDisplayWidth() should be called with Diamond test executive only");
        return d_impl->d_status->code();
}



EVXAStatus ProgramControl::setDmdActiveRobotEquipment(const std::string& EquipObjName) 
{ EvxaMutex mutexLock(evxaMutex);
        d_impl->d_status->clear();
        d_impl->d_status->set(EVXA::BAD_STATUS, "setDmdActiveRobotEquipment() should be called with Diamond test executive only");
        return d_impl->d_status->code();
}



std::string ProgramControl::getDmdActiveRobotEquipment() const
{ EvxaMutex mutexLock(evxaMutex);
	static std::string strEquipObjName;
        strEquipObjName.clear();
        d_impl->d_status->clear();
        d_impl->d_status->set(EVXA::BAD_STATUS, "getDmdActiveRobotEquipment() should be called with Diamond test executive only");
        return strEquipObjName;
}

EVXAStatus ProgramControl::getTestExecType(TestExecType& type) const
{ EvxaMutex mutexLock(evxaMutex);
    type = TestExecUtl;
	return EVXA::OK;
}

/*
Parameters:
    const std::string& filterType: Case insensitive, default filter to lookup and return.
            Example filter types:
                    "load"
                    "overlay"


    std::string& defaultFilter: On success, the default filter for the specified filter type.

Return:
    EVXAStatus: Pass fail status of the function.

example usage:

std::string l_filter("");

if (EVXAStatus::OK == getDefaultFileFilter("load",l_filter)) {
    // do something.
} 
*/

EVXAStatus ProgramControl::getDefaultFileFilter(const std::string& filterType, std::string& defaultFilter)
{ EvxaMutex mutexLock(evxaMutex); // logic somewhat copied from setProgramName(), added extra checks.
  // /vobs/ltx_sys/nic/dsp_cmds.c contains the filters.

    if ((NULL == d_impl) || (NULL == d_impl->nicif())) {
        d_impl->d_status->set(EVXA::NO_NICIF, "No nicif present");
	return (getStatus());
    }


    { // non-ima, agilliga, note, logically it would be easier if in non ima, m_ProgramControlSingleVec[0] would hold the pointer referenced by d_cxn.
        // the nicif class looks to follow the all lowercase, _ word seperation formating. 
        d_impl->nicif()->get_default_file_filter(filterType, defaultFilter, d_impl->sts());
    }

    return (getStatus());
}


static std::vector<std::string>U2EUDiagDirList;


static void U2EFindSubDirs(const std::string & currentPath, std::vector<std::string> &dirList)
{
    DIR *dir = opendir(currentPath.c_str());
    if (NULL == dir) return;

    struct dirent *dent = NULL;
    errno = 0;
    for (dent = readdir(dir); errno == EINTR || dent != NULL; errno = 0, dent = readdir(dir))
    {
	if (errno == EINTR) 
	{
	    //		printf ("########## readdir_r aborted, retrying \n");
	    errno = 0;
	    continue;
	}
	else if (errno != 0)
	    break;
	if (dent->d_name != NULL)
	{
	    if ((strcmp(dent->d_name, ".") != 0) && (strcmp(dent->d_name, "..") != 0))
	    {
		std::string newDir(currentPath);
		newDir += "/";
		newDir += dent->d_name;
		DIR *isDir = opendir(newDir.c_str());
		if (isDir != NULL) {
		    dirList.push_back(dent->d_name);
		    closedir(isDir);
		}
	    }
	}
    }
    closedir(dir);
}


static void U2EFindDiagPath(const std::string &currentDir, const std::string &diagName,  const EVX_DIGITAL_CRATE_TYPE digCrate, std::string &diagPath, std::vector<std::string> &dirList)
{
    
    if (dirList.size() <= 0) {
	U2EFindSubDirs(currentDir, dirList);	
    }
    
    // check in the current directory for diag
    std::string tempName(currentDir);
    tempName += diagName;
    int result = access(tempName.c_str(), F_OK);
    if (result == 0) { 
	// found the diag
	diagPath = tempName;
	return;	
    }

    // search in same directory under digCrates
    std::vector<std::string>noDigDir;
    std::vector<std::string> digDir;
    switch (digCrate) {
    case EVX_VX125:
	noDigDir.push_back("vx250");
	noDigDir.push_back("vx3");
	noDigDir.push_back("vx4");
	noDigDir.push_back("vx6");
	noDigDir.push_back("fx1");
	noDigDir.push_back("DNT");
	noDigDir.push_back("VX2");
	noDigDir.push_back("VX3");
	noDigDir.push_back("VX4");
	noDigDir.push_back("VX6");
	noDigDir.push_back("FX1");
	digDir.push_back("vx125/");
	break;
    case EVX_VX250:
	noDigDir.push_back("vx125");
	noDigDir.push_back("vx3");
	noDigDir.push_back("vx4");
	noDigDir.push_back("vx6");
	noDigDir.push_back("fx1");
	noDigDir.push_back("DNT");
	noDigDir.push_back("VX2");
	noDigDir.push_back("VX3");
	noDigDir.push_back("VX4");
	noDigDir.push_back("VX6");
	noDigDir.push_back("FX1");
	digDir.push_back("vx250/");
	break;
    case EVX_VX500:
	noDigDir.push_back("vx125");
	noDigDir.push_back("vx250");
	noDigDir.push_back("vx4");
	noDigDir.push_back("vx6");
	noDigDir.push_back("fx1");
	noDigDir.push_back("DNT");
	noDigDir.push_back("VX2");
	noDigDir.push_back("VX3");
	noDigDir.push_back("VX4");
	noDigDir.push_back("VX6");
	noDigDir.push_back("FX1");
	digDir.push_back("vx3/");
	break;
    case EVX_VX4:
    case EVX_VX5:
    case EVX_VX5_EPC:
	noDigDir.push_back("vx125");
	noDigDir.push_back("vx250");
	noDigDir.push_back("vx3");
	noDigDir.push_back("vx6");
	noDigDir.push_back("fx1");
	noDigDir.push_back("DNT");
	noDigDir.push_back("VX2");
	noDigDir.push_back("VX3");
	noDigDir.push_back("VX4");
	noDigDir.push_back("VX6");
	noDigDir.push_back("FX1");
	noDigDir.push_back("VX6");
	noDigDir.push_back("FX1");
	digDir.push_back("vx4/");
	break;
    case EVX_VX6:
	noDigDir.push_back("vx125");
	noDigDir.push_back("vx250");
	noDigDir.push_back("vx3");
	noDigDir.push_back("vx4");
	noDigDir.push_back("fx1");
	noDigDir.push_back("DNT");
	noDigDir.push_back("VX2");
	noDigDir.push_back("VX3");
	noDigDir.push_back("VX4");
	noDigDir.push_back("VX6");
	noDigDir.push_back("FX1");
	noDigDir.push_back("VX6");
	noDigDir.push_back("FX1");
	digDir.push_back("vx6/");
	digDir.push_back("fx1/");	
	break;
    case EVX_FX1:
	noDigDir.push_back("vx125");
	noDigDir.push_back("vx250");
	noDigDir.push_back("vx3");
	noDigDir.push_back("vx4");
	noDigDir.push_back("vx6");
	noDigDir.push_back("DNT");
	noDigDir.push_back("VX2");
	noDigDir.push_back("VX3");
	noDigDir.push_back("VX4");
	noDigDir.push_back("VX6");
	noDigDir.push_back("FX1");
	noDigDir.push_back("VX6");
	noDigDir.push_back("FX1");
	digDir.push_back("fx1/");	
	digDir.push_back("vx6/");
	break;
    default:
	noDigDir.push_back("vx125");
	noDigDir.push_back("vx250");
	noDigDir.push_back("vx3");
	noDigDir.push_back("vx4");
	noDigDir.push_back("vx6");
	noDigDir.push_back("fx1");
	noDigDir.push_back("DNT");
	noDigDir.push_back("VX2");
	noDigDir.push_back("VX3");
	noDigDir.push_back("VX4");
	noDigDir.push_back("VX6");
	noDigDir.push_back("FX1");
	noDigDir.push_back("VX6");
	noDigDir.push_back("FX1");
    }
    int ddsize = digDir.size();
    for(int ii=0; ii<ddsize; ii++)
    if (digDir.size() > 0) {
	tempName = currentDir;
	tempName += digDir[ii];
	tempName += diagName;
	result = access(tempName.c_str(), F_OK);
	if (result == 0) { 
	    // found the diag
	    diagPath = tempName;
	    return;	
	}
    }

    // search all other dirs that are not dig crate related
    int dsize = dirList.size();
    int nsize = noDigDir.size();
    for (int ii=0; ii<dsize; ii++) {
	bool noLook = false;
	for (int jj=0; jj<nsize; jj++) {
	    if (dirList[ii].compare(noDigDir[jj]) == 0) {
		noLook = true;
		break;
	    }
	}
	if (false == noLook) {
	    tempName = currentDir;
	    tempName += dirList[ii];
	    tempName += "/";
	    tempName += diagName;
	    result = access(tempName.c_str(), F_OK);
	    if (result == 0) { 
		// found the diag
		diagPath = tempName;
		return;	
	    }
	}	    
    }
    // didn't find diag
    diagPath = "";
}

static EVXAStatus epcfindDiagPath(const std::string& diagName, const EVX_DIGITAL_CRATE_TYPE digCrate, std::string& diagPath)
{
    if (diagName.size() <= 0) return EVXA::ILLEGAL_VAL;

    bool foundDiag = false;

    // Check if the given diag name is in the unison build
    const char *ltxHome = getenv("LTXHOME");
    const char *diagHome = "diagnostics";
    if (!ltxHome)
        ltxHome = "/ltx";

    std::string tempDir(ltxHome);
    tempDir += "/";
    tempDir += diagHome;
    tempDir += "/";
  
    const char *ext = ".una";
    std::string newName(diagName);
    newName += ext;
    U2EFindDiagPath(tempDir, newName, digCrate, diagPath, U2EUDiagDirList);
    if (diagPath.compare("") != 0) {
	foundDiag = true;
    }
    
    if (false == foundDiag) {
	diagPath = ltxHome;
	diagPath += "/";
	diagPath += diagName;
	diagPath += ".una(.eva)";
	return EVXA::FILE_NOT_FOUND;
    }

    return EVXA::OK;
}

EVXAStatus ProgramControl::findDiagPath(const std::string& diagName,  const EVX_DIGITAL_CRATE_TYPE digCrate, std::string& diagPath)
{ EvxaMutex mutexLock(evxaMutex);
    // Let U2E do the work this.
    EVXAStatus rslt = epcfindDiagPath(diagName, digCrate, diagPath);
    if (rslt == EVXA::ILLEGAL_VAL) {
	d_impl->d_status->set(EVXA::ILLEGAL_VAL, "ProgramControl::findDiagPath() diagName is empty");
    }
    else if (rslt == EVXA::FILE_NOT_FOUND)
	d_impl->d_status->set(EVXA::FILE_NOT_FOUND, "ProgramControl::findDiagPath() diag not found");
    
    return (getStatus());

}


//-h- int ProgramControl::isProgramLoadDone() 
// 
// 
//
bool ProgramControl::isProgramLoadDone()
{ EvxaMutex mutexLock(evxaMutex);
    bool result = false;

    {
        if (isProgramLoaded()) {
            EVX_LOAD_STATUS load_status = EVX_LOAD_NO_INFO;
            char *load_status_string = NULL;
            d_impl->nicif()->get_program_load_status(load_status,
                                load_status_string,
                                d_impl->sts());
            if (EVX_LOAD_SUCCEEDED == load_status)
                result = true;

            if (load_status == EVX_LOAD_NO_INFO)
                {
                d_impl->d_status->set(EVXA::LOAD_FAILED,
                                    "Timed out waiting for confirmation of load");
                }

            if (load_status == EVX_LOAD_FAILED)
                {
                d_impl->d_status->set(EVXA::LOAD_FAILED, "%s", load_status_string);
                }
            if (load_status_string)
                delete[] load_status_string;
        }
    }
    return result;
}
    
//------------------------------------------------------------------------------
EVX_GemStatus ProgramControl::gemGetStatus()
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemStatus result = EVX_GEM_NOCONNECT;
    if (d_impl->gemClient())
	d_impl->d_gem->GetStatus(result, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"gemGetStatus: cannot connect to gem.\n");
    return result;
}

//------------------------------------------------------------------------------
EVX_GemStatus ProgramControl::gemGetRecipeList(std::vector<std::string> &recipeList)
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemStatus result = EVX_GEM_NOCONNECT;
    if (d_impl->gemClient())
	d_impl->d_gem->GetRecipeList(recipeList, result, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"gemGetRecipeList: cannot connect to gem.\n");
    return result;
}

//------------------------------------------------------------------------------
EVX_GemStatus ProgramControl::gemUploadRecipe(const std::string &pcPPID)
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemStatus result = EVX_GEM_NOCONNECT;
    if (d_impl->gemClient())
	d_impl->d_gem->UploadRecipe(pcPPID, result, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"gemUploadRecipe: cannot connect to gem.\n");
    return result;
}

//------------------------------------------------------------------------------
EVX_GemStatus ProgramControl::gemDownloadRecipe(const std::string &pcPPID)
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemStatus result = EVX_GEM_NOCONNECT;
    if (d_impl->gemClient())
	d_impl->d_gem->DownloadRecipe(pcPPID, result, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"gemDownloadRecipe: cannot connect to gem.\n");
    return result;
}

//------------------------------------------------------------------------------
EVX_GemStatus ProgramControl::gemCreateRecipe(const std::string &pcPPID, const std::string &pcPPBody)
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemStatus result = EVX_GEM_NOCONNECT;
    if (d_impl->gemClient())
	d_impl->d_gem->CreateRecipe(pcPPID, pcPPBody, result, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"gemCreateRecipe: cannot connect to gem.\n");
    return result;
}

//------------------------------------------------------------------------------
EVX_GemStatus ProgramControl::gemDeleteRecipe(const std::string &pcPPID)
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemStatus result = EVX_GEM_NOCONNECT;
    if (d_impl->gemClient())
	d_impl->d_gem->DeleteRecipe(pcPPID, result, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"gemDeleteRecipe: cannot connect to gem.\n");
    return result;
}

//------------------------------------------------------------------------------
EVX_GemStatus ProgramControl::gemLoadRecipe(const std::string &pcPPID)
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemStatus result = EVX_GEM_NOCONNECT;
    if (d_impl->gemClient())
	d_impl->d_gem->LoadRecipe(pcPPID, result, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"gemLoadRecipe: cannot connect to gem.\n");
    return result;
}

#if 0
//------------------------------------------------------------------------------
EVX_GemStatus ProgramControl::gemSelectRecipe(const std::string &pcPPID, const std::string &strPath)
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemStatus result = EVX_GEM_NOCONNECT;
    if (d_impl->gemClient())
	d_impl->d_gem->SelectRecipe(pcPPID, strPath, result, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"gemSelectRecipe: cannot connect to gem.\n");
    return result;

}
#endif

//------------------------------------------------------------------------------
EVX_GemStatus ProgramControl::gemOpenRecipe(const std::string &pcPPID, std::string &strPath)
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemStatus result = EVX_GEM_NOCONNECT;
    if (d_impl->gemClient())
	d_impl->d_gem->OpenRecipe(pcPPID, strPath, result, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"gemOpenRecipe: cannot connect to gem.\n");
    return result;
}

//------------------------------------------------------------------------------
EVX_GemStatus ProgramControl::gemCloseRecipe(const std::string &pcPPID, const std::string &strPath)
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemStatus result = EVX_GEM_NOCONNECT;
    if (d_impl->gemClient())
	d_impl->d_gem->CloseRecipe(pcPPID, strPath, result, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"gemCloseRecipe: cannot connect to gem.\n");
    return result;
}

//------------------------------------------------------------------------------
EVX_GemLinkState ProgramControl::gemGetLinkState()
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemLinkState result = EVX_linkNoConnect;
    if (d_impl->gemClient())
	d_impl->d_gem->GetLinkState(result, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"gemGetLinkState: cannot connect to gem.\n");
    return result;
}

//------------------------------------------------------------------------------
EVX_GemLinkState ProgramControl::gemGetDefaultLinkState()
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemLinkState result = EVX_linkNoConnect;
    if (d_impl->gemClient())
	d_impl->d_gem->GetDefaultLinkState(result, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"gemDefaultGetLinkState: cannot connect to gem.\n");
    return result;
}

//------------------------------------------------------------------------------
EVX_GemControlState ProgramControl::gemGetControlState()
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemControlState result = EVX_controlNoConnect;
    if (d_impl->gemClient())
	d_impl->d_gem->GetControlState(result, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"gemGetControlState: cannot connect to gem.\n");
    return result;
}

//------------------------------------------------------------------------------
EVX_GemControlState ProgramControl::gemGetDefaultControlState()
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemControlState result = EVX_controlNoConnect;
    if (d_impl->gemClient())
	d_impl->d_gem->GetDefaultControlState(result, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"gemGetDefaultControlState: cannot connect to gem.\n");
    return result;
}

//------------------------------------------------------------------------------
EVX_GemSpoolState ProgramControl::gemGetSpoolState()
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemSpoolState result = EVX_spoolNoConnect;
    if (d_impl->gemClient())
	d_impl->d_gem->GetSpoolState(result, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"gemGetSpoolState: cannot connect to gem.\n");
    return result;

}

//------------------------------------------------------------------------------
EVX_GemStatus ProgramControl::gemSetLinkState(bool blEnabled)
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemStatus result = EVX_GEM_NOCONNECT;
    if (d_impl->gemClient())
	d_impl->d_gem->SetLinkState(blEnabled, result, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"gemSetLinkState: cannot connect to gem.\n");
    return result;
}

//------------------------------------------------------------------------------
EVX_GemStatus ProgramControl::gemSetDefaultLinkState(bool blEnabled)
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemStatus result = EVX_GEM_NOCONNECT;
    if (d_impl->gemClient())
	d_impl->d_gem->SetDefaultLinkState(blEnabled, result, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"gemSetDefaultLinkState: cannot connect to gem.\n");
    return result;
}

//------------------------------------------------------------------------------
EVX_GemStatus ProgramControl::gemSetControlState(EVX_GemControlState controlState)
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemStatus result = EVX_GEM_NOCONNECT;
    if (d_impl->gemClient())
	d_impl->d_gem->SetControlState(controlState, result, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"gemSetControlState: cannot connect to gem.\n");
    return result;
 }

//------------------------------------------------------------------------------
EVX_GemStatus ProgramControl::gemSetDefaultControlState(EVX_GemControlState controlState)
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemStatus result = EVX_GEM_NOCONNECT;
    if (d_impl->gemClient()) 
	d_impl->d_gem->SetDefaultControlState(controlState, result, d_impl->sts());
    else
	(d_impl->sts()).error(STS_ERROR,"gemSetDefaultControlState: cannot connect to gem.\n");
    return result;
}

//------------------------------------------------------------------------------
EVX_GemStatus ProgramControl::gemSendMsgToHost(const std::string &pcMessage)
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemStatus result = EVX_GEM_NOCONNECT;
    if (d_impl->gemClient())
	d_impl->d_gem->SendMsgToHost(pcMessage, result, d_impl->sts());
    else
	d_impl->d_status->set(EVXA::BAD_STATUS,"gemSendMsgToHost: cannot connect to gem.");
    return result;
}

//------------------------------------------------------------------------------
EVX_GemStatus ProgramControl::gemAckMsgReceived()
{ EvxaMutex mutexLock(evxaMutex);

    // This call goes directly to gem.  No need for ima or bridge exceptioning.

    EVX_GemStatus result = EVX_GEM_NOCONNECT;
    if (d_impl->gemClient())
	d_impl->d_gem->AckMsgReceived(result, d_impl->sts());
    else
	d_impl->d_status->set(EVXA::BAD_STATUS,"gemSAckMsgReceived: cannot connect to gem.");
    return result;
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::notifyGemRunning()
{ EvxaMutex mutexLock(evxaMutex);
	    if (d_impl->notifyClient())
		d_impl->d_notify->gemRunning( d_impl->sts());
	    else
		d_impl->d_status->set(EVXA::BAD_STATUS,"notifyGemRunning: cannot connect to notification.");	
    return( getStatus() );
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::notifyGemStateChange(const bool linkState, const bool controlState, const bool spoolState, const char *text_msg)
{ EvxaMutex mutexLock(evxaMutex);
	    if (d_impl->notifyClient())
		d_impl->d_notify->gemStateChange(linkState, controlState, spoolState, text_msg, d_impl->sts());
	    else
		d_impl->d_status->set(EVXA::BAD_STATUS,"notifyGemStateChange: cannot connect to notification.");	
    return( getStatus() );
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::notifyGemTerminalMessage(const std::string &pcMessage)
{ EvxaMutex mutexLock(evxaMutex);
	    if (d_impl->notifyClient())
		d_impl->d_notify->gemTerminalMessage( pcMessage, d_impl->sts());
	    else
		d_impl->d_status->set(EVXA::BAD_STATUS,"notifyGemTerminalMessage: cannot connect to notification.");	
    return( getStatus() );
}

//------------------------------------------------------------------------------
bool ProgramControl::registerRecipeExtension(const std::string &ext_text)
{ EvxaMutex mutexLock(evxaMutex);
    d_impl->d_status->set(EVXA::BAD_STATUS,"registerRecipeExtension: API Not Supported.");	
    bool result = false;
    return result;
}

//------------------------------------------------------------------------------
bool ProgramControl::unregisterRecipeExtension()
{ EvxaMutex mutexLock(evxaMutex);
    d_impl->d_status->set(EVXA::BAD_STATUS,"unregisterRecipeExtension: API Not Supported.");	
    bool result = false;
 return result;
}

//------------------------------------------------------------------------------
EVX_RecipeExtensionState ProgramControl::validateRecipeExtension(const std::string &ext_text)
{ EvxaMutex mutexLock(evxaMutex);
    d_impl->d_status->set(EVXA::BAD_STATUS,"validRecipeExtension: API Not Supported.");
   EVX_RecipeExtensionState result = EVX_ExtensionNotDefined;
   return result;
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::notifyRecipeDecode(const std::string &ext_text, const std::string &recipe_text)
{ EvxaMutex mutexLock(evxaMutex);
    d_impl->d_status->set(EVXA::BAD_STATUS,"notifyRecipeDecode: API Not Supported.");
    return( getStatus() );
}    

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::notifyDecodedRecipe(const std::string &prog_name)
{ EvxaMutex mutexLock(evxaMutex);
    d_impl->d_status->set(EVXA::BAD_STATUS,"notifyDecodedRecipe: API Not Supported.");
    return( getStatus() );
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::notifyRecipeStatus(const std::string &status_text)
{ EvxaMutex mutexLock(evxaMutex);
    d_impl->d_status->set(EVXA::BAD_STATUS,"notifRecipeStatus(const std::string &status_text): API Not Supported.");
    return( getStatus() );
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::setWaferInformation(EVX_WAFER_UNIT unit, double wafer_size, double die_height, double die_width, double flat, unsigned int num_die)
{ EvxaMutex mutexLock(evxaMutex);

    clearStatus();

        {
	    d_impl->eal()->EAL_setWaferInformation(unit, wafer_size, die_height, die_width, flat, num_die, d_impl->sts());
        }
    return( getStatus() );
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::setSubstrateInformation(const char *substrate_type, EVX_SUBSTRATE_UNIT unit, double wafer_size, double die_height, double die_width, unsigned num_x_die, unsigned num_y_die, double flat, unsigned num_die, EVX_SUBSTRATE_ORIGIN origin)
{
    if (d_impl->d_cxn->d_impl->getTesterVersion() >= 1909)
    {
        clearStatus();
        TestExecType type;
        getTestExecType(type);
        if(type == TestExecDmd)
        {
            d_impl->d_status->clear();
            d_impl->d_status->set(EVXA::DMD_RI_UNKNOWN_ERROR, g_szNotApplicableForDmd);
        }
        else 
        {

            {
            d_impl->eal()->EAL_setSubstrateInformation(substrate_type, unit, wafer_size, die_height, die_width, num_x_die, num_y_die, flat, num_die, origin, d_impl->sts());
            }
        }
    }
    else
        d_impl->d_cxn->d_impl->d_status->set(EVXAStatus::NOT_EXIST, "ProgramControl::setSubstrateInformation is not supported under this version of Unison");

    return( getStatus() );
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::setWaferCenterDie(int x, int y)
{ EvxaMutex mutexLock(evxaMutex);

    clearStatus();

        {
	    d_impl->eal()->EAL_setWaferCenterDie(x, y, d_impl->sts());
        }
    return( getStatus() );
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::setWaferCoordDirection(bool left, bool up)
{ EvxaMutex mutexLock(evxaMutex);

    clearStatus();

        {
	    d_impl->eal()->EAL_setWaferCoordDirection(left, up, d_impl->sts());
        }
    return( getStatus() );
}


//------------------------------------------------------------------------------
EVXAStatus ProgramControl::setWaferFirstDie(int x, int y)
{ EvxaMutex mutexLock(evxaMutex);

    clearStatus();

        {
	    d_impl->eal()->EAL_setWaferFirstDie(x, y, d_impl->sts());
        }
    return( getStatus() );
}


//------------------------------------------------------------------------------
EVXAStatus ProgramControl::setWaferReferenceDie(int x, int y)
{ EvxaMutex mutexLock(evxaMutex);

    clearStatus();

        {
	    d_impl->eal()->EAL_setWaferReferenceDie(x, y, d_impl->sts());
        }
    return( getStatus() );
}

//------------------------------------------------------------------------------
EVX_QA_MODE ProgramControl::getQAMode()
{ EvxaMutex mutexLock(evxaMutex);
    EVX_QA_MODE rval = EVX_QA_INLINE;

        d_impl->eal()->EAL_getQAMode(rval, d_impl->sts());

    return rval;
}
//------------------------------------------------------------------------------
EVXAStatus ProgramControl::getPluginList(std::vector<std::string> &pluginList)
{
    if (d_impl->d_cxn->d_impl->getTesterVersion() >= 1709)
    {

        {
            d_impl->eal()->EAL_getPluginList(pluginList, d_impl->sts());
        }
    }
    else
        d_impl->d_cxn->d_impl->d_status->set(EVXAStatus::NOT_EXIST, "ProgramControl::getPluginList is not supported under this version of Unison");
    return ( getStatus() );
}
//------------------------------------------------------------------------------
EVXAStatus ProgramControl::setQAMode(EVX_QA_MODE mode)
{ EvxaMutex mutexLock(evxaMutex);

        d_impl->eal()->EAL_setQAMode(mode, d_impl->sts());

   return getStatus();
}

//------------------------------------------------------------------------------
unsigned ProgramControl::getQARetestCount()
{
   unsigned rval = 0;


        d_impl->eal()->EAL_getQARetestCount(rval, d_impl->sts());

    return rval;
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::setQARetestCount(unsigned retest_count)
{ 
    EvxaMutex mutexLock(evxaMutex);

        d_impl->eal()->EAL_setQARetestCount(retest_count, d_impl->sts());

   return getStatus();
}

//------------------------------------------------------------------------------
boolean ProgramControl::getSamplingEnable()
{ EvxaMutex mutexLock(evxaMutex);
    BOOL rval = TRUE;

        d_impl->eal()->EAL_getSamplingEnable(rval, d_impl->sts());

    return rval;
}

//------------------------------------------------------------------------------
boolean ProgramControl::getSamplingEnable(int test_number)
{ EvxaMutex mutexLock(evxaMutex);
    BOOL rval = TRUE;

        d_impl->eal()->EAL_getSamplingEnable(test_number, rval, d_impl->sts());

    return rval;
}


//------------------------------------------------------------------------------
EVXAStatus ProgramControl::setSamplingEnable(boolean enable)
{ EvxaMutex mutexLock(evxaMutex);

        d_impl->eal()->EAL_setSamplingEnable(enable, d_impl->sts());

   return getStatus();
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::setSamplingEnable(int test_number, boolean enable, int start_after, int interval)
{ EvxaMutex mutexLock(evxaMutex);

        d_impl->eal()->EAL_setSamplingEnable(test_number, enable, start_after, interval, d_impl->sts());

   return getStatus();
}


//------------------------------------------------------------------------------
int ProgramControl::getSamplingStartAfter(int test_number)
{ EvxaMutex mutexLock(evxaMutex);
    int rval = 0;

        d_impl->eal()->EAL_getSamplingStartAfter(test_number, rval, d_impl->sts());

    return rval;
}

//------------------------------------------------------------------------------
int ProgramControl::getSamplingInterval(int test_number)
{ EvxaMutex mutexLock(evxaMutex);
    int rval = 1;

        d_impl->eal()->EAL_getSamplingInterval(test_number, rval, d_impl->sts());

    return rval;
}
//------------------------------------------------------------------------------
boolean ProgramControl::getSkippingEnable()
{ EvxaMutex mutexLock(evxaMutex);
    BOOL rval = TRUE;

        d_impl->eal()->EAL_getSkippingEnable(rval, d_impl->sts());

    return rval;
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::setSkippingEnable(boolean enable)
{ EvxaMutex mutexLock(evxaMutex);

        d_impl->eal()->EAL_setSkippingEnable(enable, d_impl->sts());

   return getStatus();
}
//------------------------------------------------------------------------------
boolean ProgramControl::getSkipping(int test_number)
{ EvxaMutex mutexLock(evxaMutex);
    BOOL rval = TRUE;

        d_impl->eal()->EAL_getSkipping(test_number, rval, d_impl->sts());

    return rval;
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::setSkipping(int test_number, boolean enable)
{ EvxaMutex mutexLock(evxaMutex);

        d_impl->eal()->EAL_setSkipping(test_number, enable, d_impl->sts());

   return getStatus();
}

//------------------------------------------------------------------------------
std::vector<int> ProgramControl::getTestNumbers()
{ EvxaMutex mutexLock(evxaMutex);
  std::vector<int> rval;

        d_impl->eal()->EAL_getTestNumbers(rval, d_impl->sts());

    return rval;
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::notifyRecipeStatus(const EVX_RECIPE_PARSE_STATUS &status)
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->d_cxn->d_impl->getTesterVersion() >= 520)
    {
        // Not supporting bridge or IMA at this time.

        {
            if (d_impl->notifyCmdClient())
                d_impl->d_cmdnotify->RecipeStatus(status, d_impl->sts());
            else
                d_impl->d_status->set(EVXA::BAD_STATUS,"notifyRecipeStatus: cannot connect to notification.");	
        }
    }
    else
        d_impl->d_cxn->d_impl->d_status->set(EVXAStatus::NOT_EXIST, "ProgramControl::notifyRecipeStatus is not supported under this version of Unison");

    return( getStatus() );
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::BlockRobot()
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->d_cxn->d_impl->getTesterVersion() >= 520)
    {
        // Not supporting bridge or IMA at this time.

        {
            faprocSet("FaprocBlockRobot", "true");
            faprocInvoke("suspend");
        }
    }
    else
        d_impl->d_cxn->d_impl->d_status->set(EVXAStatus::NOT_EXIST, "ProgramControl::BlockRobot is not supported under this version of Unison");
    return( getStatus() );
}

//------------------------------------------------------------------------------
EVXAStatus ProgramControl::UnblockRobot()
{ EvxaMutex mutexLock(evxaMutex);
    if (d_impl->d_cxn->d_impl->getTesterVersion() >= 520)
    {
        // Not supporting bridge or IMA at this time.

        {
            faprocSet("FaprocBlockRobot", "false");
            faprocInvoke("start");
        }
    }
    else
        d_impl->d_cxn->d_impl->d_status->set(EVXAStatus::NOT_EXIST, "ProgramControl::UnblockRobot is not supported under this version of Unison");

    return( getStatus() );
}


//-h- EVXAStatus ProgramControl::setExpression(const char *exprName,
//                                             const char *exprValue) 
// 
//       *exprName  - Name of the expression
//       *exprValues - vector of per site expr values.  exprValues start at
//	              index 1 thru max number of selected sites + 1
// 
//
EVXAStatus ProgramControl::setExpression(const std::string &exprName,
                                         const std::vector<std::string> &exprValues)
{
    if (d_impl->d_cxn->d_impl->getTesterVersion() >= 1709)
    {
        EvxaMutex mutexLock(evxaMutex);

        {
        BOOL rpcStatus = TRUE;
        d_impl->eal()->EAL_set_expression(rpcStatus, exprName, exprValues,
                                        d_impl->sts());
        }
    }
    else
        d_impl->d_cxn->d_impl->d_status->set(EVXAStatus::NOT_EXIST, "ProgramControl::setExpression multisite is not supported under this version of Unison");

    return(getStatus());
}

//------------------------------------------------------------------------------
boolean ProgramControl::getProtectedProgram()
{
    BOOL rval = FALSE;
    if (d_impl->d_cxn->d_impl->getTesterVersion() >= 1909 && 
        d_impl->d_cxn->d_impl->getTesterBuildNumberCached() >= 179600)
    {
        EvxaMutex mutexLock(evxaMutex);

            d_impl->eal()->EAL_getProtectedProgram(rval, d_impl->sts());
    }
    return rval;
}

// end of file                  
