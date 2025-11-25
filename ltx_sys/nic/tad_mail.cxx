/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/*
 *  tad_mail.c - Tester Archive - e-mail related functions
 *
 *  Revision History:                                                   
 *
 *  02-07-02    sherryl LTXun21099 mail_mime_file() never returns false
 *  02-06-10    sherryl LTXun21730 mail_mime_file() added printing of
 *                          return value to log file when failure
 *  00-09-18    yam     fixed LTXun13253    update_emaillog() crashed
 *  00-03-10    yam     fixed LTXun09931    missing Month 
 *  99-11-05    yam     More information on subject field of mail
 *  98-07-21    ll      created
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <limits.h>
#include <errno.h>
#include <time.h> 
#include <sys/wait.h>
#include <sys/types.h>
#include "include/strlib.h"
#include "include/ltx_names.h"
#include "include/util.h"
#include "tad.h"
#include "tad_mail.h"
#include "tad_rtns.h"
#include "tad_def_param.h"

#define INBUFSIZE           1536                                /* 512 * 3 */
#define LINE_SIZE           72
#define OUTBUFSIZE          LINE_SIZE + 2

extern BOOL debug;

/* global variables */
 TEXT    gzip_command[MAX_COMMAND_LEN+1]     = ARCHIVE_GZIP_COMMAND;
 TEXT    gzipped_suffix[MAX_GZIP_SUFFIX+1]   = ARCHIVE_GZIP_SUFFIX;
 TEXT    mail_script[PATH_MAX+1]             = ARCHIVE_MAIL_SCRIPT;
 TEXT    encrypt_command[MAX_COMMAND_LEN+1]  = ARCHIVE_ENCRYPT_COMMAND;
 TEXT    encrypt_homedir[PATH_MAX+1]         = ARCHIVE_ENCRYPT_HOMEDIR;
 TEXT    encrypt_options[MAX_OPTIONS_LEN+1]  = ARCHIVE_ENCRYPT_OPTIONS;
 TEXT    encrypt_suffix[MAX_ENCRYPT_SUFFIX+1]= ARCHIVE_ENCRYPT_SUFFIX;

/* private functions' declarations */
static BOOL base64_encode_3bytes (TEXT *ptr, FILE *outfile);
static BOOL base64_end_encoding( TEXT *ptr, INT bytes_left, FILE *outfile);
static VOID get_mail_script_shell_name( TEXT *fn, TEXT *outbuf );

/* private variables */
static TEXT MIME_MAIN_BOUNDARY[]=   "----ltx:mime_file-main_boundary-";

static TEXT         base64_encode_tbl [64] =            /* encoding table */
{
    'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P',
    'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', 'a', 'b', 'c', 'd', 'e', 'f',
    'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v',
    'w', 'x', 'y', 'z', '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '+', '/'
};
static TEXT base64_padder = '=';
static TEXT outbuf[OUTBUFSIZE];
static WORD outbuf_idx = 0;

static TEXT tkn_sep[] = " \t\n";

/*-h- BOOL base64_encode_file_stream (FILE *infile, FILE *outfile)
 * infile   - input file stream
 * outfile  - output file stream
 *
 * This function does actual base64 encoding. On success 1 is returned,
 * otherwise 0.
 */
BOOL base64_encode_file_stream (FILE *infile, FILE *outfile)
    {
    TEXT *ptr;
    INT bytes_read;
    INT bytes_encoded;
    TEXT buf[INBUFSIZE];

    /* initialise variables */
    bytes_read = 0;
    bytes_encoded = 0;
    outbuf_idx = 0;

    for( ; ; )
        {
        /* read a chunk of the file into the buffer */
        bytes_read = fread(buf, sizeof(TEXT),INBUFSIZE, infile);

        ptr = buf;
        bytes_encoded=0;

        /* while more then 2 bytes of data in the buffer - encode it using 3 bytes a time */
        while( (bytes_read - bytes_encoded) > 2 )
            {
            if (! base64_encode_3bytes(ptr, outfile))
                {
                 return FALSE;
                }
            ptr = ptr + 3;
            bytes_encoded += 3;
            }
        
        /* when EOF encountered - finish encoding */
        if( feof(infile) )
            {
            if( ! base64_end_encoding(ptr, bytes_read - bytes_encoded, outfile))
                {
                return FALSE;
                }
            break;
            }
        }
    return TRUE;
    }

