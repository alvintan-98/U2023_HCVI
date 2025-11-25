//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// EVXA.cxx  --
//
//	Revision History:
//
//      02-04-01  ming  LTXun20342: Changed restartTester() to check the exit
//                        status returned from restart_tester script.
//      02-01-16  ming  LTXun17141: EVXA::killTool() modified to kill for sure.
//      01-08-13  ming  LTXun16180: LTX_TESTER_TYPE replaced with TESTER.
//      00-12-22  vas   Added VX4 tester type.
//      99-04-27  alam  Fixed compiler warnings.
//      99-04-14  pal   Added setXLtxhome and getReleaseInfo()
//	98-12-16  alam  Rewrote restartTester()
// 
//////////////////////////////////////////////////////////////////////



#include <stdlib.h>

#include "include/util.h"
#include "include/strlib_subs.h"
#include "classlib/release_path.hxx"
#include "include/filename.hxx"
#include "mtplib/mtp_find_file.hxx"
#include "util/environment.h"
#include <mtplib/evx_arch_name.hxx>

//#include "include/tcif_sts.h"
#include "include/tc_sts.h"
#include "include/intp_sts.h"
#include "mtplib/evxLDLibPath.hxx"

#include "EVXAInternalStatus.hxx"
#include <sys/types.h>
#include "evxa/ProgramControl.hxx"
#include "cosmlib/file/FileUtil.h"
#include "cosmlib/process/ProcessInfo.h"

#include "evxa/MutexSupport.hxx"
#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>

using namespace std;

bool	LtxSoftwareUnitTest = false;		//	needed a stub
bool	LtxNoLogEventInUnitTest = false;	//	needed a stub

/***********************************************************
external functions
***********************************************************/
void evxInitEnvironment(const char *testerName, char *evxString = NULL); // In mtplib/envision_environment.cxx
const char * evxGetTargetName(char * homeName); // In mtplib/envision_environment.cxx
struct EVXA_i
{
public:
    EVXA_i() : d_headType(), d_ltxhome(), d_ltxpath(NULL), d_origLtxpath(NULL), d_fileLocation(), d_revision() { }
    static EVXAStatus appendLdLibraryPath();
    static EVXAStatus appendPath();
    
    static int s_envInit;
    HString d_headType;
    HString d_ltxhome;
    HString d_xLtxhome;
    char* d_ltxpath;
    char* d_origLtxpath;
    HString d_fileLocation;
    HString d_revision;
    HString d_buildNumber;
    int d_revsionNumber;
    static EVXAInternalStatus *s_status;
    static const char *s_defaultLogFile;
    static const char *s_codeString[];
    static const char *s_unknownStatusCode;
};

// wrappers to EVXA_i::methods - to be internally used by modules that cannot access EVXA_i directly
EVXAStatus appendPath() { return (EVXA_i::appendPath()); }
EVXAStatus appendLdLibraryPath() { return (EVXA_i::appendLdLibraryPath()); }

