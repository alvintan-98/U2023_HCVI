/* 
 *  dlist_cl.h -- Prototype include file for dlist_cl.c
 *
 *  Revision History:
 *  11-07-91    Blitz   Created -- merged original dlist_cl.h into here
 */
#ifndef DLIST_CL_PH 
#define DLIST_CL_PH 
#include "dlog_filter.h"

/***** original dlist_cl.h begins next ***********/


/* 
 *          Copyright 1988 - 1990, LTX Corporation
 */
/*
 *  Revision History:
 *
 *  12-12-89    Dick    - added support for quick filter syntax
 *  05-04-89    Dale    - added support for label command
 *  01-15-89    Dick    - added DLIST_C_SUMMARY
 *  11-26-88    Dick    - added DLIST_C_DPLOT_PRINT
 *  09-10-88    Dick    - added DLIST_C_DLOG
 *  09-06-88    Dick    - changed CL_DLIST_CMDS to CL_DLOG_CMDS
 *  04-25-88    Dick    - original
 */

#define DLIST_C_DLIST       (CL_DLOG_CMDS + 0x0001)
#define DLIST_C_MATCH       (CL_DLOG_CMDS + 0x0002)
#define DLIST_C_DPLOT       (CL_DLOG_CMDS + 0x0003)
#define DLIST_C_DPLOT_PRINT (CL_DLOG_CMDS + 0x0004)
#define DLIST_C_DLOG        (CL_DLOG_CMDS + 0x0005)
#define DLIST_C_SUMMARY     (CL_DLOG_CMDS + 0x0006)
#define DLIST_C_TITLE       (CL_DLOG_CMDS + 0x0007)
#define DLIST_C_SUBTITLE    (CL_DLOG_CMDS + 0x0008)
#define DLIST_C_LEGEND      (CL_DLOG_CMDS + 0x0009)
#define DLIST_C_LABEL       (CL_DLOG_CMDS + 0x000A)
#define DLIST_C_HEADER      (CL_DLOG_CMDS + 0x000B)
#define DLIST_C_FILTER      (CL_DLOG_CMDS + 0x000C)

/* Token types */

#define DLIST_RANGE     1001
#define DLIST_COMMA     1002

/* Tokenizing error messages */

#define DLIST_MALFORMED_EXPR    100

/****** original dlist_cl.h ends here ********/



#ifdef _LTX_CXX
extern "C" 
    {
#endif

#ifndef EXCLUDE_PROTOTYPES
        /* Place object prototypes here */



#ifdef _LTX_PROTOTYPES
        /* Place full ANSI prototypes here */

extern    BOOL dlist_cl_cmds 
    (
    TEXT    *cmd

    );
       
extern      VOID    dqf_init_filter
    (
    WORD        init_type,
    DQF_FILTER  *filter
    );

#else
        /* _LTX_PROTOTYPES not defined, place old style routine definitions here */

extern    BOOL dlist_cl_cmds ();
extern    VOID dqf_init_filter ();

#endif /* _LTX_PROTOTYPES */

#endif /* EXCLUDE_PROTOTYPES */

#ifdef _LTX_CXX
    }
#endif

#endif




