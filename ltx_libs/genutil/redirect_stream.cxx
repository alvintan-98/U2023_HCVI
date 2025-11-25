/*****************************************************************************************

Copyright (C) LTX Corp. 2005-2008 ALL RIGHTS RESERVED

Module : redirect_stream.cxx
Purpose: Classes/functions for redirecting streams (in particular the standard streams).

History:
	2005.01.06 - Michael Holman
		-Original: Moved from gen_io_util.cxx.
		-Update the C++ redirect functions to use better syntax now that compiler
		 supports it.
	2008.05.03 - Michael Holman
		-Added mutex to stdX_is_redirected() & stdX_redirected_fd() functions.
		-Removed requirement of presetting fd_orig to INVALID_FILENO for redirect_stream(),
		 but this value is still used internally as a flag to tell if the std streams have
		 been redirected.

Notes:
Need to set redirected cerr to unbuffered <fstream>.setbuf(NULL, 0);

Normally:
	STDIN_FILENO	0
	STDOUT_FILENO	1
	STDERR_FILENO	2
*****************************************************************************************/


#include <unistd.h> 	// for dup, dup2, STDx_FILENO
#include <cerrno>		// for errno & codes
#include <sys/stat.h>	// for mode_t etc.
#include <fcntl.h>		// for open/close etc.
#include <stdio.h>	    // for fileno()
#include <string.h>	    // for strerror()
#include "redirect_stream.hxx"
using namespace std;


#ifdef USING_CLASSIC_HEADERS
#	define NO_HIGH_LEVEL_REDIRECT
#endif


/////////////////////////////////////////////////////////////////////////////////
// stream_redirect_mutex_container
// Control access to std streams in multithreaded environments. Use to make
// atomic operations and with std streams since sometimes one std stream is
// redirected to another this will lock them all out from redirection while any
// of them are being redirected. All of the redirect functions use this gatekeeper.
/////////////////////////////////////////////////////////////////////////////////
#if	defined(_REENTRANT)
#	include <pthread.h>
#endif
class stream_redirect_mutex_container
{
  public:
	stream_redirect_mutex_container()
	{
#if	defined(_REENTRANT)
		pthread_mutex_init(&access_lock, NULL);
#endif
	}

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
	template<typename pass_through_type> pass_through_type unlock(pass_through_type x)
	{
#if	defined(_REENTRANT)
		pthread_mutex_unlock(&access_lock);
#endif
		return x;
	}

  private:
#if	defined(_REENTRANT)
	pthread_mutex_t access_lock;
#endif
};

// the single instance of this mutex
static stream_redirect_mutex_container stream_redirect_mutex;



/////////////////////////////////////////////////////////////////////////////////
// stream_redirect_mutex_token
// Simplifies mutex control by embedding lock function in constructor and unlock
// in destructor. Thus access is requested when instantiated and relinquished
// upon destruction (automatic when a local goes out of scope on function return).
/////////////////////////////////////////////////////////////////////////////////
stream_redirect_mutex_token::stream_redirect_mutex_token()
{	stream_redirect_mutex.lock();
}

stream_redirect_mutex_token::~stream_redirect_mutex_token()
{	stream_redirect_mutex.unlock();
}



/////////////////////////////////////////////////////////////////////////////////
// stream_redirector
// High-level C++ approach to redirection:
// Container Class to provide redirection of streams to other streams or to files.
// This class keeps a pointer to the original streambuf so that the stream can
// be restored to its original state. If the stream is redirected multiple times
// only the original buffer is retained (there is no restore stack).
/////////////////////////////////////////////////////////////////////////////////
#ifndef NO_HIGH_LEVEL_REDIRECT

