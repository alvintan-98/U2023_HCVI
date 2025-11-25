/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/*
 *  tad.c - Tester Archive process
 *
 *  Revision History:                                                   
 *
 *  02-07-10    sherryl LTXun22254 SendReport Interval was sending every day.
 *  02-05-28    sherryl LTXun21176 added send_now() 
 *  00-10-30    bji     added nice() function call to lower tad priority
 *  00-09-18    yam     fixed LTXun13253    update_emaillog() crashed
 *  00-06-20    bji     added new files *.bak (automatic backups must also be mailed in)
 *  99-11-05    yam     More information on subject field of mail
 *  99-06-23    alam    added new files tester_log_detail*
 *  98-12-01    ll      log_config_params() added, archive_send_logs() corrected
 *  98-07-14    ll      created
 */
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <sys/utsname.h>

/* gettimeofday linux */
#include <sys/time.h>

#ifndef LINUX_TARGET 
#include <sys/systeminfo.h>
#endif

#include <dirent.h>
#include <ctype.h>
#include <time.h>
#include <signal.h>
#include "include/paths.h"
#include "include/ltx_names.h"
#include "include/strlib.h"
#include "include/inventory_calls.h"
#include "include/inv_top_manager.h"
#include "tad.h"
#include "tad_def_param.h"
#include "tad_rtns.h"
#include "tad_mail.h"
#include "tad_archive.h"
#include "tad_init.h"
#include "nic_util.h"

/* global variables */
 TEXT    archive_dir[MAX_ARCHIVE_DIR+1];
 TEXT    to_address[MAX_TO_ADDR+1]          = ARCHIVE_TO_ADDR;
 TEXT    from_address[MAX_ADDR+1];
 TEXT    customer[MAX_CUSTOMER_SITE+1]      = "";
 TEXT    site[MAX_CUSTOMER_SITE+1]          = "";
 WORD    archive_dir_size                   = 250; /* 250 Mega bytes/head */
 BOOL    tester_archive_enabled             = FALSE;
 BOOL    mail_script_ok                     = FALSE;
 BOOL    encrypting                         = FALSE;
 BOOL    measure_timing = FALSE;
 BOOL    independent = FALSE;
 WORD    frequency = ARCHIVE_UPDATE_INTERVAL;
 TEXT    tester_dir[PATH_MAX+1];
 TEXT    tester_name[MAX_TESTERNAME+1];
 time_t  latest_update                      = 0;
 TEXT    tester_sn[MAX_TESTER_SN+1]         = TESTER_SN_DEFAULT ;
/* UC_NAME_LENGTH and UCSN_LENGTH from include/inventory_calls.h */
 TEXT    tester_uc_name[UC_NAME_LENGTH+1]   = TESTER_UC_NAME_DEFAULT ;
 TEXT    tester_ucsn[UCSN_LENGTH+1]         = TESTER_UCSN_DEFAULT ;
 TEXT    tester_age[MAX_TESTER_AGE+1]       = TESTER_AGE_DEFAULT ;
 TEXT    tester_ta[MAX_TESTER_TA+1]         = TESTER_TA_DEFAULT ;
 TEXT    send_time_of_day[TIME_OF_DAY_SIZE+1] = TIME_OF_DAY_DEFAULT;
 struct tm send_tod_struct;

/* the following two variables specify the mode of the routine reporting */
/* default reporting is done in the interval mode */
WORD    report_mode     = REPORT_MODE_INTERVAL;
LWORD   report_cfg_data = ARCHIVE_DEF_INTERVAL;

/* file prefixes list */
 PfxList file_pfx_list;
/* debug flag */
 BOOL    debug=FALSE;
static BOOL    print_config=TRUE;

/* private variables */
static BOOL    mail_script_name_changed = FALSE;
static TEXT    tkn_sep[4] = " \t\n";

/* Set up the log files we know about and allocate space for the arrays to hold
 * the bak file names of interest and the corresponding inodes.
 * It is important to note the the array indices for log_files[], bak_file_path[] 
 * and bak_file_inode[] refer to the same file across the 3 arrays for that index.
 */
