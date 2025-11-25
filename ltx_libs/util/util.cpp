/*
** util.c   - generic utilities
**
** Copyright 1985 - 1994, LTX Corporation
**
**
** Revision History:
**
**  00-06-10    bji     SPR 11577 - Modified get_nic_build_version() parsing algorithm
**  00-04-28    bji     Modified get_nic_build_version() to parse out the line instead
**                      of looking for "R" in the buildname
**  99-12-01    bji     Added purify parsing tools and short_build_info function.
**  99-07-23    yux     SPR LTXun04882. Modified get_build_version() to return the correct
**                      version instead of the potential garbage generated when one add
**                      "xhost +" in the .kshrc file.
**  98-07-30    alam    Modified get_nic_build_version() to correctly return the version
** 			also modified the cex command to return the full value
**  97-10-29    ero     Filtered out extraneous shell output when evaluating
**                      version matches in get_nic_build_version.
**  97-04-08    lembo   Removed the "-s" switch when checking OS versions.
**                      Added version number to status message string when
**                      version do not match.
**  97-03-18    lembo   SPR 9512 - Added host_nic_versions_match() function
**                          check if host and nic OS version match.
**  97-03-18    lembo   SPR 9512 - Added get_nic_build_version() function
**                          to get nic OS version.
**  96-11-15    sherryl SPR 4422 - Changed get_build_version() to take string of
**                          switches to pass to /ltx/service/build_version.
**  96-10-10    sherryl SPR 4422 - Added get_build_version() function.
**  96-10-07    tomb    Resolve compilation messages reported by insight of
**                      insure++ 3.0 (SPR 9374).
**  14-03-95    sherryl Added default_sim_name()
**  09-30-94    bkd     Fixed ltx_wait() to use tv_sec field to avoid
**                          10^6 limit on tv_usec field in select() timeout
**                          on SUNs.
**  06-13-94    bkd     Added new ltx_wait() using select call timeout
**                          to replace apolloism-based version from rev4.6.
**  02-04-94    alski   Added in byte_eq(), check() (new version), cpu_time(),
**                          move_words(), move_bytes().
**  02-01-94    judd    Changed wait to support BSD style on Apollos.
**  01-23-94    judd    Moved to DSEE from ClearCase stuff.  I noticed
**                          the following differences:
**                        - The invoke_program routine is implemented
**                          totally differently and no longer has semantics
**                          identical to our original Apollo source.
**                        - The dbg_panic routine does not call any
**                          application-supplied panic routine.  Also,
**                          'dbg_set_panic' has not been supplied.
**  ??-??-??    ????    Created.
*/

#include <errno.h>
#include <signal.h>
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include <sys/param.h>
#include <sys/stat.h>
#include <time.h>
#include <sys/time.h>

#include <sys/times.h>
#include <sys/types.h>
#include <sys/wait.h>
#if defined(LINUX_TARGET)
#include <pwd.h>
#include <dirent.h>
#else
#include <sys/dir.h>
#endif

#include "include/ltx_names.h"
#include "include/string.hxx"
#include "include/util.h"
#include "include/status.h"
#include "include/tm_types.h"

#include <sys/ipc.h>
#include <sys/shm.h>

#include "evx_include/tc_globals.h"
#include "mtplib/tcid.hxx"


extm_TC_Globals *extm_globals_util;
extm_CX_Globals *extm_cx_globals_util;
static int    util_extm_shmid = -1; 
static int    util_cx_shmid = -1; 
static int    util_tcid = -1;   /*set per process */

static char  cx_msg[500];



#define MAXARG 1024



