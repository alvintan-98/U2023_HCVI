#ifndef __COMPAT_H_HEADER_INCLUDED__

#ifndef _DISABLE_PLATFORM_HEADER_
// This header is not required for this class,
// however as it specifies platform specific
// items that may be used in general projects
// we include it if not specifically disabled.
#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#endif
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

using namespace std;


#define ms_sleep(a) _SLEEP_MSEC_(a)

////#define strcasecmp(s1, s2) strncmp(s1, s2, strlen(s1))
//#define strequ(s1, s2) (strcmp(s1, s2) == 0)
// inline bool isnullstr(const char* s) { return (!s || *s == '\0') ? true : false; }

// int atoi(const char *buffer);


#ifndef UINT_MAX
#define UINT_MAX ((unsigned int) -1)
#endif



#include "numtoa.hxx"

#define LEGACY_BOOLEAN 1

// typedef std::string zstr;

#define __COMPAT_H_HEADER_INCLUDED__
#endif // __COMPAT_H_HEADER_INCLUDED__