/*-h- BOOL encrypt_file ( TEXT *fn)
 *
 * Encrypts the file passed in as in_fn. The original file is undisturbed.
 * Returns FALSE on error, otherwise returns TRUE.
 *
 */
BOOL encrypt_file ( TEXT *in_fn)
{

#define LINE_LEN 1024
#define WARNING_TEXT "gpg: WARNING: unsafe"

    FILE *filePtr;
    char line[LINE_LEN+1];
    char linebuf[MAX_COMMAND_LEN + PATH_MAX +1];
    
    if( ( filePtr = fopen( in_fn, "r" ) ) == NULL )      /* Can't open file */
        {
        char szError[1024]; 
        log ( LOG_ALL, "tad: encrypt_file(): Can't find input file: %s\n  Error: %s\n",
              in_fn, strerror_r(errno, szError, 1024));
        return FALSE;
        }
    fclose( filePtr );

    /* Redirect error output to standard output so we can swallow the warning */
    sprintf(linebuf, "%s %s 2>&1", encrypt_command, in_fn );
    
    filePtr = popen(linebuf, "r");
    if( filePtr) {
        while (fgets(line, LINE_LEN, filePtr) != NULL) {
            /* Log any output lines that aren't the unsafe warning */
            if (!strstr(line, WARNING_TEXT)) {
                line[strlen(line)-1] = '\0'; /* remove the newline */
                log(LOG_ALL, "encrypt_file gpg output: %s\n", line);
            }
            else {
                /* If debugging log the unsafe warning too */
                if (debug)
                    log(LOG_VER, "encrypt_file gpg output (dbg): %s\n", line);
            }
        }
        pclose(filePtr);
        
    }
    else {
        char szError[1024]; 
        log ( LOG_ALL, "tad: encrypt_file(): Error executing  command: %s\n  Error: %s\n",
              linebuf, strerror_r(errno, szError, 1024));
        return FALSE;
    }
    
    return TRUE;
}

/*-h- BOOL gzip_file ( TEXT *fn, TEXT *out_fn=NULL )
 * fn       - the name of the file to be gzipped
 * out_fn   - the optional name of the output file
 *
 * This routine compresses the file given by its name
 * using external 'gzip' utility. If the output filename is omitted
 * the output file name is constructed by adding suffix to the input filename.
 * TRUE is returned if everything OK, otherwise FALSE
 */
BOOL  gzip_file ( TEXT *in_fn, TEXT *out_fn )
    {
    FILE *f;
    char linebuf[1024];
    
    if( ( f = fopen( in_fn, "r" ) ) == NULL )      /* Can't open file */
        {
        char szError[1024]; 
        log ( LOG_ALL, "tad: gzip_file(): Can't find input file: %s\n  Error: %s\n",
              in_fn, strerror_r(errno, szError, 1024));
        return FALSE;
        }
    fclose( f );

    snprintf(linebuf, sizeof(linebuf), "%s %s > ", gzip_command, in_fn );
    
    if( !out_fn )   /* no output filename given */
        {
        strcat(linebuf, in_fn);
        strcat(linebuf, gzipped_suffix);
        }
    else
        {
        strcat( linebuf, out_fn );
        }

    int sys_result =  system(linebuf);


    if( sys_result != 0 )
        {
        char szError[1024]; 
        log ( LOG_ALL, "tad: gzip_file(): Error executing  command: %s\n  Error: %s\n",
              linebuf, strerror_r(errno, szError, 1024));
        return FALSE;
        }
    
    return TRUE;
    }


