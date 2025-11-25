 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : sim_util.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:32
        PREVIOUS DELTA  : 05/04/06 12:28:10
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.sim_util.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  sim_util.hxx                     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     02/26/04    First release of sim_util at TI      ***/
/***  dvo   1.2     05/04/06    Linux compile updates                ***/
/***                                                                 ***/
/***********************************************************************/

/*****************************************************************************************

  Copyright (C) LTX Corp. 2000-2001 ALL RIGHTS RESERVED

  Module : sim_util.hxx
  Purpose: Utilities for simulation code.

  Tabs   : set at 4 places.

  History:
	2000.01.15 - Michael Holman
		-Original
	2001.05.14 - Michael Holman
		-Many changes for library 1.50.
		-Moved random number items to separate module.
		-Moved auto_response to separate module.
	2001.07.24 - Michael Holman
		-Fixed sim_io::get_rand_bad_char; was returning TRUE when no error.
		-Changed sim_io::get_rand_bad_char functions to use the sim_read
		 randomizer. Added a verbose debug message for the rand value.
		 Also a minor mod to get_rand_bad_char(char&) in the way it handles
		 the random char being equal to the existing data.
		-Fixed sim_io::read function that was not setting the chars read
		 argument to 0 when nothing was read.
	2001.07.30 - Michael Holman
		-Fixed the write functions in sim_io. They were appending to the simulated
		 read data when using full auto_response.
		-Some functions in sim_func_base were using the global rand_val functions
		 rather than those in randomizer.
	2001.12.05 - Michael Holman
		-Made rand_bad_char config file parameter for sim_io read accept escape strings to
		 specify the character (i.e. \0 == NUL).
		-Allow using config param rand_error_percent for rand_error_rate in sim_func_base.
		-Allow using config param long_delay_percent for long_delay_rate in sim_func_base.
		-Allow using config param rand_bad_char_rate for rand_bad_char_percent sim_io.
		-Added sim_bad_char_rate to sim_io; same as sim_bad_char_percent which remains.

Limitations:

******************************************************************************************
Sample configuration file for sim_io class:

[Simulation.I/O.general]
	error_enable = TRUE

[Simulation.I/O.model]
	# These are used for all the I/O sections. Override specific
	# entries in those sections as needed.
	error_enable = TRUE
	update_errno = TRUE
	fixed_errno = 0
	# rand errno min/max only used if fixed_errno is 0 & error list not set
	rand_errno_min = 1
	rand_errno_max = 151
	rand_error_rate(percent) = 1.0
	#rand_error_repeat = 0 # either this or min/max
	rand_error_repeat_min = 0
	rand_error_repeat_max = 2
	#norm_delay_us = 200 # either this or min/max
	norm_delay_min_us = 10
	norm_delay_max_us = 1000
	long_delay_rate(percent) = 1.0
	#long_delay_ms = 200 # either this or min/max
	long_delay_min_ms = 100
	long_delay_max_ms = 500
	non_blocking = FALSE

[Simulation.I/O.read]
	bad_char = \0
	bad_char_repeat = 0
	rand_bad_char_percent = 0.1
	long_delay_rate(percent) = 2.0
	long_delay_min_ms = 500
	long_delay_max_ms = 2000

[Simulation.I/O.write]
	long_delay_min_ms = 100
	long_delay_max_ms = 500

[Simulation.I/O.ioctl]

[Simulation.I/O.open]
	rand_error_repeat_min = 0
	rand_error_repeat_max = 1

[Simulation.I/O.close]
	rand_error_repeat = 0
	long_delay_rate(percent) = 0.0

[Simulation.I/O.nonio]
	update_errno = FALSE
	long_delay_rate(percent) = 0.0
*****************************************************************************************/


#if !defined (_SIM_UTIL_HXX_)
#define _SIM_UTIL_HXX_ 

#include <errno.h> 
#include <stdlib.h>
#include "std_globs.hxx"
#include "debug_goodies.hxx"
#include "event_timeout.hxx"
#include "cfg_profile.hxx"
#include "zstr.hxx"
#include "randomizer.hxx"