int EVXA_i::s_envInit = 0;
EVXAInternalStatus *EVXA_i::s_status = new EVXAInternalStatus;
const char *EVXA_i::s_defaultLogFile = "/dev/console";
const char *EVXA_i::s_codeString[] = {
    "EVXA::OK",
    "EVXA::UNKNOWN_COMMAND",
    "EVXA::BAD_REPLY",
    "EVXA::BAD_TC_DATA",
    "EVXA::BAD_INDEX",
    "EVXA::NOT_EXIST",
    "EVXA::NO_NICIF",
    "EVXA::CONNECT_NOT_ALLOW",
    "EVXA::CONNECTION_TIMEDOUT",
    "EVXA::CONNECTION_RESET",
    "EVXA::DEBUG_SESSION",
    "EVXA::FILE_NOT_OPEN",
    "EVXA::ILLEGAL_VAL",
    "EVXA::BAD_STATUS",
    "EVXA::MULT_PROGS",
    "EVXA::NEED_STRUCTURE",
    "EVXA::LOAD_FAILED",
    "EVXA::PROGRAM_LOADED",
    "EVXA::NO_PROGRAM_LOADED",
    "EVXA::SAVE_FAILED",
    "EVXA::PROGRAM_RUNNING",
    "EVXA::SET_SIGHANDLER_ERR",
    "EVXA::TC_IS_BOOTING",
    "EVXA::TC_IS_BUSY",
    "EVXA::TC_IS_DOWN",
    "EVXA::MODEVAR_NO_EXIST",
    "EVXA::UNIX_ERR",
    "EVXA::EVXIO_ERR",
    "EVXA::FILE_NOT_FOUND",
    "EVXA::FILE_NOT_EXECUTABLE",
    "EVXA::FORK_FAILED",
    "EVXA::RECONNECT_FAILED",
    "EVXA::NO_LTXHOME",
    "EVXA::UNKNOWN_TOOL",
    "EVXA::NO_WINDOW_ID",
    "EVXA::OBJECT_DOWN",
    "EVXA::NO_ENVIF",
    "EVXA::NAME_TOO_LONG",
    "EVXA::ILLEGAL_NULL_PTR",
    "EVXA::OUT_OF_MEMORY",
    "EVXA::NO_MV_NAME",
    "EVXA::UNKNOWN_MV_TYPE",
    "EVXA::NO_MODEVARS",
    "EVXA::NO_MV_VALUE",
    "EVXA::PARSE_ERROR",
    "EVXA::MV_TYPE_MISMATCH",
    "EVXA::INVALID_MV_DATA",
    "EVXA::CANNOT_SET_ARRAY",
    "EVXA::NO_LTX",
    "EVXA::PUTENV_FAILED",
    "EVXA::ILLEGAL_NOTIFICATION_SOCKET_ID",
    "EVXA::NOTIFICATION_REGISTRATION_FAILED",
    "EVXA::NOTIFICATION_UNREGISTRATION_FAILED",
    "EVXA::EXPRESSION_REGISTRATION_FAILED",
    "EVXA::EXPRESSION_UNREGISTRATION_FAILED",
    "EVXA::OBJECT_REGISTRATION_FAILED",
    "EVXA::OBJECT_UNREGISTRATION_FAILED",
    "EVXA::CANNOT_APPEND_VAR",
    "EVXA::KILL_FAILED",
    "EVXA::OPEN_FAILED",
    "EVXA::LOCKF_FAILED",
    "EVXA::POPEN_FAILED",
    "EVXA::UNLOAD_FAILED",
    "EVXA::FILE_NOT_READABLE",
    "EVXA::INVALID_PRINTER",
    "EVXA::NO_PRINTER_NAME",
    "EVXA::ILLEGAL_EXPR_VALUE",
    "EVXA::ILLEGAL_EXPR_TYPE",
    "EVXA::ILLEGAL_FAIL_ALARM",
    "EVXA::ILLEGAL_SAMPLE",
    "EVXA::NO_FILE_NAME",
    "EVXA::FOPEN_FAILED",
    "EVXA::SELECT_FAILED",
    "EVXA::SYSTEM_FAILED",
    "EVXA::NO_CLIENTS_CONNECTED",
    "EVXA::NO_SUCH_CLIENT",
    "EVXA::ILLEGAL_STREAM",
    "EVXA::ILLEGAL_OBJECT",
    "EVXA::TOO_FEW_ARGS",
    "EVXA::TESTER_NOT_RESET",
    "EVXA::TESTER_MEMORY_NOT_CLEARED",
    "EVXA::UNKNOWN_DISPLAY_MODE_TYPE",
    "EVXA::UNKNOWN_FILTER_TYPE",
    "EVXA::BAD_CLIENT_NAME",
    "EVXA::FILE_EXISTS",
    "EVXA::BACKUP_OK",
    "EVXA::BACKUP_FAILED",
    "EVXA::NO_DATAVIEWER",
    "EVXA::SUNTC_NOT_RUN",
    "EVXA::ABORT_LOAD_FAILED",
    "EVXA::PROGRAM_NOT_READY",
    "EVXA::DMD_RI_NOT_CONNECTED",
    "EVXA::DMD_RI_SOCKET_ERROR",
    "EVXA::DMD_RI_CONNECTION_LOST",
    "EVXA::DMD_RI_TEST_EXECUTIVE_ERROR",
    "EVXA::DMD_RI_CONNECTION_REFUSED",
    "EVXA::DMD_RI_HOST_RESOLVE_ERROR",
    "EVXA::DMD_RI_FORK_ERROR",
    "EVXA::DMD_RI_INVALID_ARGUMENT",
    "EVXA::DMD_RI_UNKNOWN_ERROR",
    "EVXA::CONNECTION_REFUSED",
    "EVXA::IMA_CONFIGURATION_FAILED",
    "EVXA::IMA_CHECK_VERSIONS_FAILED",
    "EVXA::IMA_VERSIONS_INCOMPATIBLE",
    "EVXA::IMA_UNABLE_GET_MOD_SW_VER",
    "EVXA::IMA_CUR_VER_EMPTY",
    "EVXA::IMA_STATE_NOTIF_THREAD_FAILED",
    "EVXA::IMA_EVXIO_STREAMS_CLIENT_THREAD_FAILED",
    "EVXA::IMA_DATALOG_FILTER_MISMATCH",
    "EVXA::UNSUPPORTED_LEGACY_COMMAND",
    "EVXA::START_BLOCKED",
    "EVXA::COMMAND_NOTIFICATION_REGISTRATION_FAILED",
    "EVXA::COMMAND_NOTIFICATION_UNREGISTRATION_FAILED",
    "EVXA::LAST",
    0
};
const char *EVXA_i::s_unknownStatusCode = "Unknown Status Code";


//-h- EVXAStatus EVXA_i::appendLdLibraryPath() 
//
// 
//  Append LD_LIBRARY_PATH with $LTXHOME/lib and $LTXHOME/sun4/customer/lib
//  if they're not already in the variable.
//
// Notes: Under Solaris 5.8, the limitation on the size of an environment
// has been removed.  Since now both ksh and csh (or tcsh) shells now do not
// restrict the shell environment size, we do not need to check for the size
// of the environment to be modified.
EVXAStatus EVXA_i::appendLdLibraryPath()
    {
       const char* testerName = getenv( "LTX_TESTER" );
       const char* ltxHome = getenv( "LTXHOME" );
       if( !ltxHome ) ltxHome = "/ltx";

       EVXA::clearStatus();

       const char* err = settingEnVisionLDLibraryPath( ltxHome,
                                                       EVXA::getTesterType( testerName ));

       if( err && err[0] )
          EVXA_i::s_status->set( EVXA::PUTENV_FAILED, "%s", err );
    
       return (EVXA::getStatus());
    }


