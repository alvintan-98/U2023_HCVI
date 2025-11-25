/*
 * tester_access.h - include file, defining routines used to control the tester
 *              and query status.
 *
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *   OS        date      
 *  rev.   (yy-mm-dd)   engineer    comments
 *  11      02-04-25    ming        ALIGNMENT project: Removed MODEV related stuff.
 *  5.5     97-03-19    sherryl     SPR 9825 - added ta_set_timeout()
 *                                      ta_format_status() and 
 *                                      TA_CONNECTION_TIMEDOUT error code
 *  5.5     97-02-19    sherryl     SPR 9689 - removed ta_idlist_printer_abort()
 *  5.4     96-04-02    sherryl     Created.
 */

#ifndef TESTER_ACCESS_H
#define TESTER_ACCESS_H  

#include "ltx_lib.h"



/* Type for the tester identifier, returned by ta_connect() and used by most funcitons.
 * Do not reference members of the structures directly. Always use the functions:
 *        ta_get_head(), ta_get_name() and ta_get_socket()
 */
typedef struct struct_TESTER_ID {
    void    *id; 
    char    *tester_name;
    int     head;
    int     need_load_reply;   
    int     need_restart_reply;
    int     need_start_reply;
    int     need_unload_reply;
    } *TESTER_ID; 

/* Error codes and messages */

/* The following is the declaration for the error message status buffer.
 * The buffer itself is defined (allocated storage) in the tester access routine
 * library.  You should not have a variable "ta_sts_buf" in your program.
 * See the section of the Tester Access Routine document "Error Handling"
 * for additional information.
 */
extern char    ta_sts_buf[];

/* The following is the declaration for the warning message buffer.
 * Warnings indicate that the requested action took place, but was in some
 * way modified by the tester access library before it was executed.  Examples
 * of this are truncation of the length of strings, sets or lists when calling
 * ta_set_modevar() and ta_set_modevar_*().  If the caller desires to print the 
 * warning, the contents of this buffer, ta_warn_buf, should be printed.
 */
extern char    ta_warn_buf[];

/* The value TA_BAD_STATUS indicates that an error occurred in the tester
 * that does not have a defined code below.  In this case the global variable
 * ltx_errno is set to the value of the internal LTX code. 
 * ltx_errno may also be useful when TA_UNEXP_ERR is returned.
 * Use ta_ltx_strerror() to get the text string associated with the error number.
 */
extern unsigned int ltx_errno;