// helper functions for openmode based on file stream type
// only one of these is called for each fstream_type specialization of stream_redirector
inline ios_base::openmode _open_mode(ifstream* strm)
{
	return strm ? ios_base::in : static_cast<ios_base::openmode>(0);
}
inline ios_base::openmode _open_mode(ofstream* strm)
{
	return strm ? ios_base::out | ios_base::app : static_cast<ios_base::openmode>(0);
}
inline ios_base::openmode _open_mode(fstream* strm)
{
	return strm ? ios_base::in | ios_base::out | ios_base::app : static_cast<ios_base::openmode>(0);
}


// set the stream to be redirected
template<typename stream_type, typename fstream_type>
void stream_redirector<stream_type, fstream_type>::set_stream(stream_type& from_strm)
{
	if (from_stream != 0 && from_stream != &from_strm)
	{	// its a new stream; restore previously redirected stream
		restore();
	}
	from_stream = &from_strm;
	orig_buf = from_stream->rdbuf();
}

// save the file name for queries
template<typename stream_type, typename fstream_type>
bool stream_redirector<stream_type, fstream_type>::set_file_name(const char* file_name)
{
	if (_file_name)
	{	delete[] _file_name;
		_file_name = 0;
	}
	if (file_name && *file_name != '\0')
	{	_file_name = new char[strlen(file_name)+1];
		strcpy(_file_name, file_name); // !! safe due to right-sized allocation
		return true;
	}
	return false;
}

// restore the ORIGINAL streambuf (not the previous one if multiple redirects)
template<typename stream_type, typename fstream_type>
bool stream_redirector<stream_type, fstream_type>::restore()
{
	if (file_stream != 0)
	{	delete file_stream;
		file_stream = 0;
	}
	if (_file_name)
	{	delete[] _file_name;
		_file_name = 0;
	}
	if (from_stream != 0 && orig_buf != 0)
	{	// restore the previous streambuf; do this first before wacking the file_stream
		from_stream->rdbuf(orig_buf);
		return true;
	}
	return false;
}

// helper - redirect to another streambuf
template<typename stream_type, typename fstream_type>
bool stream_redirector<stream_type, fstream_type>::_redirect(STREAMBUF_TYPE* into_buf)
{
	if (orig_buf == 0) { orig_buf = from_stream->rdbuf(); }
	from_stream->rdbuf(into_buf);
	return true;
}

// redirect to another streambuf
template<typename stream_type, typename fstream_type>
bool stream_redirector<stream_type, fstream_type>::redirect(STREAMBUF_TYPE* into_buf, const char* file_name)
{
	if (from_stream == 0) { return false; }
	if (file_stream != 0)
	{	delete file_stream;
		file_stream = 0;
	}
	if (file_name)
	{	set_file_name(file_name);
	}
	return _redirect(into_buf);
}

// redirect to another stream
template<typename stream_type, typename fstream_type>
bool stream_redirector<stream_type, fstream_type>::redirect(stream_type& into_strm, const char* file_name)
{
	return redirect(into_strm.rdbuf(), file_name);
}

// redirect to a file
template<typename stream_type, typename fstream_type>
bool stream_redirector<stream_type, fstream_type>::redirect(const char* file_name)
{
	if (from_stream == 0) { return false; }
	if (_file_name)
	{	if (strcmp(_file_name, file_name) == 0) { return true; } // trivial case
		delete[] _file_name;
		_file_name = 0;
	}
	if (!file_name || *file_name == '\0')
	{	restore();
		return true;
	}
	if (file_stream == 0)
	{	file_stream = new fstream_type;
		if (file_stream == 0) { return false; }
	}
	else if (file_stream->is_open()) { file_stream->close(); }

	// open the file; save a pointer to the previous streambuf; redirect the stream
	file_stream->open(file_name, _open_mode(file_stream));
	if (!file_stream->is_open()) { return false; }
	set_file_name(file_name);
	return _redirect(file_stream->rdbuf());
}



