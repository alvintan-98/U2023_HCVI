/* Copyright (c) 1996,1997  Credence Memory Systems -*- C -*-
 *
 * kansi.h -- include for ANSI C library support in C Hooks
 *
 * This file includes all of the required files to support the ANSI C library
 *
 */

#ifndef KANSI_H
#define KANSI_H

#include <ar.h>
#include <assert.h>
#include <ctype.h>
/*Use the library functions rather than the macros for reliability*/
#undef	isalpha
#undef	isupper
#undef	islower
#undef	isdigit
#undef	isxdigit
#undef	isspace
#undef ispunct
#undef isalnum
#undef isprint
#undef	isgraph
#undef iscntrl

#include <errno.h>
#include <fastmath.h>
#include <fcntl.h>
#include <grp.h>
#include <ieeefp.h>
#include <locale.h>
#include <math.h>
#include <paths.h>
#include <process.h>
#include <pwd.h>
#include <reent.h>
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unctrl.h>
#include <unistd.h>


#endif /* KANSI_H */
/* DO NOT ADD ANYTHING BELOW THIS LINE */