//-h- EVXAStatus EVXA_i::appendPath() 
// 
//  Note: This method should be called after EVXA::initEnv().
//
// Notes: Under Solaris 5.8, the limitation on the size of an environment
// has been removed.  Since now both ksh and csh (or tcsh) shells now do not
// restrict the shell environment size, we do not need to check for the size
// of the environment to be modified.
EVXAStatus EVXA_i::appendPath()
    {
    const char *dft_ltx_home = "/opt/ltx/ltx_os";
    const char *dft_ltx = "/opt/ltx";
    const char *ltx_home = EVXA::getLtxhome();
    char *ltx = getenv("LTX");    
    const char* testerName = getenv("LTX_TESTER");
    const char *tester_type = EVXA::getTesterType(testerName); // always returns a valid string    
    char* target_name = getenv("TARGET_NAME");
    
    if (!ltx_home)
        ltx_home = dft_ltx_home;
    
    if (!ltx)
        ltx = (char *) dft_ltx;

    EVXA::clearStatus();
    std::string pathEnv = getenv("PATH") ?: "";
    std::string path = LTXC::Cosmos::FileUtil::updatePathForRelease(pathEnv, ltx_home);
    // Parse the path environment into individual pieces
    std::set<std::string> pathList;
    std::istringstream iss(path);
    for (std::string part{}; std::getline(iss, part, ':'); pathList.insert(part))
        ;

    char path_to_add[MAXPATHLEN]; // buffer to hold paths to be added to $PATH if not already included
    
    // Check for xterm (and others?) in /usr/openwin/bin.
    strcpy(path_to_add, "/usr/X11R6/bin");
    if (pathList.count(path_to_add) == 0)
        {
        path += ":";
        path += path_to_add;
        }
    
    // Check for who and basename (and others?) in /bin and in /usr/bin
    // Note: In Sun OS, /bin is a soft link to /usr/bin.
    //       In Linux OS, /bin and /usr/bin are two separate directories.
    strcpy(path_to_add, "/bin");
    if (pathList.count(path_to_add) == 0)
        {
        path += ":";
        path += path_to_add;
        }

    strcpy(path_to_add, "/usr/bin");
    if (pathList.count(path_to_add) == 0)
        {
        path += ":";
        path += path_to_add;
        }

    // Check for Adobe Acroread tool
    strcpy(path_to_add, "/usr/local/Adobe/Acrobat7.0/bin");
    if (pathList.count(path_to_add) == 0)
        {
        path += ":";
        path += path_to_add;
        }
    
    // Append these paths to ltxpath:
    //  $LTXHOME/com
    //  $LTXHOME/customer/bin/$TESTER
    //  $LTXHOME/customer/bin
    //  $LTXHOME/cmd
    //  $LTXHOME/scripts
    //  $LTX/bin
    // Check for the cadence bins in $LTXHOME/com.
    sprintf(path_to_add, "%s/com", ltx_home);
    if (pathList.count(path_to_add) == 0)
        { 
        path += ":";
        path += path_to_add;
        }
    
    // Check for the cadence bins in $LTXHOME/customer/bin/$TESTER
    sprintf(path_to_add, "%s/customer/bin/%s", ltx_home, tester_type);
    if (pathList.count(path_to_add) == 0)
        { 
        path += ":";
        path += path_to_add;
        }
    
    // Check for the cadence bins in $LTXHOME/customer/bin
    sprintf(path_to_add, "%s/customer/bin", ltx_home);
    if (pathList.count(path_to_add) == 0)
        { 
        path += ":";
        path += path_to_add;
        }
    
    // Check for the cadence bins in $LTXHOME/cmd
    sprintf(path_to_add, "%s/cmd", ltx_home);
    if (pathList.count(path_to_add) == 0)
        { 
        path += ":";
        path += path_to_add;
        }
    
    // Check for the cadence bins in $LTXHOME/scripts
    sprintf(path_to_add, "%s/scripts", ltx_home);
    if (pathList.count(path_to_add) == 0)
        { 
        path += ":";
        path += path_to_add;
        }
    
    // Check for the cadence bins in $LTX/bin
    sprintf(path_to_add, "%s/bin", ltx);
    if (pathList.count(path_to_add) == 0)
        { 
        path += ":";
        path += path_to_add;
        }
    if (path != getenv("PATH"))
        {
        // Use setenv to set the variable until the process exits, let setenv deal with allocation
        if (setenv("PATH",path.c_str(),1))
            {
            EVXA_i::s_status->set(EVXA::PUTENV_FAILED, "putenv() failed for PATH.");
            return (EVXA::getStatus());
            }
        }
    
    return (EVXA::getStatus());
    }


EVXA_i *EVXA::s_this = new EVXA_i;

//-h- const char *EVXA::codeString(EVXACode code) 
// 
//       code - The EVXACode to get the string for.
//
// Returns a string for the status code, so passing in the enum value
//  EVXA::OK would return "EVXA::OK".
//
// Returns "Unknown Status Code" for unknown codes.
//
const char *EVXA::codeString(EVXAStatus code)
    { EvxaMutex mutexLock(evxaMutex);
    if ((code >= EVXA::OK) && (code <= EVXA::LAST))
        {
        return (EVXA::s_this->s_codeString[code]);
        }
    return (EVXA::s_this->s_unknownStatusCode);
    }


//-h- const char *EVXA::getTesterType(const char *testerName, int testerDir) 
// 
//       *testerName - Name of the tester in question (future use)
//        testerDir  - specify whether to get the tester directory or tester type
//
//  Returns either the tester directory where enVision executives reside
//  or the tester type (i.e. D50, DNT, ...) based on the tester name
//  passed in and the switch testerDir.
//  if testerDir == 1 or any number <> 0: returns the tester directory (default)
//  else if testerDir == 0: returns the actual tester type
//  Currently this checks for $TESTER 
//  and if it is not set, then it is looked up from the user_config file.
//
const char *EVXA::getTesterType(const char *testerName, int testerDir)
    { EvxaMutex mutexLock(evxaMutex);
		return "FX1";		// Unison abandoned the tester type but was implemented in the FX1 tester type
    }
    
    
//-h- const char *EVXA::getHeadType(const char *testerName) 
// 
//       *testerName -
// 
//
const char *EVXA::getHeadType(const char *testerName, int head)
    { EvxaMutex mutexLock(evxaMutex);

    if (EVXA::initEnv() != EVXA::OK)
        {
        return (EVXA::s_this->d_headType);
        }
    
    char file[MAXPATHLEN];
					// first look in the Unison directory
    sprintf(file,"%s/testers/%s/unison_pwrup/user_config",
            EVXA::s_this->d_ltxhome.data(),
            testerName);

    FILE *fp = fopen(file, "r");

    if (!fp)				// default to the enVision directory
        {
        sprintf(file,"%s/testers/%s/pwrup/user_config",
            EVXA::s_this->d_ltxhome.data(),
            testerName);

        fp = fopen(file, "r");
        }

    if (!fp)
        {
        EVXA::s_this->s_status->set(EVXA::FOPEN_FAILED,
                                    "Could not open %s for read", file);
        return (EVXA::s_this->d_headType);
        }

    char buf[MAX_INPUT]="";
    char crateHead[] = "CRATE TH:";
    char headStr[MAX_INPUT]="";
    sprintf(headStr, "-head %d", head);
    char headType[MAX_INPUT]="";

    while (fgets(buf, MAX_INPUT, fp) != 0)
        {
        if (strstr(buf, crateHead))
            {
            // Check the head number.
            if (strstr(buf, headStr))
                {
                // Pull out the head type.
                char *headTypeLoc = strstr(buf, "TH_") + 3;
                EVXA::s_this->d_headType = strncpy(headType, headTypeLoc, 2);
                break;
                }
            }
        }
    
    fclose(fp);

    return (EVXA::s_this->d_headType);
    }


