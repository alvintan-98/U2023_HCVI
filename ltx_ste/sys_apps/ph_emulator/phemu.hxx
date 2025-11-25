/*****************************************************************************************

  Module : phemu.hxx
  Purpose: Prober/Handler/Instrument emulator program that responds to messages received.
           Supports GPIB and serial ports.

  Formatting:
  	Tabs set at 4 columns.

  History:
  	See phemu.cxx file.

*****************************************************************************************/

#include <wafer_sim.hxx>
#include <event_timeout.hxx>
#include <auto_response.hxx>
#include <termios.h>
#include "gen_io_util.hxx"

using std::endl;
using std::cerr;

// MISC

enum
{
	DEC_BASE = 10,
	HEX_BASE = 16
};


inline const char* yes_no(bool yn) { return yn ? "YES" : "NO"; }


struct text_lookup_entry
{
	int 		code;
	const char* text;
};

struct gpib_timeout_lookup_entry
{
	int 		code;
	float 		time;
};

struct baud_lookup_entry
{
	speed_t		code;
	signed int 		baud;
};



class status_report
{
public:
	enum
	{
		STATUS_BUF_SIZE = 100
	};
	status_report()
	{	status_buf[0] = '\0';
	}
	// looks up a string in table that matches the specified code
	const char*	error_text(int code, text_lookup_entry* tbl);
	// builds a string of status text based on status bits set in code
	const char*	status_text(int code, text_lookup_entry* tbl);
private:
	char status_buf[STATUS_BUF_SIZE];
};



// io port classes constant values
const char	DFLT_PORT_DEV_NAME[]  	= "unnamed"; // not used to open a device
const char	DFLT_DUMMY_DEV_NAME[]  	= "dummy";   // not used to open a device
const char	DFLT_STDIO_DEV_NAME[]  	= "stdio";   // not used to open a device
const char	DFLT_GPIB_DEV_NAME[]  	= "gpib0";
const char	DFLT_SERIAL_DEV_NAME[]	= "/dev/term/a";
const char	DFLT_EOS 		= '\n';
// status enumeration
enum
{
	INIT,
	SUCCESS,
	BUSY,
	ERROR,
	TIMEOUT,
	SERVICE_REQ,
	POLLED,
	INTERRUPT
};



// pure abstract base class (add no data or non-pure functions)
class io_port_base
{
public:
	virtual 				~io_port_base() {}
	virtual void			config(const char* options) = 0;
	virtual bool 			open() = 0;
	virtual bool 			close() = 0;
	virtual bool 			read() = 0;
	virtual bool 			write(const char* str, size_t length) = 0;
	virtual bool 			wait() = 0;
	virtual bool 			special_response(const char* str) = 0;
	virtual const char*		read_msg() const = 0;
	virtual void 			print_status() = 0;
	virtual void 			print_config() = 0;
	virtual int				error(const char* context, int code) = 0;
	virtual int 			status() const = 0;
	virtual bool 			status(int code) = 0;
	virtual void			set_io_timeout_s(float secs) = 0;
	virtual void			dump(ostream& ost, int indent) = 0;
	virtual int 			io_handle() const = 0;
};



// abstract common variable container class
class io_port: public io_port_base
{
public:
					io_port(const char* name);
	virtual 		~io_port() {}
	enum
	{
		MAX_MSG_LEN = 1023
	};

	int 			status() const { return status_code; }
	bool 			status(int code)
	{	status_code = code;
		return code == SUCCESS ? TRUE : FALSE;
	}

	void			set_enable_log(bool yn) 		{ log.log_enable(yn); }
	void			set_dev_name(const char* s) 	{ dev_name = s; }
	void			set_eos_char(char c) 			{ eos_char = c; }
	void			set_rd_buf(const char* s)		{ ASSERT(strlen(s) <= MAX_MSG_LEN); strcpy(rd_buf, s); }
	virtual void	dump(ostream& ost = cerr, int indent = 0);
	virtual int 	io_handle() const { return 1; }

protected:
	// command line option variables
	const char  	*dev_name;
	char 			eos_char;
	// others
	int 			status_code;
	char 			rd_buf[MAX_MSG_LEN+1];
	io_log			log;
}; // io_port



// dummy io_port implementation
class io_dummy: public io_port
{
public:
					io_dummy(const char* name = DFLT_DUMMY_DEV_NAME) : io_port(name)
	{	status(SUCCESS);
	}
	virtual 		~io_dummy()		{ close(); }
	void			config(const char*) {}
	bool 			open()  { return TRUE; }
	bool 			close() { return TRUE; }
	bool 			read()  { return TRUE; }
	bool 			write(const char* str, size_t)
	{	log.log_send(str);
		log.log_stby();
		return TRUE;
	}
	bool 			wait()  { return TRUE; }
	bool 			special_response(const char*)  { return TRUE; }
	const char*		read_msg() const { return rd_buf; }
	void 			print_status() {}
	void 			print_config()
	{	cerr << "dummy I/O" << endl;
	}
	int				error(const char*, int) { return 0; }
	void			set_io_timeout_s(float) {}
	virtual void	dump(ostream& ost, int indent)
	{
		DUMP_BEGIN(ost, indent, "io_dummy");
		DUMP_BASE(io_port);
		DUMP_END();
	}
	int 			io_handle() const { return 1; }
}; // io_dummy



