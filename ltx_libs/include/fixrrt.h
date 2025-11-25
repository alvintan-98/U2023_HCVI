/*
**      This source file is the property of LTX Corporation.
**          Copyright 1986-1994, LTX Corporation, Westwood, MA.
**
**  fixrrt.h   --   Communications definitions for resource table setup.
**
**
**  Revision History:
**
**  02-05-15    phu     Disabled ALIGN_WORD/ALIGN_BYTE macros in struct defs.
**  95-07-25    rjn     Fixed TBOOL to align on BYTE, not word
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.
**  06-05-89    FLB     Originated file so that the TC and TCIF would agree upon
**                          the definition of the structure used to setup a
**                          resource table entry.
*/

#ifndef FIXRRT_H
#define FIXRRT_H
#include "ltx_std.h"
                     
#define NO_BANK     0

typedef struct
    {
    WORD  tmid ;
    TBOOL tc_based ;
    TBOOL is_multiple ;
    WORD  use_socket ;
    WORD  bank ;

    } RRT_ENTRY_HDR ;


#endif

