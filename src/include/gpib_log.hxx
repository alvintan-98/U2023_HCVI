/*****************************************************************************************

  Copyright (C) LTX Corp. 2001-2007 ALL RIGHTS RESERVED

  Module : gpib_log.hxx
  Purpose: Minimal implementation of logging and simulation for GPIB.
  	Use io_util(_gpib).hxx/cxx for complete capabilities including error simulation.
	Do not use BOTH this and io_util(_gpib).hxx. They both define a eVt_gpib_log class.
	This version of eVt_gpib_log looks like the other (minus many functions for simulation)
	but is implemented as all inline functions to eliminate the need for a separate .cxx
	file. The intention is to use this header file and class to supplement existing EIMs
	without modifications to the .tmk or Makefile or inclusion of other compilation units.

	For simulation, define the macro DEBUG_TEST_SIM before including this file. See other
	notes and comments below.

  History:
	2001.03.14 - Michael Holman
		-Original (based on io_util.hxx version 2000.08.14 from lib 1.03)
	2001.04.03 - Michael Holman
		-Added single_serial_poll functions.
	2001.04.07 - Michael Holman
		-Fixed constructor so that it calls eVt_gpib constructor w/ number instead of
		 eV_gpib_ph_bus.
		-eVt_gpib_sim: Added realistic simulation of srq_enable & srq_reinterrupt.
		 Added the sim_eim_irq function which call the ExtIntfInput function via the
		 user interrupts just like EIM_Proc actually does (does not seem to respond to
		 signal in simulation).
	2001.04.09 - Michael Holman
		-Added dummy aliases etc. to avoid unused variable warnings.
	2005.11.07 - Michael Holman
		-Fixed bug where _head was not being set if DEBUG_TEST_SIM was not defined.
		-Added internal ofstream support: is_file_log() and lout(const char*).
	2006.06.12 - Michael Holman
		-Added time stamps.
	2006.08.16 - Michael Holman
		-Updated time stamps.
	2007.05.03 - Michael Holman
		-Updated includes; removed check_lines function.
	2007.08.02 - Michael Holman
		-Added time_stamp_us.
	2007.10.04 - Michael Holman
		-Added func_logger class and LOGFUNC macros.
		-Added new eVt_gpib_log constructor to specify logging mode and file.
		-Make log file stream unbuffered.
	2007.11.19 - Michael Holman
		-Added lout_time().
	2007.11.28 - Michael Holman
		-Made timeout and error (if there is an error) perform logging.
	2008.02.01 - Michael Holman
		-Make constants static.
	2008.02.14 - Michael Holman
		-Gate LOGFUNC with IO_OBJ->log_enable or LOGFUNC_ENABLE.
		-Add log_msg and log_str to eVt_gpib_log
	2008.05.20 - Michael Holman
		-Have log_recv convert control chars to string.
******************************************************************************************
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


#ifndef GPIB_LOG_HXX 
#define GPIB_LOG_HXX 

#include <gpib.hxx>
#if !defined (EV_IOSTREAMS_HXX)
#include <iostream>	    // for ostream
#include <fstream>	    // for ofstream
using std::ostream;
using std::ofstream;
using std::cerr;
#endif // EV_IOSTREAMS_HXX
#include <time.h>       // localtime_r etc.
#if defined (__linux)
#include <sys/time.h>   // gettimeofday
#endif
#if defined (DEBUG_TEST_SIM)
#include <sys/types.h>  // for SIG defs (used by kill)
#include <signal.h>     // for kill
#include <unistd.h>     // for getpid
#endif



static const char* DEFAULT_IO_LOG_FILE_NAME = "/opt/ltx/site/ext_io.log";


/*****************************************************************************
* *** time_stamp ***
*
*  DESCRIPTION:
*	Writes a timestamped file string to the supplied buffer. Uses strftime
*	format string. No newline is printed unless it is incorporated into the
*	format string. Returns a pointer to the supplied buffer
*****************************************************************************/
inline const char* time_stamp(char* buf, size_t buf_len, const char* format = "%Y-%m-%d %T - ")
{
	time_t tt = time(0);
    tm t;
	struct tm* ptm = localtime_r(&tt, &t);
	strftime(buf, buf_len, format, ptm);
	return buf;
}


static const size_t DATETIME_BUF_SIZE = 256;

