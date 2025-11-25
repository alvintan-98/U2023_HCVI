//static char Sccs_Id[80] = "@(#) io_util.hxx 1.13 11/29/12 14:31:28   c TI";

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : io_util.hxx                
        VERSION NO.     : 1.13
        FILE CREATED    : 11/29/12 14:31:28
        PREVIOUS DELTA  : 09/17/08 17:42:42
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.io_util.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  io_util.hxx                      ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First SCCS release of Fusion stdprog ***/
/***  dvo   1.2     07/25/00    Add define VX250 for R10.5.2         ***/
/***        1.3     10/07/00    Last major release from LTX          ***/
/***  dvo   1.4     10/07/00    Eliminate static char SCCS line      ***/
/***  dvo   1.5     04/03/01    Clean up warnings from R10.8         ***/
/***  dvo   1.6     05/09/01    Comment out SccsId string            ***/
/***  dvo   1.7     02/19/04    Cleanup and bug fixes from Michael   ***/
/***                            Holman visit February 2004           ***/
/***  dvo   1.8     03/30/04    Fixes for R6 compiler                ***/
/***  dvo   1.9     09/04/08    Changes for R15.2.0 compatibility    ***/
/***  dvo   1.10    09/08/08    More R15.2.0 compatibility changes   ***/
/***  dvo   1.11    09/08/08    Remove "dump" functions from sim     ***/
/***                            objects for R15.2.0 compatibility    ***/
/***  dvo   1.12    09/16/08    Remove several functions that were   ***/
/***                            causing conflicts in R15.2.0 and     ***/
/***                            are never used by TI stdprogram      ***/
/***  dvo   1.13    09/17/08    Remove redundant dump functions      ***/
/***                                                                 ***/
/***********************************************************************/
/*****************************************************************************************

  Copyright (C) LTX Corp. 1999-2002 ALL RIGHTS RESERVED

  Module : io_util.hxx
  Purpose: Utilities for doing enVision I/O operations.

  Tabs   : set at 4 places.

  History:
	1999.09.01 - Michael Holman
		-Original
	1999.09.01 - Michael Holman
		-Added include of gpib.hxx since tm_globals no longer includes it.
	2000.02.26 - Michael Holman
		-Added logging to eVt_gpib_log setting functions.
		-Converted to DBG_SIM/NDBG_SIM macro usage.
	2000.03.16 - Michael Holman
		-Moved eVt_serial_sim class into here from io_log.hxx.
		-Added sim_set_listen, sim_set_poll as new names for set_sim_listen and
		 set_sim_poll in eVt_gpib_log class to make naming consistant (i.e. all
		 pure simulation functions start with "sim_").
	2000.05.25 - Michael Holman
		-Added get_fd, sim_set_fd, sim_set_valid functions to eVt_serial_sim.
	2000.08.14 - Michael Holman
		-Changed include of tm_globals.hxx to std_globs.hxx.
	2000.09.08 - Michael Holman
		-Fixed up simulated failure code in eVt_serial_sim.
	2000.11.29 - Michael Holman
		-eVt_serial_sim Modifications:
			-Removed clearing of sim recv buffer when read functions fail.
			-Added simulation of random and fixed bad character on get_char().
			 Added functions sim_set_bad_read (overloaded) sim_set_bad_char,
			 sim_set_bad_char_repeat to support this functionality.
			-Added sim_set_rand_fail_repeat functionality.
			-Added some default values.
			-General code improvements.
			-NOTE: As currently defined some inline functions are big for inlines
			 (i.e. get_char), but its only for DEBUG_TEST_SIM so who cares.
			-Changed so that rand is seeded at init only unless explicitly called.
			 Now seeded by clock (cpu microsecs) instead of time (secs).
			 Was causing sequence to repeat since seed (time) had not changed.
			-Added sim_get_read_chr() & sim_get_read_len().
			-Changed random timeout delay to be a random value between min and max
			 settings. Changed/added functions to support this.
			-Modified get_char so that it works realistically. Always returns immediately.
			 If a random timeout occurs it will keep returning FALSE and setting errno to
			 EAGAIN until the random timeout delay expires.
			-Added usage comments.
	2000.12.08 - Michael Holman
		-Changed eVt_serial_sim random percent functions to use float values since 1%
		 resolution given by int was too coarse.
	2001.02.00 - Michael Holman
		-Major rewrite!
	2001.03.21 - Michael Holman
		-Add ATN indicator to eVt_gpib_log send_command and EOI indicator to send_data
		 & talk functions. Also, now the EOS character is not logged when eoi_end is
		 TRUE, reflecting the correct behavior.
	2001.04.06 - Michael Holman
		-eVt_gpib_sim: Added realistic simulation of srq_enable & srq_reinterrupt.
		 Added the sim_eim_irq function which call the ExtIntfInput function via the
		 user interrupts just like EIM_Proc actually does.
	2001.05.04 - Michael Holman
		 -Moved ASCII control codes definition, GPIB bit definitions, ChrToStr & io_log
		  class to io_log module. This module becomes enVision specific.
		 -Moved eVt_gpib_sim::sim_eim_irq() into the cxx (was inline).
	2001.06.14 - Michael Holman
		-Fixed receive log in serial class; was calling log before getting the data.
		-Beautified.
	2001.07.30 - Michael Holman
		-Various tweaks for simulation.
		-Added gpib_status_text().
	2001.10.03 - Michael Holman
		-Renamed pgpib(serial)_real to .._hdw.
		-Changes in cxx to handle missing GPIB hardware situation better.
	2001.10.10 - Michael Holman
		-Added global functions to check for availability of GPIB & Serial ports.
		-Added is_hardware_available() query to eVt_serial_log and eVt_gpib_log class.
		-Added is_simulate_available() query to eVt_serial_log and eVt_gpib_log class.
		-Modified initialize functions to return with simulate status if in simulate mode
		 and no hardware is available.
		-Added hardware(boolean) and made void hardware() an inspector boolean hardware()
		 to be consistant with the simulate functions.
	2002.01.28 - Michael Holman
		-Added support for loading a default configuration to support configuring the
		 serial and GPIB classes without requiring explicit configuration calls in the
		 modules using the classes. This allows the possibility of using extended
		 functionality such as logging and simulation in simple or legacy code.
		 Added the load_config functions to eVt_serial_log and eVt_gpib_log.
		 Modified constructors to call the load_config functions. (See class descriptions).

	To do:
		-Add setting of both sim and hardware to the set... functions for eVt_serial_log.
		-Complete eVt_phif_sim and eVt_phif_log.

*****************************************************************************************/


#ifndef _IO_UTIL_HXX_ 
#define _IO_UTIL_HXX_ 

#include "std_globs.hxx"
#include <gpib.hxx>
#include <serial.hxx>
#include "debug_goodies.hxx"
#include "event_timeout.hxx"
#include "sim_util.hxx"
#include "gen_io_util.hxx"

#if defined(EV_API_MAJOR) && defined(EV_API_MINOR)
#if (EV_API_MAJOR >= 15) && (EV_API_MINOR >= 1)
#define WS_CONST const
#endif
#else
#define WS_CONST
#endif



#ifdef DEBUG_TEST_SIM
#	include "zstr.hxx"
#	pragma ident "DEBUG_TEST_SIM __FILE__"
#	ifdef NO_INCL_SIM
#		undef  NO_INCL_SIM
#	endif
	// IO_OBJ should be defined as whatever it takes to get to the eVt_..._log classes
	// this includes the . or -> operator.
