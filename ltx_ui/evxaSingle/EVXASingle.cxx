//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// EVXASingle.cxx  --
//
//	Revision History:
//
//      02-04-01  ming  LTXun20342: Changed restartTester() to check the exit
//                        status returned from restart_tester script.
//      02-01-16  ming  LTXun17141: EVXASingle::killTool() modified to kill for sure.
//      01-08-13  ming  LTXun16180: LTX_TESTER_TYPE replaced with TESTER.
//      00-12-22  vas   Added VX4 tester type.
//      99-04-27  alam  Fixed compiler warnings.
//      99-04-14  pal   Added setXLtxhome and getReleaseInfo()
//	98-12-16  alam  Rewrote restartTester()
// 
//////////////////////////////////////////////////////////////////////



#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h> // for tolower
#include <unistd.h>
#include <pwd.h>
#include <assert.h>
#include <signal.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <strings.h>
#include <sys/param.h>
#include <sys/types.h>
#include <sys/stat.h>

#include "include/ltx_lib.h"
#include "include/strlib_subs.h"
#include "include/filename.hxx"
#include "mtplib/mtp_find_file.hxx"
#include "util/environment.h"
#include <mtplib/evx_arch_name.hxx>

//#include "include/tcif_sts.h"
#include "include/tc_sts.h"
#include "include/intp_sts.h"
#include "mtplib/evxLDLibPath.hxx"

#include "EVXAInternalStatusSingle.hxx"
#include <EVXASingle.hxx>
#include "cosmlib/file/FileUtil.h"

using namespace std;
using namespace LTXC;


/***********************************************************
external functions
***********************************************************/
void evxInitEnvironment(const char *testerName, char *evxString = NULL); // In mtplib/envision_environment.cxx
struct EVXASingle_i
{
public:
    static EVXAStatus appendLdLibraryPath();
    static EVXAStatus appendPath();
    
    static int s_envInit;
    HString d_testerType;
    HString d_headType;
    HString d_ltxhome;
    HString d_xLtxhome;
    char* d_ltxpath;
    char* d_origLtxpath;
    HString d_fileLocation;
    HString d_revision;
    static EVXAInternalStatusSingle *s_status;
    static const char *s_defaultLogFile;
    static const char *s_codeString[];
    static const char *s_unknownStatusCode;
};

// wrappers to EVXASingle_i::methods - to be internally used by modules that cannot access EVXASingle_i directly
EVXAStatus appendPathSingle() { return (EVXASingle_i::appendPath()); }
EVXAStatus appendLdLibraryPathSingle() { return (EVXASingle_i::appendLdLibraryPath()); }

