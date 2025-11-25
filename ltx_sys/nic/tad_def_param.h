/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/*
 *  tad_def_param.h - Tester Archive - default parameters
 *
 *  Revision History:                                                   
 *
 *
 *  02-06-04    sherryl LTXun21176 added ARCHIVE_SEND_NOW_FILE
 *  99-11-05    yam     More information on the subject field of email
 *  98-12-21    ll      Added ARCHIVE_CPY_TMP_FILE
 *  98-07-21    ll      created
 */

#ifndef TAD_DEF_PARAM_H
#define TAD_DEF_PARAM_H

/* string lengths */
#define MAX_OPTIONS_LEN             1024
/* command needs to hold gpg path, gpg homedir and other gpg options */
#define MAX_COMMAND_LEN             PATH_MAX + PATH_MAX + MAX_OPTIONS_LEN
#define MAX_GZIP_SUFFIX             10
#define MAX_ENCRYPT_SUFFIX          10
#define MAX_ARCHIVE_DIR             PATH_MAX
#define MAX_TO_ADDR                 1024
#define MAX_ADDR                    256
#define MAX_CUSTOMER_SITE           256
#define MAX_SUBJECT                 256
#define MAX_TESTERNAME              256
#define MAX_DLOG_NAME               256
#define MAX_TESTER_SN               64
#define MAX_TESTER_AGE              32
#define MAX_TESTER_TA               3
#define SECONDS_A_DAY               86400                   /* ( 24 * 60 * 60 ) */
#define TIME_OF_DAY_SIZE            5                       /* the string 00:00 */

/* days of the week */
#define SUN                         0
#define MON                         1
#define TUE                         2
#define WED                         3
#define THU                         4
#define FRI                         5
#define SAT                         6

/* TA configuration file keywords */
#define ADD_FILE_PFX_KEYWORD        "ADDARCHIVEFILEPFX"
#define ARCHIVE_SIZE_KEYWORD        "ARCHIVESIZE"
#define CUSTOMER_KEYWORD            "CUSTOMER"
#define ENCRYPT_COMMAND_KEYWORD     "ENCRYPTCMD"
#define ENCRYPT_HOMEDIR_KEYWORD     "ENCRYPTHOMEDIR"
#define ENCRYPT_OPTIONS_KEYWORD     "ENCRYPTOPTIONS"
#define ENCRYPT_ENABLE_KEYWORD      "ENCRYPTING"
#define ENCRYPT_SUFFIX_KEYWORD      "ENCRYPTSUFFIX"
#define FREQUENCY_KEYWORD           "FREQUENCY"
#define FROM_ADDR_KEYWORD           "FROMADDR"
#define MAIL_SCRIPT_KEYWORD         "MAILSCRIPT"
#define MEASURE_TIMING_KEYWORD      "MEASURETIMING"
#define SEND_REPORT_DAY_OF_MONTH    "DAYOFMONTH"
#define SEND_REPORT_DAY_OF_WEEK     "DAYOFWEEK"
#define SEND_REPORT_INTERVAL        "INTERVAL"
#define SEND_REPORT_KEYWORD         "SENDREPORT"
#define SEND_REPORT_TIME_OF_DAY     "TIMEOFDAY"
#define SITE_KEYWORD                "SITE"
#define TESTER_AGE_KEYWORD          "TESTERAGE"
#define TESTER_ARCHIVE_DISABLE      "DISABLE"
#define TESTER_ARCHIVE_ENABLE       "ENABLE"
#define TESTER_ARCHIVE_KEYWORD      "TESTERARCHIVE"
#define TESTER_SN_KEYWORD           "TESTERSN"
#define TO_ADDR_KEYWORD             "TOADDR"
#define ZIP_COMMAND_KEYWORD         "COMPRESSCMD"
#define ZIP_SUFFIX_KEYWORD          "COMPRESSSUFFIX"

/* TA configuration default values */
#define ARCHIVE_CFG_FILE            "Archive.cfg"           /* <archive_dir>/Archive.cfg */
#define ARCHIVE_CHECKER_LIST        "all_diags"
#define ARCHIVE_CPY_TMP_FILE        ".cpy_tmp"              /* the temporary name of the file being copied into spool directory */
#define ARCHIVE_DATA_DIR            "ArchiveData"           /* directory to hold previous copies of data sent */
#define ARCHIVE_DATA_FILE           ".archive.dat"          /* <archive_dir>/.archive.dat */
#define ARCHIVE_DEFAULT_SHELL       "/bin/sh"
#define ARCHIVE_DEF_DOM             ( 1<<1 )                /* default day of month - 1st */
#define ARCHIVE_DEF_DOW             ( 1<<5 )                /* default day of week - Friday */
#define ARCHIVE_DEF_INTERVAL        1                       /* default interval */
#define ARCHIVE_DIR_NAME            "archive"               /* full name: /ltx/testers/<testername>/archive */