#	ifndef IO_OBJ
#		define IO_OBJ			Comms->
#	endif
#	define _eVt_serial eVt_serial_sim
#	define SIM_RECV_STR(s)		IO_OBJ sim()->sim_set_recv_str((s))
#	define SIM_RECV_CHR(c)		IO_OBJ sim()->sim_set_recv_chr((char)(c))
	// SIM_RECV_CHR_IFNONE checks if a recv char has already been set by the application
#	define SIM_RECV_CHR_IFNONE(c)	if (IO_OBJ sim()->sim_get_read_len() == 0 || \
                                    IO_OBJ sim()->sim_get_read_chr() == NUL) { IO_OBJ sim()->sim_set_read_chr((char)(c)); } else
#	define SIM_EIM_INPUT(c)		IO_OBJ sim()->sim_eim_input(program, (char)(c))
	// use next two within a function i.e. to temprarily set bad char for random bad reads
#	define SIM_TEMPSET_BAD_CHAR(c)    char _save_bad_c = IO_OBJ sim()->sim_get_bad_char(); IO_OBJ sim()->sim_set_bad_char((char)(c))
#	define SIM_RESTORE_BAD_CHAR()     IO_OBJ sim()->sim_set_bad_char(_save_bad_c)
#else
#	define _eVt_serial eVt_serial
#	define SIM_RECV_STR(s)
#	define SIM_RECV_CHR(c)
#	define SIM_RECV_CHR_IFNONE(c)
#	define SIM_EIM_INPUT(c)
#	define SIM_TEMPSET_BAD_CHAR(c)
#	define SIM_RESTORE_BAD_CHAR()
#endif	// DEBUG_TEST_SIM

#ifndef NO_INCL_SIM
#	define INCL_SIM
#endif


// Filename for default ("back door") config file. this allows for set up
// of the class even when used in modules that do not provide any way of
// setting up the extended functions (i.e. logging and simulation).
// Thus, it makes it possible to access enhanced functions of the GPIB
// and serial classes even when used in "legacy" code. Contructors call
// load_config using the config file name from the environment variable
// if specified, or the default name otherwise. If the file does not exist,
// nothing happens.
const char STR_ENVIRON_DEFAULT_CFG_FILE_NAME[] = "LTX_IO_UTIL_CFG_FILE";
const char STR_DEFAULT_DEFAULT_CFG_FILE_NAME[] = "/opt/ltx/ltx_os/site/io_util.cfg";


enum
{
	DFLT_BAUD_RATE = 9600,
	DFLT_BYTE_WIDTH = 8
};


const char* gpib_status_text(int code);

// -------------------- Bus look up --------------------
struct IOBusDef
{
	const char*	Name;
	int 		Id;
};

enum
{
	eV_io_not_a_bus     = 999,	// end of list marker
	eV_serial_not_a_bus = eV_io_not_a_bus,
	eV_gpib_not_a_bus   = eV_io_not_a_bus,
	eV_phif_not_a_bus   = eV_io_not_a_bus
};

extern const IOBusDef SerialBusTbl[];
extern const IOBusDef GpibBusTbl[];
extern unsigned SizeOfSerialBusTbl;
extern unsigned SizeOfGpibBusTbl;


// bus look up routines
// Use to look up bus ID (enumeration) via a text string or vice versa.
// Look up an index and save it to quickly find name or ID later.
// The ID values are used in the eVt_... I/O classes to specify the bus.
/*------------------------- Bus tables -------------------------
    Name     Id                  Description
--------------------------- Serial bus -------------------------
	"OP"	 eV_serial_op_bus    Operator panel line. (2,5) One per test head
	"PH"	 eV_serial_ph_bus    Prober/handler line. (0,3) One per test head
	"USER"   eV_serial_user_bus  User line.		      (1,4) One per test head
	"AUX"    eV_serial_user_bus  Auxillary (alias)    (1,4) One per test head
	"TC"	 eV_serial_tc_bus    Tester Controller    (6)   One per system
	"SYS"    eV_serial_tc_bus    System (alias)	      (6)   One per system
	"TPA"    eV_serial_tpa_bus   TPA line  		      (7)   One per system
	"CON"    eV_serial_tpa_bus   Console line (alias) (7)   One per system
	"PORTA"  eV_serial_a_bus	 Ultra port a         (97)  One per system (/dev/term/a)
	"PORTB"  eV_serial_b_bus	 Ultra port b         (98)  One per system (/dev/term/b)
	"PORTC"  eV_serial_c_bus	 Synchro port c	      (99)  One per system (/dev/term/c)
	"PORTD"  eV_serial_d_bus	 Synchro port d	      (100) One per system (/dev/term/d)
	"PORT0"  0                   /dev/term/0 (PH   head 1)
	"PORT1"  1                   /dev/term/1 (USER head 1)
	"PORT2"  2                   /dev/term/2 (OP   head 1)
	"PORT3"  3                   /dev/term/3 (PH   head 2)
	"PORT4"  4                   /dev/term/4 (USER head 2)
	"PORT5"  5                   /dev/term/5 (OP   head 2)
	"PORT6"  6                   /dev/term/6 (TC)
	"PORT7"  7                   /dev/term/7 (TPA)
--------------------------- GPIB bus ---------------------------
	"INST"   eV_gpib_inst_bus    Instrument bus.
	"PH"	 eV_gpib_ph_bus      Prober/handler bus.
	"SYS"    eV_gpib_sys_bus     System bus.
---------------------------------------------------------------*/
unsigned BusIndex(const IOBusDef* tbl, const char *name);
unsigned BusIndex(const IOBusDef* tbl, int id);

int  SerialBusIdFromPort(char c);           // accepts '0'-'7','a'-'d'; returns eV_serial_..._bus
inline int  SerialBusIdFromPort(int number) // accepts 0-7,97-100; returns eV_serial_..._bus
{	return SerialBusIdFromPort(static_cast<char>(number));
}
char SerialBusPort(int number, int head);   // accepts eV_serial_..._bus, head; returns '0'-'7','a'-'d'

inline unsigned SerialBusIndex(const char *name)
{
	return BusIndex(SerialBusTbl, name);
}
inline unsigned SerialBusIndex(int id)
{
	return BusIndex(SerialBusTbl, id);
}
inline const char* SerialBusName(unsigned index)
{
	ASSERT(index < SizeOfSerialBusTbl);
	return SerialBusTbl[index].Name;
}
inline const char* SerialBusName(int id)
{
	return SerialBusTbl[BusIndex(SerialBusTbl, id)].Name;
}
inline int SerialBusId(unsigned index)
{
	ASSERT(index < SizeOfSerialBusTbl);
	return SerialBusTbl[index].Id;
}
inline int SerialBusId(const char *name)
{
	return SerialBusTbl[SerialBusIndex(name)].Id;
}


/*--------------------- GPIB bus look up ---------------------
	"INST"	eV_gpib_inst_bus	Instrument bus.
	"PH"	eV_gpib_ph_bus		Prober/handler bus.
	"SYS"   eV_gpib_sys_bus		System bus.
-------------------------------------------------------------*/

