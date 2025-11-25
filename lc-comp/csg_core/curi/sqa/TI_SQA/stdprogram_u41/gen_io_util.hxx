 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : gen_io_util.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:33
        PREVIOUS DELTA  : 05/04/06 12:28:11
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.gen_io_util.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  gen_io_util.hxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     02/26/04    First release of gen_io_util at TI   ***/
/***  dvo   1.2     05/04/06    Linux compile updates                ***/
/***                                                                 ***/
/***********************************************************************/

/*****************************************************************************************

  Copyright (C) LTX Corp. 2001-2003 ALL RIGHTS RESERVED

  Module : gen_io_util.hxx
  Purpose: General I/O utilities and definitions.

  History:
	2001.05.04 - Michael Holman
		-Original: Moved from io_util.
	2001.06.06 - Michael Holman
		-Removed ChrToStr & ctl_str to zstr.
	2001.11.20 - Michael Holman
		-Added redirect stdio functions
	2002.01.25 - Michael Holman
		-Added io_log::log_stream (same functionality as lout(ostream&).
	2003.11.03 - Michael Holman
		-Added io_log::log_file, io_log::log_stream(const char*).
		-Added mutex locks for io_log stream changing routines.
		-Updated to bool/true/false from old style.
*****************************************************************************************
General Information:
-------------------

GPIB:
----
IEEE-488.2 Mandatory common commands and queries:
	*IDN?	   System Data  		   Identification query
	*RST	   Internal Operations     Reset
	*TST?	   Internal Operations     Self-test query
	*OPC	   Synchronization  	   Operation complete
	*OPC?	   Synchronization  	   Opearation complete query
	*WAI	   Synchronization  	   Wait to complete
	*CLS	   Status and Event 	   Clear status
	*ESE	   Status and Event 	   Event status enable
	*ESE?	   Status and Event 	   Event status enable query
	*ESR?	   Status and Event 	   Event status register query
	*SRE	   Status and Event 	   Service request enable
	*SRE?	   Status and Event 	   Service request enable query
	*STB?	   Status and Event 	   Read status byte query

IEEE-488.2 ESR (Event Status Register) bit definitions:
These can be masked by ESE (Event Status Enable register)
 	 0 (0x01) - Operation Complete
 	 1 (0x02) - Request Control
 	 2 (0x03) - Query Error
 	 3 (0x04) - Device Dependent Error
 	 4 (0x10) - Execution Error
 	 5 (0x20) - Command Error
 	 6 (0x40) - User request
 	 7 (0x80) - Power On

SRQ Bit definitions:
 	 0 (0x01) - Device defined.
 	 1 (0x02) - Device defined.
 	 2 (0x04) - Device defined.
 	 3 (0x08) - Device defined.
 	 4 (0x10) - MAV - Message Available (true if data is in the queue)
 	 5 (0x20) - ESR summary - Set when any (ESR & ESE) bit set. Reset by *ESR? or *CLS
 	 6 (0x40) - RSV (SRQ) - Service request
 	 7 (0x80) - unused
*****************************************************************************************/


#ifndef _GEN_IO_UTIL_HXX_ 
#define _GEN_IO_UTIL_HXX_ 

#include "std_globs.hxx"
#include "debug_goodies.hxx"
#include "zstr.hxx"
#if	defined(_REENTRANT)
#	include <pthread.h>
#endif


// ASCII control codes
const char	NUL	= '\x00'; // ^@ \0
const char	SOH	= '\x01'; // ^A
const char	STX	= '\x02'; // ^B
const char	ETX	= '\x03'; // ^C
const char	EOT	= '\x04'; // ^D
const char	ENQ	= '\x05'; // ^E
const char	ACK	= '\x06'; // ^F
const char	BEL	= '\x07'; // ^G \a
const char	BS	= '\x08'; // ^H \b
const char	HT	= '\x09'; // ^I \t
const char	LF	= '\x0A'; // ^J \n
const char	VT	= '\x0B'; // ^K \v
const char	FF	= '\x0C'; // ^L \f
//const char	CR	= '\x0D'; // ^M \r
const char	SO	= '\x0E'; // ^N
const char	SI	= '\x0F'; // ^O
const char	DLE	= '\x10'; // ^P
const char	DC1	= '\x11'; // ^Q
const char	DC2	= '\x12'; // ^R
const char	DC3	= '\x13'; // ^S
const char	DC4	= '\x14'; // ^T
const char	NAK	= '\x15'; // ^U
const char	SYN	= '\x16'; // ^V
const char	ETB	= '\x17'; // ^W
const char	CAN	= '\x18'; // ^X
const char	EM	= '\x19'; // ^Y
const char	SUB	= '\x1A'; // ^Z
const char	ESC	= '\x1B'; // ^[ \e
const char	FS	= '\x1C'; // ^\ 
const char	GS	= '\x1D'; // ^]
const char	RS	= '\x1E'; // ^^
const char	US	= '\x1F'; // ^_
const char	DEL	= '\x7F'; // ^del