/*-h- VOID ltx_wait (LCOUNT mils)
**
**      LCOUNT mils  - number of milliseconds to wait
**
**      Waits for the specified number of milliseconds.
*/
VOID ltx_wait (LCOUNT mils)
    {
    struct timeval timeout;

    if (mils < 0)
        return;

    /*
    ** Convert mils into seconds and microseconds.
    **  NOTE: On SUNs, timeout.tv_usec field is limited
    **          to 10^6.  (tv_sec is limited to 10^8)
    */
    timeout.tv_sec = mils/1000;
    timeout.tv_usec = (mils % 1000) * 1000;

    if (select(0, (fd_set *)NULL, (fd_set *)NULL, (fd_set *)NULL, &timeout) < 0)
        {
        perror ("System error returned from select() call");
        fflush (stderr);
        exit (1);
        }
    }


/*-h-  TEXT *default_sim_name ()
 *
 *  Returns a pointer to a string which holds the default simulator name:
 *
 *      <user>_sim
 *
 *  where <user> is the real user name of the current process.
 *  The string is a static buffer and should be copied before this function is
 *  called again (although it is unlikely that the real user name will change).
 */
TEXT *default_sim_name ()
    {
    static TEXT buf[100]; /* needs to hold "<user name>_sim" */
    uid_t uid;

    uid = getuid();

    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *passwd_info;

    rc = getpwuid_r(uid, &password, buf_passw, 1024, &passwd_info);

    /* if there was an error with getpwuid set the name to "sim", otherwise
       set the name to <user name>_sim */
    if (passwd_info == NULL)
    {
        if (rc != 0)
            errno = rc;
        strcpy(buf, "sim");
    }
    else
        sprintf(buf, "%s_sim", passwd_info->pw_name);

    return (buf);
    }


/*-h-  TEXT *get_username ()
 *
 *  Returns a pointer to a string which holds the username.
 *
 */

TEXT *get_username ()
    {
    static char name[MAX_PNAME];
    uid_t  uid;
    
    uid = getuid();
    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *pw;

    rc = getpwuid_r(uid, &password, buf_passw, 1024, &pw);

    if (pw == NULL)
    {
        if (rc != 0)
            errno = rc;
    }

    if (pw && pw->pw_name) {
        strcpy(name, pw->pw_name);
        return(name);
    }
    else
        return NULL;
    }

    
/*-h-  TEXT *get_user_directory ()
 *
 *  Returns a pointer to a string which holds the username.
 *
 */

TEXT *get_user_directory ()
    {
    static char dir[MAX_PNAME];
    uid_t  uid;
    
    uid = getuid();
    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *pw;

    rc = getpwuid_r(uid, &password, buf_passw, 1024, &pw);

    if (pw == NULL)
    {
        if (rc != 0)
            errno = rc;
    }
    if (pw && pw->pw_dir) {
        strcpy(dir, pw->pw_dir);
        return(dir);
    }
    else
        return NULL;
    }


    
/*-h-  TEXT *get_build_version (char *switches)
 *
 *     switches - switches to pass to build_version program.  To see legal
 *                switches run /ltx/service/build_version -help, may be
 *                passed as either NULL or "" if no switches needed.
 *
 *  Executes the LTX command to get the build version and returns the text.
 *  If the build version program cannot be executed an error message is returned.
 *
 *  Note that it was chosen to actually have the switches parameter be passed
 *  to build_version as they are received so that new switches to the program
 *  would not require a rewrite to this function.
 */
const char *get_build_version(const char *switches)
    {
    FILE *fp;
    static char build_version[1500 ]; /* Copyright info is approx 1250 chars today */
    char command[1025];
    int cmd_status = 0;
    char *program_name = (char *) ltx_transform_path("/ltx/service/build_version");
    const char *error_prefix = "ERROR:";

    if (ltx_access(program_name, X_OK))
        {
        sprintf(build_version, "%s File %s is unaccessible or cannot be executed.",
                error_prefix, program_name);
        return(build_version);
        }

    if (switches)
        {
        sprintf(command, "%s %s", program_name, switches);
        }
    else
        {
        sprintf(command, "%s", program_name);
        }

    delete [] program_name;
    fp = popen (command, "r");
    if (!fp)
        sprintf(build_version, "%s  popen failed, could not execute %s", error_prefix, command);
    else
        {
        while (!feof(fp))
            {
            fgets (build_version, sizeof(build_version), fp);
            }
        cmd_status = pclose(fp);
        build_version[strlen(build_version)-1] = '\0'; /* remove \n from end */
        }

    /* The ECHILD error is not really an error in this situation. */
    if (cmd_status && errno != ECHILD)
        sprintf(build_version, "%s error executing %s", error_prefix, command);

    return (build_version);
    }