/////////////////////////////////////////////////////////////////////////////////
// std_stream_redirect
// Container for redirecting the standard C++ streams.
// Data members are initialized in static space for globally affecting these
// streams. Do not create any instances of this class.
// All of the members except the direct access get_c.. functions use mutex control
// for multithreaded applications. To access the stream_redirector objects
// instantiate a stream_redirect_mutex_token object as a local variable. It
// will grant access in its constructor and release the mutex in its destructor.
/////////////////////////////////////////////////////////////////////////////////
class std_stream_redirect
{
  public:
	static bool redirect_cin (ifstream& file, const char* file_name = 0)  	{ stream_redirect_mutex_token mt; return unsafe_get_cin ().redirect(file, file_name); }
	static bool redirect_cout(ofstream& file, const char* file_name = 0)  	{ stream_redirect_mutex_token mt; return unsafe_get_cout().redirect(file, file_name); }
	static bool redirect_cerr(ofstream& file, const char* file_name = 0)  	{ stream_redirect_mutex_token mt; return unsafe_get_cerr().redirect(file, file_name); }
	static bool redirect_clog(ofstream& file, const char* file_name = 0)  	{ stream_redirect_mutex_token mt; return unsafe_get_clog().redirect(file, file_name); }
	static bool redirect_cin (const char* file_name)	{ stream_redirect_mutex_token mt; return unsafe_get_cin ().redirect(file_name); }
	static bool redirect_cout(const char* file_name);
	static bool redirect_cerr(const char* file_name);
	static bool redirect_clog(const char* file_name);
	static bool restore_cin ()	  	{ stream_redirect_mutex_token mt; return unsafe_get_cin ().restore(); }
	// operate on all the output streams (cout, cerr, clog)
	static bool redirect_all_outs(const char* file_name);
	static bool redirect_all_outs(ofstream& into_strm, const char* file_name = 0);
	static bool			cin_is_stream() 		{ stream_redirect_mutex_token mt; return unsafe_get_cin ().is_stream(); }
	static bool			cout_is_stream() 		{ stream_redirect_mutex_token mt; return unsafe_get_cout().is_stream(); }
	static bool			cerr_is_stream() 		{ stream_redirect_mutex_token mt; return unsafe_get_cerr().is_stream(); }
	static bool			clog_is_stream() 		{ stream_redirect_mutex_token mt; return unsafe_get_clog().is_stream(); }
	static bool			cin_is_redirected() 	{ stream_redirect_mutex_token mt; return unsafe_get_cin ().is_redirected(); }
	static bool			cout_is_redirected() 	{ stream_redirect_mutex_token mt; return unsafe_get_cout().is_redirected(); }
	static bool			cerr_is_redirected() 	{ stream_redirect_mutex_token mt; return unsafe_get_cerr().is_redirected(); }
	static bool			clog_is_redirected() 	{ stream_redirect_mutex_token mt; return unsafe_get_clog().is_redirected(); }
	static bool			cin_is_file_stream() 	{ stream_redirect_mutex_token mt; return unsafe_get_cin ().is_file_stream(); }
	static bool			cout_is_file_stream() 	{ stream_redirect_mutex_token mt; return unsafe_get_cout().is_file_stream(); }
	static bool			cerr_is_file_stream() 	{ stream_redirect_mutex_token mt; return unsafe_get_cerr().is_file_stream(); }
	static bool			clog_is_file_stream() 	{ stream_redirect_mutex_token mt; return unsafe_get_clog().is_file_stream(); }
	static const char* 	cin_get_file_name() 	{ stream_redirect_mutex_token mt; return unsafe_get_cin ().get_file_name(); }
	static const char* 	cout_get_file_name() 	{ stream_redirect_mutex_token mt; return unsafe_get_cout().get_file_name(); }
	static const char* 	cerr_get_file_name() 	{ stream_redirect_mutex_token mt; return unsafe_get_cerr().get_file_name(); }
	static const char* 	clog_get_file_name() 	{ stream_redirect_mutex_token mt; return unsafe_get_clog().get_file_name(); }
	// access -- NOTICE caller must instantiate a local stream_redirect_mutex_token object for MT safe usage
	static stream_redirector<istream, ifstream>& unsafe_get_cin()	{ return _cin; }
	static stream_redirector<ostream, ofstream>& unsafe_get_cout()	{ return _cout; }
	static stream_redirector<ostream, ofstream>& unsafe_get_cerr()	{ return _cerr; }
	static stream_redirector<ostream, ofstream>& unsafe_get_clog()	{ return _clog; }
  private:
	// data
	static stream_redirector<istream, ifstream> _cin;
	static stream_redirector<ostream, ofstream> _cout;
	static stream_redirector<ostream, ofstream> _cerr;
	static stream_redirector<ostream, ofstream> _clog;
};