// GPIB SRQ byte bit definitions
enum
{
	GPIB_USER1_BIT			= 0x01, // Device defined
	GPIB_USER2_BIT			= 0x02, // Device defined
	GPIB_USER3_BIT			= 0x04, // Device defined
	GPIB_USER4_BIT			= 0x08, // Device defined
	GPIB_MAV_BIT			= 0x10, // Message Available (true if data is in the queue)
	GPIB_ESR_BIT			= 0x20, // ESR summary. If set, an ESR bit is set (see below).
	GPIB_RSV_BIT			= 0x40, // Request service (official name)
	GPIB_SRQ_BIT			= 0x40, // Request service (common name)
	GPIB_RESERVED_BIT		= 0x80	// unused
};

// IEEE-488.2 ESR (Event Status Register) bit definitions:
// These can be masked by ESE (Event Status Enable register)
enum
{
 	 GPIB_ESR_OP_COMPLETE	= 0x01, // Operation Complete
 	 GPIB_ESR_REQ_CTRL		= 0x02,	// Request Control
 	 GPIB_ESR_QRY_ERR		= 0x03,	// Query Error
 	 GPIB_ESR_DEV_ERR		= 0x04,	// Device Dependent Error
 	 GPIB_ESR_EXE_ERR		= 0x10,	// Execution Error
 	 GPIB_ESR_CMD_ERR		= 0x20,	// Command Error
 	 GPIB_ESR_USR_REQ		= 0x40,	// User request
 	 GPIB_ESR_PWR_ON		= 0x80	// Power On
};



// defaults for io_log class
const char	DFLT_IO_LOG_PREFIX[]		= "io_log:";
const char	DFLT_IO_LOG_SEND_INTRO[]	= " <- ";
const char	DFLT_IO_LOG_RECV_INTRO[]	= " -> ";


/*****************************************************************************
* *** io_log ***
*
*	Provides I/O logging capability so that all I/O data can be seen on a
*	stream. Functions names start with log_ so that the class can be inherited
*	w/o name confusion.
*	Note: Some log functions will log the NUL character (i.e. support non-NUL
*	terminated strings).
*
*	Stream changing routines are mutex locked for multi-threading.
*
*	--- log_file ---
*	Sets a logging file and redirects stdout & stderr to the file. If the file
*	name parameter is 0 (NULL) then the log stream is set to cerr (stderr).
*
*	--- log_stream(const char* file_name) ---
*	Set log stream by name (cerr, cout, clog, stderr, stdout, stdlog). If not
*	one of these then the string is interpreted as a file name.
*****************************************************************************/
class io_log
{
public:
	enum { NO_ADDRESS = 9999, QUOTE_BUF_SIZE = 2 };
					io_log();
	virtual			~io_log();
	// configuration functions
	void	 		log_enable(bool yn)       		{ enabled = yn; }
	bool	 		log_is_enabled() const              { return enabled; }
	void			log_prefix(const char* s)	        { prefix = s; }	// sets the prefix for log messages
	zstr&			log_prefix()                  		{ return prefix; }
	//		sets the address prefix for log messages
	void			log_address(int addr)
					{	if (addr != address) { _log_stby(); } // finish up logging prev addr
						address = addr;
					}
	int				log_address()                  		{ return address; }
	//		the caller must maintain the strings for send/recv intro. this class only keeps a pointer
	void			log_send_intro(const char* s)       { send_intro = s; }
	const char*		log_send_intro() const             	{ return send_intro; }
	void			log_recv_intro(const char* s)       { recv_intro = s; }
	const char*		log_recv_intro() const             	{ return recv_intro; }
	void			log_quote(char c)                   { *quote_buf = c; }
	char			log_quote() const              		{ return *quote; }
	void			log_do_quote(bool yn = true)     { quote = yn ? quote_buf : ""; }
	void			log_no_quote()                  	{ log_do_quote(false); }
	bool			log_is_quote()                  	{ return (bool)(log_quote() != '\0'); }
	void			log_stream(ostream& ostrm); // sets the log stream directly (closes open file stream)
	void			lout(ostream& ostrm)                { log_stream(ostrm); } // sets the log stream
	ostream&		log_stream(const char* file_name);	// specify log stream/file by name
	ostream&		log_file(const char* file_name);	// specify log file by name
	// raw logging functions (not controlled by enable)
	ostream&		lout()                              { return *plout; }
	ostream&		lout_prefix()                       { _log_stby(); lout() << log_prefix(); return *plout; }
	// logging functions
	// these inlines avoid function call overhead when logging is off
	//		finish up any in-process send/recv log (i.e. close quotes) and start new mode
	//		log_send and log_recv print the prefix
	ostream&		log_stby()                          { if (enabled) { _log_stby(); } return lout(); }
	ostream&		log_stby_no_endl()                  { if (enabled) { _log_stby(false); } return lout(); }
	void			log_send()                          { if (enabled) { _log_send(); } }
	void			log_recv()                          { if (enabled) { _log_recv(); } }
	//		log a single char
	void 			log_send(char chr)                  { if (enabled) { _log_send(ChrToStr(chr), 0, 0); } }
	void 			log_recv(char chr)                  { if (enabled) { _log_recv(ChrToStr(chr), 0, 0); } }
	//		log a char if success (pass through flag)
	bool 			log_send(char chr, bool ok)      { if (enabled) { _log_send((ok ? ChrToStr(chr) : ""), 0, 0); } return ok; }
	bool 			log_recv(char chr, bool ok)      { if (enabled) { _log_recv((ok ? ChrToStr(chr) : ""), 0, 0); } return ok; }
	//		log all characters of a NUL terminated string
	void 			log_send(const char* s)             { if (enabled) { _log_send(s, 0, 0); } }
	void 			log_recv(const char* s)             { if (enabled) { _log_recv(s, 0, 0); } }
	//		log all characters of a NUL terminated string on success (pass through flag)
	bool 			log_send(const char* s, bool ok) { if (enabled) { _log_send((ok ? s : ""), 0, 0); } return ok; }
	bool 			log_recv(const char* s, bool ok) { if (enabled) { _log_recv((ok ? s : ""), 0, 0); } return ok; }
	//		log len characters out of a NUL terminated string
	void 			log_send(const char* s, size_t len) { if (enabled) { _log_send(s, len, 0); } }
	void 			log_recv(const char* s, size_t len) { if (enabled) { _log_recv(s, len, 0); } }
	//		log len characters out of a maxlen length buffer (will log NUL characters)
	void 			log_send(const char* s, size_t len, size_t maxlen)  { if (enabled) { _log_send(s, len, maxlen); } }
	void 			log_recv(const char* s, size_t len, size_t maxlen)  { if (enabled) { _log_recv(s, len, maxlen); } }
	//		finish up any in-process send/recv log & log the text as is
	void			log_text(const char* s)             { if (enabled) { _log_text(s); } }
	//		log a single hex int
	void 			log_send_hex(int i, const char* hex_prefix = "0x");
	void 			log_recv_hex(int i, const char* hex_prefix = "0x");
	//		log a special additional prefix
	void 			log_send(int i)                     { if (enabled) { _log_send(); lout() << ":" << i; } }
	void 			log_recv(int i)                     { if (enabled) { _log_recv(); lout() << ":" << i; } }