/*-h- BOOL mail_mime_file( TEXT *fn, TEXT *recepients )
 * fn           - file to send
 * recipients   - the list of e-mail adresses to send to
 *
 * This function does the actual mailing.
 */
BOOL mail_mime_file( TEXT *fn, TEXT *recepients )
    {
    TEXT buf[PATH_MAX+1];
    int  ret_val;

    buf[0] = '\0';
    
    /* construct path to mailscript */
    /* first check if the mail script has exec rights set */
    if( access(mail_script, X_OK) == -1 )
        {
        /* mail script doesn't have execution rights - we have to call apropriate shell */
        get_mail_script_shell_name(mail_script, buf);
        }
    /* add parameters */
    strcat( buf, " ");
    strncat( buf, mail_script,PATH_MAX );
    strcat( buf, " " );
    strcat( buf, fn );
    strcat( buf, " " );
    strcat( buf, recepients );

    /* execute command line */

    ret_val =  system(buf);

    if( WIFSIGNALED(ret_val) ||
        WIFSTOPPED(ret_val) ||
        ( WIFEXITED(ret_val) && WEXITSTATUS(ret_val)!=0 ) )
        {
        log( LOG_ALL, "tad: mail_mime_file(): the execution of the mail script failed, return value %d (0x%x)\n",
              ret_val,ret_val );
        log( LOG_ALL, "tad: mail_mime_file(): WIFEXITED(0x%x) : %s, value %d\n", 
             ret_val, WIFEXITED(ret_val) ? "true" : "false", WEXITSTATUS(ret_val));
        log( LOG_ALL, "tad: mail_mime_file(): WIFSIGNALED(0x%x) : %s\n", 
             ret_val, WIFSIGNALED(ret_val) ? "true" : "false");
        log( LOG_ALL, "tad: mail_mime_file(): WIFSTOPPED(0x%x) : %s\n", 
             ret_val, WIFSTOPPED(ret_val) ? "true" : "false");
        }
    // We return TRUE in all cases (success or failure of the mail script).
    // It does not make sense to try to email more than once a scheduled time.
    // See LTXun21099 (TI Dallas testers sending multiple emails per day, /etc/ 775 problem)
    return TRUE;
    }

/*-h- BOOL mime_write_header( FILE *out_mime_file, TEXT *to_addr, TEXT *from_addr, TEXT *subject )
 * out_mime_file    - the output file which is to be a MIME-compliant message
 * to_addr          - the e-mail address of the recepient of the message
 * from_addr        - the e-mail address of the sender of the message
 * customer         - customer name or empty string if unknown
 * site             - site location name or empty string if unknown
 * subject          - the subject field of the message
 *
 * This routine initializes the MIME-compliant message by writing out the header which contains
 * the both (from: and to: ) e-mail addresses and the subject field. The header also defines
 * the boundary which is used in the MIME message to separate consecutive parts of it.
 * Returned value: TRUE on success
 */
BOOL mime_write_header( FILE *out_mime_file, TEXT *to_addr, TEXT *from_addr, 
                               TEXT *subject )
    {

    if( !out_mime_file || !to_addr || !from_addr || !subject )
        {
        log ( LOG_ALL,"tad: mime_write_header(): NULL passed as a one of parameters\n");
        return FALSE;
        }
    fprintf(out_mime_file,"Mime-Version: 1.0\n");
    fprintf(out_mime_file,"To: %s\n", to_addr); fprintf(out_mime_file,"From: %s\n", from_addr);
    if (strlen(customer)) fprintf(out_mime_file,"Customer: %s\n", customer);
    if (strlen(site))     fprintf(out_mime_file,"Site: %s\n", site);
    if (strlen(tester_name))fprintf(out_mime_file,"TesterNAME: %s\n", tester_name);
    if (strlen(tester_ucsn))fprintf(out_mime_file,"TesterUCSN: %s\n", tester_ucsn);
    if (strlen(tester_uc_name))fprintf(out_mime_file,"TesterUCNAME: %s\n", tester_uc_name);
    fprintf(out_mime_file,"LTXOS: %s\n", short_build_info());
    fprintf(out_mime_file,"Subject: %s\n", subject);
    fprintf(out_mime_file,"Content-Type: multipart/mixed; boundary=\"%s\"\n\n",MIME_MAIN_BOUNDARY);
    fprintf(out_mime_file,"This is a MIME encoded message.\n");

    return TRUE;
    }

