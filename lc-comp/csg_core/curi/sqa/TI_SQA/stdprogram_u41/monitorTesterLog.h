 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : monitorTesterLog.h                
        VERSION NO.     : 1.3
        FILE CREATED    : 11/29/12 14:31:35
        PREVIOUS DELTA  : 03/20/04 09:25:11
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.monitorTesterLog.h
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  monitorTesterLog.h               ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     09/28/03    First releae of monitorTesterLog     ***/
/***                            This file is exactly as LTX releases ***/
/***                            with this header added. All TI mods  ***/
/***                            must go in handleLine.c              ***/
/***        1.2     01/24/04    Verification programs are diags      ***/
/***        1.3     03/20/04    Fix from LTX to handle exit trigger  ***/
/***                                                                 ***/
/***********************************************************************/

/*
 *   Copyright 2002, LTX Corporation, Westwood, MA
 *
 * monitorTesterLog.h -- include file for the program to monitor the
 *                       tester_log file
 *
 * Revision History:
 * Date       Change
 * ~~~~~~~~~~ ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * 2004-02-25 SPR 83357 - Exit when detect presence of monitorTesterLogExit
 *            file in user_data and have -noexit switch to supress this.
 *            Version 1.2
 * 2003-12-12 SPR 79525 - Added support for checking verification programs.
 *            Version 1.1
 * 2002-09-25 Created Version 1.0
 *
 */

/* Version of this program. Update only when significant changes. */
#define MONITOR_TESTER_LOG_VERSION "1.2"

/* Maximum number of verification paths we can handle. At the first 
 * writing we need 2, so increase by an order of magnitude. */
#define MAX_VERIFICATION_PATHS 20
#define MAX_VERIFICATION_PATH_LEN 512
#define MAX_VERIFICATION_FILE_LINE_LEN 1024

/* Definitions that describe the columns in the log file.*/
#define MAX_LOG_LINE_LEN 1024

#define COLUMN_DATE_START  0
#define COLUMN_DATE_LEN   10

#define COLUMN_TIME_START 12
#define COLUMN_TIME_LEN    8

#define COLUMN_EVENT_START 22
#define COLUMN_EVENT_LEN 7

#define COLUMN_TYPE_START 31
#define COLUMN_TYPE_LEN   11

#define COLUMN_SOFTWARE_START 44
#define COLUMN_SOFTWARE_LEN   35

#define COLUMN_PATH_START 80
#define COLUMN_PATH_LEN MAX_LOG_LINE_LEN-(COLUMN_DATE_LEN+COLUMN_TIME_LEN+COLUMN_EVENT_LEN+COLUMN_TYPE_LEN+COLUMN_SOFTWARE_LEN)

/* Definitions for other specifics of the log lines. */
#define COMMENT_INDICATOR "--"
#define COMMENT_LENGTH 2
/* The following can be used with strptime(3C) giving it a log line to get a 
 * time structure (struct tm). 
 * Note that the length is the length of the timestamp itself, not the format string.*/
#define TIMESTAMP_FORMAT "%Y-%m-%d  %H:%M:%S"
#define TIMESTAMP_LENGTH 20


/* Enumeration of all the kinds of lines that may appear in the log file */
enum lineType { UNKNOWN=0, BLANK, COMMENT, DIAGNOSTIC, OTHER };

/*
 * The handleLine routine is contained in a separate C file so that
 * it may be replaced easily by a customer written routine.
 *
 * testerName - character name of the tester this line is for
 * headNumber - integer number of the head this line is for
 * type       - type of line this is from lineType enum
 * line       - the line itself
 *
 * handelLine returns 0 on success and non-zero on error.
 *
 * If the return value is less than 0 the calling program will exit.
 *
 * Otherwise (return value of 0 or greater) the calling program continues
 * to run.
 */
extern int handleLine (char *testerName, int headNumber, enum lineType type, char *line);