	virtual void	dump(ostream& ost = cerr, int indent = 0);
	void			lock()
	{
#if	defined(_REENTRANT)
		pthread_mutex_lock(&access_lock);
#endif
	}
	void			unlock()
	{
#if	defined(_REENTRANT)
		pthread_mutex_unlock(&access_lock);
#endif
	}

private:
	// logging vars
	enum			ModeEnum { LOGMODE_STBY, LOGMODE_SEND, LOGMODE_RECV };
	ModeEnum 		mode;
	bool 		enabled;
	bool 		quoted;
	ostream			*plout; 	// pointer to the logging stream
	ofstream		*pflout;	// pointer to the logging file (if not stderr etc.)
	zstr			prefix;
	const char 		*send_intro, *recv_intro;
	const char		*quote;
	char			quote_buf[QUOTE_BUF_SIZE];
	int 			address;

	const char*		log_open_quotes()	{ quoted = log_is_quote(); return quote; }
	const char*		log_close_quotes()	{ if (quoted) { quoted = false; return quote; } else { return ""; } }
	// these actually do the logging
	void 			_log_stby(bool do_endl = true);
	void 			_log_send();
	void 			_log_recv();
	void 			_log_send(const char* s, size_t len, size_t maxlen);
	void 			_log_recv(const char* s, size_t len, size_t maxlen);
	void			_log_text(const char* s);
	void			log_ctlstr(const char* s, size_t len, size_t maxlen);
#if	defined(_REENTRANT)
	pthread_mutex_t access_lock;
#endif
}; // io_log

inline ostream& operator<<(ostream& ost, const io_log& obj)
{	return ost << "io_log: " << (obj.log_is_enabled() ? "enabled" : "disabled");
}



// Functions to provide redirection of stdin, stdout, stderr to files.
bool redirect_stream(int fd_file, int fd_from);
bool redirect_stdin(int fd);
bool redirect_stdout(int fd);
bool redirect_stderr(int fd);
bool redirect_stdin(const char* path);
bool redirect_stdout(const char* path);
bool redirect_stderr(const char* path);
inline bool redirect_cin(const char* path) 	{ return redirect_stdin(path); }
inline bool redirect_cout(const char* path) { return redirect_stdout(path); }
inline bool redirect_cerr(const char* path) { return redirect_stderr(path); }
void restore_std_streams(); // restores stderr, stdout, stdin after redirection

#endif // _GEN_IO_UTIL_HXX_