inline unsigned GpibBusIndex(const char *name)
{
	return BusIndex(GpibBusTbl, name);
}
inline unsigned GpibBusIndex(int id)
{
	return BusIndex(GpibBusTbl, id);
}
inline const char* GpibBusName(unsigned index)
{
	ASSERT(index < SizeOfGpibBusTbl);
	return GpibBusTbl[index].Name;
}
inline const char* GpibBusName(int id)
{
	return GpibBusTbl[BusIndex(GpibBusTbl, id)].Name;
}

inline int GpibBusId(unsigned index)
{
	ASSERT(index < SizeOfGpibBusTbl);
	return GpibBusTbl[index].Id;
}
inline int GpibBusId(const char *name)
{
	return GpibBusTbl[GpibBusIndex(name)].Id;
}


// Bus/Port availability
// true if file exists and is a character/block special file
// prepends /dev/ if the path is not fully specified (no leading '/')
boolean is_device_available(const char* device_name);

// GPIB
boolean is_gpib_bus_available(int bus_id, int head = 1);
inline boolean is_gpib_bus_available(const char *name, int head = 1)
{
	return is_gpib_bus_available(GpibBusId(name), head);
}
// Serial
// True if /dev/term/<port> exists and is a character/block special file
boolean is_serial_port_available(char port);
inline boolean is_serial_bus_available(char port) // alias
{
	return is_serial_port_available(port);
}
inline boolean is_serial_port_available(int bus_id, int head)
{
	return is_serial_port_available(SerialBusPort(bus_id, head));
}
inline boolean is_serial_bus_available(int bus_id, int head) // alias
{
	return is_serial_port_available(SerialBusPort(bus_id, head));
}
inline boolean is_serial_port_available(const char *name, int head)
{
	return is_serial_port_available(SerialBusId(name), head);
}
inline boolean is_serial_bus_available(const char *name, int head) // alias
{
	return is_serial_port_available(SerialBusId(name), head);
}
// fix spelling of declaration in gpib.hxx
inline boolean is_gpib_board_available(const ev_GPIB_board gpibBoard)
{
	return Is_GPIB_Board_Avaliable(gpibBoard);
}

// misc constants
const int GPIB_DUMMY_FD = 999;	// GPIB classes don't have query for file descriptor
const int MAX_GPIB_ADDR = 16;

enum
{
	// NI GPIB bits for checking control lines
	CHK_DAV  = 0x01,
	CHK_NDAC = 0x02,
	CHK_NRFD = 0x04,
	CHK_IFC  = 0x08,
	CHK_REN  = 0x10,
	CHK_SRQ  = 0x20,
	CHK_ATN  = 0x40,
	CHK_EOI  = 0x80
};



/*****************************************************************************
* *** io_util_startup ***
*
*	Used only to do some basic work at process start to free up other classes
*	from having to do it in their constructors.
*
*	A single module level instance of this class is used internally.
****************************************************************************/
class io_util_startup
{
public:
	io_util_startup();
	const char* get_default_cfg_file_name() { return default_cfg_file_name; }
private:
	const char* default_cfg_file_name;
};



/*****************************************************************************
* *** eVt_serial_sim ***
*
*	This class simulates the eVt_serial class, appearing like a real port.
*	There are simulated failure functions that allow testing of error handling
*	code. There are functions to set a given number of consecutive read, write
*	open, control etc. failures; or random failures generating random error
*	codes. Additionally, the error code can be forced to a given value.
*	The simulation capbilities are for module testing. These allow the desired
*	read data to be set. This makes the testing code an addition to the
*	production code which is a good design practice.
*
*	To use the simulation facility define macros such as this:
*		#ifdef INCL_SIM
*		#define SIM_SERIAL_RECV_STR(s)		serial_port->sim_set_read_str((s))
*		#define SIM_SERIAL_ADD_RECV_CHR(c)	serial_port->sim_add_read_chr((c))
*		#else
*		#define SIM_SERIAL_RECV_STR(s)
*		#define SIM_SERIAL_ADD_RECV_CHR(c)
*		#endif
*	Then place the SIM... function macro right before the production
*	code get_char or get_msg. The get_char or get_msg will return the data
*	just set by the simulation function. This allows the testing of message
*	building and parsing code without being on a tester or having an external
*	device to actually talk to.
*
*	Random errors:
*	sim_set_rand_timeout_percent sets the percentage of read operations that will
*		result in a timeout. When such a timeout occurs the actual time taken is
*		determined by the min and max random timeout delays as set by the functions:
*		sim_set_rand_timeout_delay_min and sim_set_rand_timeout_delay_max. The delay
*		will be some random value between theses two extremes. This allows a realistic
*		simulation since the calling routine can have a timeout between the extremes
*		and thus get some long read times w/o a timeout and some with a timeout.
*	sim_set_rand_fail_percent is used to set the percentage of operations of any kind
*		that result in a failure.
*	sim_set_rand_fail_repeat is used to set the number of consecutive errors once a
*		random failure occurs.
*
*	Forced errors:
*		Use these functions to force one or more failures in a row:
*			sim_open().force_error(int count = 1)
*			sim_read().force_error( int count = 1) etc. for write, close, ioctl
*			sim_set_bad_read(int count = 1)
*			sim_set_bad_read(char c, int count = 1) also sets the bad char
*
*	When a simulated failure occurs a random or fixed error code (errno) is returned.
*		To set a fixed errno use sim_set_errno or to have random error codes use
*		sim_set_rand_errno.
*
*	See the sim_io class for more information on simulation and simulated errors.
*
*	Limitations:
*	Can call the callback function only for EIMs (ExtIntfInput).
*	Configuration functions like set_baud_rate do not check to see if the
*	parameter value is valid.
****************************************************************************/
#ifdef INCL_SIM
class eVt_serial_sim : public eVt_serial_base, public sim_io
{
public:
	// cover functions that look like the real thing
	eVt_serial_sim(int port_number = eV_serial_op_bus, int head = 1, void *method = NULL);
	virtual ~eVt_serial_sim() {}
	
	virtual void	DebugDump(FILE *fout = stderr, int indent = 0);
	// this one's better
	boolean 	error(int& code, WS_CONST char*& text, boolean clear = FALSE);
	// get_char returns immediately (after sim_read_delay) unless the rand timeout is set then it will
	// keep returning false until the timeout delay is expired or until a read_flush clears the timer.
	boolean 	get_char(char& data) { return read(data); }
	// get_msg returns immediately (after sim_read_delay) unless a rand timeout occurs, in which case it
	// returns after the timeout delay is expired.
	boolean 	get_msg(char* data, int max_data_len = 0) { return read(data, max_data_len); }
	boolean 	initialize()
	{
		object_ok = open();
		return object_ok;
	}
	int 		number() const  				{ return serial_number; }
	boolean 	send_char(const char  data)                              { return write(data); }
	boolean 	send_msg(const char* data)                               { return write(data); }
	boolean 	set_baud_rate(const int baud_rate)                       { cbaud = baud_rate;  return ioctl(); }
	boolean 	set_byte_width(const int byte_width = DFLT_BYTE_WIDTH)   { csize = byte_width; return ioctl(); }
	boolean 	set_parity(const int parity = eV_serial_no_parity)       { cparity = parity;   return ioctl(); }
	boolean 	set_stop_bits(const int stop_bit = eV_serial_1_stop_bit) { cstop = stop_bit;   return ioctl(); }
	boolean 	valid() 						{ return object_ok; }
	boolean 	flush_read_buffer()             { return flush_read(); }
	boolean 	flush_write_buffer()            { return flush_write(); }
	int      	get_fd() 						{ return port_fd; }