#if !defined (NO_INCL_AUTO_RESPONSE)
#	include "auto_response.hxx" // for full auto_response capability
#else
// dummy class when this complexity is not required
class auto_response
{
public:
	int				load_list(const char* /*file_name*/) { return 0; }
	int				add_list(const char* /*cfg_str*/) { return 0; }
	const char*		get_response(const char* /*mtch_str*/, size_t /*data_len*/, const char* dflt_val) { return dflt_val; }
	const char*		get_response(const char* /*mtch_str*/, const char* dflt_val) { return dflt_val; }
	const char*		get_response(char /*mtch_chr*/, const char* dflt_val) { return dflt_val; }
	const char*		get_response_str(const char* dflt_val = "") { return dflt_val; }
	boolean 		is_response()               const { return FALSE; }
	bool			is_loaded()                 const { return FALSE; }
	bool			is_special()                const { return FALSE; }
	bool			is_extra_special()          const { return FALSE; }
	bool			is_echo()                   const { return TRUE; }
	bool			is_verbose()               	const { return FALSE; }
	int				get_count()                 const { return 0; }
	void			init()                            { }
	void			init(ostream&)                    { }
	void			echo(bool)                        { }
	void			verbose(bool)               	  { }
	virtual void	dump(ostream& /*ost = cerr*/, int /*indent = 0*/) { }
	virtual void	DebugDump(FILE* /*fout = stderr*/, int /*indent = 0*/) { }
}; // auto_response

inline ostream& operator<<(ostream& ost, const auto_response&)
{	return ost << "auto_response dummy";
}
#endif // SIM_AUTO_RESPONSE



// -------------------------- RANDOM ERROR SIMULATION ---------------------------

// list of possible errors for I/O operations
const int errno_list_read[]  = { EAGAIN, EBADF, EBADMSG, EDEADLK, EFAULT, EINTR, EINVAL, EIO, EISDIR, ENOLCK,
						         ENOLINK, ENXIO, ESPIPE, 0 };
const int errno_list_write[] = { EAGAIN, EBADF, EDEADLK, EDQUOT, EFAULT, EFBIG, EINTR, EINVAL, EIO, ENOLCK,
						         ENOLINK, ENOSPC, ENOSR, ENXIO, EPIPE, ERANGE, ESPIPE, 0 };
const int errno_list_open[]  = { EACCES, EAGAIN, EDQUOT, EEXIST, EFAULT, EINTR, EIO, EISDIR, ELOOP, EMFILE, EMULTIHOP,
						         ENAMETOOLONG, ENFILE, ENOENT, ENOLINK, ENOMEM, ENOSPC, ENOSR, ENOTDIR, ENXIO, EROFS, 0 };
const int errno_list_close[] = { EBADF, EINTR, ENOLINK, EIO, 0 };
const int errno_list_ioctl[] = { EBADF, EINTR, ENOTTY, EFAULT, EINVAL, EIO, ENOLINK, ENXIO,
						         EBADMSG, EAGAIN, ENOSR, ERANGE, ETIME, EMFILE, EOVERFLOW, ENODATA, 0 };



