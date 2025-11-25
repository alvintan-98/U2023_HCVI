/*
 *   This source file is the property of LTX Corporation.
 *           Copyright 1992,1994, LTX Corporation
 *
 * sim_fp_faults.c  -- TC SIMulator code to support the handling of Floating
 *                          point exception errors
 *
 * Revision History:
 *      
 *  12/20/94    bkd     Added sun_sigfpe_handler() for handling fp exceptions
 *                          on suns.
 *  05/27/94    bkd     Added code to shut down DBUS and debug sockets in case
 *                          we ever start exiting program on unknown fp exception.
 *  10/22/92    pk      SPR #'s 2470,3068,3225 - created this file to implement
 *                          TCOS Floating point exception handling functionality
 *                          in the TC SIMulator
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <stdarg.h>
#include <math.h>
#include <setjmp.h>
#ifdef LINUX_TARGET
#include <fenv.h>
#endif