/*****************************************************************************
* *** time_stamp ***
*
*  DESCRIPTION:
*	Prints a timestamp string to the supplied ostream. Uses strftime format
*	string. No newline is printed unless it is incorporated into the format
*	string. Returns the ostream reference argument.
*****************************************************************************/
inline ostream& time_stamp(ostream& os, const char* format = "%Y-%m-%d %T - ")
{
	char date_time[DATETIME_BUF_SIZE];
	return os << time_stamp(date_time, DATETIME_BUF_SIZE, format);
}



/*****************************************************************************
* *** time_stamp_us ***
*
*  DESCRIPTION:
*	Prints a timestamp string with microseconds to the supplied ostream.
*	No newline is printed unless it is incorporated into the format string.
*	Returns the ostream reference argument.
*****************************************************************************/
inline ostream& time_stamp_us(ostream& os)
{
	struct timeval tv_now;
	gettimeofday(&tv_now, 0);
    tm t;
	struct tm* ptm = localtime_r(&tv_now.tv_sec, &t); // implicit_cast (both are long)
	char date_time[DATETIME_BUF_SIZE];
	//time_t tt = time(0);
	strftime(date_time, DATETIME_BUF_SIZE-1, "%Y-%m-%d %T.", ptm);
    char prev_fill = os.fill();
	return os << date_time << setfill('0') << setw(6) << tv_now.tv_usec << setfill(prev_fill) << " - "; // print w/ usec
}



/*****************************************************************************
* *** char_to_mnemonic_str ***
*
*  DESCRIPTION:
*	Returns a string representation of the char input.
*	Multi-thread safe.
*****************************************************************************/
inline const char* char_to_mnemonic_str(char chr)
{
	static const char *AsciiCode[] =
	{
		"<NUL>","<SOH>","<STX>","<ETX>","<EOT>","<ENQ>","<ACK>","<BEL>",
		"<BS>", "<HT>", "<LF>", "<VT>", "<FF>", "<CR>", "<SO>", "<SI>",
		"<DLE>","<DC1>","<DC2>","<DC3>","<DC4>","<NAK>","<SYN>","<ETB>",
		"<CAN>","<EM>", "<SUB>","<ESC>","<FS>", "<GS>", "<RS>", "<US>",

		" ","!","\"","#","$","%","&","'","(",")","*","+",",","-",".","/",
		"0","1","2","3","4","5","6","7","8","9",":",";","<","=",">","?",
		"@","A","B","C","D","E","F","G","H","I","J","K","L","M","N","O",
		"P","Q","R","S","T","U","V","W","X","Y","Z","[","\\","]","^","_",
		"`","a","b","c","d","e","f","g","h","i","j","k","l","m","n","o",
		"p","q","r","s","t","u","v","w","x","y","z","{","|","}","~","<DEL>",

		"<x80>","<x81>","<x82>","<x83>","<x84>","<x85>","<x86>","<x87>",
		"<x88>","<x89>","<x8A>","<x8B>","<x8C>","<x8D>","<x8E>","<x8F>",
		"<x90>","<x91>","<x92>","<x93>","<x94>","<x95>","<x96>","<x97>",
		"<x98>","<x99>","<x9A>","<x9B>","<x9C>","<x9D>","<x9E>","<x9F>",
		"<xA0>","<xA1>","<xA2>","<xA3>","<xA4>","<xA5>","<xA6>","<xA7>",
		"<xA8>","<xA9>","<xAA>","<xAB>","<xAC>","<xAD>","<xAE>","<xAF>",
		"<xB0>","<xB1>","<xB2>","<xB3>","<xB4>","<xB5>","<xB6>","<xB7>",
		"<xB8>","<xB9>","<xBA>","<xBB>","<xBC>","<xBD>","<xBE>","<xBF>",
		"<xC0>","<xC1>","<xC2>","<xC3>","<xC4>","<xC5>","<xC6>","<xC7>",
		"<xC8>","<xC9>","<xCA>","<xCB>","<xCC>","<xCD>","<xCE>","<xCF>",
		"<xD0>","<xD1>","<xD2>","<xD3>","<xD4>","<xD5>","<xD6>","<xD7>",
		"<xD8>","<xD9>","<xDA>","<xDB>","<xDC>","<xDD>","<xDE>","<xDF>",
		"<xE0>","<xE1>","<xE2>","<xE3>","<xE4>","<xE5>","<xE6>","<xE7>",
		"<xE8>","<xE9>","<xEA>","<xEB>","<xEC>","<xED>","<xEE>","<xEF>",
		"<xF0>","<xF1>","<xF2>","<xF3>","<xF4>","<xF5>","<xF6>","<xF7>",
		"<xF8>","<xF9>","<xFA>","<xFB>","<xFC>","<xFD>","<xFE>","<EOF>"
	};
	return AsciiCode[chr];
}


