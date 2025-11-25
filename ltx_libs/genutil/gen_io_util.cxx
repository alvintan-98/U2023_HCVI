/*****************************************************************************************

Copyright (C) LTX Corp. 2001-2005 ALL RIGHTS RESERVED

Module : gen_io_util.cxx
Purpose: Utilities for doing I/O logging.

History:
	2001.05.04 - Michael Holman
		-Original: Moved from io_util.
	2001.06.06 - Michael Holman
		-Removed ChrToStr & ctl_str to zstr.
	2001.11.20 - Michael Holman
		-Added redirect stdio functions
	2002.01.28 - Michael Holman
		-Modified redirect stdio functions to quit immediately with path == "".
	2003.11.03 - Michael Holman
		-Added io_log::log_file, io_log::log_stream(const char*).
		-Added mutex locks for io_log stream changing routines.
		-Updated to bool/true/false from old style.
	2005.01.06 - Michael Holman
		-Convert to new C++ standard headers.
		-Move redirect functions to redirect_streams.cxx.
		-Remove automatic redirection of cout and cerr in io_log::log_file(const char*)
		 since it may not always be desireable.
	2008.04.02 - Michael Holman
		-io_log was missing mutex init/destroy.
*****************************************************************************************/


#include <unistd.h>
#include <cerrno>
#include <sys/stat.h>
#include <fcntl.h>
#include "gen_io_util.hxx"
#include "debug_goodies.hxx"

#ifndef STD_STREAMS_INCLUDED
#	include <iomanip>
	using namespace std;
#endif



/*****************************************************************************
* *** io_log class ***
****************************************************************************/

/*****************************************************************************
* *** io_log ***
*
*	Provides I/O logging capability so that all I/O data can be seen on a
*	stream. Functions names start with log_ so that the class can be inherited
*	w/o name confusion.
*	Note: Some log functions will log the NUL character (i.e. support non-NUL
*	terminated strings).
*****************************************************************************/
io_log::io_log()
{
	DBGV_FUNC("io_log::io_log");
#if	defined(_REENTRANT)
	pthread_mutex_init(&access_lock, NULL);
#endif
	plout = &cerr;
	pflout = 0;
	mode = LOGMODE_STBY;
	address = NO_ADDRESS;
	log_enable(false);
	log_prefix(DFLT_IO_LOG_PREFIX);
	log_send_intro(DFLT_IO_LOG_SEND_INTRO);
	log_recv_intro(DFLT_IO_LOG_RECV_INTRO);
	quote_buf[QUOTE_BUF_SIZE-1] = '\0';
	log_quote('\"');
	log_do_quote();
}

io_log::~io_log()
{
	if (pflout) { delete pflout; pflout = 0; }
#if	defined(_REENTRANT)
	pthread_mutex_unlock(&access_lock);
	pthread_mutex_destroy(&access_lock);
#endif
}


/*****************************************************************************
* *** io_log::_log_text ***
*
*  DESCRIPTION:
*	Logs non I/O text into the stream.
*****************************************************************************/
void io_log::_log_text(const char* str)
{
	log_stby();
	lout() << log_prefix() << str;
}



/*****************************************************************************
* *** io_log::_log_stby ***
*
*  DESCRIPTION:
*	Finishes up any quoted messages in progress.
*****************************************************************************/
void io_log::_log_stby(bool do_endl)
{
	// this switch is used to finish up quotes around any prev send/recv
	switch (mode)
	{	case LOGMODE_STBY: return;
		case LOGMODE_SEND: // intentional fallthrough
		case LOGMODE_RECV:
			lout() << log_close_quotes();
			if (do_endl) { lout() << endl; }
			break;
		default: UNDEF_CASE();
	}
	mode = LOGMODE_STBY;
}



