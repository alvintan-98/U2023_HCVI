/* sts.cxx -- error handling object
 *
 *  Copyright 1990-2007, LTX Corporation, Westwood, MA
 *
 *  Revision History:
 *  ~~~~~~~~~~~~~~~~~
 *
 *  2007-10-16 m.holman Added debug logging, made thread-safe and use snprintf.
 *  99-07-13    alam    Changed sys_errlist[] to strerror() for Solaris 7
 *  Nov-01-94   jfs     Altered ::error and ::crash to call abort rather than
 *                         exit to allow application signal handlers to
 *                         create core files.
 *  02/13/94    judd    Changed sprintf to vsprintf in STS::error to get
 *                      args formatted properly.
 *  06/30/91    JHP     Changed crash() to flush stdout and stderr before dieing
 *  01/14/90    JHP     Explicitly named action for sts_die (STS_DIE).
 *                      Increased the size of the error message buffers to
 *                      10K.  Truncate the actual error message to 256 bytes
 *                      so that STS doesn't have to be 10K large.
 *                      Changed error() and crash() so that they save a
 *                      traceback before dieing.
 *  11/1/90     JHP     Created
 */

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <errno.h>

#include "include/sts.hxx"


#include <assert.h>
#include <limits.h>      // PATH_MAX
#include <sys/stat.h>    // chmod
#include <sys/time.h>    // gettimeofday
#include <time.h>        // localtime_r etc.
#include <pthread.h>     // for pthread_self() 

const char* getexename(char* buf, size_t size);
const char* time_stamp_us(char* buf, size_t buf_len);
const size_t DATETIME_BUF_SIZE = 256;



/*-h-   VOID STS::error (code, fmt, fmt_args...)
 *
 *      STS_CODE        code        - error code (from LTX codes or Aegis)
 *                                    if code is UNIX_STS, the error is assummed
 *                                    to be a unix error -- the code is filled
 *                                    with errno and the unix error is added to
 *                                    the error message.
 *      const TEXT      *fmt        - printf style format string
 *      <any_type>      fmt_args    - arguments to format string
 *
 *      error() specifies the code and message of an error.  The action
 *      depends on the action setting of the sts object (specified in the
 *      constructor).  The supported actions are:
 *
 *          STS_DIE     - print message and terminate program with the specified
 *                        status code
 *          STS_MSG     - store code and message for use by caller
 *          STS_WARN    - print warning
 *
 *      An action routine can also be specified.  If specified it overrides the
 *      specified action - the routine is called and it determines what to do
 *      with the error.
 *
 *      Normally any caller to error() should return after making the call.
 */
