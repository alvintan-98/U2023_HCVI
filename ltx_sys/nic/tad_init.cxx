/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/*
 *  tad.c - Tester Archive process
 *          Initialization procedure
 *
 *  Revision History:                                                   
 *
 *  99-11-05    yam     More information on subject field of mail
 *  99-08-18    alam    Removed all references to libgen calls.
 *  98-11-12    ll      created
 */

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <pwd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <stdarg.h>
#include <dirent.h>
#include <ctype.h>
#include <time.h>
#include <signal.h>
#include "include/ltx_names.h"
//#include "include/inventory_calls.h"
#include "include/inv_top_manager.h"
#include <nic/tad_init.h>
#include <nic/tad_def_param.h>
#include <mtplib/mtp_find_file.hxx>
#include <mtplib/mtbf_log.hxx>
#include "evxa/TestheadConnection.hxx"

#ifdef  EVTC
#define CHECK_ONLY
#endif

#ifdef TAD
#  include "tad.h"
#  include "tad_rtns.h"
#  include "tad_mail.h"
#  include "tad_dir_list.hxx"
#  include "tad_archive.h"

#include "CapArea.h"
using namespace LTXC;
using namespace Cosmos;
#endif

#if (defined( CHECK_ONLY ) && !defined( EVTC ))
#  include <pwd.h>
#endif

static  WORD ta_init_verbose_mode = TA_INIT_MSG_NORMAL;

#ifdef EVTC
#  define PR( arg )     pr( P_MSG, arg )
#elif TAD
#  define PR( arg )     log( LOG_ALL, arg )
#else
#  define PR( arg )     fprintf( stderr, arg )
#endif

/* print modes */          
enum { prAll = 0, prVer = 1 };

/* private functions */
static VOID pr_ta_init(WORD verbose_mode, const char *fmt, ... );
static VOID ta_read_cfg( FILE *cfg_file, TEXT *directory );
static VOID ta_read_cl( FILE *cl_file, PfxList &pfx_list );
static BOOL mail_script_found( TEXT *mail_script_file);
static WORD parse_config_files(TEXT *tester_name);
#ifdef TAD
static WORD wait_tester_get_unique_crate_serial_number(TEXT *tester_name);
#endif // TAD
static BOOL prog_found( TEXT *cmd, BOOL compression );
static VOID keys_permission_ok (TEXT *gpgHomedir);
static TEXT *strtok_uppercase( TEXT *ptr, TEXT *tkn_str );
static WORD tkn_get_word( TEXT *str, WORD min, WORD max, BOOL *ok );

static TEXT tkn_sep[] = " \n\t";

#ifdef CHECK_ONLY
#ifdef EVTC
  static  TEXT gzip_command[MAX_COMMAND_LEN+1]    = ARCHIVE_GZIP_COMMAND;
  static  TEXT mail_script[PATH_MAX+1]            = ARCHIVE_MAIL_SCRIPT;
  static  TEXT gzipped_suffix[MAX_GZIP_SUFFIX+1]  = ARCHIVE_GZIP_SUFFIX;
  static  BOOL tester_archive_enabled             = FALSE;
  static  TEXT archive_dir[MAX_ARCHIVE_DIR+1];
  static  TEXT to_address[MAX_TO_ADDR+1]          = ARCHIVE_TO_ADDR;
  static  TEXT from_address[MAX_ADDR+1];
  static  TEXT customer[MAX_CUSTOMER_SITE+1]      = "";
  static  TEXT site[MAX_CUSTOMER_SITE+1]          = "";
  static  WORD archive_dir_size                   = 250; /* 250 Mega bytes/head */
  static  BOOL mail_script_ok                     = FALSE;
  static  BOOL encrypting                         = FALSE;
  static  TEXT encrypt_command[MAX_COMMAND_LEN]   = ARCHIVE_ENCRYPT_COMMAND;
  static  TEXT encrypt_homedir[PATH_MAX+1]        = ARCHIVE_ENCRYPT_HOMEDIR;
  static  TEXT encrypt_options[MAX_OPTIONS_LEN]   = ARCHIVE_ENCRYPT_OPTIONS;
  static  TEXT encrypt_suffix[MAX_ENCRYPT_SUFFIX] = ARCHIVE_ENCRYPT_SUFFIX;
  static  WORD frequency                          = ARCHIVE_UPDATE_INTERVAL;
  static  BOOL independent                        = FALSE;
  static  BOOL measure_timing                     = FALSE;
  static  WORD report_mode                        = REPORT_MODE_INTERVAL;
  static LWORD report_cfg_data                    = 1;
  static  TEXT tester_sn[MAX_TESTER_SN+1]         = TESTER_SN_DEFAULT ;
  static  TEXT tester_age[MAX_TESTER_AGE+1]       = TESTER_AGE_DEFAULT ;
  static  TEXT tester_ta[MAX_TESTER_TA+1]         = TESTER_TA_DEFAULT ;
  static  TEXT send_time_of_day[TIME_OF_DAY_SIZE+1] = TIME_OF_DAY_DEFAULT;
  static  struct tm send_tod_struct;
#else /* EVTC not defined */
   TEXT gzip_command[MAX_COMMAND_LEN+1]    = ARCHIVE_GZIP_COMMAND;
   TEXT mail_script[PATH_MAX+1]            = ARCHIVE_MAIL_SCRIPT;
   TEXT gzipped_suffix[MAX_GZIP_SUFFIX+1]  = ARCHIVE_GZIP_SUFFIX;
   BOOL tester_archive_enabled             = FALSE;
   TEXT archive_dir[MAX_ARCHIVE_DIR+1];
   TEXT to_address[MAX_TO_ADDR+1]          = ARCHIVE_TO_ADDR;
   TEXT from_address[MAX_ADDR+1];
   TEXT customer[MAX_CUSTOMER_SITE+1]      = "";
   TEXT site[MAX_CUSTOMER_SITE+1]          = "";
   WORD archive_dir_size                   = 250; /* 250 Mega bytes/head */
   BOOL mail_script_ok                     = FALSE;
   BOOL encrypting                         = FALSE;
   TEXT encrypt_command[MAX_COMMAND_LEN]   = ARCHIVE_ENCRYPT_COMMAND;
   TEXT encrypt_homedir[PATH_MAX+1]        = ARCHIVE_ENCRYPT_HOMEDIR;
   TEXT encrypt_options[MAX_OPTIONS_LEN]   = ARCHIVE_ENCRYPT_OPTIONS;
   TEXT encrypt_suffix[MAX_ENCRYPT_SUFFIX] = ARCHIVE_ENCRYPT_SUFFIX;
   WORD frequency                          = ARCHIVE_UPDATE_INTERVAL;
   BOOL independent                        = FALSE;
   BOOL measure_timing                     = FALSE;
   WORD report_mode                        = REPORT_MODE_INTERVAL;
  LWORD report_cfg_data                    = 1;
   TEXT tester_sn[MAX_TESTER_SN+1]         = TESTER_SN_DEFAULT ;
   TEXT tester_age[MAX_TESTER_AGE+1]       = TESTER_AGE_DEFAULT ;
   TEXT tester_ta[MAX_TESTER_TA+1]         = TESTER_TA_DEFAULT ;
   TEXT send_time_of_day[TIME_OF_DAY_SIZE+1] = TIME_OF_DAY_DEFAULT;
   struct tm send_tod_struct;