/*****************************************************************************
* *** sim_func_base ***
*
*	This class provides error simulation for functions. It is intended for use
*	in testing error handling code. Create an instance for each function to be
*	simulated or a single instance could be used if individual error control is
*	not needed. Error codes are referred to as errno but this does not mean
*	that the class is restricted to simulating system calls. The global errno
*	value is NOT set by this class. It IS set by the derived sim_os_func class.
*	Use sim_os_func for simulating system calls. Use sim_func for other functions.
*
*	The class is self-configuring using the config() function with a
*	configuration file (uses the CfgProfile class). It does not change the
*	configuration file section, but simply looks for entries in the section that
*	the CfgProfile object is currently set to. Supports the following entries:
*		error_enable = <boolean>
*		update_errno = <boolean>
*		fixed_errno = <int>
*		# rand errno min/max only used if fixed_errno is 0 & error list not set
*		rand_errno_min = <int>
*		rand_errno_max = <int>
*		rand_error_rate = <floating point percent>
*		rand_error_percent = <floating point percent> # alias for above
*		rand_error_repeat = <int> # either this or the next two
*		rand_error_repeat_min = <int>
*		rand_error_repeat_max = <int>
*		norm_delay_us = <long> # either this or the next two
*		norm_delay_min_us = <long>
*		norm_delay_max_us = <long>
*		long_delay_rate = <floating point percent>
*		long_delay_percent = <floating point percent> #alias for above
*		long_delay_ms = <long> # either this or the next two
*		long_delay_min_ms = <long>
*		long_delay_max_ms = <long>
*		non_blocking = <boolean>
*
*	There are functions to set a given number of consecutive errors; or random
*	errors generating random error codes. Additionally, the error code can be
*	forced to a fixed value.
*
*	Simulated errors from this class can set the global errno.
*
*	Functions:
*	get_return - Used to get a return value based on the forced and random
*		error settings. It should be called by the function simulating a call
*		to a function. Returns good_rtn if no error or err_rtn if there is a
*		simulated error. Calls get_errno().
*	get_bool - Used to get a boolean return value based on the forced and random
*		error settings. It should be called by the function simulating a call
*		to a function. Returns TRUE if no error or FALSE if there is a simulated
*		error. Calls get_errno().
*	get_errno - Used to return an errno value based on the forced and random
*		error settings. It can be called by a function simulating a call to a
*		function but is normally used via get_return/get_bool.
*	delay - Sleeps for the normal, or randomly, the long delay time. It normally
*		returns 0 but if in non blocking mode and there is a long delay it will
*		return EAGAIN. It will then keep returning EAGAIN in subsequent calls
*		until the long delay time expires.
*	norm_sleep - Sleeps a random time in MICROseconds between the min/max times
*		set by set_norm_delay[min/max]. If min & max are the same then the delay
*		time is fixed. If they are 0 then there is no delay.
*	long_sleep - Sleeps a random time in MILLIseconds between the min/max times
*		set by set_long_delay[min/max]. If min & max are the same then the delay
*		time is fixed. If they are 0 then there is no delay.
*	seed_rand - Used to seed the random number generator. This is done
*		automatically by the constructor using the CPU clock ticks value and should
*		not normally be needed unless there is a need to recreate failure scenarios.
*	set_fail_flag - Use to pass a pointer to a flag to be used to indicate if there
*		was a simulated failure. This is cleared by a simulated success.
*	set_update_errno - If TRUE the global errno is written with the error code when
*		simulated failures occur.
*	set_fixed_errno - Sets a fixed errno to return on next get_return failure. Use
*		to force a value that needs to be specifically tested.
*	set_rand_error_rate - Used to set the percentage of operations that result
*		in an error.
*	set_rand_error_repeat[min/max] - Used to set the number of consecutive errors
*		once a random error event occurs.
*		If min/max values differ a random value is generated (min <= value <= max).
*	set_norm_delay[min/max] - Used to set the normal delay taken by get_errno_delay.
*		This is used to simulate the time taken by the function call.
*		If min/max values differ a random value is generated (min <= value <= max).
*	set_long_delay_rate - Used to set the percentage of operations that will
*		get the long delay instead of the normal delay. This is useful for simulating
*		time out errors on I/O reads for example.
*	set_long_delay[min/max] - Used to set the long delay taken by get_errno_delay.
*		This is used to simulate the worst case time taken by the function call.
*		If min/max values differ a random value is generated (min <= value <= max).
*	set_non_blocking - Sets non_blocking mode if TRUE. When in this mode the long
*		delay will not cause a sleep but will cause the get_errno function to return
*		an EAGAIN error code.
*	force_error - Force one or more failures in a row. See below.
*	clear_errors - Used to stop any errors or timeouts in progress.
*	config - Used to configure the parameters of the class using a text configuration
*		file. Call with a reference to a CfgProfile object having its section set
*		so that the configuration options for this class can be found there. See the
*		config function for the names of the config file entries.
*	set_error_list - Used to restrict possible error codes to those in the specified list.
*	dump - prints the names and values of all variables in the class to the specified stream.
*
*	Forced errors:
*		Use the force_error function to force one or more failures in a row.
*		If random failures are enabled at the same time then the actual number of
*		errors in a row could be more or less than specified.
*
*	When a simulated failure occurs a random or fixed error code (errno) is returned.
*		To set a fixed errno use set_fixed_errno or to have random error codes use
*		set_rand_errno. If a list of errnos has been set with set_error_list,
*		then when a random error occurs the errno will be one of those from the
*		list. Otherwise, a random errno is selected from the entire range of codes.
*
*	Limitations:
*****************************************************************************/
class sim_func_base
{
public:
	enum
	{
		MAX_LIST_SIZE = 200,
		MAX_ERRNO = ESTALE
	};
	sim_func_base();
	virtual ~sim_func_base() {}
	// --- functions to be used in simulation code ---
	// returns good_rtn if no error or err_rtn if there is a simulated error
	int get_return(int good_rtn = 0, int err_rtn = -1)
	{	return (get_errno() == 0) ? good_rtn : err_rtn;
	}
	boolean get_bool()
	{	return (get_errno() == 0) ? TRUE : FALSE;
	}
	// returns 0 if no error, or an error code and sets errno if there is a simulated error
	int get_errno();
	//	delay - Sleeps for the normal, or randomly, the long delay time. It normally
	//		returns 0 but if in non blocking mode and there is a long delay it will
	//		return EAGAIN. It will then keep returning EAGAIN in subsequent calls
	//		until the long delay time expires.
	// returns either code or EAGAIN if there is a long timeout in try again mode
	int delay(int code = 0);
	void norm_sleep()
	{	us_sleep(random.rand_val(norm_delay_min, norm_delay_max));
	}
	void long_sleep()
	{	ms_sleep(get_long_delay());
	}
	long get_long_delay()
	{	return random.rand_val(long_delay_min, long_delay_max);
	}