//-h- EVXAStatus EVXA::initEnv(int force) 
// 
//       force -
// 
//
EVXAStatus EVXA::initEnv(int force)
    { EvxaMutex mutexLock(evxaMutex);
    EVXA::clearStatus();
     
    // If we're not forcing and we've done this before, don't do it again.
    if ((!force) && (EVXA::s_this->s_envInit))
        {
        return (EVXA::getStatus());
        }

    int myLtx = 0;
    
    // If $LTX is not set, initialize it to /opt/ltx.
    const char *ltx = getenv("LTX");
    if (!ltx)
        {
        ltx = "/opt/ltx";

        // Allow for MAXPATHLEN and "LTX=".
        static char ltxVar[MAXPATHLEN+4];
        strcpy(ltxVar, "LTX=");
        strcat(ltxVar, ltx);
        if (putenv(ltxVar))
            {
            EVXA::s_this->s_status->set(EVXA::PUTENV_FAILED, "failed to set $LTX.");
            return (EVXA::getStatus());
            }
        }

    // Note: Important: If the tester name is not specified (in $LTX_TESTER) yet,
    // we cannot determine the actual tester type and therefore all the settings
    // will not be correct.  In this case, we will still initialize the environments
    // using default tester type = DNT but will not set the flag s_envInit to true
    // to allow re-initialization next time.
    const char *testerName = getenv("LTX_TESTER");
    //if (!testerName) // if no tester name is given yet, don't initialize to avoid incorrect settings!
    //    {
    //    return (EVXA::getStatus());
    //    }
        
    const char* testerType = getTesterType(testerName);
    
    //put the TESTER env variable because evxGetTesterType does not do that anymore
    static char tester_env[32] = "";
    sprintf(tester_env, "TESTER=%s", testerType);
    if (putenv(tester_env) != 0)
        {
	EVXA::s_this->s_status->set(EVXA::PUTENV_FAILED, "failed to set $TESTER.");
	return (EVXA::getStatus());
        }

    // If $LTXHOME is not set, initialize it to the full path name of
    //  $LTX/ltx_os.
    const char *ltxhome = getenv("LTXHOME");
    if (!ltxhome)
        {
        // Set LTXHOME based on the release name and tester type.
        // Do not call setLtxhome because it will call initEnv() again!

        std::string releaseName = LTXC::Cosmos::FileUtil::getTargetName();
        std::string buildNumber = LTXC::Cosmos::FileUtil::getReleaseDefaultBuildNumber(releaseName);
        ltxhome = EVXA::setLtxhome(releaseName.c_str(), nullptr, buildNumber.c_str());
        }
    
    // Lets call evxInitEnvironment() to initialize enVision environments
    evxInitEnvironment(testerName);

    // Set up $PATH to include neccessary enVision paths
    EVXA_i::appendPath();
    
    // Append these paths to ltxpath:
    //  $LTXHOME/com
    //  $LTXHOME/customer/valgrind/scripts
    //  $LTXHOME/customer/bin/$TESTER
    //  $LTXHOME/customer/bin
    //  $LTXHOME/cmd
    //  $LTXHOME/scripts
    //  $LTX/bin
    char ltxpath[MAXPATHLEN] = "\0";
    sprintf(ltxpath, "%s/com", ltxhome);
    EVXA::setLtxpath(ltxpath, PATH_APPEND_ORIG); // important: append to the original PATH
    sprintf(ltxpath, "%s/customer/valgrind/scripts", ltxhome);
    EVXA::setLtxpath(ltxpath, PATH_APPEND);
    sprintf(ltxpath, "%s/customer/bin/%s", ltxhome, testerType);
    EVXA::setLtxpath(ltxpath, PATH_APPEND);
    sprintf(ltxpath, "%s/customer/bin", ltxhome);
    EVXA::setLtxpath(ltxpath, PATH_APPEND);
    sprintf(ltxpath, "%s/cmd", ltxhome);
    EVXA::setLtxpath(ltxpath, PATH_APPEND);
    sprintf(ltxpath, "%s/scripts", ltxhome);
    EVXA::setLtxpath(ltxpath, PATH_APPEND);
    sprintf(ltxpath, "%s/bin", ltx);
    EVXA::setLtxpath(ltxpath, PATH_APPEND);
        
    // Set the flag to done.
    if (testerName) // set the flag if the above settings were done on a valid tester
        EVXA::s_this->s_envInit = 1;

    return (EVXA::getStatus());
    }


//-h- const char *EVXA::setXLtxhome(const char *releaseName,
//                                 const char *testerType) 
// 
//       *releaseName - A release name, as it appears in the ltx release tree.
//       *testerType  - The type of the tester (i.e. D50, DNT, etc ...).
//
//  Returns the XLTXHOME xwindows variable after attempting to set it based
//  on the release name and the tester type passed in.  If the variable
//  could not be set for some reason, the current value of the variable is
//  returned.  If the variable is not set, the empty string is returned.
//
const char *EVXA::setXLtxhome(const char *releaseName, const char *testerType)
    { EvxaMutex mutexLock(evxaMutex);

    EVXA::clearStatus();
    
    // Get $LTX and error if it's not set.
    char *ltx = getenv("LTX");
    if (!ltx)
        {
        EVXA::s_this->s_status->set(EVXA::NO_LTX,
                                   "LTX environment variable is not set.");
        return (0);
        }
    
    // Construct $LTXHOME based on $LTX and input values.
    HString xLtxhome;
    xLtxhome  = ltx;
    xLtxhome += "/releases/";
    xLtxhome += releaseName;
    xLtxhome += "/";
    xLtxhome += testerType;

    EVXA::s_this->d_xLtxhome = xLtxhome.data();

    return (EVXA::s_this->d_xLtxhome);
    }