	// --- simulation control ---
	void 		sim_set_valid(int f) 			{ object_ok = f; }
	void      	sim_set_fd(int fd) 				{ port_fd = fd; }
	// generalized sim receive data cover functions
	void		sim_set_recv_str(const char* s) { sim_io::sim_set_read_str(s); }
	void		sim_set_recv_chr(char c)		{ sim_io::sim_set_read_chr(c); }

	// EIM: Call the ExtIntfInput function.
	void		sim_eim_callback(ProgramControl* program, int event = 0)
	{	if (callback) { static_cast<evm_BaseExtIntfMethod*>(callback)->ExtIntfInput(program, head_number, get_fd(), event); }
	}
	// Set the read data for EIMs. Calls the ExtIntfInput function.
	void		sim_eim_input(ProgramControl* program, char c, int event = 0)
	{	sim_eim_set_read_chr(program, c, event);
	}
	void		sim_eim_input(ProgramControl* program, int event = 0)
	{	sim_eim_callback(program, event); // assumes recv data already set
	}
	void		sim_eim_set_read_str(ProgramControl* program, const char* s, int event = 0)
	{	sim_io::sim_set_read_str(s);
		sim_eim_callback(program, event);
	}
	void		sim_eim_set_read_chr(ProgramControl* program, char c, int event = 0)
	{	sim_io::sim_set_read_chr(c);
		sim_eim_callback(program, event);
	}
	void		sim_eim_add_read_chr(ProgramControl* program, char c, int event = 0)
	{	sim_io::sim_add_read_chr(c);
		sim_eim_callback(program, event);
	}

	// these set the number of forced failures in a row
	void		sim_set_open_fail( int count = 1)	{ sim_open().force_error(count); }
	void		sim_set_read_fail( int count = 1)	{ sim_read().force_error(count); }
	void		sim_set_write_fail(int count = 1)	{ sim_write().force_error(count); }
	void		sim_set_close_fail(int count = 1)	{ sim_close().force_error(count); }
	void		sim_set_ioctl_fail(int count = 1)	{ sim_ioctl().force_error(count); }
	// set random failures
	void		sim_set_rand_fail_percent(double percent)
	{	sim_set_rand_error_rate_all(percent);
	}
	void		sim_set_rand_fail_repeat(int count)
	{	sim_set_rand_error_repeat_max_all(count);
	}
	void		sim_set_rand_timeout_percent(double percent)
	{	sim_read().set_long_delay_rate(percent);
	}
	// misc
	void		sim_init()
	{
		object_ok = FALSE;
		port_fd = 0;
		sim_io::sim_init();
	}
	void		sim_config(CfgProfile& cfg, const char* section = "Simulation")
	{	sim_io::sim_config(cfg, section);
	}
	virtual void	DebugDump(ostream& ost = cerr, int indent = 0)
	{	dump(ost, indent);
	}

private:
	int 		head_number;
	int 		serial_number;	// Serial controller number for this object.
	int 		port_fd;		// file descriptor for the port for reading
	boolean 	object_ok;		// Serial object is valid
	int 		cbaud;			// serial baud rate
	int 		csize;			// serial character size
	int 		cparity;		// serial parity
	int 		cstop;			// serial stop bits
	void		*callback;
};	// eVt_serial_sim
#endif	// INCL_SIM



/*****************************************************************************
* *** eVt_serial_log ***
*
*	This class is a useful cover for the eVt_serial class providing logging
*	capability so that all I/O data can be seen on a stream. Also, there
*	are simulation capbilities for module testing. These allow the desired
*	read data to be set. This makes the testing code an addition to the
*	production code which is a good design practice.
*	Use the lout() functions to set/get the I/O log stream.
*	In addition to I/O logging, other functions that affect the I/O are
*	logged by name and arguments.
*
*	It's possible to switch between a real port and simulation on the fly.
*
*	See eVt_gpib_sim & sim_io for information on simulation.
*
*	Constructor calls load_config() to possibly load a default config file.
*	It uses the file name specified in the environment variable defined by the
*	constant STR_ENVIRON_DEFAULT_CFG_FILE_NAME or else a default name specified
*	by the constant STR_DEFAULT_DEFAULT_CFG_FILE_NAME. If the file exists it is
*	used to configure the class w/o need of the module using it having any
*	configuration code for the extended functionality (logging and simulation).
*	See load_config notes below.
*
* *** eVt_serial_log::config ***
*
*  DESCRIPTION:
*	Configures the serial port communication object. Can be called
*	after initialization to change serial settings (baud etc.).
*	Accepts a configuration string of the following format:
*		"<baud>,<bits>,<parity>,<stop>" (white-space ignored)
*		where:
*			<baud>   = baud rate (default=9600)
*			<bits>   = bits per character (default=8)
*			<parity> = parity ["N","E","O"] (default=N)
*			<stop>   = number of stop bits [1,1.5,2] (default=1)
*		Parameters may be defaulted by leaving them out of the string. In
*		that case the comma for the prameter in question must still be
*		present. Sample string: "9600,,O". Upper or lower case is OK.
*		The default values shown are initial values. Subsequently leaving
*		parameters out of the config string will leave the current value for
*		that parameter unchanged.
*	If there are errors parsing the strings the error message will indicate
*	which was the first offending parameter.
*
* *** eVt_serial_log::load_config ***
*
*  DESCRIPTION:
*	Configures the communications object using settings read from a config file.
*	This routine will configure the extended functions of the class including
*	logging and simulation. Loads simulation settings from [<section>.simulation]
*	section and some general settings from [general] section of config file.
*	Settings:
*		[general]
*			redirect_stdout = <string> file path to receive cout/stdout output
*			redirect_stderr = <string> file path to receive cerr/stderr output
*		[<section>]
*		log_enable = <boolean>
*		log_prefix = <string> prefixed to all log messages
*		log_stream = <string> cout/stdout,cerr/stderr,clog/stdlog,<file path>
*		config = <string> argument to the config() function
*		simulate = <boolean> if true, do simulation
*		do_dump = <boolean> if true, dump class variables to log stream
*		[<section>.simulation]
*			many simulation settings (see sim_util module (sim_io class))
*	Returns true if the file is found.
*****************************************************************************/
class eVt_serial_log : public eVt_serial_base, public io_log
{
#ifdef  LOG_FUNC
#	undef  LOG_FUNC
#endif
#ifdef  LOG_FUNC1
#	undef  LOG_FUNC1
#endif
#define LOG_FUNC(nm)			if (log_is_enabled()) lout_prefix() << ":" << (nm) << "()\n"
#define LOG_FUNC1(nm,a)		 	if (log_is_enabled()) lout_prefix() << ":" << (nm) << "(" << (a) << ")\n"
public:
	eVt_serial_log(int port_number = eV_serial_op_bus, int head = 1, void *method = NULL);
	virtual ~eVt_serial_log();
	
