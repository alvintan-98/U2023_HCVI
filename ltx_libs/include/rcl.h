/* rcl.h    -   include file for Remote Command Line 
 *
 * Revision History
 * ~~~~~~~~~~~~~~~~
 * 04-08-94    alski  Cleaned out mailbox specific stuff.
 * ??-??-??    jfs    Created.
 */
#ifndef RCL_H
#define RCL_H

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"

extern   ANSI INT   rcl_chan (void);
extern   ANSI VOID  rcl_cleanup (void);
extern   ANSI VOID  rcl_print (TEXT *);
extern   ANSI VOID  rcl_setup (void);

#endif /* RCL_H */