//-h- const char *EVXA::setLtxhome(const char *releaseName,
//                                 const char *testerType) 
// 
//       *releaseName - A release name, as it appears in the ltx release tree.
//       *testerType  - The type of the tester (i.e. D50, DNT, etc ...).
//
// Returns the LTXHOME environment variable after attempting to set it based
//  on the release name and the tester type passed in.  If the variable
//  could not be set for some reason, the current value of the variable is
//  returned.  If the variable is not set, the empty string is returned.
//
const char *EVXA::setLtxhome(const char *releaseName, const char *)
{
    std::string buildNumber = LTXC::Cosmos::FileUtil::getReleaseDefaultBuildNumber(releaseName);
    return setLtxhome(releaseName, nullptr, buildNumber.empty() ? nullptr : buildNumber.c_str());
}

const char *EVXA::setLtxhome(const char *releaseName, const char *, const char *buildNumber)
{ EvxaMutex mutexLock(evxaMutex);

    EVXA::clearStatus();

    if (!releaseName)
    {
        EVXA::s_this->s_status->set(EVXA::NO_LTX,
                                   "releaseName parameter is not set.");
        return (0);
    }
    
    // Get $LTX and error if it's not set.
    char *ltx = getenv("LTX");
    if (!ltx)
        {
        EVXA::s_this->s_status->set(EVXA::NO_LTX,
                                   "LTX environment variable is not set.");
        return (0);
        }
     
    std::string ltxhome = LTXC::Cosmos::FileUtil::getReleaseArchPath(releaseName, buildNumber ?: "");
        
    if (buildNumber && buildNumber[0])
    {
        if (setenv("UTL_TPRA_BUILD_NUMBER", buildNumber, 1))
        {
            EVXA::s_this->s_status->set(EVXA::PUTENV_FAILED,
                                    "setenv() failed for UTL_TPRA_BUILD_NUMBER.");
            return (0);
        }
    }
    else
        unsetenv("UTL_TPRA_BUILD_NUMBER");
        
    // Set $LTXHOME.
    // Allow for MAXPATHLEN and "LTXHOME=".
    static char ltxhomeVar[MAXPATHLEN+8];
    strcpy(ltxhomeVar, "LTXHOME=");
    strcat(ltxhomeVar, ltxhome.c_str());
    if (putenv(ltxhomeVar))
        {
        EVXA::s_this->s_status->set(EVXA::PUTENV_FAILED,
                                   "putenv() failed for LTXHOME.");
        return (0);
        }

    // Force the enviroment variables to be reset.
    if (EVXA::initEnv(1) != EVXA::OK)
        {
        // There's nothing to do at this point, the status has already been
        //  set.
        }
    
    EVXA::s_this->d_ltxhome = ltxhome.data(); // 95700 05-07-2005 MEM

    return (EVXA::s_this->d_ltxhome);
    }


//-h- const char *EVXA::getLtxhome() 
// 
// Returns the LTXHOME environment variable.  If the variable is not set,
//  the empty string is returned.
//
const char *EVXA::getLtxhome()
    { EvxaMutex mutexLock(evxaMutex);

    EVXA::s_this->d_ltxhome = getenv("LTXHOME");
    return (EVXA::s_this->d_ltxhome);
    }


//-h- const char *EVXA::setLtxpath(const char *pathList, PATH_MODIFY mod) 
// 
//       *pathList -
//       mod       -
// 
//
const char *EVXA::setLtxpath(const char *pathList, PATH_MODIFY mod)
    { EvxaMutex mutexLock(evxaMutex);
    
    EVXA::clearStatus();
    
    std::string oldLtxpath = LTXC::Cosmos::FileUtil::updatePathForRelease(getLtxpath() ?: "", getLtxhome());
    std::vector<std::string> paths;
    std::stringstream s_stream(oldLtxpath); //create string stream from the string
    while(s_stream.good()) {
      std::string substr;
      std::getline(s_stream, substr, ':'); //get first string delimited by comma
      paths.push_back(substr);
    }

    if (!pathList)
        {
        EVXA::s_this->s_status->set(EVXA::CANNOT_APPEND_VAR, "Input is NULL!");
        return (EVXA::s_this->d_ltxpath);
        }

    std::string ltxpath; 

    switch (mod)
        {
        case PATH_APPEND:
        case PATH_APPEND_ORIG:
            if (!oldLtxpath.empty())
                {
                if (std::find(paths.begin(), paths.end(), pathList) == paths.end())
                    {
                    ltxpath = oldLtxpath;
                    ltxpath += ":";
                    ltxpath += pathList;
                    }
                else
                    ltxpath = oldLtxpath;
                }
            else
                ltxpath = pathList;
            break;

        case PATH_PREPEND:
            if (!oldLtxpath.empty())
                {
                    if (std::find(paths.begin(), paths.end(), pathList) == paths.end())
                    {
                    ltxpath = pathList;
                    ltxpath += ":";
                    ltxpath += oldLtxpath;
                    }
                else
                    ltxpath = oldLtxpath;
                }
            else
                ltxpath = pathList;
            break;
        case PATH_REPLACE:
            ltxpath = pathList;
            break;
        default:
            EVXA::s_this->s_status->set(EVXA::BAD_STATUS, "Invalid PATH_MODIFY mode specified!");
            return (EVXA::s_this->d_ltxpath);
        }

    // Set the LTXPATH variable.
     
    if (setenv("LTXPATH", ltxpath.c_str(), 1) != 0)
        {
        EVXA::s_this->s_status->set(EVXA::PUTENV_FAILED, "setenv() failed for LTXPATH.");
        return (0);
        }

    EVXA::s_this->d_ltxpath = getenv("LTXPATH");

    return (EVXA::s_this->d_ltxpath);
    }