	virtual void	DebugDump(FILE *fout = stderr, int indent = 0);
	boolean 	error(int& code, WS_CONST char*& text, boolean clear = FALSE)
	{	return serial()->error(code, text, clear);
	}
	boolean 	get_char(char& data)
	{	boolean f = serial()->get_char(data);
		return log_recv(data, f);
	}
	boolean 	get_msg(char* data, int max_data_len = 0)
	{	boolean f = serial()->get_msg(data, max_data_len);
		return log_recv(data, (bool) f);
	}
	boolean 	initialize();
	int 		number() const  				                            { return serial()->number(); }
	boolean 	send_char(const char data)
	{	return log_send(data, serial()->send_char(data));
	}
	boolean 	send_msg(const char* data)
	{	return log_send(data, (bool) serial()->send_msg(data));
	}
	boolean 	set_baud_rate(const int baud_rate)                          { return serial()->set_baud_rate(baud_rate); }
	boolean 	set_byte_width(const int byte_width = DFLT_BYTE_WIDTH)      { return serial()->set_byte_width(byte_width); }
	boolean 	set_parity(const int parity = eV_serial_no_parity)          { return serial()->set_parity(parity); }
	boolean 	set_stop_bits(const int stop_bit = eV_serial_1_stop_bit)    { return serial()->set_stop_bits(stop_bit); }
	boolean 	flush_read_buffer()
	{	LOG_FUNC("flush_read_buffer");
		return serial()->flush_read_buffer();
	}
	boolean 	flush_write_buffer()
	{	LOG_FUNC("flush_write_buffer");
		return serial()->flush_write_buffer();
	}
	boolean 	valid() 						                            { return pserial ? pserial->valid() : FALSE; }
	int      	get_fd() 						                            { return serial()->get_fd(); }

	// special functions
	eVt_serial_base *serial() { ASSERT(pserial != NULL); return pserial; }
	const eVt_serial_base *serial() const { ASSERT(pserial != NULL); return pserial; }
	boolean 		config(const char* cfg_str);
	const char* 	config_error(int* parm = 0) const { if (parm) { *parm = cfg_err_parm; } return cfg_err_type; }
#ifdef INCL_SIM
	eVt_serial_sim	*sim() { ASSERT(pserial_sim != NULL); return pserial_sim; }
#endif
	boolean		is_hardware_available() const;
	boolean		is_simulate_available() const;
	void		simulate(boolean yn)
	{
#		ifdef INCL_SIM
		if (yn) { pserial = pserial_sim; DBG_MSG("Simulate"); }
		else    { pserial = pserial_hdw; DBG_MSG("Hardware"); }
#		endif
	}
	boolean		simulate() const
	{
#		ifdef INCL_SIM
		return pserial == pserial_sim ? TRUE : FALSE;
#		else
		return FALSE;
#		endif
	}
	void		hardware(boolean yn)	{ simulate(yn ? FALSE : TRUE); }
	boolean		hardware() const		{ return simulate() ? FALSE : TRUE; }
	boolean		load_config(const char* cfg_file, const char* section = "eVt_serial");
	void		sim_config(CfgProfile& cfg, const char* section = "Simulation")
	{
#		ifdef INCL_SIM
		if (pserial_sim) { pserial_sim->sim_config(cfg, section); }
#		endif
	}
	// debug
//	virtual void	dump(ostream& ost = cerr, int indent = 0);
	virtual void	DebugDump(ostream& ost = cerr, int indent = 0)
	{	dump(ost, indent);
	}

private:
	eVt_serial_base *pserial;
	eVt_serial		*pserial_hdw;
#ifdef INCL_SIM
	eVt_serial_sim	*pserial_sim;
#endif
	const char*		cfg_err_type;
	int 			cfg_err_parm;
};	// eVt_serial_log

inline ostream& operator<<(ostream& ost, const eVt_serial_log& obj)
{	return ost << "eVt_serial_log: " << (obj.simulate() ? "simulate" : "hardware");
}



/*****************************************************************************
* *** eVt_gpib_sim ***
*
*	Simulates the GPIB port.
*	There are simulated failure functions that allow testing of error handling
*	code. There are functions to set a given number of consecutive read, write
*	open, control etc. failures; or random failures generating random error
*
*	To use the simulation facility call the sim_set... or sim_eim_input
*	functions before the production code listen or serial_poll.
*	The listen or poll will return the data just set by the simulation function.
*	This allows the testing of message building and parsing code.
*
*	Random errors:
*	sim_set_rand_timeout_percent sets the percentage of read operations that will
*		result in a timeout. When such a timeout occurs the actual time taken is
*		determined by the min and max random timeout delays as set by the functions:
*		sim_set_rand_timeout_delay_min and sim_set_rand_timeout_delay_max. The delay
*		will be some random value between theses two extremes. This allows a realistic
*		simulation since the calling routine can have a timeout between the extremes
*		and thus get some long read times w/o a timeout and some with a timeout.
*	sim_set_rand_fail_percent is used to set the percentage of operations of any kind
*		that result in a failure.
*	sim_set_rand_fail_repeat is used to set the number of consecutive errors once a
*		random failure occurs.
*
*	Forced errors:
*		Use these functions to force one or more failures in a row:
*			sim_open().force_error(int count = 1)
*			sim_read().force_error( int count = 1) etc. for write, close, ioctl
*			sim_set_bad_read(int count = 1)
*			sim_set_bad_read(char c, int count = 1) also sets the bad char
*
*	When a simulated failure occurs a random or fixed error code (errno) is returned.
*		To set a fixed errno use sim_set_errno or to have random error codes use
*		sim_set_rand_errno.
*
*	See sim_io for more information on simulation.
*
*	Limitations:
*	-Can call the callback function only for EIMs (ExtIntfInput).
*	-Should really have separate io simulations for different addresses.
*****************************************************************************/
#ifdef INCL_SIM
class eVt_gpib_sim : public eVt_gpib_base, public sim_io
{
public:
	enum { MAX_ERR_MSG_LEN = 100 };

	eVt_gpib_sim(int number = eV_gpib_ph_bus, int address = 1, int head_num = 1, void *method = NULL);
	virtual ~eVt_gpib_sim() {}

	void		command(const char* data, int data_len = 0)
	{	write(data, data_len);
	}
	void		get_data(char* data, int& data_len, int max_data_len = 0, int eoi_end = FALSE)
	{	int& _eoi_end = eoi_end; // avoids unused variable warning
		read(data, &data_len, max_data_len);
	}
	void		listen(int /*address*/, char* data, int& data_len, int max_data_len = 0, int eoi_end = FALSE)
	{	int& _eoi_end = eoi_end; // avoids unused variable warning
		read(data, &data_len, max_data_len);
	}
	void		listen(char* data, int& data_len, int max_data_len = 0, int eoi_end = FALSE)
	{	int& _eoi_end = eoi_end; // avoids unused variable warning
		read(data, &data_len, max_data_len);
	}
	void		send_data(const char* data, int data_len = 0, int eoi_end = FALSE)
	{	int& _eoi_end = eoi_end; // avoids unused variable warning
		write(data, data_len);
	}
	void		talk(int /*address*/, const char* data, int data_len = 0, int eoi_end = FALSE)
	{	int& _eoi_end = eoi_end; // avoids unused variable warning
		write(data, data_len);
	}
	void		talk(const char* data, int data_len = 0, int eoi_end = FALSE)
	{	int& _eoi_end = eoi_end; // avoids unused variable warning
		write(data, data_len);
	}