	// control functions
	void			force_error(int count = 1)				{ error_count = count; }
	void			force_long_delay(boolean yn)			{ long_delay_flag = yn; }
	void			clear_errors();
	void			seed_rand() 							{ random.seed_time(); }
	void			seed_rand(long seedval)					{ random.seed(seedval); }

	// configuration functions
	void			config(CfgProfile& cfg);
	void			set_randomizer(randomizer& rnd)			{ random = rnd; }
	int 			set_error_list(const int* list);
	void			set_fail_flag(boolean *pflag)			{ pfail_flag = pflag; }

	void			set_name(const char* s)					{ name = s; }
	void			set_error_enable(boolean yn)			{ error_enable = yn; }
	void			set_update_errno(boolean yn)			{ update_errno = yn; }
	void			set_fixed_errno(int code) 				{ fixed_errno = code; }
	void			set_rand_errno() 						{ fixed_errno = 0; }
	void			set_rand_errno(int minerr, int maxerr) 	{ fixed_errno = 0; errno_min = minerr; errno_max = maxerr; }
	void			set_rand_error_rate(double percent)		{ rand_error_rate = limit_percent(percent); }
	void			set_rand_error_repeat(int count)		{ rand_error_repeat_min = count; rand_error_repeat_max = count; } // fixed #
	void			set_rand_error_repeat(int minc, int maxc){ rand_error_repeat_min = minc; rand_error_repeat_max = maxc; }
	void			set_rand_error_repeat_min(int count)	{ rand_error_repeat_min = count; }
	void			set_rand_error_repeat_max(int count)	{ rand_error_repeat_max = count; }
	void			set_long_delay_rate(double percent)		{ long_delay_rate = limit_percent(percent); }

	void			set_norm_delay(long us)  	    		{ norm_delay_min = us; norm_delay_max = us; } // usec (fixed value)
	void			set_norm_delay(long min_us, long max_us){ norm_delay_min = min_us; norm_delay_max = max_us; } // usec
	void			set_norm_delay_min(long us)  	    	{ norm_delay_min = us; } // usec
	void			set_norm_delay_max(long us)  	    	{ norm_delay_max = us; } // usec

	void			set_long_delay(long ms) 				{ long_delay_min = ms; long_delay_max = ms; } // msec (fixed value)
	void			set_long_delay(long min_ms, long max_ms){ long_delay_min = min_ms; long_delay_max = max_ms; } // msec
	void			set_long_delay_min(long ms) 			{ long_delay_min = ms; } // msec
	void			set_long_delay_max(long ms) 			{ long_delay_max = ms; } // msec

