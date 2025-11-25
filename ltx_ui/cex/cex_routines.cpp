/* cex_routines.cxx  -   source for LTX Command Executor program command
 * routines
 *
 *              Copyright @ 1990,1991 LTX Corporation
 *              All rights reserved.
 */
/*  Revision History
 *  mm-dd-yy    name    description
 *  ~~~~~~~~    ~~~~~~~ ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 *  02-12-08    tuan    118689: Add cex support to get active eim's objects and
 * their methods 10-02-07    shirley 113793: cex command to either set/get Lot
 * information 06-12-07    shirley 109732: cex command to execute specific flow
 *  02-04-25    ming    ALIGNMENT project: Removed MODEV related stuff.
 *  01-10-04    pal     SPR LTXun17692: Fixed the save command to use the
 * program path. 01-07-23    vodov   SPR 17535: Add On/Off options for Final
 * Clear in do_evx_summary 01-07-09    vodov   fix unknown error code that shows
 * up in no-wait mode 01-05-16    vodov   SPR 12196: Re-designed CEX looping to
 * get rid of sleeps 01-04-09    pal     SPR 16194: Overlay now will prepend a
 * path name for the current working directory it no path is included. 01-01-03
 * yam     Added partial_powerup 00-11-30    ming    LTXun14518:
 * do_output_to_file() changed to check write permission of the file. 00-10-18
 * bji     Added dlog_to_file and dlog_to_printer commands 00-06-21    vas Added
 * initialization of local variables in do_reset_tester() & do_clear_memories()
 *  99-03-25    alam    Resetting the filters when turned dlog/dlist on/off
 *  98-07-30    alam    Fixed problem with -s in  do_nic_build_version() 
 *  98-07-15    pal     Added all new commands for r10 CEX.
 *  98-03-11    pal     Started porting to the new EVXA lib.
 *  97-03-25    sherryl SPR 9825 - Added the timeout command. Took formatting of
 *                          TC_STATUS out into tester_access.h.
 *  97-02-25    sherryl SPR 9689 - removed -abort from documentation for
 * idlist_printer and now call ta_idlist_printer(OFF) if -abort encountered
 *  97-01-29    sherryl Added Env.exit_status handling to cause CEX to exit with
 *                          TA_BAD_STATUS or TA_UNEXP_ERR unless Env.exit_status
 * == YES. In that case it exits with the actual ltx_errno. 97-01-09    tomb
 * Resolve compilation messages reported by insight of insure++ 3.0 (SPR 9714).
 *  96-11-11    sherryl SPR 4422 - Additional changes for tester access
 * conversion. 96-05-02    bnk     Added do_pif_reinit cex routine.  Also added
 * pif to do_debugging_info and send_nic_proc_cmd. 96-04-16    inna    SPR 8660:
 * fixed compiler's warning messages. 96-04-09    sherryl SPR 4422 - converted
 * to use tester_access library 96-02-07    sherryl SPR 7612 - changed printing
 * of lists and sets to format to current window size (instead of always writing
 * to a small buffer and crashing on large lists and sets) SPR 8157 - fixed
 * do_modevars() not to print all variables when -f is encountered and a name is
 * given Fixed bug when setmv string[256] and new string was >256 chars, was
 * setting to null string, now sets to first 255 chars. 95-11-09    sherryl SPR
 * 6988 - purify CEX: in set_tcif_file() and do_summary() now initialize all
 * buffers that will be written to contain zeros 95-08-02    sherryl SPR 1324 -
 * better error message if default_printer missing and don't try to print
 *  95-07-18    sherryl SPR 6589 - in verify_type make sure byte representing
 * max string size have a value of 0xff (255) or less 95-04-18    sherryl Fix
 * cexerr to change message only when really a timeout. 95-04-11    sherryl
 * Convert to use new functions in util/paths.c to get global pathnames. Removed
 * abs_pathname() 95-04-03    sherryl Fix cexerr to print out full error message
 * if not timeout. 95-03-30    jfs     Added new timeout option to do_help usage
 * output. Also changed all calls to 'msg.read_msg' to pass cexsts along as the
 * STS& parameter so that timeouts talking to the tester do not cause core
 * dumps. The error message is still somewhat messy, though. 06-Mar-95   sherryl
 * Reduced halt msg in do_start()do_restart(). Changed do_filter() to accept
 * anything, not just TKN_STRING Took out tabs in do_modevars() and
 * do_freemem(). 30-Dec-94   sherryl Changed help printing to print either short
 * or full help, not both. 14-Sep-94   sherryl Converted to new style of
 * printing copyright information. 31-aug-94   sherryl Made "rtn" defined here
 * instead of in cex_routines.hxx. 29-aug-94   sherryl SPR5808 - fixed logic of
 * do/while in do_modevars 12-Apr-94   sherryl Took out aes.h. 21-feb-94 sherryl
 * Added ALIGN_WORD to structures so will compile packed correctly on SUN. Also
 * added name to fltreq structure so can see them in GDB! 10-Feb-94   judd Took
 * out superfluous ","s on printfs; added include <errno.h>; tkn_set_delims
 * takes LCOUNT 2nd parm, not address. 04-feb-94   sherryl Took out include of
 * sysent.h when went from sys5 back to bsd on the apollo 24-jan-94   sherryl
 * Slight modifications so will compile on both APOLLO and HP 31-dec-93 sherryl
 * SPR4877 - changed comment character from # to --. 27-dec-93   sherryl merged
 * in changes needed to run on HP: 1) freeing space in do_setmv 2) allocating
 * modevar_words+1 in handle_modevar_list 3) flushing output buffers in do_cmdf
 *  07-oct-93   sherryl In do_load made error message better.
 *  27-sep-93   sherryl Took out -nowait and aliases in documentation.
 *  20-sep-93   sherryl Changed cmdf not to exit on error and to take quit or
 * exit. 15-sep-93   sherryl Changed do_filter to give error if -skip < 1.
 *  12-sep-93   sherryl Took out references to aliases in help messages.  Fixed
 * some wrong switches. 22-may-93   sherryl Massive rewrite of the entire file.
 * The functionality remains pretty much the same, but logic is totally
 * different. One aspect that changed radically is the parsing.  Home- grown
 * parsing was removed and the standard LTX tokenizing package was substitute.
 *                      Error messaging was enhanced.
 *                      Added minibug functionality.
 *                      Added conditional compilation directives for apollo.
 *                      Redid logic so that most routines that send commands to
 *                          the TC or NIC processes call central routines
 * execute_cmd and send_nic_proc_cmd. 16-Nov-92   sherryl SPR3510 - Changed
 * get_int/dbl_list to handle negative numbers. 11-04-92    jfs     Fixed
 * handling of set-type mode variables per spr 3433 17-Jul-92   sherryl SPR2891
 * - In do_filter - changed -af to set DQF_ALARM_OR_FAIL. In
 * print_filter_settings handle that too. 06-Jul-92   sherryl In ltx2_str_str
 * cast size to BYTE. 04-Mar-92   sherryl Added check_legal_printer and now
 * check for all printer choices. Changed do_load to create an absolute pathname
 * of <cwd>/file when a relative pathname is given for the file. 09-Dec-91
 * sherryl changed behavior in do_filter so that -alarm/-fail switches do not
 * reset the other setting if it has already been set to -no... or -or...
 *  02-Dec-91   sherryl SPR1726 - added:  iflt -skip N , did not remove iflt
 * -dnum skip N
 *                          '-dnum skip N' should be undocumented at the next
 * release. 22-Nov-91   sherryl Added do_dlog_filter and changed do_dlist_filter
 * to call do_filter 10-03-91    jfs     Added -to [printer/file] to do_summary
 * () [spr 1584] 08-13-91    jfs     Implemented do_printer (). 07-31-91    jfs
 * Updated and corrected do_dlist_filter (). 07-25-91    jfs     Modified output
 * of messages controlled by Env.msgs. 07-24-91    jfs     Modified status
 * report output per MRL/EDP suggestions 05-28-91    jfs     Modified cex to
 * handle force bit in freemem command 05-23-91    jfs     Modified freemem to
 * handle new structure from tc 04-15-91    jfs     Modified do_status to handle
 * new automode flag on tc status structure. 01-21-91    jfs     Finished coding
 * do_set_mv, do_dlist_filter for compatibility with the standalone dlist
 * program. 01-09-91    jfs     Modified to compile under C++; 12-18-90    jfs
 * Original Coding
 */
#include <errno.h>
#include <exception>
#include <fcntl.h>
#include <pwd.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/errno.h>
#include <sys/param.h>
#include <sys/types.h>
#include <unistd.h>

// #include "mtplib/EVResourceEVFlow.hxx"
// #include "mtplib/mtbf_log.hxx"
// #include "mtplib/system_reset_flags.h"

#include "include/build_version.h"
#include "include/cex.hxx"
#include "include/cex_routines.hxx"
#include "include/cex_sts.h"
// #include "include/cmd_text.h"
//#include "include/ipc.hxx"
#include "include/ltx_names.h"
#include "include/paths.h"
//#include "include/status_msg.h"
//#include "include/status_text.h"
#include "include/strlib.h"
#include "include/tcif_cmds.h"
#include "include/tkn.h"
//#include "include/tmid.h" // for tmname_to_tmid in collect_data()

// NOTE: following two needed for define of TC_DEBUG_END
#include "pthread.h"
#include "stdlib.h"
#include "unistd.h"

//#include "include/mem_strm.hxx"
#include "include/proc_num.h"

// So we can use the EVXA Lib

// Needed to use Hstring

// Partial Powerup
#include "include/pwrup_types.h"

#include <set>

// class CexStateNotification;
// extern CexStateNotification* stateNotify;

#include "StateCallback.h"
#include "comm_utils/FileUtil.h"
#include "comm_utils/TesterHost.h"
#include "uxi/UxiManager.h"
#include <iostream>
#include <sstream>
extern LTXC::Uxi::UxiManager *uxiManager;
extern std::shared_ptr<StateCallbackImpl> stateCallback;
using namespace std;
using namespace LTXC::Uxi;

#define DEPRECATED_IN_UXI true

/* prototype for private routines
 */
#if !DEPRECATED_IN_UXI
VOID        collect_data(TEXT* data_file, MEM_STRM& mem_buf);
VOID        send_cmd_bool_data(const char* swtch, WORD cmd, WORD dest, BOOL mode);
#endif
VOID        set_tcif_file(WORD cmd);
VOID        badopt(TEXT* badoption);
VOID        give_full_help(const char* command);
VOID        start_program(bool wait);
VOID        unixerr(int errornum, const char* fmt, ...);
VOID        do_status();
VOID        set_summary_option(LTXC::Uxi::SummaryType summaryType,
                                   const char*      option_name);
VOID        print_summary_status();
VOID do_get_session_owner();
VOID do_get_tester_type();
VOID do_unload();
VOID do_stop_session();
VOID do_set_lot_retest();
VOID do_get_lot_retest();
VOID        do_get_object_list(ObjectType objectType);
bool        addStream(const char* streamName, vector<StreamType>& streams);
void delStream(vector<StreamType>& streams, const StreamType delStream);
int findDlogMatchOrAvlIndex(const char* method); // 1st Matching (priority) or 1st available (ie no method)
int findIndexMatchingDlog(const char* method);


// Flags
// typedef unsigned int FLAG;
// #define DEFAULT_FLAG 0x0000 /* Default flag with no bits set. */
// #define PROGRAM_FAULTED 41 /* running program executed on_fault      */
// #define PROGRAM_HALTED 42 /* running program executed on_halt       */
// #define FORCE_COMMAND 0x0002 /* Causes command to be forced when debug session*/
// #define WAIT_FLAG 0x0004
// #define NO_WAIT_FLAG 0x0008

#define MAX_CLIENT_NAME 511

// Global variable to hold the name of the current routine, for use with
// cexerr()
TEXT rtn[128];

// Global environment and messaging variables declared in main program.
extern         CEX_ENV     Env;                                   
//extern LTX_STAT status;

/*  Global status object which posts no warning, but saves the error code
 */
STS cexsts(STS_MSG, (STS_RTN)cexerr);

// Global current command file, see do_cmdf() routine for more information.
FILE* current_cmdf = NULL;

// skip pattern load flag
BOOL skip_pattern_load = NO;

// global environment variable for longjmp
jmp_buf     environment;

// global variable to indicated to cexerr whether to longjmp back to cmdf
BOOL longjmp_to_cmdf = NO;

// SPR LTXun 12196
// global looping variables

static int loop_counter = 0;
static int loops = 0;
static LWORD interval = 0;

BOOL tp_looping = false;

// end SPR LTXun12196

/*-h-  VOID disconnect_and_exit (LWORD code)
 *
 *      code - exit value
 *
 *  Disconnects from the tester to free all structures, then exits with
 *  supplied code.
 */
VOID disconnect_and_exit(int code)
    {
    // delete testHeadConnection;
    // delete programControl;
    //    delete stateNotify;
    exit(code);
    }

/*-h- VOID cexerr (LWORD code, const cahr *fmt, ... )
 *
 *      LWORD code  - error number, this will be the exit status
 *      const char *fmt   - variable number of arguments that is the formatting
 *                    directives for the error message and any parameters
 *
 *    cexerr is the action routine specified for the common status object
 *    used almost everywhere in CEX.
 *    The code passed in is the exit code so that exit status can be queried
 *    externally.  Of course the status code seen by the Unix shell is the last
 *    two bytes of the code only as is the Unix standard.
 */
VOID cexerr(LWORD code, const char* fmt, ...)
    {
    va_list arg_ptr;

    // We want to catch the timeout error from IPC to pretty it up.
    // We search for "timeout" in the format argument, and if it is
    // found, we simply substitute our text for fmt.
    // We need to search for SOCK_IPC as well since doing "status -t" gives the
    // ambiguous option error including the word timeout.

    if (strstr(fmt, "timeout") && strstr(fmt, "SOCK_IPC"))
    {
        fprintf(stderr,
                "CEX Error: %s: Tester failed to respond after %d seconds.\n", rtn,
                Env.timeout);
    }
    else
    {
        va_start(arg_ptr, fmt);
        fprintf(stderr, "CEX Error: %s: ", rtn);
        vfprintf(stderr, fmt, arg_ptr);
        va_end(arg_ptr);

        // If the fmt doesn't end with a new line add it
        if (fmt[strlen(fmt) - 1] != '\n')
            fprintf(stderr, "\n");

        // If we got here and are only checking syntax print out the BAD message.
        if (Env.syntax_check)
            fprintf(stderr, "CEX syntax: %s: BAD\n", rtn);
    }

    if (longjmp_to_cmdf)
        longjmp(environment, 1);
    else
    {
        // if ((code == EVXA::BAD_STATUS) && Env.exit_status)
        //     // disconnect_and_exit ((int)programControl->getStatus());
        //     disconnect_and_exit((int)programControl->returnExitCode(YES));
        // else
            disconnect_and_exit((int)code);
        }
    }

/*-h-  VOID unixerr ( int errornum, const char *fmt, ... )
 *
 *      int errornum    - Unix error number, this is usually the value of errno
 *      const char *fmt       - variable number of arguments that is the
 * formatting directives for the error message and any parameters
 *
 *  Takes the error message format and arguments passed in and creates an
 *  error message string to pass to cexerr. If the errornum is a valid Unix
 *  error the Unix error message is also passed to cexerr.
 *  In any case the errornum is passed as the error number to cexerr.
 *  cexerr never returns.
 */
VOID unixerr(int errornum, const char* fmt, ...)
{
    TEXT usermsg[MAXLINELEN];        
    va_list arg_ptr;
    va_start(arg_ptr, fmt);
    vsprintf(usermsg, fmt, arg_ptr);
    va_end(arg_ptr);

    // have cexerr do the remaining work
    char* unixmsg = NULL;
    char szError[1024];
    if ((unixmsg = strerror_r(errornum, szError, 1024)))	
        cexerr(errornum, "%s: %s", usermsg, unixmsg);
    else
        cexerr(errornum, "%s", usermsg);
}

#if !DEPRECATED_IN_UXI
/*-h- VOID check_status (int status_arg, TEXT *fmt, ... )
 *old  VOID check_status (LTX_STAT *status_arg, TEXT *fmt, ... )
 *
 *  Print bad status message, long jump if in cmdf, or exit with bad status
 */
VOID check_status(int status_arg, const char* fmt, ...)
    {
    va_list arg_ptr;  
    TEXT msg[MAXLINELEN];        

    if (status_arg == EVXA::OK)
        return;

    va_start(arg_ptr, fmt);
    vsprintf(msg, fmt, arg_ptr);
    va_end(arg_ptr);

    if (strlen(msg))
        {
        fprintf(stderr, "CEX Error: ");
        fprintf(stderr, "%s", msg);
        // If the fmt doesn't end with a new line add it
        if (fmt[strlen(fmt) - 1] != '\n')
            fprintf(stderr, "\n");
        }
    programControl->clearStatus();
    testHeadConnection->clearStatus();

  // If we got here and are only checking syntax print out the BAD message.
    if (Env.syntax_check)
        fprintf(stderr, "CEX syntax: %s: BAD\n", rtn);

    if (longjmp_to_cmdf)
        longjmp(environment, 1);
    else
        {
        if ((status_arg == EVXA::BAD_STATUS) && Env.exit_status)
            // disconnect_and_exit ((int)programControl->getStatus());
            disconnect_and_exit((int)programControl->returnExitCode(YES));
        else
            disconnect_and_exit((int)status_arg); // exit code is bad return status
        }
}
#endif

VOID uxiError(const string& msg, bool useCerr = true)
{
    auto& out = (useCerr ? cerr : cout);
    if (!msg.empty())
        out << "CEX Error: " << msg;
    if (!msg.empty() && msg.back() != '\n')
        out << "\n";

    // If we got here and are only checking syntax print out the BAD message.
    if (Env.syntax_check)
        cerr << "CEX syntax: " << rtn << ": BAD\n";

    if (longjmp_to_cmdf)
        longjmp(environment, 1);
    else
        disconnect_and_exit(999);
}

bool isProgramLoaded()
{
    bool sessionUp = bool(uxiManager->testerServerUp() && uxiManager->testerSession().IsLoaded());
    if (!sessionUp)
    {
        uxiError("There is no program loaded.\n");
    }
    return sessionUp;
    }

/*-h-  VOID check_arg ( TEXT *argument)
 *
 *      TEXT *argument  - argument to check
 *
 *  Makes sure that the argument is in a legal form.  If not, cexerr is called
 *  to print error message and exit.
 */
VOID check_arg(TEXT* argument)
    {
  // a '-' alone is not allowed but would match the strncmp below
    if (!strcmp(argument, "-"))
        {
        cexerr(CEX_OPTION_ERROR, "Argument text missing: only \"-\" found.\n");
        }
    }

/*-h-  VOID check_ambiguous ( const char *argument, const char *amb_chars, const
 * char *choices, ...)
 *
 *      TEXT   *argument    - argument to check for ambiguity
 *      COUNT   amb_chars   - ambiguous characters including leading '-'
 *      TEXT   *choices     - list of possible choices, this list must be NULL 
 *                            terminated
 *
 *  As an example, if the choices are -force and -full call this routine:
 *      check_ambiguous ( arg, "-f", "-force", "-full", NULL);
 */
VOID check_ambiguous(const char* argument, const char* amb_chars, ...)
    {
    INT arglen = strlen(argument);
    INT amb_len = strlen(amb_chars);
    if (!strncmp(argument, amb_chars, LTX_MIN(arglen, amb_len)) && (arglen < amb_len + 1))
        {
        TEXT error_msg[MAXLINELEN];
        va_list choice;
        va_start(choice, amb_chars);
        sprintf(error_msg, "Ambiguous option '%s': choices are: '%s'", argument,
                (char*)va_arg(choice, TEXT*));
        TEXT* next_choice;
        while ((next_choice = va_arg(choice, TEXT*)))
        {
            strcat(error_msg, ", '");
            strcat(error_msg, next_choice);
            strcat(error_msg, "'");
        }
        va_end(choice);
        cexerr(CEX_OPTION_ERROR, error_msg);
    }
    return;
}

/*-h- const char *mask_to_ioType(EV_IO_TYPE msk)
 *
 * Changes the ENUM value of the io type into a string
 *
 */
const char* mask_to_ioType(const LTXC::Uxi::IOType msk)
{
    switch (msk)
    {
    case IOType::DataViewer:
        return ("Dataviewer");
    case IOType::File:
        return ("File");
    case IOType::Socket:
        return ("Socket");
    default:
        return ("NULL");
    }
}


const char* convert_to_string(const LTXC::Uxi::StreamType msk)
{
    switch (msk)
    {
    case StreamType::Stdout:
        return ("Test Method stdout");
    case StreamType::Bootup:
        return ("Boot-up messages");
    case StreamType::Stderr:
        return ("Test Method stderr");
    case StreamType::Summary:
        return ("Summary");
    case StreamType::Wafermap:
        return ("WaferMap");
    case StreamType::Characterization:
        return ("Characterization");
    case StreamType::HardwareTool:
        return ("Hardware Tool");
    case StreamType::Stdin:
        return ("Test Method stdin");
    case StreamType::Default:
        return ("Default datalog");
    case StreamType::UserDatalog9:
        return ("User dlog 9");
    case StreamType::UserDatalog8:
        return ("User dlog 8");
    case StreamType::UserDatalog7:
        return ("User dlog 7");
    case StreamType::UserDatalog6:
        return ("User dlog 6");
    case StreamType::UserDatalog5:
        return ("User dlog 5");
    case StreamType::UserDatalog4:
        return ("User dlog 4");
    case StreamType::UserDatalog3:
        return ("User dlog 3");
    case StreamType::UserDatalog2:
        return ("User dlog 2");
    case StreamType::UserDatalog1:
        return ("User dlog 1");
    case StreamType::UserDatalog0:
        return ("User dlog 0");
    case StreamType::ExtValidation:
    case StreamType::Datalog:
    case StreamType::UserDatalog:
    // ?
    default:
        return ("NULL");
    }
    }

/*-h- VOID process_cmd (INT argc, TEXT **argv, TEXT **envp)
 *
 *    process_cmd parses the command present in the argument vector
 *    and formats and sends it to the port.
 *  NOTE:  when you add a new command here you must add a line in the do_help
 *      function.
 */
VOID process_cmd(TEXT* line, TEXT** envp)
    {

    strcpy(rtn, "CEX processing command");

    jmp_buf tkn_jmp;
    // init
    memset(&tkn_jmp, 0, sizeof(jmp_buf));
    if (!setjmp(tkn_jmp))
        tkn_set_longjmp(tkn_jmp);
    else
        {
        cexerr(tkn_error_num(), "%s\n", tkn_error_text());
        }

  // Set up tokenizing parameters
    tkn_set_white_space(" \t\n");
// spr4877    tkn_set_comment ("#");
    tkn_set_comment("--");

    // LTXun24147 - CEX_RANGE used only in functions which use ".." spans
    tkn_set_delims(", [ ] <: :>", CEX_COMMA, CEX_LEFT_SET, CEX_RIGHT_SET,
                   CEX_LEFT_LIST, CEX_RIGHT_LIST);

    if (Env.debug)
        fprintf(stderr, "Line: %s\n", line);

    // Check to see if the -help option shows up ANYWHERE in the line.  If it
    // does, set Env.help so that help will be given and the command not executed.
    // Putting the check here gives us uniform handling of the help switch for all
    // commands.
    tkn_set_line(line);
    BOOL turned_on_help = NO;
    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
        if (!strncmp(tkn_cur_tok.str, "-help", strlen(tkn_cur_tok.str)) || !strcmp(tkn_cur_tok.str, "-?"))
            {
          // If help is not already yes remember the we turned it on here so we
          // can turn it off later
            if (!Env.help)
                {
                turned_on_help = YES;
                Env.help = YES;
                Env.full_help = YES;
                }
            }
        tkn_typ = tkn_get();
        }

  // Set the line to parse back to the original line
    tkn_set_line(line);

  // get the first token so we can have the string for the routine name.  Put it
  // back so we can parse it.
    tkn_typ = tkn_get();
    strcpy(rtn, tkn_cur_tok.str);
    tkn_back();

    if (tkn_found_id("abort")) // see fault
        {
        // TC_REBOOT cmd: as of 10/06/2003, this command is not working in PMOS
        // We will reevaluate this command in the Partial Powerup work.
        // execute_cmd ( TC_ABORT, DEV_TCIF, NO, NO, NO);
        cexerr(CEX_UNIMPL_CMD, "not yet supported!\n");
        }
    if (tkn_found_id("add_stream"))
	{
        do_add_stream();
    }
    else if (tkn_found_id("clear_memories"))
    {
        do_clear_memories();
    }
    else if (tkn_found_id("close_output"))
    {
        do_close_output();
    }
    else if (tkn_found_id("cmdf"))
    {
        do_cmdf(envp);
    }
    else if (tkn_found_id("del_stream"))
    {
        do_del_stream();
    }
    else if (tkn_found_id("dlog_to_file"))
    {
        do_dlog_to_file();
    }
    else if (tkn_found_id("dlog_to_printer"))
    {
        do_dlog_to_printer();
    }
    else if (tkn_found_id("evx_dfilter"))
    {
        do_evx_dfilter();
    }
    else if (tkn_found_id("evx_dlog_after_failcount"))
    {
        do_evx_dlog_after_failcount();
    }
    else if (tkn_found_id("evx_dlog_before_failcount"))
    {
        do_evx_dlog_before_failcount();
    }
    else if (tkn_found_id("evx_dlog_clear_methods"))
    {
        do_evx_dlog_clear_methods();
    }
    else if (tkn_found_id("evx_dlog_failcount"))
    {
        do_evx_dlog_failcount();
    }
    else if (tkn_found_id("evx_dlog_file_destination"))
    {
        do_evx_dlog_file_destination();
    }
    else if (tkn_found_id("evx_dlog_file_freq"))
    {
        do_evx_dlog_file_freq();
    }
    else if (tkn_found_id("evx_dlog_methods"))
    {
        do_evx_dlog_methods();
    }
    else if (tkn_found_id("evx_dlog_sample_rate"))
    {
        do_evx_dlog_sample_rate();
    }

    else if (tkn_found_id("evx_dlog_testID"))
    {
        do_evx_dlog_testID();
    }
    else if (tkn_found_id("evx_dlog_type"))
    {
        do_evx_dlog_type();
    }
    else if (tkn_found_id("evx_summary"))
    {
        do_evx_summary();
    }
    else if (tkn_found_id("get_exp"))
    {
        do_get_exp();
    }
    else if (tkn_found_id("get_head") || tkn_found_id("gh"))
    {
        do_get_head();
    }
    else if (tkn_found_id("get_lot_info"))
    {
        do_get_lot_info();
    }
    else if (tkn_found_id("get_lot_retest"))
    {
        do_get_lot_retest();
    }
    else if (tkn_found_id("get_name") || tkn_found_id("gn"))
    {
        do_get_name();
    }
    else if (tkn_found_id("get_username"))
    {
        do_get_session_owner();
    }
    else if (tkn_found_id("get_nic_ltxhome"))
    {
        do_get_nic_ltxhome();
    }
    else if (tkn_found_id("get_skip_pattern_load"))
    {
        do_get_skip_pattern_load();
    }
    else if (tkn_found_id("get_stream"))
    {
        do_get_stream();
    }
    else if (tkn_found_id("get_tester_type"))
    {
        do_get_tester_type();
    }
    else if (tkn_found_id("head_powered") || tkn_found_id("hp"))
    {
        do_is_head_powered();
    }
    else if (tkn_found_id("help") || tkn_found_id("cex_help"))
    {
        do_help(NO, YES, NO);
    }
    else if (tkn_found_id("list") || tkn_found_id("l"))
    {
        do_list();
    }
    else if (tkn_found_id("list_active_objects"))
    {
        do_list_active_objects();
    }
    else if (tkn_found_id("list_boards"))
    {
        do_get_object_list(ObjectType::ActiveAdapter);
    }
    else if (tkn_found_id("list_clients"))
    {
        do_list_clients();
    }
    else if (tkn_found_id("list_extintf_objects"))
    {
        do_list_extintf_objects();
    }
    else if (tkn_found_id("list_flows"))
    {
        do_get_object_list(ObjectType::ActiveFlow);
    }
    else if (tkn_found_id("list_maps"))
    {
        do_get_object_list(ObjectType::ActiveBinmap);
    }
    else if (tkn_found_id("list_wafers"))
    {
        do_get_object_list(ObjectType::ActiveWafer);
    }
    else if (tkn_found_id("load"))
    {
        do_load();
    }
    else if (tkn_found_id("ltxenv"))
    {
        do_ltxenv(envp);
    }
    else if (tkn_found_id("execute_flow"))
        do_execute_flow();
    else if (tkn_found_id("msg_info"))
    {
        do_debugging_info(CMD_DEBUG_MSGS);
    }
    else if (tkn_found_id("nic_build_version"))
    {
        do_nic_build_version();
    }
    else if (tkn_found_id("output_to_file"))
    {
        do_output_to_file();
    }
    else if (tkn_found_id("output_to_printer"))
    {
        do_output_to_printer();
    }
    else if (tkn_found_id("overlay"))
    {
        do_overlay();
    }
    else if (tkn_found_id("override"))
    {
        do_override();
    }
    else if (tkn_found_id("power_hdwr"))
    {
        do_power_hdwr();
    }
    else if (tkn_found_id("printer") || tkn_found_id("pr"))
    {
        do_printer();
    }
    else if (tkn_found_id("proc_info"))
    {
        do_debugging_info(CMD_DEBUG);
    }
    else if (tkn_found_id("program_loaded"))
    {
        do_is_program_loaded();
    }
    else if (tkn_found_id("program_load_done"))
    {
        do_is_program_load_done();
    }
    else if (tkn_found_id("program_state"))
    {
        do_program_state();
    }
    else if (tkn_found_id("process_status"))
    {
        do_process_status();
    }
    else if (tkn_found_id("processes_hung"))
    {
        do_processes_hung();
    }
    else if (tkn_found_id("plugin_list"))
    {
        do_get_plugin_list();
    }
    else if (tkn_found_id("qa_mode"))
    {
        do_set_qa_mode();
    }
    else if (tkn_found_id("qa_retest_count"))
    {
        do_set_qa_retest_count();
    }
    else if (tkn_found_id("reset_program"))
    {
        do_reset_program();
    }
    else if (tkn_found_id("reset_tester"))
    {
        do_reset_tester();
    }
    else if (tkn_found_id("restart"))
    {
        do_restart();
    }
    else if (tkn_found_id("sampling"))
    {
        do_set_sampling();
    }
    else if (tkn_found_id("save"))
    {
        do_save();
    }
    else if (tkn_found_id("save_as"))
    {
        do_save_as();
    }
    else if (tkn_found_id("send_cmd") || tkn_found_id("sc"))
    {
        do_send_cmd();
    }
    else if (tkn_found_id("set_active_object"))
    {
        do_set_active_object();
    }
    else if (tkn_found_id("set_extintf_object"))
    {
        do_set_extintf_object();
    }
    else if (tkn_found_id("set_exp"))
    {
        do_set_exp();
    }
    else if (tkn_found_id("set_expr"))
    {
        do_set_expr();
    }
    else if (tkn_found_id("set_lot_info"))
    {
        do_set_lot_info();
    }
    else if (tkn_found_id("set_lot_retest"))
    {
        do_set_lot_retest();
    }
    else if (tkn_found_id("set_start_of_lot"))
    {
        do_set_start_of_lot();
    }
    else if (tkn_found_id("set_end_of_lot"))
    {
        do_set_end_of_lot();
    }
    else if (tkn_found_id("set_start_of_wafer"))
    {
        do_set_start_of_wafer();
    }
    else if (tkn_found_id("set_end_of_wafer"))
    {
        do_set_end_of_wafer();
    }
    else if (tkn_found_id("set_skip_pattern_load"))
    {
        do_set_skip_pattern_load();
    }
    else if (tkn_found_id("set_stream"))
    {
        do_set_stream();
    }
    else if (tkn_found_id("skipping"))
    {
        do_set_skipping();
    }
    else if (tkn_found_id("start"))
    {
        do_start();
    }
    else if (tkn_found_id("start_profiler"))
    {
        do_start_profiler();
    }
    else if (tkn_found_id("status") || tkn_found_id("sts"))
    {
        do_status();
    }
    else if (tkn_found_id("stop_session"))
    {
        do_stop_session();
    }
    else if (tkn_found_id("stored_state"))
    {
        do_stored_state();
    }
    else if (tkn_found_id("sys_p"))
    {
        set_tcif_file(TC_SET_SYS_P);
    }
    else if (tkn_found_id("tester_health_dump"))
    {
        do_tester_health_dump();
    }
    else if (tkn_found_id("tester_state"))
    {
        do_tester_state();
    }
    else if (tkn_found_id("timeout"))
    {
        do_timeout();
    }
    else if (tkn_found_id("total_crashes"))
    {
        do_total_crashes();
    }
    else if (tkn_found_id("trace"))
    {
        do_trace();
    }
    else if (tkn_found_id("unload") || tkn_found_id("ul"))
    {
        do_unload();
    }
    else if (tkn_found_id("user_info"))
    {
        do_user_info();
    }
    else if (tkn_found_id("user_p"))
    {
        set_tcif_file(TC_SET_USER_P);
    }
    else if (tkn_found_id("version") || tkn_found_id("cex_version"))
    {
        do_version();
    }
    else if ( tkn_found_id ( "enable_profiler" ) )
    {
        do_enable_profiler ( );
    }
    else if ( tkn_found_id ( "disable_profiler" ) )
    {
        do_disable_profiler ( );
    }
    else
        {
        tkn_get();
        // reset flag
        if (turned_on_help)
            {
            Env.help = FALSE;
            Env.full_help = FALSE;
            }
        cexerr(CEX_ILLEGAL_CMD, "'%s' is not a CEX command.\n", tkn_cur_tok.str);
        }

  // If we got here and are only checking syntax print out the GOOD message.
    if (Env.syntax_check)
        fprintf(stderr, "CEX syntax: %s: GOOD\n", rtn);

  // If we turned on help above turn it back of
    if (turned_on_help)
        {
        Env.help = NO;
        Env.full_help = NO;
        }

    return;
    }

/*-h- VOID badopt ( TEXT *badoption)
 *
 *      badopt uses cexerr to print out the unrecognized option message
 *      including the unrecognized argument and routine name.
 */
VOID badopt(TEXT* badoption)
    {
  // If the offending text begins with '-' it is an option, other wise
  // it is a parameter
    if (badoption)
       {
        if (*badoption == '-')
            cexerr(CEX_UNKNOWN_OPT, "Unknown option '%s'.", badoption);
    else
            cexerr(CEX_UNKNOWN_OPT, "Unknown parameter '%s'.", badoption);
    }
}

/*****************************************************************************
 *                  Start of actual command routines
 *****************************************************************************/
 
/*-h- VOID do_printer ()
 *
 *    do_printer asssigns the printer for the current tester to the name
 *    supplied.  It checks that the name exists in /ltx/printers
 *    and issues an error if it does not.
 */
