/*****************************************************************************************

  Module : phemu.cxx
  Purpose: Prober/Handler/Instrument emulator program that responds to messages received.
           Supports GPIB, serial ports and stdio.

  Formatting:
  	Tabs set at 4 columns.

  History:
	0.10 2001.02.28 - Michael Holman
		-ALPHA
	1.00 2001.04.20 - Michael Holman
		-First real release.
		-Added serial.
		-Many enhancements.
	1.01 2001.05.11 - Michael Holman
	1.02 2001.05.14 - Michael Holman
		-Changed to use new module names for auto_response.
	1.03 2001.05.18 - Michael Holman
		-Added make_msg.
		-Seeks top of file and appends newline for alias output file.
		-Moved class definitions to phemu.hxx file.
		-Added verbose help.
		-Now quits when stop alias detected.
	1.04 2001.05.30 - Michael Holman
		-Removed gpib0 as the default device name. Now the name must be specified.
		-Improved serial P849 protocol.
		-Added option of using tty name for serial.
		-Added wildcard matching to response match string.
	1.04 2001.06.05 - Michael Holman
		-Added STATE directive.
		-Added ispunct to whitespace skip when parsing directives.
		-Added dummy I/O object.
	1.05 2001.06.18 - Michael Holman
		-Added stdio I/O object and made it the default.
		-Should not automatically start the next wafer. Added a command to do this.
		-Converted to use main_body class.
	1.06 2001.06.29 - Michael Holman
		-Fixup goto processing; was failing in if-else clause.
		-Fixed serial I/O for P849 protocol.
		-Added TIMEOUT, EXIT, NOMATCH, SYSTEM directives.
		-Made %Z, %z substitute output into following quoted section of string.
		-Fixed up help messages.
		-Added optional invocation of m4 macro processor & associated '!' alternate
		 to '#' in format strings.
		-Added @SIGUSR1 & @SIGUSR2 entries for handling signals. This replaces the fixed
		 responses to these signals.
	1.07 2001.07.20 - Michael Holman
		-Added ibonl call to io_gpib::close().
		-Added write EOS character to io_gpib::write().
		-Reworked EOS/EOI configuration. Now there are three new GPIB protocol options.
		 These are AEOS, REOS and XEOS. AEOS causes an EOS to be automatically appended
		 with each message. REOS enables terminating reads when the EOS char is received.
		 XEOS causes EOI is asserted with the EOS char. The EOS option EOS is
		 equivalent to setting AEOS,REOS,XEOS. The EOI option causes the EOI to be set
		 at the end of each write. The NONE option turns off all of these. The default
		 is REOS,EOI.
		-Updated some comments.
		-Added @SIGHUP & @SIGINT entries for handling signals.
		-Added code for stdin (cin) to work with timeouts.
		-Added clear RSV line and SRQ byte to GPIB close.
		-Added some checks to make sure wafer map is valid before attempting operations.
		 The query operations are okay; they just return dummy default values.
	1.08 2001.09.17 - Michael Holman
		-Fixed goxy directive & added a verbose mode message to it.
		-Made -e option work with unprintable characters (ex: -e '\n').
		-Fixed %r & %R which were printing the enclosing ')' from the min/max.
		-Fixed jam; was not recoverable.
		-Added messages for jam and error conditions in verbose mode.
		-Made process_alias_action function a member of main_body and placed it after
		 start_wafer calls as well as index. This gives the correct behavior for jams
		 etc. regardless of the alias placement (even as first or last alias of wafer).
		-Added RCRLF protocol to strip terminating CR/LF on received messages
		 (required for TSKAPM90A emulation). Also added ACRLF to append CR/LF.
		-Fixed %Z which was printing extra characters.
		-Separated match string and response string directives in the help message.
		-Modified system directive so that it wont attempt redirection when the
		 command itself is performing redirection.
		-Fixed up serial timeouts. Was causing errors.
		-Added constants for serial timeout defaults.
	1.08 2001.09.29 - Michael Holman
		-Fixed bug where RCRLF protocol would actually do CRLF (ACRLF as well).
		-Fixed up processing of protocol options. Serial now supports AEOS/REOS and
		 it is not mutually exclusive with P849.
	1.08 2001.10.09 - Michael Holman
		-Allow use of empty string ("") instead of (as well as) "@NOP" in response entries.
	1.08 2001.10.26 - Michael Holman
		-Moved alias index file write from before wm.index() in INDEX directive code to the
		 process_alias_action function. This makes more sense since the alias index file is
		 now up to date rather than one behind.
		-Added CIC option to GPIB to make board the controller-in-charge.
		-Improved GPIB startup messages, eliminating redundancies.
	1.08 2001.11.30 - Michael Holman
		-Moved check for invisible flag into the !skip_read frame. Otherwise a GOTO on
		 an entry with the INVISIBLE directive would become visible after the GOTO.
		-Corrected help message for -d option (was missing "<flags>").
	1.09 2001.12.10 - Michael Holman
		-Exits if LOADWAFERMAP fails.
	1.10 2005.02.17 - Michael Holman
		-Modify for Linux.
	2007.03.22 - Michael Holman
		-Add case sensitivity option and allow decimal SRQ values (was only hex before).
		-Add SRQ delay option to GPIB configuration string.
	2007.11.30 - Michael Holman
	1.20 2009.01.26 - Michael Holman
		-Change revision to account for recent changes
		-Add support for Linux serial (ttyS)

To do:
=====
	-Add complete module-test code.
	-Add separate I/O and read timeout options.
	-Log received GPIB EOI or add line analyzer.
	-Fix: ignores -w <file> if phemu.wmap exists does nothing if it doesn't
	-need hex site map format code
	-Add binary EOS compare mode defining "BEOS" prototcol option

Notes:
=====
	Protocols:
	A message with P849, EOS and CRLF would be framed like this:
		handshake+<STX>message<CR><LF><eos><ETX>

*****************************************************************************************


GPIB INFO:
=========

Global (yuk!) variables defined by GPIB driver code:
	ibsta	- status word (see table below)
	iberr	- error codes (see table below)
	ibcnt	- count variables (normally the number of bytes transferred)

GPIB status word (ibsta) bits:
	Mnemonic    Function type   Description
	ERR 	    dev,brd 	  	GPIB error
	TIMO 	    dev,brd 	  	Time limit exceeded
	END 	    dev,brd 	  	END or EOS detected
	SRQI 	    brd *	  		SRQ interrrupt received
	RQS 	    dev 	  		Device requesting service
	CMPL 	    dev,brd 	  	I/O completed
	LOK 	    brd *	  		Lockout state
	REM 	    brd *	  		Remote state
	CIC 	    brd *	  		Controller-In-Charge
	ATN 	    brd *	  		Attention is asserted
	TACS 	    brd *	  		Talker
	LACS 	    brd *	  		Listener
	DTAS 	    brd *	  		Device trigger state
	DCAS        brd *	  		Device clear state

	Those marked with * are also used to set the signal mask using ibsgnl().

GPIB error codes (iberr):
	Mnemonic	Description
	EDVR		System error (code in ibcnt)
	ECIC		Function requires GPIB board to be CIC
	ENOL		Write handshake error (e.g., no Listener)
	EADR		GPIB board not addressed correctly
	EARG		Invalid argument to function call
	ESAC		GPIB board not system controller as required
	EABO		I/O operation aborted (timeout)
	ENEB		Non-existant GPIB board
	EDMA		DMA hardware problem
	EBTO		DMA hardware bus timeout
	EOIP		New I/O attempted with old I/O in progress
	ECAP		No capability for operation
	EFSO		File system error
	EOWN		Shareable board exclusively owned
	EBUS		GPIB bus error
	ESTB		Serial poll status byte queue overflow
	ESQR		SRQ 'stuck' on
	ETAB		Table problem - return buffer is full
	ELCK		Board or address is locked

Timeout codes:
	0	- disabled (infinite)
	1	- 10 us
	2	- 30 us
	3	- 100 us
	4	- 300 us
	5	- 1 ms
	6	- 3 ms
	7	- 10 ms
	8	- 30 ms
	9	- 100 ms
	10	- 300 ms
	11	- 1 s
	12	- 3 s
	13	- 10 s
	14	- 30 s
	15	- 100 s

To talk between two boards on same system:
	Configure gpib0 as CIC pad=0, gpib1 as not CIC, pad=1. Using two ibic sessions:
	ibic on GPIB0:                                 ibic on GPIB1:
	-------------------------------------------------------------------------------
	ibfind gpib0
	                                               ibfind gpib1
	ibsic (make sure the CIC flag is up*)
	ibrsc 1
	ibsre 1
	ibfind dev1
	ibwrt "enter_your_command_here"
	                                               ibrd XX
	                                               ibwrt "enter_your_command_here"
	ibrd XX
	-------------------------------------------------------------------------------
	Using this program use the same GPIB0 commands w/o the GPIB1 ibic.


******************************************************************************************
    Uses a linked list table to associate mtch strings with simulated responses.
    The table can be initialized by a text file or a string. The format is the
    same in either case. Each entry is separated by a newline.
    The table can also be built up or added to by using add_response(..).
    Entry format:
         syntax:  "<mtch_str>", "<resp_str>", "actn_str", fixed_num, rand_rate, state, next_state, delay\n
             where:
                 mtch_str   = The string to match against. The match is case
                              insensitive and continues only up to the length
                              of mtch_str.
                 resp_str   = The string to return when a match is made.
                 actn_str   = String to be used to specify application-specific actions.
                 fixed_num  = The number of consecutive times to return the
                              entry's response. 0=dont care (always active).
                              If >0 mode=FIXED_TRIES; if <0 mode=FIXED_HITS.
                 rand_rate  = The random percentage rate that the entry will be
                              used (contingent on fixed_num). 0=100%.
                 state      = The state the list must be in for the entry to be
                              used (0 means ignore list state).
                 next_state = The state the list will go to when the entry is used.
				 delay		= The time in seconds before an initial get_response call (with
				 			  lookup) returns. get_response() does not have this delay.
            Comment lines are indicated by a '#' as the first non-whitespace character.
        Example: "YOUOK?", "IMOK", 0, 100.0, 0, 0, 0\n
        Only mtch_str and resp_str are required; the others default to: 0,100,0,0,0.

    A match is made by going through the list and comparing the specified string
    to the mtch_str of the list entries. The string comparison is case-insensitive
    and supports wild card characters. This is so that messages that vary can be
	matched. For example, a list entry with a mtch_str of "BIN*" will match both
    messages "BIN 5,3" and "BIN 2,6". If the strings match the current list state
    is checked against the required state for the entry. If the list entry state
    is not the same or 0 then the entry does not match and the search continues.
    If it does match the list state is set to the next_state specified in the
    entry. In this way the mechanism provides a way of changing as various
    matches are made. Multiple entries can exist using the same mtch_str, but
    with different state requirements. By setting the number of consecutive
    responses and by using the random rate complex sequences can be developed.
	If echo_mode is true (set_echo(TRUE)) then get_response(mtch_str) will
	return mtch_str as the response.
	The mtch_str uses wildcards '?' and '*'. These must be escaped with the '/'
	character to match literals (also use "//" for "/").

*****************************************************************************************/


#define LTX_GPIB
#include <stdlib.h>
#include <string.h>
#include <termios.h>	// serial
#include <sys/types.h>	// serial
#include <sys/stat.h>	// serial
#include <fcntl.h>		// serial
#include <unistd.h>		// serial: ioctl
#include <signal.h>		// signal handling
#include <errno.h>
#include <ctype.h>		// toupper
#include "phemu.hxx"

#if defined (__gnu_linux__)
#	include <asm/ioctls.h> // ioctl codes (e.g. TIOCSSOFTCAR)
#endif
#if defined (LTX_GPIB)
#	include "ltx_gpib.hxx"	// gpib
#else
#	if defined (__gnu_linux__)
#		define SPOLL	(1<<10)		/* Board has been serially polled	      */
#	else
#		include "ugpib.h"		// gpib
#	endif
	// fix up cruddy declarations
	inline int ibfind(const char *bdname)
	{	return ibfind(const_cast<char*>(bdname));
	}
	inline int ibwrt(int handle, const char *buffer, size_t cnt)
	{	return ibwrt(handle, static_cast<void*>(const_cast<char*>(buffer)), static_cast<long>(cnt));
	}
	inline int ibcmd(int handle, const char *buffer, size_t cnt)
	{	return ibcmd(handle, static_cast<void*>(const_cast<char*>(buffer)), static_cast<long>(cnt));
	}
#endif

#include <cstdlib>
#include <sys/ioctl.h>

const char	MSG_USAGE[] =
	"phemu 1.21 2009-02-18 (c) 2001-2009 LTX-Credence\n"
	"usage: phemu [options] [dev_name]\n"
	"dev_name  = I/O device name; default=stdio\n"
	"    GPIB  : gpib#; where: #=0|1\n"
	"    Serial: [/dev/]term/# | [/dev/]cua/# | [/dev/]tty#; where: #=0-7|a|b\n"
	"    stdio : stdio\n"
	"    Dummy : dummy\n"
	"option switches:\n"
	"-a = auto mode enabled (automatically does start lot/wafer)\n"
	"-c = case sensitive message matching; default=case-insensitive\n"
	"-h = help (print this message; use -vh for additional help)\n"
	"-l = logging enabled\n"
	"-Q = quit after initialization w/o doing any I/O\n"
	"-v = verbose (also: more help if used with -h)\n"
	"-x = exit when lot is complete\n"
	"options w/ arguments (num=number, str=string, chr=character, file=path):\n"
	"-d <flags>= debug: d=debug mode, i|r|w=dumps: I/O, response, wafer objects\n"
	"-e <chr>  = eos character; default='\\n'\n"
	"-i <str>  = wafermap index alias output file; default=none\n"
	"-o <str>  = device specific options:\n"
	"            gpib  : [<protocol options>],[<config>]\n"
	"                protocol: [AEOS,REOS,XEOS,EOS,EOI,[R|A]CRLF,NONE],[CIC]\n"
	"                    default: REOS,EOI\n"
	"                    EOS=AEOS(append EOS),REOS(receive),XEOS(EOI w/ EOS)\n"
	"                    RCRLF=strip terminating CR/LF on receive\n"
	"                    ACRLF=append terminating CR/LF on send\n"
	"                    CRLF =both RCRLF,ACRLF\n"
	"                    CIC  =Controller-In-Charge; default=not CIC\n"
	"                config: [port:<primary address>],[srqdly:<milliseconds]\n"
	"                    primary address: (0-30); default=0 for gpib0, else 1\n"
	"                    srqdly: delay sending SRQ in milliseconds; default=0\n"
	"            serial: [<protocol options>],[<config>]\n"
	"                protocol: [AEOS,REOS,EOS,RTS,XON]|[P849]; default=EOS\n"
	"                config: port:<baud>,<data bits>,<parity>,<stop bits>\n"
	"                    baud (300-460800); default=9600\n"
	"                    data bits (5-8); default=8\n"
	"                    parity even|odd|none (e|E|o|O|n|N); default=n(N)\n"
	"                    stop bits (1|2); default=1\n"
	"-r <file> = response file name; default=phemu.sim\n"
	"-t <num>  = I/O timeout in seconds; default=10.0\n"
	"-w <file> = wafer map file; default=phemu.wmap\n";