void STS::error (STS_CODE code, const TEXT *fmt, ...)
{
    va_list args; //TEXT    **arg = &fmt;
    va_start (args, fmt);

    TEXT    msg[10240]={0};
    TEXT    uerr[10240]={0};
    TEXT    whole_msg[10240]={0};

    //if it's a unix error
    if (code == UNIX_STS)
    {
        //build the status code
        st_code = code = code | errno; // what? msh
        //build the error message
        vsnprintf (msg, sizeof(msg), fmt, args); // arg[1], arg[2], arg[3], arg[4]);
#if defined (__sun)
        const char* errno_txt = strerror(errno); // MT-safe in Solaris
#elif !defined (STRERROR_R_CHAR_P) && (defined (__GLIBC__) && __GLIBC__ >= 3 || (__GLIBC__ == 2 && __GLIBC_MINOR__ >= 4))
        const char* errno_txt = strerror_r(errno, uerr, sizeof(uerr)) == 0 ? uerr : ""; // standard form (returns int)
#else
        const char* errno_txt = strerror_r(errno, uerr, sizeof(uerr)); // glibc non-standard extension
#endif
        snprintf(whole_msg, sizeof(whole_msg), "Unix Error: %s: errno %d - %s", msg, errno, errno_txt);
    }
    else // normal code
    {
        vsnprintf (whole_msg, sizeof(whole_msg), fmt, args); // [1], arg[2], arg[3], arg[4]);
        st_code = code;
    }
    va_end(args);

    if (getenv("LTX_STS_LOG_ENABLE"))
    {
        char filename[PATH_MAX];
        char log_name[PATH_MAX];
    	char date_time[DATETIME_BUF_SIZE];
        snprintf(log_name, PATH_MAX, "/var/tmp/sts.%s.log", getexename(filename, PATH_MAX));
        FILE* pf_sts_log = fopen(log_name, "a");
    	const int open_perms = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH; // 0666 rw-rw-rw- octal file permissions
    	if (pf_sts_log)
    	{   chmod(filename, open_perms);
    	}
        else
        {
            fprintf(stderr, "Failed to create STS log file %s\n", log_name);
            pf_sts_log = stderr; // route all outputs to stderr
        }
        fprintf(pf_sts_log, "%s - tid=%lu - %s\n", time_stamp_us(date_time, DATETIME_BUF_SIZE), pthread_self(), whole_msg);
        fflush(pf_sts_log);
    	fclose(pf_sts_log);
    }
    //copy the entire error message into our buffer, truncating if necessary
    strncpy (err_msg, whole_msg, 256);
    err_msg[255] = '\0';

    //if there is an error handling routine
    if (action_rtn)
    {
        action_rtn (st_code, err_msg);
    }
    else if (act == STS_DIE)
    {
        fprintf (stderr, "%s\n", whole_msg);
        fprintf (stderr, "Code = 0x%lx\n", code);
        fflush (stdout);
        fflush (stderr);
        abort ();
    }
}

/*-h-   VOID STS::error (fmt, fmt_args...)
 *
 *      const TEXT      *fmt        - printf style format string
 *      <any_type>      fmt_args    - arguments to format string
 *
 *      This version of error() specifies just the message of an
 *      error.  The action depends on the action setting of the sts
 *      object (specified in the constructor).  See the above error()
 *      method for more details.
 *
 *      An action routine can also be specified.  If specified it overrides the
 *      specified action - the routine is called and it determines what to do
 *      with the error.
 *
 *      Normally any caller to error() should return after making the call.
 */
void STS::error(const char *fmt, ...)
    {
    va_list args;
    va_start (args, fmt);

    TEXT    whole_msg[10240];
    vsnprintf (whole_msg, sizeof(whole_msg), fmt, args);

    st_code = STS_ERROR;

    //copy the entire error message into our buffer, truncating if necessary
    strncpy (err_msg, whole_msg, 256);
    err_msg[255] = '\0';

    //if there is an error handling routine
    if (action_rtn)
        action_rtn (st_code, err_msg);
    }

/*-h-   VOID crash (code, fmt, fmt_args...)
 *
 *      STS_CODE        code        - error code (from LTX codes or Aegis)
 *      TEXT            *fmt        - printf style format string
 *      <any_type>      fmt_args    - arguments to format string
 *
 *      crash() prints out the error message to standard error and terminates
 *      the program with the indicated status.  It should be used when there
 *      is no status argument to return or the error is known to be always
 *      fatal.  error() is preferable whenever possible.
 */

void crash(STS_CODE , const char *fmt, ...)
{

    va_list args; //TEXT    **arg = &fmt;
    va_start (args, fmt);

    fprintf (stderr, fmt, args);
    fflush (stdout);
    fflush (stderr);
    abort ();
}



/*****************************************************************************
* *** time_stamp_us ***
*
*  DESCRIPTION:
*	Writes a timestamped file string to the supplied buffer with microseconds.
*	Uses strftime format string. No newline is printed unless it is incorporated
*	into the format string. Returns a pointer to the supplied buffer.
*****************************************************************************/
const char* time_stamp_us(char* buf, size_t buf_len)
{
	struct timeval tv_now;
	gettimeofday(&tv_now, 0);
	struct tm tm_now;
	localtime_r(&tv_now.tv_sec, &tm_now); // implicit_cast (both are long)
	size_t n = strftime(buf, buf_len, "%Y-%m-%d %T", &tm_now);
	if (n > 0 && n < buf_len) { snprintf(&buf[n], buf_len-n, ".%6.6d", static_cast<signed int>(tv_now.tv_usec)); }
	return buf;
}