//-h- const char *EVXA::getLtxpath() 
// 
// 
//
const char *EVXA::getLtxpath()
    { EvxaMutex mutexLock(evxaMutex);

    EVXA::s_this->d_ltxpath = getenv("LTXPATH");
    return (EVXA::s_this->d_ltxpath);
    }


//-h- const char *EVXA::searchLtxpath(const char *file) 
// 
//       *file -
// 
//
const char *EVXA::searchLtxpath(const char *file)
    { EvxaMutex mutexLock(evxaMutex);

    // Allocate space to store the file location.
    char fileLocation[PATH_MAX];

    mtp_find_file(fileLocation, file, getLtxpath());

    EVXA::s_this->d_fileLocation = fileLocation;

    return(EVXA::s_this->d_fileLocation);
    }


//-h- const char *EVXA::getRevision(const int ) 
// 
//
// Returns the revision of the EVXA library.
// (actually returns the version pointed to by LTXHOME)
const char *EVXA::getRevision(const int )
    { EvxaMutex mutexLock(evxaMutex);

    EVXA::s_this->d_revision = get_build_version("-s");

    return (EVXA::s_this->d_revision);

    }

//-h- const char *EVXA::getBuildNumber() 
// 
//
// Returns the build number of the current executable or the UTL_TPRA_BUILD_NUMBER 
// environment variable if there is one.
const char *EVXA::getBuildNumber()
    { EvxaMutex mutexLock(evxaMutex);
    static char buildNumber[80];
    
    std::string buildNumberStr = LTXC::Cosmos::FileUtil::getBuildNumber();
    strncpy (buildNumber, buildNumberStr.c_str(), 80);
    EVXA::s_this->d_buildNumber = buildNumber;

    return (EVXA::s_this->d_buildNumber);

    }


//-h-voids setXtermEnvironment() 
//
//      
//
// Used by startTool to set xterm environment before spawning xterm.
//
//
EVXAStatus EVXA::setEnvisionEnvironment(char *)
    { EvxaMutex mutexLock(evxaMutex);

    EVXA::clearStatus();

    EVXA::initEnv();
    
    // Set up $PATH to include neccessary enVision paths
    EVXA_i::appendPath();

    // Set up $LD_LIBRARY_PATH to include necessary enVision paths
    EVXA_i::appendLdLibraryPath();

    return (EVXA::getStatus());
    }


//-h- EVXAStatus startTool(char *const argv[], pid_t *pid) 
//
//       *argv[] - Variable array to pass to execv().
//       *pid    - The address to store the process id of the exec'd process.
//
// Returns an EVXA status for starting the tool given in argv[0].
//
// If *argv[0] is a /, then this is treated as an absolute path and executed.
//  otherwise I look for this command in the paths in $LTXPATH and then $PATH.
//
EVXAStatus EVXA::startTool(char *const argv[], pid_t *pid)
    {
        std::string path;
        {
        EvxaMutex mutexLock(evxaMutex);

        EVXA::clearStatus();

        // Initialize enVision environments if not done so.
        if (EVXA::initEnv() != EVXA::OK)
            {
            return (EVXA::getStatus());
            }
        

        if (*argv[0] == '/')
            {
            // Treat this as an absolute path.
            path = argv[0];
            }
        else
            {
                std::vector<std::string> topTools = { "optool", "oicu", "smcplus", "restart_tester", "start_diags", "dataviewer", "developer" };
                bool useLatest = (std::find(topTools.begin(), topTools.end(), argv[0]) != topTools.end());
                if (useLatest)
                {
                    const std::string latestArchPath = LTXC::Cosmos::FileUtil::getLatestArchPath();
                    if (!strcmp(argv[0], "optool") || !strcmp(argv[0], "restart_tester") || !strcmp(argv[0], "start_diags"))
                    {
                        path = latestArchPath + "/com/" + argv[0];
                    }
                    else
                    {
                        path = latestArchPath + "/bin/";
                        if (std::string(argv[0]) != "dataviewer")
                            path += argv[0];
                        else
                            path += "developer"; // dataviewer is deprecated.  Force to use developer in dataviewer mode
                    }
                }
                else
                {
                    // Check for this tool using $LTXPATH.
                    path = EVXA::searchLtxpath(argv[0]);
                }
            }

            // If the path is empty and there is a $PATH, check it.
            if ((path.empty()) && (getenv("PATH")))
                {
                char fileLocation[PATH_MAX];
                mtp_find_file(fileLocation, argv[0], getenv("PATH"));
                EVXA::s_this->d_fileLocation = fileLocation;
                path = EVXA::s_this->d_fileLocation.data(); // 95700 05-07-2005 MEM
                }
            }
        
        if (path.empty())
            {
            EVXA::s_this->s_status->set(EVXA::FILE_NOT_FOUND,
                                        "File not found: %s",
                                        argv[0]);
            return (EVXA::getStatus());
            }
        
        // Check for the tool at that location.
        if (access(path.c_str(), F_OK) == -1)
            {
            EVXA::s_this->s_status->set(EVXA::FILE_NOT_FOUND,
                                       "File not found: %s", path.c_str());
            return (EVXA::getStatus());
            }

        // Check for an executable at that location.
        if (access(path.c_str(), X_OK) == -1)
            {
            EVXA::s_this->s_status->set(EVXA::FILE_NOT_EXECUTABLE,
                                       "File not executable: %s", path.c_str());
            return (EVXA::getStatus());
            }
        
        
        std::vector<std::string> cppArgv;

        if (strncmp(argv[0], "xterm", 5) == 0)
        {
            char buildString[256];
            setEnvisionEnvironment(NULL); // special settings for xterm. Must set up all necessary enVision environemnts
            evxGetTargetName(buildString);
            cppArgv.push_back("xterm");
            cppArgv.push_back("-T");
            cppArgv.push_back(buildString);
            cppArgv.push_back("-e");
            cppArgv.push_back("csh");
            cppArgv.push_back("-f");
	    }
        else
        {
            int index = 0;
            while (argv[index])
                cppArgv.push_back(argv[index++]);

            // if we are wanting to spawn dataviewer and path contains "developer" and if --dataviewer isn't already being passed in, add
            if (std::string(argv[0]) == "dataviewer" && path.find("developer") != std::string::npos && std::find(cppArgv.begin(), cppArgv.end(), "--dataviewer") == cppArgv.end())
            {
                // if we are running developer from evxa, we always want to spawn developer in dataviewer mode
                // so, add the hidden dataviewer flag to the command line, if it doesn't exist
                cppArgv.push_back("--dataviewer"); 
            }
        }

    auto result = LTXC::Cosmos::ProcessInfo::executeUnisonProcess(path, cppArgv);

    EvxaMutex mutexLock(evxaMutex);

    if (result.pid == (pid_t)-1)
        {
        char szError[1024];
        EVXA::s_this->s_status->set(EVXA::FORK_FAILED,
                                   "Fork failed for %s: %s", path.c_str(),
                                   strerror_r(errno, szError, 1024));
        return (EVXA::getStatus());
        }

    if (pid)
        {
        *pid = result.pid;
        }
 
    return (EVXA::getStatus());
    }