	void			set_norm_delay(double s) 				{ set_norm_delay(sec_to_usec(s)); } // sec (fixed value)
	void			set_norm_delay(double min_s, double max_s){ set_norm_delay(sec_to_usec(min_s), sec_to_usec(max_s)); } // sec
	void			set_norm_delay_min(double s) 			{ set_norm_delay_min(sec_to_usec(s)); } // sec
	void			set_norm_delay_max(double s) 			{ set_norm_delay_max(sec_to_usec(s)); } // sec

	void			set_long_delay(double s) 				{ set_long_delay(sec_to_msec(s)); } // sec (fixed value)
	void			set_long_delay(double min_s, double max_s){ set_long_delay(sec_to_msec(min_s), sec_to_msec(max_s)); } // sec
	void			set_long_delay_min(double s) 			{ set_long_delay_min(sec_to_msec(s)); } // sec
	void			set_long_delay_max(double s) 			{ set_long_delay_max(sec_to_msec(s)); } // sec

	void			set_non_blocking(boolean yn) 			{ non_blocking = yn; }

	// queries
	const char*		get_name()        const					{ return name; }
	randomizer&		get_randomizer()						{ return random; }
	boolean			is_force_error()  const					{ return (boolean)(error_count > 0); }
	boolean			is_error_enable() const					{ return error_enable; }
	boolean			is_update_errno() const					{ return update_errno; }
	boolean			is_non_blocking() const					{ return non_blocking; }
	boolean			is_doing_try_again() const				{ return doing_try_again; }
	int 			get_error_count() const					{ return error_count; }
	int				get_fixed_errno() const 				{ return fixed_errno; }

	// misc
	virtual void	dump(ostream& ost = cerr, int indent = 0);
	virtual void	DebugDump(FILE *fout = stderr, int indent = 0) { dump(cerr, indent); }

private:
	zstr			name;
	boolean 		error_enable;
	boolean 		update_errno;
	boolean 		long_delay_flag;
	const int*		errno_list;
	int 			list_size;
	int 			fixed_errno;
	int 			errno_min, errno_max;
	int 			error_count;
	double 			rand_error_rate;
	int 			rand_error_repeat_min, rand_error_repeat_max;
	long			norm_delay_min, norm_delay_max;
	double 			long_delay_rate;
	long			long_delay_min, long_delay_max;
	boolean 		non_blocking, doing_try_again;
	boolean 		*pfail_flag;
	ms_timer		again_timer;
	randomizer		random;
}; // sim_func_base

inline ostream& operator<<(ostream& ost, const sim_func_base& obj)
{	return ost << "sim_io: " << obj.get_name();
}

class sim_os_func : public sim_func_base
{
public:
	sim_os_func()
	{	set_update_errno(TRUE);
	}
	virtual ~sim_os_func() {}
};

class sim_func : public sim_func_base
{
public:
	sim_func()
	{	set_update_errno(FALSE);
	}
	virtual ~sim_func() {}
};



