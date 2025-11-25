/*******************************************************************************
LTX GPIB API
------------

Copyright (C) LTX Corp. 2006-2008 ALL RIGHTS RESERVED

Module : ltx_gpib.cxx

Purpose:

Cover functions and utilities for supporting GPIB hardware interface via National
Instruments or GNU driver libraries.

Tabs: set at 4 places.

History:
	2006.11.01 - Michael Holman
		-Original.
	2008.03.11 - Michael Holman
		-Updated.
	2009.01.12 - Michael Holman
		-Modified stop_thread to avoid deadlocks/hangs related to Linux POSIX
		 threads implementation in glibc. Specifically, pthread_cancel has a
		 known issue in C++ with uncaught exceptions and in general, can cause
		 hangs if thread cancellation is not tightly controlled. The stop_thread
		 function now uses a loop with a timeout checking for thread termination
		 rather than blocking indefinitely in pthread_join. This is effectively
		 an implementation of pthread_timedjoin_np (which we don't have). Also,
		 by default, it uses pthread_detach rather than pthread_join even after
		 the thread is known to have terminated. This avoids hangs, but a known
		 issue in glibc leads to an uncaught exception provoked by functions like
		 nanosleep or sched_yield following pthread_cancel. The exceptions occur
		 in the thread making the pthread_cancel call. So, along with changes to
		 stop_thread, the cancellation policy for the notify thread has been
		 changed so that it is enabled just prior to pthread_testcancel and is
		 disabled otherwise. This eliminates the uncaught exception in the main
		 thread though there is still an exception in the child thread which is
		 handled by try/catch blocks. The pthread_testcancel function is now
		 encapsulated in the test_thread_cancel function along with the cancel
		 enable/disable.


GNU GPIB Library Disclaimers
----------------------------
Requirements:
Linux kernel version 2.4.x (use Linux-GPIB version 3.1.x) or 2.6.x (at least 2.6.8,
use Linux-GPIB version 3.2.x). Earlier kernel versions are not supported.

Status:
The package is under development and is neither functionally complete nor bug-free.
However, many popular boards from various manufacturers are known to work with at
least basic functionality. Development is currently occuring in the 3.2.x Linux-GPIB
series for 2.6.x kernels. The 3.1.x series for 2.4.x kernels is no longer actively
maintained. All boards currently supported by the 3.2.x release are listed here.
If you have an unsupported board, feel free to tell me, especially if you know
register-level documentation is available for it.
---end GNU disclaimers---

Possibly useful information:
---------------------------
ibpoke(ud, 1, <1|0>); // Turn all driver debugging statements <ON|OFF>


Note: Only one call to ibwait can be made on a given descriptor (also can't
call ibonl on that descriptor or board descriptor if ibwait is pending). So if
the callback thread is sitting on ibwait it will be unavailable to other threads
unless some checking is done in the ibwait & ibonl cover functions.

* Notes from a problem thread on ni.com
In a nutshell, the ibnotify(gpib0, 0) call hangs, because the 2.1 driver
explicity disallows all calls into the driver except from the thread that
started the [asynchronous] IO. One exception to that is that ibstop is allowed
to resynchronize the IO from any thread. Your thought that ibnotify(0) will
resynchronize the driver is partially incorrect. ibnotify(0) will resynchronize
the IO only if the IO is complete.

*******************************************************************************/

#include <stdint.h>
#include <ltx_gpib.hxx>
#include <debug_goodies.hxx>
//#include "gpib_logging.hxx" // for gpib_log_t

// for array sizes
#ifndef elem_count
#define elem_count(a) sizeof(a)/sizeof(a[0])
#endif


// struct for doing text lookups
struct text_lookup_entry
{
	int 	   code;
	const char* text;
};
const int END_TBL = -1;



/*******************************************************************************
Based on gpib_error_string in lib/ibutil.c (C) 2001,2002 by Frank Mori Hess
fmhess@users.sourceforge.net under GNU General Public License

We don't use the GNU version even when available since it lacks some error codes.

Note: This function is basic and does not need a cover function per-se since
those are to encapsulate global data access and provide a means for introducing
logging, simulation etc.
*******************************************************************************/
const char* gpib_error_string(int err) // GNU extension
{
	// Note: this table must be sorted and complete (no missing codes)
	static const char* table[] =
	{
		"EDVR 0: Operating system error or bad handle",
		"ECIC 1: Board not controller in charge",
		"ENOL 2: No listeners",
		"EADR 3: Improper addressing of board",
		"EARG 4: Bad argument",
		"ESAC 5: Board not system controller",
		"EABO 6: I/O Operation aborted (timeout or cancel)",
		"ENEB 7: Non-existant board",
		"EDMA 8: DMA hardware error",
		"EBTO 9: DMA hardware uP bus timeout",
		"EOIP 10: IO operation in progress",
		"ECAP 11: Capability does not exist",
		"EFSO 12: File system error",
		"EOWN 13: Shareable board exclusively owned",
		"EBUS 14: Bus (GPIB) error",
		"ESTB 15: Lost status byte - Serial poll queue overflow",
		"ESRQ 16: Stuck service request",
		"ER17 17: Unknown error",
		"ER18 18: Unknown error",
		"ER19 19: Unknown error",
		"ETAB 20: Table problem - The return buffer is full",
		"ELCK 21: Board or address is locked",
		"EARM 22: The ibnotify Callback failed to rearm",
		"EHDL 23: The input handle is invalid",
		"ECFG 24: Configuration warning (WCFG)",
		"ER25 25: Unknown error",
		"EWIP 26: Wait already in progress on input ud",
		"ERST 27: The event notification was cancelled - board reset by ibonl",
		"EPWR 28: The system or board has lost power or gone to standby"
	};
	if (err < 0 || static_cast<size_t>(err) > elem_count(table))
	{	return "ERR?: Unknown error code";
	}
	return table[err];
}


