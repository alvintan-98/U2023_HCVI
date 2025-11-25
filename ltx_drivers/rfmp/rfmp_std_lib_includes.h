/*******************************************************************************
 *             Copyright 1999, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * rfmp_std_lib_includes.h  --  This file contains standard library includes
 *                             that every C or C++ file gets.
 * 
 *******************************************************************************
 */

#ifndef RFMP_STD_LIB_INCLUDES_H
#define RFMP_STD_LIB_INCLUDES_H

/* These includes must go before any other includes in the file
 * to avoid clashes with ltx-defined stuff
 */
#include <assert.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "include/tm_arch.h"
#include "include/ltx_std.h"
#include "include/tm_dbx_lib.ph"
#include "include/tm_macros.h"
#include "include/rfmp.h"
#include "include/rfmp_enum_strings.h"

#endif  