/*****************************************************************************
* *** sim_io ***
*
*	There are simulated failure functions that allow testing of error handling
*	code. There are functions to set a given number of consecutive read, write
*	open, control etc. failures; or random failures generating random error
*	codes. Additionally, the error code can be forced to a given value.
*	The simulation capbilities are for module testing. These allow the desired
*	read data to be set. This makes the testing code an addition to the
*	production code which is a good design practice.
*	Simulated I/O failures from this class will set the global errno.
*	See sim_func_base class for more information. The sim_open()..sim_nonio()
*	functions return references to the sim_os_func objects.
*
*	The class is self-configuring using the sim_config() function with a
*	configuration file (uses the CfgProfile class). It will look for entries
*	in the specified section with subsection "I/O". So sim_config(mycfgfile, "Sim")
*	sets the section to, and looks for entries in: [Sim.I/O.<operation>]
*	(assuming subsection separator is '.') where operation is: model, read, write
*	open, close, ioctl, nonio. For each of these sub-sub-sections the
*	sim_func_base::config() function is called (see that class for info). The
*	entries from the model section are copied to all the others. Then, individual
*	settings can be overridded via specific entries. There are several
*	additional entries:
*		[<section>.I/O.read]
*		bad_char = <char>
*		bad_char_repeat = <int>
*		rand_bad_char_percent = <floating point percent>
*		[<section>.I/O.general]
*		error_enable = <boolean>
*		auto_response_file = <file name>
*	The error_enable setting is a master enable that turns all off if false, or
*	when true, allows individual error_enable settings in the various I/O sections.
*	If a response file is already loaded then it won't load the default (sim_io.sim)
*	when the auto_response_file entry is not present. If it is present then the
*	specified response file will be loaded (in addition to any prior loaded file).
*	The sim_config() function also sets up the standard error lists appropriatate
*	for functions.
*
*	Random errors:
*	sim_seed_rand is used to seed the random number generator. This is done
*		automatically by the constructor using the CPU clock ticks value and should
*		not normally be needed.
*	sim_set_rand_bad_char_percent is used for read operations to set the percentage
*		of read operations that will return a bad character. The bad character returned
*		is set by sim_set_bad_char (also affected by by sim_set_bad_read(char, int)).
*		Random bad characters are enabled by using sim_set_rand_bad_char (the default).
*		The number of bad characters received in a row is set by sim_set_bad_char_repeat.
*	sim_set_rand_fail_percent is used to set the percentage of operations of any kind
*		that result in a failure.
*
*	Forced errors:
*		Example of forcing one or more failures in a row:
*			sim_open.force_error()
*			sim_write.force_error(3)
*	Read bad character errors;
*			sim_set_bad_read(int count = 1)
*			sim_set_bad_read(char c, int count = 1) also sets the bad char
*
*	When a simulated failure occurs a random or fixed error code (errno) is returned.
*		See sim_func_base class for more.
*
*	Limitations:
*	The write functions always write the full amount requested when they
*	succeed.
*	The ioctl function does not support things like I_PEEK. It only returns
*	0 or -1 and does not look at additional args.
*	Does not necessarily pick the appropriate errno for the operation even
*	if the function specific lists are used. This is because the error codes
*	vary depending on, for example, open mode or ioctl function.
*****************************************************************************/
class sim_io
{
public:
					sim_io();
	virtual			~sim_io() {}
	
	enum
	{
		RAND_CHAR = -1
	};

	enum operation_type
	{
		SIM_MODEL,		// model for use in setting up others
		SIM_READ,
		SIM_WRITE,
		SIM_OPEN,
		SIM_CLOSE,
		SIM_IOCTL,
		SIM_NONIO,		// for non I/O related functions
		SIM_LISTSIZE	// end of list marker
	};

	// Unix covers
	ssize_t 		read(int /*fildes*/, void *buf, size_t nbyte)
					{	if (!sim_read().get_bool()) { return -1; }
						return static_cast<ssize_t>(sim_str.get(static_cast<char*>(buf), nbyte));
					}
	ssize_t 		pread(int /*fildes*/, void *buf, size_t nbyte, off_t offset)
					{	if (!sim_read().get_bool()) { return -1; }
						return static_cast<ssize_t>(sim_str.peek(static_cast<char*>(buf), nbyte, offset));
					}
	ssize_t 		write(int /*fildes*/, const void *buf, size_t nbyte);
	ssize_t 		pwrite(int /*fildes*/, const void *buf, size_t nbyte, off_t /*offset*/);
	int 			ioctl(int /*fildes*/, int /*request*/, /* arg */ ...)
					{	if (!sim_ioctl().get_bool()) { return -1; }
						return 0;
					}
	int 			open(const char* /*path*/, int /*oflag*/, /* mode_t mode */ ...)
					{	if (!sim_open().get_bool()) { return -1; }
						return 0;
					}
	int 			close(int /*fildes*/)
					{	if (!sim_close().get_bool()) { return -1; }
						return 0;
					}