/*-h- VOID dbg_panic (fatal, routine, format, ...)
 *
 *      BOOL    fatal       - fatal error? Stop - YES, Continue - NO
 *      TEXT    *routine    - routine wdebug error occurred
 *      TEXT    *format     - print format string
 *      DOUBLE  arg1 ...
 *
 *      Dbg_panic calls application supplied panic routine.
 */
VOID dbg_panic(BOOL fatal, const char *rtn, const char *fmt, ...)
    {
    va_list ap;

    if (fatal) printf ("FATAL ");
    printf ("ERROR: occurred in %s.\n", rtn);

    va_start (ap, fmt);
    vfprintf (stderr, fmt, ap);
    va_end (ap);

    printf ("\n");
    if (fatal) exit (1);    /*
                            ** Should really be EXIT_FAILURE but that
                            ** is not found in <stdlib.h> on the Apollo
                            ** platform for some reason.  Present make
                            ** file brings in /usr/include/CC/stdlib.h
                            ** file instead of /usr/include/stdlib.h
                            ** which contains the definition.
                            */
    }

/* this is to make the following three functions using "C" linkage */
extern "C" {

    static int select_testers(const char *dir_name, const char *entry)
        {
        struct stat buf;
        char temp_name[MAXPATHLEN];

        if (entry[0] == '.')
            return 0;

        sprintf(temp_name, "%s/%s", dir_name, entry);

        // Determining that the link goes to a directory can take too long
        // when the link is remote and the file does not exist, so there is
        // no call to stat().
        if (lstat(temp_name, &buf))
            return 0;
        if ((buf.st_mode & S_IFMT) != S_IFLNK)
            return 0;

        return 1;
        }
           }  //end extern "C"

static int select_no_simulators(const char *dir_name, const char *entry)
    {
    int n = strlen(entry);
    if ((n > 4) && (strcmp(entry+n-4, "_sim") == 0))
        return 0;
    if ((n == 3) && (strcmp(entry, "sim") == 0))
        return 0;
    return (select_testers(dir_name, entry));
    }

extern "C" {
    int scan_dir(char *dir_name,
                 char ***list,
                 int (*select)(const char *dir_name, const char *entry),
                 int (*compare)(const void *, const void *))
        {
        DIR* dirp;

        if ((dirp = opendir(dir_name)) == NULL)
            return -1;


        struct dirent *dp;
        int count = 0;
        int total_name_size = 0;

        errno = 0;
        while (true)
            {
            dp = readdir(dirp);
            if (dp == NULL || errno != 0)
              break;
            ++count;
            total_name_size += strlen(dp->d_name) + 1;
            }
/*		if (errno != 0)
		{
			char szError[1024];
			strerror_r(errno, szError, 1024);
			fprintf(stderr, "scan_dir() : readdir_r error: errno #%d, %s\n", errno, szError);
		}
*/

        int pointer_size = count * (sizeof(char *));
        int total_size = total_name_size + pointer_size;
        char** local_list = (char **) malloc(total_size);
        //init to '0'
        memset(local_list, '\0', total_size);
        char** nxtptr = local_list;
        char* nxtnam = ((char *) nxtptr) + pointer_size;
        int num = 0;

        rewinddir(dirp);

        for (dp = readdir(dirp); dp != NULL; dp = readdir(dirp))
            {
            if (!strcmp(dp->d_name, ".") || !strcmp(dp->d_name, ".."))
                continue;
            if (select && (!(*select)(dir_name, dp->d_name)))
                continue;

            *nxtptr = nxtnam;           // Store the pointer to this tester
            nxtptr++;                   // bump the pointer for next time
            strcpy(nxtnam, dp->d_name); // Copy the tester name into the new memory
            nxtnam += strlen(dp->d_name) + 1;   // Bump to loc for next name
            ++num;
            }

        closedir(dirp);

        if (num)
            {
            if (compare)
                qsort(local_list, num, sizeof(char *), compare);
            }
        else
            {
            free(local_list);
            local_list = NULL;
            }

        *list = local_list;
        return num;
        }
           } //extern C