/*****************************************************************************
* *** io_log::_log_send ***
*
*  DESCRIPTION:
*	Sets up for logging sent data.
*****************************************************************************/
void io_log::_log_send()
{
	// this switch is used to finish up quotes around any prev recv
	// and output the intro and opening quote for a new send
	switch (mode)
	{	case LOGMODE_SEND: return;
		case LOGMODE_RECV: lout() << log_close_quotes() << endl; // FALL THROUGH
		case LOGMODE_STBY:
			lout() << log_prefix();
			if (log_address() != NO_ADDRESS) { lout() << log_address(); }
			lout() << log_send_intro() << log_open_quotes();
			break;
		default: UNDEF_CASE();
	}
	mode = LOGMODE_SEND;
}



/*****************************************************************************
* *** io_log::_log_recv ***
*
*  DESCRIPTION:
*	Sets up for logging received data.
*****************************************************************************/
void io_log::_log_recv()
{
	// this switch is used to finish up quotes around any prev send
	// and output the intro and opening quote for a new recv
	switch (mode)
	{	case LOGMODE_RECV: return;
		case LOGMODE_SEND: lout() << log_close_quotes() << endl; // FALL THROUGH
		case LOGMODE_STBY:
			lout() << log_prefix();
			if (log_address() != NO_ADDRESS) { lout() << log_address(); }
			lout() << log_recv_intro() << log_open_quotes();
			break;
		default: UNDEF_CASE();
	}
	mode = LOGMODE_RECV;
}



/*****************************************************************************
* *** io_log::_log_send (str) ***
*
*  DESCRIPTION:
*	Logs sent data.
*****************************************************************************/
void io_log::_log_send(const char* s, size_t len, size_t maxlen)
{
	_log_send();
	log_ctlstr(s, len, maxlen);
}



/*****************************************************************************
* *** io_log::_log_recv (str) ***
*
*  DESCRIPTION:
*	Logs received data.
*****************************************************************************/
void io_log::_log_recv(const char* s, size_t len, size_t maxlen)
{
	_log_recv();
	log_ctlstr(s, len, maxlen);
}



/*****************************************************************************
* *** io_log::log_send_hex/log_recv_hex ***
*
*  DESCRIPTION:
*	Logs hex data.
*****************************************************************************/
void io_log::log_send_hex(int i, const char* hex_prefix)
{
	if (enabled)
	{	bool quote_flag = log_is_quote();
		log_no_quote();
		_log_send();
		lout() << hex_prefix << hex << i << dec;
		log_do_quote(quote_flag);
	}
}

void io_log::log_recv_hex(int i, const char* hex_prefix)
{
	if (enabled)
	{	bool quote_flag = log_is_quote();
		log_no_quote();
		_log_recv();
		lout() << hex_prefix << hex << i << dec;
		log_do_quote(quote_flag);
	}
}



/*****************************************************************************
* *** io_log::log_ctlstr (str) ***
*
*  DESCRIPTION:
*	Logs str while converting control characters to displayable strings.
*****************************************************************************/
void io_log::log_ctlstr(const char* s, size_t len, size_t maxlen)
{
	if (!s) { lout() << "<NULL Ptr>"; return; }
	if (maxlen == 0) { maxlen = strlen(s); }
	if (len == 0 || len > maxlen) { len = maxlen; }
	for (; len > 0 ; ++s, --len)
	{	lout() << ChrToStr(*s);
	}
}



/*****************************************************************************
* *** io_log::dump ***
*
*  DESCRIPTION:
*	Converts strings with control characters to displayable strings.
*****************************************************************************/
void io_log::dump(ostream& ost, int indent) const
{
	DUMP_BEGIN(ost, indent, "io_log");
	DUMP(mode);
	DUMP_BOOL(enabled);
	DUMP_BOOL(quoted);
	DUMP(plout);
	DUMP_STR(prefix);
	DUMP_STR(send_intro);
	DUMP_STR(recv_intro);
	DUMP(quote);
	DUMP(quote_buf);
	DUMP(address);
	DUMP_END();
}