const char	MSG_USAGE_VERBOSE[] =
	"Usage Examples:\n"
	"--------------\n"
	"Run on stdin/stdout:\n"
	"\t% phemu\n"
	"Run on primary GPIB card:\n"
	"\t% phemu gpib0\n"
	"Run on secondary GPIB card with I/O logging, REOS & EOI, pri address=2:\n"
	"\t% phemu -l -o REOS,EOI,port:2 gpib1\n"
	"Run P849 protocol on serial port A with I/O logging using default settings:\n"
	"\t% phemu -l -o P849 term/a\n"
	"Run as above but set 19200 baud, 7 data bits, even parity, 1 stop bit:\n"
	"\t% phemu -l -o P849,port:19200,7,e,1 term/a\n"
	"Debugging example:\n"
	"\t% phemu -lv -d dirw gpib1\n"
	"\n"
	"Auto-Response File Action Directives (case insensitive):\n"
	"-------------------------------------------------------\n"
	"INDEX          - index (move) the dice location\n"
	"INVISIBLE      - match string is not put into previous-receive buffer\n"
	"NOREAD         - skip a read attempt\n"
	"STARTWAFER     - start probing the next wafer\n"
	"STARTLOT       - start lot with first wafer in wafermap file\n"
	"ENDLOT         - force an end of lot at the end of current wafer\n"
	"STOP           - stop probing immediately\n"
	"RESUME         - resume probing\n"
	"GOTO <str>     - go to the specified match string entry\n"
	"NOMATCH <str>  - on unrecognized match go to the specified entry\n"
	"GOXY <x>,<y>   - go to specified wafer coordinates\n"
	"STATE <state>  - set the response state (shortcut notation)\n"
	"JAM <num>      - set the jam number (stops the prober)\n"
	"CLRJAM         - clear a jam\n"
	"ERR <num>      - set the comms error\n"
	"CLRERR         - clear a comms error\n"
//	"VERIFYBIN      - SQA: verify binning against standard bin aliases\n"
	"PRINT          - print the response string rather than send it to port\n"
	"DUMPIO         - dump the I/O port class\n"
	"LOGIO <0|1>    - enable(1)/disable(0) I/O logging\n"
	"SMINFO         - display state machine info\n"
	"IF (<cond>) ...- conditional statement (multiples OK but not true nesting)\n"
	"\tConditions:\n"
	"\tEOW - end of wafer\n"
	"\tEOL - end of lot\n"
	"\tWMD - wafer mapping done (EOL & loops done)\n"
	"\tERR - error exists\n"
	"\tJAM - jam exists\n"
	"ELSE ...       - inverse of conditional statement\n"
	"SYSTEM         - response string is system command; replace with output\n"
	"TIMEOUT <secs> - set the response timeout (see @TIMEOUT below)\n"
	"QUIT           - quit the program with good status\n"
	"EXIT <num>     - exit the program with the given status value\n"
	"\n"
	"Auto-Response File Match String Directives (case insensitive):\n"
	"--------------------------------------------------------------\n"
	"@STARTUP       - execute this unsolicited response at startup\n"
	"@TIMEOUT       - execute this unsolicited response at timeout\n"
	"@SIGUSR1       - execute this unsolicited response if SIGUSR1\n"
	"@SIGUSR2       - execute this unsolicited response if SIGUSR2\n"
	"@SIGHUP        - execute this unsolicited response if SIGHUP\n"
	"@SIGINT        - execute this unsolicited response if SIGINT\n"
	"@ERROR         - execute this unsolicited response if error\n"
	"@SRQ           - execute this unsolicited response if SRQ asserted\n"
	"@POLL          - execute this unsolicited response if polled\n"
	"\n"
	"Auto-Response File Response String Directives (case insensitive):\n"
	"----------------------------------------------------------------\n"
	"@DEV:<pad>     - GPIB: select device at address <pad> (0x for hex)\n"
	"@POLL          - GPIB: serial poll the current selected device\n"
	"@SRQ:<byte>    - GPIB: set the SRQ (RSV) byte and line (0x for hex)\n"
	"@NOP           - no operation (for commands that require no response)\n"
	"\n"
	"Auto-Response File Response String Format specifiers:\n"
	"----------------------------------------------------\n"
	"%A	dice alias string\n"
	"%D	test site number\n"
	"%L	lot id string\n"
	"%P	previous message received\n"
	"%R	random float in the range min,max: %R(min,max)\n"
	"%T	lot state string\n"
	"%W	wafer id string\n"
	"%Z	substitute contents of file within delimeters i.e. \"%Z`file.txt`\"\n"
	"%a	dice alias char\n"
	"%c	error number\n"
	"%d	test site number as an alpha char\n"
	"%j	jam number\n"
	"%m	site map: \"<site>:<x offset>,<y offset>;...\" no spaces\n"
	"%o	number of sites contacting (on wafer)\n"
	"%O	binary map of sites contacting (on wafer; LSB=site 1)\n"
	"%r	random integer in the range min,max: %r(min,max)\n"
	"%s	number of sites\n"
	"%x	ref x coordinate\n"
	"%y	ref y coordinate\n"
	"%X	site x coordinate\n"
	"%Y	site y coordinate\n"
	"%h	site x offset\n"
	"%v	site y offset\n"
	"%z	substitute output of system command within delimeters i.e. \"%z`ls`\n\""
	"%%	'%'\n"
	"Non-printing format specifiers that affect operation:\n"
	"%M	multi-site - loop sites (1 to max) in portion of format str between two %M\n"
	"%I	set ignore printing mode\n"
	"   \"%<num>I\" - ignore site <num>, print if not current site (num>max=max)\n"
	"   \"%+I\"     - ignore inactive, print only if site is active.\n"
	"   \"%-I\"     - ignore active, print only if site is inactive.\n"
	"   \"%+-I\"    - toggle ignore print mode until another %I, or site change.\n"
	"   \"%#I\"     - ignore if last site (or \"%!I\").\n"
	"   \"%+#I\"    - ignore if last active site (or \"%+!I\").\n"
	"   \"%-#I\"    - ignore if first active site (or \"%-!I\").\n"
	"   \"%I\"      - disable site status checking (normal operation)\n"
	"%S	set test site number\n"
	"%e	change float format: scientific <sign><digits>.<digits>e<sign><exp>\n"
	"%E	change float format: scientific <sign><digits>.<digits>E<sign><exp>\n"
	"%f	change float format: floating point <sign><digits>.<digits> (default)\n"
	"%g	change float format: most compact of %e or %f\n"
	"%G	change float format: most compact of %E or %f\n"
	"\n"
	"Finding Responses:\n"
	"-----------------\n"
	"Responses are searched for in a top-down fashion. Therefore the order of\n"
    "placement in the response file can greatly affect operation. This is\n"
    "particularly true when using wild cards in the match string. A match\n"
    "string of \"*\" for example, in an entry above an @TIMEOUT entry will match\n"
    "the \"@TIMEOUT\" string before the @TIMEOUT entry is reached, thus\n"
	"affecting timeout operation.\n"
	"\n"
    "Macro Processing:\n"
    "----------------\n"
    "If the response file name includes the extension .m4, then the m4 macro\n"
    "processor will be invoked and the output used for the response definitions.\n"
	"Note: index is a macro command for m4. The INDEX directive must therefore\n"
	"be in uppercase or capitalized to avoid being replaced by the macro.\n"
	"The # character is recognized as a comment so the alternate ! character can\n"
	"be used in format strings if the macro processor is used. Alternately, the\n"
	"m4 comment characters can be changed.\n"
	"See the m4 man page for more information.\n"
	"";


// default values
const char	DFLT_RESP_FILE_NAME[]	= "phemu.sim"; // update usage message if this changes
const char	DFLT_WAFERMAP_FILE_NAME[]= "phemu.wmap";
const char	STR_MACRO_EXT[] 		= ".m4";
const char	STR_MACRO_CMD[] 		= "m4";
const char	STR_REDIRECT[]			= " > ";
const char	MACRO_TMPFILE_NAME[]	= "/tmp/phemu.macro.tmp";
const char	SYSTEM_TMPFILE_NAME[]	= "/tmp/phemu.system.tmp";
const char	DFLT_EOS_CHAR			= '\n';
const float	DFLT_IO_TIMEOUT_S		= 10.0;
const float	DFLT_SERIAL_IO_TIMEOUT_S= 0.01;
const float	DFLT_SERIAL_RD_TIMEOUT_S= 1.0;
// misc operational values
const int	P849_MAX_HNDSHK_TRIES	= 3;
const int	MIN_ARGC				= 1; // smallest possible value, not the min args for prog
const char	SPECIAL_RESPONSE_INTRO_CHAR = '@';
const int	FAKE_BAD_SEND_STR		= 1;
const long	IO_SLEEP_US				= 1000;
const int	MAX_CONSEC_NOMATCH 		= 20;
enum
{
	GOOD_EXIT_STATUS = 0,
	FAIL_EXIT_STATUS = 1,
	HELP_EXIT_STATUS = 2,
	INTR_EXIT_STATUS = 3,
	END_TBL = -1
};
// special unsolicited response match strings
const char	STR_STARTUP[] 			= "@STARTUP"; // initial start point; this entry is executed first
const char	STR_TIMEOUT[] 			= "@TIMEOUT"; // the entry executed when a response timeout occurs
const char	STR_SIGUSR1[] 			= "@SIGUSR1"; // executed when SIGUSR1 received
const char	STR_SIGUSR2[] 			= "@SIGUSR2"; // executed when SIGUSR2 received
const char	STR_SIGHUP[] 			= "@SIGHUP";  // executed when SIGHUP received
const char	STR_SIGINT[] 			= "@SIGINT";  // executed when SIGINT received
const char	STR_ERROR[] 			= "@ERROR";   // executed when ERROR occurs
const char	STR_SERVICE_REQ[]       = "@SRQ";     // executed SRQ line becomes active
const char	STR_POLLED[]            = "@POLL;";   // executed when serial polled
// commands
const char	STR_NOP_CMD[]  	 		= "NOP";
const char	STR_INDEX_CMD[]  	 	= "INDEX";
const char	STR_INVISIBLE_CMD[]  	= "INVISIBLE";
const char	STR_NOREAD_CMD[]  	 	= "NOREAD";
const char	STR_STARTWAFER_CMD[]  	= "STARTWAFER";
const char	STR_STARTLOT_CMD[]  	= "STARTLOT";
const char	STR_ENDLOT_CMD[]  	 	= "ENDLOT";
const char	STR_STOP_CMD[]  	 	= "STOP";
const char	STR_RESUME_CMD[]  	 	= "RESUME";
const char	STR_GOTO_CMD[]  	 	= "GOTO";
const char	STR_NOMATCH_CMD[]   	= "NOMATCH";
const char	STR_GOXY_CMD[]  	 	= "GOXY";
const char	STR_STATE_CMD[]  	 	= "STATE";
const char	STR_JAM_CMD[]  	 		= "JAM";
const char	STR_CLRJAM_CMD[]  	 	= "CLRJAM";
const char	STR_ERR_CMD[]  	 		= "ERR";
const char	STR_CLRERR_CMD[]  	 	= "CLRERR";
const char	STR_VERIFYBIN_CMD[] 	= "VERIFYBIN";
const char	STR_PRINT_CMD[]  	 	= "PRINT";
const char	STR_DUMP_IO_CMD[]  	 	= "DUMPIO";
const char	STR_LOG_IO_CMD[]  	 	= "LOGIO";
const char	STR_SMINFO_CMD[]  	 	= "SMINFO";
const char	STR_IF_CMD[]  	 		= "IF";
const char	STR_ELSE_CMD[]  		= "ELSE";
const char	STR_SYSTEM_CMD[]  	 	= "SYSTEM";
const char	STR_TIMEOUT_CMD[]  	 	= "TIMEOUT";
const char	STR_QUIT_CMD[]  	 	= "QUIT";
const char	STR_EXIT_CMD[]  	 	= "EXIT";
const char	STR_LOAD_WAFERMAP_CMD[]	= "LOADWAFERMAP";
// "if" command conditions
const char	STR_IF_COND_EOW[]  	 	= "EOW"; // end of wafer
const char	STR_IF_COND_EOL[]  	 	= "EOL"; // end of lot
const char	STR_IF_COND_WMDONE[]  	= "WMD"; // wafermapping done (end of lot & no (more) loops)
const char	STR_IF_COND_ERR[]  	 	= "ERR"; // error
const char	STR_IF_COND_JAM[]  	 	= "JAM"; // jam
const char	STR_EMPTY_CMD[]  	        = "EMPTY";

// message fragments

// message intros
const char	STR_RECV_LOG_INTRO[] 	= "\rRX:";
const char	STR_SEND_LOG_INTRO[] 	= "\rTX:";
const char	MSG_ERROR_INTRO[]	 	= "ERROR: Failure during ";