// class to log time-stamped function name on entry and on exit
// use via LOGFUNC macro for GPIB class logging stream
class func_logger
{
    public:
    func_logger(ostream& os, const char* func, bool enable = false) : enable_(enable)
    {
        if (!enable_) { return; }
        time_stamp_us(os) << func << " - enter\n";
        os_= &os;
        func_ = func;
    }
    ~func_logger()
    {
        if (!enable_) { return; }
        time_stamp_us(*os_) << func_ << " - exit\n";
    }
    bool log_enable(bool enable) { return enable_ = enable; }
    bool log_enable() const      { return enable_; }
    private:
    ostream* os_;
    const char* func_;
    bool enable_;
};


// define IO_OBJ before including this file if the GPIB object is called other than gpib_port
#ifndef IO_OBJ
#	define IO_OBJ gpib_port
#endif

//DBG_SIM executes statement within () when DEBUG_TEST_SIM is defined; NDBG_SIM is opposite
#ifdef DEBUG_TEST_SIM
#	ifndef DBG_SIM
#		define DBG_SIM(tokens)		tokens
#	endif
#	ifndef NDBG_SIM
#		define NDBG_SIM(tokens)
#	endif
	// generalized macro names (identical in function to below)
#	define SIM_RECV_STR(s)		IO_OBJ->sim_set_recv_str((s))
#	define SIM_RECV_CHR(c)		IO_OBJ->sim_set_recv_chr((char)(c))
#	define SIM_EIM_INPUT(c)		IO_OBJ->sim_eim_input(program, (char)(c))
//#	define SIM_EIM_INPUT(c)		IO_OBJ->sim_eim_input((char)(c))
	// GPIB specific names (identical in function to above)
#	define SIM_GPIB_RECV(s)		IO_OBJ->sim_set_listen((s))
#	define SIM_GPIB_POLL(c)		IO_OBJ->sim_set_poll((c))
#	define SIM_GPIB_INPUT(c)	IO_OBJ->sim_eim_input(program, (char)(c))
//#	define SIM_GPIB_INPUT(c)	IO_OBJ->sim_eim_input((char)(c))
#else
#	ifndef DBG_SIM
#		define DBG_SIM(tokens)
#	endif
#	ifndef NDBG_SIM
#		define NDBG_SIM(tokens)		tokens
#	endif
#	define SIM_RECV_STR(s)
#	define SIM_RECV_CHR(c)
#	define SIM_EIM_INPUT(c)
#	define SIM_GPIB_POLL(c)
#	define SIM_GPIB_INPUT(c)
#endif	// DEBUG_TEST_SIM


#if !defined (LOGFUNC)
#   if defined (DEBUG) || defined (LOG_FUNCTIONS)
#		if !defined (LOGFUNC_ENABLE)
#			if defined (DEBUG)
#				define LOGFUNC_ENABLE true
#   		else
#				define LOGFUNC_ENABLE false
#   		endif
#   	endif
#       define LOGFUNC(name) func_logger __func_logger__((IO_OBJ ? IO_OBJ->lout() : cerr), (name), (IO_OBJ ? IO_OBJ->log_enable() : LOGFUNC_ENABLE))
#   else
#       define LOGFUNC(name)
#   endif
#endif


#define GPIB_SRQ_BIT			0x40


// debugging
#ifndef	CDBG_INTRO
#	define CDBG_INTRO		cerr << __FILE__ << ":" << __LINE__ << " - "
#endif
#ifdef	DEBUG
//	DBG executes statement within () when DEBUG is defined; NDBG is opposite
#	ifndef DBG
#		define DBG(tokens)			tokens
#	endif
#	ifndef NDBG
#		define NDBG(tokens)
#	endif
#	ifndef DBG_OUT
#		define DBG_OUT(tokens)		CDBG_INTRO << tokens
#	endif
#else
#	ifndef DBG
#		define DBG(tokens)
#	endif
#	ifndef NDBG
#		define NDBG(tokens)			tokens
#	endif
#	ifndef DBG_OUT
#		define DBG_OUT(tokens)
#	endif
#endif