#ifdef __sun	
#define	_STRUCTURED_PROC 1 // get new structured proc file system support
#include <sys/procfs.h>  // Solaris: psinfo stuff
#include <fcntl.h>       // Solaris: open
#endif

/*
 * getexename - Get the file name of the currently running executable
 *
 * Linux portion based on code from getexename function by:
 * Nicolai Haehnle <prefect_@gmx.net>
 *
 * The getexename() function copies the file name of the currently running
 * executable to the array pointed to by buf, which is of length size.
 * In Linux it actually copies the full path but returns a pointer to only the
 * file name portion. Solaris doesn't support the full path, so the buffer
 * will contain the name of the executable (and perhaps truncated at that).
 *
 * In Solaris the struct psinfo structure is used to obtain the file name.
 * The current implementation of Solaris (SunOS 5.8) supports only 15 chars
 * for the file name though it is possible to get more via the pr_psargs string
 * which holds up to 79 chars and has the command line. This may or may not
 * include the path or full path depending on how the executable was invoked.
 * The only thing you can count on in Solaris is getting at least 15 chars of
 * the file name, but supply a larger buffer since you may get more. If it is
 * benefical the function gets the name from pr_psargs.
 *
 * If there is an error and the name cannot be determined or the buffer size
 * is too small, the name "<pid>" (where <pid> is the current process ID) is
 * returned. If there is an error formatting this then the null string "" is
 * returned. A NULL (0) is never returned and buf will always be terminated.
 *
 */
const char* getexename(char* buf, size_t size)
{
	assert(buf != NULL);
	assert(size > 0);
    char path[PATH_MAX];
    signed int pid = static_cast<signed int>(getpid());
    const char* name = 0;
#if defined (__linux)
    if (snprintf(path, sizeof(path), "/proc/%d/exe", pid) > 0)
    {
        /* Now read the symbolic link */
        int len = readlink(path, buf, size-1);
        if (len > 0)
        {   buf[len] = '\0'; // readlink does not NUL-terminate
            // return pointer to only the filename portion
            name = strrchr(buf, '/');
			if (name && *name != '\0') { ++name; } // move past '/'
			else { name = buf; }
        }
    }
#elif defined (__sun)
    // Solaris
    if (snprintf(path, sizeof(path), "/proc/%d/psinfo", pid) > 0)
    {
        int fd, len;
		while ((fd = open(path, O_RDONLY)) < 0 && errno == EINTR);
        if (fd >= 0)
        {
	        struct psinfo info;
            while ((len = pread(fd, &info, sizeof(info), 0)) < 0 && errno == EINTR);
            if (len == sizeof(info))
            {
                // pr_fname might be quite small (16) whereas pr_psargs may be larger (80)
                // make sure that the pr_fname appears in the pr_psargs in case a link was used
                if (strstr(info.pr_psargs, info.pr_fname) && strlcpy(buf, info.pr_psargs, size) < size)
                {    
                    // trim off any arguments
                    char* s = strchr(buf, ' ');
                    if (s) { *s = '\0'; }
                    // return pointer to only the filename portion
                    name = strrchr(buf, '/');
                    if (name && *name != '\0') { ++name; } // move past '/'
                    else { name = buf; }
                    if (strlen(name) < strlen(info.pr_fname))
                    {   // path left file name portion truncated; get more from pr_fname field
                        if (strlcpy(buf, info.pr_fname, size) < size)
                        {   name = buf;
                        }
                    }
                }
                else if (strlcpy(buf, info.pr_fname, size) < size)
                {   name = buf;
                }
            }
            while (close(fd) < 0 && errno == EINTR);
        }
    }
#else
    // name will be NULL so use the default (pid as a string) for other OSs for now
#endif
    if (!name)
    {   // there was an error, return a default string
        if (snprintf(buf, size, "%d", pid) < 0)
        {   *buf = '\0'; // a really pathetic default
        }
        name = buf;
    }
    return name;
}