#endif /* ifdef EVTC */
#endif /* ifdef CHECK_ONLY */

/* Global variables holding the "source" of the parameter*/
TEXT src_archDirSize[PATH_MAX+1]   = "default";
TEXT src_archEnabled[PATH_MAX+1]   = "default";
TEXT src_customer[PATH_MAX+1]      = "default";
TEXT src_encryptCmd[PATH_MAX+1]    = "default";
TEXT src_encryptHomedir[PATH_MAX+1]= "default";
TEXT src_encryptOptions[PATH_MAX+1]= "default";
TEXT src_encryptSuffix[PATH_MAX+1] = "default";
TEXT src_encrypting[PATH_MAX+1]    = "default";
TEXT src_frequency[PATH_MAX+1]     = "default";
TEXT src_fromAddr[PATH_MAX+1]      = "default";
TEXT src_gzipCmd[PATH_MAX+1]       = "default";
TEXT src_gzipSuffix[PATH_MAX+1]    = "default";
TEXT src_independent[PATH_MAX+1]   = "default";
TEXT src_mailScript[PATH_MAX+1]    = "default";
TEXT src_measureTime[PATH_MAX+1]   = "default";
TEXT src_sendTOD[PATH_MAX+1]       = "default";
TEXT src_site[PATH_MAX+1]          = "default";
TEXT src_testerAge[PATH_MAX+1]     = "unset";
TEXT src_testerSN[PATH_MAX+1]      = "unset";
TEXT src_toAddr[PATH_MAX+1]        = "default";

char* lasts;
/********************* PUBLIC FUNCTIONS ************************/

/*-h- VOID ta_init_set_verbose_mode( WORD mode )
 *
 */
VOID ta_init_set_verbose_mode( WORD mode )
    {
    if( mode <= TA_INIT_MSG_VERBOSE )
        ta_init_verbose_mode = mode;
    }

/*-h- BOOL ta_init( TEXT *tester_name, PfxList &pfx_list, WORD *error_code )
 * tester_name  - the name of the tester
 * pfx_list     - an empty object to be filled with cla/checker prefix list
 * error_code   - status is returned in that variable
 *
 * It return TRUE if TA is enabled
 * It returns FALSE if TA is disabled ( error number returned in error_code )
 */
