/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/*
 *  tad_rtns.c - Tester Archive - misc routines
 *
 *  Revision History:                                                   
 *
 *  02-06-07    sherryl Added date to log lines.
 *  98-11-20    ll      log() function corrected
 *  98-07-21    ll      created
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <limits.h>
#include <dirent.h>
#include <errno.h>
#include <string.h>
#include <ctype.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "tad_rtns.h"
#include "include/util.h"
#include <util/ltx_trans_path.h>


#define  FN_LIST_INIT_LEN   20
#define  FN_LIST_INC_LEN    10

/* global variables */
WORD verbose = FALSE;
FILE *logfile  = NULL;
int  err_output = STDERR_FILENO;


/*-h- FILE *open_throwaway_file_for_write ( TEXT *filename )
 * 
 * Added for SPR 80688
 * Certain files must be opened for writing by the system and if somehow
 * the permissions on the file prevent that we prefer to throw away
 * the file than not send the tester archive email.
 * This routine was written with the file archive/.archive.mime and
 * user_data/.maillog in mind. The former is truly a throw away and is
 * not needed the moment the email is sent. The latter holds the date
 * of the last email transmission and without it we will default to
 * thinking that the last send was 10/1/99. This is far better than
 * never sending again.
 * This routine takes a text file name and tries to open that file for
 * writing. If that fails the file is deleted and we try again.
 * A FILE * is returned on success, otherwise NULL is returned.
 */
FILE *open_throwaway_file_for_write ( TEXT *filename )
{
    FILE *file;

    if ( ! *filename ) {
        log ( LOG_ALL,"tad: open_throwaway_file_for_write(): No filename specified.\n");
        return NULL;
    }

    /* Try to open */
    if( !(file = ltxhome_fopen( filename, "w" ) ) ) {
        log ( LOG_ALL,"tad: open_throwaway_file_for_write(): Cannot open file %s for write. Deleting it now.\n",
              filename);
        
        /* We couldn't open it, try to delete it and if successful retry open */
        if (unlink (filename) < 0 ) {
            char szError[1024]; 
            log ( LOG_ALL,"tad: open_throwaway_file_for_write(): Unable to delete %s for write. Error: %s.\n",
                  filename, strerror_r(errno, szError, 1024));
            return NULL;
        }

        if( !(file = ltxhome_fopen( filename, "w" ) ) ) {
            char szError[1024]; 
            log ( LOG_ALL,"tad: open_throwaway_file_for_write(): After delete still cannot open file %s for write. Error: %s\n",
                  filename, strerror_r(errno, szError, 1024));
            return NULL;
        }
    }
    
    return file;
    
}

/*-h- VOID log ( WORD log_mode, TEXT *format, ... )
 *
 */
VOID log(WORD log_mode, const char *format, ...)
    {
    va_list ap;
    TEXT string[1024] = "";
    INT len = 0;

    date_time_str(string);
    strcat(string, " ");
    len = strlen(string);

    va_start( ap, format );
    vsnprintf(&string[len], 1024 - len - 1, format, ap );
    va_end( ap );

    if( ((log_mode == LOG_ALL) ||  ( log_mode == LOG_VER )) && verbose )
        {
        if( logfile )
            {
            fprintf( logfile, string ); fflush( logfile );
            }
        if( verbose )
            {
            write( err_output, string, strlen(string) );
            }
        }
    }