static const char *log_files[] =
{ "tester_history", "tester_history.bak", "tester_log.h1", "tester_log.h2", "tester_log_detail.h1.xml", "tester_log_detail.h2.xml", "tester_log.h1.bak", "tester_log.h2.bak", "tester_log_detail.h1.xml.bak", "tester_log_detail.h2.xml.bak"  };
#define         NUM_LOG_FILES  (sizeof( log_files )/sizeof( TEXT* ))
static WORD    log_files_cnt = NUM_LOG_FILES;

static TEXT    bak_file_path[NUM_LOG_FILES][PATH_MAX+1];
static ino_t   bak_file_inode[NUM_LOG_FILES];

static TEXT    send_now_file[PATH_MAX+1]; /* value initialized in init_tad() in this file */

/* private functions */
static VOID    process_args( int argc, char **argv );
static VOID    init_tad( VOID );
static VOID    main_loop( VOID );
static VOID    usage( VOID );
static BOOL    time_of_day_passed();
static VOID    archive_send_logs(BOOL update_last_send_info, const char *fileName);
static VOID    log_config_params();
static VOID    init_inode_info();

extern TEXT *buildInfo();

/* Global variables holding the "source" of the parameter*/
#define SOURCE_MAX 20
extern  TEXT src_archDirSize[];
extern  TEXT src_archEnabled[];
extern  TEXT src_customer[];
extern  TEXT src_encryptCmd[];
extern  TEXT src_encryptHomedir[];
extern  TEXT src_encryptOptions[];
extern  TEXT src_encryptSuffix[];
extern  TEXT src_encrypting[];
extern  TEXT src_frequency[];
extern  TEXT src_fromAddr[];
extern  TEXT src_gzipCmd[];
extern  TEXT src_gzipSuffix[];
extern  TEXT src_independent[];
extern  TEXT src_mailScript[];
extern  TEXT src_measureTime[];
extern  TEXT src_sendTOD[];
extern  TEXT src_site[];
extern  TEXT src_testerAge[];
extern  TEXT src_testerSN[];
extern  TEXT src_toAddr[];


/*-h- static BOOL    send_now ( VOID )
 *
 * Returns true if the send_now trigger file exists and its last modification 
 * date/time is later then the last send time (latest_update).
 * The name of the send_now_file is initialized in init_tad().
 */
static BOOL  send_now (VOID)
    {
    struct stat stat_buf;

    int stat_ret = stat(send_now_file, &stat_buf);
    /* If we can't stat it the file is not there, so they don't want to send now */
    if (stat_ret != 0) {
	return FALSE;
    }

    /* We statted it, but it just may be hanging around from a previous use.
       If the modification time (changed by "touch") is LATER than our last send,
       then they want to send now. If the time is earlier ignore it.
     */
    if (stat_buf.st_mtime > latest_update) {
        /* Delete the file so won't continually send now.
         * If we can't unlink the file put a message in the log and refuse
         * to send. This is to prevent sending over and over again just
         * because we can't unlink the file.
         * It is not anticipated that this will happen because the archive
         * directory must give the ltx user write and execute rights, and these
         * are the rights needed to be able to delete a file in that directory.
         * BUT YOU NEVER KNOW! We just can't have tad sending over and over
         * again!
         */
        if ( unlink(send_now_file)) {
            log(LOG_ALL, "tad: send_now(): Cannot unlink the send now file. Check permissions on the file %s and the parent directory. They should allow anyone to delete the send_now file (parent dir must give write and exec permissions to the user running the tad daemon (typically 'ltx')).\nREFUSING TO SEND NOW! \n", send_now_file);
            return FALSE;
        }
	log(LOG_ALL, "tad: send_now(): Found send_now file that is newer than last send. Will send data now.\n");
	return TRUE;
    }

    return FALSE;
    }

/*-h- static BOOL    time_of_day_passed( VOID )
 * 
 * Returns TRUE if we have passed the time of day to send.
 */