VOID do_printer()
    {
#if DEPRECATED_IN_UXI
    if (Env.help)
        cout << "printer - NO LONGER SUPPORTED\n";
    else
        uxiError("printer is not supported");
#else
    TEXT        printer_name[256];

    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("printer");
        else
            {
            fprintf(stdout, "printer [<printer name> | [-site]");
            fprintf(stdout, "\n");
            }
        return;
        }

    COUNT tkn_typ = tkn_get();
    // Make sure there IS another argument, if not then they forgot the printer
    // name.
    if ((tkn_typ == TKN_EOL) || (tkn_typ == TKN_COMM))
        cexerr(CEX_NO_PRINTERNAME, CEX_NO_PRINTERNAME_M);

    // make sure the argument is in a legal format
    check_arg(tkn_cur_tok.str);

  // Legal options are "-site", "-tester <printer>" and "<printer>"
  // Note that the last two are the identical function!
    if (!strncmp(tkn_cur_tok.str, "-site", strlen(tkn_cur_tok.str)))
        /* let tester go back to site default */
        {
        // Make sure that there isn't subsequent garbage on the line
        tkn_need(TKN_EOL);

        /* We do not check Env.syntack_check here because ta_printer is one of the
         * routines that check it internally!
         */
        programControl->printer((char*)DEFAULT_SITE_PRINTER);
        check_status(programControl->getStatus(),
                     "Unable to set printer to site default: %s",
                     programControl->getStatusBuffer());
        }
    else  
        {
        // Set the printer for the tester.  The can be done with or without the
        // -tester option.
        if (!strncmp(tkn_cur_tok.str, "-tester", strlen(tkn_cur_tok.str)))
            {
            if (!tkn_found(TKN_ID))
                cexerr(CEX_NO_PRINTERNAME, CEX_NO_PRINTERNAME_M);
            }
        strcpy(printer_name, tkn_cur_tok.str);

        // Make sure that there isn't subsequent garbage on the line
        tkn_need(TKN_EOL);

        /* We do not check Env.syntack_check here because ta_printer is one of the
         * routines that check it internally!
         */
        programControl->printer(printer_name);
        check_status(programControl->getStatus(), "%s (ltx/cex)",
                     programControl->getStatusBuffer());
    }
#endif
}

/*-h- VOID do_get_head ()
 *
 *     do_get_head returns the head number 
 */
VOID do_get_head()
    {
#if DEPRECATED_IN_UXI
    if (Env.help)
        cout << "get_head - NO LONGER SUPPORTED\n";
    else
        uxiError("get_head is not supported");
#else
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("gethead");
        else
        {
            fprintf(stdout, "get_head");
            fprintf(stdout, "\n");
        }
        return;
    }

    FLAG  flag    = DEFAULT_FLAG;
    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (!strcmp(tkn_cur_tok.str, "-s"))
        {
        }
        else
            badopt(tkn_cur_tok.str);
        tkn_typ = tkn_get();
    }

    if (Env.syntax_check)
        return;

    check_status(testHeadConnection->getStatus(),
                 "Could not get the head number. %s",
                 testHeadConnection->getStatusBuffer());
    printf("CEX: Head number %d\n", testHeadConnection->getHead());
#endif
    }

/*-h- VOID do_get_name ()
 *
 *     do_get_name returns the name 
 */
VOID do_get_name()
    {
    if (Env.help)
	{
        if (Env.full_help)
            give_full_help("getname");
        else
        {
            fprintf(stdout, "get_name");
            fprintf(stdout, "\n");
        }
        return;
    }

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (!strcmp(tkn_cur_tok.str, "-s"))
        {
        }
        else
            badopt(tkn_cur_tok.str);
        tkn_typ = tkn_get();
    }

    if (Env.syntax_check)
        return;

    printf("CEX: Name of Tester : %s\n", uxiManager->getTesterName().c_str());
}

/*-h- VOID do_is_head_powered ()
 *
 *     do_is_head_powered notifies if it is or not.
 */
VOID do_is_head_powered()
    {
#if DEPRECATED_IN_UXI
    if (Env.help)
        cout << "head_powered - NO LONGER SUPPORTED\n";
    else
        uxiError("head_powered is not_supported");
#else
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("headpowered");
        else
        {
            fprintf(stdout, "head_powered");
            fprintf(stdout, "\n");
        }
        return;
    }

    FLAG  flag    = DEFAULT_FLAG;
    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (!strcmp(tkn_cur_tok.str, "-s"))
        {
        }
        else
            badopt(tkn_cur_tok.str);
        tkn_typ = tkn_get();
    }

    if (Env.syntax_check)
        return;

    check_status(testHeadConnection->getStatus(),
                 "Could not tell if head is powered. %s",
                 testHeadConnection->getStatusBuffer());
    if (testHeadConnection->isHeadPowered())
        printf("CEX: Head %d has power.\n", testHeadConnection->getHead());
    else
        printf("CEX: Head %d does not have power.\n",
               testHeadConnection->getHead());
#endif
    }

/*-h- VOID do_is_program_loaded ()
 *
 *     do_is_program loaded notifies if a program is loaded or not.
 */
VOID do_is_program_loaded()
    {
    if (Env.help)
	{
        if (Env.full_help)
            give_full_help("programloaded");
        else
        {
            fprintf(stdout, "program_loaded");
            fprintf(stdout, "\n");
        }
        return;
    }

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (!strcmp(tkn_cur_tok.str, "-s"))
        {
        }
        else
            badopt(tkn_cur_tok.str);
        tkn_typ = tkn_get();
    }

    if (Env.syntax_check)
        return;

    if (!uxiManager->testerServerUp())
    {
        uxiError("Could not tell if program is loaded. Server not up.");
        return;
    }
    try
    {
        if (uxiManager->testerSession().IsLoaded())
            printf("CEX: Program %s is currently loaded.\n",
                   uxiManager->testerSession().GetProgramName().c_str());
        else
            printf("CEX: There is currently no program loaded.\n");
    }
    catch (std::exception& e)
    {
        uxiError("Could not tell if program is loaded. Server error.");
        return;
    }
}

/*-h- VOID do_is_program_loaded ()
 *
 *     do_is_program loaded notifies if a program is loaded or not.
 */
VOID do_is_program_load_done()
{
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("programloaddone");
        else
        {
            fprintf(stdout, "program_load_done");
            fprintf(stdout, "\n");
        }
        return;
    }

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (!strcmp(tkn_cur_tok.str, "-s"))
        {
        }
        else
            badopt(tkn_cur_tok.str);
        tkn_typ = tkn_get();
    }

    if (Env.syntax_check)
        return;

    if (!uxiManager->testerServerUp())
    {
        uxiError("Could not tell if program is loaded. Server not up.");
        return;
    }
    try
    {
        if (uxiManager->testerSession().IsLoaded())
            printf("CEX: Program %s is done loading.\n",
                   uxiManager->testerSession().GetProgramName().c_str());
    else
	printf("CEX: Program is not done loading.\n");
    }
    catch (std::exception& e)
    {
        uxiError("Could not tell if program is loaded. Server error.");
        return;
    }
}

/*-h- void  do_get_session_owner()
 *
 * do_get_session_owner prints the owner of the program currently loaded
 * in the tester.
 *
 */
VOID do_get_session_owner()
    {
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("get_username");
        else
            {
            fprintf(stdout, "get_username");
            fprintf(stdout, "\n");
            }
        return;
        }

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (!strcmp(tkn_cur_tok.str, "-s"))
        {
        }
        else
            badopt(tkn_cur_tok.str);
        tkn_typ = tkn_get();
    }

    if (Env.syntax_check)
        return;

    if (!uxiManager->testerServerUp())
    {
        uxiError("Could not get user name. Server not up.");
        return;
    }

    string userName;
    try
    {
        userName = uxiManager->testerSession().GetUserName();
    }
    catch (std::exception& e)
    {
        uxiError("Could not get user name");
        return;
    }

    bool loaded = false;
    if (!userName.empty())
        printf("CEX: Current session owner: %s\n", userName.c_str());
    else
    {
        try
        {
            loaded = uxiManager->testerSession().IsLoaded();
        }
        catch (std::exception& e)
        {
        }
    }
      printf("CEX: Current session owner unknown: (%s).\n", 
           loaded ? "User session not found" : "No program is loaded");
    }
                    
/*-h- VOID do_status ()
 *  
 *     do_status finishes parsing and executing a status command.
 */
VOID do_status()
    {
    TEXT    buf[1024];
    //BOOL DoTc, DoCf, DoDbg, DoPr, DoTime;

    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("status");
        else
        {
            // Can't do all this in Uxi...can only really do program name and program status/state
            fprintf(stdout, "status");
            // fprintf(stdout, "status [-all | -command_file(-cf) | -debug | -printer | "
            //                 "-tc | -timeout(-to)]]");
            fprintf(stdout, "\n");
        }
        return;
    }

    //DoTc = DoCf = DoDbg = DoPr = DoTime = NO;

    // Determine which statuses to get
    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (!strcmp(tkn_cur_tok.str, "-s"))
        {
        }
        else
        {
            cerr << "status no longer accepts options\n";
        }

        // // make sure the argument is in a legal format
        // check_arg(tkn_cur_tok.str);

        // // check for ambiguity problems
        // check_ambiguous(tkn_cur_tok.str, "-t", "-tc", "-timeout(-to)", NULL);
        // check_ambiguous(tkn_cur_tok.str, "-d", "-dlog", "-debug", NULL);

        // if (!strncmp(tkn_cur_tok.str, "-all", strlen(tkn_cur_tok.str)))
        // {
        //     DoTc = DoCf = DoPr = DoTime = DoDbg = YES;
        // }
        // else if (!strncmp(tkn_cur_tok.str, "-tc", strlen(tkn_cur_tok.str)))
        // {
        //     DoTc = YES;
        // }
        // else if (!strncmp(tkn_cur_tok.str, "-debug", strlen(tkn_cur_tok.str)))
        // {
        //     DoDbg = YES;
        // }
        // else if (!strncmp(tkn_cur_tok.str, "-command_file",
        //                   strlen(tkn_cur_tok.str))
        //          || !strcmp(tkn_cur_tok.str, "-cf"))
        // {
        //     DoCf = YES;
        // }
        // else if (!strncmp(tkn_cur_tok.str, "-printer", strlen(tkn_cur_tok.str)))
        // {
        //     DoPr = YES;
        // }
        // else if (!strcmp(tkn_cur_tok.str, "-to") || !strncmp(tkn_cur_tok.str, "-timeout", strlen(tkn_cur_tok.str)))
        // {
        //     DoTime = YES;
        // }
        // else
        // {
        //     badopt(tkn_cur_tok.str);
        // }

        tkn_typ = tkn_get();
    }

    // // Default is TC info if no options specified
    // if (!(DoTc || DoCf || DoPr || DoDbg || DoTime))
    //     DoTc = YES; // default

    // Do not execute if we are testing syntax only
    if (Env.syntax_check)
        return;

    if (!uxiManager->testerServerUp())
    {
        uxiError("Server not up.");
        return;
    }
    // In Uxi we can only get the program name and state information really...
    // not all this other stuff
    string progName;
    bool progLoaded = false;
    try {
        progName = uxiManager->testerSession().GetProgramName();
    }
    catch (std::exception &e) {
        uxiError(string("Can't get name of loaded program: ") + e.what());
        return;
    }
    cout << "  Program:   " << (uxiManager->testerSession().IsLoaded() ? progName.c_str() : "None.") << "\n";
    cout << "  Status:    ";
    if (!uxiManager->testerSession().IsReady())
        cout << "Tester Booting\n\n";
    else 
    {
        if (uxiManager->programServerUp())
        {
            try {
                if (uxiManager->programSession().IsRunning())
                    cout << "Tester Running\n\n";
                else if (progName.empty()) // program name only public when load finished
                    cout << "Tester Loading\n\n";
                else
                    cout << "Tester Ready\n\n";
            }
            catch (std::exception &e) {
                cout << "Tester UNKNOWN\n\n";
            }
        }
        else // Tester is ready, but no program server - Nothing loaded or trying to load
        {
            cout << "Tester Idle\n\n";
        }
    }

//     if (DoTc || DoTime)
//     {
//         if (DoTc)
//         {
//             const TEXT* status_string = testHeadConnection->getTcStatus();
//             check_status(testHeadConnection->getStatus(),
//                          "Can't format TC status: %s",
//                          testHeadConnection->getStatusBuffer());
//             printf("%s", status_string);

//             /* Now get program name */
//             const TEXT* pgm = programControl->getProgramName();
//             check_status(programControl->getStatus(),
//                          "Can't get name of loaded program: %s",
//                          programControl->getStatusBuffer());

//             printf("  Program:   ");
//             if (programControl->isProgramLoaded())
//                 printf("%s\n", pgm);
//             else
//                 printf("None.\n");

//             /*check tester ready  */
//             BOOL tester_ready = NO;

//             tester_ready = testHeadConnection->isTesterReady();
//             printf("  Status:    ");
//             if (!tester_ready)
//                 printf("%s\n\n", "Tester Booting");
//             else if (programControl->isProgramLoaded())
//             {
//                 if (programControl->isProgramRunning())
//                     printf("%s\n\n", "Tester Running");
//                 else if (pgm && strlen(pgm) > 0) // prog name is made public only when
//                                                  // the load is completed
//                     printf("%s\n\n", "Tester Ready");
//                 else
//                     printf("%s\n\n", "Tester Loading");
//             }
//             else
//                 printf("%s\n\n", "Tester Idle");
//         }
//         // do the time out part
//         if (DoTime)
//         {
//             TC_STATUS* stp = testHeadConnection->getTcStatusStruct();

//             printf("Timeout Information:\n");
//             printf("  Timeouts Enabled : %s\n", stp->enable_timeouts ? "YES" : "NO");
//             printf("  DBus Timeout     : %d sec(s)\n", stp->dbus_timeout);
//             printf("  TC Timeout       : %d sec(s)\n\n", stp->tc_timeout);
//         }
//     }

//     if (DoCf)
//     {
//         CMDF_STATUS cmdf;
//         programControl->statusCmdf(&cmdf);
//         check_status(programControl->getStatus(), "Can't get TC command files: %s",
//                      programControl->getStatusBuffer());

//         printf("TCIF Command Files:\n");
//         printf(" sys_pwr_up    : %s\n", cmdf.sys_pwr_up);
//         printf(" sys_reboot    : %s\n", cmdf.sys_reboot);
//         printf(" user_pwr_up   : %s\n", cmdf.user_pwr_up);
//         printf(" user_reboot   : %s\n", cmdf.user_reboot);
//         printf("\n");
//     }

//     /*  Printer setup status is the tester's printer, not the current dlog
//    *  printer!  A new command to dlog to retrieve it must be implemented.
//    */
//     if (DoPr)
//     {
//         *buf = EOS;

//         PRINTER_STATUS printer_status;
//         programControl->statusPrinter(&printer_status);
//         check_status(programControl->getStatus(), "Can't get printer status: %s",
//                      programControl->getStatusBuffer());

//         printf("Printers:\n");
//         printf("  Tester:   ");
//         if (!strcmp(DEFAULT_SITE_PRINTER, printer_status.tester))
//             printf("site default\n");
//         else
//             printf("%s\n", printer_status.tester);

//         printf("  Site  :   ");
//         if (!strlen(printer_status.site))
//             printf("default printer not assigned!\n");
//         else
//             printf("%s\n\n", printer_status.site);
//     }

//     if (DoDbg)
//     {
//         // send the inquire and read the answer
//         DEBUG_STATUS debug_status;
//         programControl->statusDebug(&debug_status);
//         check_status(programControl->getStatus(), "Can't get Debug status: %s",
//                      programControl->getStatusBuffer());

//         printf("Debug Status:        ");
//         printf("\n  debug_session     :");
//         printf("    %s ", debug_status.debug_session ? "YES" : " NO");
//         printf("\n  debug_id          :");
//         printf(" %06d ", debug_status.debug_id);
//         printf("\n");
//         printf("  debug_tp          : %s\n", debug_status.debug_tp);
//     }
}

/*-h- VOID do_user_info ()
 *  
 *     do_user_info parses and executes the user_info command.
 */
VOID do_user_info()
    {
    BOOL    DoAll, DoDisplay, DoProgname, DoStarttime, DoId;

    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("userinfo");
        else
            {
            fprintf(stdout, "user_info [-all | -display | -program_name | "
                            "-start_time | -user_id]");
            fprintf(stdout, "\n");
            }
        return;
        }

    DoAll = DoDisplay = DoProgname = DoStarttime = DoId = NO;

  // Determine which statuses to get
    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
      // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);

        if (!strncmp(tkn_cur_tok.str, "-all", strlen(tkn_cur_tok.str)))
            {
            DoAll = YES;
            }
        else if (!strncmp(tkn_cur_tok.str, "-display", strlen(tkn_cur_tok.str)))
            {
            DoDisplay = YES;
            }
        else if (!strncmp(tkn_cur_tok.str, "-program_name",
                          strlen(tkn_cur_tok.str))
                 || !strcmp(tkn_cur_tok.str, "-pn"))
            {
            DoProgname = YES;
            }
        else if (!strncmp(tkn_cur_tok.str, "-start_time",
                          strlen(tkn_cur_tok.str))
                 || !strcmp(tkn_cur_tok.str, "-st"))
            {
            DoStarttime = YES;
            }
        else if (!strncmp(tkn_cur_tok.str, "-user_id", strlen(tkn_cur_tok.str)) || !strcmp(tkn_cur_tok.str, "-id"))
            {
            DoId = YES;
            }
        else
            {
            badopt(tkn_cur_tok.str);
            }

        tkn_typ = tkn_get();
       }

  // Default is All info if no options specified
    if (!(DoAll || DoDisplay || DoProgname || DoStarttime || DoId)) 
        DoAll = YES;        // default

  // Do not execute if we are testing syntax only
    if (Env.syntax_check)
        return;

    if (!uxiManager->testerServerUp())
    {
        uxiError("Tester server is not up.");
        return;
    }

    if (DoAll)
	{
        stringstream ss;
        try {
            ss << "Program Name:\t" << uxiManager->testerSession().GetProgramName();
            ss << "\nProgram Path:\t" << uxiManager->testerSession().GetProgramPath();
            // fudging a bit here, but start time in evxa looked to be the utlmon load time...
            // best I can do.
            ss << "\nTime Started:\t";
            if (uxiManager->testerSession().IsLoaded()) 
                ss << uxiManager->programSession().GetLoadTime();
            else 
                ss << "No program loaded";
            ss << "\nUsername:\t" << uxiManager->testerSession().GetUserName();
            // Don't know how to get display...no way in uxi
            ss << "\nDisplay:\t" << "unknown" << "\n";
        }
        catch (std::exception &e) {
            uxiError(string("Can't get all information: ") + e.what());
        }
        cout << "\n" << ss.str() << endl;
        }
    
    if (DoDisplay)
        {
        // TODO - how to get Display? Don't see anything in Uxi...
        // const TEXT* display_string = testHeadConnection->getDisplay();
        // check_status(testHeadConnection->getStatus(), "Can't get display: %s",
        //              testHeadConnection->getStatusBuffer());
	printf("Display : ");
        // printf("%s\n", display_string);
        printf("unknown\n");
        }

    if (DoProgname)
        {
        string val;
        try {
            val = uxiManager->testerSession().GetProgramName();
        }
        catch (std::exception &e) {
            uxiError(string("Can't get program name: ") + e.what());
        }
        printf("Program Name : ");
        if (uxiManager->testerSession().IsLoaded())
            printf("%s\n", val.c_str());
        else
            printf("None.\n");
        }

    if (DoStarttime)
        {
        string val;
        try {
            if (uxiManager->testerSession().IsLoaded())
                val = uxiManager->programSession().GetLoadTime();
            else 
                val = "No program loaded";
        }
        catch (std::exception &e) {
            uxiError(string("Can't get start time: ") + e.what());
        }
        printf("Start time : ");
        printf("%s\n", val.c_str());
        }

    if (DoId)
        {
        string val;
        try {
            val = uxiManager->testerSession().GetUserName();
        }
        catch (std::exception &e) {
            uxiError(string("Can't get user id: ") + e.what());
        }
        printf("User id : ");
        printf("%s\n", val.c_str());
    }
    }

/*-h- VOID do_list ();
 *
 *    do_list completes parsing a list programs command
 */
VOID do_list()
    {

    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("list");
        else
            {
            fprintf(stdout, "list");
            fprintf(stdout, "\n");
            }
        return;
        }

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
      // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);

        if (!strncmp(tkn_cur_tok.str, "-nowait", strlen(tkn_cur_tok.str)))
            {
            Env.wait = NO;
            }
        else
            badopt(tkn_cur_tok.str);

        tkn_typ = tkn_get();
        }

    if (Env.syntax_check)
        return;

    if (!uxiManager->testerServerUp())
    {
        uxiError("Server not up.");
        return;
    }
    
    string pgm;
    try {
        pgm = uxiManager->testerSession().GetProgramName();
    }
    catch(std::exception &e) {
        uxiError(string("Can't get loaded program name: ") + e.what());
    }

    if (uxiManager->testerSession().IsLoaded())
    {
        printf("  Loaded Program:\n");
        printf("      %s\n", pgm.c_str());
    }
    else
        printf("CEX: There is no program loaded.\n\n");

    return;
}

#if !DEPRECATED_IN_UXI
/*-h-  VOID send_cmd_bool_data (const char *swtch, WORD cmd, WORD dest, BOOL
 * mode)
 *
 *      WORD cmd    -
 *      WORD dest   -
 *      BOOL mode   -
 *
 */
VOID send_cmd_bool_data(const char* swtch, WORD cmd, WORD dest, BOOL mode)
    {
    uxiError("send_cmd is not supported");
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help(rtn);
        else
        {
            fprintf(stdout, "%s", rtn);
            fprintf(stdout, "\n");
            }
        return;
        }

  // There should be no options on the line
    tkn_need(TKN_EOL);

  // Do not execute if we are testing syntax only
    if (!Env.syntax_check)
        {
        testHeadConnection->sendCmd(dest, cmd, DSP_OK, &mode, sizeof(mode), NO);
        check_status(testHeadConnection->getStatus(), "Can't execute %s: %s", swtch,
                     testHeadConnection->getStatusBuffer());
    }
    }
#endif

/*-h-  VOID do_debugging_info ( WORD cmd)
 *
 *      WORD cmd     - command to send
 *        - arguments, should include:
 *          on OR off
 *          one or more of: -dspif -evtc
 *          for all use: -a or -all
 *      
 *      do_debugging_info sends the passed in cmd (either CMD_DEBUG or
 *      CMD_DEBUG_MSGS) with the on/off as designated by the first
 *      argument in the linked list of args to the destinations specified
 *      by the subsequent passed in arguments.
 *
 *  NOTE:   In the minibug documentation "-devif" is also listed as a legal
 * option to the "debug" and "debug_msg" commands on which this routine is
 * based. The devif has never supported this and "-devif" is not a legal option
 * here.
 */
VOID do_debugging_info(WORD cmd)
{
#if DEPRECATED_IN_UXI
    if (Env.help)
        cout << "do_debugging_info - NO LONGER SUPPORTED\n";
    else
        uxiError("do_debugging_info is not supported");
#else
    BOOL  dspif     = NO;
    BOOL  evtc      = NO;
    BOOL  mode = NO;

    if (Env.help)
        {
        if (Env.full_help)
            give_full_help(rtn);
        else
            {
            fprintf(stdout, "%s on | off [-all | -dspif | -evtc]", rtn);
            fprintf(stdout, "\n");
            }
        return;
        }

  // Ensure that the first argument is either on or off
    if (tkn_found_id("on"))
        mode = YES;
    else if (tkn_found_id("off"))
        mode = NO;
    else
        cexerr(CEX_ILL_VAL, "First argument must be \"on\" or \"off\".\n");

  // Determine which processes will be affected.  
    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
      // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);

      // check for ambiguity problems
        check_ambiguous(tkn_cur_tok.str, "-d", "-dspif", NULL);

        if (!strncmp(tkn_cur_tok.str, "-dspif", strlen(tkn_cur_tok.str)))
            {
            dspif = YES;
            }
        else if (!strncmp(tkn_cur_tok.str, "-evtc", strlen(tkn_cur_tok.str)))
            {
            evtc = YES;
            }
        else if (!strncmp(tkn_cur_tok.str, "-all", strlen(tkn_cur_tok.str)))
            {
            dspif = evtc = YES;
            }
        else if (!strcmp(tkn_cur_tok.str, "on") || !strcmp(tkn_cur_tok.str, "off"))
            {
            cexerr(CEX_ILL_VAL, "\"on\" or \"off\" must be the first argument.\n");
            }
        else
            {
            badopt(tkn_cur_tok.str);
            }

        tkn_typ = tkn_get();
       }
  // If nothing specified give an error message
    if (!(dspif || evtc))
        cexerr(CEX_ILLEGAL_CMD, "Must specify any of -dspif | -evtc | -all");

  // Do not execute if we are testing syntax only
    if (Env.syntax_check)
        return;

  // Only when the arguments have been sucessfully parsed begin sending the 
  // the messages.
    if (dspif)
        {
        send_cmd_bool_data("-dspif", cmd, DEV_DSPIF, mode);
        }
    if (evtc)
    {
        send_cmd_bool_data("-evtc", cmd, DEV_TCIF, mode);
    }
#endif
    }

/*-h-  VOID set_tcif_file ( WORD cmd )
 *
 *      WORD cmd    -   TC command specifying which file to set
 *       -   command line arguments, first and only argument must be
 *                          the file name
 *
 *  Set the tcif pwrup or reboot file. There must be only one argument which is
 *  the file name to set.  No checking is done regarding the validity of the
 * file.
 *
 */
VOID set_tcif_file(WORD cmd)
{
#if DEPRECATED_IN_UXI
    if (Env.help)
        cout << "set_tcif_file - NO LONGER SUPPORTED\n";
    else
        uxiError("set_tcif_file is not supported");
#else
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help(rtn);
        else
        {
            fprintf(stdout, "%s <file name>", rtn);
            fprintf(stdout, "\n");
        }
        return;
    }

    TEXT filename[MAX_PNAME];
    // initialize the filename to prevent unitialized memory reads when writing
    // buffer
    memset(filename, '\000', sizeof(filename));
    
  // Make sure there IS another argument, if not then they forgot the file name.
    tkn_need(TKN_ID);
    strcpy(filename, tkn_cur_tok.str);

  // There should be nothing else on the line.
    tkn_need(TKN_EOL);

  // Do not execute if we are testing syntax only
    if (Env.syntax_check)
        return;

    testHeadConnection->sendCmd(DEV_TCIF, cmd, DSP_OK, filename,
                                walign(strlen(filename)), NO);
    check_status(testHeadConnection->getStatus(), "Can't execute: %s",
                 testHeadConnection->getStatusBuffer());
#endif
    }

/*-h- VOID do_restart ()
 *  
 *     do_restart finishes parsing and executing a restart command.  
 *     It begins execution of the program in ON_RESTART.
 */
VOID do_restart()
    {
    bool wait        = true;

    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("restart"); // note that restart has never advertised
        else                              // its acceptance of -nowait, sherryl 96-09-11
            {
            fprintf(stdout, "restart");
            fprintf(stdout, "\n");
            }
        return;
        }

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
      // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);

        if (!strncmp(tkn_cur_tok.str, "-nowait", strlen(tkn_cur_tok.str)))
            {
            wait = false;
        }
        else
            badopt(tkn_cur_tok.str);

        tkn_typ = tkn_get();
    }

    // Do not execute if we are testing syntax only
    if (Env.syntax_check)
        return;

    if (!isProgramLoaded())
        return;

    int maxTimeout = 600;
    bool restarted = false;
    try {
        // TODO Restart Wait is currently not implemented...get it fixed and clean out this 
        // statecallback stuff
        stateCallback->clear();
        uxiManager->programSession().Restart(false);
        if (wait)
        {
            // Restart runs the OnRestart flow, so should see a start followed by... then ready
            restarted = stateCallback->waitFor(StateCallbackFlag::ProgramStarting, maxTimeout);
            restarted &= stateCallback->waitFor(StateCallbackFlag::ProgramReady, maxTimeout);
        }
        else 
            restarted = true;
    }
    catch (std::exception &e) {
        uxiError(string("restart: ") + e.what());
        return;
    }
    if (!restarted)
    {
        stringstream ss;
        ss << "restart timed out after " << maxTimeout << "s.";
        uxiError(ss.str());
    }
}

/*-h- VOID do_start ()
 *  
 *     do_start finishes parsing and executing a start command.
 */
VOID do_start()
{
    bool wait = true;
  
  loops = 1;
  interval = 0;

    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("start");
      else
	{
            fprintf(stdout, "start [-ntimes <loop count> [-wait <seconds>]]\n");
            fprintf(stdout, "      [-nowait]");
            fprintf(stdout, "\n");
	}
      return;
    }

  COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
      // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (!strcmp(tkn_cur_tok.str, "-n") || !strncmp(tkn_cur_tok.str, "-ntimes", strlen(tkn_cur_tok.str)))
	{
	  // The next argument MUST be number of times to loop
            tkn_need(TKN_INT);
	  loops = tkn_cur_tok.vals.intval;
	  if (loops < 1)
	    loops = 1;
	  loop_counter = 0;
            tp_looping               = true;
        }
        else if (!strncmp(tkn_cur_tok.str, "-wait", strlen(tkn_cur_tok.str)))
	{
	  // The next argument MUST be number of whole seconds to wait
            tkn_need(TKN_INT);
	  interval = tkn_cur_tok.vals.intval;
            if (!wait)
                cexerr(CEX_NOWAIT_NOT_ALLOWED,
                       "No-wait with wait interval not available.");
            wait = true;
        }
        else if (!strncmp(tkn_cur_tok.str, "-nowait", strlen(tkn_cur_tok.str)))
        {
            if (interval)
                cexerr(CEX_NOWAIT_NOT_ALLOWED,
                       "No-wait with wait interval not available.");
            wait = false;
        }
        else
            badopt(tkn_cur_tok.str);

        tkn_typ = tkn_get();
    }

    // Do not execute if we are testing syntax only
    if (Env.syntax_check)
        return;

    start_program(wait);
}

void start_program(bool wait)
{
    const int  maxExeWait = 600;

    if (!uxiManager->testerServerUp() || !uxiManager->testerSession().IsLoaded())
    {
        uxiError("There is no program loaded.\n");
        return;
    }
    else
    {
      if (tp_looping)
	{
	  for (loop_counter = 0; loop_counter < loops; loop_counter++)
 	     {
                bool ready = false;
                printf("Looping (%d/%d)\n", loop_counter + 1, loops);
                try
                {
                    stateCallback->clearFlag(StateCallbackFlag::ProgramReady);
                    uxiManager->programSession().Start();
                    ready = stateCallback->waitFor(StateCallbackFlag::ProgramReady,
                                                   maxExeWait);
                }
                catch (std::exception& e)
                {
                    cout << "Problem starting program " << e.what() << "\n";
                    break;
                }
                if (!ready)
                {
                    cout << "Program execution not completed in max timeout of "
                         << maxExeWait << "s\n";
                    break;
                }
                if (interval)
                {
                    if (Env.debug)
                        printf("Waiting %ld seconds...\n", interval);
                    sleep((unsigned int)interval);
                }
            }
            loop_counter = loops = 0;
            tp_looping           = false;
        }
        else
        {
            bool problem = false;
            bool ready   = !wait;
            try
            {
                stateCallback->clearFlag(StateCallbackFlag::ProgramReady);
                uxiManager->programSession().Start();
            }
            catch (std::exception& e)
            {
                cout << "Problem starting program " << e.what() << "\n";
                problem = true;
            }
            if (!problem && !ready)
            {
                ready = stateCallback->waitFor(StateCallbackFlag::ProgramReady,
                                               maxExeWait);
                if (!ready)
                {
                    cout << "Program execution not completed in max timeout of " << maxExeWait
                     << "s\n";
                }
            }
        }
    }
    // TODO...does UXI support this in any way?
    //   // message for halt/fault is a notification, not an error
    //   if ( stat == PROGRAM_HALTED ||stat == PROGRAM_FAULTED ||
    //            stat == EVXA::PROGRAM_NOT_READY || stat ==
    //            EVXA::NO_PROGRAM_LOADED )
    //     {
    //       fprintf(stderr,"CEX: start: %s\n",
    //       programControl->getStatusBuffer());
    //       check_status(programControl->getStatus(), "%s", ""); // No additional
    //       message, use null string
    //     }
    //   else if ( programControl->returnExitCode(NO) != EVXA::OK )
    //     {
    //       check_status(programControl->returnExitCode(NO), "%s",
    // 		   dsp_status_msg( programControl->returnExitCode(YES) ) );
    //     }
    //   else
    //     check_status(programControl->getStatus(), "%s", "");

  // Now, if there is a wait interval specified, we wait!
  if (interval)
    {
        // changed this from printing an int, to a long int to avoid the compiler
        // warnings
        if (Env.debug)
            printf("Waiting %ld seconds...\n", interval);
        sleep((unsigned int)interval);
    }
}

void loadingRnewingProgram(const char* the_pgm, bool the_display,
                           bool the_create) //, const std::string& tpraFile)
{
   const char* pgm  = the_pgm;
    if (the_pgm == NULL)
        pgm = "";

   const char* load = "loading";
    if (the_create)
   {
      load = "creating";
        if (the_pgm == NULL)
            pgm = "Untitled";
   }

   const char* with = "with";
    vector<string>      utlrtArgs;
    if (!the_display)
    {
        with = "without";
        utlrtArgs.push_back("-noGUI");
    }

    fprintf(stdout,
            "CEX: Program %s is %s %s display.\n"
            " This may take a few moments....\n",
            pgm, load, with);

   if (skip_pattern_load)
        utlrtArgs.push_back("-nopattern");

    try
    {
        // Might eventually need a NewProgram, but not implemented yet
        // and there is a check before this function to rule out getting here with
        // create
        if (!the_create)
            uxiManager->testerSession().LoadProgram(pgm, utlrtArgs);
    }
    catch (std::exception& e)
    {
        uxiError(string("Could not ") + (the_create ? "create" : "load") + " program");
        return;
    }

    while (!uxiManager->testerServerUp())
    {
        usleep(100000);
    }
    while (!uxiManager->testerSession().IsLoaded())
    {
        usleep(100000);
    }

    fprintf(stdout, "CEX: Loaded program %s.\n",
            uxiManager->testerSession().GetProgramName().c_str());
}

/*-h- VOID do_load ()
 *  
 *     do_load finishes parsing and executing a load program command.
 */
VOID do_load()
    {
    if (Env.debug) 
        printf("do_load() begin\n");
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("load");
        else
        {
            fprintf(stdout, "load <program name> [-display]");
            fprintf(stdout, "\n");
            }
        return;
        }

    BOOL    pgm_found = NO;
    BOOL    display = NO;
    BOOL    create = NO;
    TEXT    pgm[CANONICAL_LEN] = ""; // see include/paths.h for reason for size

    // if (Env.debug)
    //     cout << "Env.tpraFile = " << Env.tpraFile << endl;

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        if (Env.debug)
            cout << "do_load() check_arg " << tkn_cur_tok.str << endl;
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);

        if (strcmp(tkn_cur_tok.str, "-display") == 0)
	    {
	    display = YES;
	    }

        else if (strcmp(tkn_cur_tok.str, "-new") == 0)
        {
            uxiError("-new option is currently not supported");
            return;
        }
        else if (!strncmp(tkn_cur_tok.str, "-nowait", strlen(tkn_cur_tok.str)))
        {
            Env.wait = NO;
        }

        else
        {
            if (pgm_found)
            {
                cexerr(CEX_TOO_MANY_ARGS,
                       "Multiple program names found, '%s' and '%s'.\n", pgm,
                       tkn_cur_tok.str);
            }
            strcpy(pgm, tkn_cur_tok.str);
            pgm_found = YES;
            }

        tkn_typ = tkn_get();
        }

    if (!pgm_found && !create)
        cexerr(CEX_NO_PGMNAME, CEX_NO_PGMNAME_M);

    // Do not execute if we are testing syntax only
    if (Env.syntax_check)
        return;
    // Is a program already loaded?
    if (Env.debug) 
        printf("do_load() calling IsLoaded\n");

    if (uxiManager->testerServerUp() && uxiManager->testerSession().IsLoaded())
	{
        uxiError(string("Another program ") + uxiManager->testerSession().GetProgramName() + " is already loaded.\n");
        return;
    }
    else
    {
        // Check to see if pgm is absolute path. If there is, leave it
        // alone, otherwise append
        //   the program name to the working directory pathname.
        if (!create && (strchr(pgm, '/') != pgm))
        {
            char* tempstring;
	    tempstring = getcwd(NULL, BUFSIZ);
	    strcat(tempstring, "/");
	    strcat(tempstring, pgm);
	    strcpy(pgm, tempstring);
            // free tempstring
            free(tempstring);
	    }
	    
            if (Env.debug) 
            printf("do_load() calling loadingRnewingProgram\n");
        stateCallback->clear();
        loadingRnewingProgram((pgm_found ? pgm : NULL),
                              display, create);
                              //,Env.tpraFile);
	}
    }