// stdio io_port implementation
class io_stdio: public io_port
{
public:
					io_stdio(const char* name = DFLT_STDIO_DEV_NAME) : io_port(name)
	{	io_timeout_s = 0.0;
		status(SUCCESS);
	}
	virtual 		~io_stdio()		{ close(); }
	void			config(const char*) {}
	bool 			open()  { return TRUE; }
	bool 			close() { return TRUE; }
	bool 			read();
	bool 			write(const char* str, size_t);
	bool 			wait() { return read(); }
	bool 			special_response(const char* str);
	const char*		read_msg() const { return rd_buf; }
	void 			print_status()
	{	cerr << "stdio status OK" << endl;
	}
	void 			print_config()
	{	cerr << "stdio streams" << endl;
	}
	int				error(const char* context, int code = 0);
	void			set_io_timeout_s(float secs) 	{ io_timeout_s = secs; }
	virtual void	dump(ostream& ost, int indent)
	{
		DUMP_BEGIN(ost, indent, "io_stdio");
		DUMP_BASE(io_port);
		DUMP_END();
	}
	int 			io_handle() const { return 1; }

private:
	double			io_timeout_s;
}; // io_stdio



// GPIB io_port implementation
class io_gpib: public io_port
{
public:
	enum
	{
		PROT_NONE 		= 0,
		PROT_AEOS 		= 0x01, // automatically append EOS char
		PROT_REOS 		= 0x02, // terminate reads with EOS char
		PROT_XEOS 		= 0x04, // terminate writes with EOS char (assert EOI w/ EOS)
		PROT_EOI 		= 0x08, // assert EOI at end of write (w/ or w/o EOS)
		PROT_EOS 		= PROT_AEOS | PROT_REOS | PROT_XEOS,
		PROT_ACRLF 		= 0x10, // append terminating CR/LF
		PROT_RCRLF 		= 0x20, // strip terminating CR/LF
		PROT_CRLF 		= PROT_ACRLF | PROT_RCRLF,
		DFLT_PROTOCOL 	= PROT_REOS | PROT_EOI,
		DFLT_PRIADDR 	= 0,	// default for board gpib0
		DFLT_PRIADDR_ALT= 1,	// default for board gpib1
		DFLT_IBTIMEOUT 	= 13	// code for 10 seconds
	};

					io_gpib(const char* name = DFLT_GPIB_DEV_NAME);
	virtual 		~io_gpib()		{ close(); }
	void			config(const char* options);
	bool 			open();
	bool 			close();
	bool 			read();
	bool 			write(const char* str, size_t length);
	bool 			wait();
	bool 			poll(int base = HEX_BASE);
	bool 			special_response(const char* str);
	const char*		read_msg() const { return rd_buf; }
	void 			print_status();
	void 			print_config();
	int				error(const char* context, int code = 1);
	void			set_io_timeout_s(float secs) 	{ io_timeout_code = lookup_timeout(secs); }
	virtual void	dump(ostream& ost = cerr, int indent = 0);
	bool			is_dev() const { return (dev >= 0); }
	int 			io_handle() const { return is_dev() ? dev : brd; }

private:
	const char*		error_text(int code);
	const char*		status_text(int code);
	int				lookup_timeout(float secs);

	int 			brd;	// board descriptor
	int 			brd_id;	// board id
	int 			dev;	// device descriptor
	int 			dev_pad;// device primary address
	// option variables
	int 			pad;	// primary address
	int 			cic;	// controller in charge flag
	int 			protocol;
	signed int			io_timeout_code;
	signed int			srq_delay_ms;
	// others
	status_report	statrep;
}; // io_gpib



// serial io_port implementation
const float DFLT_P849_HNDSHK_TIMEOUT = 1.0;

class io_serial: public io_port
{
public:
	enum
	{
		PROT_NONE 		= 0,

		PROT_AEOS 		= 0x01, // automatically append EOS char
		PROT_REOS 		= 0x02, // terminate reads with EOS char
		PROT_EOS 		= PROT_AEOS | PROT_REOS,
		PROT_ACRLF 		= 0x10, // append terminating CR/LF
		PROT_RCRLF 		= 0x20, // strip terminating CR/LF
		PROT_CRLF 		= PROT_ACRLF | PROT_RCRLF,
		PROT_P849 		= 0x100, // P849 protocol: handshake+<STX>message<ETX>
		PROT_RTSCTS 	= 0x200, // RTS/CTS hardware flow control
		PROT_XONXOFF 	= 0x400, // XON/XOFF software flow control
		DFLT_PROTOCOL 	= PROT_EOS,
		DFLT_BAUD 		= 9600,
		DFLT_DATABITS 	= 8,
		DFLT_PARITY 	= 'N',
		DFLT_STOPBITS 	= 1,
		ENQ 			= 0x05,
		ACK 			= 0x06,
		NAK 			= 0x15,
		STX 			= 0x02,
		ETX 			= 0x03
	};