/*-h- BOOL mime_add_binary_file( FILE *out_mime_file, TEXT *bin_file_name )
 * out_mime_file    - the output stream which is to be a MIME-compliant message
 * bin_file_name    - the name of the binary file to be added to the message
 *
 * This function encodes the binary file given by its name and adds it (with apropriate
 * file's header) to the MIME message.
 * Returned value: TRUE on success
 */
BOOL mime_add_binary_file( FILE *out_mime_file, TEXT *bin_file_name )
    {
    FILE *bin_file = NULL;

    /* check parameters */
    if( !out_mime_file || !bin_file_name )
        {
        log ( LOG_ALL, "tad: mime_add_binary_file(): NULL passed as a one of parameters\n");
        return FALSE;
        }
    /* open the input binary file */
    if( !(bin_file = fopen(bin_file_name,"r") ) )
        {
        char szError[1024]; 
        log( LOG_ALL, "tad: mime_add_binary_file(): cannot open the binary file: %s\n  Error: %s\n",
             bin_file_name, strerror_r(errno, szError, 1024));
        return FALSE;
        }
    
    /* add a blank line and the boundary */
    fprintf(out_mime_file,"\n--%s\n", MIME_MAIN_BOUNDARY);
    
    /* write the file's MIME header */
    fprintf(out_mime_file,"Content-Type: application/octet-stream; name=\"%s\"\n", leafname(bin_file_name) );
    fprintf(out_mime_file,"Content-Transfer-Encoding: base64\n");
    fprintf(out_mime_file,"Content-Disposition: inline; filename=\"%s\"\n\n", leafname(bin_file_name) );

    /* encode the file writing the result directly to the MIME file */
    if( ! base64_encode_file_stream( bin_file, out_mime_file ) )
        {
        log ( LOG_ALL, "tad: mime_add_binary_file(): error while base64-encoding the binary file\n");
        fclose(bin_file);
        return FALSE;
        }

    fclose(bin_file);
    return TRUE;
    }

/*-h- BOOL mime_add_ascii_file( FILE *out_mime_file, TEXT *bin_file_name )
 * out_mime_file    - the output stream which is to be a MIME-compliant message
 * bin_file_name    - the name of the ascii file to be added to the message
 *
 * This function encodes the ascii file given by its name and adds it (with apropriate
 * file header) to the MIME message.
 * Returned value: TRUE on success
 */
BOOL mime_add_ascii_file( FILE *out_mime_file, TEXT *ascii_file_name )
    {
    FILE *ascii_file = NULL;
    TEXT buf[INBUFSIZE];
    INT bytes_read;

    /* check parameters */
    if( !out_mime_file || !ascii_file_name )
        {
        log ( LOG_ALL, "tad: mime_add_ascii_file(): NULL passed as a one of parameters\n");
        return FALSE;
        }
    /* open the input asciifile */
    if( !(ascii_file = fopen(ascii_file_name,"r") ) )
        {
        char szError[1024]; 
        log( LOG_ALL, "tad: mime_add_ascii_file(): cannot open the ascii file: %s\n  Error: %s\n",
             ascii_file_name, strerror_r(errno, szError, 1024));
        return FALSE;
        }
    
    /* add a blank line and the boundary */
    fprintf(out_mime_file,"\n--%s\n", MIME_MAIN_BOUNDARY);
    
    /* write the file's MIME header */
    fprintf(out_mime_file,"Content-Transfer-Encoding: 7bit\n");
    fprintf(out_mime_file,"Content-Disposition: inline; filename=\"%s\"\n\n", leafname(ascii_file_name) );

    /* copy the ascii file directly to the mime file */

    bytes_read = fread(buf, sizeof(TEXT),INBUFSIZE, ascii_file);
    while (bytes_read)
        {
        if (fwrite(buf, sizeof(TEXT), bytes_read, out_mime_file) != bytes_read) 
            {
            char szError[1024]; 
            log( LOG_ALL, "tad: mime_add_ascii_file(): error copying from %s\n to mime file. Error: %s\n",
                 ascii_file_name, strerror_r(errno, szError, 1024));
            fclose(ascii_file);
            return FALSE;
            }
        bytes_read = fread(buf, sizeof(TEXT),INBUFSIZE, ascii_file);
        }


    fclose(ascii_file);
    return TRUE;
    }