// error messages
const char	ERR_OPEN_TIMEOUT[]		= "Open: Timeout waiting for device";
const char	ERR_OPEN_EXIST_FAIL[]	= "Open: File/device does not exist";
const char	ERR_OPEN_NO_DEV[]		= "Open: File exists but device does not";
const char	ERR_OPEN_FAIL[]			= "Open";
const char	ERR_READ_FAIL[]			= "Read";
const char	ERR_READ_TIMEOUT[]		= "Read: Timeout";
const char	ERR_READ_NOT_OPEN[]		= "Read: Not open";
const char	ERR_WRITE_FAIL[]		= "Write";
const char	ERR_WRITE_TIMEOUT[]		= "Write: Timeout";
const char	ERR_WRITE_NOT_OPEN[]	= "Write: Not open";
const char	ERR_CLOSE_FAIL[]		= "Close";
const char	ERR_CLOSE_TIMEOUT[]		= "Close: Timeout";
const char	ERR_CLOSE_NOT_OPEN[]	= "Close: Not open";
const char	ERR_IOCTL_FAIL[]		= "ioctl";
const char	ERR_FLUSH_FAIL[]		= "Flush";
const char	ERR_FLUSH_TIMEOUT[]		= "Flush: Timeout";
const char	ERR_HNDSHK_TIMEOUT[]	= "Handshake: Timeout";
const char	ERR_HNDSHK_ACK_TIMEOUT[]= "Handshake: Timeout waiting for ACK";
const char	ERR_SELECT_FAIL[]		= "Select()";
const char	ERR_GET_TERM_ATTRIB[]	= "Could not get term attributes";
const char	ERR_SET_TERM_ATTRIB[]	= "Could not set term attributes";
const char	ERR_INST_SIG_HNDLR[]	= "Could not install signal handler!";
const char	ERR_LOAD_AUTO_RESP[]	= "Cannot load auto response file: ";
const char	ERR_CREATE_IO_OBJ[]		= "Unable to create I/O object!";
const char	ERR_OPEN_IO_PORT[]		= "Unable to open I/O port!";
const char	ERR_OPEN_FILE[]			= "Cannot open file: ";
const char	ERR_MSG_TOO_LONG[]		= "Message too long";
const char	ERR_SYNTAX_NO_PAREN[]	= "Syntax error: missing parenthesis: ";
const char	ERR_NO_NOMATCH_ENTRY[]	= "Missing NOMATCH entry: ";
const char	ERR_MAX_CONSEC_NOMATCH[]= "Exceeded max consecutive no match responses. Max=";
const char	ERR_BUF_OVERRUN[]		= "Buffer overrun. Max=";
const char  ERR_PAD_FAIL[]   		= "Primary address failed to be set";
const char  ERR_CIC_FAIL[]   		= "Failed to set board as controller-in-charge";

// warning messages
const char	WRN_CLOSE_REM_LINK_LOST[]= "Close: remote link lost";
const char	WRN_UNKNOWN_DIRECTIVE[] = "Unrecognized directive: ";
const char	WRN_NO_RESPONSE_FOR[]	= "No response defined for: ";

// informational messages
const char	INF_OPEN_GPIB_DEV[]		= "Opening GPIB device: ";
const char	INF_OPEN_SERIAL_DEV[]	= "Opening Serial device: ";
const char	INF_OPEN_ALIAS_OFILE[]	= "Opening wafer index alias output file: ";
const char	INF_READ_REQ_ZERO[]		= "Read: Zero bytes requested";
const char	INF_READ_NO_DATA[]		= "Read: No data";
const char	INF_WRITE_REQ_ZERO[]	= "Write: Zero bytes requested";
const char	INF_QUIT[]  		 	= "QUIT command; terminating.";
const char	INF_EXIT[]  		 	= "EXIT command; terminating.";
const char	INF_QUIT_STOP_ALIAS[]  	= "Encountered QUIT alias; terminating.";
const char	INF_BREAK[] 		 	= "Received keyboard input; terminating.";
const char	INF_START_LOOP[]		= "Starting response loop.";
const char	INF_RESTART_LOT[]		= "Restarting lot";
const char	INF_END_OF_LOT[]		= "End of lot: ";
const char	INF_END_OF_WAFER[]		= "End of wafer: ";
const char	INF_QUIT_LOT[]			= "Quitting lot.";
const char	INF_SIG_END_OF_LOT[]	= "SIGNAL received: Force end of lot";
const char	INF_PROC_MACRO[]		= "Invoking macro processor ";
const char	INF_GO_COORD[]			= "Goto coordinates: ";
const char	INF_JAM_STOP[]			= "Prober/Handler Jam - stopped!";
const char	INF_PH_ERROR[]			= "Prober/Handler Error!";


// GPIB
#if defined (__gnu_linux__)
#define EBTO 9
#define EOWN 13
#endif
text_lookup_entry gpib_error_text_tbl[] =
{
	{ EDVR,		"System error (code in ibcnt)" },
	{ ECIC,		"Function requires board to be CIC" },
	{ ENOL,		"Write handshake error (no listeners)" },
	{ EADR,		"Board not addressed correctly" },
	{ EARG,		"Invalid argument to function call" },
	{ ESAC,		"Board not system controller as required" },
	{ EABO,		"I/O operation aborted (timeout)" },
	{ ENEB,		"Non-existant board" },
	{ EDMA,		"DMA hardware problem" },
	{ EBTO,		"DMA hardware bus timeout" },
	{ EOIP, 	"New I/O while old I/O in progress" },
	{ ECAP,		"No capability for operation" },
	{ EFSO,		"File system error" },
	{ EOWN,		"Shareable board exclusively owned" },
	{ EBUS,		"GPIB bus error" },
	{ ESTB,		"Serial poll queue overflow" },
	{ ESRQ,		"SRQ 'stuck' on" },
	{ ETAB,		"Table problem - return buffer is full" },
	{ END_TBL,	"UNDEFINED ERROR" } // end of table
};

text_lookup_entry gpib_status_text_tbl[] =
{
	{ GPIB_ERR,		"GPIB error" },
	{ TIMO,		"Time limit exceeded" },
	{ END,		"END or EOS detected" },
	{ SRQI,		"SRQ interrrupt received" },
	{ RQS,		"Device requesting service" },
	{ CMPL,		"I/O completed" },
	{ LOK,		"Lockout state" },
	{ REM,		"Remote state" },
	{ CIC,		"Controller-In-Charge" },
	{ ATN,		"Attention is asserted" },
	{ TACS,		"Talker" },
	{ LACS,		"Listener" },
	{ DTAS,		"Device trigger state" },
	{ DCAS,		"Device clear state" },
	{ END_TBL,	"UNDEFINED STATUS" } // end of table
};

text_lookup_entry gpib_status_code_text_tbl[] =
{
	{ GPIB_ERR,		"ERR" },
	{ TIMO,		"TIMO" },
	{ END,		"END" },
	{ SRQI,		"SRQI" },
	{ RQS,		"RQS" },
	{ CMPL,		"CMPL" },
	{ LOK,		"LOK" },
	{ REM,		"REM" },
	{ CIC,		"CIC" },
	{ ATN,		"ATN" },
	{ TACS,		"TACS" },
	{ LACS,		"LACS" },
	{ DTAS,		"DTAS" },
	{ DCAS,		"DCAS" },
	{ END_TBL,	"???" } // end of table
};


gpib_timeout_lookup_entry gpib_timeout_tbl[] =
{
	{ TNONE,	0.0   	}, // disabled (infinite)
	{ T10us,	0.00001 }, // 10 us
	{ T30us,	0.00003	}, // 30 us
	{ T100us,	0.0001	}, // 100 us
	{ T300us,	0.0003	}, // 300 us
	{ T1ms,	    0.001   }, // 1 ms
	{ T3ms,	    0.003   }, // 3 ms
	{ T10ms,    0.01    }, // 10 ms
	{ T30ms,    0.03    }, // 30 ms
	{ T100ms,   0.1     }, // 100 ms
	{ T300ms,   0.3     }, // 300 ms
	{ T1s,      1.0     }, // 1 s
	{ T3s,      3.0     }, // 3 s
	{ T10s,	    10.0    }, // 10 s
	{ T30s,	    30.0    }, // 30 s
	{ T100s,    100.0   }, // 100 s
	{ T300s,    300.0   }, // 300 s
	{ T1000s,   1000.0  }, // 1000 s
	{ -1,       -1.0    }  // end of table
	  
};

const int DFLT_GPIB_IO_TIMOUT_CODE = T1s;


inline char MTA(char c) { return c + 0x40; }
inline char MLA(char c) { return c + 0x20; }


// SERIAL

baud_lookup_entry baud_tbl[] =
{
	{ B0,  		0 },	// Hang up
	{ B300,		300 },	// don't bother with less than 300 baud
	{ B600,		600 },
	{ B1200,	1200 },
	{ B1800,	1800 },
	{ B2400,    2400 },
	{ B4800,	4800 },
	{ B9600,	9600 },
	{ B19200,  	19200 },
	{ B38400,  	38400 },
	{ B57600,  	57600 },
//	{ B76800,  	76800 },	// not in Linux
	{ B115200, 	115200 },
//	{ B153600, 	153600 },	// not in Linux
	{ B230400, 	230400 },
//	{ B307200, 	307200 },	// not in Linux
	{ B460800, 	460800 },
	{ 0, 		-1 }	// end of table
};


/////////////////////////////////////////////////////////////////////////////////
//									global functions/data
/////////////////////////////////////////////////////////////////////////////////

enum
{
	SIGACTION_USR1 = 0x0001,
	SIGACTION_USR2 = 0x0002,
	SIGACTION_HUP  = 0x0004,
	SIGACTION_INT  = 0x0008
};

// module level variables for signal handler
static int 	signal_flag = 0;
static bool	sigint_quit = TRUE;
static const char* signame = "";

extern "C" void sig_handler(int sig)
{
	switch (sig)
	{
		case SIGHUP:	signame = "SIGHUP";
			signal_flag |= SIGACTION_HUP;
			break;
		case SIGINT:	signame = "SIGINT";
			signal_flag |= SIGACTION_INT;
			break;
		case SIGUSR1:	signame = "SIGUSR1";
			signal_flag |= SIGACTION_USR1;
			break;
		case SIGUSR2:	signame = "SIGUSR2";
			signal_flag |= SIGACTION_USR2;
			break;
		default:		signame = "UNSUPPORTED";
			break;
	}
}


void install_signal_handler()
{
	struct sigaction newact;
	sigaction(SIGUSR1, NULL, &newact);  // prefill
	newact.sa_handler = sig_handler;	// set handler
	newact.sa_flags = 0;
	sigemptyset(&newact.sa_mask);		// no additional signals blocked
//	newact.sa_flags = SA_RESTART;		// no EINTR for this signal
	int               rval = sigaction(SIGUSR1, &newact, NULL);
	if (rval != -1) { rval = sigaction(SIGUSR2, &newact, NULL); }
	if (rval != -1) { rval = sigaction(SIGHUP,  &newact, NULL); }
	if (rval != -1) { rval = sigaction(SIGINT,  &newact, NULL); }
	if (rval == -1)
	{	perror(ERR_INST_SIG_HNDLR);
		exit(FAIL_EXIT_STATUS);
	}
}


/////////////////////////////////////////////////////////////////////////////////
//									main
/////////////////////////////////////////////////////////////////////////////////

extern char *optarg;				// set by getopt
extern int optind, opterr, optopt;	// set by getopt


int main(int argc, char** argv)
{
	main_body body;
	return body.main(argc, argv);
}

static bool get_reply = FALSE;



/*****************************************************************************
 *** main_body::main_body ***

 DESCRIPTION:
	Constructor for main body.
*****************************************************************************/
main_body::main_body()
{
	dev_name		= "";
	dev_options 	= "";
	resp_file		= DFLT_RESP_FILE_NAME;
	wafermap_file	= "";
	wafer_index_file= 0;
	eos_char		= DFLT_EOS_CHAR;
	io_timeout_s	= DFLT_IO_TIMEOUT_S;
	debug_flags 	= 0;
	enable_log		= FALSE;
	quit_flag		= FALSE;
	verbose_flag	= FALSE;
	quit_when_done	= FALSE;
	auto_mode		= FALSE;
	debug_mode		= FALSE;
	force_end_lot	= FALSE;
	skip_read		= TRUE; 	// skip initial read for startup, used also for GOTO directive
	skip_write		= FALSE;	// don't send message on I/O port (print or system command)
	invisible		= FALSE;	// if TRUE dont save a copy of message in prev message buffer (set by INVISIBLE action directive)
	jam_type		= 0;		// for simulated jams
	err_type		= 0;		// for simulated errors
	match_str		= STR_STARTUP; // initially look for an unsolicited startup response
	case_insens 	= TRUE;
	sigint_quit 	= TRUE; 	// MODULE VAR: quit if SIGINT (set to FALSE later if a @SIGINT entry is defined
}



