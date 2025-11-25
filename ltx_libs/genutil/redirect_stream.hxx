/*****************************************************************************************

Copyright (C) LTX Corp. 2005 ALL RIGHTS RESERVED

Module : redirect_stream.cxx
Purpose: Classes/functions for redirecting streams (in particular the standard streams).
  
Multi-Thread:
	Mutex control is provided for redirection of std streams (cin, cout, cerr, clog, stdin,
	stdout, stderr). See classes for further notes on MT usage.

History:
	2005.01.06 - Michael Holman
		-Original: Moved from gen_io_util.hxx
		-Update the C++ redirect functions to use better syntax now that compiler
		 supports it.

Notes:

Stream stdout/cout is normally buffered and attached to file descriptor 1, stderr/cerr is
unbuffered and attached to file descriptor 2. The clog stream writes to the same stream
as cerr but is buffered.

Normally:
	STDIN_FILENO	0
	STDOUT_FILENO	1
	STDERR_FILENO	2
*****************************************************************************************/


#ifndef REDIRECT_STREAM_HXX 
#define REDIRECT_STREAM_HXX 

#include <cstdio>	// for FILE*
#ifndef STD_STREAMS_INCLUDED
#	include <iostream>
#	include <fstream>
	using std::cerr;
	using std::ofstream;
	using std::ifstream;
	using std::streambuf;
#endif
using std::FILE;


// handle difficulties of having both new and old style standard headers during transition
#if !defined(STREAMBUF_TYPE)
#	define STREAMBUF_TYPE streambuf
#endif



/////////////////////////////////////////////////////////////////////////////////
// stream_redirect_mutex_token
// Simplifies mutex control by embedding lock function in constructor and unlock
// in destructor. Thus access is requested when instantiated and relinquished
// upon destruction (automatic when a local goes out of scope on function return).
// WARNING: Do not create an instance of this class in global scope or none of
// the standard streams redirect functions will be able to work; they will block
// indefinitely!
//
// Usage example:
// bool redirect_stdin(int fd)
// {
// 	  stream_redirect_mutex_token mt;
// 	  return redirect_stream(STDIN_FILENO, fd, &stdin_fd_orig);
// }
// Note that the local instance of the mutex token locks the resource on entry to
// the function and releases it when the function returns.
/////////////////////////////////////////////////////////////////////////////////
class stream_redirect_mutex_token
{
  public:
	stream_redirect_mutex_token();
	~stream_redirect_mutex_token();
	void dummy() {} // in case it's necessary to avoid unused variable warnings
};



/////////////////////////////////////////////////////////////////////////////////
// Functions to provide low-level redirection of file streams. The original file
// descriptor information can be saved by providing a pointer to an fd. This can
// be used later for restoring the stream's original source/destination. This is
// set to an invalid value if the functions fail. The value received by fd_orig
// will not be the same file descriptor integer value as the original redirected
// stream, rather it will be a new file descriptor that has the attributes of
// the original 9points to the same file etc.). 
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
// oflag is passed to open, permissions set the file mode if a file is created
// if the file_name is a NULL pointer or null string the stream is restored


/////////////////////////////////////////////////////////////////////////////////
// Functions to provide low-level redirection of stdin, stdout, stderr to files.
// The orginal file descriptor is duplicated and saved in static space for
// restoring the original stream source/destination.
// There is no distinction made at this level between the C std streams
// (stdin, stdout, stderr) and the C++ streams (cin, cout, cerr).
//
// query redirection state
// Note: If redirecting to the same file via file name the first stream can be redirected
// usng the file name, subsequent streams should then use the file descriptor from the
// first redirected stream or the results may not be as desired (hey, it's low-level!).
// Example:
//		redirect_stdout("redirfile.log");
//		redirect_stderr(stdout_redirected_fd());
// If the file_name is a NULL pointer or null string the stream is restored.



/////////////////////////////////////////////////////////////////////////////////
// stream_redirector template
// Container Class to provide redirection of streams to other streams or to files.
// This class keeps a pointer to the original streambuf so that the stream can
// be restored to its original state. If the stream is redirected multiple times
// only the original buffer is retained (there is no restore stack).
// Streams are redirected at a fairly high level (compared to file descriptors)
// and inherently a C++ level by switching the streambuf objects. Therefore,
// when used on the C++ standard streams (cin, cout, cerr) the C standard streams
// stdin, stdout, stderr are only affected if they are synced with the C++ streams.
// The stream is restored in the destructor.
//
// This class does not inherently provide multi-thread mutex control over stream
// redirection since it may not be required even in multi-threaded applications.
// If used with the std streams (cin, cout etc.) then there should be mutex control
// as is implemented in the std_stream_redirect class used internally.
//
// Note on redirecting multiple streams to the same file:
// If multiple streams are redirected to the same file by name then redirect the
// first by name and for the others use the stream reference from the first
// stream_redirector and the file name. This informs the class that the stream is
// 'attached' to the file. When attached the file is not closed when the stream is
// restored or redirected to another file/stream/buf. Otherwise, each would point
// to the same file file but with their own buffers so they end up overwiting each
// other since the put pointers are not in sync. This is handled automatically
// with the std streams redirection; note that only the first of these will report
// is_file_stream true, the others will report is_attached. This only operates if
// the optional file_name arguments are used on the stream& streambuf& redirects.
/////////////////////////////////////////////////////////////////////////////////
template<typename stream_type, typename fstream_type>
class stream_redirector
{
  public:
	stream_redirector() : from_stream(0), file_stream(0), orig_buf(0), _file_name(0) {}
	stream_redirector(stream_type& from_strm) : from_stream(0), file_stream(0), orig_buf(0), _file_name(0)
	{	set_stream(from_strm);
	}
	stream_redirector(stream_type& from_strm, const char* file_name) : from_stream(0), file_stream(0), orig_buf(0), _file_name(0)
	{	set_stream(from_strm);
		redirect(file_name);
	}
	stream_redirector(stream_type& from_strm, stream_type& into_strm, const char* file_name = 0) : from_stream(0), file_stream(0), orig_buf(0), _file_name(0)
	{	set_stream(from_strm);
		redirect(into_strm, file_name);
	}
	stream_redirector(stream_type& from_strm, STREAMBUF_TYPE& into_buf, const char* file_name = 0) : from_stream(0), file_stream(0), orig_buf(0), _file_name(0)
	{	set_stream(from_strm);
		redirect(into_buf, file_name);
	}
	~stream_redirector() { restore(); }