//-h- EVXAStatus EVXA::killTool(pid_t pid) 
// 
//       pid - The process id to send the kill signal to.
//
// Kill the given process number with a SIGTERM.
//
EVXAStatus EVXA::killTool(pid_t pid)
    { EvxaMutex mutexLock(evxaMutex);

    EVXA::clearStatus();
    
    if (pid > 0 && kill(pid, SIGTERM))
        {
        char szError[1024];
        EVXA::s_this->s_status->set(EVXA::KILL_FAILED,
                                   "Kill(TERM) failed for pid %d: %s", pid,
                                   strerror_r(errno, szError, 1024));
        if ( errno != ESRCH ) // no such process.
            if (kill(pid, SIGQUIT)) //QUIT
                {
                EVXA::s_this->s_status->set(EVXA::KILL_FAILED,
                                            "Kill(QUIT) failed for pid %d: %s", pid,
                                            strerror_r(errno, szError, 1024));
                if (kill(pid, SIGKILL)) //KILL
                    EVXA::s_this->s_status->set(EVXA::KILL_FAILED,
                                                "Kill(KILL) failed for pid %d: %s", pid,
                                                strerror_r(errno, szError, 1024));
                }
        }

    return (EVXA::getStatus());
    }


//-h- EVXAStatus EVXA::restartTester(const char *testerName,
//                                   const char *options,
//                                   const char *logFile) 
// 
//       *testerName -
//       *options    -
//       *logFile   -
// 
//
EVXAStatus EVXA::restartTester(const char *testerName, const char *options,
                               const char *logFile)
    { EvxaMutex mutexLock(evxaMutex);
    char command[MAXPATHLEN];

    umask(9);

    EVXA::clearStatus();
    
    if (EVXA::initEnv() != EVXA::OK)
        {
        return (EVXA::getStatus());
        }
    
    // Check for this tool using $LTXPATH.
    std::string path = LTXC::Cosmos::FileUtil::getLatestArchPath() + "/com/restart_tester";

    std::istringstream optionsStream(options);
    std::string arg;
    std::vector<std::string> argv;

    argv.push_back("restart_tester");
    argv.push_back(testerName);

    // break up the options string
    while (getline(optionsStream, arg, ' '))
    {   // trim trailing whitespace
        arg = arg.substr(0, arg.find_last_not_of(" \t") + 1);
        if (!arg.empty())
            argv.push_back(arg);
    }
    std::string logFileStr = logFile ?: "";
    if (logFileStr.empty() && access(s_this->s_defaultLogFile,W_OK) == 0)
        logFileStr = s_this->s_defaultLogFile;

    auto result = LTXC::Cosmos::ProcessInfo::executeUnisonProcess(path, argv, true, logFileStr);
   
    if (result.status == -1)
        {
        EVXA::s_this->s_status->set(EVXA::SYSTEM_FAILED,
                      "Call to system() failed in restartTester().");
        }
    else if (result.status == 0x200)
        // exit status (2) returned from restart_tester script for Sun TC startup error.
        {
        EVXA::s_this->s_status->set(EVXA::SUNTC_NOT_RUN,
                      "Sun TC doesn't start as expected.");
        }
    else if (result.status == 0x300)
        {
        //exit status (3) means problem kill running tester (permission denied)
        EVXA::s_this->s_status->set(EVXA::KILL_FAILED,
                                    "You don't have permission to kill the tester!");
        }
    else if (result.status == 0x400)
        {
        //exit status (4) means starting simulator on real tester.  Not Allowed in unison.
        EVXA::s_this->s_status->set(EVXA::CONNECT_NOT_ALLOW,
                                    "Cannot start simulator on real tester.");
        }
    else if (result.status > 0 && result.status < EVXA::LAST)
    {
        EVXA::s_this->s_status->set((EVXAStatus)result.status, "Error in restart_tester.");
    }
    

    return (EVXA::getStatus());
    }


//-h- EVXAStatus EVXA::endTester(const char *testerName,
//                               const char *options,
//                               const char *logFile) 
// 
//       *testerName -
//       *options    -
//       *logFile   -
// 
//
EVXAStatus EVXA::endTester(const char *testerName, const char *options,
                               const char *logFile)
    { EvxaMutex mutexLock(evxaMutex);
    EVXA::clearStatus();
    char optstring[MAX_LINE_LEN+1];

    // Call restartTester with options set to -k.
    sprintf(optstring, "-k %s", options);
    return (EVXA::restartTester(testerName, optstring, logFile));
    }

//-h- EVXAStatus EVXA::clearStatus() 
// 
// 
//
EVXAStatus EVXA::clearStatus()
    { EvxaMutex mutexLock(evxaMutex);

    EVXA::s_this->s_status->clear();
    return (EVXA::s_this->s_status->code());
    }


//-h- EVXAStatus EVXA::getStatus() 
// 
// 
//
EVXAStatus EVXA::getStatus()
    { EvxaMutex mutexLock(evxaMutex);

    return (EVXA::s_this->s_status->code());
    }