/*-h- VOID do_unload ()
 *  
 *     do_unload finishes parsing and executing an unload program command.
 */
VOID do_unload()
    {
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("unload");
        else
        {
            fprintf(stdout, "unload [-wait <seconds> | -nowait] [-dontsave]");
            fprintf(stdout, "\n");
        }
        return;
    }

    bool      waitTimeSet = false;
    bool      wait = true;
    int       waitTime = 600; // max wait time 10mins
    boolean dontSave = FALSE;

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
      // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);

        if (!strncmp(tkn_cur_tok.str, "-nowait", strlen(tkn_cur_tok.str)))
            {
            if (waitTimeSet)
                cexerr(CEX_NOWAIT_NOT_ALLOWED,
                       "No-wait with wait interval not available.");
            wait = false;
        }
        else if (!strncmp(tkn_cur_tok.str, "-wait", strlen(tkn_cur_tok.str)))
        {
            if (!wait)
                cexerr(CEX_NOWAIT_NOT_ALLOWED,
                       "No-wait with wait interval not available.");
            wait = true;
            tkn_need(TKN_INT);
            waitTime = tkn_cur_tok.vals.intval;
            if (waitTime < 0)
                cexerr(CEX_ILL_VAL, "Invalid wait time (%d).", waitTime);
            }
        // TODO Uxi has no save option...it's always dontsave
        else if (!strncmp(tkn_cur_tok.str, "-dontsave", strlen(tkn_cur_tok.str)))
            dontSave = TRUE;
        else
            badopt(tkn_cur_tok.str);

        tkn_typ = tkn_get();
        }

  // Do not execute if we are testing syntax only
    if (Env.syntax_check)
        return;

    try
    {
        // Is a program already loaded?
        if (uxiManager->testerServerUp() && uxiManager->testerSession().IsLoaded())
        {
            bool   unloaded = !wait; // nowait will be considered unloaded if API completes
            string pgm;
            try
            {
                pgm = uxiManager->testerSession().GetProgramName();
                fprintf(
                    stdout,
                    "CEX: Program %s is unloading. This may take a few moments....\n",
                    pgm.c_str());
                stateCallback->clearFlag(StateCallbackFlag::ProgramUnloaded);
                uxiManager->programSession().Unload();
                if (!unloaded)
                    unloaded = stateCallback->waitFor(StateCallbackFlag::ProgramUnloaded,
                                                      waitTime);
            }
            catch (std::exception& e)
            {
                uxiError("Can't unload program");
                return;
            }
            if (unloaded)
                cout << "CEX: Unloaded program " << pgm << ".\n";
            else
            {
                uxiError("Timeout while waiting to unload program.\n");
            }
        }
        else
        {
            uxiError("There is no program loaded.\n");
            return;
        }
    }
    catch (std::exception& e)
    {
        uxiError("Could not tell if program is loaded. Server error.");
        return;
    }
}

/*-h- VOID do_stop_session ()
 *  
 *     do_stop_session terminates the current program session
 */
VOID do_stop_session()
    {
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("stop_session");
        else
            {
            fprintf(stdout, "stop_session [-wait <seconds>]");
            fprintf(stdout, "\n");
            }
        return;
        }

    const int minWaitTime = 10; 
    int waitTime          = 60;

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
      // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);

        if (!strncmp(tkn_cur_tok.str, "-wait", strlen(tkn_cur_tok.str)))
            {
            tkn_need(TKN_INT);
            waitTime = tkn_cur_tok.vals.intval;
            if (waitTime < minWaitTime)
                cexerr(CEX_ILL_VAL,
                       "Invalid wait time (%d). Minimum allowable wait time is %d.",
                       waitTime, minWaitTime);
        }
        else
            badopt(tkn_cur_tok.str);

        tkn_typ = tkn_get();
    }

    // Do not execute if we are testing syntax only
    if (Env.syntax_check)
        return;

    if (!uxiManager->testerServerUp()) {
        return;
    }

    // Get program name first.  The program name will be available when it is
    // completely loaded into the tester
    string prog_name = uxiManager->testerSession().GetProgramName();
    // char*       ltx_path  = (char*)ltx_transform_path("/opt/ltx/ltx_os");
    STS sts;

    if (!uxiManager->testerSession().IsLoaded()) // case 1: program not loaded
	{
        fprintf(stderr, "CEX Error: There is no program loaded.\n");
        //log_event(Env.ltx_tester, "stop", "session", "No program loaded", ltx_path, &sts);
        if (!sts.ok())
            fprintf(stderr,
                    "CEX: stop_session: failed to log No_program_loaded event\n");
        uxiError("");
    }
    else if (prog_name.empty()) // case 2: program is being loaded (Not sure UXI catches this)
    {
        char       result_buf[MAXLINELEN];
        bool aborted = false;
        try {
            stateCallback->clearFlag(StateCallbackFlag::ProgramLoadAborted);
            uxiManager->programSession().AbortLoad();
            aborted = stateCallback->waitFor(StateCallbackFlag::ProgramLoadAborted, waitTime);
            if (aborted)
                sprintf(result_buf, "successfully");
            else
                sprintf(result_buf, "timed out after %d seconds", waitTime);
        }
        catch (std::exception &e) {
            sprintf(result_buf, "failed: %s", e.what());
        }

        // log the unload event in tester archive
        //log_event(Env.ltx_tester, "abort", "forced", result_buf, ltx_path, &sts);
        if (!sts.ok())
            fprintf(stderr, "CEX: stop_session: failed to log abort event\n");

        if (aborted)
        fprintf(stdout, "CEX: Aborted program load.\n");
        else
        {
            uxiError("");
            return;
        }
        }
    // More cases to consider:
    // 3. program is running
    // 4. program is at an envision/cadence breakpoint
    // 5. program is halted at an envision/cadence fault
    // 6. program is being unloaded
    // 7. program is halted at user input (prompt)
    // 8. program is overlaying
    else // there must be a program loaded in the tester
        {
        fprintf(stdout,
                "CEX: Program %s is unloading. This may take a few moments....\n",
                prog_name.c_str());
        char       result_buf[MAXLINELEN];
        bool unloaded = false;
        try {
            stateCallback->clearFlag(StateCallbackFlag::ProgramUnloaded);
            uxiManager->programSession().Unload();
            unloaded = stateCallback->waitFor(StateCallbackFlag::ProgramUnloaded, waitTime);
            if (unloaded)
                sprintf(result_buf, "successfully");
            else
                sprintf(result_buf, "timed out after %d seconds", waitTime);
        }
        catch (std::exception &e) {
            sprintf(result_buf, "failed: %s", e.what());
        }

        // log the unload event in tester archive
        ///log_event(Env.ltx_tester, "unload", "forced", result_buf, ltx_path, &sts);
        if (!sts.ok())
            fprintf(stderr, "CEX: stop_session: failed to log unload event\n");

        if (unloaded)
            fprintf(stdout, "CEX: Unloaded program %s.\n", prog_name.c_str());
        else
        {
            uxiError("Can't unload program.");
            return;
        }
    }
}
            
/*-h- VOID do_save_as ()
 *  
 *     do_save_as saves the loaded program to the given filename.
 */
VOID do_save_as()
    {
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("saveas");
        else
        {
            fprintf(stdout, "save_as <program name>");
            fprintf(stdout, "\n");
            }
        return;
        }

    BOOL    pgm_found = NO;
    TEXT    pgm[CANONICAL_LEN]; // see include/paths.h for reason for size

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
      // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);

        if (!strncmp(tkn_cur_tok.str, "-nowait", strlen(tkn_cur_tok.str)))
            {
            Env.wait = NO;
            }
        else
            {
            if (pgm_found)
                {
                cexerr(CEX_TOO_MANY_ARGS,
                       "Multiple program names found, '%s' and '%s'.\n", pgm,
                       tkn_cur_tok.str);
            }
            strcpy(pgm, tkn_cur_tok.str);
            pgm_found = YES;
            }

        tkn_typ = tkn_get();
        }

    if (!pgm_found)
        cexerr(CEX_NO_PGMNAME, CEX_NO_PGMNAME_M);

  // Do not execute if we are testing syntax only
    if (Env.syntax_check)
        return;

    if (!isProgramLoaded())
    {
        return;
    }
    else 
	{
        try {
            uxiManager->programSession().Save(pgm, true);
        }
        catch (std::exception &e) {
            stringstream ss;
            ss << "Can't save_as program '" << pgm << "': " << e.what();
            uxiError(ss.str());
            return;
        }

	fprintf(stdout, "CEX: Program was saved as %s.\n", pgm);
    }
}

int addDlogToFile(const char* datalogger_name, const char* fileName)
{
    const int faultIdx = -1;
    // need to find an empty dlog, add it
    stringstream ss;
    ss << "Could not add the client " << fileName << ". ";
    vector<string> dlogMethods;
    try {
        dlogMethods = uxiManager->datalogManager().GetDatalogMethods();
    }
    catch(std::exception &e) {
        uxiError(ss.str() + e.what());
        return faultIdx;
    }
    if (find(dlogMethods.begin(), dlogMethods.end(), string(datalogger_name)) == dlogMethods.end())
    {
        uxiError(ss.str() + datalogger_name + " is not a valid Datalog method.");
        return faultIdx;
    }
    int idx = findDlogMatchOrAvlIndex(datalogger_name);
    if (idx < 0)
    {
        uxiError(ss.str() + "No available dlogs.\n");
        return faultIdx;
    }
    try {
        uxiManager->datalogManager().SetEnable(idx, "Dlog:FilterOn");
        uxiManager->datalogManager().SetMode(idx, DatalogMode::Immediate);
        uxiManager->datalogManager().SetType(idx, DatalogType::Production);
        uxiManager->datalogManager().SetMethod(idx, datalogger_name);
        uxiManager->datalogManager().SetFileDestination(idx, fileName);
    }
    catch (std::exception &e) {
        uxiError(ss.str() + e.what());
        return faultIdx;
    }

    // TODO, do I need to enable idx in the IOstream for a file??
    // probably....
    return idx;
}

/*-h- VOID do_dlog_to_file ()
 *
 *  
 */
VOID do_dlog_to_file()
    {

      char        fileName[512];
      char        datalogger_name[512];

    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("dlogtofile");
          else
            {
            fprintf(stdout, "dlog_to_file <dlog_method_name> <file name>");
            fprintf(stdout, "\n");
            }
          return;
        }
      
    if (!isProgramLoaded())
        return;

    COUNT tkn_typ = tkn_get();
    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
        cexerr(CEX_OPTION_ERROR,
               "Missing datalogging method name. (ex. STDFV4_BinaryDL)\n");

    // make sure the argument is in a legal format
    check_arg(tkn_cur_tok.str);

    strcpy(datalogger_name, tkn_cur_tok.str);

    tkn_typ = tkn_get();
    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
        cexerr(CEX_OPTION_ERROR, "Missing file name.\n");

    if (Env.syntax_check)
        return;

    // make sure the argument is in a legal format
    check_arg(tkn_cur_tok.str);

    strcpy(fileName, tkn_cur_tok.str);

    // Check to see if fileName is absolute or starts with an 
    // ExprVar like ${LTXHOME}. If it is, leave it
    // alone, otherwise append
    //   the program name to the working directory pathname.
    if ((strchr(fileName, '/') != fileName) &&
        (strchr(fileName, '$') != fileName))
    {
        char* tempstring;
          tempstring = getcwd(NULL, 128);
          strcat(tempstring, "/");
          strcat(tempstring, fileName);
          strcpy(fileName, tempstring);
        // free tempstring
          free(tempstring);
        }
      
      tkn_typ = tkn_get();

    if (addDlogToFile(datalogger_name, fileName) >= 0)
        fprintf(stdout, "CEX: File client %s has been added.\n", fileName);
    }

/*-h- VOID do_dlog_to_printer ()
 *
 *  
 */
VOID do_dlog_to_printer()
    {
#if DEPRECATED_IN_UXI
    if (Env.help)
        cout << "dlog_to_printer - NO LONGER SUPPORTED\n";
    else
        uxiError("dlog_to_printer is not supported");
#else
      char printerName[512];
      char datalogger_name[512];
    // char flush_type[512];
    // EV_IO_FLUSH flush = DFLT_FLUSH;

    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("dlogtoprinter");
        else
        {
            fprintf(stdout, "dlog_to_printer <dlog_method_name> <printer name> -f "
                            "<flush type>");
            fprintf(stdout, "\n");
        }
        return;
    }

    if (!programControl->isProgramLoaded())
    {
        fprintf(stderr, "CEX Error: A program must be loaded.\n");
        check_status(EVXA::NO_PROGRAM_LOADED, "%s", "");
    }

    COUNT tkn_typ = tkn_get();
    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
        cexerr(CEX_OPTION_ERROR, "Missing datalogging method name.\n");
    strcpy(datalogger_name, tkn_cur_tok.str);

    tkn_typ = tkn_get();
    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
        cexerr(CEX_OPTION_ERROR, "Missing printer name.\n");
    strcpy(printerName, tkn_cur_tok.str);

      // Support for streams was removed! We always use End of Test flush type.
      // The streams were specified
    // tkn_typ = tkn_get();
      /* if( tkn_typ != TKN_EOL || tkn_typ != TKN_COMM )
        {
          if(strcmp (tkn_cur_tok.str, "-f") == 0)
            {
              tkn_typ = tkn_get();
              if  ( tkn_typ == TKN_EOL || tkn_typ == TKN_COMM )
                cexerr (CEX_OPTION_ERROR, "Must specify flush type with -f.\n");
              else
                { 
                  // Flush type specified by the user.
                  strcpy (flush_type, tkn_cur_tok.str);          

                  if(strstr(flush_type, "TEST"))
                    flush = EV_IO_FLUSH_TEST;
                  else if(strstr(flush_type, "LOT"))
                    flush = EV_IO_FLUSH_LOT;
                  else if(strstr(flush_type, "DUT"))
                    flush = EV_IO_FLUSH_DUT;
                  else if(strstr(flush_type, "WAFER"))
                    flush = EV_IO_FLUSH_WAFER;
                  else if(strstr(flush_type, "SUMMARY"))
                    flush = EV_IO_FLUSH_SUMMARY;
                }
            }
        }
        */

    if (Env.syntax_check)
	return;     

    programControl->addDlogClient((char*)datalogger_name, (char*)printerName,
                                  EV_IO_TYPE_PRINTER, EV_IO_FLUSH_TEST);
      
    check_status(testHeadConnection->getStatus(),
                 "Could not add the client %s. %s.\n", printerName,
                 testHeadConnection->getStatusBuffer());

    fprintf(stdout, "CEX: Printer client %s has been added.\n", printerName);
#endif
}
                
/*-h-  VOID do_ltxenv ( TEXT **envp )
 *
 *      TEXT **envp  - standard C program environment vector
 *
 *  Print out the values of all LTX and CEX related environment variables.
 *  Variables that are standard but do not begin with "LTX" or "CEX" are
 * "LTX_TESTER" and "HEAD".  They are compared with the "=" so that we don't
 * match on "HEADACHE".
 *
 *  Note:  this routine does not return if only printing help or checking
 * syntax. If it were to return users could become confused because they
 * wouldn't see the syntax check variable set.
 */
VOID do_ltxenv(TEXT** envp)

{
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("ltxenv");
        else
        {
            fprintf(stdout, "ltxenv");
            fprintf(stdout, "\n");
            }
        return;
        }

    int i;

    COUNT tkn_typ = tkn_get();
    if (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        cexerr(CEX_ILL_VAL, "does not accept parameters. Found '%s'.",
               tkn_cur_tok.str);

    for (i = 0; envp[i] != NULL; i++)
    {
        if (!strncmp(envp[i], "LTX_TESTER=", 11) || !strncmp(envp[i], "HEAD=", 5) || !strncmp(envp[i], "LTX", 3) || !strncmp(envp[i], "CEX", 3))
            printf("%s\n", envp[i]);
        }

    return;    
}

/*-h-  VOID do_version ()
 *
 *  Print out version information..
 */
VOID do_version()

{
    static int printed_version_already = NO;

    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("cex_version");
        else
            {
            fprintf(stdout, "cex_version");
            fprintf(stdout, "\n");
            }
        return;
        }

    COUNT tkn_typ = tkn_get();
    if (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        cexerr(CEX_ILL_VAL, "does not accept parameters. Found '%s'.",
               tkn_cur_tok.str);

    if (Env.syntax_check)
        return;

  // Make sure we print version information only once.
    if (!printed_version_already)
        {
        fprintf(stderr, "%s\n", buildInfo());
        printed_version_already = YES;
        }

    return;
}

/*-h-  VOID do_help (  BOOL cex_usage, BOOL released_commands, BOOL
 * internal_commands)
 *
 *      BOOL cex_usage          - if yes general usage info printed (cex
 * switches, and environment variables) BOOL released_commands  - if yes each
 * released command prints its help BOOL internal_commands  - if yes each
 * internal command prints its help
 *
 *  Print help information.
 */
VOID do_help(BOOL cex_usage, BOOL released_commands, BOOL internal_commands)
    {
  // Set the environment variable to YES so that command only print their help
  // message and don't execute.
    BOOL help_was = Env.help;
    Env.help = YES;

    if (cex_usage)
        {
        fprintf(stdout, "\nLTX CEX usage:\n");
        fprintf(stdout, "%4s [-tester <tester name>] [-head(-hd) <head num>]\n",
                rtn);
        //fprintf(stdout, "     [-tpra] <tpra file name>\n"); // DEPRECATED
        fprintf(stdout, "     [-timeout] <seconds>\n");
        fprintf(stdout, "     [-debug] [-dm] [-version] [-syntax_check] [-help]\n");
        fprintf(stdout, "     [-command <command> <arg1> <arg2> ... <argN>]\n");
        fprintf(stdout,
                "\nAny unambiguous abbreviations are allowed for options to the "
                "%4s command\n",
                rtn);
        fprintf(stdout, "itself as well as the commands listed below.\n");
        fprintf(stdout,
                "As an example you may specify: -c, -co, -com ... -command.\n");
        fprintf(
            stdout,
            "\nThe following environment variables are recognized to specify\n");
        fprintf(stdout, "the tester environment:                  \n");
        fprintf(stdout, "    LTX_TESTER=<tester name>   - specify tester\n");
        fprintf(stdout, "    HEAD=<head num>        	 - specify head\n");
        fprintf(stdout, "    LTX_CEX_DEBUG          	 - if set causes "
                        "debugging info to be printed\n");
        fprintf(stdout, "    LTX_CEX_VERSION        	 - if set causes "
                        "version info to be printed\n");
        fprintf(stdout, "    LTX_CEX_SYNTAX_CHECK   	 - if set causes "
                        "syntax to be check, commands are NOT executed\n");
        fprintf(stdout, "    LTX_CEX_TIMEOUT=<secs> 	 - if set causes all "
                        "readback from the tester \n");
        fprintf(stdout, "                                 to fail after waiting "
                        "<secs> seconds.\n");
        fprintf(stdout,
                "                                 <secs> <= 0 is ignored.\n");
    }
    if (released_commands)
    {
        fprintf(stdout, "\nLTX CEX commands:\n");
        fprintf(
            stdout,
            "    (all commands will accept the options -help, -? to get help)\n");
        strcpy(rtn, "add_stream");
        do_add_stream();
        fprintf(stdout, "cex_help\n"); // do not recurse here by calling do_help!
        strcpy(rtn, "cex_version");
        do_version();
        strcpy(rtn, "clear_memories");
        do_clear_memories();
        strcpy(rtn, "close_output");
        do_close_output();
        strcpy(rtn, "cmdf");
        do_cmdf((TEXT**)NULL);
        strcpy(rtn, "del_stream");
        do_del_stream();
        strcpy(rtn, "dlog_to_file");
        do_dlog_to_file();
        strcpy(rtn, "dlog_to_printer");
        do_dlog_to_printer();
        strcpy(rtn, "evx_dfilter");
        do_evx_dfilter();
        strcpy(rtn, "evx_dlog_after_failcount");
        do_evx_dlog_after_failcount();
        strcpy(rtn, "evx_dlog_before_failcount");
        do_evx_dlog_before_failcount();
        strcpy(rtn, "evx_dlog_clear_methods");
        do_evx_dlog_clear_methods();
        strcpy(rtn, "evx_dlog_failcount");
        do_evx_dlog_failcount();
        strcpy(rtn, "evx_dlog_file_destination");
        do_evx_dlog_file_destination();
        strcpy(rtn, "evx_dlog_file_freq");
        do_evx_dlog_file_freq();
        strcpy(rtn, "evx_dlog_methods");
        do_evx_dlog_methods();
        strcpy(rtn, "evx_dlog_sample_rate");
        do_evx_dlog_sample_rate();
        strcpy(rtn, "evx_dlog_testID");
        do_evx_dlog_testID();
        strcpy(rtn, "evx_dlog_type");
        do_evx_dlog_type();
        strcpy(rtn, "evx_summary");
        do_evx_summary();
        strcpy(rtn, "execute_flow");
        do_execute_flow();
        strcpy(rtn, "get_exp");
        do_get_exp();
        strcpy(rtn, "get_head");
        do_get_head();
        strcpy(rtn, "get_lot_info");
        do_get_lot_info();
        strcpy(rtn, "get_lot_retest");
        do_get_lot_retest();
        strcpy(rtn, "get_name");
        do_get_name();
        strcpy(rtn, "get_username");
        do_get_session_owner();
        strcpy(rtn, "get_nic_ltxhome");
        do_get_nic_ltxhome();
        strcpy(rtn, "get_skip_pattern_load");
        do_get_skip_pattern_load();
        strcpy(rtn, "get_stream");
        do_get_stream();
        strcpy(rtn, "get_tester_type");
        do_get_tester_type();
        strcpy(rtn, "head_powered");
        do_is_head_powered();
        strcpy(rtn, "list");
        do_list();
        strcpy(rtn, "list_active_objects");
        do_list_active_objects();
        strcpy(rtn, "list_boards");
        do_get_object_list(ObjectType::ActiveAdapter);
        strcpy(rtn, "list_clients");
        do_list_clients();
        strcpy(rtn, "list_extintf_objects");
        do_list_extintf_objects();
        strcpy(rtn, "list_flows");
        do_get_object_list(ObjectType::ActiveFlow);
        strcpy(rtn, "list_maps");
        do_get_object_list(ObjectType::ActiveBinmap);
        strcpy(rtn, "list_wafers");
        do_get_object_list(ObjectType::ActiveWafer);
        strcpy(rtn, "load");
        do_load();
        strcpy(rtn, "ltxenv");
        do_ltxenv((TEXT**)NULL);
        strcpy(rtn, "nic_build_version");
        do_nic_build_version();
        strcpy(rtn, "output_to_file");
        do_output_to_file();
        strcpy(rtn, "output_to_printer");
        do_output_to_printer();
        strcpy(rtn, "overlay");
        do_overlay();
        strcpy(rtn, "override");
        do_override();
        strcpy(rtn, "power_hdwr");
        do_power_hdwr();
        strcpy(rtn, "printer");
        do_printer();
        strcpy(rtn, "program_loaded");
        do_is_program_loaded();
        strcpy(rtn, "program_load_done");
        do_is_program_load_done();
        strcpy(rtn, "program_state");
        do_program_state();
        strcpy(rtn, "process_status");
        do_process_status();
        strcpy(rtn, "processes_hung");
        do_processes_hung();
        strcpy(rtn, "qa_mode");
        do_set_qa_mode();
        strcpy(rtn, "qa_retest_count");
        do_set_qa_retest_count();
        strcpy(rtn, "reset_program");
        do_reset_program();
        strcpy(rtn, "reset_tester");
        do_reset_tester();
        strcpy(rtn, "restart");
        do_restart();
        strcpy(rtn, "sampling");
        do_set_sampling();
        strcpy(rtn, "save");
        do_save();
        strcpy(rtn, "save_as");
        do_save_as();
        strcpy(rtn, "send_cmd");
        do_send_cmd();
        strcpy(rtn, "set_active_object");
        do_set_active_object();
        strcpy(rtn, "set_extintf_object");
        do_set_extintf_object();
        strcpy(rtn, "set_exp");
        do_set_exp();
        strcpy(rtn, "set_expr");
        do_set_expr();
        strcpy(rtn, "set_lot_info");
        do_set_lot_info();
        strcpy(rtn, "set_lot_retest");
        do_set_lot_retest();
        strcpy(rtn, "set_start_of_lot");
        do_set_start_of_lot();
        strcpy(rtn, "set_end_of_lot");
        do_set_end_of_lot();
        strcpy(rtn, "set_start_of_wafer");
        do_set_start_of_wafer();
        strcpy(rtn, "set_end_of_wafer");
        do_set_end_of_wafer();
        strcpy(rtn, "set_skip_pattern_load");
        do_set_skip_pattern_load();
        strcpy(rtn, "set_stream");
        do_set_stream();
        strcpy(rtn, "skipping");
        do_set_skipping();
        strcpy(rtn, "start");
        do_start();
        strcpy(rtn, "start_profiler");
        do_start_profiler();
        strcpy(rtn, "status");
        do_status();
        strcpy(rtn, "tester_health_dump");
        do_tester_health_dump();
        strcpy(rtn, "tester_state");
        do_tester_state();
        strcpy(rtn, "stop_session");
        do_stop_session();
        strcpy(rtn, "stored_state");
        do_stored_state();
        strcpy(rtn, "timeout");
        do_timeout();
        strcpy(rtn, "total_crashes");
        do_total_crashes();
        strcpy(rtn, "trace");
        do_trace();
        strcpy(rtn, "user_info");
        do_user_info();
        strcpy(rtn, "unload");
        do_unload();
    }

    if (internal_commands)
    {
        fprintf(stdout, "\nLTX CEX internal commands:\n");
        strcpy(rtn, "msg_info");
        do_debugging_info(CMD_DEBUG_MSGS);
        strcpy(rtn, "proc_info");
        do_debugging_info(CMD_DEBUG);
        strcpy(rtn, "sys_p");
        set_tcif_file(TC_SET_SYS_P);
        strcpy(rtn, "user_p");
        set_tcif_file(TC_SET_USER_P);
	strcpy ( rtn, "enable_profiler");
	do_enable_profiler ( );
	strcpy ( rtn, "disable_profiler");
	do_disable_profiler ( );
        }

  // Reset the help to what it was.
    Env.help = help_was;
    return;
    }

/*-h-  VOID give_full_help ( TEXT *command )
 *
 *      TEXT *command - command for which to print full help
 *
 *  Prints full help information to standard output for the given command.
 *  There must be a file with the name of the command in the
 * Env.help_directory . If there isn't, or it is unreadable an error message
 * is printed to standard error.
 */
VOID give_full_help(const char* command)
{
    TEXT filename[MAX_PNAME];
    sprintf(filename, "%s/%s.hlp", LTX_HELP_CEX, command);

    if (Env.debug)
        fprintf(stderr, "Help file is: %s\n", filename);

    FILE* file = fopen(filename, "r");

    if (!file)
    {
        // reset help flag
        Env.help      = FALSE;
        Env.full_help = FALSE;
        unixerr(errno, "Can't open help file '%s'.", filename);
    }

    TEXT* retval;
    TEXT  line[MAXLINELEN];
    while ((retval = fgets(line, MAXLINELEN, file)))
    {
        fprintf(stdout, "%s", line);
    }

    fclose(file);

    return;
}

static TEXT* get_input(TEXT* line, int len, FILE* fp)
    {
    int fd        = fileno(fp);
    int nfds = fd + 1; //LTX_MAX(fd, notify_sd) + 1;

    for (;;) 
        {                               
        fd_set readmask; 
        FD_ZERO(&readmask);
        FD_SET(fd, &readmask);
        //        FD_SET(notify_sd, &readmask);

        int nready = select(nfds, &readmask, NULL, NULL, NULL);
        if (nready < 0)
	    {
            printf("CEX (get_input): select call error: errno = %d\n", errno);
            static TEXT ret[] = {'\0'};
            return ret;
	    }

	// If file input, read it and return
        if (FD_ISSET(fd, &readmask))
	    return fgets(line, len, fp);
        }
    }

/*-h-  VOID do_cmdf ( TEXT **envp)
 *
 *  do_cmdf executes commands from a CEX script file.  The benefit of this is 
 *  that one connection to the tester is made, this is the most time consuming
 *  part of CEX for many commands.  The downside is that this accepts ONLY CEX
 *  commands.  No shell commands may be interspersed!  If you need Unix shell
 *  commands you must write a standard Unix shell script that has CEX commands 
 *  interspersed.
 *
 *  If a file name argument is found the file is opened.  If not, commands are
 *  taken from standard input.  Each line will be read in and broken
 *  into arguments.  process_cmd is then call recursively to execute each
 * command. Command files may also contain the "cmdf" command.
 *
 *  If the -debug option is found, or Env.debug is YES, "debugging" is on.  
 *  The parsed strings are printed before passed to process_cmd.
 *
 *  NOTE:  any command that encounters an error causes the program to exit.
 *  Subsequent commands are discarded.
 */
VOID do_cmdf(TEXT** envp)

{
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("cmdf");
        else
            {
            fprintf(stdout,
                    "cmdf <command file name> [-debug] [-prompt <prompt string>]");
            fprintf(stdout, "\n");
            }
        return;
        }

    TEXT    command_file[MAX_PNAME];
    TEXT    prompt[MAX_PNAME];
    BOOL    is_prompt = NO;
    BOOL    cmdf_found = NO;
    BOOL    debug = Env.debug; // default to whatever the environment says
 
    COUNT tkn_typ = tkn_get();

  // this command takes only "-debug" or the name of a command file
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
      // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);

        if (!strncmp(tkn_cur_tok.str, "-debug", strlen(tkn_cur_tok.str)))
            {
            debug = YES;
            }
        else if (!strncmp(tkn_cur_tok.str, "-prompt", strlen(tkn_cur_tok.str)))
            {
            tkn_need(TKN_STRING);
            strcpy(prompt, tkn_cur_tok.str);
            is_prompt = YES;
            }
        else 
            {     
          // Only one command file name allowed
            if (cmdf_found)
                {
                cexerr(CEX_TOO_MANY_ARGS,
                    "Multiple command file names found, '%s' and '%s'.\n",
                       command_file, tkn_cur_tok.str);
                }
            if (strlen(tkn_cur_tok.str) >= MAX_PNAME)
                {
                cexerr(CEX_LINE_TOO_LONG, "Command file name exceeds %d characters.\n",
                       MAX_PNAME);
            }
            strcpy(command_file, tkn_cur_tok.str);
            cmdf_found = YES;
            }
        tkn_typ = tkn_get();
        }

  // Do not execute if we are testing syntax only
    if (Env.syntax_check)
        return;

    // Save the current command file in case there are several levels of command
    // files. current_cmdf is globally defined at the top of the file and is
    // used in collect_data(0).
    FILE* previous_cmdf = current_cmdf;

    if (!cmdf_found)
        {
        current_cmdf = stdin;
        }
    else
        {

        // Open the command file for reading, look for it in the path if not in
        // cwd try in current working directory
        current_cmdf = fopen(command_file, "r");

      // if that didn't work search through the PATH
        if (!current_cmdf)
            {
            // If not an absolute pathname (begins with / or ~) start searching the
            // PATH
            if (command_file[0] != '/' && command_file[0] != '~')
            {
                TEXT* savepath = getenv("PATH");
                TEXT* path     = (TEXT*)malloc(strlen(savepath) + 1);
                strcpy(path, savepath);

                if (debug)
                    fprintf(stderr, "In %s: PATH is '%s'\n", rtn, path);

                BOOL  done = NO;
                TEXT* directory;
                char* l;
                directory = strtok_r(path, ":", &l);
                while (!done && directory)
                    {
                    TEXT new_name[MAX_PNAME];
                    sprintf(new_name, "%s/%s", directory, command_file);
                    current_cmdf = fopen(new_name, "r");
                    if (current_cmdf)
                        {
                        done = YES;
                        if (debug)
                            fprintf(stderr, "Executing '%s'\n", new_name);
                        }
                    else
                        {
                        directory = strtok_r((char*)NULL, ":", &l);
                        }
                    }
                free(path);
            }
            if (!current_cmdf)
            {
                current_cmdf = previous_cmdf;
                cexerr(CEX_CANT_OPEN_FILE, "Cannot open command file \"%s\"\n",
                       command_file);
                    }
            }
        }
 
  // Process all lines in the file.
 
    TEXT* retval;
    TEXT line[MAXLINELEN];
    INT linecount = 0;

    // If we are prompting AND input if from standard in we want to longjmp back
    // here on error in cexerr, not exit.
    if (is_prompt && (current_cmdf == stdin))
        longjmp_to_cmdf = YES;

    int value = setjmp(environment);

    if (is_prompt && (current_cmdf == stdin))
        {
        fprintf(stdout, "%s", prompt);
        fflush(stdout);
    }

    // Lines are truncated at 1023 characters--fgets() call in get_input() reads
    // n-1 chars. If the last character is not a carriage return it means that
    // the line was truncated.

    while ((retval = get_input(line, MAXLINELEN, current_cmdf)))
        {                                              
        linecount++;
        INT linelen = strlen(line);
        if (line[linelen - 1] != '\n')
            {
            fprintf(stderr,
                    "Error: line %d of file \"%s\" is longer than allowed maximum "
                    "of %d characters.\n",
                    linecount, command_file, MAXLINELEN - 1);
            disconnect_and_exit(-1);
        }

        // If the line is blank or begins with the comment symbol go to the next
        // line We don't need to put the token back because process_cmd sets the
        // line too.
        tkn_set_line(line);
        tkn_typ = tkn_get();
        if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
            continue;

      // If the first token on the line is "quit", "q", or "exit" get out
        if ((current_cmdf == stdin) && (!strcmp("quit", tkn_cur_tok.str) || !strcmp("q", tkn_cur_tok.str) || !strcmp("exit", tkn_cur_tok.str)))
            break;

        if (debug)
        {
            fflush(stdout);
            fprintf(stderr, "Executing Line %d -> %s", linecount, retval);
            fflush(stderr);
            }
 
      // Invoke process_cmd to actually process the command on the line.
        process_cmd(line, envp);

        if (is_prompt && (current_cmdf == stdin))
	  {	    
	    // wait for looping to finish before issuing prompt
	    while (tp_looping) 
                ;
	    
            fprintf(stdout, "%s", prompt);
            fflush(stdout);
	  }
        }
 
    if (current_cmdf != stdin)
        fclose(current_cmdf);
 
  // Reset the current command file to its previous value
    current_cmdf = previous_cmdf;
    return;
}

#if !DEPRECATED_IN_UXI
/*-h-  VOID collect_data ( TEXT *data_file, MEM_STRM &mem_buf )
 *
 *      TEXT *data_file     - name of file to read data commands from, or NULL
 * for standard input MEM_STRM &mem_buf   - memory stream to write collected
 * data to
 *
 *  Collect the data from the input file if supplied else from standard input.
 *
 */