BOOL ta_init( TEXT *tester_name, PfxList &pfx_list, WORD *error_code )
    {
    TEXT buf[PATH_MAX+1];
    FILE       *f;
    const char *transformedName;
    mode_t     holdMask;
    
    /* set full tester archive directory */
    sprintf( archive_dir, "%s/%s/%s", LTX_TESTERS, tester_name, ARCHIVE_DIR_NAME );

    /* set default from address */
    strcpy( from_address, tester_name );    
        
    /* check the access to the archive directory */
    if( ltx_access( archive_dir, R_OK | W_OK | X_OK)!=0 )
        {
        char szError[1024]; 
#if ( defined( CHECK_ONLY ) && !defined( EVTC ) )
        /* if it is a simulator - try to get to it using user's home directory */
        WORD len,i;

        char buf_passw[1024];
        int rc;
        struct passwd password;
        struct passwd *pwd;
        BOOL ok = FALSE;

        len = strlen( tester_name );
        if( (len > 4 ) &&  !strncmp( ( tester_name + ( len - 4 ) ), "_sim", 4 ) )
            {
            /*find user's name */
            strcpy( buf, tester_name );
            for( i=0; i<len; i++ )
                {
                if( buf[i] == '_' )
                    {
                    buf[i] = '\0';
                    break;
                    }
                }
            /* get user's home directory */
            rc = getpwnam_r(buf, &password, buf_passw, 1024, &pwd);

            if( pwd )
                {
                sprintf( buf, "%s/synchro_sim/%s/%s", pwd->pw_dir, tester_name, ARCHIVE_DIR_NAME );
                if( !ltx_access( buf, R_OK | W_OK | X_OK ) )
                    {
                    strcpy( archive_dir, buf );
                    ok = TRUE;
                    }
                }

            if( !ok )
                {
                /* if archive directory doesn't exist exit program */
                pr_ta_init( prAll, "TA ERROR: Can't find archive directory: %s\n"
                                   "    Error: %s\n"
                                   "    Check if this simulator exists\n", buf, strerror_r(errno, szError, 1024) );
                *error_code = TA_INIT_DIR;
                return FALSE;
                }
            }
        else
            {
            /* if archive directory doesn't exist exit program */
            pr_ta_init( prAll, "TA ERROR: Don't have full access to the archive directory (%s)\n"        
                               "    Error: %s\n", archive_dir, strerror_r(errno, szError, 1024) );
            *error_code = TA_INIT_DIR;
            return FALSE;
            }
#else
        /* if archive directory doesn't exist exit program */
        pr_ta_init( prAll, "TA ERROR: Don't have full access to the archive directory (%s)\n"        
                           "    Error: %s\n", archive_dir, strerror_r(errno, szError, 1024) );
        *error_code = TA_INIT_DIR;
        return FALSE;
#endif
        }

    *error_code = parse_config_files(tester_name);

    /* check whether everything OK with configuration */
    if( *error_code != TA_INIT_OK )
        {
        /* return FALSE in each case except compression program problem */
        if( *error_code != TA_INIT_COMP )
            {
            return FALSE;
            }
        }

/* Get the unique crate serial number ONLY if we are the tad process.
 * TCIF never uses that AND calling this code will cause TCIF to 
 * hang waiting for the Tester Ready notification.
 */
#ifdef TAD
    /* Get the Unique Crate Serial Number from the inventory */
    *error_code = wait_tester_get_unique_crate_serial_number(tester_name);

    // Special handling for simulators: the UCSN will be all zeros, 
    // but we still want to be able to run for testing purposes.
    // Copy the simulator's name into the tester_ucsn and continue.
    if ((*error_code == UCSN_SN_ALL_ZEROS) && strstr(tester_name, "_sim")) {
        strcpy(tester_ucsn, tester_name);
        *error_code = UCSN_OK;
        pr_ta_init(prAll, "TA INFO: The tester's unique crate serial number is all zeros\n");
        pr_ta_init(prAll, "         but tester name contains '_sim'. Setting UCSN to tester\n");
        pr_ta_init(prAll, "         name '%s' and continuing...\n", tester_name);

    }

    // Now handle all the other cases.        
    if ((*error_code != UCSN_OK) && (*error_code != UCSN_TRUNCATED) ) {
        TEXT error_msg[1025];
        switch  (*error_code) {
        case UCSN_NO_HEADER_LINE:
            sprintf(error_msg, "TA ERROR: No header line found in %s file",
                    IU_ALL_OUTPUT);
            break;
        case UCSN_NO_CRATE_LINE:
            sprintf(error_msg, "TA ERROR: No line with a unique crate found in %s file",
                    IU_ALL_OUTPUT);
            break;
        case UCSN_CANT_ACCESS_IU_FILE:
            sprintf(error_msg, "TA ERROR: Cannot access the inventory file %s to read the unique crate.",
                    IU_ALL_OUTPUT);
            break;
        case UCSN_SN_ALL_ZEROS:
            sprintf(error_msg, "TA ERROR: Unique crate serial number for part named %s\
 found in file %s contains only zeros",
                    tester_uc_name, IU_ALL_OUTPUT);
            break;
        case TA_INIT_CEX_INVOKE:
            sprintf(error_msg, "TA ERROR: Unable to invoke CEX to determine if tester is ready");
            break;
        case TA_INIT_TESTER_CXN_FAILED:
            sprintf(error_msg, "TA ERROR: Unable to connect to the tester");
            break;
        case TA_INIT_BOOT_TIMEOUT:
            sprintf(error_msg, "TA ERROR: Timed out waiting for tester to be ready");
            break;
        default:
            sprintf(error_msg, "TA ERROR: Unrecognized error code %d returned from wait_tester_get_unique_crate_serial_number",
                    *error_code);
            break;
        }
        pr_ta_init(prAll, "%s\n", error_msg);
        return FALSE;
    }

    if( !strlen(tester_ucsn) ) {
        pr_ta_init(prAll, "TA ERROR: The tester's unique crate serial number zero length. Aborting!\n");
        *error_code = TA_INIT_NO_UCSN;
        return FALSE;
    }
#endif

    /* read the checker list */
    /* LTXun22902 We simply use the all_diags file which already has all diags */
    sprintf( buf, "%s/%s", LTX_DIAG, ARCHIVE_CHECKER_LIST );
    if( ltx_access( buf, R_OK ) != 0 )
        {
            pr_ta_init( prAll, "TA ERROR: Cannot find the cal/checker list file '%s'\n",
                        buf);
            *error_code = TA_INIT_CL;
            return FALSE;
        }
    
    if( (f=ltxhome_fopen(buf, "r"))!=NULL )
        {
        pr_ta_init( prVer, "TA INFO: reading cal/checker list: %s\n", buf);
        ta_read_cl( f, pfx_list );
        fclose( f );
        }
    else
        {
        char szError[1024]; 
        pr_ta_init( prAll, "TA ERROR: Cannot open the cal/checker list file: %s\n"
                           "    Error: %s\n", buf, strerror_r(errno, szError, 1024) );
        *error_code = TA_INIT_CL;
        return FALSE;
        }
    
#ifndef CHECK_ONLY    
    /* try to open file .archive.dat file which keeps the time of the latest report that has been sent */
    sprintf( buf, "%s/%s", archive_dir, ARCHIVE_DATA_FILE );
    latest_update = 0;
    if( ( f=ltxhome_fopen(buf,"r") ) )
        {
        /* read the time of the latest report update */
        if( fread( &latest_update, sizeof( time_t ), 1, f ) != 1 )
            {
            /* if error during reading - set value 0 */
            latest_update = 0;
            }
        fclose( f );
        }
#endif

    /* LTXun21830 
     * Create the data and send directories if they don't already exist. 
     * There is not a lot of error handling here because if it fails we'll
     * continue in any case.
     */
    holdMask = umask(0);
    sprintf( buf, "%s/%s", archive_dir, ARCHIVE_DATA_DIR);
    transformedName = ltx_transform_path(buf);
    if (access(transformedName, F_OK) < 0 ) {
        mkdir(transformedName, (S_IRWXU | S_IRWXG | S_IRWXO));
    }
    delete [] transformedName;
    
    sprintf( buf, "%s/%s", archive_dir, ARCHIVE_SEND_DIR);
    transformedName = ltx_transform_path(buf);
    if (access(transformedName, F_OK) < 0 ) {
        mkdir(transformedName, (S_IRWXU | S_IRWXG | S_IRWXO));
    }
    delete [] transformedName;
    umask(holdMask);

    *error_code = TA_INIT_OK;
    return TRUE;    

    }

/********************* static FUNCTIONS *************************/
/*-h- static WORD parse_config_files(TEXT *tester_name)
 *
 * Reads each of the configuration files found in this order:
 *   /ltx/site
 *   /ltx/testers/<tester_name>/archive
 * Only the last one MUST exist and it MUST contain the tester serial
 * number and age. Serial number and age found in files other than
 * the last are ignored.
 * For all other keywords, a keyword found in a later file overrides what a
 * previous file set.
 *
 * Returns:
 *    TA_INIT_OK       - files parsed OK and initialization succeeded
 *    TA_INIT_DISABLED - files parsed OK but TA was disabled
 *    TA_INIT_CFG      - can't find or read configuration file
 *    TA_INIT_MAIL     - the mail program could not be found
 *    TA_INIT_COMP     - the compression program could not be found
 *    TA_INIT_NO_SN    - the serial number was not set
 *    TA_INIT_NO_AGE   - the age was not set
 */