/*-h- BOOL mime_write_closing_boundary( FILE *out_mime_file ) 
 * 
 *       *out_mime_file - output MIME-encoded message
 * 
 */
BOOL mime_write_closing_boundary( FILE *out_mime_file )
    {
    fprintf( out_mime_file, "\n--%s--\n", MIME_MAIN_BOUNDARY );
    return TRUE;
    }



/*-h- BOOL update_emaillog( time_t *cur_time TEXT *last_date )
 *
 * clock    - a pointer to the time_t type date returned by time() function
 *
 * This function adds the date data passed by an argument to email log file.
 * The name of email log file is .mail_log and is loacated in
 * $LTXHOME/testers/<tester_name>/user_data. The function returns the poiter to
 * the text, which holds the last date which entried in the log file before it
 * writes.
 */


 BOOL update_emaillog( time_t *cur_time,  TEXT *last_date )
    {
    TEXT     tester_log_file[1025];
    FILE     *tester_log;

    TEXT     line_buf[27] = "";
    TEXT     current_time[27] = "";

    BOOL     r_v = TRUE ;

    char tb[32];
    // Get current time strings which can go into the file
    strcpy( current_time, ctime_r( cur_time, tb ) ) ;

    if( current_time[strlen(current_time)-1] == '\n' )
        current_time[strlen(current_time)-1] = '\0';

    if ( strlen(current_time) != 24 ) 
        strcpy( current_time, MAIL_TIME_ZERO ) ;
        
    /* Open email log file $LTXHOME/testers/<tester_name>/user_data/.mail_log */
    sprintf(tester_log_file, "%s/%s/%s/%s", LTX_TESTERS, tester_name, ARCHIVE_MAILLOG_DIR, ARCHIVE_MAILLOG_NAME );
    tester_log = ltxhome_fopen(tester_log_file, "r");        

    if( tester_log )
        {
        fseek( tester_log, 0, SEEK_SET ) ;
        while( fgets( line_buf, sizeof( line_buf ) - 1, tester_log ) ) ;

        if ( strlen( line_buf ) == 25 )
            strcpy( last_date, line_buf ) ;
        else // .maillog is empty or iregullar
            strcpy( last_date, MAIL_TIME_ZERO ) ;
        }
    else // There is no .maillog
        strcpy( last_date, MAIL_TIME_ZERO ) ;

    format_date_for_mail( last_date ) ;
    
    /* Open the file with "w" for update */
    tester_log =  open_throwaway_file_for_write(tester_log_file);

    if( tester_log )
        {
        fprintf( tester_log, "%s\n", current_time ) ;
        fclose( tester_log ) ;
        }
    else
        {
        log ( LOG_ALL,"tad: update_emaillog: Couldn't create user_data/.maillog file\n" );
        r_v = FALSE ;
        }
    
    return r_v ;
    }


/*-h- VOID format_date_for_mail( TEXT *in_buffer )
 *
 * TEXT *in_buffer  The date data which is returned by ctime() function.
 *                  This data must be a 26-character string as shown bellow
 *                         Fri Sep 13 00:00:00 1986\n\0
 *
 *  
 */