/////////////////////////////////////////////////////////////////////////////////
// Static data instance
// Do not create any further instances of these members (naturally).
/////////////////////////////////////////////////////////////////////////////////
stream_redirector<istream, ifstream> std_stream_redirect::_cin(cin);
stream_redirector<ostream, ofstream> std_stream_redirect::_cout(cout);
stream_redirector<ostream, ofstream> std_stream_redirect::_clog(clog);
stream_redirector<ostream, ofstream> std_stream_redirect::_cerr(cerr);


/////////////////////////////////////////////////////////////////////////////////
// std_stream_redirect members
/////////////////////////////////////////////////////////////////////////////////


// output streams to file name: std_stream_redirect::redirect_cXXX(const char* file_name)
// Check if other std out streams are redirected to the same file and if so use the stream reference
// from the other std stream rather than the file name. Otherwise, each points to the same file but
// with their own buffers so they end up overwiting each other since the put pointers are not in sync.
bool std_stream_redirect::redirect_cout(const char* file_name)
{
	stream_redirect_mutex_token mt;
	if (strcmp(_cerr.get_file_name(), file_name) == 0)
	{	return _cout.redirect(_cerr.get_stream(), file_name);
	}
	if (strcmp(_clog.get_file_name(), file_name) == 0)
	{	return _cout.redirect(_clog.get_stream(), file_name);
	}
	return _cout.redirect(file_name);
}

bool std_stream_redirect::redirect_cerr(const char* file_name)
{
	stream_redirect_mutex_token mt;
	if (strcmp(_cout.get_file_name(), file_name) == 0)
	{	return _cerr.redirect(_cout.get_stream(), file_name);
	}
	if (strcmp(_clog.get_file_name(), file_name) == 0)
	{	return _cerr.redirect(_clog.get_stream(), file_name);
	}
	return _cerr.redirect(file_name);
}

bool std_stream_redirect::redirect_clog(const char* file_name)
{
	stream_redirect_mutex_token mt;
	if (strcmp(_cout.get_file_name(), file_name) == 0)
	{	return _clog.redirect(_cout.get_stream(), file_name);
	}
	if (strcmp(_cerr.get_file_name(), file_name) == 0)
	{	return _clog.redirect(_cerr.get_stream(), file_name);
	}
	return _clog.redirect(file_name);
}


// affect multiple streams
bool std_stream_redirect::redirect_all_outs(const char* file_name)
{
	stream_redirect_mutex_token mt;
	if (_cout.redirect(file_name))
	{	// use the stream from cout since we don't want multiple copies of the file buffer
		// each with its own put pointer
		bool f = true; // avoid short-circuit evaluation
		if (!_cerr.redirect(_cout.get_stream(), file_name)) { f = false; }
		if (!_clog.redirect(_cout.get_stream(), file_name)) { f = false; }
		return f;
	}
	return false;
}

bool std_stream_redirect::redirect_all_outs(ofstream& into_strm, const char* file_name)
{
	stream_redirect_mutex_token mt;
	bool f = true; // avoid short-circuit evaluation
	if (!_cout.redirect(into_strm, file_name)) { f = false; }
	if (!_cerr.redirect(into_strm, file_name)) { f = false; }
	if (!_clog.redirect(into_strm, file_name)) { f = false; }
	return f;
}




