/*****************************************************************************************

  Module : io_util.hxx
  Purpose: Utilities for doing I/O operations.

  History:
	Original - Michael Holman 1999.09.01

*****************************************************************************************/


#ifndef _IO_UTIL_HXX_ 
#define _IO_UTIL_HXX_ 

#include <tm_globals.hxx>
#include "debug_goodies.hxx"



/*****************************************************************************
* *** ChrToStr ***
*
*  DESCRIPTION:
*	Returns a string representation of the char input.
*	Multi-thread safe.
*****************************************************************************/
inline const char* ChrToStr(char chr)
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



/*****************************************************************************
* *** eVt_gpib_log ***
*
*	This class is a useful cover for the eVt_gpib class providing logging
*	capability so that all I/O data can be seen on CERR. In addition there
*	are simulation capbilities for module testing. These allow the desired
*	listen and poll data to be set. This makes the testing code an addition
*	to the production code which is a good design practice.
*	To use the debugging facility define macros such as this:
*		#ifdef DEBUG_TEST_SIM
*		#define GPIB_SIM_RECV(s)	gpib_port->set_sim_listen((s))
*		#define GPIB_SIM_POLL(c)	gpib_port->set_sim_poll((c))
*		#else
*		#define GPIB_SIM_RECV(s)
*		#define GPIB_SIM_POLL(c)
*		#endif
*	Then place the GPIB_SIM... function macro right before the production
*	code listen or serial_poll. The listen or poll will return the data
*	just set by the simulation function. This allows the testing of message
*	building and parsing code without being on a tester or having a handler.
*****************************************************************************/
class eVt_gpib_log : public eVt_gpib
{
public:
	eVt_gpib_log(int number = eV_gpib_ph_bus, int address = 1, int head = 1, void *method = NULL)
//#ifndef DEBUG_TEST_SIM
	: eVt_gpib(eV_gpib_ph_bus, address, head, method)
//#endif
	{	do_log = FALSE;
#ifdef DEBUG_TEST_SIM
		do_log = TRUE;
		_eos_char = '\n';
		sim_gpib_number = number;
		sim_default_addr = address;
		sim_listen_data = "NO SIM DATA"; // default data overridden by set_sim_listen
		sim_poll_data = '\0'; // default data overridden by set_sim_poll
#endif
	}
	~eVt_gpib_log() {}
	
	// Override base class functions to provide logging
	// Note: these functions are not virtual in the base class.
	void		get_data(char* data, int& data_len, int max_data_len = 0, int eoi_end = FALSE)
				{
#ifdef DEBUG_TEST_SIM
					sim_listen(data, data_len, max_data_len);
#else
					eVt_gpib::get_data(data, data_len, max_data_len, eoi_end);
#endif
					log_recv(address(), data, data_len);
				}

	void		listen(int address, char* data, int& data_len, int max_data_len = 0, int eoi_end = FALSE)
				{
#ifdef DEBUG_TEST_SIM
					sim_listen(data, data_len, max_data_len);
#else
					eVt_gpib::listen(address, data, data_len, max_data_len, eoi_end);
#endif
					log_recv(address, data, data_len);
				}

	void		listen(char* data, int& data_len, int max_data_len = 0, int eoi_end = FALSE)
				{
#ifdef DEBUG_TEST_SIM
					sim_listen(data, data_len, max_data_len);
#else
					eVt_gpib::listen(data, data_len, max_data_len, eoi_end);
#endif
					log_recv(address(), data, data_len);
				}

	void		send_data(const char* data, int data_len = 0, int eoi_end = FALSE)
				{
#ifndef DEBUG_TEST_SIM
					eVt_gpib::send_data(data, data_len, eoi_end);
#endif
					log_send(address(), data, data_len);
				}

	void		talk(int address, const char* data, int data_len, int eoi_end = ev_False )
				{
#ifndef DEBUG_TEST_SIM
					eVt_gpib::talk(address, data, data_len, eoi_end);
#endif
					log_send(address, data, data_len);
				}