/* Comments about the gpg parametersx:
 * /ltx/com/gpg - Full path name as we ship the gpg command
 * --homedir needs to be set to location of public key
 * --armor causes file not only to be compressed and encrypted but also ASCII encoded
 * --recipient - whose public key we encrypt to
 * --no-secmem-warning prevents warning message that insecure memory, don't want
 *     to install gpg with set-uid root privileges
 * --yes says answer any questions with "yes", useful for the "file xxx.asc 
 *     exists, overwrite?" question
 * --quiet be more quiet, less information output
 * --encrypt - this is the actual command to cause the encryption
 */
#define ARCHIVE_ENCRYPT_COMMAND     "/ltx/com/gpg" /* encryption program */
#define ARCHIVE_ENCRYPT_HOMEDIR     "/ltx/sys/.gnupg"
#define ARCHIVE_ENCRYPT_OPTIONS     "--armor --recipient archive --no-secmem-warning --yes --quiet --encrypt" /* encryption options except for homedir*/
#define ARCHIVE_ENCRYPT_DIR         "/ltx/service"          /* location of encryption command, we want lots of control */
#define ARCHIVE_ENCRYPT_SUFFIX      ".asc"                  /* suffix to be added to encrypted files */
#define ARCHIVE_FAILED_DLOG_REPORT  "%s FAILED dlog report - tester: %s, date: %s"
#define ARCHIVE_FAIL_DLOG           ".FAIL"
#define ARCHIVE_GZIP_COMMAND        "gzip -c"               /* compressing program to be used - must write to the standard output */
#define ARCHIVE_GZIP_SUFFIX         ".gz"                   /* suffix to be added to compressed files */
#define ARCHIVE_HD1_SUBDIR          "h1"                    /* the name of the archive subdirectory for head 1 */
#define ARCHIVE_HD2_SUBDIR          "h2"                    /* the name of the archive subdir for the head 2 */
#define ARCHIVE_HISTORY_DIRNAME     "user_data"             /* full name: /ltx/testers/<testername>/user_data */
#define ARCHIVE_LOG_FILE            "tad.log"
#define ARCHIVE_MAILLOG_DIR         "user_data"
#define ARCHIVE_MAILLOG_NAME        ".maillog"
#define ARCHIVE_MAIL_SCRIPT         "Archive.mail"
#define ARCHIVE_MAX_INTERVAL        365
#define ARCHIVE_MAX_FREQ            3600                    /* max wake up once an hour */
#define ARCHIVE_MAX_SIZE            1024                    /* max 1024 MB/head */
#define ARCHIVE_MIME_FILE           ".archive.mime"
#define ARCHIVE_MIN_FREQ            1                       /* min wake up every second */
#define ARCHIVE_MIN_INTERVAL        1
#define ARCHIVE_MIN_SIZE            10                      /* min 100 MB/head */
#define ARCHIVE_NUM_DIGITS          3                       /* number of digits added to the archive file */
#define ARCHIVE_PASS_DLOG           ".PASS"
#define ARCHIVE_SCRIPTS_DIR         "ArchiveScripts"        /* directory that will hold the scripts to collect the system info */
#define ARCHIVE_SCRIPT_OUTPUT       "%s Script output - tester: %s, date: %s, file: %s" /* Subject for mailing script output */
#define ARCHIVE_SEND_DIR            "ArchiveSend"           /* directory to hold system information output to be emailed */
#define ARCHIVE_SEND_NOW_FILE       "send_now"              /* file that triggers tad to send data immediately */
#define ARCHIVE_SPOOL_DIR           ".spool"
#define ARCHIVE_SUBJECT_LOGS        "%s : %s : %s : %s : %s :%s"
#define ARCHIVE_TO_ADDR             "archive@ltxc.com" 
#define ARCHIVE_UPDATE_INTERVAL     60                      /* wake up every ... seconds */
#define BLOCK                       512                     /* the size of the block used in the file's st_block in struct stat */
#define BLOCKS_PER_MEGABYTE         ( MEGABYTE / BLOCK )    /* how many blocks gives full megabyte */
#define MAIL_TIME_ZERO              "Fri Oct  1 00:00:00 1999"
#define MEGABYTE                    1048576
#define TESTER_AGE_DEFAULT          ""
#define TESTER_SN_DEFAULT           ""
#define TESTER_UCSN_DEFAULT         ""
#define TESTER_UC_NAME_DEFAULT      ""
#define TESTER_TA_DEFAULT           "TA2"
#define TIME_OF_DAY_DEFAULT         "00:00"

#endif /* ifndef TAD_DEF_PARAM_H */