static WORD parse_config_files(TEXT *tester_name)
{
    FILE *configFile;
    TEXT buf[PATH_MAX+1];
    const char *transformedName;
    TEXT gpgPath[PATH_MAX+1];
    TEXT gpgHomedir[PATH_MAX+1];
    
    /* Initialize the send time of day structure to the default time
     * in case we don't encounter it in any of the files. 
     * Do it here so it will be done just once.
     */
    if (!strptime(TIME_OF_DAY_DEFAULT, "%R", &send_tod_struct)) {
        pr_ta_init( prAll, "TA WARNING: error initializing time of day default. Continuing...\n");
    }
    
    /* Get the site specific information. This file need not exist. */
    sprintf( buf, "%s/%s", LTX_SITE, ARCHIVE_CFG_FILE );
    if( ! ltx_access( buf, R_OK )) {
        if( (configFile = ltxhome_fopen( buf, "r" )) ) {
            ta_read_cfg(configFile, LTX_SITE); 
            fclose( configFile );
        }
    }
    
    /* Now get the tester specific details. This file MUST exist for TA to
     * be enabled. */
    sprintf( buf, "%s/%s", archive_dir, ARCHIVE_CFG_FILE );
    if( (configFile = ltxhome_fopen( buf, "r" )) ) {
        ta_read_cfg(configFile, archive_dir); 
        fclose( configFile );
    } else {
    char szError[1024]; 
	pr_ta_init( prAll, "TA ERROR: Cannot open the configuration file: %s\n"
		    "    Error: %s\n", buf, strerror_r(errno, szError, 1024));
        return TA_INIT_CFG;
    }

    /* Now that we've checked all the files we're interested in, check
     * for errors in the final value of interesting parameters.
     */
    if( !strcmp(from_address, tester_name))
        {
        pr_ta_init( prAll,"TA WARNING: 'From:' e-mail address has not been specified\n"
                          "    Default address: <%s> will be used\n", from_address );
        }

    if( ! mail_script_found( mail_script ) )
        {
        return TA_INIT_MAIL;
        }
    
    /* If we are encrypting make sure program exists */
    if (encrypting)
        {
        transformedName = ltx_transform_path(encrypt_command);
        strcpy(gpgPath, transformedName);
        delete [] transformedName;

        if ( !prog_found ( gpgPath, FALSE) )
            {
            pr_ta_init( prAll, "TA ERROR: Cannot find the encryption program: %s"
                    " transformed to LTX PATH %s\n", encrypt_command, gpgPath);
            return TA_INIT_ENCRYPT;
            }

        transformedName = ltx_transform_path(encrypt_homedir);
        strcpy(gpgHomedir, transformedName);
        delete [] transformedName;

        /* The final encrypt command must be built up from the command, homedir and 
         * options. Make sure it all fits and then rewrite the final command.
         */

        if ((strlen(gpgPath) + strlen(gpgHomedir) + strlen(encrypt_options)) > MAX_COMMAND_LEN)
            {
            pr_ta_init( prAll, "TA ERROR: elements of encryption command too long.\n"
                        "    Have room for %d but after resolution combined length is %d.\n"
                        "    Resolved command path: %s\n"
                        "    Resolved homedir path: %s\n"
                        "    Options:               %s\n",
                        MAX_COMMAND_LEN,
                        strlen(gpgPath) + strlen(gpgHomedir) + strlen(encrypt_options),
                        gpgPath, gpgHomedir, encrypt_options);
            return TA_INIT_ENCRYPT;
            }

        /* if everything is found and fits, write it all back to the command we
         * will eventually execute.
         */
        snprintf(encrypt_command, 9215, "%s --homedir %s %s", gpgPath, gpgHomedir, encrypt_options);

        /* check permissions on the gpg home directory */
        keys_permission_ok(gpgHomedir);
        }
 
    /* Even if we are encrypting, we still gzip the dlog files, so need this in any case. */    
    if( !prog_found( gzip_command, TRUE ) )
        {
        return TA_INIT_COMP;
        }

    if( !strlen(tester_sn) )
        {
        pr_ta_init(prAll, "TA ERROR: Tester serial number was not set in tester's config file. Aborting!\n");
        return TA_INIT_NO_SN;
        }
    
    if( !strlen(tester_age) )
        {
        pr_ta_init(prAll, "TA ERROR: Tester age was not set in tester's config file. Aborting!\n");
        return TA_INIT_NO_AGE;
        }

    return tester_archive_enabled ? TA_INIT_OK : TA_INIT_DISABLED;
}


#ifdef TAD
/*-h- static WORD wait_tester_get_unique_crate_serial_number(TEXT *tester_name)
 *
 * tester_name - name of the tester
 *
 * Returns an error code.
 *
 * Gets the serial number of the unique crate for whatever type of
 * system this is from the inventory files.
 * To do this we must wait until the tester is ready so that we know
 * the inventory is complete and we are not working with old, possibly
 * wrong files.
 * 
 */
static WORD wait_tester_get_unique_crate_serial_number(TEXT *tester_name)
{
    // If we're running independently don't care if rest of tester processes
    // are running.
    if ( independent ) {
        pr_ta_init( prAll, "Running independently of other tester processes\n");
        /* Tester is booted, get the UCSN number and name */
        return mtp_get_unique_crate_serial_number(tester_ucsn);
    }

    // make this TestheadConnection a local object since this is the only place
    // tad needs to talk to the tester
    TestheadConnection testhead(tester_name, 1); // use default 20 seconds timeout
    if (testhead.getStatus() != EVXA::OK) {
        pr_ta_init( prAll, "Can't connect to tester: %s\n", testhead.getStatusBuffer());
        return TA_INIT_TESTER_CXN_FAILED;
    }


    /* Make sure the tester has finish booting.
     * After 10 minutes just give up. */
#define MAX_WAIT_TIME 600
#define TESTER_CHECK_FREQUENCY 5
    INT time_eclapsed = 0;
    while ( time_eclapsed < MAX_WAIT_TIME ) {
        if (testhead.isTesterReady())
            break;
        pr_ta_init( prAll, "TA INFO: Sleeping %d seconds waiting for tester to be ready\n", TESTER_CHECK_FREQUENCY );
        sleep(TESTER_CHECK_FREQUENCY);
        time_eclapsed += TESTER_CHECK_FREQUENCY;
    }

    if ( time_eclapsed < MAX_WAIT_TIME ) {
        pr_ta_init( prAll, "Detected tester ready\n");
		return mtp_get_unique_crate_serial_number(tester_ucsn);
    }
    else {
        return TA_INIT_BOOT_TIMEOUT;
    }

}

#endif /* TAD */

/*-h- static VOID keys_permission_ok(TEXT *gpgHomedir) 
 *
 * gpgHomedir - ltx-transformed path to the .gnupg homedirectory
 *
 * If the current user does not have the needed protections error messages
 * are printed out and the program defaults to using gzip instead of 
 * encryption.
 */
static VOID keys_permission_ok(TEXT *gpgHomedir) 
{
    TEXT keyFile[PATH_MAX+1];
    const char *keyFiles[] = { "secring.gpg", "pubring.gpg", "trustdb.gpg", "random_seed" }; 
    COUNT fileNum;
    
    /* If we are encrypting, make sure the user running this process has
     * adequate rights to the key files and directory. If not, set default
     * to not encrypting so we will continue to get Tester Archive data.
     */
    if (access ( gpgHomedir, R_OK | W_OK | X_OK) != 0) {
        pr_ta_init( prAll, "TA ERROR:  Insufficient permissions on the "
                    "encryption homedir: %s transformed to LTX PATH %s\n", 
                    encrypt_homedir, gpgHomedir);
        encrypting = FALSE;
    }
    else {
        for (fileNum = 0; fileNum < 4; fileNum++) {
            if (snprintf( keyFile, PATH_MAX, "%s/%s", gpgHomedir, keyFiles[fileNum]) > 
                PATH_MAX) {
                pr_ta_init(prAll, "TA ERROR: path to gpg key files to long,"
                           " cannot check permissions.\n");
                encrypting = FALSE;
                break;
            }
            else {
                if (access ( keyFile, R_OK | W_OK) != 0) {
                    pr_ta_init( prAll, "TA ERROR:  Insufficient permissions on the encryption key file "
                                "%s\n", keyFile);
                    encrypting = FALSE;
                    break;
                }
            }
        }
    }
    if (!encrypting) {
        /* If we are no longer encrypting there's been an error. Give more info.*/
        char buf_passw[1024];
        int rc;
        struct passwd password;
        struct passwd *ptr;

        rc = getpwuid_r(getuid(), &password, buf_passw, 1024, &ptr);

        if (ptr == NULL)
        {
            if (rc != 0)
                errno = rc;
        }

        pr_ta_init(prAll,"TA INFO: tad process running as user %s\n", ptr->pw_name);
        struct stat stat_buf;
        int stat_ret = stat(gpgHomedir, &stat_buf);
        rc = getpwuid_r(stat_buf.st_uid, &password, buf_passw, 1024, &ptr);

        if (ptr == NULL)
        {
            if (rc == 0)
                fprintf(stderr, "keys_permission_ok : Not found\n");
            else
            {
                errno = rc;
                fprintf(stderr, "keys_permission_ok : getpwuid_r\n");
            }
        }
        pr_ta_init(prAll,"TA INFO: gpgHomedir belongs to %s\n", ptr->pw_name);
        pr_ta_init(prAll,"TA WARNING: Due to key file permission problems "
                   "files will NOT be encrypted before emailing!\n", 
                   ptr->pw_name);
    }
    return;
}

