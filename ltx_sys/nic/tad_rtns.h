/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/*
 *  tad_rtns.h - Tester Archive - misc routines
 *
 *  Revision History:                                                   
 *
 *  98-07-21    ll      created
 */
#ifndef TAD_RTNS_H
#define TAD_RTNS_H

#include <stdio.h>
#include <time.h>
#include <sys/stat.h>
/* #include <sys/varargs.h> */
#include <stdarg.h>
#include "include/ltx_std.h"

/* logging modes - used in log() */
#define LOG_ALL         0x01                /* print to stderr always */
#define LOG_VER         0x02                /* print to stderr only in verbose mode */

/* global variables */
extern WORD   verbose;          /* verbose flag */
extern FILE   *logfile;         /* log file stream */
extern int    err_output;       /* file descriptor to 'real' stderr - screen */

/* public functions */
extern VOID   log(WORD log_mode, const char *format, ... );
extern FILE  *open_throwaway_file_for_write( TEXT *filename );

#endif /* ifndef TAD_RTNS_H */