//-h- int testerList(BOOL exclude_sims,
//                  char*** list,
//                  char** error_message)
//
//       exclude_sims  - When YES, simulators are not included
//       list          - Address to receive the list of testers and simulators.
//                       Set to NULL when no testers are found or an error
//                       occurs.
//       error_message - Address to receive an error message.  Set to NULL,
//                       when no error occurs.
//
//  Returns the number of testers in the list (0 when an error occurs).  Use
//  freeTesterList() to free the memory allocated for the list.
extern "C" {
    int testerList(BOOL exclude_sims, char*** list, char** error_message)
        {
        static char err[1024];
        char dir_name[PATH_MAX]; //= LTX_TESTERS;

        strcpy (dir_name, LTX_TESTERS);
    
        //Fix extern "C" incompatible warning in WorkShop6 
        int n;
        if (exclude_sims) 
            {  n = scan_dir(dir_name, list, (int(*)(const char*,const char*))select_no_simulators, (int(*)(const void*,const void*)) ascii_qsort); }
        else 
            { n = scan_dir(dir_name, list, (int(*)(const char*,const char*))select_testers, (int(*)(const void*,const void*)) ascii_qsort); };

        if (n < 0)
            {
            char szError[1024]; 
            snprintf(err, sizeof(err), "Can't open %s directory: %s\n",
                    dir_name, strerror_r(errno, szError, 1024));
            *error_message = err;
            *list = NULL;
            return 0;
            }

        *error_message = NULL;
        return n;
        }
           } //extern "C"

//-h- void freeTesterList(char** list)
//
//       list - List returned by a call to testerList()
//
// Frees the memory allocated by testerList()
void freeTesterList(char** list)
    {
    free(list);
    }


//-h- TEXT *date_time_str(TEXT* buf)
//
//      TEXT *buf - buffer to hold result (at least 24 chars)
//
// Returns a date-time string in format: "02/16/1999 19:22:32.194"
// made the function not to be interrupted by signal (note: it is still
// unsafe to use inside signal handler) - yufeng 11/08/2004
TEXT *date_time_str(TEXT* buf)
    {
    sigset_t newset, oldset;
    sigfillset(&newset);
    //mask all signals (note: we shouldn't mask out synchronous signals but we
    //don't expect to get one here). sigprocmask is safe for both MT and non-MT apps.
    sigprocmask(SIG_SETMASK, &newset, &oldset);
    
    struct timeval tp;
    struct tm ctm;

    gettimeofday(&tp, NULL);
    //note: localtime() is not async-signal safe, now using localtime_r()
    localtime_r(&(tp.tv_sec), &ctm); //use reentrant version for multi-thread
    
    sprintf(buf, "%02d/%02d/%04d %02d:%02d:%02d.%03ld",
        ctm.tm_mon, ctm.tm_mday, ctm.tm_year + 1900,
        ctm.tm_hour, ctm.tm_min, ctm.tm_sec, tp.tv_usec/1000);

    //restore the original signal mask
    sigprocmask(SIG_SETMASK, &oldset, NULL);
    return buf;
    }