/*-h- static WORD ta_read_cfg( FILE *cfg_file, TEXT *directory )
 * cfg_file     - pointer to open configuration file
 *
 * Reads the configuration file and sets global variables accordingly.
 */
static VOID ta_read_cfg( FILE *cfg_file, TEXT *directory )
    {
    TEXT buf[PATH_MAX+1];
    TEXT configFile[PATH_MAX+1];
    TEXT *ptr;
    WORD line = 0;
    WORD whatsLeft;
    WORD archiveSize;
    BOOL ok = FALSE;

    sprintf(configFile, "%s/%s", directory, ARCHIVE_CFG_FILE);    

    /* read configuration file */
    while( fgets( buf, PATH_MAX, cfg_file ) )
        {

        line++;
        
        /* get the first word and uppercase it */
        ptr = strtok_uppercase( buf, tkn_sep );

        /* skip blank lines */
        if( !ptr )  continue;
        if( *ptr == '\0' )  continue;

        /* if comment - skip the line */
        if( !strncmp(ptr, "--", 2) )    continue;


        /* parse keywords */
        if( !strncmp(ptr, ZIP_COMMAND_KEYWORD, strlen(ZIP_COMMAND_KEYWORD) ) )
            {
            /* zip program command */

            /* get next token */
            ptr = strtok_r( NULL, tkn_sep, &lasts);

            if( ptr )
                {
                strncpy( gzip_command, ptr, MAX_COMMAND_LEN );
                /* copy remaining tokens */
                while( (ptr=strtok_r(NULL, tkn_sep, &lasts ) ) )
                    {
                    strncat( gzip_command, " ", whatsLeft = MAX_COMMAND_LEN - strlen( gzip_command ) );
                    strncat( gzip_command, ptr, whatsLeft - 1 );
                    }
                strcpy(src_gzipCmd, directory);
                }
            else
                {
                pr_ta_init( prAll, "TA WARNING: in config file %s, line: %d - compress command not specified, default '%s' has been set\n", configFile, line, gzip_command );
                }
            continue;
            }
        else if( !strncmp(ptr, TESTER_ARCHIVE_KEYWORD, strlen(TESTER_ARCHIVE_KEYWORD) ) )
            {
            ptr = strtok_uppercase( NULL, tkn_sep );
            if( !ptr )
                {
                pr_ta_init( prVer, "TA WARNING: in config file %s, line: %d - tester archive mode not defined - TA disabled\n", configFile, line );
                tester_archive_enabled = FALSE;
                continue;
                }
            else
                {
                if( !strncmp( ptr, TESTER_ARCHIVE_ENABLE, strlen(TESTER_ARCHIVE_ENABLE) ) )
                    {
                    tester_archive_enabled = TRUE;
                    strcpy(src_archEnabled, directory);
                    }
                else if( !strncmp( ptr, TESTER_ARCHIVE_DISABLE, strlen(TESTER_ARCHIVE_DISABLE) ) )
                    {
                    tester_archive_enabled = FALSE;
                    strcpy(src_archEnabled, directory);
                    }
                else
                    {
                    pr_ta_init( prAll, "TA WARNING: in config file %s, line: %d - unrecognized mode specified: %s - TA disabled\n", configFile, line, ptr );
                    tester_archive_enabled = FALSE;
                    }
                continue;
                }
            }
        else if( !strncmp(ptr, ZIP_SUFFIX_KEYWORD, strlen(ZIP_SUFFIX_KEYWORD)) )
            {
            /* zip file suffix */
            ptr = strtok_r( NULL, tkn_sep, &lasts );
            if( ptr )
                {
                strncpy( gzipped_suffix, ptr, MAX_GZIP_SUFFIX );
                strcpy(src_gzipSuffix, directory);
                }
            else
                {
                pr_ta_init( prVer, "TA WARNING: in config file %s, line: %d - file name suffix not specified, default '%s' has been set\n", configFile, line, gzipped_suffix);
                }
            continue;
            }
        else if( !strncmp(ptr, TO_ADDR_KEYWORD, strlen(TO_ADDR_KEYWORD)) )
            {
            /* To address */
            ptr = strtok_r( NULL, tkn_sep, &lasts );
            if( ptr )
                {
                strncpy( to_address, ptr, MAX_TO_ADDR );
                while( (ptr = strtok_r( NULL, tkn_sep, &lasts ) ) )
                    {
                    strncat( to_address, " ", whatsLeft = MAX_TO_ADDR - strlen( to_address) );
                    strncat( to_address, ptr, whatsLeft - 1 );
                    }
                strcpy(src_toAddr, directory);
                }
            else
                {
                pr_ta_init( prAll, "TA WARNING: in config file %s, line: %d - TO addresses not specified, default address: '%s' has been set\n", configFile, line, to_address );
                }
            continue;
            }
        else if( !strncmp(ptr, FROM_ADDR_KEYWORD, strlen( FROM_ADDR_KEYWORD) ) )
            {
            /* From address */
            ptr = strtok_r( NULL, tkn_sep, &lasts );
            if( ptr )
                {
                strncpy( from_address, ptr, MAX_ADDR );
                strcpy(src_fromAddr, directory);
                }
            else
                {
                pr_ta_init( prAll, "TA WARNING: in config file %s, line: %d - FROM addresses not specified, default address: '%s' has been set\n", configFile, line, from_address );
                }
            continue;
            }
        else if( !strncmp(ptr, CUSTOMER_KEYWORD, strlen( CUSTOMER_KEYWORD) ) )
            {
            /* Customer */
            ptr = strtok_r( NULL, "\n", &lasts ); /* allow spaces and tabs here */
            if( ptr )
                {
                while (*ptr == ' ') ptr++; /* but remove leading spaces */
                strncpy( customer, ptr, MAX_CUSTOMER_SITE );
                strcpy(src_customer, directory);
                }
            else
                {
                pr_ta_init( prAll, "TA WARNING: in config file %s, line: %d - CUSTOMER not specified, defaulting to blank\n", configFile, line );
                }
            continue;
            }
        else if( !strncmp(ptr, SITE_KEYWORD, strlen( SITE_KEYWORD) ) )
            {
            /* Site */
            ptr = strtok_r( NULL, "\n", &lasts ); /* allow spaces and tabs here */
            if( ptr )
                {
                while (*ptr == ' ') ptr++; /* but remove leading spaces */
                strncpy( site, ptr, MAX_CUSTOMER_SITE );
                strcpy(src_site, directory);
                }
            else
                {
                pr_ta_init( prAll, "TA WARNING: in config file %s, line: %d - SITE not specified, defaulting to blank\n", configFile, line );
                }
            continue;
            }
        else if( ! strncmp(ptr, ARCHIVE_SIZE_KEYWORD, strlen( ARCHIVE_SIZE_KEYWORD ) ) )
            {
            /* directory size */
            ptr = strtok_r( NULL, tkn_sep, &lasts );
            if( ptr )
                {
                archiveSize = tkn_get_word ( ptr, ARCHIVE_MIN_SIZE, ARCHIVE_MAX_SIZE, &ok );
                if( ok )
                    {
                    archive_dir_size = archiveSize;
                    strcpy(src_archDirSize, directory);
                    continue;
                    }
                }
            pr_ta_init( prAll, "TA WARNING: in config file %s, line: %d - archive size specified incorrectly - default value set: %d\n", configFile, line, archive_dir_size);
            continue;
            }
        else if( !strncmp(ptr, SEND_REPORT_TIME_OF_DAY, strlen(SEND_REPORT_TIME_OF_DAY)) )
            {
                /* time of day to send */
                ptr = strtok_r( NULL, tkn_sep, &lasts );
                if( ptr ) {
                    if (strptime(ptr, "%R", &send_tod_struct)) {
                        strcpy(send_time_of_day, ptr);
                        strcpy(src_sendTOD, directory);
                        continue;
                    } else /* need to restore the default to the struct */
                        if (!strptime(TIME_OF_DAY_DEFAULT, "%R", &send_tod_struct)) {
                            pr_ta_init( prAll, "TA WARNING: error initializing time of day default. Continuing...\n");
                        }
                    pr_ta_init(prAll, "TA ERROR: in config file %s, line: %d - time must be between 00:00 and 23:59 - found %s - ignored\n", configFile, line, ptr);
                }
                else 
                    {
                        pr_ta_init( prVer, "TA WARNING: in config file %s, line: %d - time of day not specified, default '%s' has been set\n", configFile, line, send_time_of_day);
                    }
                continue;
            }
    else if( !strncmp( ptr, MAIL_SCRIPT_KEYWORD, strlen( MAIL_SCRIPT_KEYWORD )) )
            {
            /* mail script name */
            ptr = strtok_r( NULL, tkn_sep, &lasts );
            if( ptr )
                {
                strncpy( mail_script, ptr, PATH_MAX );
                strcpy(src_mailScript, directory);
                }
            else
                {
                pr_ta_init( prAll, "TA WARNING: in config file %s, line: %d - mail script filename unspecified  - default name set instead: %s\n", configFile, line, mail_script );
                }
            continue;
            }
        else if( !strncmp( ptr, TESTER_SN_KEYWORD, strlen( TESTER_SN_KEYWORD )) )
            {
            /* TesterSN (Tester Serial Number) */
            if ( strcmp (directory, archive_dir)) {
                /* We ignore the tester SN UNLESS we are in the tester's directory */
                pr_ta_init (prAll, "TA WARNING: Ignoring Tester Serial Number found in file %s\n", directory);
                pr_ta_init (prAll, "    The Tester Serial Number is legal only in the tester's own configuration file.\n");
                continue;
            }
            ptr = strtok_r( NULL, tkn_sep, &lasts ) ;
            if( ptr )
                {
                strncpy( tester_sn, ptr, MAX_TESTER_SN ) ;
                strcpy(src_testerSN, directory);
                }
            else
                {
                pr_ta_init( prAll, "TA ERROR: in config file %s, line: %d - Tester serial number unspecified \n", configFile, line );
                }
            continue;
            }
        else if( !strncmp( ptr, TESTER_AGE_KEYWORD, strlen( TESTER_AGE_KEYWORD )) )
            {
            /* TesterAge */
            if ( strcmp (directory, archive_dir)) {
                /* We ignore the tester age UNLESS we are in the tester's directory */
                pr_ta_init (prAll, "TA WARNING: Ignoring Tester Age found in file %s\n", directory);
                pr_ta_init (prAll, "    The Tester Age is legal only in the tester's own configuration file.\n");
                continue;
            }
            ptr = strtok_r( NULL, tkn_sep, &lasts ) ;
            if( ptr )
                {
                strncpy( tester_age, ptr, MAX_TESTER_AGE ) ;
                strcpy(src_testerAge, directory);
                }
            else
                {
                pr_ta_init( prAll, "TA ERROR: in config file %s, line: %d - Tester Age unspecified \n", configFile, line );
                }
            continue;
            }
        else if( !strncmp(ptr, MEASURE_TIMING_KEYWORD, strlen(MEASURE_TIMING_KEYWORD) ) )
            {
            ptr = strtok_uppercase( NULL, tkn_sep );
            if( !ptr )
                {
                pr_ta_init( prVer, "TA WARNING: in config file %s, line: %d - measure timing mode not defined - measure timing is disabled\n", configFile, line );
                measure_timing = FALSE;
                continue;
                }
            else
                {
                /* reused the ENABLE/DISABLE Keyword */
                if( !strncmp( ptr, TESTER_ARCHIVE_ENABLE, strlen(TESTER_ARCHIVE_ENABLE) ) )
                    {
                    measure_timing = TRUE;
                    strcpy(src_measureTime, directory);
                    }
                else if( !strncmp( ptr, TESTER_ARCHIVE_DISABLE, strlen(TESTER_ARCHIVE_DISABLE) ) )
                    {
                    measure_timing = FALSE;
                    strcpy(src_measureTime, directory);
                    }
                else
                    {
                    pr_ta_init( prAll, "TA WARNING: in config file %s, line: %d - unrecognized mode specified: %s - measure timing disabled\n", configFile, line, ptr );
                    measure_timing = FALSE;
                    }
                continue;
                }
            }
        else if( ! strncmp(ptr, FREQUENCY_KEYWORD, strlen( FREQUENCY_KEYWORD ) ) )
            {
            /* wake up frequency */
            ptr = strtok_r( NULL, tkn_sep, &lasts );
            if( ptr )
                {
                frequency = tkn_get_word ( ptr, ARCHIVE_MIN_FREQ, ARCHIVE_MAX_FREQ, &ok );
                if( ok )
                    {
                    strcpy(src_frequency, directory);
                    continue;
                    }
                }
            frequency = ARCHIVE_UPDATE_INTERVAL; /* reset to default value */
            pr_ta_init( prAll, "TA WARNING: in config file %s, line: %d - wake up frequency must be between %d and %d - default value set: %d\n", 
                        configFile, line, ARCHIVE_MIN_FREQ, ARCHIVE_MAX_FREQ, frequency);
            continue;
            }

#ifdef ENCRYPTING
        else if( !strncmp(ptr, ENCRYPT_ENABLE_KEYWORD, strlen(ENCRYPT_ENABLE_KEYWORD) ) )
            {
            /* Enable/disable encryption - must either encrypt or compress*/
            ptr = strtok_uppercase( NULL, tkn_sep );
            if( !ptr )
                {
                pr_ta_init( prVer, "TA WARNING: in config file %s, line: %d - encryption mode not defined - encryption is enabled\n", configFile, line );
                encrypting = TRUE;
                continue;
                }
            else
                {
                /* reused the ENABLE/DISABLE Keyword */
                if( !strncmp( ptr, TESTER_ARCHIVE_ENABLE, strlen(TESTER_ARCHIVE_ENABLE) ) )
                    {
                    encrypting = TRUE;
                    strcpy(src_encrypting, directory);
                    }
                else if( !strncmp( ptr, TESTER_ARCHIVE_DISABLE, strlen(TESTER_ARCHIVE_DISABLE) ) )
                    {
                    encrypting = FALSE;
                    strcpy(src_encrypting, directory);
                    }
                else
                    {
                    pr_ta_init( prAll, "TA WARNING: in config file %s, line: %d - unrecognized mode specified: %s - encrypting enabled\n", configFile, line, ptr );
                    encrypting = TRUE;
                    }
                continue;
                }
            }
        else if( !strncmp(ptr, ENCRYPT_COMMAND_KEYWORD, strlen(ENCRYPT_COMMAND_KEYWORD) ) )
            {
            /* encryption program command */

            /* get next token */
            ptr = strtok_r( NULL, tkn_sep, &lasts);

            if( ptr )
                {
                strncpy( encrypt_command, ptr, MAX_COMMAND_LEN );
                /* copy remaining tokens */
                while( (ptr=strtok_r(NULL, tkn_sep, &lasts ) ) )
                    {
                    strncat( encrypt_command, " ", whatsLeft = MAX_COMMAND_LEN - strlen( encrypt_command ) );
                    strncat( encrypt_command, ptr, whatsLeft - 1 );
                    }
                strcpy(src_encryptCmd, directory);
                }
            else
                {
                pr_ta_init( prAll, "TA WARNING: in config file %s, line: %d - encryption command not specified, default '%s' has been set\n", configFile, line, encrypt_command );
                }
            continue;
            }
        else if( !strncmp(ptr, ENCRYPT_HOMEDIR_KEYWORD, strlen(ENCRYPT_HOMEDIR_KEYWORD) ) )
            {
            /* encryption program home directory - where we keep the public key */

            /* get next token */
            ptr = strtok_r( NULL, tkn_sep, &lasts);

            if( ptr )
                {
                strncpy( encrypt_homedir, ptr, PATH_MAX );
                /* copy remaining tokens */
                while( (ptr=strtok_r(NULL, tkn_sep, &lasts ) ) )
                    {
                    strncat( encrypt_homedir, " ", whatsLeft = PATH_MAX - strlen( encrypt_homedir ) );
                    strncat( encrypt_homedir, ptr, whatsLeft - 1 );
                    }
                strcpy(src_encryptHomedir, directory);
                }
            else
                {
                pr_ta_init( prAll, "TA WARNING: in config file %s, line: %d - encryption home directory not specified, default '%s' has been set\n", configFile, line, encrypt_homedir );
                }
            continue;
            }
        else if( !strncmp(ptr, ENCRYPT_OPTIONS_KEYWORD, strlen(ENCRYPT_OPTIONS_KEYWORD) ) )
            {
            /* encryption program options */

            /* get next token */
            ptr = strtok_r( NULL, tkn_sep, &lasts);

            if( ptr )
                {
                strncpy( encrypt_options, ptr, MAX_OPTIONS_LEN );
                /* copy remaining tokens */
                while( (ptr=strtok_r(NULL, tkn_sep, &lasts ) ) )
                    {
                    strncat( encrypt_options, " ", whatsLeft = MAX_OPTIONS_LEN - strlen( encrypt_options ) );
                    strncat( encrypt_options, ptr, whatsLeft - 1 );
                    }
                strcpy(src_encryptOptions, directory);
                }
            else
                {
                pr_ta_init( prAll, "TA WARNING: in config file %s, line: %d - encryption options not specified, default '%s' has been set\n", configFile, line, encrypt_options );
                }
            continue;
            }
        else if( !strncmp(ptr, ENCRYPT_SUFFIX_KEYWORD, strlen(ENCRYPT_SUFFIX_KEYWORD)) )
            {
            /* encrypted file suffix */
            ptr = strtok_r( NULL, tkn_sep, &lasts );
            if( ptr )
                {
                strncpy( encrypt_suffix, ptr, MAX_ENCRYPT_SUFFIX );
                strcpy(src_encryptSuffix, directory);
                }
            else
                {
                pr_ta_init( prVer, "TA WARNING: in config file %s, line: %d - encryption suffix not specified, default '%s' has been set\n", configFile, line, encrypt_suffix);
                }
            continue;
            }
#endif
        else
            {
              /* Handle all depricated features here */
              if(strcmp(ptr, "SENDREPORT") == 0)
                {
                  pr_ta_init( prAll, "TA WARNING: in config file %s, line: %d - The '%s' keyword is no longer supported.\n             You may safely remove this line from the TA config file.\n", configFile, line, ptr );
                  continue;
                }
              else
                {                  
                  /* error */             
                  pr_ta_init( prAll, "TA WARNING: in config file %s, line: %d - unrecognized keyword '%s' - line ignored\n", configFile, line, ptr );
                  continue;
                }
            }
        }
    
    }

