/*******************************************************************************

Copyright (C) LTX Corp. 2007-2008 ALL RIGHTS RESERVED

Module : getexename.hxx

Purpose:

The getexename() function copies the file name of the currently running
executable to the array pointed to by buf, which is of length size.

Tabs: set at 4 places.

History:
	2008.03.11 - Michael Holman
		- Moved from sts.cxx.

*******************************************************************************/


#ifndef GETEXENAME_HXX
#define GETEXENAME_HXX

#include "stddef.h"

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
const char* getexename(char* buf, size_t size);


// std::string support if <string> is included
#if defined(_CPP_STRING) || defined(__STD_STRING) || defined(_GLIBCXX_STRING) || defined(USE_STD_STRING)
#include <limits.h> // PATH_MAX
inline std::string& getexename(std::string& s)
{
    char buf[PATH_MAX];
    const char* name = getexename(buf, PATH_MAX);
    s = name;
    return s;
}

inline std::string getexename()
{
    char buf[PATH_MAX];
    const char* name = getexename(buf, PATH_MAX);
    std::string s = name;
    return s;
}

// return the full path if supported (Linux)
inline std::string& getexepath(std::string& s)
{
    char buf[PATH_MAX];
    getexename(buf, PATH_MAX);
    s = buf;
    return s;
}

inline std::string getexepath()
{
    char buf[PATH_MAX];
    getexename(buf, PATH_MAX);
    std::string s = buf;
    return s;
}
#endif


#endif // GETEXENAME_HXX