//-h- TEXT *time_str(TEXT* buf)
//
//      TEXT *buf - buffer to hold result (at least 13 chars)
//
// Returns a time string in format: "19:22:32.194"
// made the function not to be interrupted by signal (note: it is still
// unsafe to use inside signal handler) - yufeng 11/08/2004
TEXT *time_str(TEXT* buf)
    {
    sigset_t newset, oldset;
    sigfillset(&newset);
    //mask all signals (note: we shouldn't mask out synchronous signals but we
    //don't expect to get one here). sigprocmask is safe for both MT and non-MT apps.
    sigprocmask(SIG_SETMASK, &newset, &oldset);
    
    struct timeval tp;
    struct tm ctm;

    gettimeofday(&tp, NULL);
    //note: localtime() is not async-signal safe, now using localtime_r()
    localtime_r(&(tp.tv_sec), &ctm); //use reentrant version for multi-thread

    sprintf(buf, "%02d:%02d:%02d.%03ld",
        ctm.tm_hour, ctm.tm_min, ctm.tm_sec, tp.tv_usec/1000);

    //restore the original signal mask
    sigprocmask(SIG_SETMASK, &oldset, NULL);
    return buf;
    }


////////////////////////////////////////////////////////////////////////////////
/*-h- static char short_build_info()
 *
 *  This function passes back the ltx buildname 
 * 
     */

TEXT *short_build_info()
    {
    static const char *default_path = "/opt/ltx/ltx_os";
    static const char *ltx_path = ltx_transform_path(default_path);
    static char *parsedpath;
    static char readpath[PATH_MAX];
    char *p;
    int read;
    int count;
    
    if (ltx_path == default_path || !strcmp(ltx_path, default_path))
    {
        read = readlink (ltx_path, readpath, 1000);
        if (read > 0) readpath[read]= '\0';
    }
    else
    	strcpy (readpath, ltx_path);

    /*here we are taking ONLY the build name from the path*/
    char* l;
    p = strtok_r (readpath, "/", &l);
    for (count = 0; count < 3; count++)
        p = strtok_r (NULL, "/", &l);     
    parsedpath = p; 

    return(parsedpath);     

    }

/*-h- char *get_tester_path (char *tester_name, BOOL is_simulator)
     *
     *  Returns a pointer to a string which holds the full tester path.  This is
     *  useful when retrieving configuration information from a simulator that is
     *  not running and therefore has no link in the /ltx/testers/ directory.
     */
char *get_tester_path (char *tester_name, BOOL is_simulator)
    {
    static char *ltx_path = (char *) ltx_transform_path("/opt/ltx/ltx_os");
    static char tester_dir[MAXPATHLEN];
    char buffer [MAXPATHLEN];
    char *user_dir = get_user_directory();
    char *user_name = get_username();

    // first check whether there is a link in /opt/ltx/testers
    snprintf(buffer, sizeof(buffer), "/opt/ltx/testers/%s", tester_name);
    ssize_t link_size = readlink(buffer, tester_dir, MAXPATHLEN);
    if (link_size > 0)
    {
        tester_dir[link_size] = '\0';
        return tester_dir;
    }

    if (is_simulator)
        {
        if (!user_dir || !user_name)
            return NULL;

        // If this is a default simulator, we don't care if there is a
        // directory for it yet, restart_tester will create one with the
        // default configuration...
        char *def = default_sim_name();
        if (strcmp(tester_name, def) == 0)
            snprintf(tester_dir, sizeof(tester_dir), "%s/synchro_sim/%s", user_dir, tester_name);
        else
            {
            snprintf(tester_dir, sizeof(tester_dir), "%s/synchro_sim/%s", user_dir, tester_name);

            if (access(tester_dir, F_OK) != 0)
                {
                // The user has no simulator with this name.  Check to see
                // if it's a new system simulator...
                
                // Extract a tester name from the simulator name and see if
                // an actual tester with that name exists...
                strcpy(buffer, tester_name + (strlen(user_name)+1));
                if(strlen(buffer) > 4)
                    buffer[(strlen(buffer) - 4)] = '\0';

                snprintf(tester_dir, sizeof(tester_dir), "%s/testers/%s", ltx_path, buffer);
		
                if (access(tester_dir, F_OK) != 0)
                    {
                    return NULL;
                    }
                }
            }
        }
    else // This is a hardware tester...
        {
        snprintf(tester_dir, sizeof(tester_dir), "%s/testers/%s", ltx_path, tester_name);
        
        if (access(tester_dir, F_OK) != 0)
            {
            return NULL;
            }
        }
   
    return (tester_dir);
    }