VOID collect_data(TEXT* data_file, MEM_STRM& mem_buf)
{
    STS lcl_status;

    // by the time we get here we have finished parsing the original command
    // line

    // All data will be written to memory as it is read in.  After all data has
    // been read in it will be written to the mailbox.

    // Data directives can come from standard input or from a file according to
    // these rules:
  //    If the name of a data file is passed in and is "-" read from stdin.
    //    If the name of a data file is passed in and NOT is "-" open the file
    //    for reading. If no data file name is passed in and there is currently
    //    a file open from
  //        the do_cmdf() routine use that file.
    //    If no data file name is passed and there is NO file open read from
    //    stdin.

    FILE* inputfile;
    if (data_file)
    {
        if (!strcmp(data_file, "-"))
        {
            inputfile = stdin;
        }
        else
        {
            inputfile = fopen(data_file, "r");
            if (!inputfile)
            {
                unixerr(errno, "Cannot open data file '%s' for reading.", data_file);
            }
        }
    }
    else
    {
        if (current_cmdf)
            {
            inputfile = current_cmdf;
            }
        else
            {
            inputfile = stdin;
            }
        }

    TEXT* retval;
    TEXT line[MAXLINELEN];
    INT linecount = 0;
    COUNT tkn_typ;
    // Lines are truncated at 1023 characters (fgets reads n-1 chars).  If the
    // last character is not the carriage return it means that the line was
    // truncated.
    BOOL done = NO;
    while (!done)
    {
        retval = fgets(line, MAXLINELEN, inputfile);
        linecount++;
        tkn_set_line(line);

        // Get the next token, if it is end of line or comment continue, else put
        // it back
        tkn_typ = tkn_get();
        if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
            continue;
        else
            tkn_back();

        if (tkn_found_id("count"))
        {
            tkn_typ = tkn_get();
            while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
            {
                if (tkn_typ != TKN_INT)
                {
                    tkn_back();
                    tkn_need(TKN_INT);
                }
                mem_buf.write((COUNT)tkn_cur_tok.vals.intval);
                tkn_typ = tkn_get();
            }
        }
        else if (tkn_found_id("done"))
        {
            done = YES;
        }
        else if (tkn_found_id("double"))
        {
            tkn_typ = tkn_get();
            while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
            {
                if (tkn_typ != TKN_REAL)
                {
                    tkn_back();
                    tkn_need(TKN_REAL);
                }
                mem_buf.write((DOUBLE)tkn_cur_tok.vals.realval);
                tkn_typ = tkn_get();
            }
        }
        else if (tkn_found_id("file"))
        {
            tkn_typ = tkn_get();
            while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
            {
                FILE* file_for_data = fopen(tkn_cur_tok.str, "r");
                if (!file_for_data)
                {
                    unixerr(errno, "cannot open data file '%s'", tkn_cur_tok.str);
                }
                // figure out how many bytes in the file by seeking to the end, asking
                // and returning to the beginning.
                if (fseek(file_for_data, 0, SEEK_END))
                    unixerr(errno, "cannot read data file '%s'", tkn_cur_tok.str);
                LCOUNT len = ftell(file_for_data);
                if (len == -1)
                    unixerr(errno, "cannot read data file '%s'", tkn_cur_tok.str);
                if (fseek(file_for_data, 0, SEEK_SET))
                    unixerr(errno, "cannot read data file '%s'", tkn_cur_tok.str);

                // Use the MEM_STRM::write_from_file method to read in the file
                // contents and write them directly to the memory stream
                mem_buf.data_from_file(file_for_data, len, lcl_status);
                if (!lcl_status.ok())
                    unixerr(errno, "cannot read data file '%s'", tkn_cur_tok.str);

                fclose(file_for_data);

                tkn_typ = tkn_get();
            }
        }
        else if (tkn_found_id("float"))
        {
            tkn_typ = tkn_get();
            while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
            {
                if (tkn_typ != TKN_REAL)
                {
                    tkn_back();
                    tkn_need(TKN_REAL);
                }
                mem_buf.write((FLOAT)tkn_cur_tok.vals.realval);
                tkn_typ = tkn_get();
            }
        }
        else if (tkn_found_id("hex"))
        {
            tkn_typ = tkn_get();
            while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
                {
                LCOUNT matched;
                BYTE bytedata;
                LCOUNT data;
                matched = sscanf(tkn_cur_tok.str, "%2lx", (unsigned long*)&data);
                if (matched != 1)
                    { 
                    cexerr(CEX_ILL_VAL, "invalid hex input '%s'.", tkn_cur_tok.str);
                    }
                else
                    {
                    bytedata = (BYTE)data;
                    mem_buf.write_data(&bytedata, sizeof(BYTE), lcl_status);
                    if (!lcl_status.ok())
                        cexerr(CEX_MEMORY_ERROR, "Can't write data.");
                    }
                tkn_typ = tkn_get();
                }
            }
        else if (tkn_found_id("lcount"))
            {
            tkn_typ = tkn_get();
            while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
                {
                if (tkn_typ != TKN_INT)
                    {
                    tkn_back();
                    tkn_need(TKN_INT);
                }
                mem_buf.write((LCOUNT)tkn_cur_tok.vals.intval);
                tkn_typ = tkn_get();
            }
        }
        else if (tkn_found_id("string"))
        {
            tkn_typ = tkn_get();
            while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
            {
                if (*tkn_cur_tok.str == '"')
                    remove_quotes(tkn_cur_tok.str, '"');
                mem_buf.write(tkn_cur_tok.str, walign(strlen(tkn_cur_tok.str) + 1));
                tkn_typ = tkn_get();
            }
        }
        else if (tkn_found_id("tm"))
        {
            tkn_typ = tkn_get();
            while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
            {
                COUNT tmid = tmname_to_tmid(tkn_cur_tok.str);
                if (!tmid) 
                    {
                    cexerr(CEX_ILL_VAL, "Unknown TM name '%s'.", tkn_cur_tok.str);
                    }
                else
                    {
                    mem_buf.write(tmid);
                    }
                tkn_typ = tkn_get();
                }
            }
        else if (tkn_found_id("cmd"))
            {
            tkn_typ = tkn_get();
            while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
                {
                WORD command = dsp_cmd_val(tkn_cur_tok.str);
        
                if (!command) 
                    {
                    cexerr(CEX_ILL_VAL, "Unknown command '%s'.", tkn_cur_tok.str);
                    }
                else
                    {
                    mem_buf.write(command);
                    }
                tkn_typ = tkn_get();
                }
            }
        else
            {
          // not a recognized data type
            cexerr(CEX_ILL_VAL, "Unknown data type '%s'.", tkn_cur_tok.str);
            }
        }        
}
#endif

/*-h-  do_send_cmd ()
 *
 *  Process the send_cmd command.
 */
VOID do_send_cmd()
{
#if DEPRECATED_IN_UXI
    if (Env.help)
        cout << "send_cmd - NO LONGER SUPPORTED\n";
    else
        uxiError("send_cmd is not supported");
#else
    TEXT*       data_file = NULL; // if data is to be read from a file will point to file name
    const char* usage     = "send_cmd <destination(integer)> <command(string)> "
                        "<status(string)> [-verbose] [-data]";
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("send_cmd");
        else
        {
            fprintf(stdout, "%s\n", usage);
            fprintf(stdout, "              count <count value(s)>\n");
            fprintf(stdout, "              done\n");
            fprintf(stdout, "              double <double value(s)>\n");
            fprintf(stdout, "              file <data file name>\n");
            fprintf(stdout, "              float <float value(s)>\n");
            fprintf(stdout, "              hex <bytes of hex data>\n");
            fprintf(stdout, "              lcount <lcount value(s)>\n");
            fprintf(stdout, "              string <string or quoted string)>\n");
            fprintf(stdout, "              tm <tm by name>\n");
            fprintf(stdout, "              cmd <known command>\n");
            }
        return;
        }

    BOOL verbose    = NO;
    BOOL data       = NO;

    WORD  dest;
    WORD  cmd;
    LWORD cmdsts;

  // Reset the tokenizing delimiters so that all characters may be in the
    // command and status strings.  Among other things this allows users to use
    // [q], [f], etc.
    tkn_set_delims("", 0);

  // The destination must be first and an integer
    COUNT tkn_typ = tkn_get();
    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
    {
        cexerr(CEX_ILL_VAL, "requires an integer destination.\n%s", usage);
        }

    if (tkn_typ != TKN_INT)
        cexerr(CEX_ILL_VAL,
               "requires an integer destination, found '%s' instead.\n%s",
            tkn_cur_tok.str, usage);
    dest = (WORD)tkn_cur_tok.vals.intval;

  // Second must be a string or quoted string that is the command    
    tkn_typ = tkn_get();
    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
    {
        cexerr(CEX_ILL_VAL,
               "requires the name of a command or the decimal equivalent.\n%s",
               usage);
    }

    if (tkn_typ == TKN_ID)
    {
        if (*tkn_cur_tok.str == '\'')
            {
          // if it is a quoted string then it should be a number
            remove_quotes(tkn_cur_tok.str, '\'');
            cmd = (WORD)atoi(tkn_cur_tok.str); // if the quoted item is not
            }                                      // a number atoi returns 0
        else
            {
            cmd = dsp_cmd_val(tkn_cur_tok.str);
            }
        if (!cmd)
            {
            cexerr(CEX_ILL_VAL, "Unknown command '%s'", tkn_cur_tok.str);
        }
    }
    else if (tkn_typ == TKN_INT)
        {
        cmd = (WORD)tkn_cur_tok.vals.intval;
        }
    else
        {
        cexerr(CEX_ILL_VAL,
               "requires the name of a command or the decimal equivalent, found "
               "'%s' instead.\n%s",
            tkn_cur_tok.str, usage);
        }            

  // Third must come the status string.
    tkn_typ = tkn_get();
    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
    {
        cexerr(CEX_ILL_VAL, "requires the status text.\n%s", usage);
        }

  // the whole translation is done by dsp_status_val
    cmdsts = dsp_status_val(tkn_cur_tok.str);
    if (cmdsts == STS_BAD_STS)
        {
        cexerr(CEX_ILL_VAL, "Bad status '%s'", tkn_cur_tok.str);
        }

  // Accept -quiet (don't document) to be back compatible with minibug
    tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
        if (!strncmp(tkn_cur_tok.str, "-data", strlen(tkn_cur_tok.str)))
            data = YES;
        else if (!strncmp(tkn_cur_tok.str, "-quiet", strlen(tkn_cur_tok.str)))
            verbose = NO;
        else if (!strncmp(tkn_cur_tok.str, "-verbose", strlen(tkn_cur_tok.str)))
            verbose = YES;
        else
            {
          // If there is one more parameter and data is requested assume that this
            // parameter is the name of file containing data.  If no data this is
            // extra.
            if (data)
                {
                data_file = tkn_cur_tok.str;
                }
            else
                {
                cexerr(CEX_ILL_VAL, "Unknown parameter: '%s'", tkn_cur_tok.str);
                }
            }
        tkn_typ = tkn_get();
        }

    STS sts;
    // The data will be read into a local memory buffer so we don't have to
    // start sending it until we know all the data is good.
    MEM_STRM mem_buf(sts);
    if (!sts.ok())
        cexerr(CEX_MEMORY_ERROR, "Cannot allocate memory to hold data in send_cmd");

    // Collect data if specified, any errors in the input will cause the program
    // to exit, so if we return the data is good and can be sent.
    if (data)
    {
        collect_data(data_file, mem_buf);
    }

    // Do not execute if we are testing syntax only
    if (Env.syntax_check)
        return;

    VOID* bufptr = mem_buf.data_to_buffer(sts);
    if (!sts.ok())
        cexerr(CEX_MEMORY_ERROR, "Can't write data: %s.", sts.msg());

    testHeadConnection->sendCmd(dest, cmd, DSP_OK, bufptr, (int)mem_buf.length(),
                                NO);
    check_status(testHeadConnection->getStatus(), "Can't write data: %s",
                 testHeadConnection->getStatusBuffer());

    free(bufptr);

    // Restore the original delimiter set
    tkn_set_delims(", [ ] <: :>", CEX_COMMA, CEX_LEFT_SET, CEX_RIGHT_SET,
                   CEX_LEFT_LIST, CEX_RIGHT_LIST);

    return;
#endif
}

/*-h-  void do_nic_build_version()
 *
 *  Outputs the build_version information of the NIC.
 */
void do_nic_build_version()
    {
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("nic_build_version");
        else
            {
            fprintf(stdout, "nic_build_version");
            fprintf(stdout, "\n");
            }
        return;
        }

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);

        if (strcmp(tkn_cur_tok.str, "-s") != 0)
            badopt(tkn_cur_tok.str);

        tkn_typ = tkn_get();
    }

    // Do not execute if we are testing syntax only
    if (Env.syntax_check)
    {
        return;
    }

    if (!uxiManager->testerServerUp())
        uxiError("Can't get nic_build_version: Server not up.");
    else
    {
        string rev;
        try {
            rev = uxiManager->testerSession().GetReleaseName();
        }
        catch (std::exception &e) {
            uxiError(string("Can't get nic_build_version: ") + e.what());
            return;
        }
        printf("CEX: The nic build version is: %s\n", rev.c_str());
    }
}

/*-h- VOID do_list_clients()
 *
 * Lists all of the current client information. This includes
 * the name and type of client, and also all streams directed
 * to that client.
 *
 */
VOID do_list_clients()
{
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("listclients");
        else
            {
            fprintf(stdout, "list_clients");
            fprintf(stdout, "\n");
            }
        return;
        }

    COUNT tkn_typ = tkn_get();

    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (!strcmp(tkn_cur_tok.str, "-s"))
        {
        }
        else
            badopt(tkn_cur_tok.str);
        tkn_typ = tkn_get();
    }

    if (Env.syntax_check)
        return;

    if (!uxiManager->testerServerUp())
    {
        uxiError("Server not up.");
        return;
    }

    vector<IOStreamSetup> iosSetups;
    try {
        iosSetups = uxiManager->iostreamManager().GetClients();
    }
    catch (std::exception &e) {
        uxiError(string("Could not get Client information\n. ") + e.what());
        return;
    }

    // Prints out the top line of the display if there are clients
    if (iosSetups.size() > 0)
	{
	fprintf(stdout, "\n");
	fprintf(stdout, "        Client Name");
        fprintf(stdout, "         Io Type");
	fprintf(stdout, "      Flush Type");
	fprintf(stdout, "      Streams\n");
	for (int v = 0; v < 80; v++)
	    fprintf(stdout, "-");
	fprintf(stdout, "\n");

    // If there are clients this is the loop in which each is parsed
    for (auto &client: iosSetups)
	{
	// Prints out the formated table information for a single client.
        fprintf(stdout, "%s\n", client.name.c_str());
        auto ioType  = mask_to_ioType(client.type);     // Get the string value for the output
        fprintf(stdout, "%28s%-13s", " ", ioType);
        // TODO What should this be? Uxi doesn't specify 
        string ioFlush("None"); // mask_to_flushType(io_flush); // Get the string value for the output
        fprintf(stdout, "%-16s", ioFlush.c_str());
        if (client.streams.empty())
            fprintf(stdout, "%-20s\n", "No streams\n");
        else
        {
            unsigned idx = 0;
            fprintf(stdout, "%-20s\n", convert_to_string(client.streams[idx]));
            ++idx;
            for ( ; idx < client.streams.size(); ++idx)
            {
                for (int y = 0; y < 57; y++)
			    fprintf(stdout, " ");
                fprintf(stdout, "%-20s\n", convert_to_string(client.streams[idx]));
            }
            fprintf(stdout, "\n");
        }

	}

    // No clients, no output
    }
    else
	fprintf(stdout, "CEX: There are currently no clients.\n");
}

/*-h- VOID do_add_stream()
 *
 * Adds a stream to a given client
 *
 */
VOID do_add_stream()
{
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("addstream");
        else
            {
            fprintf(stdout, "add_stream <client name> <stream name>");
            fprintf(stdout, "\n");
            }
        return;
        }

    BOOL        clientStream = NO, found = NO, falseStream = NO;
    char        myClientName[512];
    char        myClientStream[512];
    char        clientName[512];      // Holds the string for the Clients name

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (clientStream)
            cexerr(CEX_TOO_MANY_ARGS, "Multiple stream names found, '%s' and '%s'.\n",
                   myClientStream, tkn_cur_tok.str);

        strcpy(myClientName, tkn_cur_tok.str);
        tkn_typ = tkn_get();
        if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
            cexerr(CEX_OPTION_ERROR, "Missing stream name.\n");
        else
        {
            check_arg(tkn_cur_tok.str);
            strcpy(myClientStream, tkn_cur_tok.str);
            clientStream = YES;
            tkn_typ      = tkn_get();
        }
    }
    if (!clientStream)
        cexerr(CEX_OPTION_ERROR, "Missing client name.\n");

    // Do not execute if we are testing syntax only
    else if (Env.syntax_check)
        return;

    else
    {
        vector<IOStreamSetup> clients;
        try
        {
            clients = uxiManager->iostreamManager().GetClients();
        }
        catch (std::exception& e)
        {
            uxiError("Could not get the number of Clients.\n");
            return;
        }

        if (clients.empty())
        {
            uxiError("There are no clients currently connected.\n");
            return;
        }
        else
        {
            for (auto& client : clients)
            {
                if (strcmp(client.name.c_str(), myClientName) == 0)
                {
                    found            = YES;
                    if (addStream(myClientStream, client.streams))
                    {
                        try
                        {
                            uxiManager->iostreamManager().SetStreams(client.name, client.type, client.streams);
                        }
                        catch (std::exception& e)
                        {
                            uxiError(std::string("Could not add streams. ") + e.what());
                            return;
                        }
                        fprintf(stdout, "CEX: Stream %s was added to the client %s.\n",
                                myClientStream, myClientName);
                    }
                }
            }
            if (!found)
            {
                stringstream ss;
                ss << "Client " << myClientName << " is nonexistent.\n";
                uxiError(ss.str(), false);
                return;
            }
        }
    }
}

/*-h- VOID do_del_stream()
 *
 * Deletes a stream to a given client
 *
 */
VOID do_del_stream()
{
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("delstream");
        else
            {
            fprintf(stdout, "del_stream <client name> <stream name>");
            fprintf(stdout, "\n");
            }
        return;
        }

    BOOL        clientStream = NO, found = NO;
    char        myClientName[512];
    char        myClientStream[50];

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (clientStream)
            cexerr(CEX_TOO_MANY_ARGS, "Multiple stream names found, '%s' and '%s'.\n",
                   myClientStream, tkn_cur_tok.str);

        strcpy(myClientName, tkn_cur_tok.str);
        tkn_typ = tkn_get();
        if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
            cexerr(CEX_OPTION_ERROR, "Missing stream name.\n");
        else
        {
            check_arg(tkn_cur_tok.str);
            strcpy(myClientStream, tkn_cur_tok.str);
            clientStream = YES;
            tkn_typ      = tkn_get();
        }
    }

    if (!clientStream)
        cexerr(CEX_OPTION_ERROR, "Missing client name.\n");

    else if (Env.syntax_check)
        return;

    if (!uxiManager->testerServerUp())
    {
        uxiError("Server not up.");
        return;
    }

    vector<IOStreamSetup> clients;
    try {
        clients = uxiManager->iostreamManager().GetClients();
    }
    catch (std::exception &e) {
        uxiError (string("Could not get the number of Clients. ") + e.what());
        return;
    }

    if (clients.empty())
    {
        fprintf(stdout, "CEX Error: There are no clients currently connected.\n");
        return;
    }

    for (auto &client: clients)
    {
        if (strcmp(client.name.c_str(), myClientName) == 0)
        {
            found = YES;
            if (strcmp(myClientStream, "bootup") == 0)
                delStream(client.streams, StreamType::Bootup);
            else if (strcmp(myClientStream, "character") == 0)
                delStream(client.streams, StreamType::Characterization);
            else if (strcmp(myClientStream, "evdlog") == 0)
                delStream(client.streams, StreamType::Datalog);
            else if (strcmp(myClientStream, "hwtool") == 0)
                delStream(client.streams, StreamType::HardwareTool);
            else if (strcmp(myClientStream, "stderr") == 0)
                delStream(client.streams, StreamType::Stderr);
            else if (strcmp(myClientStream, "stdin") == 0)
                delStream(client.streams, StreamType::Stdin);
            else if (strcmp(myClientStream, "stdout") == 0)
                delStream(client.streams, StreamType::Stdout);
            else if (strcmp(myClientStream, "sum") == 0)
                delStream(client.streams, StreamType::Summary);
            else if (strcmp(myClientStream, "wmap") == 0)
                delStream(client.streams, StreamType::Wafermap);
            else if (strcmp(myClientStream, "dluser0") == 0)
                delStream(client.streams, StreamType::UserDatalog0);
            else if (strcmp(myClientStream, "dluser1") == 0)
                delStream(client.streams, StreamType::UserDatalog1);
            else if (strcmp(myClientStream, "dluser2") == 0)
                delStream(client.streams, StreamType::UserDatalog2);
            else if (strcmp(myClientStream, "dluser3") == 0)
                delStream(client.streams, StreamType::UserDatalog3);
            else if (strcmp(myClientStream, "dluser4") == 0)
                delStream(client.streams, StreamType::UserDatalog4);
            else if (strcmp(myClientStream, "dluser5") == 0)
                delStream(client.streams, StreamType::UserDatalog5);
            else if (strcmp(myClientStream, "dluser6") == 0)
                delStream(client.streams, StreamType::UserDatalog6);
            else if (strcmp(myClientStream, "dluser7") == 0)
                delStream(client.streams, StreamType::UserDatalog7);
            else if (strcmp(myClientStream, "dluser8") == 0)
                delStream(client.streams, StreamType::UserDatalog8);
            else if (strcmp(myClientStream, "dluser9") == 0)
                delStream(client.streams, StreamType::UserDatalog9);
            else
            {
                fprintf(stdout, "CEX Error: Stream %s is not a valid type.\n",
                        myClientStream);
                return;
            }
            try {
                uxiManager->iostreamManager().SetStreams(client.name, client.type, client.streams);
            }
            catch (std::exception &e) {
                uxiError(string("Could not delete streams. ") + e.what());
                return;
            }
            fprintf(stdout, "CEX: Stream %s was removed from the client %s.\n",
                    myClientStream, myClientName);
        }
    }
    if (!found)
    {
        fprintf(stdout, "CEX Error: Client %s is nonexistent.\n", myClientName);
    }
}

/*-h- const char *mask_to_flushType(EV_IO_FLUSH msk)
 *
 * Changes the ENUM value of the flush into a string
 *
 */
// const char* mask_to_flushType(EV_IO_FLUSH msk)
// {
//     switch (msk)
//     {
//     case EV_IO_FLUSH_BEGIN:
//         return ("None");
//     case EV_IO_FLUSH_TEST:
//         return ("End Of Test");
//     case EV_IO_FLUSH_LOT:
//         return ("End Of Lot");
//     case EV_IO_FLUSH_DUT:
//         return ("End Of Device");
//     case EV_IO_FLUSH_WAFER:
//         return ("End Of Wafer");
//     case EV_IO_FLUSH_END:
//         return ("None");
//     default:
//         return ("NULL");
//     }
// }

bool addStream(const char* streamName, vector<StreamType>& streams)
{
    StreamType type;
    if (strcmp(streamName, "bootup") == 0)
        type = StreamType::Bootup;
    else if (strcmp(streamName, "character") == 0)
        type = StreamType::Characterization;
    else if (strcmp(streamName, "evdlog") == 0)
        type = StreamType::Datalog; // or Default?
    else if (strcmp(streamName, "hwtool") == 0)
        type = StreamType::HardwareTool;
    else if (strcmp(streamName, "stderr") == 0)
        type = StreamType::Stderr;
    else if (strcmp(streamName, "stdin") == 0)
        type = StreamType::Stdin;
    else if (strcmp(streamName, "stdout") == 0)
        type = StreamType::Stdout;
    else if (strcmp(streamName, "sum") == 0)
        type = StreamType::Summary;
    else if (strcmp(streamName, "wmap") == 0)
        type = StreamType::Wafermap;
    else if (strcmp(streamName, "dluser0") == 0)
        type = StreamType::UserDatalog0;
    else if (strcmp(streamName, "dluser1") == 0)
        type = StreamType::UserDatalog1;
    else if (strcmp(streamName, "dluser2") == 0)
        type = StreamType::UserDatalog2;
    else if (strcmp(streamName, "dluser3") == 0)
        type = StreamType::UserDatalog3;
    else if (strcmp(streamName, "dluser4") == 0)
        type = StreamType::UserDatalog4;
    else if (strcmp(streamName, "dluser5") == 0)
        type = StreamType::UserDatalog5;
    else if (strcmp(streamName, "dluser6") == 0)
        type = StreamType::UserDatalog6;
    else if (strcmp(streamName, "dluser7") == 0)
        type = StreamType::UserDatalog7;
    else if (strcmp(streamName, "dluser8") == 0)
        type = StreamType::UserDatalog8;
    else if (strcmp(streamName, "dluser9") == 0)
        type = StreamType::UserDatalog9;
    else if (!streamName || (strlen(streamName) == 0))
        return false;
    else
    {
        fprintf(stdout, "CEX: Stream %s is not a valid type.\n", streamName);
        return false; // bad type
    }
    if (find(streams.begin(), streams.end(), type) == streams.end())
        streams.push_back(type);
    return true;
}

void delStream(vector<StreamType>& streams, const StreamType delStream)
{
    for (auto it = streams.begin(); it != streams.end(); ++it)
    {
        if (*it == delStream)
        {
            streams.erase(it);
            return;
        }
    } 
}

#if !DEPRECATED_IN_UXI
/*-h- void mask_to_newStream(long unsigned int &streamList, char *streamName,
 * BOOL &falseStream)
 *
 * Adds the streamName to the streamList.
 *
 */
void mask_to_newStream(EVXA_ULONG& newStreamList, const char* streamName,
                       BOOL& falseStream)
{
    if (strcmp(streamName, "bootup") == 0)
         newStreamList |= BOOTUP_MSG;
    else if (strcmp(streamName, "character") == 0)
         newStreamList |= CHRTZ;
    else if (strcmp(streamName, "evdlog") == 0)
	 newStreamList |= EV_DLOG;
    else if (strcmp(streamName, "hwtool") == 0)
	 newStreamList |= HWT;
    else if (strcmp(streamName, "stderr") == 0)
	 newStreamList |= STDERR;
    else if (strcmp(streamName, "stdin") == 0)
	 newStreamList |= STDIN;
    else if (strcmp(streamName, "stdout") == 0)
	 newStreamList |= STDOUT;
    else if (strcmp(streamName, "sum") == 0)
	 newStreamList |= SUM;
    else if (strcmp(streamName, "wmap") == 0)
	 newStreamList |= WMAP;
    else if (strcmp(streamName, "dluser0") == 0)
	 newStreamList |= DLUSER0;
    else if (strcmp(streamName, "dluser1") == 0)
	 newStreamList |= DLUSER1;
    else if (strcmp(streamName, "dluser2") == 0)
	 newStreamList |= DLUSER2;
    else if (strcmp(streamName, "dluser3") == 0)
	 newStreamList |= DLUSER3;
    else if (strcmp(streamName, "dluser4") == 0)
	 newStreamList |= DLUSER4;
    else if (strcmp(streamName, "dluser5") == 0)
	 newStreamList |= DLUSER5;
    else if (strcmp(streamName, "dluser6") == 0)
	 newStreamList |= DLUSER6;
    else if (strcmp(streamName, "dluser7") == 0)
	 newStreamList |= DLUSER7;
    else if (strcmp(streamName, "dluser8") == 0)
	 newStreamList |= DLUSER8;
    else if (strcmp(streamName, "dluser9") == 0)
	 newStreamList |= DLUSER9;
    else if (strcmp(streamName, "") == 0)
    {
    }
    else
	{
	falseStream = YES;
        fprintf(stdout, "CEX: Stream %s is not a valid type.\n", streamName);
	}
}
#endif

/*-h- VOID do_get_stream()
 *
 * Gets the list of streams directed to a given client
 *
 */
VOID do_get_stream()
{
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("getstream");
        else
            {
            fprintf(stdout, "get_stream <client name>");
            fprintf(stdout, "\n");
            }
        return;
        }
    
    BOOL        client_name = FALSE;
    char        myClientName[512];
    int         found = 0;

    COUNT tkn_typ = tkn_get();

    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
        cexerr(CEX_OPTION_ERROR, "Missing client name.\n");

    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);

        if (client_name)
            cexerr(CEX_TOO_MANY_ARGS, "Multiple client names found, '%s' and '%s'.\n",
                   myClientName, tkn_cur_tok.str);
        strcpy(myClientName, tkn_cur_tok.str);
        client_name = YES;
        tkn_typ     = tkn_get();
    }

    if (Env.syntax_check)
        return;

    if (!uxiManager->testerServerUp())
    {
        uxiError("Server not up.");
        return;
    }

    vector<IOStreamSetup> clients;
    try {
        clients = uxiManager->iostreamManager().GetClients();
    }
    catch (std::exception &e) {
        uxiError (string("Could not get the number of Clients. ") + e.what());
        return;
    }


    for (auto &client: clients)
    {
        if (strcmp(client.name.c_str(), myClientName) == 0)
        {
            found = 1;
	    fprintf(stdout, "\nList of streams for the client %s.\n", myClientName);
            fprintf(stdout,
                    "-------------------------------------------------------\n");
            if (client.streams.empty())
                fprintf(stdout,
                        "There are currently no streams directed at client %s.\n\n",
                        myClientName);
            else
            {
                for (auto &val: client.streams)
                {
                    cout << convert_to_string(val) << "\n";
                }
                cout << endl;
            }
        }
    }
    if (!found)
    {
        fprintf(stdout, "CEX Error: Client %s was not found.\n", myClientName);
    }
}

/*-h- VOID do_get_tester_type()
 *
 * returns the tester type
 *
 */
VOID do_get_tester_type()
    {
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("get_tester_type");
        else
            {
            fprintf(stdout, "get_tester_type");
            fprintf(stdout, "\n");
            }
        return;
        }

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (!strcmp(tkn_cur_tok.str, "-s"))
        {
        }
        else
            badopt(tkn_cur_tok.str);
        tkn_typ = tkn_get();
    }

    if (Env.syntax_check)
	return;

    // Get the actual tester type
    // const char *tester_type = EVXA::getTesterType(Env.ltx_tester, 0);
    const char* tester_type = "FX1";//evxGetTesterType(Env.ltx_tester, FALSE);
    printf("CEX: Tester type: %s\n", tester_type ? tester_type : "");
    }

/*-h- VOID do_close_output()
 *
 * Removes the client from the evxio routing table
 *
 */
enum class RemoveClientType 
{
    RemoveSingle,
    Files,
    Sockets,
};

VOID do_close_output()
{
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("closeoutput");
        else
            {
            fprintf(stdout, "close_output <client name>");
            fprintf(stdout, "\n");
            }
        return;
        }
    
    BOOL        client_name = NO;
    RemoveClientType  removeAll = RemoveClientType::RemoveSingle;
    char        myClientName[MAX_CLIENT_NAME + 1];
    int         found = 0;

    COUNT tkn_typ = tkn_get();

    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
        cexerr(CEX_OPTION_ERROR, "Missing the client name.\n");

    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);

        if (client_name)
            cexerr(CEX_TOO_MANY_ARGS, "Multiple client names found, '%s' and '%s'.\n",
                   myClientName, tkn_cur_tok.str);
        strcpy(myClientName, tkn_cur_tok.str);
        client_name = YES;
        tkn_typ     = tkn_get();
    }

    if (Env.syntax_check)
        return;

    if (!uxiManager->testerServerUp())
    {
        uxiError("Server not up.");
        return;
    }

    // If the client name is a '-all_*' switch, remove all file clients
    // automatically We support the removal of all file, printer, and socket
    // clients. All other client types must be removed explictly.
    if (strcmp(myClientName, "-all_files") == 0)
    {
        removeAll = RemoveClientType::Files;
    }
    else if (strcmp(myClientName, "-all_printers") == 0)
    {
        uxiError("Printers are not supported");
        return;
    }
    else if (strcmp(myClientName, "-all_sockets") == 0)
    {
        removeAll = RemoveClientType::Sockets;
    }

    vector<IOStreamSetup> clients;
    try {
        clients = uxiManager->iostreamManager().GetClients();
    }
    catch (std::exception &e) {
        uxiError(string("Could not get the number of Clients. ") + e.what());
        return;
    }

    for (auto &client: clients)
    {
            // Don't bother delting default dataviewers. They are always re-created.
        if (client.name.find("DataViewerDefault") != string::npos)
              continue;
        bool deleteMe = false;

        switch (removeAll)
        {
            case RemoveClientType::RemoveSingle:
                if (strcmp(myClientName, client.name.c_str()) == 0)
                {
                    deleteMe = true;
                    found = 1;
                }
                break;
            case RemoveClientType::Files:
                if (client.type == IOType::File)
                    deleteMe = true;
                break;
            case RemoveClientType::Sockets:
                if (client.type == IOType::Socket)
                    deleteMe = true;
                break;
        }
        if (deleteMe)
        {
            try {
                uxiManager->iostreamManager().DeleteClient(client.name, client.type);
            }
            catch (std::exception &e) {
                stringstream ss;
                ss << "Could not delete the client " << client.name << ". " << e.what();
                uxiError(ss.str());
                return;
            }
            fprintf(stdout,
                    "CEX: Client %s was removed from the evxio routing table.\n",
                    client.name.c_str());
        }
    }

    if (!found && removeAll == RemoveClientType::RemoveSingle)
    {
        fprintf(stdout, "CEX Error: Client %s was not found.\n", myClientName);
    }
}

/*-h- VOID do_set_stream ()
 *
 *    do_set_stream sets the client stream to the specified streams given.
 *
 */
VOID do_set_stream()
    {
    char        myClientName[512];
    int 	useDefault = 0;
    int         found = 0;
    vector<StreamType> myStreams;
    bool streamsOk = true;

    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("setstream");
        else
        {
            fprintf(stdout, "set_stream <client name> [ <stream name> ... ] ");
            fprintf(stdout, "\n");
        }
        return;
    }

    COUNT tkn_typ = tkn_get();

    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
        cexerr(CEX_OPTION_ERROR, "Missing client name.\n");

    if (Env.syntax_check)
        return;

    if (!uxiManager->testerServerUp())
    {
        uxiError("Server not up.");
        return;
    }

    // make sure the argument is in a legal format
    check_arg(tkn_cur_tok.str);
    strcpy(myClientName, tkn_cur_tok.str);
    tkn_typ = tkn_get();

    if (tkn_typ != TKN_EOL || tkn_typ != TKN_COMM)
        while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
            streamsOk &= addStream(tkn_cur_tok.str, myStreams);
	   tkn_typ = tkn_get();
	   }
    else
	useDefault = 1;

    if (!streamsOk)
    {
        uxiError("Bad stream name given");
        return;
    }

    vector<IOStreamSetup> clients;
    try {
        clients = uxiManager->iostreamManager().GetClients();
    }
    catch (std::exception &e) {
        uxiError(string("Could not get the number of Clients. ") + e.what());
        return;
    }

    for (auto &client: clients)
    {
        if (strcmp(myClientName, client.name.c_str()) == 0)
        {
            found = 1;
            try {
	    if (useDefault)
                    uxiManager->iostreamManager().SetStreams(client.name, client.type, {StreamType::Default});
                else
                    uxiManager->iostreamManager().SetStreams(client.name, client.type, myStreams);
		}
            catch (std::exception &e) {
                stringstream ss;
                ss << "Could not change the streams of the client " << myClientName;
                ss << ". " << e.what();
                uxiError(ss.str());
                return;
            }
        }
    }
    if (!found)
    {
        fprintf(stdout, "CEX Error: Client %s was not found.\n", myClientName);
    }
    else
        fprintf(stdout, "CEX: Client %s was updated with the new stream list.\n",
                myClientName);
}

/*-h- VOID do_output_to_file ()
 *
 *    do_output_to_file creates a file client of the specified name
 *    with the given streams.
 */