static BOOL    time_of_day_passed( VOID )
{
    struct tm *locTime;
    time_t tloc = time(0);
    struct tm t;
    locTime = localtime_r(&tloc, &t);

    /* If we've passed the hour, return true */
    if (locTime->tm_hour > send_tod_struct.tm_hour) {
        if (debug) log(LOG_VER, "TIME OF DAY: hour passed.\n");
        return(TRUE);
    }

    /* If this is the hour return true only if passed or equal the minute */
    if (locTime->tm_hour == send_tod_struct.tm_hour) {

        if (locTime->tm_min >= send_tod_struct.tm_min) {
            if (debug) log(LOG_VER, "TIME OF DAY: minute passed.\n");
            return(TRUE);
        }
    }
    return(FALSE);
}

/*-h- static BOOL    time_to_send_logs( BOOL *update_last_send_info )
 * 
 * Returns TRUE if this is the time the TA should send log files to LTX.
 * update_last_send_info is set to TRUE only if this is a scheduled send,
 * not a send_now generated event.
 */
static BOOL    time_to_send_logs( BOOL *update_last_send_info )
    {
    time_t cur_time;
    struct tm cur_local_time;
    struct tm latest_update_local_time;

    *update_last_send_info = TRUE;

    /* check if we've been instructed to send now, regardless of configured 
     * schedule LTXUN21176. sending now does not cause the last sent info to 
     * be updated. */
    if (send_now()) {
        if (debug) log(LOG_VER, "TIME TO SEND: send now.\n");
        *update_last_send_info = FALSE;
	return TRUE;
    }

    /* get current time */
    tm t1, t2;
    cur_time = time(NULL);
    cur_local_time = *localtime_r( &cur_time, &t1 );
    latest_update_local_time = *localtime_r( &latest_update, &t2 );

    /* Don't send twice on the same day. Take into account that 
     * testers often get turned off for long periods of time.
     */
    if ( (cur_local_time.tm_year == latest_update_local_time.tm_year) &&
         (cur_local_time.tm_yday == latest_update_local_time.tm_yday)) {
        return (FALSE);
    }

    /* It is not the same day and assuming that time marches forward
     * send if the time of day they've set has passed.
     *
     * Note that IF the time to send is set late in the day AND the tester
     * is routinely powered off at night, THEN the tester will never send.
     * Example: time to send is 23:59
     *          Tester turned off 8pm until 8am next day
     * This tester will never send. According to Tech Support (Tom Letellier)
     * this is not a problem. Only Hitachi turns off testers and they don't
     * enable TA anyhow.
     */
    return (time_of_day_passed());


    }

/*-h- static VOID    archive_send_logs( BOOL update_last_send_info, TEXT *fileName )
 *
 * Mail out the tester's logs.
 * If fileName is specified (not the null string) then only that file is sent.
 * Otherwise all the files in the log_files[] array are sent.
 * If update_last_send_info is FALSE the .archive.dat file and latest_update variable
 * are not updated to reflect this most recent send.
 */
