/*
 *  genutil.cxx - functions of general utility
 *
 *  Revision History:
 *  ~~~~~~~~~~~~~~~~~
 *  96-10-09    bobg    SPR 9062: In error(): Replaced call to vsprintf()
 *                         by call to vfprintf().
 *  95-11-02    jfs     Fixed sprintf compiler warnings for SPR 7725.
 *  95-03-27    jfs     reinserted tval_cmp and tval_write which were
 *                        (inadvertently??) deleted by Alski.
 *  Nov-01-94   jfs     changed error to call abort rather than exit to
 *                         allow signal handlers to generate specially
 *                         named core files.
 *  18-Feb-94   alski   Made it portable.
 *  15-Jul-93   JHP     Added some debug output
 *  30-Jun-91   JHP     Added flush of stderr and stdout to error()
 *  ??-???-90   ALLA    Created
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include "stdio.h"
#include "string.h"
#include "generic.hxx"
#include "strm.hxx"

INT errcnt = 0;
BOOL stop_on_error = YES;
static BOOL debug = NO;


