/*****************************************************************************************

Copyright (C) LTX Corp. 2001-2005 ALL RIGHTS RESERVED

Module : gen_io_util.hxx
Purpose: General I/O utilities and definitions.

Multi-Thread:
	Mutex control is provided. See classes for further notes on MT usage.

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
	2005.01.06 - Michael Holman
		-Convert to new C++ standard headers.
		-Move redirect functions to redirect_streams.hxx.
		-Add std qualifier (better than 'using' in case old C++ std headers are included).
		-Make io_log::dump() const.
		-Remove automatic redirection of cout and cerr in io_log::log_file(const char*)
		 since it may not always be desireable.
	2005.08.29 - Michael Holman
		-Removed include of redirect_stream.hxx since it is not required after changes of
		 2005.01.06.
	2006.06.13 - Michael Holman
		-Removed GPIB-specific items/comments.
*****************************************************************************************/


#ifndef GEN_IO_UTIL_HXX
#define GEN_IO_UTIL_HXX

#include "zstr.hxx"
#if	defined(_REENTRANT)
#	include <pthread.h>
#endif
#ifndef STD_STREAMS_INCLUDED
#	include <iostream>
#	include <fstream>
	using std::cerr;
	using std::cout;
	using std::ostream;
	using std::ofstream;
#endif
#include <cstdarg>	// for va_list
using std::va_list;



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
const char	FS	= '\x1C'; // ^\ (ctrl-backslash)
const char	GS	= '\x1D'; // ^]
const char	RS	= '\x1E'; // ^^
const char	US	= '\x1F'; // ^_
const char	DEL	= '\x7F'; // ^del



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
*	Sets a logging file. If the file name parameter is 0 (NULL) then the log
*	stream is set to cerr (stderr).
*
*	--- log_stream(const char* file_name) ---
*	Set log stream by name (cerr, cout, clog, stderr, stdout, stdlog). If not
*	one of these then the string is interpreted as a file name.
*
*	--- log_stream(ostream& ostrm) ---
*	Sets the log stream directly (closes currently open stream)
*****************************************************************************/
class io_log
{
public:
	enum { NO_ADDRESS = 9999, QUOTE_BUF_SIZE = 2 };
					io_log();
	virtual			~io_log();
	// configuration functions
	void	 		log_enable(bool yn)       			{ enabled = yn; }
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
	void			log_do_quote(bool yn = true)     	{ quote = yn ? quote_buf : ""; }
	void			log_no_quote()                  	{ log_do_quote(false); }
	bool			log_is_quote()                  	{ return (bool)(log_quote() != '\0'); }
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
	bool 			log_send(char chr, bool ok)      	{ if (enabled) { _log_send((ok ? ChrToStr(chr) : ""), 0, 0); } return ok; }
	bool 			log_recv(char chr, bool ok)      	{ if (enabled) { _log_recv((ok ? ChrToStr(chr) : ""), 0, 0); } return ok; }
	//		log all characters of a NUL terminated string
	void 			log_send(const char* s)             { if (enabled) { _log_send(s, 0, 0); } }
	void 			log_recv(const char* s)             { if (enabled) { _log_recv(s, 0, 0); } }
	//		log all characters of a NUL terminated string on success (pass through flag)
	bool 			log_send(const char* s, bool ok) 	{ if (enabled) { _log_send((ok ? s : ""), 0, 0); } return ok; }
	bool 			log_recv(const char* s, bool ok) 	{ if (enabled) { _log_recv((ok ? s : ""), 0, 0); } return ok; }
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

	virtual void	dump(ostream& ost = cerr, int indent = 0) const;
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
	bool 			enabled;
	bool 			quoted;
	ostream 		*plout; 	// pointer to the logging stream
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

	pthread_mutex_t access_lock;
}; // io_log

inline ostream& operator<<(ostream& ost, const io_log& obj)
{	return ost << "io_log: " << (obj.log_is_enabled() ? "enabled" : "disabled");
}


#endif // GEN_IO_UTIL_HXX