static VOID    archive_send_logs(BOOL update_last_send_info, const char *fileName)
    {
    TEXT mime_fn[PATH_MAX + 1];
    TEXT buf[PATH_MAX + 1];
    TEXT buf2[PATH_MAX + 1];
    TEXT subject[MAX_SUBJECT+1];
    TEXT cur_date[30];
    TEXT last_sent[30] ;
    TEXT sol_rev[30] ;
    TEXT *ptr;
    FILE *f, *mime_file;
    INT  i;
    BOOL file_added = FALSE;
    time_t cur_time;

    if( debug )
        log( LOG_VER,"tad: archive_send_logs() entered\n");
    /* construct the log directory path */
    snprintf( buf, sizeof(buf), "%s/%s/", tester_dir, ARCHIVE_HISTORY_DIRNAME );

    /* set pointer to the end of the directory name*/
    ptr = buf + strlen(buf);

    /* open a new mime file */
    snprintf( mime_fn, sizeof(mime_fn), "%s/%s", archive_dir, ARCHIVE_MIME_FILE );
    if( !(mime_file = open_throwaway_file_for_write( mime_fn ) ) )
        {
        char szError[1024]; 
        log ( LOG_ALL,"tad: archive_send_logs(): Couldn't create mime file: %s\n  Error: %s\n",
              mime_fn, strerror_r(errno, szError, 1024) );
        return;
        }
    
    /* create subject */
    cur_time = time(NULL);
    
    /* TA[revision]   global  tester_ta   */
    /* Tester SN      global  tester_sn   */
    /* Last sent              last_sent   */
    if( !update_emaillog( &cur_time, last_sent ) )
        return;

    /* Data sent              cur_data    */
    char tb[32];
    strcpy( cur_date, ctime_r(&cur_time, tb) );
    if( cur_date[strlen(cur_date)-1] == '\n' )
        cur_date[strlen(cur_date)-1] = '\0';

    format_date_for_mail( cur_date ) ;
    
    /* Tester Age     global  tester_age  */

    /* Solaris_Rev            sol_rev     */

#ifdef LINUX_TARGET // LINUX does not have sysinfo
    struct utsname utsobjectstr; // local utsobject
    struct utsname* utsobject;   // pointer to local object
    utsobject = &utsobjectstr;   // set pointer to local object
    int test;
    test = uname(utsobject);     // fill object and check status
    if (test == -1)
    {
        strcpy(utsobject->release, "unknown");
    } 
    strcpy(sol_rev, utsobject->release);
#else 
    sysinfo( SI_RELEASE, sol_rev, sizeof( sol_rev ) ) ;
#endif
    /* create */
    sprintf( subject, ARCHIVE_SUBJECT_LOGS,
             tester_ta,
             tester_sn,
             last_sent,
             cur_date,
             tester_age,
             sol_rev ) ;

    /* write a MIME header to mime file */
    mime_write_header( mime_file, to_address, from_address, subject );

    log( LOG_VER,"tad: archive_send_logs(): subject: %s\n", subject );
    
    for( i = 0; i<log_files_cnt; i++ )
        {
        /* If a file name was passed in we want to skip all other files 
         * and send only the one designated. If no file name passed
         * send all files.
         */
        if (strlen(fileName)) {
            if (strcmp(fileName, log_files[i]))
                continue;
        }

        strcpy( ptr, log_files[i] );
        if( !access( buf, R_OK ) )
            {
            if (encrypting)
                {
                /* Encrypt the file */
                sprintf( buf2, "%s%s", buf, encrypt_suffix );
                if (encrypt_file(buf))
                    {
                    file_added = mime_add_ascii_file( mime_file, buf2 ) ? TRUE : file_added;
                    /* remove the compressed file */
                    unlink( buf2 );
                    }
                else
                    {
                    log( LOG_ALL, "tad: archive_send_logs(): cannot encrypt the file: %s using command '%s' \n", 
                         buf, encrypt_command);
                    log( LOG_ALL, "tad:     ... mailing logs failed \n" );
                    fclose( mime_file );
                    return;
                    }
                }
            else 
                {
                /* In this case just gzip as before */
                
                snprintf( buf2, sizeof(buf2), "%s/%s%s", archive_dir, leafname(buf), gzipped_suffix );

                if(gzip_file( buf, buf2 ))
                    {
                    file_added = mime_add_binary_file( mime_file, buf2 ) ? TRUE : file_added;
                    /* remove the compressed file */
                    unlink( buf2 );
                    }
                else
                    {
                    log( LOG_ALL, "tad: archive_send_logs(): cannot compress the file: %s using command '%s' \n", 
                         buf, gzip_command);
                    log( LOG_ALL, "tad:     ... mailing logs failed \n" );
                    fclose( mime_file );
                    return;
                    }
                }
            }
        }

    mime_write_closing_boundary( mime_file );
    fclose( mime_file );

    /* mail_mime_file() actually does the mailing and we update the file and
     * internal memory of last time sent only if instructed to do so.
     */
    if( mail_mime_file( mime_fn, to_address ) && ( update_last_send_info ))
        {
        /* now update both - latest_update variable as well as the contents of the .archive.dat file */
        latest_update = cur_time;
        
        snprintf( buf2, sizeof(buf2), "%s/%s", archive_dir, ARCHIVE_DATA_FILE );
        if( !( f = fopen( buf2, "w" ) ) ) {
            char szError[1024]; 
            log( LOG_ALL,"tad: archive_send_logs(): cannot update the file: %s\n  Error: %s\n",
                 buf2, strerror_r(errno, szError, 1024) );
            /* If we don't update we will send every time this process restarts, so
             * try to recover by deleting the file and then opening it.
             */
            if ( unlink(buf2) ) {
                log( LOG_ALL,"tad: archive_send_logs(): cannot delete the file: %s\n  Error: %s\n",
                 buf2, strerror_r(errno, szError, 1024) );
                return;
            }
            if( !( f = fopen( buf2, "w" ) ) ) {
                log( LOG_ALL,"tad: archive_send_logs(): STILL cannot update the file: %s after deleting previous copy.\n  Error: %s\nGiving up...\n",
                     buf2, strerror_r(errno, szError, 1024) );
                return;
            }
        }
        fwrite( &latest_update, sizeof( latest_update ), 1, f );
        fclose( f );
        }
    }