VOID format_date_for_mail( TEXT *in_buffer )
    {

    TEXT month[3] ;
    TEXT day  [3] ;
    TEXT year [3] ;
    TEXT r_v  [9] = "" ;

    /* Format of in_buffer presented (output of ctime()) */
    /*                                                   */
    /*              DT  MMM DD TTTTTTTT YYYY             */
    /* in_buffer    Fri Nov  5 16:12:31 1999             */
    /*                   ^^ ^^            ^^             */
    /*                   MM DD            YY             */
    /* pointer      012345678901234567890123             */

    INT M_PTR = 5 ;
    INT D_PTR = 8 ;
    INT Y_PTR = 22 ;

    /* Extract each part of month, day and year from in_bubuffer         */
    INT        i ;
    
    for( i=0 ; i < strlen( in_buffer ) ; i++ )
        {
        if(  M_PTR <= i && i <=  M_PTR+1 ) month[i-5] = in_buffer[i] ;
        if(  D_PTR <= i && i <=  D_PTR+1 ) day  [i-8] = in_buffer[i] ;
        if(  Y_PTR <= i && i <=  Y_PTR+1 ) year[i-22] = in_buffer[i] ;
        }

    /* Terminate them with null string for futher processing             */
    month[2] = '\0' ;
    day[2]   = '\0' ;
    year[2]  = '\0' ;

    /* Format day for the tad specification   */
    if (day[0] == ' '  ) day[0] = '0' ;                   /*  3 -> 03    */

    /* Format manth for the tad specfication  */
    if      ( strcmp( month, "an") == 0 ) strcpy(month, "01") ;  /* (J)an -> 01 */
    else if ( strcmp( month, "eb") == 0 ) strcpy(month, "02") ;  /* (F)eb -> 02 */
    else if ( strcmp( month, "ar") == 0 ) strcpy(month, "03") ;  /* (M)ar -> 03 */
    else if ( strcmp( month, "pr") == 0 ) strcpy(month, "04") ;  /* (A)pr -> 04 */
    else if ( strcmp( month, "ay") == 0 ) strcpy(month, "05") ;  /* (M)ay -> 05 */
    else if ( strcmp( month, "un") == 0 ) strcpy(month, "06") ;  /* (J)un -> 06 */
    else if ( strcmp( month, "ul") == 0 ) strcpy(month, "07") ;  /* (J)ul -> 07 */
    else if ( strcmp( month, "ug") == 0 ) strcpy(month, "08") ;  /* (A)ug -> 08 */
    else if ( strcmp( month, "ep") == 0 ) strcpy(month, "09") ;  /* (S)ep -> 09 */
    else if ( strcmp( month, "ct") == 0 ) strcpy(month, "10") ;  /* (O)ct -> 10 */
    else if ( strcmp( month, "ov") == 0 ) strcpy(month, "11") ;  /* (N)ov -> 11 */
    else if ( strcmp( month, "ec") == 0 ) strcpy(month, "12") ;  /* (D)ec -> 12 */
    else                                  strcpy(month, "  ") ;  /*   Default   */

    /* Combine month, day and year to mm/dd/yy */
    strcat( r_v, month ) ;
    strcat( r_v, "/"   ) ;
    strcat( r_v, day   ) ;
    strcat( r_v, "/"   ) ;
    strcat( r_v, year  ) ;

    strcpy( in_buffer, r_v ) ;

    }
    



/*=====================  static FUNCTIONS ========================*/

/*-h- static BOOL base64_encode_3bytes (TEXT *ptr, FILE *outfile)
 * ptr      - a pointer to the current position in the data buffer
 * outfile  - the stream to which the encoded data is to be written
 *
 * This function encodes 3 bytes of binary data into 4 characters defined in the base64_encode_tbl
 * every LINESIZE (72) characters the buffer with '\n' added is flushed to the output file
 * On success TRUE is returned, if there are problems with writing to the file FALSE is returned.
 */