/*-h- static BOOL mail_script_found( TEXT *mail_script)
 * mail_script                  - the name of the mail script
 *
 * searches for the mail script - if the name has been defined in the configuration file and
 * is different than the default name, search for it only in archive and site directories.
 */
static BOOL mail_script_found( TEXT *mail_script_file)
    {
    TEXT buf[PATH_MAX+1];
    BOOL name_as_default = FALSE;


    /* if the name has been specified in the cfg file, check if it is the same
       name as default */
    if( !(strncmp( mail_script_file, ARCHIVE_MAIL_SCRIPT, strlen(ARCHIVE_MAIL_SCRIPT))) )
        name_as_default = TRUE;
    
    /* now check if we have acces to the mail script */
    /* first of all check whether the name has been changed */

    if( strcmp(mail_script_file, ARCHIVE_MAIL_SCRIPT) && !name_as_default)
        {
        if( mail_script[0] == '/' )
            {
            if( access( mail_script_file, F_OK ) != 0 )
                {
                pr_ta_init( prAll, "TA ERROR: Cannot find the mail script: %s\n", mail_script_file );
                return FALSE;
                }
            else
                pr_ta_init( prVer, "TA INFO: Using mail script: %s\n", mail_script_file );
            }
        else /* mail script name is not a full path */
            {
            /* first try starting from the archive directory */
            sprintf( buf, "%s/%s", archive_dir, mail_script_file );
            if( !ltx_access( buf, F_OK ) )
                {
                pr_ta_init( prVer, "TA INFO: Using mail script: %s\n", buf );
                strcpy( mail_script_file, buf );
                }
            else
                {
                /* then check the site directory */
                sprintf( buf, "%s/%s", LTX_SITE, mail_script_file );
                if( !ltx_access( buf, F_OK ) )
                    {
                    pr_ta_init( prVer, "TA INFO: Using mail script: %s\n", buf );
                    strcpy( mail_script_file, buf );
                    }
                else
                    {
                    pr_ta_init( prAll, "TA ERROR: Cannot find the mail script: %s\n", mail_script_file);
                    return FALSE;
                    }
                }
            }
        }
    else
        {
        /* try archive directory */
        sprintf( buf, "%s/%s", archive_dir, mail_script_file );
        if( ltx_access( buf, F_OK ) !=0 )
            {
            /* try site directory */
            sprintf( buf, "%s/%s", LTX_SITE, mail_script_file );
            if( ltx_access( buf, F_OK ) !=0 )
                {
                /* try sys directory */
                sprintf( buf, "%s/%s", LTX_SYS, mail_script_file );
                if( ltx_access( buf, F_OK ) != 0 )
                    {
                    pr_ta_init( prAll, "TA ERROR: Cannot find the mail script: %s\n", mail_script_file);
                    return FALSE;
                    }
                }
            }
        /* copy the valid name into the buffer */
        strcpy( mail_script_file, buf );
        pr_ta_init( prVer, "TA INFO: using the mail script: %s\n", mail_script_file );
        }
    return TRUE;
    }