/*-h- static VOID process_args( int argc, char **argv )
 * argc, argv - parameters passed to main()
 *
 * This routine parses the program's command line
 */
static VOID process_args( int argc, char **argv )
    {
    BOOL tester_name_given = FALSE;
    WORD i;
    WORD len;

    if( argc < 3 )
        {
        usage();
        exit( EXIT_WRONG_PARAM );
        }
    
    for( i = 1; i<argc; i++ )
        {
        
        len = strlen( argv[i] );

        if( !strncmp( argv[i], "-tester", len ) )
            {
            if( ++i >= argc )
                {
                usage();
                exit( EXIT_WRONG_PARAM );
                }
            strncpy( tester_name, argv[i], MAX_TESTERNAME );
            tester_name_given = TRUE;
            continue;
            }
        else if( !strncmp( argv[i], "-verbose", len ) )
            {
            verbose = TRUE;
            }
        else if( !strncmp( argv[i], "-debug", len ) )
            {
                debug = verbose = TRUE;
                /* Also set the DEBUG environmet variable used by the Perl scripts */
                if (setenv("DEBUG", "1", true)) {
                    fprintf(stderr, "tad: Cannot execute putenv(\"DEBUG=1\")\n");
                }
            }
        else if( !strncmp( argv[i], "-measure_timing", len ) )
            {
            measure_timing = TRUE;
            strcpy(src_measureTime, "command line switch");
            }
        else if( !strncmp( argv[i], "-independent", len ) )
            {
            independent = TRUE;
            strcpy(src_independent, "command line switch");
            }
        else if( !strncmp( argv[i], "-frequency", len ) )            
            {
                if ( ++i >= argc ) {
                    fprintf(stderr, "tad: found -f[requency] but no number of seconds. Using default: %d\n",
                            ARCHIVE_UPDATE_INTERVAL);
                } 
                else {
                    frequency = atoi (argv[i]);
                    if ((frequency < ARCHIVE_MIN_FREQ) || (frequency > ARCHIVE_MAX_FREQ)) {
                        fprintf(stderr, "tad: found -f[requency] but number of seconds between %d and %d. Using default: %d\n",
                                ARCHIVE_MIN_FREQ,
                                ARCHIVE_MAX_FREQ,
                                ARCHIVE_UPDATE_INTERVAL);
                        frequency = ARCHIVE_UPDATE_INTERVAL;
                    }
                    else
                        strcpy(src_frequency, "command line switch");
                        
                }
            }
        else 
            {
            fprintf (stderr, "tad: unknown switch '%s'; ignoring and continuing\n", argv[i]);
            }
        }
    if( !tester_name_given )
        {
        fprintf( stderr, "tad: I need the name of the tester. Bye.\n");
        usage();
        exit( EXIT_WRONG_PARAM);
        }
    }

/*-h- static VOID usage( VOID )
 *
 * prints out info how to use the program
 *
 */
static VOID usage(VOID )
    {
    fprintf( stderr,"usage: tad  -t[ester] <testername> [-v[erbose]] [-d[ebug]\n");
    fprintf( stderr,"            -v[erbose]:        verbose mode\n");
    fprintf( stderr,"            -d[ebug]:          debug mode\n");
    fprintf( stderr,"            -i[ndependent]:    runs without the other tester/simulator processes\n");
    fprintf( stderr,"            -m[easure_timing]: print out how long it takes to send the emails\n");
    fprintf( stderr,"            -f[requency] <seconds>: set the frequency that the process wakes up\n");
    }