/*************************************************************************
									  
-h- void evxSetFilesearchPath(char * ltxhome)
    This routine will setup the XFILESEARCHPATH and XUSERFILESEARCHPATH
    It was moved from mtplib so that all tools could call it.
    We use XFILESEARCHPATH to look for the system defaults, and use
    XUSERFILESEARCHPATH for the user defaults.  This is so that if the user
    has app-defaults set, it will still look for the system default file
    for any defaults that may have been omitted.
    
    For X11 R4+, XUSERFILESEARCHPATH is preferred to XAPPLRESDIR.
    
    Pal - Originally this was done inside evxSetEnvironment(...) but it
    needed to be moved out so that Optool could call it directly.  I added
    a call to this routine inside evxSetEnvironment(...) so we don't break
    anything.
 
    *************************************************************************/

void evxSetFilesearchPath(char * ltxhome)
    {

    // Setup the system wide search path.  
    static char envXfiles[PATH_MAX];
    char newXfiles[PATH_MAX] = "";
    char *oldXfiles = NULL; //getenv("XFILESEARCHPATH"); // There's no need to preserve the previous value, just set it

    snprintf(newXfiles, sizeof(newXfiles), "%s/defaults/%%N:%s/../common/app-defaults/%%N",
            ltxhome, ltxhome);

    boolean new_env = FALSE;
    // If we have existing info in the XFILESEARCHPATH we need to append to the end.
    if(oldXfiles && (oldXfiles[0] != '\0'))
        {
        if(strstr(oldXfiles, newXfiles) == NULL)
            {
            snprintf(envXfiles, sizeof(envXfiles), "XFILESEARCHPATH=%s:%s", oldXfiles, newXfiles);
            new_env = TRUE;
            }
        }
    else
        { // No existing info.  Just make the environment variable.
	// 102277 08-02-2005 MEM according to XtResolvePathname, to append, you 
	// must use %D. Linux has a blank XFILESEARCHPATH, so should use the %D: as
	// that should pull in the correct path info.
        snprintf(envXfiles, sizeof(envXfiles), "XFILESEARCHPATH=%%D:%s", newXfiles);
        new_env = TRUE;
        }

    if(new_env)
        {
        if(putenv(envXfiles) != 0)
            { // error doing putenv.
            fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n",
                    envXfiles); 
            }
        }

    // Setup the user search path.   
    // First, lets get the user path/apps-defaults/
    char dir_path[PATH_MAX] = "";
    //mode_t cur_mask;

    uid_t     uid         = getuid();

    uid = getuid();
    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *dir_info;

    rc = getpwuid_r(uid, &password, buf_passw, 1024, &dir_info);

    if (dir_info == NULL)
    {
        if (rc != 0)
            errno = rc;
    }
    else
    snprintf (dir_path, sizeof(dir_path), "%s/%s", dir_info->pw_dir, "unison-defaults" ); // 130662

    static char envXuserfiles[PATH_MAX];
    
    // 130662 for Unison, we will be using ONLY the new unison-defaults  
    // directory instead of app-defaults used by enVision tools. This means
    // well have to supress the default <root>/app-defaults/%N from 
    // the XUSERFILESEARCHPATH env variable, and just set it.
    char *oldXuserfiles = NULL; // getenv("XUSERFILESEARCHPATH");
    char newXuserfiles[PATH_MAX] = "";

    snprintf(newXuserfiles, sizeof(newXuserfiles), "%s/%%N", dir_path);

    new_env = FALSE;
    // If we have existing info in the XUSERFILESEARCHPATH we need to append to the end.
    if(oldXuserfiles && (oldXuserfiles[0] != '\0'))
        {
        if(strstr(oldXuserfiles, newXuserfiles) == NULL)
            {
            snprintf(envXuserfiles, sizeof(envXuserfiles), "XUSERFILESEARCHPATH=%s:%s", oldXuserfiles, newXuserfiles);
            new_env = TRUE;
            }
        }
    else
        { // No existing info.  Just make the environment variable.
        snprintf(envXuserfiles, sizeof(envXuserfiles), "XUSERFILESEARCHPATH=%s", newXuserfiles);
        new_env = TRUE;
        }

    if(new_env)
        {
        if(putenv(envXuserfiles) != 0)
            { // error doing putenv
            fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n",
                    envXuserfiles);
            }
        }
    }