/////////////////////////////////////////////////////////////////////////////////
// C++ streams redirection
// All of these functions utilize a mutex lock for multi-thread safe access.
/////////////////////////////////////////////////////////////////////////////////
// redirect the streams


/////////////////////////////////////////////////////////////////////////////////
// With old headers use a low-level C-style approach via the std streams functions.
// Some functionality is lost.
/////////////////////////////////////////////////////////////////////////////////
#else // !NO_HIGH_LEVEL_REDIRECT
// redirect the streams; storing file name is not implemented here
bool redirect_cerr(ofstream& file, const char*) { return redirect_stderr(file.rdbuf()->fd()); }

// inspectors
// not meaningful; return true
#endif // !NO_HIGH_LEVEL_REDIRECT



/////////////////////////////////////////////////////////////////////////////////
// Functions to provide low-level redirection.
/////////////////////////////////////////////////////////////////////////////////
// Functions to provide low-level redirection of file streams. The original file
// descriptor information can be saved by providing a pointer to an fd. This can
// be used later for restoring the stream's original source/destination.
// These are wrappers for dup/dup2 functions that handle interrupts/errors etc.
/////////////////////////////////////////////////////////////////////////////////
/*
     The dup() function returns a new file descriptor having  the
     following  in  common with the original open file descriptor
     fildes:
        o  same open file (or pipe)
        o  same file pointer  (that  is,  both  file  descriptors
           share one file pointer)
        o  same access mode (read, write or read/write).

     The dup2() function causes the file  descriptor  fildes2  to
     refer  to  the same file as fildes. The fildes argument is a
     file descriptor referring to an open file, and fildes2 is  a
     non-negative  integer  less  than  the current value for the
     maximum number of open file descriptors  allowed the calling
     process.   See getrlimit(2). If fildes2 already refers to an
     open file, not fildes, it is closed first. If fildes2 refers
     to fildes, or if fildes is not a valid open file descriptor,
     fildes2 will not be closed first.
*/
/////////////////////////////////////////////////////////////////////////////////

const int INVALID_FILENO = -1;
const int NO_FILENO      = -2; // for when we have a bad pointer to file no.


/////////////////////////////////////////////////////////////////////////////////
// Redirect stdio streams
/////////////////////////////////////////////////////////////////////////////////
// Functions to provide low-level redirection of stdin, stdout, stderr to files.
// The orginal file descriptor is duplicated and saved in static space for
// restoring the original stream source/destination.
// There is no distinction made at this level between the C std streams
// (stdin, stdout, stderr) and the C++ streams (cin, cout, cerr).
/////////////////////////////////////////////////////////////////////////////////

// These are preset to INVALID_FILENO for use as a flag to tell if they have been
// redirected. The restore_stream(int fd_redir, int* fd_orig) sets *fd_orig to
// INVALID_FILENO after restoring the stream.
static int stdin_fd_orig  = INVALID_FILENO;
static int stdout_fd_orig = INVALID_FILENO;
static int stderr_fd_orig = INVALID_FILENO;

// check if redirected
inline bool _stdin_is_redirected()
{	return stdin_fd_orig != INVALID_FILENO;
}
inline bool _stdout_is_redirected()
{	return stdout_fd_orig != INVALID_FILENO;
}
inline bool _stderr_is_redirected()
{	return stderr_fd_orig != INVALID_FILENO;
}


// internal: return address of stdX_fd_orig if they have not been redirected
// used by std streams redirection routines to avoid overwriting the original
// fd so that the streams can be restored to the originals if redirected
// multiple times
inline int* _stdin_redirect_pfd()
{	return _stdin_is_redirected()  ? NULL : &stdin_fd_orig;
}
inline int* _stdout_redirect_pfd()
{	return _stdout_is_redirected() ? NULL : &stdout_fd_orig;
}
inline int* _stderr_redirect_pfd()
{	return _stderr_is_redirected() ? NULL : &stderr_fd_orig;
}