static BOOL base64_encode_3bytes (TEXT *ptr, FILE *outfile)
{
    // SPR 74866
    // When going to Workshop6 this code stopped working because the original
    // code had right shifts that at WS6 started filling in the sign for a
    // long word.
    // This made the translations wrong.
    // Tried having ptr be unsigned char but this had the same problem.
    // The best way to get this working reliably is to break each action into
    // its component piece and assigning the result to a TEXT variable to keep
    // it to 8 bits. Another problem was that if the 3 bytes pointed to by *ptr
    // begin with a null, the 2nd and 3rd bytes were ignored. Therefore the 
    // contents of holdPtr are set byte by byte.
      
      TEXT holdPtr[3];
      holdPtr[0] = ptr[0];
      holdPtr[1] = ptr[1];
      holdPtr[2] = ptr[2];
      TEXT *Ptr = &holdPtr[0];
      TEXT b1 = (*Ptr >> 2) & 0x3f;
      TEXT b2a = ((*Ptr << 4) & 0x30);
      TEXT b2b =  ( ( *(++Ptr) >> 4 ) & 0xF);
      TEXT b2  = b2a | b2b;
      TEXT b3a = ((*Ptr << 2) & 0x3c) ;
      TEXT b3b = ( ( *(++Ptr) >> 6 ) & 0x3);
      TEXT b3 = b3a | b3b; 
      TEXT b4 = *Ptr & 0x3F;

      outbuf[outbuf_idx++] = base64_encode_tbl[b1];
      outbuf[outbuf_idx++] = base64_encode_tbl[b2];
      outbuf[outbuf_idx++] = base64_encode_tbl[b3];
      outbuf[outbuf_idx++] = base64_encode_tbl[b4];

      // Original pre-WS6 code
      //outbuf[outbuf_idx++] = base64_encode_tbl[(*ptr >> 2) & 0x3f];
      //outbuf[outbuf_idx++] = base64_encode_tbl[(*ptr << 4) & 0x30 | ( *(++ptr) >> 4 ) & 0xF];
      //outbuf[outbuf_idx++] = base64_encode_tbl[(*ptr << 2)& 0x3c | ( *(++ptr) >> 6 ) & 0x3];
      //outbuf[outbuf_idx++] = base64_encode_tbl[*ptr & 0x3F];

    /* if the contents exceeds the LINE_SIZE - write to the file */
    if(outbuf_idx >= LINE_SIZE)
        {
        outbuf[outbuf_idx++] = '\n';
        if( fwrite(outbuf, sizeof(TEXT), outbuf_idx, outfile) != outbuf_idx)
            {
            outbuf_idx = 0;
            return FALSE;
            }
        
        outbuf_idx = 0;
        }
    return TRUE;
    }

/*-h- static BOOL base64_end_encoding (TEXT *ptr, INT bytes_left, FILE *outfile)
 * ptr          - the pointer to the current position in the data buffer
 * bytes_left   - how many bytes have left in the buffer
 * outfile      - the stream the encoded data is to be written to.
 *
 * This function encodes last bytes into base64 characters.
 * base64_padder character ('=') is added at the end if padding is needed
 */