const TEXT *EXTM_STATUS_MSG_FILE = "extm_status_code_auto.txt";
    TEXT extm_msg[MAX_PNAME], error_msg[MAX_PNAME];
    

const char *get_extm_status_msg(LWORD status)
    {
    FILE *extm_file;
    INT i, k, using_envvar = 0;
    unsigned int code_val;
    TEXT *path_var, *temp;
    TEXT line[MAX_PNAME], file_path[MAX_PNAME];
    DIR *dir_status;
    INT tm_id, found_file = 0, found_status = 0, count = 1;   

    struct  dirent  *deEntry;

    tm_id = (status & EXTM_S_MODULE_MASK)>>12;
    if(tm_id > EXTM_LAST_TM || tm_id < EXTM_FIRST_TM)
	return "ERROR: status has wrong TM_ID";

// if LTX_EXTMLIB specified, check both LTX_EXTMLIB and LTXHOME
    path_var =  getenv("LTX_EXTMLIB");
    if(path_var)
	count = 2;

    for(k=0; k<count; k++)
    {
	if (count == 2 && k == 0)       // LTX_EXTMLIB is set, check LTX_EXTMLIB first
	    sprintf(file_path, "%s/%s/include/", path_var, EXTM_LIBS[tm_id-EXTM_FIRST_TM]);
	else
	{
	    path_var = (char *)ltxhome();
	    if(path_var == NULL)
		return "ERROR: neither LTX_EXTMLIB nor LTXHOME defined";
	    sprintf(file_path, "%s/extm/%s/include/", path_var, EXTM_LIBS[tm_id-EXTM_FIRST_TM]);
	}
        if( (dir_status = opendir(file_path)) == NULL)
        {
	    if (count == 2 && k == 0)
		continue;
	    snprintf(error_msg, sizeof(error_msg), "ERROR: directory '%s' cannot be opened", file_path);
	    return error_msg;
        }

        errno = 0;
        while( true )
        {
            deEntry = readdir(dir_status);
            if (deEntry == NULL || errno != 0)
                break;
	    if(strcmp(deEntry->d_name, EXTM_STATUS_MSG_FILE) == 0)
	    {
	        found_file = 1;
	        break;
	    }
        }
/*		if (errno != 0)
		{
			char szError[1024];
			strerror_r(errno, szError, 1024);
			fprintf(stderr, "get_extm_status_msg() : readdir_r error: errno #%d, %s\n", errno, szError);
        }
*/
	closedir(dir_status);
        if(found_file == 0)
        {
	    if (count == 2 && k == 0)
		continue;
	    snprintf(error_msg, sizeof(error_msg), "ERROR: file '%s' not found in directory '%s'", EXTM_STATUS_MSG_FILE, file_path);
	    return error_msg;
        }
	else
	    break;
        }

    strcat(file_path, EXTM_STATUS_MSG_FILE);
    extm_file = ltxhome_fopen(file_path, "r");
    if( extm_file != NULL)
        {
        // skip comment lines in the file
	do
            {
	    if(fgets(line, sizeof(line), extm_file) == NULL)
	    {
  	        fclose(extm_file);
		return "EXTM fault; standard status message not found";
	    }	
            } while(strncmp(line, "0x", 2));

        // get the line with status; the file is ordered and increased by 1
        // first EXTM_MAX_RESERVED reserved for global codes

	while(found_status == 0)
            {
	    sscanf(line, "%x", &code_val);
	    if(code_val == status)
                {
		found_status = 1;
		break;
                }
	    if(fgets(line, sizeof(line), extm_file) == NULL)
		break;
            }

	fclose(extm_file);
	if(found_status == 0)
        return "EXTM fault; standard status message not found";
      
	
    temp = strstr(line, "\"");

	i = 1;
	while(temp[i] != '\0' && temp[i] != '\"')
	{
	    extm_msg[i-1] = temp[i];
	    i++;
	}
	extm_msg[i-1] = '\0';
    
    /*
     *  Check if current STATUS matches detailed error msg in shared memory
     *  Return detailed msg if it is the same status code
     *
     */
    if (util_tcid>=0)
        {
        if ((util_extm_shmid = shmget (EVX_GET_KEY(util_tcid,EXTM_STATUS_KEY_OFFSET), 0, 0 )) >= 0)
            {
            extm_globals_util = (extm_TC_Globals *)shmat (util_extm_shmid, NULL, SHM_RDONLY); 
            
            if (extm_globals_util) 
                {  
                if (status == extm_globals_util->status) /* Return detailed status message */
                    {
                    if (strchr (extm_msg, '%'))
                       snprintf(extm_msg, sizeof(extm_msg), "\n\tFault occurred in File - %s - at Line # %d: Status Code 0x%x\n\tFault Message: %s",extm_globals_util->filename, extm_globals_util->line_num ,status, extm_globals_util->details);
                    else
                       {
                       i = strlen(extm_msg);
                       snprintf(&extm_msg[i], sizeof(extm_msg) - i, "\n\tFault occurred in File - %s - at Line # %d: Status Code 0x%x\n\tFault Message: %s", extm_globals_util->filename, extm_globals_util->line_num ,status, extm_globals_util->details);
                       }
                    shmdt ((char *)extm_globals_util);
                    return extm_msg;
                    }
                }
            }
        }

        return extm_msg;
        }
    snprintf(error_msg, sizeof(error_msg), "ERROR: file '%s' cannot be opened", EXTM_STATUS_MSG_FILE);
    return error_msg;
    }
/*-h- static void set_util_tcid( INT tcid)
 *
 *    Sets the util_tcid static for each process that utilizes 
 *    extm status shared memory  
 */
 
VOID  set_util_tcid( INT tcid)
{ 
        util_tcid = tcid;
        return;

}
TEXT *get_extm_cx_status_msg(LWORD /*status*/)
{
    if (util_tcid>=0)
        {
        if ((util_extm_shmid = shmget (EVX_GET_KEY(util_tcid,EXTM_CX_STATUS_KEY_OFFSET), 0, 0 )) >= 0)
            {
            extm_cx_globals_util = (extm_CX_Globals *)shmat (util_extm_shmid, NULL, SHM_RDONLY); 
            
            if (extm_cx_globals_util) 
                {  
                if (strlen(extm_cx_globals_util->fault_buf)<512) /* Return detailed status message */
                    strcpy(cx_msg,extm_cx_globals_util->fault_buf);
                else
                    strcpy(cx_msg,"Fault buffer too large");
                 
                shmdt ((char *)extm_cx_globals_util);
                return cx_msg;
                }
            }
        }
    strcpy(cx_msg,"Error attempting to retrieve fault message from shared memory");
    return cx_msg;
}
  

/* end of file */