	// read_char returns immediately (after sim_read_delay) unless the rand timeout is set then it will
	// keep returning false until the timeout delay is expired or until a read_flush clears the timer.
	boolean 		read(char& data);
	// read returns immediately (after sim_read_delay) unless a rand timeout occurs, in which case it
	// returns after the timeout delay is expired.
	boolean 		read(char* data, size_t max_data_len);
	boolean 		read(char* data, size_t* data_len, size_t max_data_len);
	boolean 		read(char* data, int max_data_len)
					{	return read(data, static_cast<size_t>(max_data_len));
					}
	boolean 		read(char* data, int* data_len, int max_data_len);
	boolean 		write(char data);
	boolean 		write(const char* data);
	boolean 		write(const char* data, size_t data_len);
	boolean 		write(const char* data, int data_len)
					{	return write(data, static_cast<size_t>(data_len));
					}
	boolean 		ioctl()     					{ return sim_ioctl().get_bool(); }
	boolean 		open()     						{ return sim_open().get_bool(); }
	boolean 		close()     					{ return sim_close().get_bool(); }
	boolean 		flush_read()
					{	sim_str.reset();
						sim_read().clear_errors();
						return sim_ioctl().get_bool();
					}
	boolean 		flush_write()
					{	sim_write().clear_errors();
						return sim_ioctl().get_bool();
					}

	// Returns TRUE and modifies data ONLY IF read errors are enabled and a random bad char
	// event occurs as controled by the sim_bad_char_percent parameter. The bad char will
	// either be a fixed one or a random one as determined by settings.
	boolean 		get_rand_bad_char(char& data);
	// Like above but picks a random position in buffer to modify IF there is a random bad char.
	boolean 		get_rand_bad_char(char* data, size_t data_len);

	// Simulation control:
	// ------------------
	boolean 		sim_is_fail()	const 			{ return sim_fail_flag; } // distinguish between real/sim fail
	void	 		sim_clear_fail() 				{ sim_fail_flag = FALSE; sim_err_code = 0; }
	// Simulated error text to be returned by error functions. If an error is set using the
	// sim_set_err function then that code and error text will be returned by the sim_get_err_code/text
	// functions otherwise the code and text are errno and the associated message.
	const char* 	sim_get_err_text() const
					{	return sim_err_code ? sim_err_text.str() : strerror(errno);
					}
	char* 			sim_get_err_text()	// not happy about this fn, but needed due to declarations in enVision hxx files
					{	return sim_err_code ? sim_err_text.ptr() : strerror(errno);
					}
	int 		 	sim_get_err_code()	const			{ return sim_err_code ? sim_err_code : errno; }
	void 			sim_set_err(int code, const zstr& s) { sim_err_code = code; sim_fail_flag = TRUE; sim_err_text = s; }
	void 			sim_set_err(int code, const char* s) { sim_err_code = code; sim_fail_flag = TRUE; sim_err_text = s; }
	void 			sim_set_err(int code)                { sim_err_code = code; sim_fail_flag = TRUE; sim_err_text = strerror(code); }
	// Seed all of the random number generators (one in each simulated function class).
	// If separate seeds are desired use sim_xxx.get_randomizer().seed_time()/seed(val).
	void			sim_seed_rand_time();
	void			sim_seed_rand(long seed_val);
	// Return the simulated io function object from the list. Use the object reference to
	// configure the simulated function (see sim_os_func class).
	sim_os_func&	sim_model()   					{ return sim_funcs[SIM_MODEL]; }
	sim_os_func&	sim_open()   					{ return sim_funcs[SIM_OPEN]; }
	sim_os_func&	sim_read()   					{ return sim_funcs[SIM_READ]; }
	sim_os_func&	sim_write()  					{ return sim_funcs[SIM_WRITE]; }
	sim_os_func&	sim_close()  					{ return sim_funcs[SIM_CLOSE]; }
	sim_os_func&	sim_ioctl()  					{ return sim_funcs[SIM_IOCTL]; }
	sim_os_func&	sim_nonio()  					{ return sim_funcs[SIM_NONIO]; }
	// These copy the model config to the specified simulated I/O function config.
	void			sim_copy_model(operation_type iofunc_idx);
	void			sim_copy_model(sim_os_func& iofunc);
	void			sim_copy_model_all();
	// These make settings for all simulated I/O functions
	void			sim_set_error_enable_all(boolean yn);
	void			sim_set_rand_error_rate_all(double percent);
	void			sim_set_rand_error_repeat_max_all(int count);
	// Iterators for the list of simulated I/O functions
	void			sim_list_start()
					{	iofunc_index = SIM_MODEL+1;
					}
	boolean			sim_list_done()
					{	return (iofunc_index < SIM_LISTSIZE) ? FALSE : TRUE;
					}
	void			sim_list_next()
					{	if (iofunc_index < SIM_LISTSIZE) { ++iofunc_index; }
					}
	sim_os_func&	sim_list_curr() // current
					{	return sim_funcs[iofunc_index];
					}
	int 			sim_list_type()
					{	return iofunc_index;
					}
	// Sets the sim I/O functions to use appropriate errno lists. These are lists of
	// errno values that the particular I/O functions could actually return.
	void			sim_set_std_error_lists();
	// read(): Simulated read data functions
	void			sim_clr_read_str()              { sim_str.reset(); }
	void			sim_set_read_str(const zstr& s) { sim_str = s; }
	void			sim_set_read_str(const char* s) { sim_str = s; }
	void			sim_set_read_chr(char c)        { sim_str = c; }
	void			sim_add_read_chr(char c)        { sim_str << c; }
	zstr&			sim_get_read_str()              { return sim_str; }
	const zstr&		sim_get_read_str() const        { return sim_str; }
	size_t			sim_get_read_len() const        { return sim_str.size(); }
	char			sim_peek_read_chr(size_t pos) const { return sim_str.at(pos); }
	// read(): Simulate a read of a bad character.
	void			sim_set_bad_read(int count = 1) 	{ sim_read_bad = count; }
	void			sim_set_bad_read(char c, int count = 1) { sim_read_bad = count; sim_bad_char = c; }
	void			sim_set_bad_char(char c) 			{ sim_bad_char = c; }
	void			sim_set_rand_bad_char() 			{ sim_bad_char = RAND_CHAR; }
	void			sim_set_bad_char_repeat(int count) 	{ sim_bad_char_repeat = count; }
	char			sim_get_bad_char() const			{ return sim_bad_char; }
	// read(): Set random bad character failures.
	void			sim_set_rand_bad_char_rate(double percent)
					{	sim_bad_char_percent = limit_percent(percent);
					}
	void			sim_set_rand_bad_char_percent(double percent)
					{	sim_set_rand_bad_char_rate(percent);
					}
	// Configure.
	void			sim_config(CfgProfile& cfg, const char* section = "Simulation");