/* Begin error code defines */
#define TA_OK                  0  /* status ok                                       */
#define TA_BAD_FILTER          1  /* bad value in filter, see ta_sts_buf for details */
#define TA_BAD_FLAG_BIT        2  /* bit(s) in flag set that function does not allow */
#define TA_BAD_INDEX           3  /* array index out of bounds during program run    */
#define TA_BAD_REPLY           4  /* unknown response from the tester                */
#define TA_BAD_STATUS          5  /* bad status returned from tester, see ltx_errno  */
#define TA_BUILD_VERSION_ERR   6  /* could not run /ltx/service/build_version        */
#define TA_CANNOT_SET_ARRAY    7  /* unable to set a mode variable that is an array  */
#define TA_CONNECT_NOT_ALLOW   8  /* connection not allowed due to version mismatch  */
#define TA_CONNECTION_RESET    9  /* connection to nicif has been lost(reset by peer)*/
#define TA_DEBUG_SESSION      10  /* command cant execute, debug session in progress */
#define TA_DEST_ERROR         11  /* parameter must be IO, DISK_FILE or PRINTER      */
#define TA_FILE_NOT_OPEN      12  /* tester cannot open file for load                */
#define TA_ILLEGAL_HEAD       13  /* illegal head number found                       */
#define TA_ILLEGAL_VAL        14  /* illegal value found while parsing               */
#define TA_INTERNAL_ERROR     15  /* error internal to library, see ta_sts_buf       */
#define TA_INVALID_MV_DATA    16  /* There is no valid data with the mode var pointer*/
#define TA_INVALID_PRINTER    17  /* printer not in /ltx/printers, or can't be read  */
#define TA_LOAD_IN_PROGRESS   18  /* program load in progress                        */
#define TA_LOT_TYPE_ERROR     19  /* parameter must be LOT or SUBLOT                 */
#define TA_MODEVAR_NO_EXIST   20  /* requested mode var does not exist               */
#define TA_MULT_PROGS         21  /* multiple programs loaded in tester              */
#define TA_MV_TYPE_MISMATCH   22  /* type mismatch when trying to set mode variable  */
#define TA_NAME_TOO_LONG      23  /* given name exceeds allowed length               */
#define TA_NEED_STRUCTURE     24  /* need to supply the proper structure             */
#define TA_NOT_EXIST          25  /* the given tester does not exist                 */
#define TA_NO_DEFAULT_PRINTER 26  /* there is no default printer link in the system  */
#define TA_NO_FILE_NAME       27  /* no file name was specified                      */
#define TA_NO_ID              28  /* a TESTER_ID of 0 was passed                     */
#define TA_NO_MODEVARS        29  /* no mode variables available                     */
#define TA_NO_MODEVAR_NAME    30  /* no mode var name given in request               */
#define TA_NO_MV_VALUE        31  /* value to set mode variable missing              */
#define TA_NO_NICIF           32  /* the nicif is not running                        */
#define TA_NO_PRINTER_NAME    33  /* printer name not specified                      */
#define TA_NO_PROG            34  /* no program name given for load                  */
#define TA_NO_PROGRAM_LOADED  35  /* no test program is loaded                       */
#define TA_NULL_MV_PTR        36  /* NULL passed where MODEVAR pointer needed        */
#define TA_ON_OFF_ERR         37  /* parameter must be one of ON or OFF              */
#define TA_OUT_OF_MEMORY      38  /* the process has run out of memory               */
#define TA_PAGE_FMT_ERR       39  /* must be one of PART_PER_PAGE or CONTINUOUS      */
#define TA_PARSE_ERROR        40  /* error occured while parsing text                */
#define TA_PROGRAM_FAULTED    41  /* running program executed on_fault               */
#define TA_PROGRAM_HALTED     42  /* running program executed on_halt                */
#define TA_PROGRAM_LOADED     43  /* a test program is already loaded                */
#define TA_PROGRAM_RUNNING    44  /* program run in progress                         */
#define TA_REPORT_TYPE_ERR    45  /* parameter must be FINAL or PARTIAL              */
#define TA_SET_MV_ARRAY_LEN   46  /* num_bytes given does not match bytes in array   */
#define TA_SET_SIGHANDLER_ERR 47  /* error trying to set SIGPIPE signal handler      */
#define TA_SOCKET_ERROR       48  /* problem communicating over tester socket        */
#define TA_STRING_LEN_ERROR   49  /* string is too long                              */
#define TA_TC_BOOTING         50  /* TC is currently booting                         */
#define TA_TC_BUSY            51  /* TC is currently busy                            */
#define TA_TC_DOWN            52  /* TC is currently down                            */
#define TA_TC_LOADING         53  /* TC is currently loading the OS                  */
#define TA_UNEXPECTED_MSG     54  /* an unexpected message was received from tester  */
#define TA_UNEXP_ERR          55  /* error not in other category, see ta_sts_buf     */
#define TA_UNIX_ERR           56  /* unix error, take error code from errno          */
#define TA_UNKNOWN_COMMAND    57  /* NIC does not recognize the given command        */
#define TA_UNKNOWN_MV_TYPE    58  /* unknown data type for mode variable             */
#define TA_UNLOAD_IN_PROGRESS 59  /* program unload in progress                      */
#define TA_VERSION_MISMATCH   60  /* version of TA library incompatible with NIC OS  */
#define TA_CONNECTION_TIMEDOUT 61 /* connection to tester timed out                  */
/* End error code defines */

/* Define the asynchronous tester events that a program may want to handle.
 * Note that these are currently the only events expected.
 */
#define TA_RUN_START          0x9303 /* Tester has begun running a procedure            */
#define TA_RUN_DONE           0x9305 /* Tester has finished running a procedure         */
#define TA_LOAD_REPLY         0x0c06 /* Tester reply to running on_load                 */
#define TA_UNLOAD_REPLY       0x0c08 /* Tester reply to running on_unload               */
#define TA_START_REPLY        0x0c0c /* Tester reply to running on_start/on_restart     */
#define TA_RESTART_REPLY      0x0c0e /* Tester reply to running on_start/on_restart     */
#define TA_LOST_CONNECTION    0x0444 /* Connection to the tester has been reset by peer */

/* Define the tester statuses associated with the TA_RUN_START and TA_RUN_DONE
 * events.
 */
#define TA_ASYNC_FAULT    0x7f0a0001 /* Proc run interrupted: Tester has run on_fault   */
#define TA_ASYNC_HALT     0x7f0a0002 /* Proc run interrupted: Tester has run on_halt    */