	virtual void DebugDump(FILE* fout = stderr, int indent = 0);
	int 		address() const	{ return default_address; }	// never fails
	void		configure_for_listen(int /*address*/)
	{	ioctl();
	}
	void		configure_for_listen()
	{	ioctl();
	}
	void		configure_for_talk(int /*address*/)
	{	ioctl();
	}
	void		configure_for_talk()
	{	ioctl();
	}
	void		eos_character(char eos_char = '\n')	// never fails
	{	end_of_string_char = eos_char;
	}
	int 		error(int& code, char* text, int clear = FALSE);
	int 		initialize(int my_address = 0, char eos_char = '\n', eVt_time time = 1.0);
	int 		number() const	{ return gpib_number; }
	void		remote_enable(int remote_enable_on = TRUE)
	{	sim_remote_enabled = remote_enable_on;
		ioctl();
	}
	void		set_address(int address = 1)	// never fails
	{	default_address = address;
	}
	void		srq_enable(int srq_interrupts_on = TRUE)
	{	sim_srq_enabled = srq_interrupts_on;
		ioctl();
	}
	void		timeout(eVt_time time = 1.0)
	{	timeout_time = time;
		sim_read().set_long_delay_max(time);
	}
	void		untalk_unlisten()
	{	ioctl();
	}
	int 		valid() 		{ if (!object_ok) { status = gpib_object_not_valid; } return object_ok; }
	void		EnableDebug() 	{ }
	void		Display() 		{ }
	int 		GetConfig(int /*address*/, int /*option*/)	{ return 0; }

	// special functions
	void		interface_clear() { ioctl(); }
	int 		check_lines(int lines) { return check_lines(0, lines); }
	int 		check_lines(int /*board*/, int lines) { return lines; }
	boolean 	is_listening(int /*address*/) { return TRUE; }
	boolean		is_listening()
	{	return is_listening(address());
	}
	int 		board_number()	const { return 0; }
	int 		board_number(const char* /*board_name*/) { return 0; }
	void		reset() 		{ }

	virtual void	DebugDump(ostream& ost = cerr, int indent = 0)
	{	dump(ost, indent);
	}

	int 		get_fd()
	{	return GPIB_DUMMY_FD; // !!! problem: no get_fd in the base class?
	}

	// generalized sim receive data cover functions
	void		sim_set_recv_str(const char* s) { sim_set_listen(s); }
	void		sim_set_recv_chr(char c)		{ sim_set_poll(c); }
	// Set the read & poll data.
	void		sim_set_listen(const char* s) 	{ sim_set_read_str(s); }
	void		sim_set_poll(char c) 			{ sim_poll_data = c; }
	// EIM: Call the ExtIntfInput function.
	void		sim_eim_callback(ProgramControl* program, int event = 0)
	{	if (callback) { static_cast<evm_BaseExtIntfMethod*>(callback)->ExtIntfInput(program, eVt_gpib_base::head, get_fd(), event); }
	}
	// Calls the ExtIntfInput function via interrupt.
	void		sim_eim_irq();
	// Set the poll data for EIMs. Calls the ExtIntfInput via interrupt.
	void		sim_eim_input(char c)
	{	sim_set_poll(c);
		if (sim_srq_enabled) { sim_eim_irq(); }
	}
	// Calls the ExtIntfInput via interrupt.
	void		sim_eim_input()
	{	if (sim_srq_enabled) { sim_eim_irq(); }
	}
	// Set the poll data for EIMs. Calls the ExtIntfInput function directly.
	void		sim_eim_input(ProgramControl* program, char c, int event = 0)
	{	sim_set_poll(c);
		if (sim_srq_enabled) { sim_eim_callback(program, event); }
	}
	// Calls the ExtIntfInput function directly.
	void		sim_eim_input(ProgramControl* program, int event = 0)
	{	if (sim_srq_enabled) { sim_eim_input(program, sim_poll_data, event); }
	}

	void		sim_config(CfgProfile& cfg, const char* section = "Simulation")
	{
		sim_io::sim_config(cfg, section);
	}

private:
	// implement dummies of functions declared pure virtual in base class
	virtual int 		invalid_address	  (int /*address*/) { return 0; }
	virtual int 		wait_for_gpib  	  (unsigned32 /*reg_name*/, unsigned8 /*bit_mask*/, unsigned8& /*reg_data*/) { return 0; }
	virtual void		write_byte 		  (unsigned32 /*name*/, int /*instance*/, unsigned8 /*value*/) {}
	virtual unsigned8	read_byte 		  (unsigned32 /*name*/, int /*instance*/) { return 0; }
	virtual int 	 	create_global_support() { return 0; }

	char		sim_poll_data;
	int 		sim_srq_enabled;
	int 		sim_remote_enabled;
	void		*callback;
};	// eVt_gpib_sim
#endif // INCL_SIM



