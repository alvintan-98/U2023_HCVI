//////////////////////////////////////////////////////////////////////////////////
//		Copyright 1999, LTX Corporation, Westwood, MA
//
//	Author: Shah Alam
//	mtbf_log.hxx
//
//	This file contains routines needed to create entries in the
//	tester_log.h* and tester_log_detail.h* files, as specified in
//	the Robustness/MTBF Project. STS is declared as pointers,
//      reference causes problems with the xml parsers.
//
//	Following are detailed descriptions of the functions.
//
//   	1) VOID read_user_config (TEXT *tester_name, user_config_struct &config_struct,
//				  STS *sts, boolean force = FALSE)
//	--------------------------------------------------------------------------------
//		tester_name    - Name of the tester to lookup
//   		config_struct  - Receives data from the user_config file.  See below for
//                               the members of the structure that are returned.
//		sts            - Error reporting mechanism
//              force          - If TRUE, forces a reread of the user_config
//                               file even if it has already been read.

//
//		This function is used by log_event(), but can also be called independantly.
//  		Reads information from the user_config file and returns the values inside 
//              the config_struct. If user_config file cannot be read the following default
//              values are used:
//              head_count = 1.
//              tc_snum    = "".
//              split_head = NO.
//
//
//   	2) VOID log_event(TEXT *tester_name, TEXT *event, TEXT *type, TEXT *object_name,
//			 TEXT *path, STS *sts)
//      -------------------------------------------------------------------------------
//		tester_name - Name of the tester to generate log for
//		event	    - Name of  the event. The event can be, crash, hang, restart,
//			      load, unload, pass, fail
//		type        - Type of event. Type can be the signal names in case of
// 			      crash/hang events or source/object in case of load/unload events
//		object_name - Name of the object generating event or the program name if event
//                            is load/unload
//      	path        - Path associated with object_name. If event is crash/hang path
//			      can be ltx_path or the path name of the program if event
//			      is load/unload
//      	sts         - error reporting mechanism
//
//		This function is called by processes when they recieve a signal
//		that indicates a crash situation. The function logs an event to
//              the tester_log.h* file. The files are created if necessary.
//		
//    	3)  VOID log_event_detail(TEXT *tester_name, TEXT *executable,  TEXT *revision_name,
//				  TEXT *trace_back, TEXT *comment, STS *sts)
//      ------------------------------------------------------------------------------------
//		tester_name   - Name of the tester to generate log for
//		executable    - Name of the executable calling this function
//		revision_name - Revision name, usually passed in shortBuildInfo()
//              detail_str    - Detailed information to log.  If the detail_type
//                              is trace back and if NULL is passed, the
//                              function will generate the trace back itself.
//		comment       - Some comment, this can be some error messages 
//              sts           - error reporting mechanism
//              logname       - user name to log (default = current user)
//              detail_type   - type of log detail (default = trace back)
//		trace_func    - optional trace function used by evtc
//
//		This function is called by processes when they recieve a signal
//		that indicates a crash situation. The function logs a detail
//		event to the tester_log_detail.h* file. The files are created if 
//		necessary. The function also calculates the date, time, usage, location
//		informations and writes them to the log file.
//
//	Revision History:
//      01-08-03  yux        Added to test if it is a Fusion HF tester.
//      00-11-20  vas        Added hardware baseline and tester type
//      99-05-14  Shah Alam  Created.
//
/////////////////////////////////////////////////////////////////////////////////////
#ifndef mtbf_log_HXX
#define mtbf_log_HXX

#include "include/sts.hxx"
#include "util/ltx_trans_path.h"
#include <include/tc_bif_structs.h>
#include <evxa/EVX_Types.hxx>
#include <signal.h>

#define LOG_FILE_REV      	"1.1"
#define LOG_REV_SIZE      	3
#define TESTER_LOG_FILE   	"tester_log"
#define TESTER_LOG_DETAIL_FILE  "tester_log_detail"
#define LOG_DEFAULTS_FILE       ".utl_log_defaults"