/* Define the values that can be OR'd together for the TA_FLAG parameter.
 */
#define TA_DEFAULT_FLAG         0x0000 /* Default flag with no bits set.                */
#define TA_NO_WAIT              0x0001 /* Function returns without waiting for reply    */
#define TA_FORCE_COMMAND        0x0002 /* Causes command to be forced when debug session*/
#define TA_SHOW_ARRAYS          0x0004 /* ta_format_modevar: formats each array member  */
#define TA_CEX_STYLE            0x0008 /* ta_format_modevar: formats output in cex style*/
#define TA_GET_BUILD_NUMBER     0x0010 /* ta_build_version: gets build number as well   */

/* Define flags to be used exclusively with ta_set_debug_output() to turn on
 * informational messages for debugging purposes.
 */
#define TA_DBG_INFO_NONE          0x0000 /* No debug information will be output         */
#define TA_DBG_INFO_CONNECT_ALLOW 0x0001 /* Gives details of request to allow connection*/
#define TA_DBG_INFO_TESTER_EVENTS 0x0002 /* Details of incoming tester events printed   */
#define TA_DBG_INFO_CONVERT_STS   0x0004 /* Details of STS to status conversion         */
#define TA_DBG_INFO_IPC_MSGS      0x0010 /* incoming and outgoing IPC msgs printed      */
#define TA_DBG_INFO_ALL           0x0017 /* All available debug info will be output     */

/* Define the type for the flag parameter.
 */
typedef unsigned int TA_FLAG;

/* Constant to be used with ta_printer() to set the current printer to be the
 * same as the the default site printer.
 */
#define DEFAULT_SITE_PRINTER "default_site_printer"

enum _DEST_TYPE
    {
    IO,
    DISK_FILE,  /* //s need to change document! */
    PRINTER
    };
typedef enum _DEST_TYPE DEST_TYPE;

/* path name types for use with ta_translate_path() */
enum _PATHNAME_TYPE
    {
    CANONICAL,
    LOCAL,
    NODE_RELATIVE
    };
typedef enum _PATHNAME_TYPE PATHNAME_TYPE;

/* Structure to hold command file names for use with ta_status_cmdf() */
#define MAX_CMDF_LEN 256
typedef struct struct_CMDF_STATUS {
    char sys_pwr_up[MAX_CMDF_LEN];
    char sys_reboot[MAX_CMDF_LEN];
    char user_pwr_up[MAX_CMDF_LEN];
    char user_reboot[MAX_CMDF_LEN];
    } CMDF_STATUS;

/* Structure used to query debug state of the TC. Note that we allocate an extra
 * element so we can access the array by the head number 1..n, instead of 0..(n-1).
 * Element [0] of the arrays is unused.  Used with ta_status_debug().
 */
#define MAX_HEADS 2
/* MAX_PATH_LEN is defined in ltx_lib.h */
typedef struct struct_DEBUG_STATUS {
    int             debug_session;
    char            debug_tp[MAX_PATH_LEN];
    unsigned short  debug_id;
    } DEBUG_STATUS;

/* Structure to hold status of tester for use with ta_status_tc() */
typedef struct struct_TC_STATUS {
    signed int    power;
    signed int    os;
    signed int    running;
    signed int    debugging;
    signed int    locked;
    signed int    enable_timeouts;
    short   tc_timeout;
    short   dbus_timeout;    
    } TC_STATUS;

/* Structure to hold tester printer status, for use with ta_status_printer() */
#define MAX_PRINTER_LEN 255
typedef struct struct_PRINTER_STATUS {
    char tester[MAX_PRINTER_LEN+1];
    char site[MAX_PRINTER_LEN+1];
    } PRINTER_STATUS;

/* Typedef for event handler function signature */
typedef void (*EVENT_HANDLER_FUNCTION) (TESTER_ID tid, unsigned short event, unsigned int tester_status, void *data);

/**************************/
/* Tester Access routines */
/**************************/
  
extern  int         ta_get_head             (TESTER_ID tid);
extern  const char *ta_get_name             (TESTER_ID tid);
extern  int         ta_get_socket           (TESTER_ID tid);
extern  void        ta_next_event           (TESTER_ID tid, TA_FLAG flag, LTX_STAT *status);
extern  void        ta_send_cmd             (TESTER_ID tid, unsigned short dest, unsigned short cmd, 
                                             unsigned int cmdsts, void *data, int datalen, 
                                             int verbose, TA_FLAG flag, LTX_STAT *status);



#endif