/*****************************************************************************
* *** eVt_gpib_log ***
*
*	This class is a useful cover for the eVt_gpib class providing logging
*	capability so that all I/O data can be seen on a stream. Also, there
*	are simulation capbilities for module testing. These allow the desired
*	listen and poll data to be set. This makes the testing code an addition
*	to the production code which is a good design practice.
*	Use the lout() functions to set/get the I/O log stream (by default it
*	writes to cerr).
*
*	To use the simulation facility use the SIM_... macros. Define the macro
*	IO_OBJ as the name of your GPIB object before including this file.
*	If undefined, IO_OBJ will be set to gpib_port.
*
*	Place the SIM_... macro right before the production code's listen or
*	serial_poll. The listen or poll will return the data just set by the
*	simulation function. This allows the testing of message building and
*	parsing code without being on a tester or having a handler.
*
*	This class has basic error simulation using sim_set_error(boolean).
*	If set to TRUE, subsequent calls to error(..) will return TRUE until
*	the error is cleared (via te error() function with clear=TRUE).
*
*	Note that sim_eim_input only supports EIM callbacks. Also, it calls the
*	ExtIntfInput function right away regardless of the srq_enable setting.
*****************************************************************************/
class eVt_gpib_log
#ifndef DEBUG_TEST_SIM
	: public eVt_gpib