VOID do_output_to_file()
    {
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("outputtofile");
        else
        {
            fprintf(stdout, "output_to_file <file name> [ <stream name> ... ] ");
            fprintf(stdout, "\n");
        }
        return;
    }

    COUNT tkn_typ = tkn_get();

    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
        cexerr(CEX_OPTION_ERROR, "Missing file name.\n");

    if (Env.syntax_check)
        return;
    
    if (!isProgramLoaded()) // translateExprString requires program session
        return;

    // make sure the argument is in a legal format
    check_arg(tkn_cur_tok.str);

    string myClientName;
    try {
        myClientName = uxiManager->programSession().TranslateExprString(tkn_cur_tok.str);
    }
    catch (std::exception &e) {
        uxiError(string("Could not verify file path expr string: ") + e.what());
        return;
    }
    if (myClientName.empty())
    {
        uxiError("Filepath is empty.");
        return;
    }

    BOOL valid_file = YES;
    int errno_saved;
    
    // check existence.
    if (access(myClientName.c_str(), F_OK) != 0)
        {
        int file_des;
        // file doesn't exist. check creation.
        if ((file_des = creat(myClientName.c_str(), S_IRUSR | S_IRGRP | S_IROTH | S_IWUSR | S_IWGRP | S_IWOTH)) == -1) // read and write.
        {
            // creat failed -- most likely, no write permission to the current
            // directory.
            errno_saved = errno;
            valid_file = NO;
            }
        else
            close(file_des);
        }
    // file exists. check write permission.
    else if (access(myClientName.c_str(), W_OK) != 0)
        {
        // doesn't have write permission.
        errno_saved = errno;
        valid_file = NO;
        }
    
    tkn_typ = tkn_get();
    
    vector<StreamType> streams;
    bool streamsOk = true;
//  if (tkn_typ != TKN_EOL || tkn_typ != TKN_COMM )
    if (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
            {
            if (valid_file)  // must be a stream name
                streamsOk &= addStream(tkn_cur_tok.str, streams);
            
            tkn_typ = tkn_get();
	   }
    else if (valid_file)
        streamsOk &= addStream("stderr", streams);

    if (!valid_file)
        {
        // report error and exit.
        char szError[1024];
        fprintf(stderr, "CEX Error: %s: %s\n", myClientName.c_str(),
                strerror_r(errno_saved, szError, 1024));
        return;
    }
    if (!streamsOk)
    {
        uxiError("Bad stream name given.");
        return;
    }

    try {
        // remember, for IOType::File Clients, the name is actually the file path and 
        // path is unused - the path var is for sockets.
        uxiManager->iostreamManager().AddClient(myClientName, IOType::File, "");
        uxiManager->iostreamManager().SetStreams(myClientName, IOType::File, streams);
    }
    catch (std::exception &e) {
        stringstream ss;
        ss << "Could not add the client " << myClientName << "." << e.what();
        uxiError(ss.str());
        return;
    }

    fprintf(stdout, "CEX: Client %s was added to the evxio routing table.\n",
            myClientName.c_str());
}

/*-h- VOID do_output_to_printer ()
 *
 *    do_output_to_printer creates a printer client of the specified name
 *    with the given streams.
 */
VOID do_output_to_printer()
    {
#if DEPRECATED_IN_UXI
    if (Env.help)
        cout << "output_to_printer - NO LONGER SUPPORTED\n";
    else
        uxiError("output_to_printer is not supported.");
#else
    char        myClientName[512];
    char        myFlushName[512];
    EV_IO_FLUSH io_flush;
    EVXA_ULONG  streams = 0;
    BOOL        falseStream = NO;

    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("outputtoprinter");
        else
            {
            fprintf(stdout, "output_to_printer <printer name> -f <flush type> -s [ "
                            "<stream name> ... ] ");
            fprintf(stdout, "\n");
            }
        return;
        }

    COUNT tkn_typ = tkn_get();

    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
        cexerr(CEX_OPTION_ERROR, " Missing printer name.\n");

    if (Env.syntax_check)
	return;
    
  // make sure the argument is in a legal format
    check_arg(tkn_cur_tok.str);

    strcpy(myClientName, tkn_cur_tok.str);
    
    tkn_typ = tkn_get();
    
    if (strcmp(tkn_cur_tok.str, "-f") == 0)
	{
	tkn_typ = tkn_get();
        strcpy(myFlushName, tkn_cur_tok.str);
	tkn_typ = tkn_get();
	}
    else
	strcpy(myFlushName, "DEFAULT");
    
    if (strcmp(tkn_cur_tok.str, "-s") == 0)
        while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
           {
	   tkn_typ = tkn_get();
            mask_to_newStream(streams, tkn_cur_tok.str, falseStream);
	   }
    else
	{
        mask_to_newStream(streams, "dlist", falseStream);
        mask_to_newStream(streams, "sum", falseStream);
        mask_to_newStream(streams, "evdlog", falseStream);
	}
    
    if (strcmp(myFlushName, "test") == 0)
	io_flush = EV_IO_FLUSH_TEST;
    else if (strcmp(myFlushName, "lot") == 0)
	io_flush = EV_IO_FLUSH_LOT;
    else if (strcmp(myFlushName, "device") == 0)
	io_flush = EV_IO_FLUSH_DUT;
    else if (strcmp(myFlushName, "wafer") == 0)
	io_flush = EV_IO_FLUSH_WAFER;
    else
	io_flush = DFLT_FLUSH;
	
    testHeadConnection->addClient(myClientName, EV_IO_TYPE_PRINTER, io_flush,
                                  streams);
    check_status(testHeadConnection->getStatus(),
                 "Could not add the client %s. %s.\n", myClientName,
                 testHeadConnection->getStatusBuffer());

    fprintf(stdout, "CEX: Client %s was added to the evxio routing table.\n",
            myClientName);
#endif
    }

/*-h- VOID do_override ()
 *
 *    do_override will print out the current override, or set a new one up.
 */
VOID do_override()
    {

    char  overrideType[13];
    DatalogFilter currentOverride, orType;
    
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("override");
        else
        {
            fprintf(stdout, "override");
            fprintf(stdout, "\n");
        }
        return;
    }

    COUNT tkn_typ = tkn_get();

    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM) // Do they want the current setting?
    {

        if (Env.syntax_check)
            return;
        
        if (!isProgramLoaded())
            return;

        try {
            currentOverride = uxiManager->programSession().GetOverride();
	switch (currentOverride)
	    {
            case DatalogFilter::On:
                strcpy(overrideType, "On");
                break;
            case DatalogFilter::Off:
                strcpy(overrideType, "Off");
                break;
            case DatalogFilter::Fail:
                strcpy(overrideType, "Fail");
                break;
            case DatalogFilter::Trigger:
                strcpy(overrideType, "Trigger");
                break;
            case DatalogFilter::FailFunWave:
                strcpy(overrideType, "FailFunWave");
                break;
            case DatalogFilter::FailFunPat:
                strcpy(overrideType, "FailFunPat");
                break;
            case DatalogFilter::Clear:
                strcpy(overrideType, "Clear");
                break;
            default:
                strcpy(overrideType, "Unknown");
                break;
            }
        }
        catch (std::exception &e) {
            strcpy(overrideType, "Unknown");
        }
        fprintf(stdout, "CEX: The override is currently set to %s.\n",
                overrideType);
    }
    else
    {
        strcpy(overrideType, tkn_cur_tok.str);
        tkn_typ = tkn_get();
        if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
        {
            if (Env.syntax_check)
                return;

            if (!isProgramLoaded())
                return;

            // Valid type?
            if ((strcmp(overrideType, "on") != 0) && (strcmp(overrideType, "On") != 0) && (strcmp(overrideType, "trigger") != 0) && (strcmp(overrideType, "Trigger") != 0) && (strcmp(overrideType, "off") != 0) && (strcmp(overrideType, "Off") != 0))
            {
                cexerr(CEX_OPTION_ERROR, "%s is not a valid override option.\n",
                       overrideType);
            }
            // Set up the filter
            if ((strcmp(overrideType, "on") == 0) || (strcmp(overrideType, "On") == 0))
                orType = DatalogFilter::On;
            else if ((strcmp(overrideType, "trigger") == 0) || (strcmp(overrideType, "Trigger") == 0))
                orType = DatalogFilter::Trigger;
            else
                orType = DatalogFilter::Off;

            try {
                uxiManager->programSession().SetOverride(orType);
            }
            catch (std::exception &e) {
                uxiError(string("Could not change the override. ") + e.what());
                return;
            }
            fprintf(stdout, "CEX: The override was changed to %s.\n", overrideType);
            // delete[] overrideType;
        }
        else
        {
            // delete[] overrideType;
            cexerr(CEX_TOO_MANY_ARGS,
                   "Multiple override types found, '%s' and '%s'.\n", overrideType,
                   tkn_cur_tok.str);
        }
    }
}

/*-h- VOID do_trace ()
 *
 *    do_trace will print out the current trace, or set a new one up.
 */
VOID do_trace()
    {

    char  traceType[13];
    DatalogFilter currentTrace, tType;
    
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("trace");
        else
        {
            fprintf(stdout, "trace <options>");
            fprintf(stdout, "\n");
        }
        return;
    }

    COUNT tkn_typ = tkn_get();

    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM) // Do they want the current setting?
    {
        if (Env.syntax_check)
            return;

        if (!isProgramLoaded())
            return;

        try {
            currentTrace = uxiManager->programSession().GetTrace(); // Give it to them.
	switch (currentTrace)
	    {
            case DatalogFilter::On:
                strcpy(traceType, "On");
                break;
            case DatalogFilter::Off:
                strcpy(traceType, "Off");
                break;
            case DatalogFilter::Trigger:
                strcpy(traceType, "Trigger");
                break;
            case DatalogFilter::FailFunPat:
                strcpy(traceType, "FailFunPat");
                break;
            case DatalogFilter::FailFunWave:
                strcpy(traceType, "FailFunWave");
                break;
            case DatalogFilter::Fail:
                strcpy(traceType, "Fail");
                break;
            default:
                strcpy(traceType, "Unknown");
                break;
            }
        }
        catch (std::exception &e) {
            strcpy(traceType, "Unknown");
        }

        fprintf(stdout, "CEX: The trace is currently set to %s.\n", traceType);
    }
    else
    {
        strcpy(traceType, tkn_cur_tok.str);
        tkn_typ = tkn_get();
        if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
        {
            if (Env.syntax_check)
                return;

            if (!isProgramLoaded())
                return;

            // Valid type?
            if ((strcmp(traceType, "on") != 0) && (strcmp(traceType, "On") != 0) && (strcmp(traceType, "off") != 0) && (strcmp(traceType, "Off") != 0) && (strcmp(traceType, "fail") != 0) && (strcmp(traceType, "Fail") != 0) && (strcmp(traceType, "trigger") != 0) && (strcmp(traceType, "Trigger") != 0))
            {
                // delete[] traceType;
                cexerr(CEX_OPTION_ERROR, "%s is not a valid trace option.\n",
                       traceType);
            }

            // Set up the filter
            if ((strcmp(traceType, "on") == 0) || (strcmp(traceType, "On") == 0))
                tType = DatalogFilter::On;
            else if ((strcmp(traceType, "trigger") == 0) || (strcmp(traceType, "Trigger") == 0))
                tType = DatalogFilter::Trigger;
            else if ((strcmp(traceType, "fail") == 0) || (strcmp(traceType, "Fail") == 0))
                tType = DatalogFilter::Fail;
            else
                tType = DatalogFilter::Off;

            try {
                uxiManager->programSession().SetTrace(tType);
            }
            catch (std::exception &e) {
                uxiError(string("Could not change the trace. ") + e.what());
                return;
            }
            fprintf(stdout, "CEX: The trace was changed to %s.\n", traceType);
            // delete[] traceType;
        }
        else
        {
            // delete[] traceType;
            cexerr(CEX_TOO_MANY_ARGS, "Multiple trace types found, '%s' and '%s'.\n",
                   traceType, tkn_cur_tok.str);
	    }
	}
    }

/*-h- VOID do_get_nic_ltxhome ()
 *
 *    do_get_nic_ltxhome returns the value set to LTXHOME
 */
VOID do_get_nic_ltxhome()
    {
    if (Env.help)
	{
        if (Env.full_help)
            give_full_help("getnicltxhome");
        else
            {
            fprintf(stdout, "get_nic_ltxhome");
            fprintf(stdout, "\n");
            }
        return;
        }

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (!strcmp(tkn_cur_tok.str, "-s"))
        {
        }
        else
            badopt(tkn_cur_tok.str);
        tkn_typ = tkn_get();
    }

    if (Env.syntax_check)
        return;

    if (!uxiManager->testerServerUp())
    {
        uxiError("Could not get Ltxhome. Server not up.");
        return;
    }

    string utlmonLtxhome;
    try {
        string releaseName = uxiManager->testerSession().GetReleaseName();
        string buildNumber = uxiManager->testerSession().GetBuildNumber();
        // best we can do...can't actually get it from utlmon, but can get what it SHOULD be
        utlmonLtxhome = stgcore::CommUtils::FileUtil::getReleaseArchPath(releaseName, buildNumber);
    }
    catch (std::exception &e) {}

    if (utlmonLtxhome.empty())
        uxiError("Could not get Ltxhome.");
    else
        fprintf(stdout, "CEX: LTXHOME is set to %s.\n", utlmonLtxhome.c_str());
}

/*-h- VOID do_get_object_list( LTXC::Uxi::ObjectType objectType )
 *
 * Prints out a list of all the currently active objects of a given type.
 *
 */
VOID do_get_object_list(ObjectType objectType)
    {

    const char* objectTypeName;

    if (Env.help)
    {
        if (Env.full_help)
        {
            switch (objectType)
            {
            case ObjectType::ActiveAdapter:
                give_full_help("listboards");
                break;
            case ObjectType::ActiveBinmap:
                give_full_help("listbinmaps");
                break;
            case ObjectType::ActiveFlow:
                give_full_help("listflows");
                break;
            case ObjectType::ActiveWafer:
                give_full_help("listwafers");
                break;
            default:
                uxiError("Not a valid object type. No help file.\n");
                return;
                break;
            }
        }
        else
        {
            switch (objectType)
            {
            case ObjectType::ActiveAdapter:
                fprintf(stdout, "list_boards\n");
                break;
            case ObjectType::ActiveBinmap:
                fprintf(stdout, "list_maps\n");
                break;
            case ObjectType::ActiveFlow:
                fprintf(stdout, "list_flows\n");
                break;
            default:
                fprintf(stdout, "list_wafers\n");
                break;
            }
        }
        return;
    }

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (!strcmp(tkn_cur_tok.str, "-s"))
        {
        }
        else
            badopt(tkn_cur_tok.str);
        tkn_typ = tkn_get();
    }

    switch (objectType)
    {
    case ObjectType::ActiveAdapter:
        objectTypeName = "Adapter Board";
        break;
    case ObjectType::ActiveBinmap:
        objectTypeName = "Bin Map";
        break;
    case ObjectType::ActiveFlow:
        objectTypeName = "Flow";
        break;
    default:
        objectTypeName = "Wafer";
        break;
    }

    if (Env.syntax_check)
        return;

    vector<string> objNames;
    try
    {
        objNames = uxiManager->objects().GetNames(objectType);
    }
    catch (std::exception& e)
    {
        stringstream ss;
        ss << "Could not get the number of Active " << objectTypeName << "'s. " << e.what();
        uxiError(ss.str());
        return;
    }

    if (objNames.empty())
        fprintf(stdout, "CEX: There are currently no available %s's.\n",
                objectTypeName);
    else
    {
        fprintf(stdout,
                "\n   Currently available "
                "%s's\n--------------------------------------------\n",
                objectTypeName);
        for (auto& oname : objNames)
            fprintf(stdout, " %s\n", oname.c_str());
        fprintf(stdout, "\n");
	}
    }

/*-h- VOID do_list_active_objects()
 *
 *    do_list_active_objects returns all the currently active objects.
 */
VOID do_list_active_objects()
    {
    if (Env.help)
	{
        if (Env.full_help)
            give_full_help("listactiveobjects");
        else
            {
            fprintf(stdout, "list_active_objects");
            fprintf(stdout, "\n");
            }
        return;
        }

    int numObjects = 0;

    COUNT tkn_typ = tkn_get();

    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (!strcmp(tkn_cur_tok.str, "-s"))
        {
        }
        else
            badopt(tkn_cur_tok.str);
        tkn_typ = tkn_get();
    }

    if (Env.syntax_check)
        return;

    fprintf(stdout, "\n   Currently Active "
                    "Objects\n--------------------------------------------\n");

    string objName;
    try
    {
        objName = uxiManager->objects().GetActive(ObjectType::ActiveAdapter);
    }
    catch (std::exception& e)
    {
        uxiError("Could not get the Active Adapter\n");
        return;
    }
    if (objName.empty())
        fprintf(stdout, " Adapter Board : None.\n");
    else
        fprintf(stdout, " Adapter Board : %s\n", objName.c_str());
    try
    {
        objName = uxiManager->objects().GetActive(ObjectType::ActiveBinmap);
    }
    catch (std::exception& e)
    {
        uxiError("Could not get the Active Binmap\n");
        return;
    }
    if (objName.empty())
        fprintf(stdout, " Binmap        : None.\n");
    else
        fprintf(stdout, " Binmap        : %s\n", objName.c_str());
    try
    {
        objName = uxiManager->objects().GetActive(ObjectType::ActiveFlow);
    }
    catch (std::exception& e)
    {
        uxiError("Could not get the Active Flow\n");
        return;
    }
    if (objName.empty())
        fprintf(stdout, " Flow          : None.\n");
    else
        fprintf(stdout, " Flow          : %s\n", objName.c_str());
    try
    {
        objName = uxiManager->objects().GetActive(ObjectType::ActiveWafer);
    }
    catch (std::exception& e)
    {
        uxiError("Could not get the Active Wafer\n");
        return;
    }
    if (objName.empty())
        fprintf(stdout, " Wafer         : None.\n");
    else
        fprintf(stdout, " Wafer         : %s\n", objName.c_str());
    
    /* To list active extintf objects and their methods */
    try
    {
        objName = uxiManager->equipmentManager().GetActiveEquipment();
    }
    catch (std::exception& e)
    {
        uxiError("Could not get the Active ExtInterface\n");
        return;
    }
    if (objName.empty())
        fprintf(stdout, " extintf       : None.\n\n");
    else
    {
        fprintf(stdout, " extintf       : %s  ", objName.c_str());

        // get the robot from the extintf
        try
        {
            string robotName = uxiManager->equipmentManager().GetRobot(objName);
            fprintf(stdout, "%s\n", robotName.c_str());
        }
        catch (std::exception& e)
        {
            uxiError("Could not get the Robot Name from Active ExtInterface");
            return;
        }
    }
    }

/*-h- VOID do_set_active_object()
 *
 *    do_set_active_object sets one of the available objects to active status.
 */
VOID do_set_active_object()
    {
    if (Env.help)
	{
        if (Env.full_help)
            give_full_help("setactiveobject");
        else
            {
            fprintf(stdout, "set_active_object <object name> <object type>");
            fprintf(stdout, "\n");
            }
        return;
        }

    BOOL       objectName = NO;
    char        	  oName[256];
    char        	  oType[256];
    ObjectType type;

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (objectName)
            cexerr(CEX_TOO_MANY_ARGS, "Multiple object types found, '%s' and '%s'.\n",
                   oType, tkn_cur_tok.str);
        strcpy(oName, tkn_cur_tok.str);
        tkn_typ = tkn_get();
        if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
            cexerr(CEX_OPTION_ERROR, "Missing object type.\n");

        check_arg(tkn_cur_tok.str);
        strcpy(oType, tkn_cur_tok.str);
	objectName = YES;
	tkn_typ = tkn_get();
        }
    if (!objectName)
        cexerr(CEX_OPTION_ERROR, "Missing object name.\n");

    if (Env.syntax_check)
	return;

    if ((strcmp(oType, "board") == 0) || (strcmp(oType, "map") == 0) || (strcmp(oType, "flow") == 0) || (strcmp(oType, "wafer") == 0))
    {
        if ((strcmp(oType, "board") == 0) || (strcmp(oType, "Board") == 0))
        {
            type = ObjectType::ActiveAdapter;
        }
        else if ((strcmp(oType, "flow") == 0) || (strcmp(oType, "Flow") == 0))
        {
            type = ObjectType::ActiveFlow;
        }
        else if ((strcmp(oType, "map") == 0) || (strcmp(oType, "Map") == 0))
        {
            type = ObjectType::ActiveBinmap;
        }
        else
        {
            type = ObjectType::ActiveWafer;
        }

        vector<string> objects;
        try
        {
            objects = uxiManager->objects().GetNames(type);
        }
        catch (std::exception& e)
        {
            uxiError("Could not get available objects.");
            return;
        }
        if (find(objects.begin(), objects.end(), oName) == objects.end())
        {
            stringstream ss;
            ss << oName << " of object type " << oType << " was not found.\n";
            uxiError(ss.str(), false);
            return;
        }
        else
        {
            try
            {
                uxiManager->objects().SetActive(type, oName);
            }
            catch (std::exception& e)
            {
                stringstream ss;
                ss << "Could not set " << oName << " as the " << oType
                   << " active object.\n";
                uxiError(ss.str());
                return;
            }
            fprintf(stdout, "CEX: %s was set as the %s active object.\n", oName,
                    oType);
        }
    }
    else
    {
        stringstream ss;
        ss << oType << " is not a valid object type.\n";
        ss << "           Please use board, map, flow or wafer.\n";
        uxiError(ss.str(), false);
        return;
    }
}

/*-h- VOID do_list_extintf_objects()
 *
 * Prints out a list of all available extintf objects
 *
 */
VOID do_list_extintf_objects()
    {

    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("listextintfobjects");
        else
            {
            fprintf(stdout, "list_extintf_objects");
            fprintf(stdout, "\n");
            }
        return;
        }
    
    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (!strcmp(tkn_cur_tok.str, "-s"))
        {
        }
        else
            badopt(tkn_cur_tok.str);
        tkn_typ = tkn_get();
    }

    if (Env.syntax_check)
        return;

    if (!isProgramLoaded())
        return;

    vector<string> equips;
    try {
        equips = uxiManager->equipmentManager().GetEquipmentNames();
    }
    catch (std::exception &e) {
        uxiError(string("Could not get the number of extintf Objects. ") + e.what());
        return;
    }

    if (equips.empty())
        fprintf(stdout, "CEX: There are currently no available extintf Objects.\n");
    else
    {
        fprintf(stdout, "\n   Currently available extintf "
                        "Objects\n--------------------------------------\n");
        for (auto &name: equips)
            fprintf(stdout, " %s\n", name.c_str());
        fprintf(stdout, "\n");
    }
}

/*-h- VOID do_evx_dlog_file_destination()
 *
 * Sets a dlog file destination for the specified datalogger.
 *
 */
VOID do_evx_dlog_file_destination()
{
  int index;
  char        fileName[1024];
  char        datalogger_name[512];
  
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("evxdlogfiledest");
      else
        {
            fprintf(stdout,
                    "evx_dlog_file_destination <dlog_method_name> <file name>");
            fprintf(stdout, "\n");
        }
      return;
    }
      
    if (!isProgramLoaded())
        return;

    COUNT tkn_typ = tkn_get();
    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
        cexerr(CEX_OPTION_ERROR,
               "Missing datalogging method name. (ex. STDFV4_BinaryDL)\n");

    if (Env.syntax_check)
        return;

    // make sure the argument is in a legal format
    check_arg(tkn_cur_tok.str);

    strcpy(datalogger_name, tkn_cur_tok.str);

    tkn_typ = tkn_get();
    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
        cexerr(CEX_OPTION_ERROR, "Missing file name.\n");

    // make sure the argument is in a legal format
    check_arg(tkn_cur_tok.str);

    // Surround the fileName with "'" characters to let ENVISION know that it's
    // setting a literal string expression.
    strcpy(fileName, "'");
    strcat(fileName, tkn_cur_tok.str);
    strcat(fileName, "'");

  // Make sure that the datalogger is set up somewhere
    index = findIndexMatchingDlog(datalogger_name);
    if (index < 0)
    {
        index = addDlogToFile(datalogger_name, fileName);
    }
    else
    {
        try {
            uxiManager->datalogManager().SetFileDestination(index, fileName);
        }
        catch (std::exception &e) {
            uxiError(string("Could not set dlog file destination: ") + e.what());
            return;
        }
    }
    if (index >= 0) // errors should have already spit out if index == -1
        fprintf(stdout, "CEX: Added %s dlog client to FileDestination[%i]:\n  %s\n",
               datalogger_name, index, fileName);
    }

/*-h- VOID do_evx_dlog_file_freq()
 *
 * Sets a dlog file frequency for the specified datalogger.
 *
 */
VOID do_evx_dlog_file_freq()
{
  char        freq[1024];
  char        method_buffer[20];
  char*       method = &method_buffer[0];
  int         index = -1, method_specified = 0, index_specified = 0;
  BOOL        freqFound = FALSE;

    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("evxdlogfilefreq");
      else
        {
            fprintf(
                stdout,
                "evx_dlog_file_freq [-m <method> | -n <dlog_index> ] <file freq> ");
            fprintf(stdout, "\n");
    }
        return;
    }

    if (!isProgramLoaded())
        return;

    // make sure the argument is in a legal format
    check_arg(tkn_cur_tok.str);

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (freqFound)
            cexerr(CEX_TOO_MANY_ARGS, "Too many arguments.\n");

        // grab a specified method if given
        if (strcmp(tkn_cur_tok.str, "-m") == 0)
        {
            tkn_typ = tkn_get();
            if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
            {
                fprintf(stdout,
                        "CEX Error: Must specify a valid dlog method with '-m'.\n");
                return;
            }
            strcpy(method_buffer, tkn_cur_tok.str);
            method_specified = 1;
        }
        // grab a specified index if given
        else if (strcmp(tkn_cur_tok.str, "-n") == 0)
        {
            tkn_need(TKN_INT);
            index = tkn_cur_tok.vals.intval;
            if (index < 0 || index > 9)
            {
                fprintf(stdout, "CEX Error: Valid dlog indices are from 0-9.\n");
	      return; 
	    }
	  index_specified = 1;
	}
      // grab the actual frequency
      else
	{
            if ((strcmp(tkn_cur_tok.str, "Lot") != 0) && (strcmp(tkn_cur_tok.str, "SubLot") != 0) && (strcmp(tkn_cur_tok.str, "Wafer") != 0) && (strcmp(tkn_cur_tok.str, "Session") != 0))
            {
                fprintf(
                    stdout,
                    "CEX Error: Frequency must be Lot, SubLot, Wafer, or Session.\n");
                return;
            }
            strcpy(freq, "DlogFreq:");
            strcat(freq, tkn_cur_tok.str);
	  freqFound = YES;
	}
      tkn_typ = tkn_get();
    }
  
    if (Env.syntax_check)
    return;
  
  // Error Checking
  if ((!method_specified) && (!index_specified))
    {
        fprintf(stdout,
                "CEX Error: Must specify either a valid method or dlog index.\n");
      return;
    }
  if ((method_specified) && (index_specified))
    {
        fprintf(stdout,
                "CEX Error: Must specify EITHER a valid method OR a dlog index.\n");
      return;
    }
  if (!freqFound)
    {
        fprintf(stdout, "CEX Error: Must include a valid file frequency "
                        "(Lot,SubLot,Wafer,Session).\n");
      return;
    }

  // Handle method/index and call EVXA functions
  if (method_specified)
    {
        index = findIndexMatchingDlog(method);
      if (index == -1)
	{
            fprintf(stdout, "CEX Error: The datalogging method %s was not found.\n",
                    method);
	  return;
	}
      
        try {
            uxiManager->datalogManager().SetFileFrequency(index, freq);
        }
        catch(std::exception &e) {
            uxiError(string("Could not set file frequency. ") + e.what());
            return;
        }

      fprintf(stdout, "CEX: File Frequency for method %s set to %s.\n", method, 
                uxiManager->datalogManager().GetFileFrequency(index, DatalogDisplayMode::Value).c_str());
      return;
    }
    else if (index_specified)
    {
        string methodUsed;
        try {
            methodUsed = uxiManager->datalogManager().GetMethod(index, DatalogDisplayMode::Expression);
        }
        catch(std::exception &e) {
            uxiError(string("Could not retrieve Datalog method. ") + e.what());
            return;
        }
        if (methodUsed.empty())
        {
            fprintf(stdout,
                    "CEX Error: Dlog index %i is not associated with any methods.\n",
                    index);
            return;
        }
        try {
            uxiManager->datalogManager().SetFileFrequency(index, freq);
        }
        catch(std::exception &e) {
            uxiError(string("Could not set file frequency. ") + e.what());
            return;
        }

      fprintf(stdout, "CEX: File frequency for dlog%i set to %s.\n", index, 
                uxiManager->datalogManager().GetFileFrequency(index, DatalogDisplayMode::Value).c_str());
    return;
    }
}

VOID do_evx_dlog_type()
{
    if (Env.help)
    {
    if (Env.full_help)
      give_full_help("evxdlogtype");
        else
        {
      fprintf(stdout, "evx_dlog_type [-m <method> | -n <dlog_index> ] <type> ");
      fprintf(stdout, "\n");
    }
    return;
  }
      
    if (!isProgramLoaded())
        return;

    // make sure the argument is in a legal format
    check_arg(tkn_cur_tok.str);

    DatalogType type;
    char  method_buffer[20];
    char* method           = &method_buffer[0];
  int   index = -1;
  bool  method_specified = false, index_specified = false;
  bool  found = false;

  COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (found)
            cexerr(CEX_TOO_MANY_ARGS, "Too many arguments.\n");

        // grab a specified method if given
        if (strcmp(tkn_cur_tok.str, "-m") == 0)
        {
            tkn_typ = tkn_get();
            if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
            {
                fprintf(stdout,
                        "CEX Error: Must specify a valid dlog method with '-m'.\n");
          return; 
      }
      strcpy(method_buffer, tkn_cur_tok.str);
      method_specified = true;
    }
    // grab a specified index if given
        else if (strcmp(tkn_cur_tok.str, "-n") == 0)
        {
            tkn_need(TKN_INT);
            index = tkn_cur_tok.vals.intval;
            if (index < 0 || index > 9)
            {
        fprintf(stdout, "CEX Error: Valid dlog indices are from 0-9.\n");
        return; 
      }
      index_specified = true;
    }
    // grab the type
        else
        {
            if (strcmp(tkn_cur_tok.str, "Production") == 0)
            {
                found = true;
                type = DatalogType::Production;

            }
            else if (strcmp(tkn_cur_tok.str, "ILQA") == 0)
            {
                found = true;
                type = DatalogType::InlineQA;
            }
            else
            {
        fprintf(stdout, "CEX Error: Type must be Production or ILQA.\n");
        return;
      }
    }
    tkn_typ = tkn_get();
  }
  
  if (Env.syntax_check)
    return;
  
  // Error Checking
    if (!method_specified && !index_specified)
    {
        fprintf(stdout,
                "CEX Error: Must specify either a valid method or dlog index.\n");
        return;
    }
    if (method_specified && index_specified)
    {
        fprintf(stdout,
                "CEX Error: Must specify either a valid method OR a dlog index.\n");
        return;
    }
    if (!found)
    {
        fprintf(stdout,
                "CEX Error: Must include a valid type (Production,ILQA).\n");
        return;
    }

    // Handle method/index and call EVXA functions
    if (method_specified)
    {
        index = findIndexMatchingDlog(method);
        if (index == -1)
        {
            fprintf(stdout, "CEX Error: The datalogging method %s was not found.\n",
                    method);
            return;
        }

        try {
            uxiManager->datalogManager().SetType(index, type);
        }
        catch (std::exception &e) {
            uxiError(string("Could not set datalog type. ") + e.what());
            return;
        }
        DatalogType retType = uxiManager->datalogManager().GetType(index);
    fprintf(stdout, "CEX: Type for method %s set to %s.\n", method, 
                (retType == DatalogType::Production ? "Production" : "ILQA"));
        return;
    }
    else if (index_specified)
    {
        string methodUsed;
        try {
            methodUsed = uxiManager->datalogManager().GetMethod(index, DatalogDisplayMode::Expression);
        }
        catch(std::exception &e) {
            uxiError(string("Could not retrieve Datalog method. ") + e.what());
            return;
        }
        if (methodUsed.empty())
        {
            fprintf(stdout,
                    "CEX Error: Dlog index %i is not associated with any methods.\n",
                    index);
            return;
        }
        try {
            uxiManager->datalogManager().SetType(index, type);
        }
        catch(std::exception &e) {
            uxiError(string("Could not set type. ") + e.what());
            return;
        }

        DatalogType retType = uxiManager->datalogManager().GetType(index);
    fprintf(stdout, "CEX: Type for dlog%i set to %s.\n", index, 
                (retType == DatalogType::Production ? "Production" : "ILQA"));
    return;
  }
}

/*-h- VOID do_set_extintf_object()
 *
 * Selects an extintf object to be the current EIM object.
 *
 */
VOID do_set_extintf_object()
    {

    char    eimObjectName[50];
    BOOL    found = FALSE;
    BOOL    eimObjectFound = FALSE;

    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("setextintfobject");
        else
        {
            fprintf(stdout, "set_extintf_object <object>");
            fprintf(stdout, "\n");
        }
        return;
    }

    COUNT tkn_typ = tkn_get();

    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (found)
            cexerr(CEX_TOO_MANY_ARGS,
                   "Multiple EIM object names found, '%s' and '%s'.\n", eimObjectName,
                   tkn_cur_tok.str);
        strcpy(eimObjectName, tkn_cur_tok.str);
        found   = TRUE;
        tkn_typ = tkn_get();
    }

    if (!found)
    {
        // delete[] eimObjectName;
        cexerr(CEX_OPTION_ERROR, "Missing object name.\n");
    }

    if (Env.syntax_check)
        return;

    if (!isProgramLoaded())
        return;

    vector<string> eqNames;
    try {
        eqNames = uxiManager->equipmentManager().GetEquipmentNames();
    }
    catch (std::exception &e) {
        uxiError(string("Could not get the number of current extintf object. ") + e.what());
        return;
    }
    if (eqNames.empty())
    {
        fprintf(stdout, "CEX: There are currently no available extintf objects.\n");
    }
    else
    {
        for (auto &name : eqNames)
            if (strcmp(eimObjectName, name.c_str()) == 0)
		eimObjectFound = TRUE;
		}
    if (eimObjectFound)
    {
        try {
            uxiManager->equipmentManager().SetActiveEquipment(eimObjectName);
        }
        catch (std::exception &e) {
            uxiError(string("Could not set the current extintf object. ") + e.what());
        }
        fprintf(stdout, "CEX: Current extintf object is set to %s.\n",
                eimObjectName);
    }
    else
    {
        fprintf(stdout, "CEX Error: %s is not a valid current extintf object.\n",
                eimObjectName);
    }
    // delete[] eimObjectName;
}

/*-h- VOID do_timeout()
 *
 * Display or set the IPC time out for the tester socket connection.
 * When the timeout is enabled, if the tester does not respond
 * within the specified number of seconds, the connection is
 * considered to have timed out.
 *
 * If the line is empty display the current timeout, otherwise
 * set the timeout to the integer given. Specifying -1 disables
 * the timeout. Usefull basically in an interactive session.
 *
 */