// The MAX_SIZEs here match what the database side is set up to handle.
// The date is yyyy-mm-dd
#define LOG_DATE_MAX_SIZE    10  
// The time is hh:mm:ss
#define LOG_TIME_MAX_SIZE     8
#define LOG_EVENT_MAX_SIZE    7
#define LOG_TYPE_MAX_SIZE    11 
#define LOG_OBJECT_MAX_SIZE  35
#define LOG_PATH_MAX_SIZE   255
// The log line has spaces between the columns
#define LOG_TOTAL_SPACES      9
#define LOG_LINE_MAX_SIZE  LOG_DATE_MAX_SIZE + LOG_TIME_MAX_SIZE + LOG_EVENT_MAX_SIZE + LOG_TYPE_MAX_SIZE + LOG_OBJECT_MAX_SIZE + LOG_PATH_MAX_SIZE + LOG_TOTAL_SPACES

typedef enum {
    LOG_EVENT_TRACE_BACK,
    LOG_EVENT_TESTER_HEALTH
} LogEventType;

// This structure holds the data that is read from the user_config_file.
// If more data is needed then add to this struct.
// Please add new members to constructor and destructor in mtbf_log.cxx
//
// A note on tester type: the 'fusion_hf' member is added here, because the
// digital_crate member always has a valid digital option, even if the tester is
// not a Fusion HF. Actually because the default value for 'digital_crate' is
// VX250, this structure is not useful in telling if the tester is actually a HF
// one. So I added it. - yux 08/03/2001
struct user_config_struct{
  user_config_struct();
  ~user_config_struct();
  INT head_count;
  TEXT tc_snum[SERIAL_NO_LEN+1];
  BOOL split_memory;
  BOOL fusion_hf;  //test if it is a Fusion HF tester  
  EVX_DIGITAL_CRATE_TYPE digital_crate;
  EVX_TEST_HEAD_TYPE test_head;
  INT baseline;
  BOOL action_bus;
  BOOL dsp_receive;
  INT max_digital_pin;
  BOOL hss_present;
};
	
struct	SlotSnumStruct {
	COUNT	slot_num;
	WORD	prefix;
	WORD	part_num;
	WORD	variation;
	WORD	rev_level;
	LWORD	ser_num;
};

VOID read_user_config(const char *tester_name,
                      user_config_struct *&config_struct,
                      STS *sts,
                      boolean force = FALSE);

//	to retrieve the slot and serial number of a given board in a given crate
//	from the user_config file
//
VOID read_user_config(const char	*tester_name,
                      const char	*board_name,
                      int			crate_num,
                      int			&numSlots,
					  SlotSnumStruct slot_snum[],
                      STS	*sts);

VOID log_event(const TEXT *tester_name,const TEXT *event,const TEXT *type,const TEXT *object_name,
               const TEXT *path, STS *sts, int active_head = 1);

VOID log_event_array(TEXT *tester_name, INT num_events, 
                     TEXT event_array[][LOG_EVENT_MAX_SIZE+1], 
                     TEXT type_array[][LOG_TYPE_MAX_SIZE+1], 
                     TEXT object_name_array[][LOG_OBJECT_MAX_SIZE+1], 
                     TEXT path_array[][LOG_PATH_MAX_SIZE+1], 
                     STS *sts, int active_head = 1);

VOID log_event_detail(const char *tester_name, const char *executable,
                      const TEXT *revision_name, const TEXT *trace_back,
                      const TEXT *comment, STS *sts, const TEXT *logname = NULL,
                      LogEventType detail_type = LOG_EVENT_TRACE_BACK,
                      int (*trace_func)(const char * cmd) = NULL);
FILE* openLog(char *logFileName);
VOID  backupFile(char *logFileName);

// evxGetTesterType returns either the tester type or the tester directory
// where enVision executives reside depending on the switch getTesterDir:
// if getTesterDir == true : the function returns the tester directory
// if getTesterDir == false : the function returns the tester type
// The default value for getTesterDir is "true"
// Note: possible values for boolean data type: TRUE/FALSE
const char *evxGetTesterType(const char *testerName, boolean getTesterDir = TRUE);