/*-h- static VOID init_tad( VOID )
 *
 * This routine initilizes the program itself.
 * The TA initializations take place in the init_tester_archive()
 */
static VOID init_tad( VOID )
    {
    TEXT string[PATH_MAX+1];
    TEXT bakString[PATH_MAX+1];
    time_t tm;
    DIR *d;

    sprintf( string, "%s/%s", LTX_TESTERS, tester_name );
    if( !(d = opendir(string)) )
        {
        char szError[1024]; 
        fprintf( stderr, "tad: Couldn't access tester directory (%s)\n   Error: %s",
                 string, strerror_r(errno, szError, 1024) );
        exit(EXIT_TESTER_DIR);
        }
    else
        {
        closedir(d);
        strcpy( tester_dir, string );
        }
    /* Rename the current log to have .bak, deleting the current .bak if it exists*/    
    sprintf(bakString, "%s/%s/log/%s.bak", LTX_TESTERS, tester_name, ARCHIVE_LOG_FILE );
    sprintf(string, "%s/%s/log/%s", LTX_TESTERS, tester_name, ARCHIVE_LOG_FILE );
    /* Ignore errors, if either file doesn't exist that's ok */
    unlink(bakString);
    rename(string, bakString);

    logfile = open_throwaway_file_for_write( string);
    if( ! logfile )
        {
        char szError[1024]; 
        fprintf( stderr, "tad: Warning - couldn't open log file (%s)\n  Error: %s\n",
                 string, strerror_r(errno, szError, 1024) );
        if( !(logfile=fopen( "/tmp/tad.log","w")) )
            {
            fprintf( stderr, "tad: Couldn't create /tmp/tad.log\n  Error: %s\n", strerror_r(errno, szError, 1024) );
            exit( EXIT_LOG );
            }
        else
            {
            fprintf( stderr, "tad: Log file created in the /tmp directory \n");
            }
        }
    
    if( verbose )
        {
        /* if verbose mode - redirect stdout to stderr and leave stderr alone */
        close(STDOUT_FILENO);
        dup(STDERR_FILENO);
        }
    else
        {
        /* in normal mode - both stdeout and stderr are redirected to log file */
        /* the old stderr descriptor is saved in err_output to be able to print to screen */
        close(STDOUT_FILENO);
        dup(fileno(logfile));

        err_output = dup(STDERR_FILENO);
        close(STDERR_FILENO);
        dup(fileno(logfile));
        }
    
    /* log the build info */
    log( LOG_ALL, "%s\n", buildInfo() );

    /* log the time */
    tm = time(NULL);
    char tb[32];
    log ( LOG_ALL, "Current time: %s\n", ctime_r(&tm, tb) );

    /* set up the name of the send_now file for later use */
    sprintf( send_now_file, "%s/%s/%s/%s", LTX_TESTERS, tester_name, ARCHIVE_DIR_NAME,
             ARCHIVE_SEND_NOW_FILE );

    }

/*-h- static VOID log_config_params(VOID)
 *
 * It logs all the configuration parameters
 * when the tad is in the verbose mode
 */
