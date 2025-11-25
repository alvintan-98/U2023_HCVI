/*******************************************************************************

Copyright (C) LTX Corp. 2007-2008 ALL RIGHTS RESERVED

Module : getexename.cxx

Purpose:

The getexename() function copies the file name of the currently running
executable to the array pointed to by buf, which is of length size.

Tabs: set at 4 places.

History:
	2008.03.11 - Michael Holman
		- Moved from sts.cxx.

*******************************************************************************/

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <assert.h>
#include <limits.h>      // PATH_MAX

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
    const char* name = 0;
#if defined (__linux)
    const char* proc_path = "/proc/self/exe";
    char path_buf[PATH_MAX]; // local buf since we cannot otherwise know if size was too small
    /* read the symbolic link */
    int len = readlink(proc_path, path_buf, PATH_MAX-1);
    if (len > 0)
    {   path_buf[len] = '\0'; // readlink does not NUL-terminate
        if (size > static_cast<size_t>(len))
        {   // copy & return pointer to only the filename portion
            strcpy(buf, path_buf); // safe because we know buf is big enough
            name = strrchr(buf, '/');
		    if (name && *name != '\0') { ++name; } // move past '/'
		    else { name = buf; }
        }
    }
#elif defined (__sun)
    // Solaris
    const char* proc_path = "/proc/self/psinfo";
    int fd, len;
	while ((fd = open(proc_path, O_RDONLY)) < 0 && errno == EINTR);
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
#else
    // name will be NULL so use the default (pid as a string) for other OSs for now
#endif
    if (!name)
    {   // there was an error, return a default string
        long pid = static_cast<long>(getpid());
        if (snprintf(buf, size, "%ld", pid) < 0)
        {   *buf = '\0'; // a really pathetic default
        }
        name = buf;
    }
    return name;
}


