/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation, Westwood, MA.
 */
/*
 *  TESTER ARCHIVE - related PROC routines
 *
 *  REVISION HISTORY    ( Most recent first )   :
 *
 *  1998-12-22  ll      spool dlog file corrected (LTXun01865)
 *  1998-08-04  ll      created
 *
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>
#include <ctype.h>
#include <sys/types.h>

#include <nic/tad_init.h>
#include "include/proc_args.hxx"
#include <mtplib/evx_typedefs.hxx>  // for sighandler_t

/* global variables*/
static BOOL    ta_enabled = FALSE;
static PfxList file_pfx_list;

extern void thread_log_event(const char *format, ...);  // in thread_logs.cxx


/*-h- VOID proc_init_ta( VOID )
 * 
 * It initializes Teste Archive on the PROC
 */
VOID proc_init_ta( VOID )
    {
    WORD err_code = 0;
    
    ta_init_set_verbose_mode( TA_INIT_MSG_NORMAL );
    ta_enabled = ta_init( sim_tester_name, file_pfx_list, &err_code );
    thread_log_event( "Tester Archive %s\n", ta_enabled ? "ENABLED" : "DISABLED" );
    }