					io_serial(const char* name = DFLT_SERIAL_DEV_NAME);
	virtual 		~io_serial()	{ close(); }
	void			config(const char* options);
	bool 			open();
	bool 			close();
	bool 			read();
	bool 			write(const char* str, size_t length);
	bool 			wait() { return read(); }
	bool 			special_response(const char* str);
	const char*		read_msg() const { return rd_buf; }
	void 			print_status();
	void 			print_config();
	int				error(const char* context, int code = errno);
	void			set_io_timeout_s(float secs) 	{ io_timeout_s = secs; }
	virtual void	dump(ostream& ost = cerr, int indent = 0);
	int 			io_handle() const { return fd; }

	// io_serial-specific
	void			set_hs_timeout_s(float secs) 	{ hs_timeout_s = secs; }
	void			set_rd_timeout_s(float secs) 	{ rd_timeout_s = secs; }

private:
	speed_t 		baud_lookup(signed int baud_rate);
	bool 			read_char(char& c);
	bool 			read_some();
	bool			write_char(char data);
	bool			read_handshake();
	bool			write_handshake();
	int 			_read(char* pbuf, size_t bytes_to_read, signed int timeout);
	bool			_write(const char* data, size_t length);
	bool			flush();
	bool			is_open() const { return (bool)(fd >= 0); }

	int 			fd; 			// file descriptor
	zstr			rd_ahead;		// read ahead buffer
	// option variables
	int 			protocol;
	signed int 			baud;
	int 			data_bits;
	char 			parity;
	int 			stop_bits;
	double			io_timeout_s;	// I/O operations (system calls)
	double			hs_timeout_s;	// handshake
	double			rd_timeout_s;	// read
}; // io_serial



// Cover class to provide unified I/O object for different I/O types
class io_obj: public io_port_base
{
public:
	enum
	{
		IO_NONE,
		IO_GPIB,
		IO_SERIAL,
		IO_STDIO,
		IO_DUMMY
	};
					io_obj(const char* dev_name);
	virtual 		~io_obj()
	{	delete port; port = 0;
	}
	bool			create(const char* dev_name);
	bool			is_valid() const			{ return valid; }
	void			set_rd_buf(const char* s)	{ port->set_rd_buf(s); }
	void			set_eos_char(char eos_char)	{ port->set_eos_char(eos_char); }
	void			set_enable_log(bool yn) 	{ port->set_enable_log(yn); }

	// overrides of io_port_base
	void			config(const char* options) { port->config(options); }
	bool 			open()						{ return port->open(); }
	bool 			close()						{ return port->close(); }
	bool 			read()						{ return port->read(); }
	bool 			write(const char* str, size_t length)	{ return port->write(str, length); }
	bool 			wait()						{ return port->wait(); }
	bool 			special_response(const char* str)		{ return port->special_response(str); }
	const char*		read_msg() const			{ return port->read_msg(); }
	void 			print_status()				{ port->print_status(); }
	void 			print_config()				{ port->print_config(); }
	int				error(const char* context, int code)	{ return port->error(context, code); }
	bool			status(int code)			{ return port->status(code); }
	int				status() const				{ return port->status(); }
	void			set_io_timeout_s(float secs){ port->set_io_timeout_s(secs); }
	virtual void	dump(ostream& ost = cerr, int indent = 0);
	virtual int 	io_handle() const { return 1; }

private:
	io_obj() {} // no default instance

	io_port 		*port;
	bool			valid;
	int 			io_type;
}; // io_obj



// Class to encapsulate the entire program to provide variable sharing etc w/o
// using globals.
class main_body
{
public:
	main_body();
	~main_body() {}
	int 	main(int argc, char** argv);
	void	parse_cmd_line_args(int argc, char** argv);
	const char*	process_signals(const char* str);
	void 	process_special_response();
	void	process_directives(drand48_data& dDataBuf, drand48_data& lDataBuf);
	int 	process_alias_action(float timeout, drand48_data& dDataBuf);
	void	make_msg(zstr& out_buf, const char* format_str, drand48_data& dDataBuf, drand48_data& lDataBuf);
private:
	// command line arguments
	const char *dev_name;
	const char *dev_options;
	const char *resp_file;
	const char *wafermap_file;
	const char *wafer_index_file;
	char eos_char;
	float io_timeout_s;
	const char *debug_flags;
	bool enable_log, quit_flag, verbose_flag;
	bool quit_when_done, auto_mode, debug_mode;
	bool case_insens;
	// misc
	ofstream wmif;
	// loop
	bool force_end_lot;
	bool skip_read;		// skip initial read for startup, used also for GOTO directive
	bool skip_write;	// don't send message on I/O port (print or system command)
	bool invisible; 	// if TRUE dont save a copy of message in prev message buffer (set by INVISIBLE action directive)
	int jam_type, err_type; // for simulated jams and errors
	const char* match_str;  // initially look for an unsolicited startup response
	zstr match_str_buf;
	zstr on_nomatch_goto;
	zstr msg_buf, prev_recv_msg;
	io_obj *pio;
	auto_response ar;
	wafer_sim wm;
	ms_timer response_timeout;
}; // main_body