VOID do_timeout()
{
#if DEPRECATED_IN_UXI
    if (Env.help)
        cout << "timeout - NO LONGER SUPPORTED\n";
    else
        uxiError("timeout is not supported");
#else
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("timeout");
        else
        {
            fprintf(stdout, "timeout [N]");
            fprintf(stdout, "\n");
            }
        return;
        }

    // If it is EOL then show the timeout, otherwise set
    COUNT tkn_typ = tkn_get();
    if (tkn_typ == TKN_EOL)
        {
        if (Env.timeout < 0)
            fprintf(stdout, "IPC timeout is disabled.\n");
        else
            fprintf(stdout, "IPC timeout set to %d seconds.\n", Env.timeout);
        }
    else
        {
        // We need an integer, the error is handled in
        // the tkn package.
        tkn_back();
        tkn_need(TKN_INT);
        if (tkn_cur_tok.vals.intval < -1)
            cexerr(CEX_OPTION_ERROR, "IPC timeout value may not be smaller than -1 "
                                     "(which disables timeouts).\n");
        
        Env.timeout = (INT)tkn_cur_tok.vals.intval;
        programControl->setTimeout(Env.timeout);
        check_status(programControl->getStatus(), "Can't set timeout: %s",
                     programControl->getStatusBuffer());
    }
#endif
}

/*-h- VOID do_reset_program ()
 *
 *    do_reset_program resets the current running program on this tester/head
 *
 */
VOID do_reset_program()
    {
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("resetprogram");
        else
        {
            fprintf(stdout, "reset_program");
            fprintf(stdout, "\n");
        }
        return;
    }

    if (!isProgramLoaded())
        return;

    COUNT tkn_typ = tkn_get();

    // make sure the argument is in a legal format
    check_arg(tkn_cur_tok.str);

    while (tkn_typ != TKN_EOL)
	{
        cexerr(CEX_OPTION_ERROR, "Unknown option for reset_program command!\n");
        tkn_typ = tkn_get();
        check_arg(tkn_cur_tok.str);
        }

    try {
        uxiManager->programSession().Reset();
    }
    catch (std::exception &e) {
        uxiError(string("Error doing reset! ") + e.what());
    }
    fprintf(stdout,
            "CEX: Reset command has been sent to the tester successfully: %s.\n",
            uxiManager->testerSession().GetProgramName().c_str());
}

#if !DEPRECATED_IN_UXI
void mask_to_system_option_reset(unsigned int& newSystemList,
                                 const char*   systemOptionName)
{
    if (strcmp(systemOptionName, "analog") == 0)
        newSystemList |= ANALOG_SS;
    else if (strcmp(systemOptionName, "testhead") == 0)
        newSystemList |= TESTHEAD_SS;
    else if (strcmp(systemOptionName, "timing") == 0)
        newSystemList |= TIMING_SS;
    else if (strcmp(systemOptionName, "waveform") == 0)
        newSystemList |= WFDG_SS;
    else if (strcmp(systemOptionName, "hardware") == 0)
        newSystemList |= INIT_HW;
    else if (strcmp(systemOptionName, "cpm") == 0)
        newSystemList |= CPM_MEM;
    else if (strcmp(systemOptionName, "dpm") == 0)
        newSystemList |= DPM_MEM;
    else if (strcmp(systemOptionName, "normal") == 0)
        newSystemList |= RESET_NORM;
    else if (strcmp(systemOptionName, "pwt") == 0)
        newSystemList |= RESET_PWT;
    else if (strcmp(systemOptionName, "") == 0)
    {
    }
    else
        fprintf(stdout, "CEX:  %s is not a valid option for reset tester.\n",
                systemOptionName);
}
#endif

/*-h- VOID do_reset_tester ()
 *
 *    do_reset_tester resets the system to the specified options given.
 *
 */
VOID do_reset_tester()
    {
#if DEPRECATED_IN_UXI
    if (Env.help)
        cout << "reset_tester - NO LONGER SUPPORTED\n";
    else
        uxiError("reset_tester is not supported");
#else
    LWORD       mySystemList = 0;
    LWORD       savedSystemList = 0;
    BOOL        changed = FALSE;

    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("resettester");
        else
            {
            fprintf(stdout, "reset_tester <options>");
            fprintf(stdout, "\n");
            }
        return;
        }

    COUNT tkn_typ = tkn_get();
    
    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM || (strcmp(tkn_cur_tok.str, "") == 0))
	{
	fprintf(stdout, "CEX Error: There are too few arguments.\n");
        check_status(EVXA::TOO_FEW_ARGS, "%s", ""); 
	return;
	}
    else
	{
        if (strcmp(tkn_cur_tok.str, "all") == 0)
	    {
            mask_to_system_option_reset(mySystemList, "normal");
            mask_to_system_option_reset(mySystemList, "hardware");
            mask_to_system_option_reset(mySystemList, "cpm");
            changed = TRUE;
        }
        else
        {
            while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
               {
               savedSystemList = mySystemList;
                mask_to_system_option_reset(mySystemList, tkn_cur_tok.str);
                if (savedSystemList != mySystemList)
                 changed = TRUE;
	       tkn_typ = tkn_get();
	       }
	    }
	}
    
    if (!changed)
    {
	fprintf(stdout, "CEX Error: Tester was not reset.\n");
        check_status(EVXA::TESTER_NOT_RESET, "%s", ""); 
    }
    else
	{
	programControl->resetDigitalSystem(mySystemList);
        fprintf(stdout, "CEX: Tester was reset.\n");
	}
#endif
}

#if !DEPRECATED_IN_UXI
void mask_to_system_option_memories(unsigned int& newSystemList,
                                    const char* systemOptionName, BOOL& badopt,
                                    BOOL& changed)
{
    if (strcmp(systemOptionName, "control") == 0)
    {
        changed = TRUE;
        newSystemList |= CPM_MEM;
    }
    else if (strcmp(systemOptionName, "data") == 0)
    {
        changed = TRUE;
        newSystemList |= DPM_MEM;
    }
    else if (strcmp(systemOptionName, "waveform") == 0)
    {
        changed = TRUE;
        newSystemList |= WCM_MEM;
    }
    else if (Env.syntax_check)
    {
        badopt = TRUE;
        cexerr(CEX_OPTION_ERROR, "Invalid option for clear_memories.\n");
    }
    else
    {
        badopt = TRUE;
        fprintf(stdout, "CEX: %s is not a valid option for clearing memories.\n",
                systemOptionName);
    }
}
#endif

/*-h- VOID do_clear_memories ()
 *
 *    do_clear_memories resets the specified system memories.
 *
 */
VOID do_clear_memories()
    {
#if DEPRECATED_IN_UXI
    if (Env.help)
        cout << "clear_memories - NO LONGER SUPPORTED\n";
    else
        uxiError("clear_memories is not supported");
#else
    LWORD       mySystemList = 0;
    BOOL        changed = FALSE;
    BOOL        badopt = FALSE;

    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("clearmemories");
        else
            {
            fprintf(stdout, "clear_memories <options>");
            fprintf(stdout, "\n");
            }
        return;
        }

    COUNT tkn_typ = tkn_get();
    
    // make sure the argument is in a legal format
    check_arg(tkn_cur_tok.str);
    
    if (tkn_typ != TKN_EOL || tkn_typ != TKN_COMM)
	{
        if (strcmp(tkn_cur_tok.str, "all") == 0)
	    {
            mask_to_system_option_memories(mySystemList, "control", badopt, changed);
            mask_to_system_option_memories(mySystemList, "data", badopt, changed);
            mask_to_system_option_memories(mySystemList, "waveform", badopt, changed);
            changed = TRUE;
        }
        else
        {
            if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
                cexerr(CEX_OPTION_ERROR, "There are too few arguments.\n");
            while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
            {
                mask_to_system_option_memories(mySystemList, tkn_cur_tok.str, badopt,
                                               changed);

	       if (!changed)
		   {
		   fprintf(stdout, "CEX Error: Tester memories were not cleared.\n");
		   badopt = FALSE;
		   check_status(EVXA::TESTER_MEMORY_NOT_CLEARED, "%s", ""); 
		   }
	       else if (!badopt && changed)
		   {	
		   programControl->resetDigitalSystem(mySystemList);
                    fprintf(stdout, "CEX: Tester memory %s was cleared.\n",
                            tkn_cur_tok.str);
		   changed = FALSE;
		   badopt = FALSE;
		   }
	       
	       tkn_typ = tkn_get();
	       }
	    }
	}

    if (Env.syntax_check)
	return;
#endif
    }

/*-h- VOID do_overlay()
 *
 * Overlays the given file over a loaded file.
 *
 */
VOID do_overlay()
    {

    BOOL found = FALSE;
    char progName[256]; // size 50 was too small
    
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("overlay");
        else
            {
            fprintf(stdout, "overlay <program name> [-compile] [-cadence_bin] "
                            "[-no_external_ref]");
            fprintf(stdout, "\n");
            }
        return;
        }
    
    BOOL auto_compile = NO;
    BOOL cadence_bin  = NO;
    BOOL extref       = YES;

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        check_arg(tkn_cur_tok.str);
        // make sure the argument is in a legal format
        if (strcmp(tkn_cur_tok.str, "-compile") == 0)
              auto_compile = YES;
        else if (strcmp(tkn_cur_tok.str, "-cadence_bin") == 0)
              cadence_bin = YES;
        else if (strcmp(tkn_cur_tok.str, "-no_external_ref") == 0)
              extref = NO;
        else if (found)
	    {
            // delete[] progName;
            cexerr(CEX_TOO_MANY_ARGS,
                   "Multiple program names found, '%s' and '%s'.\n", progName,
                   tkn_cur_tok.str);
        }
        else
        {
            strcpy(progName, tkn_cur_tok.str);
            found = TRUE;
        }
        tkn_typ = tkn_get();
    }

    if (!found)
    {
        // delete[] progName;
        cexerr(CEX_OPTION_ERROR, "Missing program name.\n");
    }

    if (Env.syntax_check)
    {
        // delete[] progName;
        return;
    }

    if (!isProgramLoaded())
        return;

    // Check to see if progName is absolute. If it is, leave it
    // alone, otherwise append
    //   the program name to the working directory pathname.
    if (strchr(progName, '/') != progName)
    {
        char* tempstring;
	tempstring = getcwd(NULL, 128);
	strcat(tempstring, "/");
	strcat(tempstring, progName);
	strcpy(progName, tempstring);
        // free tempstring
	free(tempstring);
	}
  
    bool overlayed = false;
    int maxTime = 600;
    try {
        // TODO The last arg in Overlay (wait) needs to be true, but not yet implemented. Need to impl!
        // for now using StateCallback
        stateCallback->clearFlag(StateCallbackFlag::ProgramReady);
        uxiManager->programSession().Overlay(progName, auto_compile, cadence_bin, extref, false);
        overlayed = stateCallback->waitFor(StateCallbackFlag::ProgramReady, maxTime);
    }
    catch (std::exception &e) {
        stringstream ss;
        ss << "Could not overlay " << progName << ". " << e.what();
        uxiError(ss.str());
        return;
    }
    if (overlayed)
    fprintf(stdout, "CEX: Program %s was successfully overlayed.\n", progName);
    else
        fprintf(stdout, "CEX: Program %s overlay timed out after %ds.\n", progName, maxTime);
    // delete[] progName;
    }

/*-h- VOID do_set_exp ()
 *
 *    do_set_exp will set the given expression to the given value.
 */
VOID do_set_exp()
    {

    // yux: change the declaration of expName and expValue toprevent MLK
    // pal: changed the value from 50 to MAXLINELEN
    TEXT expName[MAXLINELEN];
    TEXT expValue[MAXLINELEN];

    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("setexp");
        else
            {
            fprintf(stdout,
                    "set_exp <expression> <value> [ <expression> <value> ... ] ");
            fprintf(stdout, "\n");
            }
        return;
        }

    COUNT tkn_typ = tkn_get();

    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
    {
        // delete[] expName;
        // delete[] expValue;
        cexerr(CEX_OPTION_ERROR, "Missing expression name.\n");
    }

    // make sure the argument is in a legal format
    check_arg(tkn_cur_tok.str);

    if (!isProgramLoaded())
        return;

    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        strcpy(expName, tkn_cur_tok.str);
        tkn_typ = tkn_get();
        check_arg(tkn_cur_tok.str);
        if (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
            if (Env.syntax_check)
            {
                tkn_typ = tkn_get();
                check_arg(tkn_cur_tok.str);
            }
            else
            {
                strcpy(expValue, tkn_cur_tok.str);
                try
                {
                    uxiManager->programSession().SetExpression(expName, expValue);
                }
                catch (std::exception& e)
                {
                    uxiError(string("Could not set expression. ") + e.what());
                    return;
                }
                cout << "CEX: Expression '" << expName << "' was set to the value of '" << expValue << "'." << endl;
                tkn_typ = tkn_get();
                check_arg(tkn_cur_tok.str);
            }
        }
        else
            cexerr(CEX_OPTION_ERROR, "Missing the value for expression '%s'.\n",
                   expName);
    }
    // delete[] expName;
    // delete[] expValue;
}

//------------------------------------------------------------------------------
static const char* extractExpressionValue(const char* the_line)
{
    static TEXT expr_value[MAXLINELEN * 20] = "";
    memset(expr_value, 0, sizeof(expr_value));

    while (the_line && ((*the_line == ' ') || (*the_line == '\t')))
        the_line++;

    if (the_line)
   {
      bool quoteWithin = false;
        if (*the_line == '"')
      {
         quoteWithin = true;
         the_line++; 
      }

        int len = strlen(the_line);
        while (len && ((the_line[len - 1] == '\n') || (the_line[len - 1] == '\t') || (the_line[len - 1] == ' ')))
            len--;

        if (quoteWithin && (the_line[len - 1] == '"'))
            len--;

        while (len && ((the_line[len - 1] == '\n') || (the_line[len - 1] == '\t') || (the_line[len - 1] == ' ')))
            len--;

        if (the_line && *the_line)
            strcpy(expr_value, the_line);
        if (len < strlen(expr_value))
            expr_value[len] = '\0';
   }

   return expr_value;
}

VOID do_set_expr()
{
    TEXT expr_name[MAXLINELEN]       = "";
    TEXT expr_value[MAXLINELEN * 20] = "";

    if (Env.help)
   {
        if (Env.full_help)
            give_full_help("set_expr");
        else
            fprintf(stdout, "set_expr <expression> <value>\n");
        return;
    }

    COUNT tkn_typ = tkn_get();
    if ((tkn_typ == TKN_EOL) || (tkn_typ == TKN_COMM))
        cexerr(CEX_OPTION_ERROR, "Mising expression name.\n");

    check_arg(tkn_cur_tok.str);
    strcpy(expr_name, tkn_cur_tok.str);
    const char* value = extractExpressionValue(tkn_rest_line());

    if (!isProgramLoaded())
        return;

    try
    {
        uxiManager->programSession().SetExpression(expr_name, value); // why does this fail ExprProcTypeTest??
    }
    catch (std::exception& e)
    {
        uxiError(string("Could not set expression. ") + e.what());
        return;
    }
    cout << "CEX: Expression '" << expr_name << "' was set to the value of '" << value << "'." << endl;
}

/*-h- VOID do_get_exp ()
 *
 *    do_get_exp will get the given expression with the given display mode.
 */
VOID do_get_exp()
    {
    
    char    expName[50];
    char    dMode[12];
    BOOL     modeFound = NO;

    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("getexp");
        else
            {
            fprintf(stdout, "get_exp <expression> <display mode>");
            fprintf(stdout, "\n");
            }
        return;
        }

    COUNT tkn_typ = tkn_get();

    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
        cexerr(CEX_OPTION_ERROR, "Missing expression name.\n");
    
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (modeFound)
            cexerr(CEX_TOO_MANY_ARGS, "Multiple mode names found, '%s' and '%s'.\n",
                   expName, tkn_cur_tok.str);
        strcpy(expName, tkn_cur_tok.str);
        tkn_typ = tkn_get();
        if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
        {
            // delete[] expName;
            // delete[] dMode;
            cexerr(CEX_OPTION_ERROR, "Missing mode name.\n");
        }
        check_arg(tkn_cur_tok.str);
        strcpy(dMode, tkn_cur_tok.str);
	modeFound = YES;
	tkn_typ = tkn_get();
        }

    if (Env.syntax_check)
	return;
    
    ExpressionDisplayMode mode;
    if (strcmp(dMode, "expression") == 0)
        mode = ExpressionDisplayMode::Expression;
    else if (strcmp(dMode, "value") == 0)
        mode = ExpressionDisplayMode::Value;
    else if (strcmp(dMode, "multi_value") == 0)
        mode = ExpressionDisplayMode::MultiValue;
    else if (strcmp(dMode, "multi_range") == 0)
        mode = ExpressionDisplayMode::MultiRange;
    else
    {
        uxiError("Unknown display mode type.\n", false);
        return;
    }

    if (!isProgramLoaded())
        return;

    try
    {
        cout << uxiManager->programSession().GetExpression(expName, mode) << endl;
    }
    catch (std::exception& e)
    {
        uxiError(string("Could not get expression. ") + e.what());
    }
}

int findIndexMatchingDlog(const char* method)
{
    const int methodNotFound = -1;
    if (!method || strlen(method) == 0)
        return methodNotFound;

    for (int i = 0; i <= 9; ++i)
    {
        try {
            string methodUsed = uxiManager->datalogManager().GetMethod(i, DatalogDisplayMode::Value);
            if (strcmp(method, methodUsed.c_str()) == 0)
                return i;
        }
        catch (std::exception &e) {}
    }
    return methodNotFound;
}

int findDlogMatchOrAvlIndex(const char* method)
{
    const int noAvailableIndex = -1;
    if (!method || strlen(method) == 0)
        return noAvailableIndex;

    // see if it's already here
    int index = findIndexMatchingDlog(method);
    if (index >= 0)
        return index;

    for (int i = 0; i <= 9; ++i)
    {
        try {
            string methodUsed = uxiManager->datalogManager().GetMethod(i, DatalogDisplayMode::Expression);
            if (methodUsed.empty())
                return i;
        }
        catch (std::exception &e) {}
    }
    return noAvailableIndex;
}

/*-h- VOID do_evx_dfilter ()
 *
 *    do_evx_dfilter will get the current filter if no arguments, or set
 *datalog to the given claue.
 */
VOID do_evx_dfilter()
    {
    
    char         filterName[13], method_buffer[20];
    BOOL         filterFound = NO;
    const char*  filterType;
    int          index_specified = 0, method_specified = 0, index = 0;
    char*        method = &method_buffer[0];
    
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("evxdfilter");
        else
            {
            fprintf(stdout, "evx_dfilter [-m <method> | -n <dlog_index>] [<filter>]");
            fprintf(stdout, "\n");
            }
        return;
        }

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (filterFound)
            cexerr(CEX_TOO_MANY_ARGS,
                   "Multiple command file names found, '%s' and '%s'.\n", filterName,
                   tkn_cur_tok.str);
        // grab a specified method if given
        if (strcmp(tkn_cur_tok.str, "-m") == 0)
        {
            tkn_typ = tkn_get();
            strcpy(method_buffer, tkn_cur_tok.str);
            method_specified = 1;
        }
        // grab a specified index if given
        else if (strcmp(tkn_cur_tok.str, "-n") == 0)
        {
            tkn_need(TKN_INT);
            index = tkn_cur_tok.vals.intval;
            if (index < 0 || index > 9)
            {
                fprintf(stdout, "CEX Error: Valid dlog indices are from 0-9.\n");
		return;
	      }
	    index_specified = 1;
	  }
        // grab the actual filter, if given
	else
	  {
            strcpy(filterName, tkn_cur_tok.str);
	    filterFound = YES;
	  }
	tkn_typ = tkn_get();
	}

    if (Env.syntax_check)
	return;
    
    // Error Checking
    if ((index_specified) && (method_specified))
      {
        fprintf(
            stdout,
            "CEX Error: Cannot specify BOTH an existing method AND an index.\n");
	return;
      }

    // Print the currently set global filter
    if ((!index_specified) && (!method_specified))
      {
        DatalogFilter GlobalFilter;
        if (!filterFound)
        {
            try {
                GlobalFilter = uxiManager->datalogManager().GetDatalogFilter();
            }
            catch (std::exception &e) {
                uxiError(string("Could not get datalog filter. ") + e.what());
                return;
            }

            switch (GlobalFilter)
            {
            case DatalogFilter::On:
                fprintf(stdout, "CEX: Datalog is set to on.\n");
                break;
            case DatalogFilter::Off:
                fprintf(stdout, "CEX: Datalog is set to off.\n");
                break;
            case DatalogFilter::Fail:
                fprintf(stdout, "CEX: Datalog is set to failonly.\n");
                break;
            default:
                fprintf(stdout, "CEX: Datalog is set to an unknown filter type.\n");
                break;
            }
        }
        else
        {
            if (strcmp(filterName, "on") == 0)
                GlobalFilter = DatalogFilter::On;
            else if (strcmp(filterName, "off") == 0)
                GlobalFilter = DatalogFilter::Off;
            else if (strcmp(filterName, "failonly") == 0)
                GlobalFilter = DatalogFilter::Fail;
            else
            {
                uxiError("CEX Error: Unknown or invalid filter type (must be "
                                "on | off | failonly).\n", false);
                return;
            }
            try {
                uxiManager->datalogManager().SetDatalogFilter(GlobalFilter);
            }
            catch (std::exception &e) {
                uxiError(string("Could not set datalog filter ") + e.what());
                return;
            }

            fprintf(stdout, "CEX: Datalogging was turned %s.\n", filterName);
	  }
	
	return;
      }

    // Print the filter for specified index
    else if ((!filterFound) && (index_specified))
      {
        try {
            filterType = uxiManager->datalogManager().GetEnable(index, DatalogDisplayMode::Value).c_str();
        }
        catch (std::exception &e) {
            uxiError(string("Could not get filter. ") + e.what());
            return;
        }

        if (strcmp(filterType, "Dlog:FilterOn") == 0)
            fprintf(stdout, "CEX: Datalog filter for index %i is set to filter on.\n",
                    index);
        else if (strcmp(filterType, "Dlog:FilterOff") == 0)
            fprintf(stdout,
                    "CEX: Datalog filter for index %i is set to filter off.\n",
                    index);
        else if (strcmp(filterType, "Dlog:FailOnly") == 0)
            fprintf(stdout,
                    "CEX: Datalog filter for index %i is set to filter fail.\n",
                    index);
        else
        {
            fprintf(stdout, "CEX: Datalog filter for index %i is set to default.\n",
                    index);
	  }
      }

    // Print the filter for specified method
    else if ((!filterFound) && (method_specified))
      {
        index = findIndexMatchingDlog(method);

        if (index == -1)
        {
            fprintf(stdout, "CEX Error: The datalogging method %s is not active.\n",
                    method);
            return;
        }

        try {
            filterType = uxiManager->datalogManager().GetEnable(index, DatalogDisplayMode::Value).c_str();
        }
        catch (std::exception &e) {
            uxiError(string("Could not get filter. ") + e.what());
            return;
        }

        if (strcmp(filterType, "Dlog:FilterOn") == 0)
            fprintf(stdout,
                    "CEX: Datalog filter for method %s is set to filter on.\n",
                    method);
        else if (strcmp(filterType, "Dlog:FilterOff") == 0)
            fprintf(stdout,
                    "CEX: Datalog filter for method %s is set to filter off.\n",
                    method);
        else if (strcmp(filterType, "Dlog:FailOnly") == 0)
            fprintf(stdout,
                    "CEX: Datalog filter for method %s is set to filter fail.\n",
                    method);
        else
        {
            fprintf(stdout, "CEX: Datalog filter for method %s is set to default.\n",
                    method);
	  }
      }

    // Set the filter for specified index
    else if ((filterFound) && (index_specified))
      {
        string method;
        try {
            method = uxiManager->datalogManager().GetMethod(index, DatalogDisplayMode::Value);
        }
        catch (std::exception &e) {
            stringstream ss;
            ss << "Could not get datalog method at index " << index << ". " << e.what();
            uxiError(ss.str());
            return;
        }
        if (method.empty())
        {
            fprintf(stdout,
                    "CEX Error: Dlog index %i is not associated with any methods.\n",
                    index);
            return;
        }

        string newFilterStr;
        if (strcmp(filterName, "on") == 0)
            newFilterStr = "Dlog:FilterOn";
        else if (strcmp(filterName, "off") == 0)
            newFilterStr = "Dlog:FilterOff";
        else if (strcmp(filterName, "failonly") == 0)
            newFilterStr = "Dlog:FailOnly";
        else if (strcmp(filterName, "default") == 0)
            newFilterStr = "";
        else
        {
            uxiError("Unknown filter type.\n", false);
            return;
        }
        try {
            uxiManager->datalogManager().SetEnable(index, newFilterStr);
        }
        catch (std::exception &e) {
            uxiError(string("Could not set filter. ") + e.what());
            return;
        }
        fprintf(stdout, "CEX: Datalog filter for index %i was set to %s.\n", index,
                filterName);
      }

    // Set the filter for specified method
    else if ((filterFound) && (method_specified))
      {
        index = findIndexMatchingDlog(method);

        if (index == -1)
        {
            fprintf(stdout, "CEX Error: The datalogging method %s is not active.\n",
                    method);
            return;
        }

        string newFilterStr;
        if (strcmp(filterName, "on") == 0)
            newFilterStr = "Dlog:FilterOn";
        else if (strcmp(filterName, "off") == 0)
            newFilterStr = "Dlog:FilterOff";
        else if (strcmp(filterName, "failonly") == 0)
            newFilterStr = "Dlog:FailOnly";
        else if (strcmp(filterName, "default") == 0)
            newFilterStr = "";
        else
        {
            uxiError("Unknown filter type.\n", false);
            return;
        }
        try {
            uxiManager->datalogManager().SetEnable(index, newFilterStr);
        }
        catch (std::exception &e) {
            uxiError(string("Could not set filter. ") + e.what());
            return;
        }
        fprintf(stdout, "CEX: Datalog filter for method %s was set to %s.\n",
                method_buffer, filterName);
    }
    else
        fprintf(stdout,
                "CEX Error: No datalog filters were modified.\n"); // should never
                                                                   // get here
}

/*-h- VOID do_save ()
 *  
 *     do_save saves the loaded program as the same name.
 */
VOID do_save()
    {
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("save");
        else
        {
            fprintf(stdout, "save");
            fprintf(stdout, "\n");
        }
        return;
    }

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (!strcmp(tkn_cur_tok.str, "-s"))
        {
        }
        else
            badopt(tkn_cur_tok.str);
        tkn_typ = tkn_get();
    }

    if (Env.syntax_check)
        return;

    if (isProgramLoaded())
    {
        try {
            string path = uxiManager->testerSession().GetProgramPath();
            uxiManager->programSession().Save(path, true);
        }
        catch (std::exception &e) {
            stringstream ss;
            ss << "Can't save program '" << uxiManager->testerSession().GetProgramName();
            ss << "': " << e.what();
            uxiError(ss.str());
            return;
        }
	fprintf(stdout, "CEX: Program save complete.\n");    
	}
    }

/*
 *    set_summary_option() checks the next token for an "on" or "off"
 * state specifier. If a state is specified, the summary option specified by
 * the EVX_option argument will be set to that state.  If no state is
 * specified, the summary option will be toggled to the opposite of its
 * current state.  The option's new state is returned (or, if only a syntax
 * check is being done, the state the option would have been set to if the
 * command had been executed).
 */
VOID set_summary_option(SummaryType summaryType,
                        const char*      option_name)
{
    // check for "on|off" argument...
    COUNT tkn_typ = tkn_get();

    if (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        check_arg(tkn_cur_tok.str);
        if (strcmp(tkn_cur_tok.str, "off") == 0)
        {
            if (Env.syntax_check)
                return;

            if (!isProgramLoaded())
                return;

            try {
                uxiManager->production().EnableSummary(summaryType, false);
            }
            catch (std::exception &e) {
                stringstream ss;
                ss << "Could not set evx_summary " << option_name << " option to OFF. ";
                ss << e.what();
                uxiError(ss.str());
                return;
            }
            fprintf(stdout, "CEX: evx_summary %s option has been set to OFF.\n",
                    option_name);
            return;
        }
        else if (strcmp(tkn_cur_tok.str, "on") == 0)
        {
            if (Env.syntax_check)
                return;

            try {
                uxiManager->production().EnableSummary(summaryType, true);
            }
            catch (std::exception &e) {
                stringstream ss;
                ss << "Could not set evx_summary " << option_name << " option to ON. ";
                ss << e.what();
                uxiError(ss.str());
                return;
            }

            fprintf(stdout, "CEX: evx_summary %s option has been set to ON.\n",
                    option_name);
            return;
        }
    }

    // if we get here, no "on" or "off" token was found - just toggle the option
    // and put back the token...
    if (Env.syntax_check)
        return;

    bool enabled;
    try {
        enabled = uxiManager->production().IsSummaryEnabled(summaryType);
        uxiManager->production().EnableSummary(summaryType, !enabled);
    }
    catch (std::exception &e) {
        stringstream ss;
        ss << "Could not toggle evx_summary " << option_name << " to " << (enabled ? "OFF" : "ON");
        ss << ". " << e.what();
        uxiError(ss.str());
        return;
    }

    fprintf(stdout, "CEX: evx_summary %s option has been toggled to %s.\n",
            option_name, enabled ? "OFF" : "ON");

    // BE CAREFUL! - this call to tok_back() does NOT reset tkn_cur_tok, it just
    // changes the internal tok pointer so the next call to get_tok() gets the
    // same token again.
    tkn_back();
}

/*-h- VOID print_summary_status()
 *
 */
VOID print_summary_status()
{
    fprintf(stdout, "\nevx_summary status:\n");
    fprintf(stdout, "    site     %s\n",
            uxiManager->production().IsSummaryEnabled(SummaryType::UpdateBreakout) ? "on" : "off");

    switch (uxiManager->production().GetLotSummaryType())
    {
    case LotSummaryType::SublotSummary:
        fprintf(stdout, "    lot_type sublot\n");
        break;
    case LotSummaryType::LotSummary:
        fprintf(stdout, "    lot_type lot\n");
        break;
    }

    fprintf(stdout, "    partial  full %s,  clear %s\n",
            uxiManager->production().IsSummaryEnabled(SummaryType::UpdateFinal) ? "on" : "off",
            uxiManager->production().IsSummaryEnabled(SummaryType::ClearPartial) ? "on" : "off");

    fprintf(stdout, "    final    clear %s\n\n",
            uxiManager->production().IsSummaryEnabled(SummaryType::ClearFinal) ? "on" : "off");

    return;
}

void do_output_summary(LotSummaryType the_lotType,
                           bool           final_report)
{
    try {
        uxiManager->production().SetLotSummaryType(the_lotType);
    }
    catch (std::exception &e) {
        uxiError(string("Could not set LotTypeSummary: ") + e.what());
        return;
    }

   char report[80]  = "";
   char note[1024]  = "";
    const char* site       = (uxiManager->production().IsSummaryEnabled(SummaryType::UpdateBreakout) ? "/By Site" : "");

    if (!final_report)
    {
        strcpy(report, "Partial");
        try {
            uxiManager->production().EnableSummary(SummaryType::UpdateFinal, false);
        }
        catch (std::exception &e) {
            uxiError(string("Could not set EVX_UpdateFinal: ") + e.what());
            return;
        }
        try {
            uxiManager->production().EnableSummary(SummaryType::ClearPartial, false);
        }
        catch (std::exception &e) {
            uxiError(string("Could not set EVX_ClearPartial: ") + e.what());
            return;
        }
        try {
            uxiManager->production().EnableSummary(SummaryType::ClearFinal, false);
        }
        catch (std::exception &e) {
            uxiError(string("Could not set EVX_ClearFinal: ") + e.what());
            return;
        }
    }
    else
    {
        strcpy(report, "Final");
        sprintf(note,
                  "     Clearing results: Sublot%s\n"
                  "     Reseting NextSerial to '1'.\n",
                ((the_lotType == LotSummaryType::LotSummary) ? ", Lot" : ""));

        try {
            uxiManager->production().EnableSummary(SummaryType::UpdateFinal, true);
        }
        catch (std::exception &e) {
            uxiError(string("Could not set EVX_UpdateFinal: ") + e.what());
            return;
        }
        try {
            uxiManager->production().EnableSummary(SummaryType::ClearPartial, true);
        }
        catch (std::exception &e) {
            uxiError(string("Could not set EVX_ClearPartial: ") + e.what());
            return;
        }
        try {
            uxiManager->production().EnableSummary(SummaryType::ClearFinal, (the_lotType == LotSummaryType::LotSummary));
        }
        catch (std::exception &e) {
            uxiError(string("Could not set EVX_ClearFinal: ") + e.what());
            return;
        }
    }

    switch (the_lotType)
    {
    case LotSummaryType::SublotSummary:
    {
        fprintf(stdout, "\nCEX: evx_summary output -- %s/Sublot%s\n%s\n", report,
                site, note);
        try {
            uxiManager->production().OutputPartialSummary(true);
        }
        catch(std::exception &e) {
            uxiError(string("Could not output partial summary: ") + e.what());
            return;
        }
    }
    break;
    case LotSummaryType::LotSummary:
    {
        fprintf(stdout, "\nCEX: evx_summary output -- %s/Lot%s\n%s\n", report, site,
                note);
        try {
            uxiManager->production().OutputFinalSummary(true);
        }
        catch(std::exception &e) {
            // EVXA had 'final1'...leave typo alone, I guess to keep things as similar as possible
            uxiError(string("Could not output final1 summary: ") + e.what()); 
            return;
        }
    }
         break;
   }

   // I did the same as optool's summary.cxx regarding output_evx()
    if (uxiManager->gemServerUp() && (the_lotType == LotSummaryType::LotSummary) && final_report)
        uxiManager->production().EndOfLot(false, false);
}

/*-h- VOID do_evx_summary ()
 *
 *    do_evx_summary will display the summary option states, set option
 * states, clear lot and/or sublot counters, or display lot and sublot summary
 * reports.
 *
 *    NOTE: The "site" option has been changed to a general evx_summary
 * option, since there is only one switch which enables per-site summaries at
 * both the lot (final) and sublot (partial) levels.  However, for backwards
 * compatibility it will continue to be available as an (undocumented) partial
 * and final option as well.
 */