/*****************************************************************************
 *** main_body::main ***

 DESCRIPTION:
	The C++ encapsulation main body where the work is done.
*****************************************************************************/
int main_body::main(int argc, char** argv)
{
	// parse command line arguments
	parse_cmd_line_args(argc, argv);

	DBG_SET(verbose_flag, TRUE);
	if (*wafermap_file == '\0' && (access(DFLT_WAFERMAP_FILE_NAME, F_OK) != -1))
	{	wafermap_file = DFLT_WAFERMAP_FILE_NAME;
	}

	install_signal_handler();

	drand48_data dDataBuf;
	drand48_data lDataBuf; 
	drand48_data mDataBuf;
	seed_rand(dDataBuf, lDataBuf, mDataBuf);

	// create and initialize the io port object
	io_obj io(dev_name);
	pio = &io;
	if (!io.is_valid())
	{	cerr << ERR_CREATE_IO_OBJ << endl;
		exit(FAIL_EXIT_STATUS);
	}
	io.config(dev_options);
	io.print_config();
	io.set_eos_char(eos_char);
	io.set_enable_log(enable_log);
	io.set_io_timeout_s(io_timeout_s);
	if (!io.open())
	{	cerr << ERR_OPEN_IO_PORT << endl;
		exit(FAIL_EXIT_STATUS);
	}

	// set up auto response table; uses echo mode if no file loaded
	// if the macro extension is included then preprocess the file
	if (strstr(resp_file, STR_MACRO_EXT))
	{	zstr cmd;
		cmd << STR_MACRO_CMD << ' ' << resp_file << STR_REDIRECT << MACRO_TMPFILE_NAME;
		cerr << INF_PROC_MACRO << STR_MACRO_CMD << endl;
		DBG_VAL(cmd);
		system(cmd);
		resp_file = MACRO_TMPFILE_NAME;
	}
	ar.load_list(resp_file);
	if (resp_file == MACRO_TMPFILE_NAME)
	{	unlink(MACRO_TMPFILE_NAME);
	}
	ar.verbose(verbose_flag);
	if (ar.is_loaded() && !ar.is_verbose()) // if verbose, auto_response reports this
	{	cerr << "Loaded " << ar.get_count() << " definitions from: \"" << resp_file << "\".\n";
	}
	else if (*resp_file != '\0')
	{	if (!ar.is_verbose()) // if verbose, auto_response reports this
		{	cerr << ERR_LOAD_AUTO_RESP << "\"" << resp_file << "\".\n";
		}
	}
	ar.ignore_case(case_insens);
	cerr << "Echo mode is " << (ar.is_echo() ? "ON" : "off") << "; Ignore case is " << (ar.ignore_case() ? "ON" : "off") << ".\n";

	// wafer mapper
	if (wafer_index_file && *wafer_index_file != '\0')
	{	if (verbose_flag) { cerr << INF_OPEN_ALIAS_OFILE << "\"" << wafer_index_file << "\".\n"; }
		wmif.open(wafer_index_file);
	}
	wm.load_list(wafermap_file);
	if (wm.is_valid())
	{	wm.verbose(verbose_flag);
		if (auto_mode)
		{	wm.start_lot();
			wm.start_wafer();
			process_alias_action(io_timeout_s, dDataBuf);
		}
	}

	// print some useful information
	if (debug_flags)
	{	if (strchr(debug_flags, 'd')) { debug_mode = TRUE; }
		if (strchr(debug_flags, 'i')) { io.dump(); cerr << endl; }
		if (strchr(debug_flags, 'r')) { ar.dump(); cerr << endl; }
		if (strchr(debug_flags, 'w')) { wm.dump(); cerr << endl; }
	}
	if (quit_flag) { exit(HELP_EXIT_STATUS); }

	if (ar.find_response(STR_SIGINT)) // don't quit if there is an entry for sigint
	{	sigint_quit = FALSE;;
	}

	cerr << INF_START_LOOP << endl;
	// loop forever doing reads and echos
        response_timeout.set_s(io_timeout_s);
	response_timeout.start();
	int consecutive_no_response = 0;
	for (int count = 0; ; ++count)
	{
		if (force_end_lot)
		{	if (wm.is_valid())
			{	if (wm.is_end_of_wafer()) // wait till at the end of a wafer
				{	cerr << INF_QUIT_LOT << endl;
					wm.end_lot();
					wm.stop();
				}
			}
			else
			{	exit(GOOD_EXIT_STATUS);
			}
		}
		if (signal_flag & SIGACTION_INT && sigint_quit)  { break; }
		match_str = process_signals(match_str);

		if (skip_read) { skip_read = FALSE; }
		else
		{
			if (!invisible) { prev_recv_msg = io.read_msg(); } // save a copy of previous message for echo
			else { invisible = FALSE; }

			// perform a read from the I/O port
			io.wait();
			DBGV( io.print_status() );
			DBGV_VAL(io.status());
			if (io.status() == SUCCESS)
			{	match_str = io.read_msg();
			}
			else if (io.status() == SERVICE_REQ)
			{	match_str = STR_SERVICE_REQ;
			}
			else if (io.status() == POLLED)
			{	match_str = STR_POLLED;
			}
			else if (io.status() == TIMEOUT && response_timeout.is_set() && response_timeout.is_done())
			{	// response time out - goto timeout entry
				match_str = STR_TIMEOUT;
			}
			else if (io.status() == ERROR)
			{	match_str = STR_ERROR;
				sleep(1);
			}
			else
			{	continue;
			}
			if (response_timeout.is_set())
			{	response_timeout.start();	// reset the timeout
			}
		}
		DBG_VAL(response_timeout.elapsed_s());

		// received a message; now send response
		const char*	str = ar.get_response(match_str, "");
		char str_tmp[200]="@";
		if (debug_mode) { cerr << "State: " << ar.get_state() << ": " << ar << endl; }
                bool l_empty = false;
		if (ar.is_response_found())
		{
			DBGV_VAL(ar.get_response_str());
			process_directives(dDataBuf, lDataBuf);
			msg_buf.reset();
			if (ar.is_extra_special())
			{
				// it is a null response
				if (ar.get_response_str().empty())
				{	// no operation (no response required)
					continue;
				}
				// it is a special response not recognized by auto_response (intro char stripped)
				else if (strmatchi(str, STR_NOP_CMD))
				{	// no operation (no response required)
					continue;
				}
				else if (strmatchi(str, STR_EMPTY_CMD))
				{	// no operation (no response required)
					// continue;
   					skip_write = false;
					l_empty = true;
				}
				else
				{
					// its extra extra special (device specific)
					if(strmatchi(str, "SRQ")||strmatchi(str, "POLL")||strmatchi(str, "DEV")){
						io.special_response(str);
						continue; // don't write, already taken care of
					}
					else{										
						strcat(str_tmp,str);
						str=str_tmp;
					}
					
				}
			} // if extra_special
			// write the message
			if (!skip_write)
			{	make_msg(msg_buf, (l_empty ? "" : str), dDataBuf, lDataBuf);
				if (!msg_buf.empty())
				{
					if (err_type == FAKE_BAD_SEND_STR) // fake a random error in the string
					{	msg_buf.at(rand_val(0U, msg_buf.size()-1, lDataBuf)) = rand_val(' ', '~', lDataBuf); // change a char
						err_type = 0;
					}
				}
				io.write(msg_buf.c_str(), msg_buf.size());
			}
			else { skip_write = FALSE; }
			consecutive_no_response = 0;
		} // if is_response_found
		else
		{	// no response found
			if (match_str != STR_STARTUP || verbose_flag) // don't alert to missing startup unless verbose
			{
				if (on_nomatch_goto.empty())
				{	cerr << endl << WRN_NO_RESPONSE_FOR << "\""; ctl_str(cerr, match_str); cerr << "\". state=" << ar.get_state() << "\n";
					if (++consecutive_no_response > MAX_CONSEC_NOMATCH)
					{	cerr << ERR_MAX_CONSEC_NOMATCH << MAX_CONSEC_NOMATCH << endl;
						return FAIL_EXIT_STATUS;
					}
					skip_read = FALSE;
				}
				else
				{	if (match_str == on_nomatch_goto)
					{	cerr << endl << ERR_NO_NOMATCH_ENTRY << '"' << on_nomatch_goto << '"' << endl;
						return FAIL_EXIT_STATUS;
					}
					match_str = on_nomatch_goto.c_str();
					skip_read = TRUE;
				}
			}
		}
	} // for - the response (main) loop

	cerr << INF_BREAK << endl;
	return GOOD_EXIT_STATUS;
}



/*****************************************************************************
 *** parse_cmd_line_args ***

 DESCRIPTION:
	Parse the command line arguments and set class variables accordingly.
	Generates help messages.
*****************************************************************************/
void main_body::parse_cmd_line_args(int argc, char** argv)
{
	// parse command line arguments
	int c, errflg = 0;
	while ((c = getopt(argc, argv, "achlQvxd:e:i:o:r:t:w:")) != EOF)
	{	switch (c)
		{
			case 'a': auto_mode = TRUE; break; 				// auto mode (automatically does start lot/wafer)
			case 'c': case_insens = FALSE; break; 			// match case insensitivity
			case 'd': debug_flags = optarg; break; 			// dump
			case 'e': 							 			// gpib/serial: EOS char
				eos_char = ConvertOneEscapedChar(optarg); break;
			case 'i': wafer_index_file = optarg; break; 	// file to write aliases to
			case 'l': enable_log = TRUE; break; 			// enable I/O log
			case 'o': dev_options = optarg; break;  		// device specific options
			case 'Q': quit_flag = TRUE; break; 				// quit after init
			case 'r': resp_file = optarg; break; 			// response file name
			case 't': io_timeout_s = atof(optarg); break;	// timeout in secs
			case 'w': wafermap_file = optarg; break; 		// prober: wafermap file name
			case 'v': verbose_flag = TRUE; break; 			// enable verbose mode
			case 'x': quit_when_done = TRUE; break; 		// exit when lot and loops complete
			case 'h':										// help
			case '?':										// bad option
			default : ++errflg; break;
		}
	}
	// last argument is the device name
	if (optind < argc) {  dev_name = argv[optind++]; }
	else { dev_name = "stdio"; }

	if (errflg)
	{	cerr << MSG_USAGE;
		if (verbose_flag) { cerr << endl << MSG_USAGE_VERBOSE; }
		exit(HELP_EXIT_STATUS);
	}
}



/*****************************************************************************
 *** process_directives ***

 DESCRIPTION:
	Process special action (directive) strings. These are instructions for
	operations other than messages.
*****************************************************************************/
void main_body::process_directives(drand48_data& dDataBuf, drand48_data& lDataBuf)
{
	const char* directive = ar.get_action_str();
	for (bool if_state = TRUE;;)
	{
		while (isspace(*directive) || ispunct(*directive)) { ++directive; }
		if (*directive == '\0') { break; }
		DBGV_VAL(directive);
		if (strmatchi(directive, STR_INDEX_CMD))
		{
			if (wm.is_valid())
			{
				DBG_MSG8("Sites on wafer=", wm.sites_on_wafer(), "; XY=", wm.x_pos(), ",", wm.y_pos(), "; aliases=", wm.dice_aliases());
				wm.index();
				if (wm.is_end_of_wafer())
				{	if (!verbose_flag) { cerr << INF_END_OF_WAFER << wm.wafer_id() << endl; }
					if (auto_mode)
					{	wm.start_wafer();
						if (wm.is_end_of_lot())
						{	if (!verbose_flag) { cerr << INF_END_OF_LOT << wm.lot_id() << endl; }
							if (wm.is_done() && quit_when_done)
							{	exit(GOOD_EXIT_STATUS);
							}
						}
					}
				}
				else
				{	process_alias_action(io_timeout_s, dDataBuf);
				}
			}
		}
		else if (strmatchi(directive, STR_GOTO_CMD)) // format "GOTO entry". remaining directives skipped after goto executes
		{	while (isgraph(*directive)) { ++directive; } // skip command string
			while (isspace(*directive)) { ++directive; }
			match_str_buf.reset().parseinfind(directive, "; \t");
			match_str = match_str_buf.c_str();
			skip_read = TRUE;
		}
		else if (strmatchi(directive, STR_NOMATCH_CMD)) // format "NOMATCH entry"
		{	while (isgraph(*directive)) { ++directive; } // skip command string
			while (isspace(*directive)) { ++directive; }
			on_nomatch_goto.reset().parseinfind(directive, "; \t");
		}
		else if (strmatchi(directive, STR_INVISIBLE_CMD))
		{	invisible = TRUE;
		}
		else if (strmatchi(directive, STR_NOREAD_CMD))
		{	skip_read = TRUE;
		}
		else if (strmatchi(directive, "listen"))
		{	get_reply = TRUE;
		}
		else if (strmatchi(directive, STR_STARTWAFER_CMD))
		{	if (wm.is_valid())
			{	wm.start_wafer();
				if (wm.is_end_of_lot())
				{	if (!verbose_flag) { cerr << INF_END_OF_LOT << wm.lot_id() << endl; }
					if (wm.is_done() && quit_when_done)
					{	exit(GOOD_EXIT_STATUS);
					}
				}
				else
				{	process_alias_action(io_timeout_s, dDataBuf);
				}
			}
		}
		else if (strmatchi(directive, STR_STARTLOT_CMD))
		{	if (wm.is_valid())
			{	wm.start_lot();
			}
		}
		else if (strmatchi(directive, STR_ENDLOT_CMD))
		{	force_end_lot = TRUE;
		}
		else if (strmatchi(directive, STR_STOP_CMD))
		{	if (wm.is_valid())
			{	wm.stop();
			}
		}
		else if (strmatchi(directive, STR_RESUME_CMD))
		{	if (wm.is_valid())
			{	wm.resume();
			}
		}
		else if (strmatchi(directive, STR_GOXY_CMD)) // format "GOXY: <x>,<y>"
		{	if (wm.is_valid())
			{	const char*& s = directive; // alias for brevity
				while (isalpha(*s) || isspace(*s) || *s == ':') { ++s; } // optional colon
				int x = atoi(s);
				while (isdigit(*s) || isspace(*s)) { ++s; }
				if (*s == ',') { ++s; }
				int y = atoi(s);
				wm.go_coord(x, y);
				if (verbose_flag) { cerr << INF_GO_COORD << x << "," << y << endl; }
			}
		}
		else if (strmatchi(directive, STR_STATE_CMD)) // format "STATE: <state>"
		{	const char*& s = directive; // alias for brevity
			while (isalpha(*s) || isspace(*s) || *s == ':') { ++s; } // optional colon
			ar.set_state(atoi(s));
		}
		else if (strmatchi(directive, STR_JAM_CMD)) // format "JAM: <jam number>"
		{	const char*& s = directive; // alias for brevity
			while (isalpha(*s) || isspace(*s) || *s == ':') { ++s; } // optional colon
			jam_type = atoi(s);
		}
		else if (strmatchi(directive, STR_CLRJAM_CMD))
		{	jam_type = 0;
		}
		else if (strmatchi(directive, STR_ERR_CMD)) // format "ERR: <err number>"
		{	const char*& s = directive; // alias for brevity
			while (isalpha(*s) || isspace(*s) || *s == ':') { ++s; } // optional colon
			err_type = atoi(s);
		}
		else if (strmatchi(directive, STR_CLRERR_CMD))
		{	err_type = 0;
		}
		else if (strmatchi(directive, STR_VERIFYBIN_CMD))
		{	// not implemented - need to parse bin message
		}
		else if (strmatchi(directive, STR_PRINT_CMD))
		{	skip_write = TRUE;
			msg_buf.reset();
			make_msg(msg_buf, ar.get_response_str(), dDataBuf, lDataBuf);
			cerr << msg_buf << endl;
		}
		else if (strmatchi(directive, STR_IF_CMD)) // format "IF (<condition>) ..."
		{	const char* s = directive;
			s = strchr(s, '(');
			if (s)
			{	++s;
				while (isspace(*s)) { ++s; }
				bool not_flag = FALSE;
				if (*s == '!')
				{	not_flag = TRUE;
					++s;
					while (isspace(*s)) { ++s; }
				}
				if      (strmatchi(s, STR_IF_COND_EOW))    { if_state = wm.is_end_of_wafer(); }
				else if (strmatchi(s, STR_IF_COND_EOL))    { if_state = wm.is_end_of_lot(); }
				else if (strmatchi(s, STR_IF_COND_WMDONE)) { if_state = wm.is_done(); }
				else if (strmatchi(s, STR_IF_COND_ERR))    { if_state = (err_type != 0) ? TRUE : FALSE; }
				else if (strmatchi(s, STR_IF_COND_JAM))    { if_state = (jam_type != 0) ? TRUE : FALSE; }
				if (not_flag) { if_state = if_state ? FALSE : TRUE; } // invert sense of "if" statement if there was a '!'
				if (if_state)
				{	directive = strchr(s, ')'); // find end of condtional statement
					if (directive) { ++directive; continue; }
					else { break; }
				}
				else // if condition was false then move to the ELSE clause if any
				{	directive = strstri(directive, STR_ELSE_CMD);
					if (directive) { directive += strlen(STR_ELSE_CMD); continue; }
				else { break; }
				}
			}
			else
			{	cerr << ERR_SYNTAX_NO_PAREN << directive << endl;
				exit(FAIL_EXIT_STATUS);
			}
		}
		else if (strmatchi(directive, STR_ELSE_CMD)) // format "ELSE ..."
		{	if (if_state) { break; } // quit the directive processing if the codition was true
		}
		else if (strmatchi(directive, STR_SMINFO_CMD))
		{	cerr << "State: " << ar.get_state() << ": " << ar << endl;
		}
		else if (strmatchi(directive, STR_DUMP_IO_CMD))
		{	pio->dump();
		}
		else if (strmatchi(directive, STR_LOG_IO_CMD))
		{	const char*& s = directive; // alias for brevity
			while (isalpha(*s) || isspace(*s) || *s == ':') { ++s; } // optional colon
			pio->set_enable_log(atoi(s) ? TRUE : FALSE);
		}
		else if (strmatchi(directive, STR_TIMEOUT_CMD)) // format "TIMEOUT <secs>"
		{	const char*& s = directive; // alias for brevity
			while (isalpha(*s) || isspace(*s) || *s == ':') { ++s; } // optional colon
			response_timeout.set_s(atof(s));
			DBG_VAL(response_timeout.get_s());
		}
		else if (strmatchi(directive, STR_SYSTEM_CMD))
		{	skip_write = TRUE;
			make_msg(msg_buf.erase(), ar.get_response_str(), dDataBuf, lDataBuf);
			if (!strchr(msg_buf.c_str(), '>'))
			{	// if no redirection already in command, redirect to temp file and read
				msg_buf << STR_REDIRECT << SYSTEM_TMPFILE_NAME;
				system(msg_buf.c_str());
				msg_buf.readfile(SYSTEM_TMPFILE_NAME, TRUE);
				msg_buf.trimlast('\n');
				unlink(SYSTEM_TMPFILE_NAME);
			}
			else
			{	system(msg_buf.c_str());
			}
		}
		else if (strmatchi(directive, STR_QUIT_CMD))
		{	if (verbose_flag) { cerr << INF_QUIT << endl; }
			exit(GOOD_EXIT_STATUS);
		}
		else if (strmatchi(directive, STR_EXIT_CMD))
		{	if (verbose_flag) { cerr << INF_EXIT << endl; }
			const char*& s = directive; // alias for brevity
			while (isalpha(*s) || isspace(*s) || *s == ':') { ++s; } // optional colon
			exit(atoi(s));
		}
		else if (strmatchi(directive, STR_LOAD_WAFERMAP_CMD))
		{	skip_write = TRUE;
			make_msg(msg_buf.erase(), ar.get_response_str(), dDataBuf, lDataBuf);
			wm.delete_list();
			wm.load_list(msg_buf);
			if (!wm.is_valid())
			{	if (!wm.verbose()) { cerr << ERR_OPEN_FILE << msg_buf << endl; }
				exit(FAIL_EXIT_STATUS);
			}
		}
		else
		{	cerr << WRN_UNKNOWN_DIRECTIVE << directive << endl;
		}

		// look for another directive
		if (directive) { directive = strchr(directive, ';'); } // find command separator
		if (!directive || *directive == '\0') { break; }
	} // for
} // process_directives