	// set/query the stream to be redirected
	void 			set_stream(stream_type& from_strm);
	stream_type&	get_stream()						{ return *from_stream; }
	void			operator=(stream_type& from_strm) 	{ set_stream(from_strm); }
	const stream_type&	get_stream()		const { return *from_stream; }
	operator const stream_type&()           const { return get_stream(); }
	operator stream_type&()             	      { return get_stream(); }
	// redirect to another stream/file
	bool 			redirect(const char* file_name);
	bool 			redirect(stream_type& into_strm, const char* file_name = 0);
	bool 			redirect(STREAMBUF_TYPE* into_buf, const char* file_name = 0);
	// to/from redirection operators (<,>) are duplicates since this class may be used for input or output streams
//	void			operator>(const char* file_name)  { redirect(file_name); }
//	void			operator>(stream_type& into_strm) { redirect(into_strm); }
//	void			operator>(stream_buf& into_buf)   { redirect(into_buf); }
//	void			operator<(const char* file_name)  { redirect(file_name); }
//	void			operator<(stream_type& into_strm) { redirect(into_strm); }
//	void			operator<(stream_buf& into_buf)   { redirect(into_buf); }
	// restore the ORIGINAL streambuf (not the previous one if multiple redirects)
	// returns true if the original stream was restored
	bool 			restore();
	// general inspectors
					// true if there is a valid from stream
	bool			is_stream() 			const { return from_stream != 0 ? true : false; }
					// true if the from stream is redirected to another stream
	bool			is_redirected() 		const { return from_stream != 0 && orig_buf != from_stream->rdbuf(); }
					// true if there is a file stream
	bool			is_file_stream() 		const { return file_stream != 0 ? true : false; }
					// true if redirected along with other streams to a shared file
	bool			is_attached() 			const { return file_stream == 0 && _file_name; }
	operator bool()                         const { return is_redirected(); }
	bool			operator!() 			const { return !is_redirected(); }
	fstream_type&	get_file_stream() 		      { return file_stream; }
	const fstream_type&	get_file_stream() 	const { return file_stream; }
	// get_file_name returns the name of file the stream is redirected into if this was done
	// via the function redirect(stream_type& from_strm, const char* file_name)
	// otherwise it returns an empty string
	const char* 	get_file_name() 		const { return _file_name ? _file_name : ""; }

  private:
	bool 			_redirect(STREAMBUF_TYPE* into_buf);
	bool			set_file_name(const char* file_name);

	stream_type		*from_stream;
	fstream_type	*file_stream;
	STREAMBUF_TYPE	*orig_buf;
	char			*_file_name;
};



/////////////////////////////////////////////////////////////////////////////////
// C++ streams redirection
// All of these functions utilize a mutex lock for multi-thread safe access.
//
// The odd duplication is to allow for the unfortunate possiblities that we may
// have both the new standard headers and the old .h ones.
// Cannot resolve this in header alone since Sun 6.2 compiler does not distinguish between
// :: and ::std in inline functions (at least it would not in this case).
//
// IMPORTANT NOTE:
// In Solaris (at least in 6.2 compiler) deadlocks occur when writing to cerr/clog
// when they are redirected to the same file via the C++ redirection. The low-level
// redirection is OK, as is high-level redirection to different files.
/////////////////////////////////////////////////////////////////////////////////
// redirect the streams; optional file_name arg to save the name for queries
bool redirect_cerr(ofstream& file, const char* file_name = 0);
inline bool redirect_stderr(ofstream& file, const char* file_name = 0) { return redirect_cerr(file, file_name); }
// if the file_name is a NULL pointer or null string the stream is restored
// - The following applies if not USING_CLASSIC_HEADERS -
// Checks if other std output streams are redirected to the same file and if so,
// uses the stream reference from the previously redirected std stream rather
// than using the file name to open the file (again). Otherwise, each opened
// file would point to the same file but with their own buffers so they would
// overwite each other since the put pointers are not in sync.
// When restoring, if the stream that was used to redirect to a file by name is
// restored first, then the other std streams that were redirected (by file name)
// to the same file will also be restored.
// - End comments for if not USING_CLASSIC_HEADERS -


#endif // REDIRECT_STREAM_HXX