//-h- const char *EVXA::getStatusBuffer() 
// 
// 
//
const char *EVXA::getStatusBuffer()
    { EvxaMutex mutexLock(evxaMutex);

    return (EVXA::s_this->s_status->buffer());
    }

//-h- const char *EVXA::getApplicationName()
//
// Returns the name of the application currently using the EVXA library.
//
char *EVXA::getApplicationName(char* testerName)
{ EvxaMutex mutexLock(evxaMutex);

  static char exec_name[128] = "";  // hold the exec name

  if(strcmp(exec_name, "") != 0)
    return(exec_name);

  FILE* fdout = NULL;
  char unix_cmd[128] = "";
  unsigned int pid = getpid();   // the the pid of the calling process
  
  sprintf(unix_cmd, "/bin/ps -e -o pid,comm | grep '^ *%d' | grep -v grep | awk '{print $2}' $1", pid);
  if ((fdout = popen(unix_cmd, "r")) != NULL)
    {
      fscanf(fdout, "%s", exec_name);  // get the exec_name
      pclose(fdout);

      char exec_name_leaf[128] = {0};
      strcpy(exec_name_leaf, exec_name);
      
      // Get the leafname of the binary
      strcpy(exec_name, leafname(exec_name_leaf));

      // If we were passed a tester name, strip if off of the binary name if it exists.
      if(testerName)
        {
          char *tmp = NULL;
          char buffer[100];
          sprintf(buffer, "-%s", testerName);
          if((tmp = strstr(exec_name, buffer)))
            *tmp = '\0';
        }
    }
  else
    {
      strcpy(exec_name, "UNKNOWN"); // Unknown application name
    }

  return(exec_name);
}

//-h- const char *EVXA::getReleaseInfo(const char* path, BOOL full)
//
//
//

char *EVXA::getReleaseInfo(int full)
{ EvxaMutex mutexLock(evxaMutex);

    char cmd[PATH_MAX];
    FILE *ptr;
    static char ReleasePath[MAXPATHLEN];
    static char release[MAXPATHLEN];
    const char releases_subdir[] = "/releases/";
    char *p;

    mtp_find_file(cmd, "get_revision", "/opt/ltx/bin:/opt/ltx/ltx_os/scripts:/ltx/scripts");
    
    if (cmd[0] != '\0')   // If we found get_revision, use it.
	{
	ptr = popen(cmd, "r");
	fgets(ReleasePath, MAXPATHLEN, ptr);
	pclose(ptr);
	int temp = strlen(ReleasePath);
	ReleasePath[temp-1] = '\0';
	}
    else                  // If We didnt find get_revision, use resolve_release_path()
	{
	resolve_release_path();
	strcpy(ReleasePath, DefaultSWReleasePath);
	}
    
    if (full) 		  // If we want the full path of the releases.
	return (ReleasePath);
    else 		  // Just the release OS
	{
	int len = readlink(ReleasePath, release, MAXPATHLEN);

	if (len < 0)
	    {
	    len = strlen(ReleasePath);
	    strcpy(release,ReleasePath);
	    }
	
	if (len > 0)
	    {
	    release[len] = '\0';
	    p = strstr(release, releases_subdir);
	    if (p)
		{
		p += strlen(releases_subdir);
		char* t = strchr(p, '/');
		if (t)
		    *t = '\0';
		}
	    else
		p = NULL;
	    }
	else
	    p = NULL;

	return p;
	}

}

//-h- int EVXA::isEnvifRunning() 
// 
//  Returns 1 if it is running, 0 otherwise.
//
int EVXA::isEnvifRunning()
    { EvxaMutex mutexLock(evxaMutex);

    FILE *ptr, *ptr2; 
    char userName[LOGIN_NAME_MAX];
    char cmd[PATH_MAX];
    static char grepInfo[MAXPATHLEN];
    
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
    }

    // Use the passwd info to get the user name so we find the correct envif.
    if (!passwd_info)
        {
	ptr2 = popen("/usr/bin/whoami", "r");    
	fgets(userName, MAXPATHLEN, ptr2);
	pclose(ptr2);
        }
    else
        {
        strcpy(userName, passwd_info->pw_name);
        }

    sprintf(cmd,
	    "/bin/ps -f -u %s | /bin/grep envif | /bin/grep -v /bin/ps | /bin/grep -v /bin/grep"
	    , userName);

    ptr = popen(cmd, "r");    
    fgets(grepInfo, MAXPATHLEN, ptr);
    pclose(ptr);
    if (strlen(grepInfo))
	return 1;
    else
	return 0;
    
    }


//-h- EVXAStatus EVXA::getExitCode(const unsigned int exit_code) 
// 
// 
//
    EVXAStatus EVXA::getExitCode(const EVXA_ULONG exit_code)
    { EvxaMutex mutexLock(evxaMutex);

    switch (exit_code)
        {
        case TC_TP_LOADED:
            return(EVXA::PROGRAM_LOADED);
        case TC_TP_NOT_LOADED:
        case TC_NO_ACT_TP:
            return(EVXA::NO_PROGRAM_LOADED);
        case TC_FILE_NOT_OPEN:
            return(EVXA::FILE_NOT_OPEN);
        case TC_SESSION_IN_USE:
            return(EVXA::DEBUG_SESSION);
        case INTP_BAD_INDEX:
            return(EVXA::BAD_INDEX);
        case TC_MVAR_NOT_FOUND:
            return(EVXA::MODEVAR_NO_EXIST);
        case TC_BOOTING:
            return(EVXA::TC_IS_BOOTING);
        case TC_BUSY:
            return(EVXA::TC_IS_BUSY);
        case TC_DOWN:
            return(EVXA::TC_IS_DOWN);
        case TC_RUNNING_TP:
            return(EVXA::PROGRAM_RUNNING);
        case STS_UNKNOWN_CMD:
            return(EVXA::UNKNOWN_COMMAND);	    
	case EVXA::OK:
	    return(EVXA::OK);
        default:
            return(EVXA::BAD_STATUS);
        }

    }