/*****************************************************************************
 *** process_signals ***

 DESCRIPTION:
	Process any pending signals that control operation of the program.
*****************************************************************************/
const char* main_body::process_signals(const char* str)
{
	// process signals
	if (signal_flag)
	{
		// a signal was caught. alter the str and clear flag
		if (signal_flag & SIGACTION_USR1)
		{	signal_flag &= ~SIGACTION_USR1;
			str = STR_SIGUSR1;
		}
		else if (signal_flag & SIGACTION_USR2)
		{	signal_flag &= ~SIGACTION_USR2;
			str = STR_SIGUSR2;
		}
		else if (signal_flag & SIGACTION_HUP)
		{	signal_flag &= ~SIGACTION_HUP;
			str = STR_SIGHUP;
		}
		else if (signal_flag & SIGACTION_INT)
		{	signal_flag &= ~SIGACTION_INT;
			str = STR_SIGINT;
		}
		skip_read = TRUE;
	} // if signal_flag
	return str;
}



/*****************************************************************************
 *** make_msg ***

 DESCRIPTION:
	Builds a message based on special format string.
	Format specifiers:
	%A	dice alias string
	%D	test site number
	%L	lot id string
	%P	previous message received
	%R	random float in the range min,max: %R(min,max)
	%T	lot state string
	%W	wafer id string
	%Z	substitute contents of file within delimeters i.e. "%Z`file.txt`"
	%a	dice alias char
	%c	error number
	%d	test site number as an alpha char
	%j	jam number
	%m	site map: "<site>:<x offset>,<y offset>;..." no spaces
	%o	number of sites on wafer
	%r	random integer in the range min,max: %r(min,max)
	%s	number of sites
	%x	ref x coordinate
	%y	ref y coordinate
	%X	site x coordinate
	%Y	site y coordinate
	%h	site x offset
	%v	site y offset
	%z	substitute output of system command within delimeters i.e. "%z`ls`"
	%%	'%'
	Non-printing format specifiers that affect operation:
	%M	multi-site looping - loops sites through portion of format str between two %M
	%I	set ignore printing mode
		"%<num>I" ignore site, print only if site <num> is not the current site (num = max if > max).
		"%+I"     ignore inactive, print only if site is active.
		"%-I"     ignore active, print only if site is inactive.
		"%+-I"    toggle the ignore print mode until a %+I, %-I, or site change occurs.
		"%#I"     ignore if last site (or "%!I").
		"%+#I"    ignore if last active site (or "%+!I").
		"%-#I"    ignore if first active site (or "%-!I").
		"%I"      disable site status checking (normal operation).
	%S	set test site number
	%e	change float format
	%E	change float format
	%f	change float format
	%g	change float format
	%G	change float format
*****************************************************************************/
void main_body::make_msg(zstr& out_buf, const char* format_str, drand48_data& dDataBuf, drand48_data& lDataBuf)
{
	zstr fmt, aux_buf;
	char fmt_type, float_fmt = 'f';
	const char *pmultiloopstr = 0, *premain = format_str;
	int site = 1;
	int first_active_site = 0, last_active_site = 0;
	bool print_enabled = TRUE, ignore_active_sites = FALSE, ignore_inactive_sites = FALSE;

	for (;;)
	{
		const char* pch = strchr(premain, '%');
		if (!pch) { break; }
		if (print_enabled)
		{	out_buf.put(premain, pch);	// put in format string up to but not incl '%'
		}
		fmt = '%';
		bool plus = FALSE, minus = FALSE, hash = FALSE;
		for (++pch; *pch != '\0'; ++pch) // process a single format specifier
		{	// Parse the flags, width, precision and type
			if (isalpha(*pch))    { break; }		// quit loop if we get the format char
			else if (*pch == '%') { break; } 		// check for "%%" (indicates "%")
			else if (*pch == '+') { plus = TRUE; }
			else if (*pch == '-') { minus = TRUE; }
			else if (*pch == '#') { hash = TRUE; }
			else if (*pch == '!') { hash = TRUE; fmt << '#'; continue; }
			else if (*pch == '*') { fmt << '0'; }	// disallow runtime width/precision
			fmt << *pch;
		}
		fmt_type = *pch++;	// get the format specifier (replaced for sprintf below)
		premain = pch;		// point to remaining portion of format string
		if (!print_enabled && !strchr("IMS", fmt_type)) { continue; }
		switch (fmt_type)
		{
			case 'A':	// dice alias string
				fmt << 's';
				out_buf.sprintf(fmt, wm.dice_aliases());
				break;
			case 'D':	// test site number
				fmt << 'd';
				out_buf.sprintf(fmt, site);
				break;
			case 'L':	// lot id string
				fmt << 's';
				out_buf.sprintf(fmt, wm.lot_id().c_str());
				break;
			case 'P':	// previous message received
				fmt << 's';
				out_buf.sprintf(fmt, prev_recv_msg.c_str());
				break;
			case 'R':	// random float: format %<w>.<p>R(min,max) (note that '(' & ')' can also be '<' & '>')
			{	fmt << float_fmt;
				if (*pch != '(' && *pch != '<') { return; } // quit if invalid (missing delimeter)
				double rfltmin = atof(++pch); // skip 1st enclosing punct char & get min rand value
				pch = strchr(pch, ',');
				if (!pch) { return; } // quit if invalid (missing comma)
				double rfltmax = atof(++pch); // skip comma & get max rand value
				// now skip number & 2nd enclosing punct char
				while (*pch != ')' && *pch != '>' && *pch != '\0') { ++pch; }
				if (!pch || *pch == '\0') { return; } // quit if invalid (missing ')')
				premain = ++pch; // update remaining text pointer
				out_buf.sprintf(fmt, rand_val(rfltmin, rfltmax, dDataBuf));
				break;
			}
			case 'T':	// lot state string
				fmt << 's';
				out_buf.sprintf(fmt, wm.lot_state_str());
				break;
			case 'W':	// wafer id string
				fmt << 's';
				out_buf.sprintf(fmt, wm.wafer_id().c_str());
				break;
			case 'Z':	// substitute contents of file between delimeters
			{
				charbuf delim = *pch++;
				zstr filename;
				size_t n = filename.parseinfind(pch, delim);
				if (n > 0)
				{
					pch += n+1; // move past second delimeter
					premain = pch;	// update pointer to remaining portion of format string
					out_buf.readfile(filename, FALSE);
					out_buf.trimlast('\n');
				}
				break;
			}
			case 'a':	// dice alias char
				fmt << 'c';
				out_buf.sprintf(fmt, wm.die_alias(site));
				break;
			case 'c':	// error number
				fmt << 'd';
				out_buf.sprintf(fmt, err_type);
				break;
			case 'd':	// test site alpha
				fmt << 'c';
				out_buf.sprintf(fmt, toalpha(site));
				break;
			case 'j':	// jam number
				fmt << 'd';
				out_buf.sprintf(fmt, jam_type);
				break;
			case 'm':	// site map: "<site>:<x offset>,<y offset>;..." no spaces
				fmt << 's';
				wm.get_site_map(aux_buf);
				out_buf.sprintf(fmt, aux_buf.c_str());
				break;
			case 'o':	// number of sites on wafer
				fmt << 'd';
				out_buf.sprintf(fmt, wm.sites_on_wafer());
				break;
			case 'O':	// sites on wafer
			{
				if (hash)
				{	// use a char for every 4-sites and add the width to produce ASCII char
					// for hex-ascii (reverse nibble order) use "%#O"; for TSK "O" query use "%#64O"
					const char* s = fmt.c_str();
					while (ispunct(*s) || isalpha(*s)) { ++s; }
					unsigned int offset = static_cast<unsigned int>(atol(s));
					if (offset == 0) { offset = '0'; }
					const unsigned int mask = 0x0F;
					unsigned int bits = wm.binary_map_sites_on_wafer();
					for (;;)
					{	char c = static_cast<char>((bits & mask) + offset);
						out_buf << c;
						bits >>= 4; // MAGIC!! 4 sites at a time
						if ((!bits) & mask) { break; }
					}
				}
				else
				{	fmt << "lX";
					out_buf.sprintf(fmt, wm.binary_map_sites_on_wafer());
				}
				break;
			}
			case 'r':	// random integer: format %<w>.<p>r(min,max) (note that '(' & ')' can also be '<' & '>')
			{	fmt << 'd';
				if (*pch != '(' && *pch != '<') { return; } // quit if invalid (missing delimeter)
				int rintmin = atoi(++pch); // skip 1st enclosing punct char & get min rand value
				pch = strchr(pch, ',');
				if (!pch) { return; } // quit if invalid (missing comma)
				int rintmax = atoi(++pch); // skip comma & get min rand value
				// now skip 2nd enclosing punct char
				while (*pch != ')' && *pch != '>' && *pch != '\0') { ++pch; }
				if (*pch == '\0') { return; } // quit if invalid (missing ')')
				premain = ++pch; // update remaining text pointer
				out_buf.sprintf(fmt, rand_val(rintmin, rintmax, lDataBuf));
				break;
			}
			case 's':	// number of sites
				fmt << 'd';
				out_buf.sprintf(fmt, wm.sites_count());
				break;
			case 'x':	// ref x coordinate
				fmt << 'd';
				out_buf.sprintf(fmt, wm.x_pos());
				break;
			case 'y':	// ref y coordinate
				fmt << 'd';
				out_buf.sprintf(fmt, wm.y_pos());
				break;
			case 'X':	// site x coordinate
				fmt << 'd';
				out_buf.sprintf(fmt, wm.x_pos(site));
				break;
			case 'Y':	// site y coordinate
				fmt << 'd';
				out_buf.sprintf(fmt, wm.y_pos(site));
				break;
			case 'h':	// site x offset
				fmt << 'd';
				out_buf.sprintf(fmt, wm.x_offset(site));
				break;
			case 'v':	// site y offset
				fmt << 'd';
				out_buf.sprintf(fmt, wm.y_offset(site));
				break;
			case 'z':	// execute a system command and put output into string
			{
				charbuf delim = *pch++;
				zstr cmd;
				size_t n = cmd.parseinfind(pch, delim);
				if (n > 0)
				{
					pch += n+1; // move past second delimeter
					premain = pch;	// update pointer to remaining portion of format string
					cmd << STR_REDIRECT << SYSTEM_TMPFILE_NAME;
					system(cmd.c_str());
					out_buf.readfile(SYSTEM_TMPFILE_NAME, FALSE);
					out_buf.trimlast('\n');
					unlink(SYSTEM_TMPFILE_NAME);
				}
				break;
			}

			// format specifiers that change things
			case 'M':	// multi-site looping - loops through portion of format str between two %M
				if (!pmultiloopstr)
				{	pmultiloopstr = premain;
					site = 1;
				}
				else
				{	++site;
					if (site > wm.sites_count())
					{	site = 1;
						pmultiloopstr = 0;
					}
					else
					{	premain = pmultiloopstr;
					}
				}
				if      (ignore_inactive_sites) { print_enabled = wm.on_wafer(site); }
				else if (ignore_active_sites)   { print_enabled = wm.on_wafer(site) ? FALSE : TRUE; }
				else                            { print_enabled = TRUE; }
				break;
			case 'I':	// set ignore print mode
				if (!plus && !minus)
				{	int ig_site = hash ? wm.sites_count() : atoi(fmt.c_str()+1);
					if (ig_site > wm.sites_count()) { ig_site = wm.sites_count(); }
					if (ig_site == site) { print_enabled = FALSE; }	// ignore a specific site
					else                 { print_enabled = TRUE; }	// disable ignoring
					break;
				}
				if (hash)
				{
					if (!first_active_site) // only do this processing if needed
					{	for (int n = 1; n <= wm.sites_count(); ++n)
						{	if (wm.on_wafer(n))
							{	if (!first_active_site)   { first_active_site = n; }
								if (n > last_active_site) { last_active_site = n; }
							}
						}
					}
					if      (plus  && site == last_active_site)  { print_enabled = FALSE; }	// ignore if last active site
					else if (minus && site == first_active_site) { print_enabled = FALSE; }	// ignore if first active site
					break;
				}
				if (plus && minus)   { print_enabled = print_enabled ? FALSE : TRUE; break; } // toggle
				ignore_inactive_sites = plus;
				ignore_active_sites = minus;
				if      (ignore_inactive_sites) { print_enabled = wm.on_wafer(site); }
				else if (ignore_active_sites)   { print_enabled = wm.on_wafer(site) ? FALSE : TRUE; }
				break;
			case 'S':	// set test site number
				if      (plus)  { ++site; }
				else if (minus) { --site; }
				else            { site = atoi(fmt.c_str()+1); }
				if (site > wm.sites_count()) { site = wm.sites_count(); }
				if (site < 1) { site = 1; }
				if      (ignore_inactive_sites) { print_enabled = wm.on_wafer(site); }
				else if (ignore_active_sites)   { print_enabled = wm.on_wafer(site) ? FALSE : TRUE; }
				break;
			case 'e':	// change float format
			case 'E':
			case 'f':
			case 'g':
			case 'G':
				float_fmt = fmt_type;
				break;
			case '%': out_buf << '%'; break;
			default: break; // ignore it if not defined
		} // switch
	} // for (;;)
	out_buf << premain;	// finish up with any chars after the last format specifier
} // make_msg