int EVXASingle_i::s_envInit = 0;
EVXAInternalStatusSingle *EVXASingle_i::s_status = new EVXAInternalStatusSingle;
const char *EVXASingle_i::s_defaultLogFile = "/dev/console";
const char *EVXASingle_i::s_codeString[] = {
    "EVXASingle::OK",
    "EVXASingle::UNKNOWN_COMMAND",
    "EVXASingle::BAD_REPLY",
    "EVXASingle::BAD_TC_DATA",
    "EVXASingle::BAD_INDEX",
    "EVXASingle::NOT_EXIST",
    "EVXASingle::NO_NICIF",
    "EVXASingle::CONNECT_NOT_ALLOW",
    "EVXASingle::CONNECTION_TIMEDOUT",
    "EVXASingle::CONNECTION_RESET",
    "EVXASingle::DEBUG_SESSION",
    "EVXASingle::FILE_NOT_OPEN",
    "EVXASingle::ILLEGAL_VAL",
    "EVXASingle::BAD_STATUS",
    "EVXASingle::MULT_PROGS",
    "EVXASingle::NEED_STRUCTURE",
    "EVXASingle::LOAD_FAILED",
    "EVXASingle::PROGRAM_LOADED",
    "EVXASingle::NO_PROGRAM_LOADED",
    "EVXASingle::SAVE_FAILED",
    "EVXASingle::PROGRAM_RUNNING",
    "EVXASingle::SET_SIGHANDLER_ERR",
    "EVXASingle::TC_IS_BOOTING",
    "EVXASingle::TC_IS_BUSY",
    "EVXASingle::TC_IS_DOWN",
    "EVXASingle::MODEVAR_NO_EXIST",
    "EVXASingle::UNIX_ERR",
    "EVXASingle::EVXIO_ERR",
    "EVXASingle::FILE_NOT_FOUND",
    "EVXASingle::FILE_NOT_EXECUTABLE",
    "EVXASingle::FORK_FAILED",
    "EVXASingle::RECONNECT_FAILED",
    "EVXASingle::NO_LTXHOME",
    "EVXASingle::UNKNOWN_TOOL",
    "EVXASingle::NO_WINDOW_ID",
    "EVXASingle::OBJECT_DOWN",
    "EVXASingle::NO_ENVIF",
    "EVXASingle::NAME_TOO_LONG",
    "EVXASingle::ILLEGAL_NULL_PTR",
    "EVXASingle::OUT_OF_MEMORY",
    "EVXASingle::NO_MV_NAME",
    "EVXASingle::UNKNOWN_MV_TYPE",
    "EVXASingle::NO_MODEVARS",
    "EVXASingle::NO_MV_VALUE",
    "EVXASingle::PARSE_ERROR",
    "EVXASingle::MV_TYPE_MISMATCH",
    "EVXASingle::INVALID_MV_DATA",
    "EVXASingle::CANNOT_SET_ARRAY",
    "EVXASingle::NO_LTX",
    "EVXASingle::PUTENV_FAILED",
    "EVXASingle::ILLEGAL_NOTIFICATION_SOCKET_ID",
    "EVXASingle::NOTIFICATION_REGISTRATION_FAILED",
    "EVXASingle::NOTIFICATION_UNREGISTRATION_FAILED",
    "EVXASingle::EXPRESSION_REGISTRATION_FAILED",
    "EVXASingle::EXPRESSION_UNREGISTRATION_FAILED",
    "EVXASingle::OBJECT_REGISTRATION_FAILED",
    "EVXASingle::OBJECT_UNREGISTRATION_FAILED",
    "EVXASingle::CANNOT_APPEND_VAR",
    "EVXASingle::KILL_FAILED",
    "EVXASingle::OPEN_FAILED",
    "EVXASingle::LOCKF_FAILED",
    "EVXASingle::POPEN_FAILED",
    "EVXASingle::UNLOAD_FAILED",
    "EVXASingle::FILE_NOT_READABLE",
    "EVXASingle::INVALID_PRINTER",
    "EVXASingle::NO_PRINTER_NAME",
    "EVXASingle::ILLEGAL_EXPR_VALUE",
    "EVXASingle::ILLEGAL_EXPR_TYPE",
    "EVXASingle::ILLEGAL_FAIL_ALARM",
    "EVXASingle::ILLEGAL_SAMPLE",
    "EVXASingle::NO_FILE_NAME",
    "EVXASingle::FOPEN_FAILED",
    "EVXASingle::SELECT_FAILED",
    "EVXASingle::SYSTEM_FAILED",
    "EVXASingle::NO_CLIENTS_CONNECTED",
    "EVXASingle::NO_SUCH_CLIENT",
    "EVXASingle::ILLEGAL_STREAM",
    "EVXASingle::ILLEGAL_OBJECT",
    "EVXASingle::TOO_FEW_ARGS",
    "EVXASingle::TESTER_NOT_RESET",
    "EVXASingle::TESTER_MEMORY_NOT_CLEARED",
    "EVXASingle::UNKNOWN_DISPLAY_MODE_TYPE",
    "EVXASingle::UNKNOWN_FILTER_TYPE",
    "EVXASingle::BAD_CLIENT_NAME",
    "EVXASingle::FILE_EXISTS",
    "EVXASingle::BACKUP_OK",
    "EVXASingle::BACKUP_FAILED",
    "EVXASingle::SUNTC_NOT_RUN",
    "EVXASingle::LAST",
    0
};
const char *EVXASingle_i::s_unknownStatusCode = "Unknown Status Code";

//-h- EVXAStatus EVXASingle_i::appendLdLibraryPath() 
//
// 
//  Append LD_LIBRARY_PATH with $LTXHOME/lib and $LTXHOME/sun4/customer/lib
//  if they're not already in the variable.
//
// Notes: Under Solaris 5.8, the limitation on the size of an environment
// has been removed.  Since now both ksh and csh (or tcsh) shells now do not
// restrict the shell environment size, we do not need to check for the size
// of the environment to be modified.
EVXAStatus EVXASingle_i::appendLdLibraryPath()
    {
       const char* testerName = getenv( "LTX_TESTER" );
       const char* ltxHome = getenv( "LTXHOME" );
       if( !ltxHome ) ltxHome = "/ltx";

       EVXASingle::clearStatus();

       const char* err = settingEnVisionLDLibraryPath( ltxHome,
                                                       EVXASingle::getTesterType( testerName ));

       if( err && err[0] )
          EVXASingle_i::s_status->set( EVXA::PUTENV_FAILED, "%s", err );
    
       return (EVXASingle::getStatus());
    }