static VOID log_config_params(VOID)
    {
    
    log( LOG_ALL, "Tester Archive configuration parameters:\n");
    log( LOG_ALL, "PARAMETER         VALUE                     SOURCE\n");
    log( LOG_ALL, "ArchiveSize:      %-25d %s\n", archive_dir_size , src_archDirSize);
    log( LOG_ALL, "CompressCmd:      %-25s %s\n", gzip_command , src_gzipCmd);
    log( LOG_ALL, "CompressSuffix:   %-25s %s\n", gzipped_suffix , src_gzipSuffix);
    log( LOG_ALL, "Customer:         %-25s %s\n", customer , src_customer);

#ifdef ENCRYPTING
    log( LOG_ALL, "Encrypting:       %-25s %s\n", encrypting ? "Yes" : "No" , src_encrypting);
    log( LOG_ALL, "EncryptCmd:       %-25s %s\n", encrypt_command , src_encryptCmd);
    log( LOG_ALL, "EncryptHomedir:   %-25s %s\n", encrypt_homedir , src_encryptHomedir);
    log( LOG_ALL, "EncryptOptions:   %-25s %s\n", encrypt_options , src_encryptOptions);
    log( LOG_ALL, "EncryptSuffix:    %-25s %s\n", encrypt_suffix , src_encryptSuffix);    
#endif

    log( LOG_ALL, "FromAddress:      %-25s %s\n", from_address , src_fromAddr);
    log( LOG_ALL, "Independent:      %-25s %s\n", independent ? "Yes" : "No",
         src_independent);
    log( LOG_ALL, "MailScript:       %-25s %s\n", mail_script , src_mailScript);
    log( LOG_ALL, "Measuring Timing: %-25s %s\n", measure_timing ? "Yes" : "No",
         src_measureTime);
    log( LOG_ALL, "Site:             %-25s %s\n", site , src_site);

    /* TA version is set by this program, echo it for convenience */
    log( LOG_ALL, "TA Version:       %-25s %s\n", tester_ta, "default");

    log( LOG_ALL, "TesterArchive:    %-25s %s\n", 
         tester_archive_enabled ? "enable" : "disable",
         src_archEnabled);
    log( LOG_ALL, "TesterAge:        %-25s %s\n", tester_age, src_testerAge ) ;
    log( LOG_ALL, "TesterSN:         %-25s %s\n", tester_sn, src_testerSN ) ;
    log( LOG_ALL, "TimeOfDay:        %-25s %s\n", send_time_of_day , src_sendTOD);
    log( LOG_ALL, "ToAddress:        %-25s %s\n", to_address , src_toAddr);
    log( LOG_ALL, "Unique Crate SN:  %-25s %s\n", tester_ucsn,IU_ALL_OUTPUT ) ;
    log( LOG_ALL, "Unique Crate Name:%-25s %s\n", tester_uc_name, IU_ALL_OUTPUT ) ;
    log( LOG_ALL, "Update frequency: %-25d %s\n", frequency, src_frequency);
    log( LOG_ALL, "END OF PARAMETERS\n");
    log( LOG_ALL, "\n");

    }

/*-h- static VOID init_inode_info()
 *  Initializes the file names and original inode information for the .bak
 *  files that should be sent when they flip over.
 */
static VOID init_inode_info()
{
    struct stat stat_buf;
    int         i;

    /* Assume each file is not a file of interest and set name to empty string and inode to 0.
     * If is of interest (pathname like "tester_log*.bak") reset to real values.
     */
    for (i=0; i<log_files_cnt; i++) {
        strcpy(bak_file_path[i], "");
        bak_file_inode[i] = 0;
        if (strstr(log_files[i], "tester_log")) {
            if (strstr(log_files[i], ".bak")) {
                sprintf( bak_file_path[i], "%s/%s/%s", tester_dir, ARCHIVE_HISTORY_DIRNAME, log_files[i] );
                if (!stat(bak_file_path[i], &stat_buf)) {
                    bak_file_inode[i] = stat_buf.st_ino;
                }
                else {
                    char szError[1024]; 
                    if (debug) log(LOG_VER, "Can't stat file %s: %s\n", bak_file_path[i], strerror_r(errno, szError, 1024));
                }
            }
        }
    }
}

/*-h- static VOID check_send_bak_files(VOID)
 * Check if the inodes of any of the bak files of interest have changed and
 * send them, one by one, if they have.
 */
static VOID check_send_bak_files(VOID)
{
    struct stat stat_buf;
    int         i;

    /* For each file of interest, see if the inode changed and send if it did.
     */
    for (i=0; i<log_files_cnt; i++) {
        if (bak_file_inode[i]) {
            if (!stat(bak_file_path[i], &stat_buf)) {
                if (bak_file_inode[i] != stat_buf.st_ino) {
                    /* send this file! */
                    if (debug) log(LOG_VER, "Need to send %s\n", bak_file_path[i]);
                    /* For the elements filled in in bak_file_path[] it parallels
                     * the contents of log_files[], which is what archive_send_logs
                     * will compare the name to.
                     */
                    /* First param is false so we don't disrupt the regular send schedule */
                    archive_send_logs(FALSE, log_files[i]);
                    /* Remember this new inode */
                    bak_file_inode[i] = stat_buf.st_ino;
                }
                else
                    if (debug) log(LOG_VER, "DON'T need to send %s\n", bak_file_path[i]);
            }
            else {
                char szError[1024]; 
                if (debug) log(LOG_VER, "Can't stat file %s: %s\n", bak_file_path[i], strerror_r(errno, szError, 1024));
            }
        }
    }
}

