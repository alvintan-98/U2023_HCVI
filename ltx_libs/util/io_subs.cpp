/* 
 * io_subs contains general purpose routines for encoding and decoding 
 * various internal types into displayable character strings.
 *
 *
 *
 * 
 *     REVISION HISTORY :  most recent first     
 *                 
 *  Revision History:
 *  
 *  96-04-16    inna    SPR 8654: fixed compiler's warning messages.
 *  96-03-20    sherryl Removed ltx2_list_str, ltx2_str_str and ltx2_set_str since
 *                          they are buggy and no one uses them anymore.
 *  95-11-01    jfs     Fixed unsigned < 0 test in long_int_to_buf() and printf
 *                        warning in ltx2_set_str().
 *  94-Jan-15   judd    Added include for <stdlib.h> for 5.0.
 *  11-12-91    FLB     Changed routine str_to_flt such that it returns 0.0 when there
 *                          is an error.
 *                      Added comment to routines short_int_to_buf and long_int_to_buf
 *                          indicating problems when base is excessive.
 *  09-09-91    FLB     Converted code to be ANSI compliant when ANSI is defined.
 *                      Removed redefinition of IMPORT so that the ltx_std.h definition
 *                          would be used as elsewhere.
 *                      Changed objects _dtens, _dzero and _ntens to static since that
 *                          is what it seems that they should be.
 *  01-31-90    ajb     Changed <ltx_std.h> to "include/ltx_std.h"
 *  04-05-88    NDG     Added strint_sts which checks for overflow
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h> 
 
#include "include/util.h" 

/*-p-   FLOATING CONSTANTS
 * 
 *      These constants are used in floating point conversion routines.
 */ 

static DOUBLE _dtens[] = 
                    {
                    1.0E+0,
                    1.0E+1,
                    1.0E+2,
                    1.0E+4,
                    1.0E+8,
                    1.0E+16,
                    1.0E+32,
                    1.0E+64,
                    1.0E+128,
                    1.0E+256,
                    };

static COUNT _dzero[]  = { 0, 0, 0, 0 };        /*  DOUBLE  0.0  */

static COUNT _ntens    = { 10 };
 