	// Misc.
	void			sim_set_names(); // (re)sets the names of the sim_os_func objects (read, write etc.)
	void			sim_init();
	auto_response&	sim_get_auto_response() { return responses; }
	virtual void	dump(ostream& ost = cerr, int indent = 0);
	virtual void	DebugDump(FILE *fout = stderr, int indent = 0) { dump(cerr, indent); }
	// Global config: if set then on construct the class will configure using the CfgProfile given
	// Will use the currently set section, or if none set uses "Simulation".
	static void		sim_set_global_config(CfgProfile& cfg)
	{
		global_cfg = &cfg;
	}
	static bool 	sim_is_global_config()
	{
		return global_cfg != 0 ? true : false;
	}

private:
	// general variables
	boolean 		sim_fail_flag;	// this is set by the sim_os_func objects
	int 			sim_err_code;
	zstr			sim_err_text;
	// variables for read()
	zstr			sim_str;
	double 	 		sim_bad_char_percent;
	char 	 		sim_bad_char;
	int 			sim_bad_char_repeat;
	int 			sim_read_bad;
	// array of sim_funcs
	size_t			iofunc_index;
	sim_os_func 	sim_funcs[SIM_LISTSIZE];
	// simulated response list
	auto_response	responses;
	// global config
	static CfgProfile* global_cfg;
}; // sim_io


inline ostream& operator<<(ostream& ost, const sim_io& obj)
{	return ost << "sim_io: " << (obj.sim_is_fail() ? "fail" : "good");
}

#endif	// _SIM_UTIL_HXX_


/*                                     ////
                                      |. .|
                                     <| ^ |>
                                     (  -  )
                               ooo   -------   ooo
********************************************************************************/