/*****************************************************************************
 *** process_alias_action ***

 DESCRIPTION:
 	Certain bin aliases have special meanings. They specify one of the
	special alias actions such as jams, delays etc.
	Processes only the first action alias found.
*****************************************************************************/
int main_body::process_alias_action(float timeout, drand48_data& dDataBuf)
{
	const char* alias = wm.dice_aliases();

	// write to alias index file
	if (wafer_index_file)
	{	wmif.seekp(0); // write current aliases at top of file
		wmif << alias << endl;
	}

	int action = ALIAS_ACT_NONE, value_rtn;
	double sleeptime;
	for (; *alias != '\0'; ++alias)
	{	action = get_bin_alias_action(*alias, value_rtn);
		if (action != ALIAS_ACT_NONE) { break; }
	}
	switch (action)
	{
		case ALIAS_ACT_NONE:
			break;
		case ALIAS_ACT_STOP:
			wm.stop();
			cerr << INF_QUIT_STOP_ALIAS << endl;
			exit(GOOD_EXIT_STATUS);
		case ALIAS_ACT_JAM:
			wm.stop();
			if (verbose_flag) { cerr << INF_JAM_STOP << endl; }
			jam_type = value_rtn;
			break;
		case ALIAS_ACT_ERR:
			if (verbose_flag) { cerr << INF_PH_ERROR << endl; }
			err_type = value_rtn;
			break;
		case ALIAS_ACT_DELAY:
			s_sleep(timeout * static_cast<double>(value_rtn));
			break;
		case ALIAS_ACT_RDELAY:
			sleeptime = timeout * static_cast<double>(value_rtn);
			s_sleep(rand_val(0.0, sleeptime, dDataBuf));
			break;
		default:
			break;
	}
	return action;
}



/////////////////////////////////////////////////////////////////////////////////
//									io_obj
/////////////////////////////////////////////////////////////////////////////////

io_obj::io_obj(const char* dev_name)
{
	port = 0;
	io_type	= IO_NONE;
	create(dev_name);
}

bool io_obj::create(const char* dev_name)
{
	valid = FALSE;
	const char* dev = dev_name;
	static const char dev_dir[] = "/dev/";
	const size_t dev_dir_len = sizeof(dev_dir)/sizeof(dev_dir[0]);
	if (strmatchi(dev_name, dev_dir)) { dev += dev_dir_len - 1; }

	if      (strmatchi(dev,   "gpib"))  { io_type = IO_GPIB; }
	else if (strmatchi(dev,   "term/")) { io_type = IO_SERIAL; }
	else if (strmatchi(dev,   "cua/"))  { io_type = IO_SERIAL; }
	else if (strmatchi(dev,   "ttyS"))  { io_type = IO_SERIAL; }
	else if (strmatchi(dev,   "tty"))   { io_type = IO_STDIO; }
	else if (strequ(dev_name, "stdio")) { io_type = IO_STDIO; }
	else if (strequ(dev_name, "dummy")) { io_type = IO_DUMMY; }
	else if (*dev_name == '\0')         { io_type = IO_STDIO; } // default to stdio if not specified
	else 
	{	cerr << "I/O device not recognized; defaulting to stdio\n";
		io_type = IO_STDIO; // default to stdio
	}

	if (port) { delete port; port = 0; }
	switch (io_type)
	{
		case IO_GPIB  : port = new io_gpib(dev_name); break;
		case IO_SERIAL: port = new io_serial(dev_name); break;
		case IO_STDIO : port = new io_stdio(dev_name); break;
		case IO_DUMMY : port = new io_dummy(dev_name); break;
		default: return FALSE;
	}
	valid = TRUE;
	return TRUE;
}

void io_obj::dump(ostream& ost, int indent)
{
	DUMP_BEGIN(ost, indent, "io_obj");
	DUMP(io_type);
	DUMP_BOOL(valid);
	DUMP_POBJ(port);
	DUMP_END();
}



/////////////////////////////////////////////////////////////////////////////////
//									io_port
/////////////////////////////////////////////////////////////////////////////////

io_port::io_port(const char* name)
{
	status_code = INIT;
	dev_name 	= name ? name : DFLT_PORT_DEV_NAME;
	eos_char	= DFLT_EOS;
	memset(rd_buf, '\0', MAX_MSG_LEN+1); // supress purify messages (doesn't know about ibrd)
}

void io_port::dump(ostream& ost, int indent)
{
	DUMP_BEGIN(ost, indent, "io_port");
	DUMP(status_code);
	DUMP_STR(dev_name);
	DUMP_CHAR(eos_char);
	DUMP_STR(rd_buf);
	DUMP_OBJ(log);
	DUMP_END();
}



/////////////////////////////////////////////////////////////////////////////////
//									io_stdio
/////////////////////////////////////////////////////////////////////////////////

bool io_stdio::read()
{
	// set up event monitoring & wait for data (gave up trying to get it to work with cin)
	int fd = fileno(stdin);
	fd_set readfds;
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);

	ms_timer tm(io_timeout_s);
	size_t n = 0;
	DBGV_MSG3("Waiting for ", io_timeout_s, " s");

	for (status(BUSY); status() == BUSY;)
	{
		if (tm.done() && io_timeout_s > 0)
		{	status(TIMEOUT);
			break;
		}
		// convert (remaining) timeout to timeval struct for select
		double remaining_s = io_timeout_s - tm.elapsed_s();
		struct timeval	tv = sec_to_timeval(remaining_s);

		// don't care about writefds and exceptfds
		if (select(fd+1, &readfds, NULL, NULL, (io_timeout_s >= 0.0 ? &tv : NULL)) == -1)
		{	if (errno == EINTR)
			{	if (signal_flag)
				{	status(INTERRUPT);
					break; // quit if a signal comes
				}
				continue;
			}
			error(ERR_SELECT_FAIL);
			break;
		}
		// check if there is data to read or a timeout
		if (FD_ISSET(fd, &readfds))
		{	// something was written into the device
			for (;;)
			{
				char c;
				ssize_t nbytes = ::read(fd, &c, 1);
				if (nbytes > 0)
				{	log.log_recv(c);
					if (c == '\n') { status(SUCCESS); break; }
					rd_buf[n++] = c;
					if (n >= MAX_MSG_LEN)
					{	error(ERR_BUF_OVERRUN);
						break;
					}
					continue;
				}
				else if (nbytes == 0)     { break; }    // no data
				else if (errno == EINTR)  { continue; } // signal
				else if (errno == EAGAIN) { break; }    // no data for tty w/ O_NONBLOCK
				error(ERR_READ_FAIL, errno);
				break;
			} // for read
		} // if FD_ISSET
		else
		{	us_sleep(IO_SLEEP_US);
		}
	} // for BUSY
	rd_buf[n] = '\0'; // terminate string
	log.log_stby();
	return status() == SUCCESS ? TRUE : FALSE;
}

bool io_stdio::write(const char* str, size_t)
{
	cout << str << endl;
	log.log_send(str);
	log.log_stby();
	return status(SUCCESS);
}

bool io_stdio::special_response(const char* str)
{
	cout << str << endl;
	log.log_send("@");
	log.log_send(str);
	log.log_stby();
	return status(SUCCESS);
}

int io_stdio::error(const char* context, int code)
{
	log.log_stby();
	if (status() == SUCCESS || status() == BUSY) { status(ERROR); }
	cerr << MSG_ERROR_INTRO;
	if (code > 0) { perror(context); }
	else { cerr << context << endl; }
	return FAIL_EXIT_STATUS;
}



/////////////////////////////////////////////////////////////////////////////////
//									io_gpib
/////////////////////////////////////////////////////////////////////////////////

io_gpib::io_gpib(const char* name) : io_port(name)
{
	// private
	brd 		= -1;
	dev 		= -1;
	pad 		= strstr(dev_name, DFLT_GPIB_DEV_NAME) ? DFLT_PRIADDR : DFLT_PRIADDR_ALT;
	cic 		= 0; // default is not CIC
	protocol	= DFLT_PROTOCOL;
	io_timeout_code = DFLT_GPIB_IO_TIMOUT_CODE;
	srq_delay_ms = 0;
	log.log_prefix("GPIB");
}

// parse options string
void io_gpib::config(const char* options)
{
	char *buf = new char[strlen(options)+1]; // make buffer for strtok
	strcpy(buf, options); // safe due to right-sized alloc

	// look for protocol options
	protocol = PROT_NONE;
	if (strstri(buf, "AEOS"))       { protocol |= PROT_AEOS; }
	if (strstri(buf, "REOS"))       { protocol |= PROT_REOS; }
	if (strstri(buf, "XEOS"))       { protocol |= PROT_XEOS; }
	if (!(protocol & PROT_EOS)) // AEOS | REOS | XEOS
	{	if (strstri(buf, "EOS"))    { protocol |= PROT_EOS; }
	}
	if (strstri(buf, "EOI"))        { protocol |= PROT_EOI; }
	if (protocol == PROT_NONE)      { protocol = DFLT_PROTOCOL; }
	if (strstri(buf, "NONE"))       { protocol = PROT_NONE; }

	if (strstri(buf, "RCRLF"))      { protocol |= PROT_RCRLF; }
	if (strstri(buf, "ACRLF"))      { protocol |= PROT_ACRLF; }
	if (!(protocol & PROT_CRLF)) // ACRLF | RCRLF
	{	if  (strstri(buf, "CRLF"))  { protocol |= PROT_CRLF; }
	}
	cic = strstri(buf, "CIC") ? 1 : 0;

	// parse "port:<primary address>"
	char *str = strstri(buf, "port");
	if (str)
	{	// unspecified parameters are unchanged (comma must be present though)
                char* l;
		str = strtok_r(str, ":", &l);
		str = strtok_r(NULL, ",", &l);
		if (str) { pad = atoi(str); }
	}
	// parse "srqdly:<milliseconds>"
	str = strstri(buf, "srqdly");
	if (str)
	{	while (isalpha(*str)) { ++str; }
		if (*str == ':') { ++str; }
		srq_delay_ms = atol(str);
	}
	delete [] buf;
}

void io_gpib::print_config()
{
	cerr << "GPIB Config: device=" << dev_name << ", CIC=" << yes_no(cic) 
	     << ", protocol=0x" << hex << protocol << dec << ", primary addr=" << pad << endl;
}

bool io_gpib::open()
{
	cerr << INF_OPEN_GPIB_DEV << dev_name << endl;
	// look up the board
	int value, sta;
	brd = ibfind((char *)dev_name);
	sta = ThreadIbsta();
	while (isalpha(*dev_name)) { ++dev_name; }
	brd_id = atoi(dev_name);
	DBG_VAL(brd);
	if (sta & GPIB_ERR || brd < 0) { exit(error("ibfind")); }
	// Usually GPIB board used must be configured so that it is NOT system controller.
	sta = ibconfig(brd, IbcSC, cic);
	//	sta = ibrsc(brd, cic);
	if (sta & GPIB_ERR) { exit(error("ibrsc")); }
	// Set up message termination
	value = eos_char;
	//	if (protocol & PROT_REOS) { value |= REOS; } // terminate read on EOS character
	//	if (protocol & PROT_XEOS) { value |= XEOS; } // assert EOI when EOS is sent
	//	sta = ibeos(brd, value);
	if (protocol & PROT_REOS) {
	  sta = ibconfig(brd, IbcEOSrd, 1);
	  if (sta & GPIB_ERR) { exit(error("ibeos")); }
	} // terminate read on EOS character
	if (protocol & PROT_XEOS) {
	  sta = ibconfig(brd, IbcEOSwrt, 1);
	  if (sta & GPIB_ERR) { exit(error("ibeos")); }
	} // terminate read on EOS character
	sta = ibconfig(brd, IbcEOSchar, eos_char);
	if (sta & GPIB_ERR) { exit(error("ibeos")); }
	sta = ibconfig(brd, IbcEOT, (protocol & PROT_EOI)?1:0); // assert EOI at end of message (even without EOS)
	//	sta = ibeot(brd, (protocol & PROT_EOI)?1:0); // assert EOI at end of message (even without EOS)
	if (sta & GPIB_ERR) { exit(error("ibeot")); }
	// Set the address
	sta = ibconfig(brd, IbcPAD, pad);
	//	sta = ibpad(brd, pad);
	if (sta & GPIB_ERR) { exit(error("ibpad")); }
	// Set the timeout
	sta = ibconfig(brd, IbcTMO, io_timeout_code);
	//	sta = ibtmo(brd, io_timeout_code);
	if (sta & GPIB_ERR) { exit(error("ibtmo")); }
	// check the address & print startup message
	sta = ibask(brd, IbaPAD, &value);
	if (sta & GPIB_ERR) { exit(error("ibask")); }
	if (value != pad)
	{	exit(error(ERR_PAD_FAIL));
	}
	// check the controller mode and print
	sta = ibask(brd, IbaSC, &value);
	if (sta & GPIB_ERR) { exit(error("ibask")); }
	if (value != cic)
	{	exit(error(ERR_CIC_FAIL));
	}
	return TRUE;
}