static BOOL base64_end_encoding( TEXT *ptr, INT bytes_left, FILE *outfile)
    {

    // SPR 74866 - see comment in base64_encode_3bytes routine.

    TEXT holdPtr[3];
    holdPtr[0] = ptr[0];
    holdPtr[1] = ptr[1];
    holdPtr[2] = ptr[2];
    TEXT *Ptr = &holdPtr[0];
    TEXT b1 = (*Ptr >> 2) & 0x3f;
    TEXT b2a = ((*Ptr << 4) & 0x30);
    TEXT b2b =  ( ( *(++Ptr) >> 4 ) & 0xF);
    TEXT b2  = b2a | b2b;
    TEXT b3a = ((*Ptr << 2) & 0x3c) ;
    TEXT b3b = ( ( *(++Ptr) >> 6 ) & 0x3);
    TEXT b3 = b3a | b3b; 

    switch( bytes_left )
        {
        case 0:
            if( outbuf_idx )
                {
                outbuf[outbuf_idx++] = '\n';
                if( fwrite(outbuf, sizeof(TEXT), outbuf_idx, outfile) != outbuf_idx)
                    return FALSE;
                }
            break;
            
        case 1:
            // outbuf[outbuf_idx++] = base64_encode_tbl[ (*ptr >> 2) & 0x3F ]; original
            // outbuf[outbuf_idx++] = base64_encode_tbl[ (*ptr << 4) & 0x3F ]; original

            // Need to redo b2
            *Ptr = holdPtr[0];
            outbuf[outbuf_idx++] = base64_encode_tbl[b1];
            b2  = (*Ptr << 4) & 0x3F;
            outbuf[outbuf_idx++] = base64_encode_tbl[ b2 ];
            outbuf[outbuf_idx++] = base64_padder;
            outbuf[outbuf_idx++] = base64_padder;
            outbuf[outbuf_idx++] = '\n';
            if( fwrite(outbuf, sizeof(TEXT), outbuf_idx, outfile) != outbuf_idx)
                return FALSE;
            break;
            
        case 2:
            // outbuf[outbuf_idx++] = base64_encode_tbl[ (*ptr >> 2) & 0x3F ]; original
            // outbuf[outbuf_idx++] = base64_encode_tbl[ (*Ptr << 4) & 0x30 | ( *(++Ptr) >> 4) & 0x0F ]; original
            // outbuf[outbuf_idx++] = base64_encode_tbl[ (*ptr << 2) & 0x3c ]; original

            // Need to redo b3
            *Ptr = holdPtr[1];
            outbuf[outbuf_idx++] = base64_encode_tbl[b1];
            outbuf[outbuf_idx++] = base64_encode_tbl[ b2 ];
            b3 = (*Ptr << 2) & 0x3c;
            outbuf[outbuf_idx++] = base64_encode_tbl[ b3 ];
            outbuf[outbuf_idx++] = base64_padder;
            outbuf[outbuf_idx++] = '\n';
            if( fwrite(outbuf, sizeof(TEXT), outbuf_idx, outfile) != outbuf_idx)
                return FALSE;
            break;
            
        default:
            return FALSE;
        }
    return TRUE;
    }

/*-h- static VOID get_mail_script_shell_name( TEXT *fn, TEXT *buf )
 * fn       - the name of the script file
 * buf      - the buffer to which the name of the script will be written to
 *
 * This function returns either the name of the script specified in the script file or
 * the default shell name.
 */
static VOID get_mail_script_shell_name( TEXT *fn, TEXT *namebuf )
    {
    FILE *mail_script_file;
    TEXT buf[PATH_MAX+1];
    TEXT *ptr;
    char* l;

    /* open the script file */
    if( !(mail_script_file=fopen(fn,"r")))
        {
        namebuf[0] = '\0';
        return;
        }
    /* read first line */
    fgets( buf, PATH_MAX, mail_script_file );
    fclose(mail_script_file);
    ptr = strtok_r( buf, tkn_sep, &l );
    
    /* if shell specified and we have rights to execute it - return it */
    if( !strncmp(ptr,"#!",2) )
        {
        if( strlen(ptr) > 2 )
           ptr+= 2;
        else
           ptr = strtok_r( NULL, tkn_sep, &l );
        if( !access( ptr, X_OK ) )
            {
            strncpy( namebuf, ptr, PATH_MAX );
            /* add optional parameters */
            while( (ptr=strtok_r( NULL, tkn_sep, &l )) )
                {
                strncat( namebuf, " ", PATH_MAX - strlen(namebuf) );
                strncat( namebuf, ptr, PATH_MAX - strlen(namebuf) );
                }
            return; 
            }
        }

    /* if not specified - return the name of the shell set by $SHELL variable */
    if( (ptr=getenv("SHELL")) )
        {
        strcpy( namebuf, ptr );
        }
    else
        {
        /* return default shell */
        strcpy( namebuf, ARCHIVE_DEFAULT_SHELL );
        }
    
    return;
    }

    
    
    
    
    
   