	void		talk(const char* data, int data_len = 0, int eoi_end = ev_False )
				{
#ifndef DEBUG_TEST_SIM
					eVt_gpib::talk(data, data_len, eoi_end);
#endif
					log_send(address(), data, data_len);
				}

	void		command(const char* data, int data_len = 0)
				{
#ifndef DEBUG_TEST_SIM
					eVt_gpib::command(data, data_len);
#endif
					log_send(address(), data, data_len);
				}

	int 		serial_poll(int address, char& sp_status)
				{
#ifdef DEBUG_TEST_SIM
					int rtn = sim_serial_poll(sp_status);
#else
					int rtn = eVt_gpib::serial_poll(address, sp_status);
#endif
					log_sp(address, sp_status);
					return rtn;
				}

	int 		serial_poll(char& sp_status)
				{
#ifdef DEBUG_TEST_SIM
					int rtn = sim_serial_poll(sp_status);
#else
					int rtn = eVt_gpib::serial_poll(sp_status);
#endif
					log_sp(address(), sp_status);
					return rtn;
				}

	void		eos_character(char eos_char = '\n') { _eos_char = eos_char; eVt_gpib::eos_character(eos_char); }

#ifdef DEBUG_TEST_SIM
	void		set_sim_listen(const char* s) { sim_listen_data = s; }
	void		set_sim_poll(char c) { sim_poll_data = c; }
	void		sim_listen(char* data, int& data_len, int max_data_len)
				{
					data_len = strlen(sim_listen_data);
					if (max_data_len && data_len >= max_data_len) { data_len = max_data_len - 1; }
					strncpy(data, sim_listen_data, data_len);
					data[data_len] = '\0';
				}
	int 		sim_serial_poll(char& sp_status)
				{
					sp_status = sim_poll_data;
					return (sp_status & 0x40 ? TRUE : FALSE);
				}
	int 		initialize  		 (int my_address = 0, char eos_char = '\n', eVt_time time = 1.0)
				{	_eos_char = eos_char; sim_default_addr = my_address; return 1;
				}
	int 		address 			 (void) const { return sim_default_addr; }
	void		configure_for_listen (int address) {}
	void		configure_for_listen (void) {}
	void		configure_for_talk   (int address) {}
	void		configure_for_talk   (void) {}
	int 		number  			 (void) const { return sim_gpib_number; }
	void		remote_enable		 (int remote_enable_on = TRUE) {}
	void		set_address 		 (int address = 1) { sim_default_addr = address; }
	void		srq_enable  		 (int srq_interrupts_on = TRUE) { sim_srq_enabled = srq_interrupts_on; }
	void		srq_reinterrupt 	 () {}
	void		timeout 			 (eVt_time time = 1.0) {}
	void		untalk_unlisten 	 (void) {}
	int 		valid				 (void) { return 1; }
#else
	int 		initialize  		 (int my_address = 0, char eos_char = '\n', eVt_time time = 1.0)
				{	_eos_char = eos_char;
					return eVt_gpib::initialize(my_address, eos_char, time);
				}
#endif

	// logging functions
	void		enable_log(boolean enable = TRUE) { do_log = enable; }
	void		disable_log() { do_log = FALSE; }
	void		log_send(int address, const char* data, int data_len)
				{	if (!do_log) { return; }
					CERR << "GPIB:" << address << " << \"" << data << ChrToStr(_eos_char) << "\"\n";
				}
	void		log_recv(int address, const char* data, int data_len)
				{	if (!do_log) { return; }
					CERR << "GPIB:" << address << " >> \"" << data << "\"\n";
				}
	void		log_sp(int address, char sp_status)
				{	if (!do_log) { return; }
					CERR << "GPIB:" << address << " >> Poll=0x"
					     << hex << static_cast<int>(sp_status) << dec << endl;
				}
private:
	int 		do_log;
	char		_eos_char;	// local copy since eVt_gpib has no query for it
#ifdef DEBUG_TEST_SIM
	const char *sim_listen_data;
	char		sim_poll_data;
	int 		sim_gpib_number;
	int 		sim_default_addr;
	int 		sim_srq_enabled;
	char		sim_eos_char;
#endif
};



#endif	// _IO_UTIL_HXX_