/*****************************************************************************
* *** eVt_gpib_log ***
*
*	This class is a useful cover for the eVt_gpib class providing logging
*	capability so that all I/O data can be seen on a stream. Also, there
*	are simulation capbilities for module testing. These allow the desired
*	listen and poll data to be set. This makes the testing code an addition
*	to the production code which is a good design practice.
*	Use the lout() functions to set/get the I/O log stream.
*	In addition to I/O logging, other functions that affect the I/O are
*	logged by name and arguments.
*
*	See eVt_gpib_sim & sim_io for information on simulation.
*
*	It's possible to switch between a real port and simulation on the fly.
*
*	Constructor calls load_config() to possibly load a default config file.
*	It uses the file name specified in the environment variable defined by the
*	constant STR_ENVIRON_DEFAULT_CFG_FILE_NAME or else a default name specified
*	by the constant STR_DEFAULT_DEFAULT_CFG_FILE_NAME. If the file exists it is
*	used to configure the class w/o need of the module using it having any
*	configuration code for the extended functionality (logging and simulation).
*	See load_config notes below.
*
*	Limitations:
*
*
* *** eVt_gpib_log::config ***
*
*  DESCRIPTION:
*	Configures/initalizes the GPIB port communication object. Can be called
*	again after initialization to change settings.
*	Accepts a configuration string of the following format:
*		"<address>,<eos>,<timeout>" (white-space ignored)
*		where:
*			<address>= GPIB address
*			<eos>    = EOS character
*			<timeout>= timeout in seconds
*		Parameters may be defaulted by leaving them out of the string. In
*		that case the comma for the prameter in question must still be
*		present. Sample string: ",,2.5". Upper or lower case is OK.
*	If there are errors parsing the strings the error message will indicate
*	which was the first offending parameter.
*
* *** eVt_gpib_log::load_config ***
*
*  DESCRIPTION:
*	Configures the communications object using settings read from a config file.
*	This routine will configure the extended functions of the class including
*	logging and simulation. Loads simulation settings from [<section>.simulation]
*	section and some general settings from [general] section of config file.
*	Settings:
*		[general]
*			redirect_stdout = <string> file path to receive cout/stdout output
*			redirect_stderr = <string> file path to receive cerr/stderr output
*		[<section>]
*		log_enable = <boolean>
*		log_prefix = <string> prefixed to all log messages
*		log_stream = <string> cout/stdout,cerr/stderr,clog/stdlog,<file path>
*		config = <string> argument to the config() function
*		simulate = <boolean> if true, do simulation
*		do_dump = <boolean> if true, dump class variables to log stream
*		[<section>.simulation]
*			many simulation settings (see sim_util module (sim_io class))
*	Returns true if the file is found.
*****************************************************************************/
class eVt_gpib_log : public eVt_gpib_base, public io_log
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
#ifdef  LOG_FUNCA1
#	undef  LOG_FUNCA1
#endif
#ifdef  LOG_FUNC3
#	undef  LOG_FUNC3
#endif
#define LOG_FUNC(nm)			if (log_is_enabled()) lout_prefix() << (nm) << "()\n"
#define LOG_FUNCA(nm)			if (log_is_enabled()) lout_prefix() << address() << ":" << (nm) << "()\n"
#define LOG_FUNC1(nm,a)			if (log_is_enabled()) lout_prefix() << (nm) << "(" << (a) << ")\n"
#define LOG_FUNCA1(nm,a)		if (log_is_enabled()) lout_prefix() << address() << ":" << (nm) << "(" << (a) << ")\n"
#define LOG_FUNC3(nm,a,b,c) 	if (log_is_enabled()) lout_prefix() << (nm) << "(" << (a) << ", " << (b) << ", " << (c) << ")\n"
public:
	enum { MAX_ERR_MSG_LEN = 100 };

	eVt_gpib_log(int number = eV_gpib_ph_bus, int address = 1, int head_num = 1, void *method = NULL);
	virtual ~eVt_gpib_log();

	// Override base class functions to provide logging
	void		command(const char* data, int data_len = 0)
	{	gpib()->command(data, data_len);
		loc_log_send(address(), data, data_len, "ATN");
	}
	void		get_data(char* data, int& data_len, int max_data_len = 0, int eoi_end = FALSE)
	{	gpib()->get_data(data, data_len, max_data_len, eoi_end);
		loc_log_recv(address(), data, data_len);
	}
	void		listen(int address, char* data, int& data_len, int max_data_len = 0, int eoi_end = FALSE)
	{	gpib()->listen(address, data, data_len, max_data_len, eoi_end);
		loc_log_recv(address, data, data_len);
	}
	void		listen(char* data, int& data_len, int max_data_len = 0, int eoi_end = FALSE)
	{	gpib()->listen(data, data_len, max_data_len, eoi_end);
		loc_log_recv(address(), data, data_len);
	}
	void		send_data(const char* data, int data_len = 0, int eoi_end = FALSE)
	{	gpib()->send_data(data, data_len, eoi_end);
		loc_log_send(address(), data, data_len, eoi_end);
	}
	int 		serial_poll(int address, char& sp_status)
	{	int rtn = gpib()->serial_poll(address, sp_status);
		log_sp(address, sp_status);
		return rtn;
	}
	int 		serial_poll(char& sp_status)
	{	int rtn = gpib()->serial_poll(sp_status);
		log_sp(address(), sp_status);
		return rtn;
	}
	int 		single_serial_poll(int address, char& sp_status)
	{	int rtn = gpib()->single_serial_poll(address, sp_status);
		log_sp(address, sp_status);
		return rtn;
	}
	int 		single_serial_poll(char& sp_status)
	{	int rtn = gpib()->single_serial_poll(sp_status);
		log_sp(address(), sp_status);
		return rtn;
	}
	void		talk(int address, const char* data, int data_len = 0, int eoi_end = FALSE)
	{	gpib()->talk(address, data, data_len, eoi_end);
		loc_log_send(address, data, data_len, eoi_end);
	}
	void		talk(const char* data, int data_len = 0, int eoi_end = FALSE)
	{	gpib()->talk(data, data_len, eoi_end);
		loc_log_send(address(), data, data_len, eoi_end);
	}

	// covers for unsigned length paramters
	void		command(const char* data, size_t data_len = 0)
	{	command(data, static_cast<int>(data_len));
	}
	void		get_data(char* data, size_t* data_len, size_t max_data_len = 0, int eoi_end = FALSE)
	{	int len = 0;
		get_data(data, len, static_cast<int>(max_data_len), eoi_end);
		*data_len = static_cast<size_t>(len);
	}
	void		listen(int address, char* data, size_t* data_len, size_t max_data_len = 0, int eoi_end = FALSE)
	{	int len = 0;
		listen(address, data, len, static_cast<int>(max_data_len), eoi_end);
		*data_len = static_cast<size_t>(len);
	}
	void		listen(char* data, size_t* data_len, size_t max_data_len = 0, int eoi_end = FALSE)
	{	int len = 0;
		listen(data, len, static_cast<int>(max_data_len), eoi_end);
		*data_len = static_cast<size_t>(len);
	}
	void		send_data(const char* data, size_t data_len = 0, int eoi_end = FALSE)
	{	send_data(data, static_cast<int>(data_len), eoi_end);
	}
	// more cover functions; non I/O related ones don't log
	virtual void	DebugDump(FILE *fout = stderr, int indent = 0);
	int 		address() const	{ return gpib()->address(); }
	void		configure_for_listen(int address)
	{	LOG_FUNC1("configure_for_listen", address);
		gpib()->configure_for_listen(address);
	}
	void		configure_for_listen()
	{	LOG_FUNCA("configure_for_listen");
		gpib()->configure_for_listen();
	}
	void		configure_for_talk(int address)
	{	LOG_FUNC1("configure_for_talk", address);
		gpib()->configure_for_talk(address);
	}
	void		configure_for_talk()
	{	LOG_FUNCA("configure_for_talk");
		gpib()->configure_for_talk();
	}
	void		eos_character(char eos_char = '\n')
	{	LOG_FUNCA1("eos_character", ChrToStr(eos_char));
		end_of_string_char = eos_char; // local copy because there is no query in eVt_gpib_base
#		ifdef INCL_SIM
		pgpib_sim->eos_character(eos_char);
#		endif
		if (pgpib_hdw) { pgpib_hdw->eos_character(eos_char); }
	}
	int 		error(int& code, char* text, int clear = FALSE); // DANGEROUS!! no buf size param
	boolean 	error(int& code, const char*& text, boolean clear = FALSE); // preferred
	int			initialize(int my_address = 0, char eos_char = '\n', eVt_time time = 1.0);
	int 		number() const	{ return gpib()->number(); }
	void		remote_enable(int remote_enable_on = TRUE)
	{	LOG_FUNC1("remote_enable", BooleanStr(remote_enable_on));
		gpib()->remote_enable(remote_enable_on);
	}
	void		set_address(int address = 1)
	{	LOG_FUNC1("set_address", address);
#		ifdef INCL_SIM
		pgpib_sim->set_address(address);
#		endif
		if (pgpib_hdw) { pgpib_hdw->set_address(address); }
	}
	void		timeout(eVt_time time = 1.0)
	{
#		ifdef INCL_SIM
		pgpib_sim->timeout(time);
#		endif
		if (pgpib_hdw) { pgpib_hdw->timeout(time); }
	}
	void		untalk_unlisten()
	{	LOG_FUNC("untalk_unlisten");
		gpib()->untalk_unlisten();
	}
	int 		valid() 		{ return pgpib ? pgpib->valid() : FALSE; }
	void		EnableDebug() 	{ gpib()->EnableDebug(); }
	void		Display() 		{ gpib()->Display(); }
	int 		GetConfig(int address, int option)	{ return gpib()->GetConfig(address, option); }

	// special functions
	eVt_gpib_base	*gpib() { ASSERT(pgpib != NULL); return pgpib; }
	const eVt_gpib_base	*gpib() const { ASSERT(pgpib != NULL); return pgpib; }
	boolean 	config(const char* cfg_str);
	const char* config_error() const { return cfg_err_type; }
	int 		get_fd()
	{	return GPIB_DUMMY_FD; // !!! problem: no get_fd in the base class?
	}
	char		get_eos_character() const { return end_of_string_char; }
	void		interface_clear()
	{	LOG_FUNC("interface_clear");
#		ifdef INTERFACE_CLEAR_ACCESSIBLE
		if (gpib()->valid()) { gpib()->interface_clear(); }
#		else
		DBG_MSG("interface_clear() inaccessible");
#		endif
	}
	int 		check_lines(int lines);
	int 		check_lines(int board, int lines);
	boolean 	is_listening(int address);
	boolean		is_listening()
	{	return is_listening(address());
	}
	int 		board_number() const;
	int 		board_number(const char* board_name);
	void		reset();