// This should be a portable replacement for Solaris sig2str() that works on
// most platforms.  It returns the full "SIGNAME", so calling routines don't
// have to fuss to add the "SIG".  The "NAME" part was intended to match as
// closely as possible what sig2str() returned.  It was done as a large switch
// statement as opposed to an array lookup because signal names may map to
// different numbers on different platforms.
inline const char* evx_signal_name (int sig)
{
    static char static_buff[40];

    switch (sig)
    {
        case 0:          return "EXIT";
        case SIGHUP:     return "SIGHUP";
        case SIGINT:     return "SIGINT";
        case SIGQUIT:    return "SIGQUIT";
        case SIGILL:     return "SIGILL";
        case SIGTRAP:    return "SIGTRAP";
        case SIGABRT:    return "SIGABRT";
        case SIGFPE:     return "SIGFPE";
        case SIGKILL:    return "SIGKILL";
        case SIGBUS:     return "SIGBUS";
        case SIGSEGV:    return "SIGSEGV";
        case SIGSYS:     return "SIGSYS";
        case SIGPIPE:    return "SIGPIPE";
        case SIGALRM:    return "SIGALRM";
        case SIGTERM:    return "SIGTERM";
        case SIGUSR1:    return "SIGUSR1";
        case SIGUSR2:    return "SIGUSR2";
        case SIGCLD:     return "SIGCLD";
        case SIGPWR:     return "SIGPWR";
        case SIGWINCH:   return "SIGWINCH";
        case SIGURG:     return "SIGURG";
        case SIGPOLL:    return "SIGPOLL";
        case SIGSTOP:    return "SIGSTOP";
        case SIGTSTP:    return "SIGTSTP";
        case SIGCONT:    return "SIGCONT";
        case SIGTTIN:    return "SIGTTIN";
        case SIGTTOU:    return "SIGTTOU";
        case SIGVTALRM:  return "SIGVTALRM";
        case SIGPROF:    return "SIGPROF";
        case SIGXCPU:    return "SIGXCPU";
        case SIGXFSZ:    return "SIGXFSZ";
#ifdef sun
        case SIGEMT:     return "SIGEMT";
        case SIGWAITING: return "SIGWAITING";
        case SIGLWP:     return "SIGLWP";
        case SIGFREEZE:  return "SIGFREEZE";
        case SIGTHAW:    return "SIGTHAW";
        case SIGCANCEL:  return "SIGCANCEL";
        case SIGLOST:    return "SIGLOST";
#endif
#ifdef linux
        case SIGSTKFLT:  return "SIGSTKFLT";
#endif
        default:
        {
            // SIGRTMIN and SIGRTMAX can map to functions,
            // so they can't appear in case statements.
            int rt_min = SIGRTMIN;
            int rt_max = SIGRTMAX;
            int rt_mid = (rt_min + rt_max) / 2;

            if (sig == rt_min)
                return "SIGRTMIN";
            else if (sig > rt_min && sig <= rt_mid)
            {
                sprintf (static_buff, "SIGRTMIN+%d", sig - rt_min);
                return static_buff;
            }
            else if (sig > rt_mid && sig < rt_max)
            {
                sprintf (static_buff, "SIGRTMAX-%d", rt_max - sig);
                return static_buff;
            }
            else if (sig == rt_max)
                return "SIGRTMAX";
        }
    }

    sprintf (static_buff, "SIG%d", sig);
    return static_buff;
}

/* Error codes for mtp_get_unique_crate_serial_number */
#define UCSN_OK                  0
#define UCSN_NO_HEADER_LINE      1
#define UCSN_NO_CRATE_LINE       2
#define UCSN_TRUNCATED           3
#define UCSN_CANT_ACCESS_IU_FILE 4
#define UCSN_SN_ALL_ZEROS        5
#define UCSN_CANT_ACCESS_TBUS    6    

/* Amount for space to allocate for the serial number & crate name text string */
#define UCSN_LENGTH            128
#define UC_NAME_LENGTH         512

WORD mtp_get_unique_crate_serial_number(TEXT *serial_number);
WORD mtp_get_tester_sn(TEXT *tester_sn, TEXT *crate_name, TEXT* tester_dir);
VOID mtp_write_tester_sn(const char *tester_sn, TEXT *crate_name, TEXT* tester_dir);
VOID mtp_delete_tester_archive_files( TEXT* tester_dir );
VOID mtp_delete_file(TEXT *fullpath_file);
VOID mtp_delete_file_with_wildcard(TEXT *fullpath_file);

#endif // mtbf_log_HXX