bool io_gpib::close()
{
	int sta;
	// unassert the RSV(SRQ) line & clear the SRQ byte
	sta = ibconfig(brd, IbcRsv, 0);
	//	sta = ibrsv(brd, 0);
	// take the board offline
	sta = ibonl(brd, 0);
	if (sta & GPIB_ERR)
	{	error("ibonl");
		return FALSE;
	}
	if (is_dev())
	{	// take device offline
		sta = ibonl(dev, 0);
		if (sta & GPIB_ERR)
		{	error("ibonl");
			return FALSE;
		}
	}
	return TRUE;
}


bool io_gpib::wait()
{
	int sta = 0;
	if (get_reply) { get_reply = FALSE; return read(); }
	int mask = END | TIMO;
	if (cic) { mask |= SRQI | TIMO; }
	else     { mask |= LACS; }
	sta = ibwait(brd, mask);
	bool rtn = false;
	if      ((sta & SRQI && cic) || sta & RQS)  { status(SERVICE_REQ); rtn = poll(); }
	else if (sta & LACS)		 { rtn = read(); }
	else if (sta & END && !(mask & SRQI)) { rtn = read(); }
//	else if (sta & CMPL)		 { log.log_recv(rd_buf); log.log_stby(); rtn = status(SUCCESS); }
	else if (sta & TIMO)		 { rtn = status(TIMEOUT); }
	else if (sta & GPIB_ERR)
	{	error("ibwait");
		rtn = status(ERROR);
	}
	else { rtn = status(INTERRUPT); }

	return rtn;
}


bool io_gpib::read()
{
	DBGV_MSG7("ibrd(", brd, ", ", &rd_buf, ", ", MAX_MSG_LEN, ")");
	int sta = ibrd(io_handle(), rd_buf, MAX_MSG_LEN);
	int cnt = ThreadIbcnt();
	ASSERT(cnt <= MAX_MSG_LEN);
	rd_buf[cnt] = '\0';
	if (sta & END)
	{	// received a message
		log.log_recv(rd_buf);
		log.log_stby();
	}
	else if (sta & TIMO)
	{	return status(TIMEOUT);
	}
	else if (sta & GPIB_ERR)
	{	error("ibrd");
		return status(ERROR);
	}
	else if (cnt == MAX_MSG_LEN)
	{	// received a message but reached max buffer length
		log.log_recv(rd_buf);
		log.log_stby();
		error(ERR_MSG_TOO_LONG);
		return status(ERROR);
	}
	if (protocol & PROT_REOS && cnt > 0 && rd_buf[cnt-1] == eos_char)
	{	rd_buf[--cnt] = '\0'; // trim off EOS char
	}
	if (protocol & PROT_RCRLF)
	{	while (cnt > 0 && (rd_buf[cnt-1] == '\r' || rd_buf[cnt-1] == '\n'))
		{	rd_buf[--cnt] = '\0'; // trim off trailing CRLF
		}
	}
	return status(SUCCESS);
}

bool io_gpib::write(const char* str, size_t length)
{
	DBGV_MSG7("ibwrt(", brd, ", \"", str, "\", ", length, ")");
	if (length == 0)
	{	return status(SUCCESS);
	}
	zstr buf;
	if (protocol & PROT_ACRLF)
	{	buf << str << "\r\n";
		str = buf.c_str();
		length = buf.size();
	}
	if (protocol & PROT_AEOS)
	{	buf << str << eos_char;
		str = buf.c_str();
		length = buf.size();
	}
	int sta = ibwrt(io_handle(), (char *)str, length);
	if (sta & GPIB_ERR)
	{	error("ibwrt");
		return status(ERROR);
	}
	else
	{	// sent successfully
		log.log_send(str);
		log.log_stby();
		DBGV_MSG("ibwrt complete");
	}
	return status(SUCCESS);
}

bool io_gpib::poll(int base)
{
	char srqbyte;
	DBGV_MSG3("ibrsp(", dev, ", &srqbyte)");
	int sta = ibrsp(dev, &srqbyte);
	if (sta & GPIB_ERR)
	{	error("ibrsp");
		return status(ERROR);
	}

	// default is hex format, but provides decimal
	const char* format = "@SRQ:0x%x";
	if (base == DEC_BASE) { format = "@SRQ:%d"; }
	snprintf(rd_buf, MAX_MSG_LEN, format, srqbyte);
	log.log_recv_hex(srqbyte, "SRQ:0x");
	log.lout() << " (" << static_cast<int>(srqbyte) << ")";
	log.log_stby();
	return status(SUCCESS);
}

bool io_gpib::special_response(const char* str)
{
	DBG_MSG3("GPIB: special response: \"", str, "\"");
	if (strmatchi(str, "SRQ"))
	{
		while (*str != ':' && *str != '\0') { ++str; }
		if (*str != '\0')
		{	int base = strmatchi(++str, "0x") ? HEX_BASE : DEC_BASE;
			int srqbyte = static_cast<int>(strtoul(str, 0, base));
			DBGV_MSG7("ibrsv(", brd, ", 0x", hex, srqbyte, dec, ")");
			ms_sleep(srq_delay_ms);
			int sta = ibconfig(brd, IbcRsv, srqbyte);
			//			int sta = ibrsv(brd, srqbyte);
			if (sta & GPIB_ERR)
			{	error("ibrsv");
				return status(ERROR);
			}
			log.log_send_hex(srqbyte, "SRQ:0x");
			if (log.log_is_enabled()) { log.lout() << " (" << srqbyte << ")"; }
			log.log_stby();
			return status(SUCCESS);
		}
	}
	if (strmatchi(str, "POLL"))
	{
		// default is hex format, but polld provides decimal
		int base = strmatchi(str, "POLLD") ? DEC_BASE : HEX_BASE;
		return poll(base);
	}
	if (strmatchi(str, "DEV"))
	{
		while (*str != ':' && *str != '\0') { ++str; }
		if (*str != '\0')
		{	int base = strmatchi(++str, "0x") ? HEX_BASE : DEC_BASE;
			dev_pad = static_cast<int>(strtoul(str, 0, base));
			if (dev >= 0)
			{	// take previous device offline
				int sta = ibonl(dev, 0);
				if (sta & GPIB_ERR)
				{	error("ibonl");
					return status(ERROR);
				}
				dev = -1;
			}
			dev = ibdev(brd_id, dev_pad, NO_SAD, io_timeout_code, (protocol & PROT_EOS), (protocol & PROT_EOI));
			if (ThreadIbsta() & GPIB_ERR)
			{	error("ibdev");
				return status(ERROR);
			}
		}
		return status(SUCCESS);
	}
	return status(ERROR);
}

int io_gpib::lookup_timeout(float secs)
{
	for (unsigned i = 0; gpib_timeout_tbl[i].code > 0; ++i)
	{	if (gpib_timeout_tbl[i].time >= secs) { return gpib_timeout_tbl[i].code; }
	}
	return DFLT_IBTIMEOUT;
}

void io_gpib::print_status()
{
	cerr << "Status = " << status_text(ThreadIbsta()) << endl;
}

int	io_gpib::error(const char* context, int code)
{
	log.log_stby();
	cerr << MSG_ERROR_INTRO << context;
	if (code >= 0)
	{	cerr << ": " << error_text(ThreadIberr())
	 	     << ": ibsta=0x" << hex << ThreadIbsta() << dec << ", iberr=" << ThreadIberr()
			 << ", ibcnt=" << ThreadIbcnt() << ", ibcntl=0x" << hex << ThreadIbcnt() << dec << ".\n"
		     << "\tibsta: " << status_text(ThreadIbsta());
	}
	cerr << endl;
	return FAIL_EXIT_STATUS;
}

const char*	io_gpib::error_text(int code)
{	return statrep.error_text(code, gpib_error_text_tbl);
}

const char*	io_gpib::status_text(int code)
{	return statrep.status_text(code, gpib_status_code_text_tbl);
}

void io_gpib::dump(ostream& ost, int indent)
{
	DUMP_BEGIN(ost, indent, "io_gpib");
	DUMP(brd);
	DUMP(brd_id);
	DUMP(dev);
	DUMP(dev_pad);
	DUMP(protocol);
	DUMP(pad);
	DUMP(cic);
	DUMP(io_timeout_code);
	DUMP(srq_delay_ms);
	DUMP_BASE(io_port);
	//DUMP_OBJ(statrep);
	DUMP_END();
}



/////////////////////////////////////////////////////////////////////////////////
//									io_serial
/////////////////////////////////////////////////////////////////////////////////

io_serial::io_serial(const char* name) : io_port(name), rd_ahead(MAX_MSG_LEN)
{
	DBGV_MSG3("io_serial::io_serial(", name, ")");
	// private
	fd			= -1;
	protocol 	= PROT_NONE;
	baud 		= DFLT_BAUD;
	data_bits 	= DFLT_DATABITS;
	parity  	= DFLT_PARITY;
	stop_bits 	= DFLT_STOPBITS;
	io_timeout_s = DFLT_SERIAL_IO_TIMEOUT_S;
	rd_timeout_s = DFLT_SERIAL_RD_TIMEOUT_S;
	set_hs_timeout_s(DFLT_P849_HNDSHK_TIMEOUT);
	log.log_prefix("Serial");
}

// parse options string
void io_serial::config(const char* options)
{
	DBGV_MSG3("io_serial::config(", options, ")");
	char *buf = new char[strlen(options)+1];
	strcpy(buf, options); // safe due to right-sized alloc

	// look for protocol options
	protocol = PROT_NONE;
	if  	(strstri(buf, "P849"))  { protocol |= PROT_P849; }
	else if (strstri(buf, "XON"))   { protocol |= PROT_XONXOFF; }
	else if (strstri(buf, "XOFF"))  { protocol |= PROT_XONXOFF; }
	else if (strstri(buf, "RTS"))   { protocol |= PROT_RTSCTS; }
	else if (strstri(buf, "CTS"))   { protocol |= PROT_RTSCTS; }

	if      (strstri(buf, "AEOS"))  { protocol |= PROT_AEOS; }
	if      (strstri(buf, "REOS"))  { protocol |= PROT_REOS; }
	if (!(protocol & PROT_EOS)) // AEOS | REOS
	{	if  (strstri(buf, "EOS"))   { protocol |= PROT_EOS; }
	}

	if      (strstri(buf, "RCRLF")) { protocol |= PROT_RCRLF; }
	if      (strstri(buf, "ACRLF")) { protocol |= PROT_ACRLF; }
	if (!(protocol & PROT_CRLF)) // ACRLF | RCRLF
	{	if  (strstri(buf, "CRLF"))  { protocol |= PROT_CRLF; }
	}

	// parse "port:<baud>,<data bits>,<parity>,<stop bits>"
	char *str = strstri(buf, "port");
	if (str)
	{	// unspecified parameters are unchanged (comma must be present though)
                char* l;
		str = strtok_r(str, ":", &l);
		str = strtok_r(NULL, ",", &l);
		if (str) { baud = atol(str); }
		str = strtok_r(NULL, ",", &l);
		if (str) { data_bits = atoi(str); }
		str = strtok_r(NULL, ",", &l);
		if (str) { parity = toupper(*str); }
		str = strtok_r(NULL, ",", &l);
		if (str) { stop_bits = atoi(str); }
	}
	delete [] buf;
}

void io_serial::print_config()
{
	cerr << "Serial Config: device=" << dev_name << ", protocol=0x" << hex << protocol << dec
	     << ", port config=" << baud << "," << data_bits << "," << parity << "," << stop_bits << endl;
}