#ifdef INCL_SIM
	eVt_gpib_sim	*sim() { ASSERT(pgpib_sim != NULL); return pgpib_sim; }
#endif
	boolean		is_hardware_available() const;
	boolean		is_simulate_available() const;
	void		simulate(boolean yn)
	{
#		ifdef INCL_SIM
		if (yn) { pgpib = pgpib_sim; DBG_MSG("Simulate"); }
		else    { pgpib = pgpib_hdw; DBG_MSG("Hardware"); }
#		endif
	}
	boolean		simulate() const
	{
#		ifdef INCL_SIM
		return pgpib == pgpib_sim ? TRUE : FALSE;
#		else
		return FALSE;
#		endif
	}
	void		hardware(boolean yn)	{ simulate(yn ? FALSE : TRUE); }
	boolean		hardware() const		{ return simulate() ? FALSE : TRUE; }
	boolean		load_config(const char* cfg_file, const char* section = "eVt_gpib");
	void		sim_config(CfgProfile& cfg, const char* section = "Simulation")
	{
#		ifdef INCL_SIM
		if (pgpib_sim) { pgpib_sim->sim_config(cfg, section); }
#		endif
	}

	// local logging functions
	//		inlines for speed efficiency when logging is off
	void		loc_log_send(int address, const char* data, int data_len, const char* cline)
	{	if (log_is_enabled()) { _loc_log_send(address, data, data_len, cline); }
	}
	void		loc_log_send(int address, const char* data, int data_len, int eoi_end)
	{	if (log_is_enabled()) { _loc_log_send(address, data, data_len, eoi_end ? "EOI" : 0); }
	}
	void		loc_log_recv(int address, const char* data, int data_len)
	{	if (log_is_enabled()) { _loc_log_recv(address, data, data_len); }
	}
	void		log_sp(int address, char sp_status)
	{	if (log_is_enabled()) { _log_sp(address, sp_status); }
	}
	//		the actual logging functions - local ones that call io_log fn's due to special formatting.
	void		_loc_log_send(int addr, const char* data, int data_len, const char* cline);
	void		_loc_log_recv(int addr, const char* data, int data_len);
	void		_log_sp(int addr, char sp_status);

	// debug
//	virtual void	dump(ostream& ost = cerr, int indent = 0);
	virtual void	DebugDump(ostream& ost = cerr, int indent = 0)
	{	dump(ost, indent);
	}

private:
	// implement dummies of functions declared pure virtual in base class
	virtual int 		invalid_address	  (int /*address*/) { return 0; }
	virtual int 		wait_for_gpib  	  (unsigned32 /*reg_name*/, unsigned8 /*bit_mask*/, unsigned8& /*reg_data*/) { return 0; }
	virtual void		write_byte 		  (unsigned32 /*name*/, int /*instance*/, unsigned8 /*value*/) {}
	virtual unsigned8	read_byte 		  (unsigned32 /*name*/, int /*instance*/) { return 0; }
	virtual int 	 	create_global_support() { return 0; }

	// data
	eVt_gpib_base	*pgpib;
	eVt_gpib_base	*pgpib_hdw;
#ifdef INCL_SIM
	eVt_gpib_sim	*pgpib_sim;
#endif
	const char*		cfg_err_type;
	zstr			error_str;
}; // eVt_gpib_log

inline ostream& operator<<(ostream& ost, const eVt_gpib_log& obj)
{	return ost << "eVt_serial_log: " << (obj.simulate() ? "simulate" : "hardware");
}



#ifdef NEVER
/*****************************************************************************
* *** eVt_phif_sim ***
*
*	Simulates the PHIF interface.
*
*	Limitations:
*	!!! INCOMPLETE - DO NOT USE!!!
*****************************************************************************/
#ifdef INCL_SIM
class eVt_phif_sim: public eVt_phif
{
public:
	eVt_phif_sim(int port_number = 0, int category_modulo = 32, int head = 1, void *method = NULL);
	virtual ~eVt_phif_sim() {}

	virtual void DebugDump(FILE *fout = stderr, int indent = 0);
	boolean 	error(int& code, char* text, boolean clear = FALSE);
	boolean 	get_input_event(int hwid, eVt_phif_input_event& input_event)
	{
	}
	boolean 	input_pending(boolean& inputs_available)
	{
	}
	boolean 	initialize()
	{	object_ok = open();
		DBG_VAL(object_ok);
		return object_ok;
	}
	boolean 	send_category(const int16 data)
	{	return write(static_cast<char>(data)); // dummy write just for simulated errors
	}
	boolean 	valid()
	{	return object_ok;
	}
	void		send_phif_start(int head)
	{	write(static_cast<char>(head)); // dummy write just for simulated errors
	}

	virtual void dump(ostream& ost = cerr, int indent = 0);

private:
		eVt_phif_sim(eVt_phif_sim&)  {}	// no default copy constructor
		operator=(eVt_phif_sim&)     {} // no default copy operator
	void*			phif_support;  			// Pointer to PHIF support object
	int 			phif_number; 			// PHIF controller number for this object
	int 			category_modulus;		// Modulus for category values
	boolean 		object_ok; 				// Object is valid
	void*			callback;  				// Pointer to callback function
	int 			head_number; 			// test head number for this object
};	// eVt_phif_sim
#endif



/*****************************************************************************
* *** eVt_phif_log ***
*
*	Provides I/O logging capability for the parallel interface so that all I/O
*	data can be seen on a stream.
*****************************************************************************/
class eVt_phif_log: public eVt_phif
{
public:
	eVt_phif_log(int port_number = 0, int category_modulo = 32, int head = 1, void *method = NULL);  // Primary constructor.
	virtual ~eVt_phif_log();
	virtual void	DebugDump(FILE *fout = stderr, int indent = 0);
	boolean 		error(int& code, char* text, boolean clear = FALSE);
	boolean 		get_input_event(int hwid, eVt_phif_input_event& input_event);
	boolean 		input_pending(boolean& inputs_available);
	boolean 		initialize();
	boolean 		send_category(const int16 data);
	boolean 		valid();
	void			send_phif_start(int head);

private:
	eVt_phif_log(eVt_phif_log&)  {}	// no default copy constructor
	operator=(eVt_phif_log&)     {} // no default copy operator
	void*			phif_support;  				    // Pointer to PHIF support object
	int 			phif_number; 					// PHIF controller number for this object
	int 			category_modulus;				// Modulus for category values
	boolean 		object_ok; 					    // Object is valid
};	// eVt_phif_log

inline ostream& operator<<(ostream& ost, const eVt_phif_log& obj)
{	return ost << "eVt_phif_log: " << (obj.simulate() ? "simulate" : "hardware");
}

#endif // NEVER



#endif	// _IO_UTIL_HXX_



/*                                     ////
                                      |. .|
                                     <| ^ |>
                                     (  -  )
                               ooo   -------   ooo
********************************************************************************/