//-h- EVXAStatus EVXASingle_i::appendPath() 
// 
//  Note: This method should be called after EVXASingle::initEnv().
//
// Notes: Under Solaris 5.8, the limitation on the size of an environment
// has been removed.  Since now both ksh and csh (or tcsh) shells now do not
// restrict the shell environment size, we do not need to check for the size
// of the environment to be modified.
EVXAStatus EVXASingle_i::appendPath()
    {
    HString path;
    char *envp = getenv("PATH");
    path = (envp) ? envp : "\0";

    int binAdded = 0;
    const char *dft_ltx_home = "/opt/ltx/ltx_os";
    const char *dft_ltx = "/opt/ltx";
    const char *ltx_home = EVXASingle::getLtxhome();
    char *ltx = getenv("LTX");    
    const char* testerName = getenv("LTX_TESTER");
    const char *tester_type = EVXASingle::getTesterType(testerName); // always returns a valid string    
    char* target_name = getenv("TARGET_NAME");
    
    if (!ltx_home)
        ltx_home = dft_ltx_home;
    
    if (!ltx)
        ltx = (char *) dft_ltx;

    EVXASingle::clearStatus();
    
    // The path is parsed for the presence of development and if found, that part of the path is replaced by $CUSTOMER_DIR. This is done to prevent redundancy in $PATH and hence try to save it from getting outta bounds 02/08/2001
    char* path_after_development; // path_after_development will point to development onwards if present in the path
    while ((path_after_development = strstr((char *)path.data(), "development")) && (target_name && (strcmp(target_name, "development"))))
	{
        //fprintf(stderr, "\n** New pass for processing 'development' **\n");
        //fprintf(stderr, "working path = %d: %s. \n", path.length(), path.data());
	    int path_len = path.length();
	    int path_after_development_len = strlen(path_after_development);
        //fprintf(stderr, "\npath after development: %s\n", path_after_development);
	    int path_till_development_len = path_len - path_after_development_len;
	    char* path_till_development = new char[((path_till_development_len > 0) ? path_till_development_len : 0) + 1];
	    bzero(path_till_development, path_till_development_len+1);
            if(path_till_development_len > 0)
                strncpy(path_till_development, path.data(), path_till_development_len);
	    strcat(path_till_development, "\0");
	    char* path_from_prev_colon = strrchr(path_till_development, ':'); // path_from_prev_colon will point from the first colon from the end of path_till_development
            int path_to_prev_colon_len = path_from_prev_colon ? path_from_prev_colon - path_till_development : 0;
            char* path_to_prev_colon = new char[path_to_prev_colon_len + 1];
            bzero(path_to_prev_colon, path_to_prev_colon_len+1);
            if (path_from_prev_colon)
                strncpy(path_to_prev_colon, path_till_development, path_to_prev_colon_len); // This is to get the path from the beginning till the colon just prior to the path containing the development string
            strcat(path_to_prev_colon, "\0");
            // Get the token containing the "development" string from the $PATH
            char path_with_development[MAXPATHLEN] = ""; // we can safely assume this token is less than MAXPATHLEN
            char* path_from_after_colon = strchr(path_after_development, ':'); // path_from_after_colon will point from the first colon in the path_after_development till the end of the path
            if (path_from_after_colon)
                strncpy(path_with_development, path_after_development, (path_from_after_colon-path_after_development));
            else
                strcpy(path_with_development, path_after_development);
            strcat(path_with_development, "\0");
        //fprintf(stderr, "path with development = %s\n", path_with_development);
            char* tester_check = strrchr(path_with_development, '/');
            char* customer_dir = getenv("CUSTOMER_DIR");
	    HString new_path; // has to use a temp HString variable. See reason below
            
            new_path = path_to_prev_colon;  // get the string before the path containing the "development"
            new_path += ":";
            
            if (customer_dir) // translate the path containing the "development" with $CUSTOMER_DIR if existed.
                {
                new_path += customer_dir;
                if (tester_check && ! strcmp(tester_check, "/bin")) // if that path has "/bin" appended at the end, convert it to $TESTER
                    {
                    new_path += "/";
                    new_path += tester_type;
                    }
                }

            if (path_from_after_colon) // get the remaining string after the path containing the "development"
                new_path += path_from_after_colon; // Will fail if directly concatenate to path since it is contained within the path object.

            path = new_path.data(); // 95700 05-07-2005 MEM
	    delete [] path_till_development;
            delete [] path_to_prev_colon;
            
	    binAdded = 1;
	}

    //fprintf(stderr, "\npath = %d: %s. \n", path.length(), path.data());
    char path_to_add[MAXPATHLEN]; // buffer to hold paths to be added to $PATH if not already included
    
    // Check for xterm (and others?) in /usr/openwin/bin.
#ifdef LINUX_TARGET
    strcpy(path_to_add, "/usr/X11R6/bin");
#endif
    if (!isIncludedInStr(path, path_to_add))
        {
        path += ":";
        path += path_to_add;
        binAdded = 1;
        }
    
    // Check for who and basename (and others?) in /bin and in /usr/bin
    // Note: In Sun OS, /bin is a soft link to /usr/bin.
    //       In Linux OS, /bin and /usr/bin are two separate directories.
    strcpy(path_to_add, "/bin");
    if (!isIncludedInStr(path, path_to_add))
        {
        path += ":";
        path += path_to_add;
        binAdded = 1;
        }

#ifdef LINUX_TARGET
    strcpy(path_to_add, "/usr/bin");
    if (!isIncludedInStr(path, path_to_add))
        {
        path += ":";
        path += path_to_add;
        binAdded = 1;
        }
#endif // LINUX_TARGET

    // Check for Adobe Acroread tool
#ifdef LINUX_TARGET
    strcpy(path_to_add, "/usr/local/Adobe/Acrobat7.0/bin");
#else
    strcpy(path_to_add, "/opt/Acrobat4/bin");
#endif
    if (!isIncludedInStr(path, path_to_add))
        {
        path += ":";
        path += path_to_add;
        binAdded = 1;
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
    if (!isIncludedInStr(path, path_to_add))
        { 
        path += ":";
        path += path_to_add;
        binAdded = 1;
        }
    
    // Check for the cadence bins in $LTXHOME/customer/bin/$TESTER
    sprintf(path_to_add, "%s/customer/bin/%s", ltx_home, tester_type);
    if (!isIncludedInStr(path, path_to_add))
        { 
        path += ":";
        path += path_to_add;
        binAdded = 1;
        }
    
    // Check for the cadence bins in $LTXHOME/customer/bin
    sprintf(path_to_add, "%s/customer/bin", ltx_home);
    if (!isIncludedInStr(path, path_to_add))
        { 
        path += ":";
        path += path_to_add;
        binAdded = 1;
        }
    
    // Check for the cadence bins in $LTXHOME/cmd
    sprintf(path_to_add, "%s/cmd", ltx_home);
    if (!isIncludedInStr(path, path_to_add))
        { 
        path += ":";
        path += path_to_add;
        binAdded = 1;
        }
    
    // Check for the cadence bins in $LTXHOME/scripts
    sprintf(path_to_add, "%s/scripts", ltx_home);
    if (!isIncludedInStr(path, path_to_add))
        { 
        path += ":";
        path += path_to_add;
        binAdded = 1;
        }
    
    // Check for the cadence bins in $LTX/bin
    snprintf(path_to_add, MAXPATHLEN, "%s/bin", ltx);
    if (!isIncludedInStr(path, path_to_add))
        { 
        path += ":";
        path += path_to_add;
        binAdded = 1;
        }
    
    if (binAdded)
        {
        // Must use static variable!
        static HString pathVar;
        pathVar = "PATH=";
        pathVar += path.data();// 95700 05-07-2005 MEM
        
        if (putenv((char *)pathVar.data()))
            {
            EVXASingle_i::s_status->set(EVXA::PUTENV_FAILED, "putenv() failed for PATH.");
            return (EVXASingle::getStatus());
            }
        }
    
    return (EVXASingle::getStatus());
    }


EVXASingle_i *EVXASingle::s_this = new EVXASingle_i;

//-h- const char *EVXASingle::codeString(EVXACode code) 
// 
//       code - The EVXACode to get the string for.
//
// Returns a string for the status code, so passing in the enum value
//  EVXASingle::OK would return "EVXASingle::OK".
//
// Returns "Unknown Status Code" for unknown codes.
//
const char *EVXASingle::codeString(EVXAStatus code)
    {
    if ((code >= EVXA::OK) && (code <= EVXA::LAST))
        {
        return (EVXASingle::s_this->s_codeString[code]);
        }
    return (EVXASingle::s_this->s_unknownStatusCode);
    }


//-h- const char *EVXASingle::getTesterType(const char *testerName, int testerDir) 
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
const char *EVXASingle::getTesterType(const char *testerName, int testerDir)
    {
	// The evxGetTesterType is present in mtplib/mtbf_log.cxx
    EVXASingle::s_this->d_testerType = "FX1"; // TODO: testerDir support
	// EVXASingle::s_this->d_testerType = (char*)(evxGetTesterType(testerName, testerDir ? TRUE : FALSE));
	return (EVXASingle::s_this->d_testerType);
    }
    

//-h- EVXAStatus EVXASingle::initEnv(int force) 
// 
//       force -
// 
//
EVXAStatus EVXASingle::initEnv(int force)
    {
    EVXASingle::clearStatus();
     
    // If we're not forcing and we've done this before, don't do it again.
    if ((!force) && (EVXASingle::s_this->s_envInit))
        {
        return (EVXASingle::getStatus());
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
            EVXASingle::s_this->s_status->set(EVXA::PUTENV_FAILED, "failed to set $LTX.");
            return (EVXASingle::getStatus());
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
    //    return (EVXASingle::getStatus());
    //    }
        
    const char* testerType = getTesterType(testerName);
    
    //put the TESTER env variable because evxGetTesterType does not do that anymore
    static char tester_env[32] = "";
    sprintf(tester_env, "TESTER=%s", testerType);
    if (putenv(tester_env) != 0)
        {
	EVXASingle::s_this->s_status->set(EVXA::PUTENV_FAILED, "failed to set $TESTER.");
	return (EVXASingle::getStatus());
        }

    // If $LTXHOME is not set, initialize it to the full path name of
    //  $LTX/ltx_os.
    const char *ltxhome = getenv("LTXHOME");
    if (!ltxhome)
        {
        char *rval = 0;

        // Construct ltx_os.
        char ltxOs[MAXPATHLEN];
        strncpy(ltxOs, ltx, MAXPATHLEN-7);
        strncat(ltxOs, "/ltx_os", MAXPATHLEN);

        // Expand the ltx_os link into the full ltx_os path.
        char expandedLtxOs[MAXPATHLEN];
        STS sts;
        expand_name(expandedLtxOs, ltxOs, sts);
        FILENAME expandedLtxOsFile(expandedLtxOs);

	// The testerType should be got from getTesterType function instead of stripping from the ltx_os
        // Strip the tester type off of the full ltx_os path.
	//	  char testerType[MAXNAMELEN];
	//        rval = expandedLtxOsFile.leaf(testerType);

        // Save the rest of the full ltx_os path.
        char rest[MAXPATHLEN];
        rval = expandedLtxOsFile.path(rest);
        FILENAME releaseNameFile(rest);

        // Strip the release name off of the rest of the full ltx_os path.
        char releaseName[MAXNAMELEN];
        rval = releaseNameFile.leaf(releaseName);

        // Set LTXHOME based on the release name and tester type.
        // Do not call setLtxhome because it will call initEnv() again!

        ltxhome = EVXASingle::setLtxhome(releaseName, testerType) ;
        }
    
    // Lets call evxInitEnvironment() to initialize enVision environments
    evxInitEnvironment(testerName);

    // Set up $PATH to include neccessary enVision paths
    EVXASingle_i::appendPath();
    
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
    EVXASingle::setLtxpath(ltxpath, EVXA::PATH_APPEND_ORIG); // important: append to the original PATH
#if defined(LINUX_TARGET)
    sprintf(ltxpath, "%s/customer/valgrind/scripts", ltxhome);
    EVXASingle::setLtxpath(ltxpath, EVXA::PATH_APPEND);
#endif
    sprintf(ltxpath, "%s/customer/bin/%s", ltxhome, testerType);
    EVXASingle::setLtxpath(ltxpath, EVXA::PATH_APPEND);
    sprintf(ltxpath, "%s/customer/bin", ltxhome);
    EVXASingle::setLtxpath(ltxpath, EVXA::PATH_APPEND);
    sprintf(ltxpath, "%s/cmd", ltxhome);
    EVXASingle::setLtxpath(ltxpath, EVXA::PATH_APPEND);
    sprintf(ltxpath, "%s/scripts", ltxhome);
    EVXASingle::setLtxpath(ltxpath, EVXA::PATH_APPEND);
    snprintf(ltxpath, MAXPATHLEN, "%s/bin", ltx);
    EVXASingle::setLtxpath(ltxpath, EVXA::PATH_APPEND);
        
    // Set the flag to done.
    if (testerName) // set the flag if the above settings were done on a valid tester
        EVXASingle::s_this->s_envInit = 1;

    return (EVXASingle::getStatus());
    }


//-h- const char *EVXASingle::setLtxhome(const char *releaseName,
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
const char *EVXASingle::setLtxhome(const char *releaseName, const char *testerType)
    {
    EVXASingle::clearStatus();
    char buffer[256], *ptr ;
    const char *os_str ;

    // Get $LTX and error if it's not set.
    char *ltx = getenv("LTX");
    if (!ltx)
        {
        EVXASingle::s_this->s_status->set(EVXA::NO_LTX,
                                   "LTX environment variable is not set.");
        return (0);
        }
    
    // Construct $LTXHOME based on $LTX and input values.
    HString ltxhome;
    ltxhome  = ltx;
    ltxhome += "/releases/";
    ltxhome += releaseName;
    ltxhome += "/";
    // ltxhome += testerType;
    ltxhome += evx_arch_name() ;

    // check to see that it's there, if not, try use the legacy area

    if( access(ltxhome, X_OK) != 0 ) {
       ltxhome  = ltx;
       ltxhome += "/releases/";
       ltxhome += releaseName;
      ltxhome += "/";
      ltxhome += testerType;
    }

    // Set $LTXHOME.
     // Allow for MAXPATHLEN and "LTXHOME=".
     static char ltxhomeVar[MAXPATHLEN+8];
     strcpy(ltxhomeVar, "LTXHOME=");

    strcat(ltxhomeVar, ltxhome);
    if (putenv(ltxhomeVar))
        {
        EVXASingle::s_this->s_status->set(EVXA::PUTENV_FAILED,
                                   "putenv() failed for LTXHOME.");
        return (0);
        }

    // Force the enviroment variables to be reset.
    if (EVXASingle::initEnv(1) != EVXA::OK)
        {
        // There's nothing to do at this point, the status has already been
        //  set.
        }
    
    EVXASingle::s_this->d_ltxhome = ltxhome.data(); // 95700 05-07-2005 MEM

    return (EVXASingle::s_this->d_ltxhome);
    }


//-h- const char *EVXASingle::getLtxhome() 
// 
// Returns the LTXHOME environment variable.  If the variable is not set,
//  the empty string is returned.
//
const char *EVXASingle::getLtxhome()
    {
    EVXASingle::s_this->d_ltxhome = getenv("LTXHOME");
    return (EVXASingle::s_this->d_ltxhome);
    }


//-h- const char *EVXASingle::setLtxpath(const char *pathList, PATH_MODIFY mod) 
// 
//       *pathList -
//       mod       -
// 
//
const char *EVXASingle::setLtxpath(const char *pathList, PATH_MODIFY mod)
    {
    EVXASingle::clearStatus();
    
    const char* oldLtxpath = getLtxpath(); //this is the old ltxpath
    static int first_time = 1;

    if (!pathList)
        {
        EVXASingle::s_this->s_status->set(EVXA::CANNOT_APPEND_VAR, "Input is NULL!");
        return (EVXASingle::s_this->d_ltxpath);
        }
    
    // If this is the first time through this, then save the oldLtxpath as
    //  the original LTXPATH.
    if (first_time)
        {
        first_time = 0;
        EVXASingle::s_this->d_origLtxpath = (char*)oldLtxpath; //this is the original ltxpath, before any set
        }

    HString ltxpath; 

    switch (mod)
        {
        case EVXA::PATH_APPEND:
            if (oldLtxpath && strlen(oldLtxpath))
                {
                if (!isIncludedInStr(oldLtxpath, pathList))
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
        case EVXA::PATH_APPEND_ORIG:
            if (EVXASingle::s_this->d_origLtxpath && strlen(EVXASingle::s_this->d_origLtxpath))
                {
                if (!isIncludedInStr(EVXASingle::s_this->d_origLtxpath, pathList))
                    {
                    ltxpath = EVXASingle::s_this->d_origLtxpath;
                    ltxpath += ":";
                    ltxpath += pathList;
                    }
                else
                    ltxpath = EVXASingle::s_this->d_origLtxpath;
                }
            else
                ltxpath = pathList;
            break;
        case EVXA::PATH_PREPEND:
            if (oldLtxpath && strlen(oldLtxpath))
                {
                if (!isIncludedInStr(oldLtxpath, pathList))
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
        case EVXA::PATH_REPLACE:
            ltxpath = pathList;
            break;
        default:
            EVXASingle::s_this->s_status->set(EVXA::BAD_STATUS, "Invalid PATH_MODIFY mode specified!");
            return (EVXASingle::s_this->d_ltxpath);
        }

    // Set the LTXPATH variable.
    static HString ltxpathVar;
    ltxpathVar = "LTXPATH=";
    ltxpathVar += ltxpath.data(); // 95700 05-07-2005 MEM
        

    // allocated a static string so that we can safely update
    // the env. putenv will own the string and will crash if 
    // it goes away... the updating of the HString was causing FMRs
    // 95700 4-27-05 MEM
    static char static_ltxpath[MAXPATHLEN*3] = "\0";
     
    // copy the modified string into our static
    strncpy(static_ltxpath, (char *)ltxpathVar.data(), sizeof(static_ltxpath));

    if (putenv(static_ltxpath))
        {
        EVXASingle::s_this->s_status->set(EVXA::PUTENV_FAILED, "putenv() failed for LTXPATH.");
        return (0);
        }

    EVXASingle::s_this->d_ltxpath = getenv("LTXPATH");

    return (EVXASingle::s_this->d_ltxpath);
    }


//-h- const char *EVXASingle::getLtxpath() 
// 
// 
//
const char *EVXASingle::getLtxpath()
    {
    EVXASingle::s_this->d_ltxpath = getenv("LTXPATH");
    return (EVXASingle::s_this->d_ltxpath);
    }


//-h- const char *EVXASingle::searchLtxpath(const char *file) 
// 
//       *file -
// 
//
const char *EVXASingle::searchLtxpath(const char *file)
    {
    // Allocate space to store the file location.
    char fileLocation[PATH_MAX];

    mtp_find_file(fileLocation, file, getLtxpath());

    EVXASingle::s_this->d_fileLocation = fileLocation;

    return(EVXASingle::s_this->d_fileLocation);
    }



//-h-voids setXtermEnvironment() 
//
//      
//
// Used by startTool to set xterm environment before spawning xterm.
//
//
EVXAStatus EVXASingle::setEnvisionEnvironment(char *)
    {

    EVXASingle::clearStatus();

    EVXASingle::initEnv();
    
    // Set up $PATH to include neccessary enVision paths
    EVXASingle_i::appendPath();

    // Set up $LD_LIBRARY_PATH to include necessary enVision paths
    EVXASingle_i::appendLdLibraryPath();

    return (EVXASingle::getStatus());
    }




//-h- EVXAStatus startTool(char *const argv[], pid_t *pid) 
//
//       *argv[] - Variable array to pass to execv().
//       *pid    - The address to store the process id of the exec'd process.
//
// Returns an EVXASingle status for starting the tool given in argv[0].
//
// If *argv[0] is a /, then this is treated as an absoltue path and exec'ed.
//  otherwise I look for this command in the paths in $LTXPATH and then $PATH.
//
EVXAStatus EVXASingle::startTool(char *const argv[], pid_t *pid)
    {
    EVXASingle::clearStatus();

    // Initialize enVision environments if not done so.
    if (EVXASingle::initEnv() != EVXA::OK)
        {
        return (EVXASingle::getStatus());
        }
    
    HString path;
    
    if (*argv[0] == '/')
        {
        // Treat this as an absolute path.
        path = argv[0];
        }
    else
        {
        // Check for this tool using $LTXPATH.
        path = EVXASingle::searchLtxpath(argv[0]);

        // If the path is empty and there is a $PATH, check it.
        if ((path.empty()) && (getenv("PATH")))
            {
            char fileLocation[PATH_MAX];
            mtp_find_file(fileLocation, argv[0], getenv("PATH"));
            EVXASingle::s_this->d_fileLocation = fileLocation;
            path = EVXASingle::s_this->d_fileLocation.data(); // 95700 05-07-2005 MEM
            }
        }
    
    if (path.empty())
        {
        EVXASingle::s_this->s_status->set(EVXA::FILE_NOT_FOUND,
                                    "File not found: %s",
                                    argv[0]);
        return (EVXASingle::getStatus());
        }
    
    // Check for the tool at that location.
    if (access(path, F_OK) == -1)
        {
        EVXASingle::s_this->s_status->set(EVXA::FILE_NOT_FOUND,
                                   "File not found: %s", path.data());
        return (EVXASingle::getStatus());
        }

    // Check for an executable at that location.
    if (access(path, X_OK) == -1)
        {
        EVXASingle::s_this->s_status->set(EVXA::FILE_NOT_EXECUTABLE,
                                   "File not executable: %s", path.data());
        return (EVXASingle::getStatus());
        }
    
    // Fork for the command.
    pid_t newpid = fork();
    // printf("launching PATH %s\n", (const char *)path) ;

    // Child process, exec the command.
    if (newpid == 0)
        {
        if (strncmp(argv[0], "xterm", 5) == 0)
            {
            setEnvisionEnvironment(NULL); // special settings for xterm. Must set up all necessary enVision environemnts
            string buildString = Cosmos::FileUtil::getTargetName();
            execl(path, argv[0], "-T", buildString.c_str(), "-e", "csh", "-f", (char *)0);
            perror("startTool xterm ");
            exit(1);
	    }

        if (execv(path, argv))
            {
            HString execvError;
            execvError  = "EVXASingle::startTool(): failed to exec ";
            execvError += path.data(); // 95700 05-07-2005 MEM
            perror(execvError.data()); 
            exit(1);
            }
        }

    if (newpid == (pid_t)-1)
        {
        char szError[1024];
        EVXASingle::s_this->s_status->set(EVXA::FORK_FAILED,
                                   "Fork failed for %s: %s", path.data(),
                                   strerror_r(errno, szError, 1024));
        return (EVXASingle::getStatus());
        }

    if (pid)
        {
        *pid = newpid;
        }
    
    return (EVXASingle::getStatus());
    }


//-h- EVXAStatus EVXASingle::killTool(pid_t pid) 
// 
//       pid - The process id to send the kill signal to.
//
// Kill the given process number with a SIGTERM.
//
EVXAStatus EVXASingle::killTool(pid_t pid)
    {
    EVXASingle::clearStatus();
    char szError[1024];
    if (kill(pid, SIGTERM))
        {
        EVXASingle::s_this->s_status->set(EVXA::KILL_FAILED,
                                   "Kill(TERM) failed for pid %d: %s", pid,
                                   strerror_r(errno, szError, 1024));
        if ( errno != ESRCH ) // no such process.
            if (kill(pid, SIGQUIT)) //QUIT
                {
                EVXASingle::s_this->s_status->set(EVXA::KILL_FAILED,
                                            "Kill(QUIT) failed for pid %d: %s", pid,
                                            strerror_r(errno, szError, 1024));
                if (kill(pid, SIGKILL)) //KILL
                    EVXASingle::s_this->s_status->set(EVXA::KILL_FAILED,
                                                "Kill(KILL) failed for pid %d: %s", pid,
                                                strerror_r(errno, szError, 1024));
                }
        }

    return (EVXASingle::getStatus());
    }


//-h- EVXAStatus EVXASingle::restartTester(const char *testerName,
//                                   const char *options,
//                                   const char *logFile) 
// 
//       *testerName -
//       *options    -
//       *logFile   -
// 
//
EVXAStatus EVXASingle::restartTester(const char *testerName, const char *options,
                               const char *logFile)
    {
    char command[MAXPATHLEN];
    
    umask(9);

    EVXASingle::clearStatus();
    
    if (EVXASingle::initEnv() != EVXA::OK)
        {
        return (EVXASingle::getStatus());
        }
    
    // Check for this tool using $LTXPATH.
    HString path = EVXASingle::searchLtxpath("restart_tester");
    if (path.empty())
        {
        EVXASingle::s_this->s_status->set(EVXA::FILE_NOT_FOUND,
                      "File not found: %s", path.data());
        return (EVXASingle::getStatus());
        }

    // Construct the command.
    // Changed to execute the command in the foreground in order to get the exit
    // status from the system call. -- LTXun20342
    if(logFile && strlen(logFile))
        sprintf(command, "%s %s %s > %s 2>&1", 
                path.data(), testerName, options, logFile);
    else
	{
	if (access(s_this->s_defaultLogFile,W_OK) == 0)
	    {
	    sprintf(command, "%s %s %s > %s 2>&1",
		    path.data(), testerName, options, s_this->s_defaultLogFile);	    
	    }
	else
	    {
	    sprintf(command, "%s %s %s",
		    path.data(), testerName, options);
	    }	
    	}
    
    // Execute the command.
    
    int rtn_v = system(command); // run command

    
    if (rtn_v == -1)
        {
        EVXASingle::s_this->s_status->set(EVXA::SYSTEM_FAILED,
                      "Call to system() failed in restartTester().");
        }
    else if (rtn_v == 0x200)
        // exit status (2) returned from restart_tester script for Sun TC startup error.
        {
        EVXASingle::s_this->s_status->set(EVXA::SUNTC_NOT_RUN,
                      "Sun TC doesn't start as expected.");
        }
    else if (rtn_v == 0x300)
        {
        //exit status (3) means problem kill running tester (permission denied)
        EVXASingle::s_this->s_status->set(EVXA::KILL_FAILED,
                                    "You don't have permission to kill the tester!");
        }

    return (EVXASingle::getStatus());
    }


//-h- EVXAStatus EVXASingle::endTester(const char *testerName,
//                               const char *options,
//                               const char *logFile) 
// 
//       *testerName -
//       *options    -
//       *logFile   -
// 
//
EVXAStatus EVXASingle::endTester(const char *testerName, const char *options,
                               const char *logFile)
    {
    EVXASingle::clearStatus();
    char optstring[MAX_LINE_LEN+1];

    // Call restartTester with options set to -k.
    sprintf(optstring, "-k %s", options);
    return (EVXASingle::restartTester(testerName, optstring, logFile));
    }

//-h- EVXAStatus EVXASingle::clearStatus() 
// 
// 
//
EVXAStatus EVXASingle::clearStatus()
    {
    EVXASingle::s_this->s_status->clear();
    return (EVXASingle::s_this->s_status->code());
    }


//-h- EVXAStatus EVXASingle::getStatus() 
// 
// 
//
EVXAStatus EVXASingle::getStatus()
    {
    return (EVXASingle::s_this->s_status->code());
    }


//-h- const char *EVXASingle::getStatusBuffer() 
// 
// 
//
const char *EVXASingle::getStatusBuffer()
    {
    return (EVXASingle::s_this->s_status->buffer());
    }

//-h- const char *EVXASingle::getApplicationName()
//
// Returns the name of the application currently using the EVXASingle library.
//
char *EVXASingle::getApplicationName(char* testerName)
{
  static char exec_name[128] = "";  // hold the exec name

  if(strcmp(exec_name, "") != 0)
    return(exec_name);

  FILE* fdout = NULL;
  char unix_cmd[128] = "";
  unsigned int pid = getpid();   // the the pid of the calling process
  
  sprintf(unix_cmd, "/bin/ps -e -o pid,comm | grep '^ *%d' | grep -v grep | awk '{print $2}' $1", pid);
  if ((fdout = popen(unix_cmd, "r")) != NULL)
    {
      fscanf(fdout, "%127s", exec_name);  // get the exec_name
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

//-h- EVXAStatus EVXASingle::getExitCode(EVXA_ULONG exit_code) 
// 
// 
//
EVXAStatus EVXASingle::getExitCode(const EVXA_ULONG exit_code)
    {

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