/*-h- static VOID main_loop(VOID)
 * The main program loop
 */
static VOID  main_loop( VOID )
    {
    DirList lst;
    struct timeval startTime;
    struct timeval endTime;
    
    /* If we're measuring the timing put the node statistics and OS
     * and tester directory locations in the log file.
     */
    if (measure_timing) {
        log ( LOG_ALL, " %s %s %s\n", get_sys_release_info(), get_node_info(), 
              get_memory_and_processor_info());
        /* get local/remote node info */
        log ( LOG_ALL, "     OS at %s\n", node_relative_path((char *)ltxhome())); /* NOT RIGHT */
        log ( LOG_ALL, "Tester dir %s\n", node_relative_path(tester_dir));
        
    }

    for(;;)
        {
        if (measure_timing) {
            if (gettimeofday(&startTime, NULL))
            {
                char szError[1024]; 
                log ( LOG_ALL, "Cannot get starting time: %s\n", strerror_r(errno, szError, 1024));
            }
        }
                
        /* check if there are files in the archive/.spool directory */
        while ( files_to_archive( lst ) )
            {
            archive_files( lst );
            }

        /* check if it is time the log files were sent */
        BOOL update_last_send_info;
        if( time_to_send_logs(&update_last_send_info) ) {
            archive_send_logs(update_last_send_info, "");
            
            /* We only run the system info gathering scripts when it
               is time to send the logs. */
            check_scripts();
        } else {
            /* If we didn't do a full send we need to check the bak files
             * we are monitoring.
             */
            check_send_bak_files();
        }

        if (measure_timing) {
            if (gettimeofday(&endTime, NULL))
            {
                char szError[1024]; 
                log ( LOG_ALL, "Cannot get ending time: %s\n", strerror_r(errno, szError, 1024));
            }
            else {
                signed int useconds;
                signed int seconds = endTime.tv_sec - startTime.tv_sec;
                if (endTime.tv_usec < startTime.tv_usec) {
                    seconds--;
                    useconds = (endTime.tv_usec+1000000) - startTime.tv_usec;
                }
                else {
                    useconds = endTime.tv_usec - startTime.tv_usec;
                }

                log ( LOG_ALL, "Elapsed time: %d seconds, %d microseconds\n", 
                      seconds, useconds);
            }
        }               
  
        /* sleep until next update */
        if( debug ) log( LOG_VER,"tad: main_loop(): going sleep\n");

        sleep( frequency );
        
        if( debug ) log( LOG_VER,"tad: main_loop(): waking up\n");
        }
    }

/*-h- int main( int argc, char **argv )
 *
 */
int main( int argc, char **argv )
    {
    WORD error=0;
    int nicecheck = 0;

    /* process input parameters */
    process_args( argc, argv );

    /* initialize the process itself */
    init_tad();

    /* Initialize the inode information which will be used to know if the .bak
     * file flipped over.
     */
    init_inode_info();

    /* Set the tad process to have a lower priority */
    nicecheck = nice(10);
    if (nicecheck == -1)
      log( LOG_ALL, "\nTAD ERROR: Lowering priority of tad process with nice command failed!\n\n");
        
    /* read configuration files - initialize Tester Archive */
    ta_init_set_verbose_mode( TA_INIT_MSG_VERBOSE );

    if( ! ta_init( tester_name, file_pfx_list, &error ) )
        {
        log_config_params();
        log( LOG_ALL, "Tester Archive DISABLED.\n" );
      
        if( error )
            exit( EXIT_INIT_CODES + error );
        else
            exit( EXIT_NO_ERR );
        }
    
    log_config_params();

    /* enter the main loop */
    main_loop();
    
    return 0;
    }