/*-h- static VOID ta_read_cl( FILE *cl_file, PfxList &pfx_list )
 *
 */
static VOID ta_read_cl( FILE *cl_file, PfxList &pfx_list )
    {
      /* Reads the all_diags file. (Used to read Archive.cl) */

    TEXT buf[PATH_MAX+1];
    TEXT *ptr;

    /* clean the object */
    pfx_list.clean();
    char* l;
    /* read consecutive lines */
    while( fgets(buf, PATH_MAX, cl_file)  )
        {
        ptr = strtok_r( buf, tkn_sep, &l);

        /* skip empty lines */
        if( ! ptr ) continue;
        if( *ptr == '\0' ) continue;

        /* skip commented lines */
        if( !strncmp( ptr, "--", 2 ) ) continue;
        
        pfx_list.append_uniq( ptr );

        }
    }

/*-h- static BOOL prog_found( TEXT *cmd, BOOL compression )
 * It checks if it can find the program specified.
 * If it is for compression and the program is not found
 * the default '/bin/compress -c' is set.
 */
static BOOL prog_found( TEXT *cmd, BOOL compression )
    {
    TEXT *ptr;
    TEXT local_copy[MAX_COMMAND_LEN+1];
    TEXT buf[PATH_MAX+1];
    BOOL ok = TRUE;

    strncpy( local_copy, cmd, MAX_COMMAND_LEN );
    char* l;
    ptr = strtok_r( local_copy, tkn_sep, &l );
    if( ! ptr ) ok = FALSE;
    if( !ok || *ptr =='\0') ok = FALSE;

    /* If it's a fully qualified path, check that first */
    if( *ptr == '/' )
        {
        if( !ltx_access( ptr, R_OK | X_OK ) )
            {
            return TRUE;
            }
        }

    /* search for the file */
    if( ok )
        {
        char fileLocation[PATH_MAX]="";
	mtp_find_file(fileLocation,ptr,getenv ("PATH"));
	if (strlen(fileLocation))
	    return TRUE;
        /* if not found in any of $PATH directories - try $LTXHOME/com */
        if( *ptr != '/' )
            {
            sprintf(buf, "%s/%s", LTX_COM, ptr);
            if( !ltx_access( buf, R_OK | X_OK ) )
                {
                strncpy( local_copy, cmd, MAX_COMMAND_LEN );
                sprintf( cmd, "%s/%s", LTX_COM, local_copy);
                return TRUE;
                }
            }
        }
    if (compression) 
        {
        strcpy( gzip_command, "/bin/compress -c" );
        strcpy( gzipped_suffix, ".z" );
        pr_ta_init( prAll, "TA WARNING: compress program: %s cannot be found\n"
                    "    '/bin/compress -c' will be used to compress files. Suffix will be set to '.z'\n", ptr );
        }

    return FALSE;
    }