#endif
{
#ifdef  LOG_FUNC
#	undef  LOG_FUNC
#endif
#ifdef  LOG_FUNCA
#	undef  LOG_FUNCA
#endif
#ifdef  LOG_FUNC1
#	undef  LOG_FUNC1
#endif
#ifdef  LOG_FUNC3
#	undef  LOG_FUNC3
#endif
#define LOG_FUNC(nm)			if (log_enable()) time_stamp_us(lout()) << "GPIB:" << _head << ":" << (nm) << "()\n"
#define LOG_FUNCA(nm)			if (log_enable()) time_stamp_us(lout()) << "GPIB:" << _head << ":" << address() << ":" << (nm) << "()\n"
#define LOG_FUNC1(nm,a)			if (log_enable()) time_stamp_us(lout()) << "GPIB:" << _head << ":" << (nm) << "(" << (a) << ")\n"
#define LOG_FUNC3(nm,a,b,c) 	if (log_enable()) time_stamp_us(lout()) << "GPIB:" << _head << ":" << (nm) << "(" << (a) << ", " << (b) << ", " << (c) << ")\n"
public:
	eVt_gpib_log(int number = eV_gpib_ph_bus, int addr = 1, int head = 1, void *method = NULL, boolean log_on = FALSE, const char* file = "", const char* comment = 0)
#ifndef DEBUG_TEST_SIM
	: eVt_gpib(number, addr, head, method), do_log(log_on), _head(head)
#endif
	{
		lout(file);
		if (do_log) { time_stamp_us(lout() << "\n") << "eVt_gpib_log constructed " << (comment ? comment : "") << "\n"; }
#ifdef DEBUG_TEST_SIM
		sim_init(number, addr, head, method);
#endif
	}
	~eVt_gpib_log()
	{
		if (do_log) { time_stamp_us(lout()) << "eVt_gpib_log destructed\n"; }
        plout = &cerr; // in case destroved object's lout() is used (has happened)
	}
	
	enum { DUMMY_FD = 999 };

	// Override base class functions to provide logging
	// Note: these functions are not virtual in the base class.
	void		get_data(char* data, int& data_len, int max_data_len = 0, int eoi_end = FALSE)
				{
					DBG_SIM( sim_listen(data, data_len, max_data_len, eoi_end) );
					NDBG_SIM( eVt_gpib::get_data(data, data_len, max_data_len, eoi_end) );
					log_recv(address(), data, data_len);
				}

	void		listen(int addr, char* data, int& data_len, int max_data_len = 0, int eoi_end = FALSE)
				{
					DBG_SIM( sim_listen(data, data_len, max_data_len, eoi_end) );
					NDBG_SIM( eVt_gpib::listen(addr, data, data_len, max_data_len, eoi_end) );
					log_recv(addr, data, data_len);
				}

	void		listen(char* data, int& data_len, int max_data_len = 0, int eoi_end = FALSE)
				{
					DBG_SIM( sim_listen(data, data_len, max_data_len, eoi_end) );
					NDBG_SIM( eVt_gpib::listen(data, data_len, max_data_len, eoi_end) );
					log_recv(address(), data, data_len);
				}

	void		send_data(const char* data, int data_len = 0, int eoi_end = FALSE)
				{
					NDBG_SIM( eVt_gpib::send_data(data, data_len, eoi_end) );
					log_send(address(), data, data_len, eoi_end);
				}

	void		talk(int addr, const char* data, int data_len = 0, int eoi_end = FALSE)
				{
					NDBG_SIM( eVt_gpib::talk(addr, data, data_len, eoi_end) );
					log_send(addr, data, data_len, eoi_end);
				}

	void		talk(const char* data, int data_len = 0, int eoi_end = FALSE)
				{
					NDBG_SIM( eVt_gpib::talk(data, data_len, eoi_end) );
					log_send(address(), data, data_len, eoi_end);
				}

	void		command(const char* data, int data_len = 0)
				{
					NDBG_SIM( eVt_gpib::command(data, data_len) );
					log_send(address(), data, data_len, "ATN");
				}

	int 		serial_poll(int addr, char& sp_status)
				{
					DBG_SIM( int rtn = sim_serial_poll(sp_status) );
					NDBG_SIM( int rtn = eVt_gpib::serial_poll(addr, sp_status) );
					log_sp(addr, sp_status);
					return rtn;
				}

	int 		serial_poll(char& sp_status)
				{
					DBG_SIM( int rtn = sim_serial_poll(sp_status) );
					NDBG_SIM( int rtn = eVt_gpib::serial_poll(sp_status) );
					log_sp(address(), sp_status);
					return rtn;
				}

#ifndef NO_SNGL_SER_POLL	// define if prior to R10.7.0
	int 		single_serial_poll(int addr, char& sp_status)
				{
					DBG_SIM( int rtn = sim_serial_poll(sp_status) );
					NDBG_SIM( int rtn = eVt_gpib::single_serial_poll(addr, sp_status) );
					log_sp(addr, sp_status);
					return rtn;
				}

	int 		single_serial_poll(char& sp_status)
				{
					DBG_SIM( int rtn = sim_serial_poll(sp_status) );
					NDBG_SIM( int rtn = eVt_gpib::single_serial_poll(sp_status) );
					log_sp(address(), sp_status);
					return rtn;
				}
#endif

	void		eos_character(char eos_char = '\n')
				{	LOG_FUNC1("eos_character", eos_char);
					_eos_char = eos_char;
					NDBG_SIM( eVt_gpib::eos_character(eos_char) );
				}

	int 		initialize(int my_address = 0, char eos_char = '\n', eVt_time time = 1.0)
				{	_eos_char = eos_char;
					LOG_FUNC3("initialize", my_address, char_to_mnemonic_str(eos_char), time);
					DBG_SIM( sim_default_addr = my_address > 0 ? my_address : sim_default_addr; return sim_ok() );
					NDBG_SIM( return eVt_gpib::initialize(my_address, eos_char, time) );
				}

	void		configure_for_listen(int addr)
				{	LOG_FUNC1("configure_for_listen", addr);
					NDBG_SIM( eVt_gpib::configure_for_listen(addr) );
				}
	void		configure_for_listen()
				{	LOG_FUNCA("configure_for_listen");
					NDBG_SIM( eVt_gpib::configure_for_listen() );
				}
	void		configure_for_talk(int addr)
				{	LOG_FUNC1("configure_for_talk", addr);
					NDBG_SIM( eVt_gpib::configure_for_talk(addr) );
				}
	void		configure_for_talk()
				{	LOG_FUNCA("configure_for_talk");
					NDBG_SIM( eVt_gpib::configure_for_talk() );
				}
	void		remote_enable(int remote_enable_on = TRUE)
				{	LOG_FUNC1("remote_enable", remote_enable_on ? "TRUE" : "FALSE");
					NDBG_SIM( eVt_gpib::remote_enable(remote_enable_on) );
				}
	void		set_address(int addr = 1)
				{	DBG_SIM( sim_default_addr = addr );
					LOG_FUNC1("set_address", addr);
					NDBG_SIM( eVt_gpib::set_address(addr) );
				}
	void		srq_enable(int srq_interrupts_on = TRUE)
				{	DBG_SIM( sim_srq_enabled = srq_interrupts_on );
					LOG_FUNC1("srq_enable", srq_interrupts_on ? "TRUE" : "FALSE");
					NDBG_SIM( eVt_gpib::srq_enable(srq_interrupts_on) );
				}
	void		srq_reinterrupt()
				{	LOG_FUNC("srq_reinterrupt");
					DBG_SIM( if (sim_srq_enabled && (sim_poll_data & GPIB_SRQ_BIT)) sim_eim_irq() );
					NDBG_SIM( eVt_gpib::srq_reinterrupt() );
				}
	void		untalk_unlisten()
				{	LOG_FUNCA("untalk_unlisten");
					NDBG_SIM( eVt_gpib::untalk_unlisten() );
				}
	void		timeout(eVt_time time = 1.0)
				{	LOG_FUNC1("timeout", time);
					DBG_SIM( eVt_time &_time = time );
					NDBG_SIM( eVt_gpib::timeout(time) );
				}
	int 		error(int& code, char* text, int clear = FALSE)
				{
					int is_err;
#ifdef DEBUG_TEST_SIM
					is_err = sim_error_flag;
					if (sim_error_flag)
					{	code = -1;
						strcpy(text, "SIM: ERROR");	// DANGEROUS!! no buf size param
						if (clear) { sim_error_flag = FALSE; }
					}
#else
					is_err = eVt_gpib::error(code, text, clear);
#endif
					if (is_err && do_log)
					{	time_stamp_us(lout()) << "GPIB:" << address() << " ERROR: " << code << " \"" << text << "\"\n";
					}
					return is_err;
				}

#ifdef DEBUG_TEST_SIM
	// more cover functions; these don't log since they aren't very interesting
	int 		address 			 () const	{ return sim_default_addr; }
	int 		number  			 () const	{ return sim_gpib_number; }
	int 		valid				 () 		{ return 1; }

	// pure simulation functions
	void		sim_set_error(boolean f) 		{ sim_error_flag = f; }
	boolean		sim_ok() 						{ return sim_error_flag ? FALSE : TRUE; }
	void		sim_set_recv_str(const char* s) { sim_set_listen(s); }
	void		sim_set_recv_chr(char c)		{ sim_set_poll(c); }
	void		sim_set_listen(const char* s) 	{ sim_listen_data = s; }
	void		sim_set_poll(char c) 			{ sim_poll_data = c; }
	void		sim_listen(char* data, int& data_len, int max_data_len, int /*eoi_end*/)
				{
					data_len = strlen(sim_listen_data);
					if (max_data_len && data_len >= max_data_len) { data_len = max_data_len - 1; }
					strlcpy(data, sim_listen_data, data_len);
				}
	int 		sim_serial_poll(char& sp_status)
				{
					sp_status = sim_poll_data;
					sim_poll_data &= ~GPIB_SRQ_BIT; // turn off SRQ (RSV) bit
					return (sp_status & GPIB_SRQ_BIT) ? TRUE : FALSE;
				}
	// Calls the ExtIntfInput function via interrupt.
	void		sim_eim_irq()
	{	DBG_MSG2("Sending signal SIGUSR", _head);
		kill(getpid(), _head == 1 ? SIGUSR1 : SIGUSR2);
	}
	// Set the poll data for EIMs. Calls the ExtIntfInput via interrupt.
	void		sim_eim_input(char c)
	{	sim_set_poll(c);
		if (sim_srq_enabled) { sim_eim_irq(); }
	}
	// Calls the ExtIntfInput via interrupt.
	void		sim_eim_input()
	{	if (sim_srq_enabled) { sim_eim_irq(); }
	}
	// EIM: Call the ExtIntfInput function.
	void		sim_eim_callback(ProgramControl* program, int event = 0)
	{	if (callback) { static_cast<evm_BaseExtIntfMethod*>(callback)->ExtIntfInput(program, _head, DUMMY_FD, event); }
	}
	// Set the poll data for EIMs. Calls the ExtIntfInput function.
	void		sim_eim_input(ProgramControl* program, char c, int event = 0)
	{	sim_set_poll(c);
		sim_eim_callback(program, event);
	}
	void		sim_eim_input(ProgramControl* program, int event = 0)
	{	sim_eim_input(program, sim_poll_data, event);
	}
#endif

	// logging functions
	void		log_enable(boolean enable)        { do_log = enable; }
	boolean		log_enable() const                { return do_log; }
	void		enable_log(boolean enable = TRUE) { log_enable(enable); }	// depreciated use log_enable
	void		disable_log()                     { log_enable(FALSE); }	// depreciated use log_enable
	void		lout(ostream& ostrm) 	          { plout = &ostrm; } 		// sets the log stream
	void		lout(const char* file_name) 	  					 		// sets the log stream to the named file
				{   
					if (file_name && *file_name != '\0')
					{	log_stream.open(file_name, ofstream::out | ofstream::app);
    					if (log_stream.rdbuf()->is_open())
    					{   log_stream.setf(ios::unitbuf); // unbuffered so that messages are written immediately
							lout(log_stream);
						}
					}
                    else { lout(cerr); }
				}
	boolean		is_file_log()		 	          { return log_stream.rdbuf()->is_open(); } 	// true if the log file is open
//	boolean		is_file_log()	const 	          { return log_stream.rdbuf()->is_open(); } 	// true if the log file is open
	ostream&    lout()  				          { return *plout; }		// call to get log stream e.g. lout() << "hello\n";
	ostream&    lout_time() // time-stamped log out stream
				{
					return time_stamp_us(lout());
				}
	// log string gated by enable with time-stamp and newline
	void		log_msg(const char* msg)
				{	if (!do_log) { return; }
					time_stamp_us(lout()) << msg << endl;
				}
	// log string gated by enable w/o time-stamp or newline
	void		log_str(const char* msg)
				{	if (!do_log) { return; }
					lout() << msg;
				}
	void		log_send(int addr, const char* data, int data_len, int eoi_end)
				{	log_send(addr, data, data_len, eoi_end ? "EOI" : 0);
				}
	void		log_send(int addr, const char* data, int data_len, const char* cline = 0)
				{	if (!do_log) { return; }
					time_stamp_us(lout()) << "GPIB:" << _head << ":" << addr << " <- \"";
					if (data_len <= 0) { data_len = strlen(data); }
					for (int n = 0; n < data_len && *data != '\0'; ++n, ++data) { lout() << char_to_mnemonic_str(*data); }
					if (!cline) { lout() << char_to_mnemonic_str(_eos_char) << "\"\n"; }
					else        { lout() << "\" " << cline << endl; }
				}
	void		log_recv(int addr, const char* data, int data_len)
				{	if (!do_log) { return; }
					time_stamp_us(lout()) << "GPIB:" << _head << ":" << addr << " -> \"";
					if (data_len <= 0) { data_len = strlen(data); }
					for (int n = 0; n < data_len && *data != '\0'; ++n, ++data) { lout() << char_to_mnemonic_str(*data); }
					lout() << "\"\n";
				}
	void		log_sp(int addr, char sp_status)
				{	if (!do_log) { return; }
					time_stamp_us(lout()) << "GPIB:" << _head << ":" << addr << " -> Poll=0x"
					       << hex << static_cast<int>(sp_status) << dec << endl;
				}
private:
	ostream*	plout;
	int 		do_log;
	char		_eos_char;	// local copy since eVt_gpib has no query for it
	int 		_head;		// local copy
	ofstream 	log_stream;
#ifdef DEBUG_TEST_SIM
	void sim_init(int number, int addr, int head, void *method)
	{
		lout(file);
		lout() << "SIM: Constructing simulated GPIB object.\n";
		callback = method;
		do_log = TRUE;
		_eos_char = '\n';
		sim_gpib_number = number;
		sim_default_addr = addr;
		sim_listen_data = "NO SIM DATA"; // default data overridden by sim_set_listen
		sim_poll_data = '\0'; // default data overridden by sim_set_poll
		sim_error_flag = FALSE;
	}
	const char *sim_listen_data;
	char		sim_poll_data;
	int 		sim_gpib_number;
	int 		sim_default_addr;
	int 		sim_srq_enabled;
	char		sim_eos_char;
	boolean		sim_error_flag;
	void		*callback;
#endif
};



#endif	// GPIB_LOG_HXX