bool io_serial::open()
{
	zstr _dev_name; // fully qualify the path if not done
	if (!strstr(dev_name, "/dev/"))
	{	_dev_name << "/dev/";
	}
	_dev_name << dev_name;
	cerr << INF_OPEN_SERIAL_DEV << _dev_name << endl;
	int local_fd;
	int oflag = O_RDWR /*| O_NONBLOCK */ | O_NDELAY | O_NOCTTY; // w/ O_NDELAY read returns 0 when no data

	ms_timer Timeout(io_timeout_s);	// start I/O timeout
	for (; (local_fd = ::open(_dev_name, oflag)) == -1; )
	{
		if (errno == EINTR)
		{	if (!Timeout.done()) { continue; }
			error(ERR_OPEN_TIMEOUT, 0);
			DBG_VAL(Timeout.elapsed());
		}
		else if (errno == ENOENT)
		{	// file does not yet exist & we don't create
			error(ERR_OPEN_EXIST_FAIL);
		}
		else if (errno == ENXIO && (oflag & O_WRONLY))
		{	// file (link) may exist but device does not
			error(ERR_OPEN_NO_DEV);
		}
		else
		{	error(ERR_OPEN_FAIL);
		}
		exit(FAIL_EXIT_STATUS);
	}
	fd = local_fd;	// only modify on success
	DBGV_VAL(fd);

	struct termios term;

	if (tcgetattr(fd, &term) < 0)
	{	exit(error(ERR_GET_TERM_ATTRIB));
	}
	// data bits + baud rate + parity + stop bits + local control + recv enabled
	unsigned flag_code = CLOCAL;
	switch (data_bits)
	{	case 5:  flag_code |= CS5; break;
		case 6:  flag_code |= CS6; break;
		case 7:  flag_code |= CS7; break;
		case 8:
		default: flag_code |= CS8; break;
	}
	switch (parity)
	{	case 'E':  flag_code |= PARENB; break;			// even
		case 'O':  flag_code |= PARENB|PARODD; break;	// odd
		case 'N':										// none
		default: break;
	}
	if (stop_bits == 2) flag_code |= CSTOPB;
#if defined (__gnu_linux__)
	if (protocol & PROT_RTSCTS) { flag_code |= CRTSCTS; }
#else
	if (protocol & PROT_RTSCTS) { flag_code |= CRTSCTS | CRTSXOFF; }
#endif
	term.c_cflag = flag_code | CLOCAL | CREAD;
	term.c_oflag = 0;
	// enable input parity check, ignore parity (removes chrs w/ parity errors), ignore break
	term.c_iflag = INPCK | IGNPAR | IGNBRK;
	// XON/XOFF flow control
	if (protocol & PROT_XONXOFF) { term.c_iflag |= IXON | IXOFF; }
	term.c_lflag = 0;
	term.c_cc[VMIN] = 1;	// one character is enough to fill a read
	//term.c_cc[VTIME] = 10;	// timeout in 0.1sec increments
	// set output and input baud rates
	speed_t baud_code = baud_lookup(baud);
	DBGV_VAL(baud_code);
	cfsetospeed(&term, baud_code);
	cfsetispeed(&term, baud_code);
	if (tcsetattr(fd, TCSANOW, &term) < 0)
	{	exit(error(ERR_SET_TERM_ATTRIB));
	}

	// ignore CD line
	int val = 1;
	while (ioctl(fd, TIOCSSOFTCAR, &val) == -1)
	{	if (errno == EINTR) { continue; }
		error(ERR_IOCTL_FAIL);
		return status(ERROR);
	}

	return status(SUCCESS);
}

bool io_serial::close()
{
	DBGV_MSG("io_serial::close");
	if (!is_open())
	{	error(ERR_CLOSE_NOT_OPEN);
		return status(ERROR);
	}
	ms_timer Timeout(io_timeout_s);	// start I/O timeout
	while (::close(fd) == -1)
	{
		if (errno == EINTR)
		{	if (!Timeout.done()) { continue; }
			error(ERR_CLOSE_TIMEOUT, 0);
			DBG_VAL(Timeout.elapsed());
			return status(TIMEOUT);
		}
		else if (errno == ENOLINK)	// remote link lost
		{	error(WRN_CLOSE_REM_LINK_LOST);
			break;
		}
		error(ERR_CLOSE_FAIL);
		return status(ERROR);
	}
	fd = -1;
	return status(SUCCESS);
}

bool io_serial::read()
{
	DBGV_MSG("io_serial::read()");
	*rd_buf = '\0'; // reset buffer
	if (!is_open())
	{	error(ERR_READ_NOT_OPEN);
		return FALSE;
	}

	if (!read_handshake()) { return FALSE; }

	size_t bytes_read = 0;
	bool msg_started = FALSE, Ok = FALSE;
	char term_char = '\0';
	if (protocol & PROT_REOS)
	{	term_char = eos_char;	// read until EOS character
		msg_started = TRUE;
	}
	else if (protocol & PROT_P849)
	{	term_char = ETX;		// read until ETX
		msg_started = FALSE;
	}
	char *pch = rd_buf;
	for (char c; read_char(c);)
	{
		if (term_char != '\0' && c == term_char && msg_started)
		{	Ok = TRUE;
			break;
		}
		if (protocol & PROT_P849)
		{
			if (c == ENQ)
			{	msg_started = FALSE;
				write_char(ACK);
				continue; // don't put in buffer
			}
			else if (c == STX)
			{	msg_started = TRUE;
				continue; // don't put in buffer
			}
			else if (c == ACK || c == NAK)
			{	msg_started = FALSE;
				log.log_stby();
				DBG_MSG("Unexpected ACK/NAK!");
				flush();
				continue; // don't put in buffer
			}
		}
		*pch++ = c; // put char in read buffer
		if (++bytes_read >= MAX_MSG_LEN)
		{	error(ERR_MSG_TOO_LONG);
			flush();
			status(ERROR);
			break;
		}
	}
	*pch = '\0';

	log.log_stby();
	if (bytes_read == 0)
	{	if (Ok)
		{	error(INF_READ_NO_DATA, 0); // no error detected, but no data either
		}
	}
	else
	{	if (protocol & PROT_RCRLF)
		{	// must have bytes_read > 0
			for (size_t n = bytes_read-1; n > 0 && (rd_buf[n] == '\r' || rd_buf[n] == '\n'); --n)
			{	rd_buf[n] = '\0'; // trim off trailing CRLF
			}
		}
	}
	return status(status());
}

bool io_serial::read_handshake()
{
	if (protocol & PROT_P849)
	{
		char c;
		for (int tries = 0; tries < P849_MAX_HNDSHK_TRIES; ++tries)
		{
			// read wait till ENQ
			if (!read_char(c)) { return FALSE; }
			if (c != ENQ) { continue; } // ignore the character and retry the whole sequence
			// send ACK
			return write_char(ACK);
		}
		return status(ERROR);
	}
	return status(SUCCESS);
}

bool io_serial::read_char(char& c)
{
	if (rd_ahead.empty() && !read_some()) { return FALSE; }
	if (rd_ahead.empty()) { return FALSE; }
	rd_ahead >> c;
	log.log_recv(c);
	return TRUE;
}

bool io_serial::read_some()
{
	rd_ahead.erase();
	if (!is_open())
	{	error(ERR_READ_NOT_OPEN);
		return FALSE;
	}

	size_t min_bytes_to_read = 1;
	size_t bytes_read = 0;
	// set up event monitoring & wait for data
	fd_set readfds;
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);

	ms_timer tm(rd_timeout_s);
	DBGV_MSG3("\nWaiting for ", rd_timeout_s, " s\n");

	for (;;)
	{
		if (tm.done() && io_timeout_s > 0)
		{	status(TIMEOUT);
			break;
		}
		// convert (remaining) timeout to timeval struct for select
		double remaining_s = rd_timeout_s - tm.elapsed_s();
		struct timeval	tv = sec_to_timeval(remaining_s);

		// don't care about writefds and exceptfds
		if (select(fd+1, &readfds, NULL, NULL, (rd_timeout_s >= 0.0 ? &tv : NULL)) == -1)
		{	if (errno == EINTR)
			{	if (signal_flag)
				{	status(INTERRUPT);
					break; // quit if a signal comes
				}
				continue;
			}
			error(ERR_SELECT_FAIL);
			break;
		}

		// check if there is data to read or a timeout
		if (FD_ISSET(fd, &readfds))
		{	// something was written into the device
			ssize_t nbytes = _read(rd_ahead.tail(), rd_ahead.capacity() - bytes_read, 0);
			if (nbytes < 0)
			{	if (errno == EAGAIN)
				{	DBG_MSG("EAGAIN after select");
					continue;	// no data (should not normally happen after select)
				}
				status(ERROR);
				break;
			}
			bytes_read += static_cast<size_t>(nbytes);
			rd_ahead.adjust(bytes_read);
			if (bytes_read >= min_bytes_to_read) // quit when we have read enough
			{	status(SUCCESS);
				break;
			}
		} // if FD_ISSET
	} // for (;;)

	return status(status());
}

int io_serial::_read(char* pbuf, size_t bytes_to_read, signed int timeout)
{
	ASSERT(pbuf != NULL);
	ASSERT(bytes_to_read <= MAX_MSG_LEN);
	if (bytes_to_read == 0)
	{	error(INF_READ_REQ_ZERO, 0);
		return 0;
	}

	ms_timer Timeout(timeout);	// start I/O timeout
	ssize_t nbytes;
	for (;;)
	{
		nbytes = ::read(fd, pbuf, bytes_to_read);
		if (nbytes > 0 || timeout <= 0) { break; }
		if (nbytes == 0 || errno == EINTR) // no data or signal?
		{	// retry loop timed out?
			if (Timeout.done())
			{	status(TIMEOUT);
				DBG_VAL(Timeout.elapsed());
				break;
			}
			us_sleep(IO_SLEEP_US);
			continue;
		}
		else if (errno == EAGAIN) // no data for tty w/ O_NONBLOCK
		{	nbytes = 0;
			break;
		}
		error(ERR_READ_FAIL);
		break;
	}
	if (nbytes > 0)
	{	*(pbuf+nbytes) = '\0'; // NUL terminate
	}
	return nbytes;
}

bool io_serial::write(const char* data, size_t length)
{
	DBGV_MSG5("io_serial::write(", data, ", ", length, ")");
	bool ok = write_handshake();
	if (ok && (protocol & PROT_P849))  { ok = write_char(STX); }
	if (ok && length > 0)              { ok = _write(data, length); }
	if (ok && (protocol & PROT_ACRLF)) { ok = _write("\r\n", 2); } // MAGIC!! for CR & LF
	if (ok && (protocol & PROT_AEOS))  { ok = write_char(eos_char); }
	if (ok && (protocol & PROT_P849))  { ok = write_char(ETX); }
	log.log_stby();
	return ok;
}

bool io_serial::write_char(char data)
{
	char buf[sizeof(char)+1];
	buf[0] = data;
	buf[1] = '\0';
	return _write(buf, 1);
}

bool io_serial::write_handshake()
{
	if (protocol & PROT_P849)
	{	// send ENQ
		if (!write_char(ENQ))
		{	return FALSE;
		}
		// wait till ACK
		ms_timer Timeout(hs_timeout_s);	// start handshake timeout
		for (char c = 0;;)
		{	read_char(c);
			if (c == ACK) { break; }
			if (Timeout.done())
			{	error(ERR_HNDSHK_ACK_TIMEOUT, 0);
				DBG_VAL(Timeout.elapsed());
				return status(TIMEOUT);
			}
		}
	}
	return status(SUCCESS);
}

bool io_serial::_write(const char* data, size_t length)
{
	ASSERT(data != NULL);
	DBGV_MSG5("io_serial::_write(\"", data, "\", ", length, ")");
	if (!is_open())
	{	error(ERR_WRITE_NOT_OPEN);
		return status(ERROR);
	}

	if (length == 0)
	{	cerr << INF_WRITE_REQ_ZERO << endl;
		return status(SUCCESS);
	}

	ssize_t ntoput = static_cast<ssize_t>(length);
	ms_timer Timeout(io_timeout_s);	// start I/O timeout
	while (ntoput != 0)
	{
		DBGV_MSG7("write(", fd, ", \"", data, "\", ", ntoput, ")");
		ssize_t nbytes = ::write(fd, data, ntoput);
		if (nbytes < 0)
		{	if ((errno == EINTR || errno == EAGAIN) && !Timeout.done()) { continue; }
			error(ERR_WRITE_FAIL);
			return status(ERROR);
		}
		ntoput -= nbytes;
		// retry loop timed out? (ntoput check allows for last moment completion)
		if (Timeout.done() && ntoput != 0)	// note short circuit eval
		{	error(ERR_WRITE_TIMEOUT, 0);
			DBG_VAL(Timeout.elapsed());
			return status(TIMEOUT);
		}
	}
	log.log_send(data);
	DBGV_MSG("write complete");
	return status(SUCCESS);
}

// Flushes the device's buffers. The name arg is for logging only.
bool io_serial::flush()
{
	log.log_text("flush");
	*rd_buf = '\0';
	rd_ahead.reset();
	ms_timer Timeout(io_timeout_s);	// start I/O timeout
	while (tcflush(fd, TCIOFLUSH) == -1)
	{
		if (errno == EINTR)
		{	if (!Timeout.done()) { continue; }
			error(ERR_FLUSH_TIMEOUT, 0);
			DBG_VAL(Timeout.elapsed());
		}
		else
		{	error(ERR_FLUSH_FAIL);
		}
		return FALSE;
	}
	return TRUE;
}

bool io_serial::special_response(const char* /*str*/)
{
	DBG_MSG("Serial: special command");
	UNIMPLEMENTED();
	return FALSE;
}

void io_serial::print_status()
{
	if (status() == ERROR) { perror(__FILE__); }
}

int io_serial::error(const char* context, int code)
{
	log.log_stby();
	if (status() == SUCCESS || status() == BUSY) { status(ERROR); }
	cerr << MSG_ERROR_INTRO;
	if (code > 0) { perror(context); }
	else { cerr << context << endl; }
	return FAIL_EXIT_STATUS;
}

speed_t	io_serial::baud_lookup(signed int baud_rate)
{
	for (unsigned i = 0; baud_tbl[i].baud >= 0; ++i)
	{	if (baud_tbl[i].baud == baud_rate) { return baud_tbl[i].code; }
	}
	DBG_MSG3("Baud lookup of ", baud_rate, " failed: returning default");
	return B9600;
}

void io_serial::dump(ostream& ost, int indent)
{
	DUMP_BEGIN(ost, indent, "io_serial");
	DUMP(fd);
	DUMP(rd_ahead);
	DUMP(protocol);
	DUMP(baud);
	DUMP(data_bits);
	DUMP(parity);
	DUMP(stop_bits);
	DUMP(io_timeout_s);
	DUMP(hs_timeout_s);
	DUMP(rd_timeout_s);
	DUMP_BASE(io_port);
	DUMP_END();
}




/////////////////////////////////////////////////////////////////////////////////
//									status_report
/////////////////////////////////////////////////////////////////////////////////

// looks up a string in table that matches the specified code
const char*	status_report::error_text(int code, text_lookup_entry* tbl)
{
	for (unsigned i = 0; tbl[i].code != END_TBL; ++i)
	{	if (tbl[i].code == code) { return tbl[i].text; }
	}
	return tbl[END_TBL].text;
}

// builds a string of status text based on status bits set in code
const char*	status_report::status_text(int code, text_lookup_entry* tbl)
{
	*status_buf = '\0';
	for (size_t i = 0, space = STATUS_BUF_SIZE-1; space > 0 && tbl[i].code != END_TBL; ++i)
	{	if (tbl[i].code & code)
		{	size_t nchrs = strlen(tbl[i].text);
			if (++nchrs <= space)
			{	strcat(status_buf, tbl[i].text);	// append the status text
				strcat(status_buf, " ");
				space -= nchrs;
			}
		}
	}
	return status_buf;
}