VOID do_evx_summary()
{
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("evxsummary");
        else
        {
            fprintf(stdout, "evx_summary || \n");
            fprintf(stdout, "evx_summary details || \n");
            fprintf(stdout, "evx_summary [clearpartial || clearfinal] ||\n");
            fprintf(stdout, "evx_summary site [on|off] || \n");
            fprintf(stdout,
                    "evx_summary partial [full [on|off]] [clear [on|off]] || \n");
            fprintf(stdout, "evx_summary final clear [on|off] \n");
            fprintf(stdout, "evx_summary output [sublot|lot] [partial|final]\n");
            fprintf(stdout, "evx_summary type [prod|ilqa]\n");
        }
        return;
    }

    COUNT tkn_typ = tkn_get();

    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
    {
        // no options - just display the current option settings...
        print_summary_status();
        return;
    }

    // make sure the argument is in a legal format
    check_arg(tkn_cur_tok.str);

    if (strcmp(tkn_cur_tok.str, "details") == 0)
    {
        if (Env.syntax_check)
            return;
        
        if (!isProgramLoaded())
            return;

        tkn_typ = tkn_get();
        if (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
            cexerr(CEX_OPTION_ERROR,
                   "Additional arguments not allowed with evx_summary details");

        try {
            uxiManager->production().OutputPartialSummary(true);
        }
        catch (std::exception &e) {
            uxiError(string("Could not output partial summary. ") + e.what());
            return;
        }

        try {
            if (uxiManager->production().IsSummaryEnabled(SummaryType::ClearFinal))
            {
                uxiManager->production().EnableSummary(SummaryType::UpdateFinal, true);
            }
        }
        catch (std::exception &e) {
            uxiError(string("Could not set UpdateFinal: ") + e.what());
            return;
        }

        try {
            uxiManager->production().OutputFinalSummary(true);
        }
        catch (std::exception &e) {
            uxiError(string("Could not output final summary. ") + e.what());
            return;
        }
    }
    else if (strcmp(tkn_cur_tok.str, "clearpartial") == 0)
    {
        if (Env.syntax_check)
            return;

        if (!isProgramLoaded())
            return;

        try {
            uxiManager->production().ClearPartialSummary(true);
        }
        catch (std::exception &e) {
            uxiError(string("Could not clear partial summary. ") + e.what());
            return;
        }
        fprintf(stdout, "CEX: cleared partial summary.\n");
    }
    else if (strcmp(tkn_cur_tok.str, "clearfinal") == 0)
    {
        if (Env.syntax_check)
            return;

        if (!isProgramLoaded())
            return;

        try {
            uxiManager->production().ClearFinalSummary(true);
        }
        catch (std::exception &e) {
            uxiError(string("Could not clear final summary. ") + e.what());
            return;
        }
        fprintf(stdout, "CEX: cleared final summary.\n");
    }
    else if (strcmp(tkn_cur_tok.str, "site") == 0)
    {
        set_summary_option(SummaryType::UpdateBreakout, "site");
    }
    else if (strcmp(tkn_cur_tok.str, "partial") == 0)
    {
        tkn_typ = tkn_get();
        check_arg(tkn_cur_tok.str);
        if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
            cexerr(CEX_OPTION_ERROR, "Missing argument to the partial option.\n");

        while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
            if (strcmp(tkn_cur_tok.str, "site") == 0)
            {
                set_summary_option(SummaryType::UpdateBreakout, "site");
            }
            else if (strcmp(tkn_cur_tok.str, "full") == 0)
            {
                set_summary_option(SummaryType::UpdateFinal, "partial full");
            }
            else if (strcmp(tkn_cur_tok.str, "clear") == 0)
            {
                set_summary_option(SummaryType::ClearPartial, "partial clear");
            }
            else
                cexerr(CEX_OPTION_ERROR, "%s is not a valid partial summary option.",
                       tkn_cur_tok.str);

            tkn_typ = tkn_get();
            check_arg(tkn_cur_tok.str);
        }
    }
    else if (strcmp(tkn_cur_tok.str, "final") == 0)
    {
        tkn_typ = tkn_get();
        check_arg(tkn_cur_tok.str);
        if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
            cexerr(CEX_OPTION_ERROR, "Missing argument to the final option.\n");

        while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
            if (strcmp(tkn_cur_tok.str, "site") == 0)
            {
                set_summary_option(SummaryType::UpdateBreakout, "site");
            }
            else if (strcmp(tkn_cur_tok.str, "clear") == 0)
            {
                set_summary_option(SummaryType::ClearFinal, "final clear");
            }
            else
                cexerr(CEX_OPTION_ERROR, "%s is not a valid final summary type.",
                       tkn_cur_tok.str);

            tkn_typ = tkn_get();
            check_arg(tkn_cur_tok.str);
        }
    }
    else if (strcmp(tkn_cur_tok.str, "output") == 0)
    {
        LotSummaryType       lotType     = LotSummaryType::LotSummary;
       bool                 lotGiven    = false;
        bool                 final_report= true;
       bool                 reportGiven = false;
       do
       {
          tkn_typ = tkn_get();
            check_arg(tkn_cur_tok.str);

            if (strcmp(tkn_cur_tok.str, "sublot") == 0)
          {
                lotType  = LotSummaryType::SublotSummary;
                lotGiven = true;
            }
            else if (strcmp(tkn_cur_tok.str, "lot") == 0)
            {
                lotType  = LotSummaryType::LotSummary;
                lotGiven = true;
            }
            else if (strcmp(tkn_cur_tok.str, "partial") == 0)
            {
                final_report      = false;
                reportGiven = true;
            }
            else if (strcmp(tkn_cur_tok.str, "final") == 0)
            {
                final_report      = true;
                reportGiven = true;
            }
            else if ((tkn_typ != TKN_EOL) && (tkn_typ != TKN_COMM))
                cexerr(CEX_OPTION_ERROR, "%s is not a valid output summary type.",
                       tkn_cur_tok.str);
        } while ((tkn_typ != TKN_EOL) && (tkn_typ != TKN_COMM));

        if (Env.syntax_check)
            return;

        if (!isProgramLoaded())
            return;

        if (!lotGiven)
            lotType = uxiManager->production().GetLotSummaryType();
        if (!reportGiven)
            final_report = uxiManager->production().IsSummaryEnabled(SummaryType::UpdateFinal);

        do_output_summary(lotType, final_report);
    }
    else if (strcmp(tkn_cur_tok.str, "type") == 0)
    {
        tkn_typ = tkn_get();
        check_arg(tkn_cur_tok.str);

        if (strcmp(tkn_cur_tok.str, "prod") == 0)
       {
          // Do production summary only
            uxiManager->production().SetSummaryType(SummaryQAProd::ProductionQA);
       }
        else if (strcmp(tkn_cur_tok.str, "ilqa") == 0)
       {
          // Do ilqa summary only
            uxiManager->production().SetSummaryType(SummaryQAProd::InlineQA);
       }
       else
       {
          // Do complete summary
            uxiManager->production().SetSummaryType(SummaryQAProd::CompleteQA);
       }
    }
    else
        cexerr(CEX_OPTION_ERROR, "%s is not a valid option.\n", tkn_cur_tok.str);
}

/*-h- VOID do_power_hdwr ()
 *
 *     do_power_hdwr Will repower the crates, or testhead, or both, depending
 * on the option passed in.
 */
VOID do_power_hdwr()
{

#if DEPRECATED_IN_UXI
    if (Env.help)
        cout << "power_hdwr - NO LONGER SUPPORTED\n";
    else
        uxiError("power_hdwr is not supported");
#else
    POWER_HDWR optionType;
    char option[OPTION_MAXLEN] = "";
    BOOL optionFound = NO;
    
    optionType.inv = NO;
    if (Env.help)
	{
        if (Env.full_help)
            give_full_help("powerhdwr");
        else
            {
            fprintf(stdout, "power_hdwr [-crate [-crt #] | -testhead | -inv]");
            fprintf(stdout, "\n");
            }
        return;
        }

    COUNT tkn_typ = tkn_get();

    if (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
            // make sure the argument is in a legal format
            check_arg(tkn_cur_tok.str);
            if (optionFound)
                cexerr(CEX_TOO_MANY_ARGS,
                       "Multiple option types found, '%s' and '%s'.\n", option,
                       tkn_cur_tok.str);

            strcpy(option, tkn_cur_tok.str);
            if (strcmp(option, "-crate") == 0)
            {
                tkn_typ = tkn_get();
                if (tkn_typ == TKN_INT)
                {
                    optionType.crate_num = tkn_cur_tok.vals.intval;
                    // Partial Powerup does not allow powering the TC alone
                    if (optionType.crate_num <= 0 || optionType.crate_num > LAST_FUSION_CRATE)
                        cexerr(CEX_OPTION_ERROR,
                               "Invalid crate number: %d. Valid crate "
                               "number:[0-63][dig[0-3]]\n",
                               optionType.crate_num);
                }
                else if (tkn_typ == TKN_ID)
                {
                    if (strcmp(tkn_cur_tok.str, "dig0") == 0)
                        optionType.crate_num = VX250_DIG0_CRATE_NUM;
                    else if (strcmp(tkn_cur_tok.str, "dig1") == 0)
                        optionType.crate_num = VX250_DIG1_CRATE_NUM;
                    else if (strcmp(tkn_cur_tok.str, "dig2") == 0)
                        optionType.crate_num = VX250_DIG2_CRATE_NUM;
                    else if (strcmp(tkn_cur_tok.str, "dig3") == 0)
                        optionType.crate_num = VX250_DIG3_CRATE_NUM;
                    else
                        cexerr(CEX_OPTION_ERROR,
                               "Invalid crate number: %s. Valid crate "
                               "number:[0-132][dig[0-3]]\n",
                               tkn_cur_tok.str);
                }
                else
                    cexerr(
                        CEX_OPTION_ERROR,
                        "Invalid crate number! Valid crate number:[1-132][dig[0-3]]\n");
            }
            
            optionType.inv = YES;
            optionFound = YES;  
            tkn_typ = tkn_get();
        }
    }
    else
        fprintf(stdout, "Repower all digital crates without re-inventorying or "
                        "reloading drivers\n");

    // make sure a program is not running if loaded
    if (programControl->isProgramRunning())
        cexerr(CEX_OPTION_ERROR, "A program is running. Reset the tester then do "
                                 "the partial powerup\n");
    if (!testHeadConnection->isTesterReady())
        cexerr(CEX_OPTION_ERROR,
               "Can't do partial powerup if tester is not in the ready state\n");

    if (Env.syntax_check)
        return;

    if (strcmp(option, "-testhead") == 0)
	optionType.type = POWER_HDWR_TH;
    else if (strcmp(option, "-crate") == 0)
	optionType.type = POWER_HDWR_CRATE;
    else if (strcmp(option, "") == 0)
        optionType.type = POWER_HDWR_NO_INV; // the old way
    else
        cexerr(CEX_OPTION_ERROR, "%s is not a valid type.\n", option);

    check_status(testHeadConnection->getStatus(),
                 "Could not power the hardware. %s",
                 testHeadConnection->getStatusBuffer());
    if (testHeadConnection->powerHdwr(optionType) != EVXA::OK)
    {
        cexerr(CEX_OPTION_ERROR,
               "Encountered errors while writing message to EVTC's main thread\n");
        disconnect_and_exit(-1);
    }
    if (optionType.inv)
        sleep(10); // at least 8 seconds waiting for powerPC boards to
                   // settle down before loading the drivers
    else
        sleep(3); // fast if no inventory needed

    while (!(testHeadConnection->isTesterReady()))
    {
        sleep(2);
    }
    fprintf(stdout, "CEX: Done running Partial Powerup.\n");
#endif
    }

/*-h- VOID do_set_skip_pattern_load ()
 *
 *     do_set_skip_pattern_load set the skip_pattern_load flag to YES or NO
 */
VOID do_set_skip_pattern_load()
    {
#if DEPRECATED_IN_UXI
    if (Env.help)
        cout << "set_skip_pattern_load - NO LONGER SUPPORTED\n";
    else
        uxiError("set_skip_pattern_load is not supported");
#else
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("setskippatternload");
        else
        {
            fprintf(stdout, "set_skip_pattern_load <yes|no>");
            fprintf(stdout, "\n");
            }
        return;
        }

    COUNT tkn_typ = tkn_get();
    boolean parm_ok = FALSE;
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
        // make sure the argument is in legal format
        check_arg(tkn_cur_tok.str);
        if (strcmp(tkn_cur_tok.str, "yes") == 0)
        {
            if (!Env.syntax_check)
                skip_pattern_load = YES;
            parm_ok = TRUE;
            }
        else if (strcmp(tkn_cur_tok.str, "no") == 0)
            {
            if (!Env.syntax_check)
                skip_pattern_load = NO;
            parm_ok = TRUE;
            }
        else
            badopt(tkn_cur_tok.str);
        tkn_typ = tkn_get();
        }

    if (!parm_ok)
        {
        printf("Syntax error, usage: 'set_skip_pattern_load <yes|no>'\n");
        return;
        }
    // Do not execute if we are testing syntax only
    if (Env.syntax_check)
        return;

    if (programControl->isProgramLoaded())
        {
        programControl->SetSkipPatternLoad((boolean)skip_pattern_load);
        check_status(
            programControl->getStatus(), "Set to%s load pattern failed: %s",
            skip_pattern_load ? " not" : "", programControl->getStatusBuffer());
        if (programControl->getStatus() == EVXA::OK)
            printf("Set to%s load pattern successful!\n",
                   skip_pattern_load ? " not" : "");
        }
    else // program is not loaded yet - pass to envif
        printf("Set to%s load pattern ok(program is not loaded)!\n",
               skip_pattern_load ? " not" : ""); // do nothing
#endif
}

/*-h- VOID do_get_skip_pattern_load ()
 *
 *     do_get_skip_pattern_load get the skip_pattern_load flag(YES or NO)
 */
VOID do_get_skip_pattern_load()
    {
#if DEPRECATED_IN_UXI
    if (Env.help)
        cout << "get_skip_pattern_load - NO LONGER SUPPORTED\n";
    else
        uxiError("get_skip_pattern_load is not supported");
#else
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("getskippatternload");
        else
        {
            fprintf(stdout, "get_skip_pattern_load");
            fprintf(stdout, "\n");
        }
        return;
    }

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        badopt(tkn_cur_tok.str);
        tkn_typ = tkn_get();
    }

    // Do not execute if we are testing syntax only
    if (Env.syntax_check)
        return;

    if (programControl->isProgramLoaded())
        {
        int rval = programControl->GetSkipPatternLoad();
        check_status(programControl->getStatus(),
                     "Unable to get pattern load status: %s",
                     programControl->getStatusBuffer());
        if (programControl->getStatus() == EVXA::OK)
            printf("Get skip pattern load flag: %s\n", rval ? "yes" : "no");
    }
    else // program is not loaded yet - use current
        printf("Current skip pattern load setting(program not loaded yet): %s\n",
               skip_pattern_load ? "yes" : "no");
#endif
    }

/*-h- VOID do_evx_dlog_failcount ()
 *
 *
 */
VOID do_evx_dlog_failcount()
{
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("evxdlogfc");
        else
        {
            fprintf(stdout, "evx_dlog_failcount <n>");
            fprintf(stdout, "\n");
        }
        return;
    }

    // Get the number
    COUNT tkn_typ = tkn_get();
    if (tkn_typ != TKN_INT)
        cexerr(CEX_ILL_VAL, "command requires an integer, found '%s' instead.\n",
               tkn_cur_tok.str);
    
    int newFailcount = tkn_cur_tok.vals.intval;

    // Make sure that there isn't subsequent garbage on the line
    tkn_need(TKN_EOL);

    // Do not execute if we are testing syntax only
    if (Env.syntax_check)
        return;

    if (!isProgramLoaded())
        return;

    try {
        uxiManager->datalogManager().SetFunctionFailcount(newFailcount);
    }
    catch (std::exception &e) {
        uxiError(string("Could not set function failcount. ") + e.what());
        return;
    }

    fprintf(stdout, "Failcount is now set to %d.\n",
            uxiManager->datalogManager().GetFunctionFailcount());
    return;
}

/*-h- VOID do_evx_dlog_before_failcount ()
 *
 *
 */
VOID do_evx_dlog_before_failcount()
{
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("evxdlogbfc");
        else
        {
            fprintf(stdout, "evx_dlog_before_failcount <n>");
            fprintf(stdout, "\n");
        }
        return;
    }

    // Get the number
    COUNT tkn_typ = tkn_get();
    if (tkn_typ != TKN_INT)
        cexerr(CEX_ILL_VAL, "command requires an integer, found '%s' instead.\n",
               tkn_cur_tok.str);

    int newFailcount = tkn_cur_tok.vals.intval;

    // Make sure that there isn't subsequent garbage on the line
    tkn_need(TKN_EOL);

    // Do not execute if we are testing syntax only
    if (Env.syntax_check)
        return;
    if (!isProgramLoaded())
        return;


    try {
        // No Uxi API, so just use the TestProgData expression directly
        // uxiManager->datalogManager().SetBeforeFailcount(newFailcount);
        uxiManager->programSession().SetExpression("TestProgData.BeforeFailCount", to_string(newFailcount));
    }
    catch (std::exception &e) {
        uxiError(string("Could not set before failcount. ") + e.what());
        return;
    }

    fprintf(stdout, "Before Failcount is now set to %s.\n",
            // No Uxi API, so use TestProgData expression directly
            // uxiManager->datalogManager().GetBeforeFailcount());
            uxiManager->programSession().GetExpression("TestProgData.BeforeFailCount", ExpressionDisplayMode::Value).c_str());
    return;
}

/*-h- VOID do_evx_dlog_after_failcount ()
 *
 *
 */
VOID do_evx_dlog_after_failcount()
{
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("evxdlogafc");
        else
        {
            fprintf(stdout, "evx_dlog_after_failcount <n>");
            fprintf(stdout, "\n");
        }
        return;
    }

    // Get the number
    COUNT tkn_typ = tkn_get();
    if (tkn_typ != TKN_INT)
        cexerr(CEX_ILL_VAL, "command requires an integer, found '%s' instead.\n",
               tkn_cur_tok.str);
    int newFailcount = tkn_cur_tok.vals.intval;

    // Make sure that there isn't subsequent garbage on the line
    tkn_need(TKN_EOL);

    // Do not execute if we are testing syntax only
    if (Env.syntax_check)
        return;

    if (!isProgramLoaded())
        return;

    try {
        uxiManager->datalogManager().SetAfterFailcount(newFailcount);
    }
    catch (std::exception &e) {
        uxiError(string("Could not set after failcount. ") + e.what());
        return;
    }

    // TODO use getter if we ever get one like old code and don't assume like below
    //      but currently do not have a getter function in API.
    fprintf(stdout, "After Failcount is now set to %d.\n",
            newFailcount);
    return;
}

static VOID clear_evx_dlog_method(int index)
    {      
    string method;
    try {
        string method = uxiManager->datalogManager().GetMethod(index, DatalogDisplayMode::Expression);
        if (!method.empty())
            uxiManager->datalogManager().SetMethod(index, "");
    }
    catch (std::exception &e) 
    {} // EVXA didn't seem to care about status...just don't get the removed message

    if (!method.empty())
        fprintf(stdout, "CEX: Removed Evx datalog %d method: %s\n", index,
                method.c_str());
        
    return;
    }

static VOID get_evx_dlog_method(int index)
    {
    string method;
    try {
        method = uxiManager->datalogManager().GetMethod(index, DatalogDisplayMode::Value);
    }
    catch (std::exception &e) 
    {} // EVXA didn't check status

    if (method.empty())
        fprintf(stdout, "No evx datalog method associated with dlog %d\n", index);
    else
        fprintf(stdout, "Evx datalog %d method: %s\n", index, method.c_str());
        
    return;
    }

/*-h- do_evx_dlog_clear_methods ()
 *
 *
 */
VOID do_evx_dlog_clear_methods()
    {
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("evxdlogclrmethods");
        else
            {
            fprintf(stdout, "evx_dlog_clear_methods [ <dlog_index> ]");
            fprintf(stdout, "\n");
            }
        return;
        }

    int   index = -1;
    BOOL  indexFound  = NO;   // if not found, default all
    char* dlog_method = NULL; // dlog method pointer

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
        if (indexFound)
            cexerr(CEX_TOO_MANY_ARGS, "Too many arguments.\n");
        else if (tkn_typ != TKN_INT)
            {
            fprintf(stdout,
                    "CEX Error: expect an positive integer number for dlog index.\n");
            return;
            }
        else if  (tkn_cur_tok.vals.intval < 0 || tkn_cur_tok.vals.intval > 9)
            {
            fprintf(stdout, "CEX Error: valid dlog index is from 0 to 9.\n");
            return;
            }

        index = tkn_cur_tok.vals.intval;
        indexFound = YES;
        tkn_typ = tkn_get();
        }

    if (!isProgramLoaded())
        return;

    if (indexFound)
        {
        clear_evx_dlog_method(index);
        }
    else // all
        {
        for (index = 0; index <= 9; index++)
            clear_evx_dlog_method(index);
        }
    }

/*-h- do_evx_dlog_methods ()
 *
 *
 */
VOID do_evx_dlog_methods()
    {
    if (Env.help)
        {
        if (Env.full_help)
            give_full_help("evxdlogmethods");
        else
            {
            fprintf(stdout, "evx_dlog_methods [ <dlog_index> ]");
            fprintf(stdout, "\n");
            }
        return;
        }

    int   index = -1;
    BOOL  indexFound  = NO;   // if not found, default all

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        if (indexFound)
            cexerr(CEX_TOO_MANY_ARGS, "Too many arguments.\n");
        else if (tkn_typ != TKN_INT)
        {
            fprintf(stdout,
                    "CEX Error: expect an positive integer number for dlog index.\n");
            return;
        }
        else if (tkn_cur_tok.vals.intval < 0 || tkn_cur_tok.vals.intval > 9)
        {
            fprintf(stdout, "CEX Error: valid dlog index is from 0 to 9.\n");
            return;
        }

        index      = tkn_cur_tok.vals.intval;
        indexFound = YES;
        tkn_typ    = tkn_get();
    }

    if (indexFound)
    {
        get_evx_dlog_method(index);
    }
    else // all
    {
        for (index = 0; index <= 9; index++)
            get_evx_dlog_method(index);
        }
    }
    
/*-h- VOID do_evx_dlog_sample_rate ()
 *
 *
 */
VOID do_evx_dlog_sample_rate()
{
  char        rate_buffer[50];
  char        method_buffer[30];
  char*       rate_string = &rate_buffer[0];
  char*       method = &method_buffer[0];
  BOOL        rateFound = NO;
  int         index = -1, rate = -1, method_specified = 0, index_specified = 0;
  
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("evxdlogsamplerate");
      else
	{
            fprintf(stdout,
                    "evx_dlog_sample_rate [-m <method> | -n <dlog_index>] <n>");
            fprintf(stdout, "\n");
	}
      return;
    }
  
  COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
      // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (rateFound)
            cexerr(CEX_TOO_MANY_ARGS, "Too many arguments.\n");
      
      // grab a specified method if given
        if (strcmp(tkn_cur_tok.str, "-m") == 0)
	{
	  tkn_typ = tkn_get();
	  strcpy(method_buffer, tkn_cur_tok.str);
	  method_specified = 1;
	}
      // grab a specified index if given
        else if (strcmp(tkn_cur_tok.str, "-n") == 0)
	{
            tkn_need(TKN_INT);
	  index = tkn_cur_tok.vals.intval;
	  if (index < 0 || index > 9)
	    {
                fprintf(stdout, "CEX Error: Valid dlog indices are from 0-9.\n");
	      return; 
	    }
	  index_specified = 1;
	}
      // grab the actual rate
      else
	{
  	  if (tkn_typ != TKN_INT)
  	    {
                fprintf(stdout,
                        "CEX Error: Rate must be a valid positive integer value.\n");
  	      return;
  	    }
	  rate = tkn_cur_tok.vals.intval;
            strcpy(rate_buffer, tkn_cur_tok.str);
	  rateFound = YES;
	}
      tkn_typ = tkn_get();
    }
  
    if (Env.syntax_check)
    return;
  
    if (!isProgramLoaded())
        return;

    // Error Checking
    if ((!method_specified) && (!index_specified))
    {
        fprintf(stdout,
                "CEX Error: Must specify either a valid method or dlog index.\n");
        return;
    }
    if ((method_specified) && (index_specified))
    {
        fprintf(stdout,
                "CEX Error: Must specify EITHER a valid method OR a dlog index.\n");
      return;
    }
  if ((!rateFound) | (rate == -1))
    {
        fprintf(stdout,
                "CEX Error: Must include the rate (a positive integer value).\n");
      return;
    }
  if (rate <= 0) 
    {
        fprintf(stdout,
                "CEX Error: Rate must be a valid positive integer value.\n");
      return;
    }

  // Handle method/index and call EVXA functions
  if (method_specified)
    {
        index = findIndexMatchingDlog(method);
      if (index == -1)
	{
            fprintf(stdout, "CEX Error: The datalogging method %s was not found.\n",
                    method);
	  return;
	}
      
        try {
            uxiManager->datalogManager().SetSampleFrequency(index, rate_string);
        }
        catch (std::exception &e) {
            uxiError(string("Could not set sample frequency. ") + e.what());
            return;
        }

      fprintf(stdout, "Sample rate for method %s set to %s.\n", method, 
                uxiManager->datalogManager().GetSampleFrequency(index).c_str());
    return;
    }
    else if (index_specified)
    {
        string rMethod;
        try {
            rMethod = uxiManager->datalogManager().GetMethod(index, DatalogDisplayMode::Value);
        }
        catch (std::exception &e) {
        }
        if (rMethod.empty())
        {
            fprintf(stdout,
                    "CEX Error: Dlog index %i is not associated with any methods.\n",
                    index);
            return;
        }

        try {
            uxiManager->datalogManager().SetSampleFrequency(index, rate_string);
        }
        catch (std::exception &e) {
            uxiError(string("Could not set sample frequency. ") + e.what());
            return;
        }

      fprintf(stdout, "Sample rate for dlog%i set to %s.\n", index, 
                uxiManager->datalogManager().GetSampleFrequency(index).c_str());
    return;
    }
  else 
    {  
      // We should never get here
      fprintf(stdout, "CEX Error: Neither a method or index was specified.");
    }
}

/*-h- VOID do_evx_dlog_testID ()
 *
 *
 */
VOID do_evx_dlog_testID()
{

  char        testID_buffer[50];
  char        method_buffer[30];
  char*       testID_string = &testID_buffer[0];
  char*       method = &method_buffer[0];
  BOOL        testIDFound = NO;
  int         index = -1, method_specified = 0, index_specified = 0, clearing = 0;
  
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("evxdlogtestid");
      else
	{
            fprintf(stdout,
                    "evx_dlog_testID [-m <method> | -n <dlog_index>] <string>");
            fprintf(stdout, "\n");
	}
      return;
    }
  
    tkn_set_delims("", 0);
  COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
      // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (testIDFound)
            cexerr(CEX_TOO_MANY_ARGS, "Too many arguments.\n");
      
      // grab a specified method if given
        if (strcmp(tkn_cur_tok.str, "-m") == 0)
	{
	  tkn_typ = tkn_get();
	  strcpy(method_buffer, tkn_cur_tok.str);
	  method_specified = 1;
	}
      // grab a specified index if given
        else if (strcmp(tkn_cur_tok.str, "-n") == 0)
	{
            tkn_need(TKN_INT);
	  index = tkn_cur_tok.vals.intval;
	  if (index < 0 || index > 9)
	    {
                fprintf(stdout, "CEX Error: Valid dlog indices are from 0-9.\n");
	      return; 
	    }
	  index_specified = 1;
	}
      // grab the actual testID
      else
	{
            strcpy(testID_buffer, tkn_cur_tok.str);
	  testIDFound = YES;

          // Restore the original delimiters
            tkn_set_delims(", [ ] <: :>", CEX_COMMA, CEX_LEFT_SET, CEX_RIGHT_SET,
                           CEX_LEFT_LIST, CEX_RIGHT_LIST);
	}
      tkn_typ = tkn_get();
    }
  
    if (Env.syntax_check)
    return;
  
    if (!isProgramLoaded())
        return;

    // Error Checking
    if ((!method_specified) && (!index_specified))
    {
        fprintf(stdout,
                "CEX Error: Must specify either a valid method or dlog index.\n");
        return;
    }
    if ((method_specified) && (index_specified))
    {
        fprintf(stdout,
                "CEX Error: Must specify EITHER a valid method OR a dlog index.\n");
      return;
    }
  if (!testIDFound)
    {
        fprintf(stdout,
                "CEX Error: Must include the testID string or 'clear' to clear.\n");
      return;
    }

  if (strcmp(testID_string, "clear") == 0)
    {
        testID_string = (char*)"";
      clearing = 1;
    }
    else
        testID_string = add_single_quotes(testID_string); // TODO do we need this for Uxi??

  // Handle method/index and call EVXA functions
  if (method_specified)
    {
        index = findIndexMatchingDlog(method);
      if (index == -1)
	{
            fprintf(stdout, "CEX Error: The datalogging method %s was not found.\n",
                    method);
	  return;
	}
      
        try {
            uxiManager->datalogManager().SetTestIdFilter(index, testID_string);
        }
        catch (std::exception &e) {
            uxiError(string("Could not set testID string. ") + e.what());
            return;
        }

        if (clearing)
            fprintf(stdout, "TestID string for method %s has been cleared.\n",
                    method);
      else
        fprintf(stdout, "TestID string for method %s set to %s.\n", method, 
                    uxiManager->datalogManager().GetTestIdFilter(index, DatalogDisplayMode::Expression).c_str());

    return;
    }
  else if (index_specified)
    {
        string rMethod;
        try {
            rMethod = uxiManager->datalogManager().GetMethod(index, DatalogDisplayMode::Value);
        }
        catch (std::exception &e)
        {}
        if (rMethod.empty())
        {
            fprintf(stdout,
                    "CEX Error: Dlog index %i is not associated with any methods.\n",
                    index);
            return;
        }

        try {
            uxiManager->datalogManager().SetTestIdFilter(index, testID_string);
        }
        catch (std::exception &e) {
            uxiError(string("Could not set testID string. ") + e.what());
            return;
        }

        if (clearing)
        fprintf(stdout, "TestID string for dlog%i has been cleared.\n", index);
      else
        fprintf(stdout, "TestID string for dlog%i set to %s.\n", index, 
                    uxiManager->datalogManager().GetTestIdFilter(index, DatalogDisplayMode::Expression).c_str());

    return;
    }
  else 
    {  
      // We should never get here
      fprintf(stdout, "CEX Error: Neither a method or index was specified.");
    }
}

// add_single_quotes(char*) - adds single quotes to a string, returns pointer
// to new string

char* add_single_quotes(char* buff)
{
  static char temp[3000];
  strcpy(temp, "'");
  strcat(temp, buff);
  strcat(temp, "'");
  buff = &temp[0];
    return (buff);
}

/*-h- VOID do_stored_state ()
 *  
 *     do_stored_state -- enable/disable stored states
 */
VOID do_stored_state()
{
    if (Env.help)
   {
        if (Env.full_help)
            give_full_help("stored_state");
        else
            fprintf(stdout, "stored_state [on|off]\n");
      return;
   }

   int   state   = -1;
   COUNT tkn_typ = tkn_get();

    if ((tkn_typ != TKN_EOL) && (tkn_typ != TKN_COMM))
   {
        check_arg(tkn_cur_tok.str);
        if (strcmp(tkn_cur_tok.str, "off") == 0)
            state = 0;
        else if (strcmp(tkn_cur_tok.str, "on") == 0)
            state = 1;
        else
            state = -2; // syntax error
    }

    // Do not execute if we are testing syntax only
    if (Env.syntax_check)
        return;

    // Is a program already loaded?
    if (!isProgramLoaded())
        return;

    bool useStoredState = false;
    if (state < 0)
    {
        switch (state)
         {
         case -1: // No input args, report the current setting
            {
                try {
                    useStoredState = uxiManager->programSession().IsPerformanceStateEnabled(PerformanceState::PerformanceUseStoredStates);
                }
                catch (std::exception &e) {
                    uxiError(string("Could not query stored state status. ") + e.what());
                    return;
                }
                fprintf(stdout, "CEX: Stored state %s.\n",
                        useStoredState ? "enabled" : "disabled");
            }
           break;
         case -2: // Syntax error on input
            cexerr(CEX_NEED_ONOFF_SWITCH, "Must specify 'on' or 'off'.\n");
           break;
         }
     }
   else // We got an "on" or "off" request. Handle the request here.
     {
        try {
            uxiManager->programSession().EnablePerformanceState(PerformanceState::PerformanceUseStoredStates, (state==1));
        }
        catch (std::exception &e) {
            uxiError(string("Could not change stored state. ") + e.what());
            return;
        }

        fprintf(stdout, "CEX: Stored state %s.\n", state ? "enabled" : "disabled");
    }
}

VOID do_program_state()
{
    const char* name = "program_state";
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help(name);
        else
            fprintf(stdout, "%s\n", name);
        return;
    }

    // ProgramControl function returns a hardcoded MAX_EVX_PROGRAM_STATE
    // TODO - remove support completely?
    fprintf(stdout, "69\n");//, MAX_EVX_PROGRAM_STATE);
}

VOID do_tester_state()
{
    const char* name = "tester_state";
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help(name);
        else
            fprintf(stdout, "%s\n", name);
        return;
    }

    // ProgramControl has a hardcoded MAX_EVX_STATE - total garbage function
    // TODO - remove support completely?
    fprintf(stdout, "24\n");//, MAX_EVX_STATE);
}

VOID do_total_crashes()
{
    const char* name = "total_crashes";
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help(name);
        else
            fprintf(stdout, "%s\n", name);
        return;
    }

    if (Env.syntax_check)
        return;
   int num_crit_crash = 0; 
   int num_non_crit_crash = 0;
    // ProgramControl function is garbage and hardcoded 0, 0
    // TODO - remove support completely?
    fprintf(stdout, "%d %d\n", num_crit_crash, num_non_crit_crash);
}

VOID do_process_status()
{
    const char* name = "process_status";
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help(name);
        else
            fprintf(stdout, "%s\n", name);
        return;
    }

    if (Env.syntax_check)
        return;
    // ProgramControl function is hardcoded garbage
    // TODO - remove support completely?
    // fprintf(stdout, "%s\n",
    cout << "good" << endl;
}

VOID do_processes_hung()
{
    const char* name = "processes_hung";
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help(name);
        else
            fprintf(stdout, "%s\n", name);
        return;
    }

    if (Env.syntax_check)
        return;
    // ProgramControl function is hardcoded garbage
    // TODO - remove support completely?
    // EVX_PROCESS_HEALTH_STATE process_health = EVX_PROCESS_END_STATE;
    cout << "NOT HUNG" << endl;
}

VOID do_tester_health_dump()
{
    const char* name = "tester_health_dump";
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help(name);
        else
            fprintf(stdout, "%s\n", name);
        return;
    }

    if (Env.syntax_check)
        return;
    // ProgramControl function does NOTHING
    // TODO - remove support completely?
}
/*-h- VOID do_start_profiler ()
 *  
 *     do_start_profiler finishes parsing and set either
 * IndividualTestProfiling or WholeProgramProfiling and executing a start
 * command
 */
VOID do_start_profiler()
{
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("start_profiler");
        else
        {
            fprintf(
                stdout,
                "start_profiler [<pathname>] [-program] [-level] [-nowfc] [-html]");
            fprintf(stdout, "\n");
            }
        return;
        }

    BOOL    path_given = NO;
    BOOL    individual_test = YES;
    BOOL    level_transfer  = NO;
    BOOL    wfc_transfer    = YES;
    BOOL    html_transfer   = NO;
    TEXT    path[CANONICAL_LEN]; // see include/paths.h for reason for size

    /* set up the default path that will get overwritten if a path is specified
   */
    strcpy(path, "/tmp/default_profiler_dir");

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);

        if (strcmp(tkn_cur_tok.str, "-program") == 0)
	    {
	    individual_test = NO;
	    }
        else if (strcmp(tkn_cur_tok.str, "-level") == 0)
	   level_transfer = YES;
        else if (strcmp(tkn_cur_tok.str, "-nowfc") == 0)
	   wfc_transfer = NO;
        else if (strcmp(tkn_cur_tok.str, "-html") == 0)
	   html_transfer = YES;
        else
            {
            if (path_given)
                {
                cexerr(CEX_TOO_MANY_ARGS, "Multiple pathname given, '%s' and '%s'.\n",
                       path, tkn_cur_tok.str);
                }
            strcpy(path, tkn_cur_tok.str);
            path_given = YES;
            }

        tkn_typ = tkn_get();
        }

    // Do not execute if we are testing syntax only
    if (Env.syntax_check)
        return;

    // Is a program already loaded?
    if (!isProgramLoaded())
        return;
    
    try {
        uxiManager->profiler().SetPath(path);
        uxiManager->profiler().EnableAsciiWaveform(level_transfer);
        uxiManager->profiler().EnableWaveformObjectGeneration(wfc_transfer);
        uxiManager->profiler().EnableHtmlSummary(html_transfer);
        uxiManager->profiler().SetMode(individual_test ? ProfilerMode::ProfilerTest : ProfilerMode::ProfilerProgram);
        // need to set sample size?
        uxiManager->profiler().Start();
    }
    catch (std::exception &e) {
        uxiError(string("Could not start profiler. ") + e.what());
    }
}
/*-h- VOID do_enable_profiler ()
 *  
 *     do_enable_profiler set either IndividualTestProfiling or WholeProgramProfiling
 */