/*******************************************************************************
LTX API Extensions
-----------------------
These are unique to the LTX library.
*******************************************************************************/

float gpib_timeout_code_to_sec(int timeout_code, float default_value)
{
	static float timeout_table[] =
	{
		gpib_infinite_timeout, // TNONE
		0.00001, // T10us
		0.00003, // T30us
		0.0001,  // T100us
		0.0003,  // T300us
		0.001,   // T1ms
		0.003,   // T3ms
		0.01,    // T10ms
		0.03,    // T30ms
		0.1,     // T100ms
		0.3,     // T300ms
		1.0,     // T1s
		3.0,     // T3s
		10.0,    // T10s
		30.0,    // T30s
		100.0,   // T100s
		300.0,   // T300s
		1000.0   // T1000s
	};
	const int timeout_table_size = static_cast<int>(elem_count(timeout_table));
#if defined (DEBUG)
	// make sure the table stays in sync with the header file
	assert(TNONE == 0 && T1000s == timeout_table_size - 1);
	assert(timeout_table[TNONE] == gpib_infinite_timeout && timeout_table[T1000s] == 1000.0);
#endif
	if (timeout_code < 0 || timeout_code >= timeout_table_size)
	{
		return default_value;
	}
	return timeout_table[timeout_code];
}


/*******************************************************************************
Returns the timeout code equivalent to not less than the timeout in seconds.
A timeout of 0.0 returns TNONE, and a value greater than the max timeout returns
the argument exceed_value.
*******************************************************************************/
int gpib_sec_to_timeout_code(float timeout, int exceed_value)
{
	if (timeout == 0.0) 	 { return TNONE; }
	if (timeout <= 0.000010) { return T10us; }
	if (timeout <= 0.000030) { return T30us; }
	if (timeout <= 0.000100) { return T100us; }
	if (timeout <= 0.000300) { return T300us; }
	if (timeout <= 0.001)	 { return T1ms; }
	if (timeout <= 0.003)	 { return T3ms; }
	if (timeout <= 0.010)	 { return T10ms; }
	if (timeout <= 0.030)	 { return T30ms; }
	if (timeout <= 0.1) 	 { return T100ms; }
	if (timeout <= 0.3) 	 { return T300ms; }
	if (timeout <= 1.0) 	 { return T1s; }
	if (timeout <= 3.0) 	 { return T3s; }
	if (timeout <= 10.0)	 { return T10s; }
	if (timeout <= 30.0)	 { return T30s; }
	if (timeout <= 100.0)	 { return T100s; }
	if (timeout <= 300.0)	 { return T300s; }
	if (timeout <= 1000.0)   { return T1000s; }
	return exceed_value;
}


// builds a string of status text based on bits set in code
const char* bitmask_text(char* buf, size_t max_len, int code, text_lookup_entry* tbl, const char* separator)
{
	assert(buf != 0);
	assert(max_len > 0);
	assert(tbl != 0);
	assert(separator != 0);
	*buf = '\0';
	size_t len = 0;
	size_t space = max_len - 1;
	const char* sep = "";
	for (unsigned i = 0; code != 0 && tbl[i].code != END_TBL; ++i)
	{
		if (tbl[i].code & code)
		{
			int nprn = snprintf(&buf[len], space, "%s%s", sep, tbl[i].text);
			if (nprn <= 0) { return ""; }
			len += static_cast<size_t>(nprn);
			space -= len;
			sep = separator;
			// mask found bits so the code != 0 test can quit when no more bits
			code &= ~tbl[i].code;
		}
	}
	return buf;
}


// builds a string of status code text based on status bits
const char* gpib_status_text(char* buf, size_t max_len, int code, const char* separator)
{
	static text_lookup_entry table[] =
	{
		{ GPIB_ERR,		"ERR" },
		{ TIMO,		"TIMO" },
		{ END,		"END" },
		{ SRQI,		"SRQI" },
		{ RQS,		"RQS" },
		//	{ SPOLL,	"SPOLL" },
		//	{ EVENT,	"EVENT" },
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
	if (code == 0)
	{	snprintf(buf, max_len, "0");
		return buf;
	}
	return bitmask_text(buf, max_len, code, table, separator);
}


/*******************************************************************************
Return a string representation of the error code (just the name of the code)
*******************************************************************************/
const char* gpib_error_code_name(int err, const char* default_val)
{
	static const char* table[] =
	{
		"EDVR", //  0 
		"ECIC", //  1 
		"ENOL", //  2 
		"EADR", //  3 
		"EARG", //  4 
		"ESAC", //  5 
		"EABO", //  6 
		"ENEB", //  7 
		"EDMA", //  8 
		"EBTO", //  9 
		"EOIP", // 10
		"ECAP", // 11
		"EFSO", // 12
		"EOWN", // 13
		"EBUS", // 14
		"ESTB", // 15
		"ESRQ", // 16
		"ER17", // 17
		"ER18", // 18
		"ER19", // 19
		"ETAB", // 20
		"ELCK", // 21
		"EARM", // 22
		"EHDL", // 23
		"ECFG", // 24
		"ER25", // 25
		"EWIP", // 26
		"ERST", // 27
		"EPWR"  // 28
	};
	if (err < 0 || static_cast<size_t>(err) >= elem_count(table))
	{	return default_val;
	}
	return table[err];
}






