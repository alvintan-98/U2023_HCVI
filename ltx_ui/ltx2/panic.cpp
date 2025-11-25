//
// Revision History:
// ~~~~~~~~~~~~~~~~~
// Nov-01-94  jfs      Changed exit to call abort, allowing signal handler to
//                     cause generation of core file.
// 02-10-94   alski    Changed EXIT_FAILURE to 1 since Apollo's POSIX is a mess.
// 02-01-94   alski    Removed Apollo-isms.
//

#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

#include "include/panic.h"
#include "include/util.h"
#include "include/ltx2.h"

/*-h-   VOID panic (const char *s, ...)
 *
 *      TEXT    *s      - pointer to panic message
 *      ...		- printf style arguments to s
 *
 *      Compiler HELP, prints message when all is lost 
 *      Also dumps a traceback.
 */

VOID panic(const char *s, ...) 
{   
    /* TEXT    **arg = &s ;  */ /* !!! */
    va_list args;
    va_start (args, s);

    TEXT    panic_text[MAX_ERR_SIZE];
    vsprintf (panic_text, s, args);
    printf("Internal Error! %s\n", panic_text);

    va_end (args);

    fflush (stdout);

	abort ();
//    save_tb();
//    apollo_tb (stream_$stdout);    
}           