VOID do_enable_profiler ()
    {
    if ( Env.help )
        {
        if ( Env.full_help )
            give_full_help ( "enable_profiler" );
        else
            {
            fprintf ( stdout, "enable_profiler [<pathname>] [-program] [-level] [-nowfc] [-html]");
            fprintf ( stdout, "\n");
            }
        return;
        }

    BOOL    path_given = NO;
    BOOL    individual_test = YES;
    BOOL    level_transfer  = NO;
    BOOL    wfc_transfer    = YES;
    BOOL    html_transfer   = NO;
    TEXT    path[CANONICAL_LEN]; // see include/paths.h for reason for size

    /* set up the default path that will get overwritten if a path is specified */
    strcpy (path, "/tmp/default_profiler_dir");
    
    COUNT tkn_typ = tkn_get();
    while ( tkn_typ != TKN_EOL && tkn_typ != TKN_COMM )
        {
      // make sure the argument is in a legal format
        check_arg ( tkn_cur_tok.str );

	if ( strcmp(tkn_cur_tok.str , "-program") == 0)
	    {
	    individual_test = NO;
	    }
	else if( strcmp( tkn_cur_tok.str, "-level" ) == 0 )
	   level_transfer = YES;
	else if( strcmp( tkn_cur_tok.str, "-nowfc" ) == 0 )
	   wfc_transfer = NO;
	else if( strcmp( tkn_cur_tok.str, "-html" ) == 0 )
	   html_transfer = YES;
        else
            {
            if ( path_given )
                {
                cexerr ( CEX_TOO_MANY_ARGS, "Multiple pathname given, '%s' and '%s'.\n",
                     path, tkn_cur_tok.str );
                }
            strcpy ( path, tkn_cur_tok.str );
            path_given = YES;
            }

        tkn_typ = tkn_get();
        }

    // Do not execute if we are testing syntax only
    if ( Env.syntax_check ) return;

    // Is a program already loaded?
    if (!isProgramLoaded())
	{
        uxiError("There is no program loaded.\n");
	    return;
	}
    if (path && path[0]) uxiManager->profiler().SetPath( path );
    uxiManager->profiler().SetMode( individual_test ? ProfilerMode::ProfilerTest : ProfilerMode::ProfilerProgram );
    // uxiManager->profiler().SetLevel(level_transfer);
    uxiManager->profiler().EnableWaveformObjectGeneration(wfc_transfer );
    uxiManager->profiler().EnableHtmlSummary(html_transfer);
    }

/*-h- VOID do_disable_profiler ()
 *  
 *     do_disable_profiler disables the profiler
 */
VOID do_disable_profiler ()
    {
    if ( Env.help )
        {
        if ( Env.full_help )
            give_full_help ( "disable_profiler" );
        else
            {
            fprintf ( stdout, "disable_profiler");
            fprintf ( stdout, "\n");
            }
        return;
        }

    // Do not execute if we are testing syntax only
    if ( Env.syntax_check ) return;

    // Is a program already loaded?
    if (!isProgramLoaded())
	{
        uxiError("There is no program loaded.\n");
	    return;
	}
    uxiManager->profiler().SetMode( ProfilerMode::ProfilerOff );
    }


// struct LotInfoNName
// {
//     EVX_LOTINFO_TYPE my_type;
//     bool             my_read;
//     bool             my_write;
//     const char*      my_name;
//     const char*      my_default;
// } LotInfoTable[] = {
//     {EVX_LotUser, true, false, "User", NULL},
//     {EVX_LotOperator, true, true, "Operator", NULL},
//     {EVX_LotStartTime, true, false, "StartTime", NULL},
//     {EVX_LotShift, true, true, "Shift", NULL},
//     {EVX_LotDevice, true, true, "DeviceName", NULL},
//     {EVX_LotNextSerial, true, true, "NextSerial", NULL},
//     {EVX_LotLotID, true, true, "LotID", NULL},
//     {EVX_LotSublotID, true, true, "SublotID", NULL},
//     {EVX_LotProductID, true, true, "ProductID", NULL},
//     {EVX_LotWaferID, true, true, "WaferID", NULL},
//     {EVX_LotFabricationID, true, true, "FabricationID", NULL},
//     {EVX_LotProberHandlerID, true, true, "ProberHandlerID", NULL},
//     {EVX_LotLotState, true, true, "Status", "NewTest"},
//     {EVX_LotLotStatus, true, true, "BurnIn", "PreBurn"},
//     {EVX_LotLotDescription, true, true, "Description", NULL},
//     {EVX_LotHead, false, false, NULL, NULL}};

struct LotInfoUxiName
{
    LotInfoType my_type;

      bool             my_read;
      bool             my_write;
      const char*      my_name;
      const char*      my_default;
} LotInfoTableUxi[] = {
    {LotInfoType::User, true, false, "User", NULL},
    {LotInfoType::Operator, true, true, "Operator", NULL},
    {LotInfoType::StartTime, true, false, "StartTime", NULL},
    {LotInfoType::Shift, true, true, "Shift", NULL},
    {LotInfoType::Device, true, true, "DeviceName", NULL},
    {LotInfoType::NextSerial, true, true, "NextSerial", NULL},
    {LotInfoType::LotId, true, true, "LotID", NULL},
    {LotInfoType::SublotId, true, true, "SublotID", NULL},
    {LotInfoType::ProductId, true, true, "ProductID", NULL},
    {LotInfoType::WaferId, true, true, "WaferID", NULL},
    {LotInfoType::FabricationId, true, true, "FabricationID", NULL},
    {LotInfoType::ProberHandlerId, true, true, "ProberHandlerID",
     NULL},
    {LotInfoType::LotState, true, true, "Status", "NewTest"},
    {LotInfoType::LotStatus, true, true, "BurnIn", "PreBurn"},
    {LotInfoType::LotDescription, true, true, "Description", NULL},
    {LotInfoType::Head, false, false, NULL, NULL}};

//------------------------------------------------------------------------------
/*-h- VOID do_get_lot_info ()
 *
 *    do_get_lot_into will get Lot Information 
 *
 */
VOID do_get_lot_info()
{
    if (Env.help)
   {
        if (Env.full_help)
            give_full_help("get_lot_info");
        else
            fprintf(stdout, "get_lot_info < identifier | all >\n");
      return;
   }

   bool         all_info = false;
   bool       given_type = false;
   const char*      name = "";
    LotInfoType type       = LotInfoType::Head;

   COUNT tkn_type = tkn_get();
    while ((tkn_type != TKN_EOL) && (tkn_type != TKN_COMM))
   {
        check_arg(tkn_cur_tok.str); // make sure is in a legal format
        if (strcmp(tkn_cur_tok.str, "all") == 0)
      {
         all_info = true;
      }
      else
      {
         bool found_type = false;
            for (int ii = 0; LotInfoTableUxi[ii].my_name && !found_type; ++ii)
                if (strcmp(tkn_cur_tok.str, LotInfoTableUxi[ii].my_name) == 0)
            {
                    if (LotInfoTableUxi[ii].my_read)
               {
                        type       = LotInfoTableUxi[ii].my_type;
                        name       = LotInfoTableUxi[ii].my_name;
                  given_type = true;
                  found_type = true;
               }
                    else
                        badopt(tkn_cur_tok.str);
                }

            if (!found_type)
                badopt(tkn_cur_tok.str);
        }

        tkn_type = tkn_get();
    }

    if (!all_info && !given_type)
        cexerr((LWORD)CEX_OPTION_ERROR,
               "Missing identifier to the get_lot_info command.\n");

    if (Env.syntax_check)
        return; // no execute cause of syntax checking

    if (!isProgramLoaded())
        return;

    for (int ii = 0; LotInfoTableUxi[ii].my_name; ++ii)
        if (all_info || (LotInfoTableUxi[ii].my_type == type))
        {
            string info;
            try
            {
                info = uxiManager->production().GetLotInformation(
                    LotInfoTableUxi[ii].my_type);
                cout << LotInfoTableUxi[ii].my_name << " : " << info << "\n";
            }
            catch (std::exception& e)
            {
                uxiError("Couldn't retrieve Lot Information");
                return;
            }
      }
}

//------------------------------------------------------------------------------
/*-h- VOID do_set_lot_info ()
 *
 *    do_set_lot_into will set Lot Information 
 *
 */
VOID do_set_lot_info()
{
    if (Env.help)
   {
        if (Env.full_help)
            give_full_help("set_lot_info");
        else
            fprintf(stdout, "set_lot_info <identifier> <string>\n");
        return;
    }

    COUNT tkn_typ = tkn_get();
    if ((tkn_typ == TKN_EOL) || (tkn_typ == TKN_COMM))
        cexerr(CEX_OPTION_ERROR, "Mising identifier name.\n");

    check_arg(tkn_cur_tok.str);

    bool             found_type = false;
    LotInfoType type       = LotInfoType::Device;
   const char*      name = "";
   const char*  no_value = "";

    for (int ii = 0; LotInfoTableUxi[ii].my_name && !found_type; ++ii)
        if (strcmp(tkn_cur_tok.str, LotInfoTableUxi[ii].my_name) == 0)
      {
            if (LotInfoTableUxi[ii].my_write)
         {
                name = LotInfoTableUxi[ii].my_name;
                type = LotInfoTableUxi[ii].my_type;
                if (LotInfoTableUxi[ii].my_default)
                    no_value = LotInfoTableUxi[ii].my_default;
                found_type = true;
            }
            else
                cexerr(CEX_OPTION_ERROR,
                       "%s identifier is read only fields and thus not available for "
                       "modification.",
                       tkn_cur_tok.str);
        }

    if (!found_type)
        badopt(tkn_cur_tok.str);

    if (Env.syntax_check)
        return; // no execute cause of syntax checking

    if (!isProgramLoaded())
        return;

    const char* value = extractExpressionValue(tkn_rest_line());
    if (!value || !value[0])
        value = no_value;

    try {
        uxiManager->production().SetLotInformation(type, value);
    }
    catch (std::exception &e) {
        stringstream ss;
        ss << "Could not set lot info '" << name << "': " << e.what();
        uxiError(ss.str());
        return;
    }

    fprintf(stdout, "CEX: Lot Info '%s' was set to the value of '%s'.\n", name,
            value);
}

//------------------------------------------------------------------------------
/*-h- VOID do_get_lot_retest ()
 *
 *    do_get_lot_retest will display the LotRetest setup
 *
 */
VOID do_get_lot_retest()
{
    if (Env.help)
   {
        if (Env.full_help)
            give_full_help("get_lot_retest");
        else
            fprintf(stdout, "get_lot_retest\n");
        return;
    }

    if (!isProgramLoaded())
        return;

#if DEPRECATED_IN_UXI
    if (Env.help)
        cout << "get_lot_retest - NO LONGER SUPPORTED\n";
    else
        uxiError("get_lot_retest is not supported");
#else
    // bool                     is_lot_retest = false;
    // std::vector<int>         hwbins;
    // std::vector<std::string> binnames;
    // int                      num_bins = 0;
    // programControl->getLotRetest(is_lot_retest, binnames);
    // num_bins = binnames.size();
    // if (num_bins == 0)
    // {
    //     programControl->getLotRetest(is_lot_retest, hwbins);
    //     num_bins = hwbins.size();
    // }

    // fprintf(stdout, "Lot Retest is %s, number of retest bins = %d\n",
    //         is_lot_retest ? "on" : "off", num_bins);
    // if (binnames.size() > 0)
    // {
    //     for (int ii = 0; ii < num_bins; ii++)
    //         fprintf(stdout, "    %2d: bin name = %s\n", ii, binnames[ii].c_str());
    // }
    // else if (hwbins.size() > 0)
    // {
    //     for (int ii = 0; ii < num_bins; ii++)
    //         fprintf(stdout, "    %2d: bin number = %d\n", ii, hwbins[ii]);
    // }
#endif
}

//------------------------------------------------------------------------------
/*-h- VOID do_set_lot_retest ()
 *
 *    do_set_lot_retest will set LotRetest information
 *
 */
VOID do_set_lot_retest()
{
    if (Env.help)
   {
        if (Env.full_help)
            give_full_help("set_lot_retest");
        else
            fprintf(stdout, "set_lot_retest on | off [<hw bin number>...]\n");
        fprintf(stdout, "set_lot_retest on | off [<bin name>...]\n");
      return;
   }

   bool error_found =  false;
   COUNT tkn_typ = tkn_get();
    if ((tkn_typ == TKN_EOL) || (tkn_typ == TKN_COMM))
    {
        cexerr(CEX_OPTION_ERROR, "Mising on/off setting.\n");
        error_found = true;
    }

    check_arg(tkn_cur_tok.str);
    bool is_lot_retest = false;
    if (strcmp(tkn_cur_tok.str, "on") == 0)
       is_lot_retest = true;
    else if (strcmp(tkn_cur_tok.str, "off") == 0)
       is_lot_retest = false;
    else
    {
        cexerr(CEX_ILL_VAL, "First argument must be \"on\" or \"off\".\n");
       error_found = true;
   }

   std::vector<int> hwbins;
   std::vector<std::string> binnames;
   int dat_type = -1;
   std::set<int> found_ints;
   tkn_typ = tkn_get();
    if (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
            if (tkn_typ == TKN_INT)
            {
                if ((dat_type < 0) || (dat_type == 0))
                {
                   dat_type = 0;
                   int bin_num = tkn_cur_tok.vals.intval;
                    if (found_ints.find(bin_num) == found_ints.end())
                    {
                       hwbins.push_back(bin_num);
                       found_ints.insert(bin_num);
                   }
               }
                else
                {
                    cexerr(CEX_ILL_VAL, "Bin list type is string, received integer: %d",
                           tkn_cur_tok.vals.intval);
                    error_found = true;
                }
            }
            else if (tkn_cur_tok.str != NULL)
            {
                if ((dat_type < 0) || (dat_type == 1))
                {
                   dat_type = 1;
                   binnames.push_back(tkn_cur_tok.str);
               }
                else
                {
                    cexerr(CEX_ILL_VAL, "Bin list type is integer, received string: %s",
                           tkn_cur_tok.str);
                   error_found = true;
               }
           }
           tkn_typ = tkn_get();
       }
   }

    if (!isProgramLoaded())
        return;

#if DEPRECATED_IN_UXI
    if (Env.help)
        cout << "set_lot_retest - NO LONGER SUPPORTED\n";
    else
        uxiError("set_lot_retest is not supported");
#else
    // if (error_found == false)
    // {
    //     if (dat_type == 1) // string array
    //         programControl->setLotRetest(is_lot_retest, binnames);
    //     else
    //         programControl->setLotRetest(is_lot_retest, hwbins);

    //     check_status(programControl->getStatus(), "Could not set lot retest '%s'",
    //                  programControl->getStatusBuffer());
    //     fprintf(stdout, "CEX: Lot Retest was set to '%s'.\n",
    //             is_lot_retest ? "on" : "off");
    // }
    // else
    //     fprintf(stdout,
    //             "CEX: Lot Retest was not updated due to errors in input.\n");
#endif
}

//------------------------------------------------------------------------------
/*-h- VOID do_set_start_of_lot ()
 *
 *    do_set_lot_into will call setStartOfLot 
 *
 */
VOID do_set_start_of_lot()
{
    if (Env.help)
   {
        if (Env.full_help)
            give_full_help("set_start_of_lot");
        else
            fprintf(stdout, "set_start_of_lot [lot_id]\n");
        return;
    }

    BOOL found = FALSE;
    char lot_id[BUFSIZ];
    COUNT tkn_typ = tkn_get();
    
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (found)
            cexerr(CEX_TOO_MANY_ARGS, "Multiple lot id's given, '%s' and '%s'.\n",
		     lot_id, tkn_cur_tok.str);
        strcpy(lot_id, tkn_cur_tok.str);
	found = TRUE;
        tkn_typ = tkn_get();
        }
    
    if (Env.syntax_check)
	return;
    
    if (!isProgramLoaded())
        return;

    if (found)
    {
        try {
            uxiManager->production().StartOfLot(lot_id);
        }
        catch (std::exception &e) {
            uxiError(string("Could not send start of lot. ") + e.what());
            return;
        }
        fprintf(stdout, "CEX: start of lot sent. Lot ID is set to %s.\n", lot_id);
    }
    else
    {
        try {
            uxiManager->production().StartOfLot(""); // TODO - can StartOfLot work without lotid??
        }
        catch (std::exception &e) {
            uxiError(string("Could not send start of lot. ") + e.what());
            return;
        }
        fprintf(stdout, "CEX: start of lot sent.\n");
    }
}

//------------------------------------------------------------------------------
/*-h- VOID do_set_end_of_lot ()
 *
 *    do_set_lot_into will call setEndOfLot 
 *
 */
VOID do_set_end_of_lot()
{
    if (Env.help)
   {
        if (Env.full_help)
            give_full_help("set_end_of_lot");
        else
            fprintf(stdout, "set_end_of_lot\n");
        return;
    }

    COUNT tkn_typ = tkn_get();

    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        cexerr(CEX_TOO_MANY_ARGS,
               "argument to set_end_of_lot not expected, '%s'.\n", tkn_cur_tok.str);
    }

    if (Env.syntax_check)
        return;

    if (!isProgramLoaded())
        return;

    try {
        // following prior EVXA impl - hardcoded summary, no wait
        uxiManager->production().EndOfLot(true, false); 
    }
    catch (std::exception &e) {
        uxiError(string("Could not send end of lot") + e.what());
        return;
    }
    fprintf(stdout, "CEX: end of lot sent.\n");
}

//------------------------------------------------------------------------------
/*-h- VOID do_set_start_of_wafer ()
 *
 *    do_set_lot_into will call setStartOfWafer
 *
 */
VOID do_set_start_of_wafer()
{
    if (Env.help)
   {
        if (Env.full_help)
            give_full_help("set_start_of_wafer");
        else
            fprintf(stdout, "set_start_of_wafer [wafer_id]\n");
        return;
    }

    BOOL found = FALSE;
    char wafer_id[BUFSIZ];
    COUNT tkn_typ = tkn_get();
    
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
        {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        if (found)
            cexerr(CEX_TOO_MANY_ARGS, "Multiple wafer_id's given, '%s' and '%s'.\n",
		     wafer_id, tkn_cur_tok.str);
        strcpy(wafer_id, tkn_cur_tok.str);
	found = TRUE;
        tkn_typ = tkn_get();
        }
    
    if (Env.syntax_check)
	return;
    
    if (!isProgramLoaded())
        return;

    if (found)
    {
        try {
            uxiManager->production().StartOfWafer(wafer_id);
        }
        catch (std::exception &e) {
            uxiError(string("Could not send start of wafer. ") + e.what());
            return;
        }
        fprintf(stdout, "CEX: start of wafer sent. Wafer ID is set to %s.\n", wafer_id);
    }
    else
    {
        try {
            uxiManager->production().StartOfWafer("");
        }
        catch (std::exception &e) {
            uxiError(string("Could not send start of wafer. ") + e.what());
            return;
        }
        fprintf(stdout, "CEX: start of wafer sent.\n");
    }
}

//------------------------------------------------------------------------------
/*-h- VOID do_set_end_of_wafer ()
 *
 *    do_set_lot_into will call setEndOfWafer
 *
 */
VOID do_set_end_of_wafer()
{
    if (Env.help)
   {
        if (Env.full_help)
            give_full_help("set_end_of_wafer");
        else
            fprintf(stdout, "set_end_of_wafer\n");
        return;
    }

    COUNT tkn_typ = tkn_get();

    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        // make sure the argument is in a legal format
        check_arg(tkn_cur_tok.str);
        cexerr(CEX_TOO_MANY_ARGS,
               "argument to set_end_of_wafer not expected, '%s'.\n",
               tkn_cur_tok.str);
    }

    if (Env.syntax_check)
        return;

    if (!isProgramLoaded())
        return;

    try {
        // following prior EVXA impl - no wait
        uxiManager->production().EndOfWafer(false); 
    }
    catch (std::exception &e) {
        uxiError(string("Could not send end of wafer") + e.what());
        return;
    }
    fprintf(stdout, "CEX: end of wafer sent.\n");
}

LTXC::Uxi::FlowEntryPoint toEntryPoint(const char* entryString)
{
    if (strcmp(entryString, "OnStart") == 0)
        return FlowEntryPoint::OnStart;
    if (strcmp(entryString, "OnRestart") == 0)
        return FlowEntryPoint::OnRestart;
    if (strcmp(entryString, "OnLoad") == 0)
        return FlowEntryPoint::OnLoad;
    if (strcmp(entryString, "OnUnload") == 0)
        return FlowEntryPoint::OnUnload;
    if (strcmp(entryString, "OnReset") == 0)
        return FlowEntryPoint::OnReset;
    if (strcmp(entryString, "OnRuntimeError") == 0)
        return FlowEntryPoint::OnRuntimeError;
    if (strcmp(entryString, "OnHalt") == 0)
        return FlowEntryPoint::OnHalt;
    if (strcmp(entryString, "OnFault") == 0)
        return FlowEntryPoint::OnFault;
    if (strcmp(entryString, "OnPowerDown") == 0)
        return FlowEntryPoint::OnPowerDown;
    if (strcmp(entryString, "OnBeginLot") == 0)
        return FlowEntryPoint::OnBeginLot;
    if (strcmp(entryString, "OnEndLot") == 0)
        return FlowEntryPoint::OnEndLot;
    if (strcmp(entryString, "OnDebug") == 0)
        return FlowEntryPoint::OnDebug;
    if (strcmp(entryString, "OnGpibSrq") == 0)
        return FlowEntryPoint::OnGpibSrq;
    if (strcmp(entryString, "OnInitFlow") == 0)
        return FlowEntryPoint::OnInitFlow;
    if (strcmp(entryString, "OnAfterBin") == 0)
        return FlowEntryPoint::OnAfterBin;
    if (strcmp(entryString, "StartOfWafer") == 0)
        return FlowEntryPoint::StartOfWafer;
    if (strcmp(entryString, "EndOfWafer") == 0)
        return FlowEntryPoint::EndOfWafer;
    if (strcmp(entryString, "BinOverflow") == 0)
        return FlowEntryPoint::BinOverflow;
    if (strcmp(entryString, "Suspend") == 0)
        return FlowEntryPoint::Suspend;
    if (strcmp(entryString, "Resume") == 0)
        return FlowEntryPoint::Resume;
    if (strcmp(entryString, "UserCal") == 0)
        return FlowEntryPoint::UserCal;
    if (strcmp(entryString, "OnEndOfSite") == 0)
        return FlowEntryPoint::OnEndOfSite;
    if (strcmp(entryString, "UserDef0") == 0)
        return FlowEntryPoint::UserDef0;
    if (strcmp(entryString, "UserDef1") == 0)
        return FlowEntryPoint::UserDef1;
    if (strcmp(entryString, "UserDef2") == 0)
        return FlowEntryPoint::UserDef2;
    if (strcmp(entryString, "UserDef3") == 0)
        return FlowEntryPoint::UserDef3;
    if (strcmp(entryString, "UserDef4") == 0)
        return FlowEntryPoint::UserDef4;
    if (strcmp(entryString, "UserDef5") == 0)
        return FlowEntryPoint::UserDef5;
    if (strcmp(entryString, "UserDef6") == 0)
        return FlowEntryPoint::UserDef6;
    if (strcmp(entryString, "UserDef7") == 0)
        return FlowEntryPoint::UserDef7;
    if (strcmp(entryString, "UserDef8") == 0)
        return FlowEntryPoint::UserDef8;
    if (strcmp(entryString, "UserDef9") == 0)
        return FlowEntryPoint::UserDef9;
    return FlowEntryPoint::NotEntryPoint;
}

//------------------------------------------------------------------------------
/*-h_ VOID do_execute_flow ()
 *
 *    do_execute_flow finishes parsing and execute the flow requested
 *
 */
VOID do_execute_flow()
{
    if (Env.help)
   {
        if (Env.full_help)
            give_full_help("execute_flow");
        else
            fprintf(stdout, "execute_flow <type> [-nowait|-wait <seconds>]]\n");
        return;
    }

    bool wait = true;
    FlowEntryPoint ept = FlowEntryPoint::NotEntryPoint;
    string         flowPointName;

    COUNT tkn_type = tkn_get();
    while ((tkn_type != TKN_EOL) && (tkn_type != TKN_COMM))
    {
        check_arg(tkn_cur_tok.str); // make sure is in a legal format
        if (strcmp(tkn_cur_tok.str, "-nowait") == 0)
        {
            wait = false;
        }
        else if (strcmp(tkn_cur_tok.str, "-wait") == 0)
        {
            tkn_need(TKN_INT); // next arg MUST be a whole number to be waited
            interval = tkn_cur_tok.vals.intval;
            wait = true;
        }
        else
        {
            ept           = toEntryPoint(tkn_cur_tok.str);
            flowPointName = string(tkn_cur_tok.str);
            if (ept == FlowEntryPoint::NotEntryPoint)
                badopt(tkn_cur_tok.str);
        }

        if (interval && (!wait))
            cexerr(CEX_NOWAIT_NOT_ALLOWED,
                   "No-wait with wait interval not available.");
        tkn_type = tkn_get();
    }

    if (ept == FlowEntryPoint::NotEntryPoint)
        cexerr((LWORD)CEX_OPTION_ERROR,
               "Missing type to the execute_flow command.\n");

    if (Env.syntax_check)
        return; // no execute cause of syntax checking

    if (!isProgramLoaded())
        return;

    if (interval)
    {
        if (Env.debug)
            printf("Waiting %ld seconds...\n", interval);
        sleep((unsigned int)interval);
    }

    int maxTimeout = 600;
    bool executed = false;
    try
    {
        stateCallback->clear();
        uxiManager->programSession().ExecuteFlow(ept, wait);
        executed = true;
    }
    catch (std::exception& e)
    {
        stringstream ss;
        ss << "execute_flow on " << flowPointName << ": " << e.what();
        uxiError(ss.str());
        return;
    }
    if (!executed)
    {
        stringstream ss;
        ss << "execute_flow on " << flowPointName << " timed out after " << maxTimeout << "s.";
        uxiError(ss.str());
    }
}

VOID do_get_plugin_list()
{
#if DEPRECATED_IN_UXI
    if (Env.help)
        cout << "plugin_list - NO LONGER SUPPORTED\n";
    else
        uxiError("plugin_list is not supported");
#else
    // if (Env.help)
    // {
    //     if (Env.full_help)
    //         give_full_help("pluginlist");
    //     else
    //     {
    //         fprintf(stdout, "plugin_list");
    //         fprintf(stdout, "\n");
    //     }
    //     return;
    // }

    // if (!programControl || !programControl->isProgramLoaded())
    // {
    //     printf("CEX: There is currently no program loaded.\n");
    //     return;
    // }
    // if (Env.syntax_check) // do not execute if we are testing syntax only
    //     return;

    // std::vector<std::string> pluginList;
    // check_status(programControl->getPluginList(pluginList), "%s", "");
    // if (pluginList.empty())
    //     printf("No plugins found.");
    // else
    //     for (int ii = 0; ii < pluginList.size(); ++ii)
    //         printf("%s\n", pluginList[ii].c_str());
#endif
}

VOID do_set_qa_mode()
{
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("qamode");
        else
        {
            fprintf(stdout, "qa_mode off | inline | 100pct");
            fprintf(stdout, "\n");
        }
        return;
    }

    if (!isProgramLoaded())
        return;

    QAMode mode;
    bool modeSet = false;
    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        check_arg(tkn_cur_tok.str);

        if (!strcmp(tkn_cur_tok.str, "off"))
        {
            mode = QAMode::Off;
            modeSet = true;
        }
        else if (!strcmp(tkn_cur_tok.str, "inline"))
        {
            mode = QAMode::Inline;
            modeSet = true;
        }
        else if (!strcmp(tkn_cur_tok.str, "100pct"))
        {
            mode = QAMode::Percent100;
            modeSet = true;
        }
        else
            badopt(tkn_cur_tok.str);

        tkn_typ = tkn_get();
    }

    if (!modeSet)
        cexerr(CEX_ILL_VAL, "Must specify 'off', 'inline, or '100pct'.");

    if (Env.syntax_check) // do not execute if we are testing syntax only
        return;

    try {
        uxiManager->production().SetQAMode(mode);
    }
    catch (std::exception &e) {
        uxiError(string("Could not set QA mode. ") + e.what());
        return;
    }

    const char* str = 0;
    switch (uxiManager->production().GetQAMode())
    {
    case QAMode::Off:
        str = "off";
        break;
    case QAMode::Inline:
        str = "inline";
        break;
    case QAMode::Percent100:
        str = "100pct";
        break;
    default:
        str = "Unknown";
        break;
    }
    fprintf(stdout, "CEX: QA mode is set to %s.\n", str);
}

VOID do_set_qa_retest_count()
{
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("qaretestcount");
        else
        {
            fprintf(stdout, "qa_retest_count <value>");
            fprintf(stdout, "\n");
        }
        return;
    }

    if (!isProgramLoaded())
        return;

    int   retest_count  = -1;
    
  // The count must be an integer
    COUNT tkn_typ = tkn_get();
    if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM || tkn_typ != TKN_INT)
        {
        cexerr(CEX_ILL_VAL, "requires an integer count.\n");
        }

    retest_count = (WORD)tkn_cur_tok.vals.intval;

    if (retest_count < 0)
        cexerr(CEX_ILL_VAL, "Must specify and integer greater than 0.");

    if (Env.syntax_check) // do not execute if we are testing syntax only
        return;

    try {
        uxiManager->production().SetQARetestCount(retest_count);
    }
    catch (std::exception &e) {
        uxiError(string("Could not set QA RetestCount. ") + e.what());
        return;
    }

    retest_count = uxiManager->production().GetQARetestCount();
    fprintf(stdout, "CEX: QA RetestCount. is set to %d.\n", retest_count);
}

VOID do_set_sampling()
{
    BOOL   mode  = YES;
    
    bool has_test_number = false;
    char test_number_buffer[30];
    int test_number = 0;
    
    char start_after_buffer[30] = "";
    char interval_buffer[30] = "";
    int  startAfter  = -1;
    int  intervalVal = -1;
        
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("sampling");
        else
        {
            fprintf(stdout, "sampling on | off [-tnum <test number> [-start_after "
                            "<int> -interval <int>]]");
            fprintf(stdout, "\n");
        }
        return;
    }

    if (!isProgramLoaded())
        return;

    // make sure the argument is in a legal format
    check_arg(tkn_cur_tok.str);
    int arg_number = 0;

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        if (arg_number == 0)
        {
            // Ensure that the first argument is either on or off
            if (strcmp(tkn_cur_tok.str, "on") == 0)
                mode = YES;
            else if (strcmp(tkn_cur_tok.str, "off") == 0)
                mode = NO;
            else
                cexerr(CEX_ILL_VAL, "First argument must be \"on\" or \"off\".\n");
            arg_number++;
        }
        else
        {
            // make sure the argument is in a legal format
            check_arg(tkn_cur_tok.str);

            // grab a specified test number if given
            if (strcmp(tkn_cur_tok.str, "-tnum") == 0)
            {
                tkn_typ = tkn_get();
                if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
                {
                    fprintf(
                        stdout,
                        "CEX Error: Must specify a valid test number with '-tnum'.\n");
                    return;
                }
                strcpy(test_number_buffer, tkn_cur_tok.str);
                has_test_number = true;
	  
	  test_number = atoi(test_number_buffer);
	}
      // grab a specified start_after if given
            else if (strcmp(tkn_cur_tok.str, "-start_after") == 0)
	{
	  tkn_typ = tkn_get();
	  if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
	    {
                    fprintf(stdout, "CEX Error: Must specify a valid integer with "
                                    "'-start_after'.\n");
	      return; 
	    }
	  strcpy(start_after_buffer, tkn_cur_tok.str);
	  startAfter = atoi(start_after_buffer);
	}
      // grab a specified interval if given
            else if (strcmp(tkn_cur_tok.str, "-interval") == 0)
	{
	  tkn_typ = tkn_get();
	  if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
	    {
                    fprintf(
                        stdout,
                        "CEX Error: Must specify a valid integer with '-interval'.\n");
	      return; 
	    }
	  strcpy(interval_buffer, tkn_cur_tok.str);
	  intervalVal = atoi(interval_buffer);
	}
      tkn_typ = tkn_get();
    }
  }

    if (Env.syntax_check) // do not execute if we are testing syntax only
        return;

    string str("off");
    if (has_test_number)
    {
        try {
            if (startAfter >= 0) // user defined
                uxiManager->production().SetSamplingStartAfter(test_number, startAfter);
            if (intervalVal >= 0) // user defined
                uxiManager->production().SetSamplingInterval(test_number, intervalVal);
            uxiManager->production().EnableTestSampling(test_number, mode);
        }
        catch (std::exception &e) {
            uxiError(string("Could not set Sampling Enable. ") + e.what());
            return;
        }

        if (uxiManager->production().IsTestSamplingEnabled(test_number))
        {
            str = "on";
        }
    }
    else
    {
        try {
            uxiManager->production().EnableSampling(mode);
        }
        catch (std::exception &e) {
            uxiError(string("Could not set Sampling Enable. ") + e.what());
            return;
        }

        if (uxiManager->production().IsSamplingEnabled())
        {
            str = "on";
        }
    }
    fprintf(stdout, "CEX: Sampling Enable is set to %s.\n", str.c_str());
}

VOID do_set_skipping()
{
    BOOL   mode  = YES;

    bool has_test_number = false;
    char test_number_buffer[30];
    int test_number = 0;
    
    if (Env.help)
    {
        if (Env.full_help)
            give_full_help("skipping");
        else
        {
            fprintf(stdout, "skipping on | off  [-tnum <test number>] ");
            fprintf(stdout, "\n");
        }
        return;
    }

    if (!isProgramLoaded())
        return;

    // make sure the argument is in a legal format
    check_arg(tkn_cur_tok.str);
    int arg_number = 0;

    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL && tkn_typ != TKN_COMM)
    {
        if (arg_number == 0)
        {
            // Ensure that the first argument is either on or off
            if (strcmp(tkn_cur_tok.str, "on") == 0)
                mode = YES;
            else if (strcmp(tkn_cur_tok.str, "off") == 0)
                mode = NO;
            else
                cexerr(CEX_ILL_VAL, "First argument must be \"on\" or \"off\".\n");
            arg_number++;
        }
        else
        {
            // make sure the argument is in a legal format
            check_arg(tkn_cur_tok.str);

            // grab a specified test number if given
            if (strcmp(tkn_cur_tok.str, "-tnum") == 0)
            {
                tkn_typ = tkn_get();
                if (tkn_typ == TKN_EOL || tkn_typ == TKN_COMM)
                {
                    fprintf(
                        stdout,
                        "CEX Error: Must specify a valid test number with '-tnum'.\n");
                    return;
                }
                strcpy(test_number_buffer, tkn_cur_tok.str);
                has_test_number = true;

                test_number = atoi(test_number_buffer);
            }
        }
        tkn_typ = tkn_get();
    }

    if (Env.syntax_check) // do not execute if we are testing syntax only
        return;

    const char* str = "off";
    if (has_test_number)
    {
        try {
            uxiManager->production().EnableTestSkipping(test_number, mode);
        }
        catch(std::exception &e) {
            uxiError(string("Could not set Skipping. ") + e.what());
        }
        if (uxiManager->production().IsTestSkippingEnabled(test_number))
        {
            str = "on";
        }
    }
    else
    {
        try {
            uxiManager->production().EnableSkipping(mode);
        }
        catch(std::exception &e) {
            uxiError(string("Could not set Skipping Enable. ") + e.what());
        }
        if (uxiManager->production().IsSkippingEnabled())
        {
       str = "on";  
     }
    }
    fprintf(stdout, "CEX: Skipping Enable is set to %s.\n", str);
}