#if defined (EVTC)
extern void thread_log_event(const char *format, ...);  // in thread_logs.cxx
#endif

/*-h- static VOID pr_ta_init( WORD verbose_mode, TEXT *fmt, ... )
 *
 */
static VOID pr_ta_init(WORD verbose_mode, const char *fmt, ... )
    {
    TEXT buf[PATH_MAX+1] = "";
    va_list ap;

    va_start( ap, fmt );
    vsnprintf( buf, PATH_MAX, fmt, ap );
    va_end( ap );

    if( ta_init_verbose_mode != TA_INIT_MSG_SILENT )
        {
        if( (verbose_mode == prAll) ||
            ( verbose_mode == prVer && ta_init_verbose_mode == TA_INIT_MSG_VERBOSE ) )
            {
#if defined (EVTC)
	    // send to evtc log file.
	    thread_log_event(buf);
#else
	    PR( buf );
#endif
            }
        }
    }

/*-h- static TEXT *strtok_uppercase( TEXT *ptr, TEXT *tkn_str )
 * it gets the token and uppercases it.
 */
static TEXT *strtok_uppercase( TEXT *ptr, TEXT *tkn_str )
    {
    TEXT *p, *p_save;

    p_save = p = strtok_r( ptr, tkn_str, &lasts );
    if( p )
        {
        while( *p != '\0' )
            {
            *p = (char)toupper( *p );
            p++;
            }
        }
    return p_save;
    }

/*-h- static WORD tkn_get_word( TEXT *str, WORD min, WORD max, BOOL *ok )
 * It returns the number written in the string str.
 * *ok = FALSE is returned if any error or range <min, max> exceeded.
 */
static WORD tkn_get_word( TEXT *str, WORD min, WORD max, BOOL *ok )
    {
    LWORD lw;
    TEXT *endptr;

    /* convert string to unsigned lword */
    lw = strtoul( str, &endptr, 10 );
    if( *endptr == '\0' )
        {
        if( ( lw >= min ) && ( lw <= max ) )
            {
            *ok = TRUE;
            return (WORD)lw;
            }
        }
    *ok = FALSE;
    return 0;
    }
