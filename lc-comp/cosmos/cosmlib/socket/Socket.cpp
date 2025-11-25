//-----------------------------------------------------------------------------
/*
Copyright LTX-Credence Corp. unpublished work, created 2010. This computer
program includes Confidential, Proprietary Information and is a Trade Secret
of LTX-Credence Corp. All use, disclosure, and/or reproduction is prohibited
unless authorized in writing. All Rights Reserved.
*/
//-----------------------------------------------------------------------------

#include "Socket.h"
#include <netdb.h>
#include <sys/ioctl.h>
#include <stdexcept>
#include <unistd.h>
#include <cstring> // For GCC 4.3 compatibility (memset declaration)
#include <fcntl.h>

using namespace LTXC::Cosmos;

const int INVALID_SOCKET = -1;
const int SOCKET_ERROR   = -1;


//-----------------------------------------------------------------------------
/**
* @class LTXC::Cosmos::Socket
*
* This class provides an IOStream wrapper around sockets. It encapsulates
* and hides the low-level details of creating and connecting the socket.
* The class inherits from std::iostream. This permits the type-safe C++
* stream operators "<<" and ">>" to be used for sending/receiving data
* to/from the socket.

* @par
* <B>Example usage:</B>
* @verbatim
* Socket *socket = new Socket("some_hostname", some_port);
* *socket << "Hello" << std::endl;
* *socket >> reply;
* @endverbatim
*
* @sa LTXC::Cosmos::Socket::Buffer
*/
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
* Constructor to connect to a known port on a known host.
* Creates a socket which is connected to the specified port on the specified
* host.
*
* @param hostname the name of the host to connect to
* @param port the port number to connect to on that host
* @exception std::runtime_error unable to create the socket.
*/
//-----------------------------------------------------------------------------

Socket::Socket(const char *hostname, unsigned short port)
: std::iostream(&buffer)
{
	// Initialize just in case we fail later.

	sock = INVALID_SOCKET;
	owns = true;

	// Lets find the IP address of the host.

	struct hostent *host = gethostbyname(hostname);
	if (host == 0)
		throw std::runtime_error("Unrecognized host");
	if (host->h_addrtype != AF_INET)
		throw std::runtime_error("Host does not support internet protocol");

	// Create the underlying raw TCP socket.

	sock = socket(AF_INET, SOCK_STREAM, 0);
	if (sock == INVALID_SOCKET)
		throw std::runtime_error("Cannot create socket");
	fcntl(sock, F_SETFD, FD_CLOEXEC);

	struct linger linger = {1, 60};
	if (setsockopt(sock, SOL_SOCKET, SO_LINGER, (char *)&linger, sizeof(linger)) < 0)
	{
		(void) close(sock);
		throw std::runtime_error("Cannot linger on the socket");
	}

	// Connect the socket to the port on the host.

	struct sockaddr_in addr;
	memset((char *)&addr, 0, sizeof(addr));
	memcpy((char *)&addr.sin_addr, (char *)host->h_addr, host->h_length);
	addr.sin_family = host->h_addrtype;
	addr.sin_port = htons(port);

	if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) == SOCKET_ERROR)
	{
		(void) close(sock);
		throw std::runtime_error("Cannot connect to the socket on the host");
	}

	// All done, so tell the file buffer about the handle.

	buffer.Attach(sock);
}


//-----------------------------------------------------------------------------
/**
* Constructor to wrap an already opened socket.
* Creates a wrapper around an already opened socket.
*
* @param file_descriptor the handle of the underlying socket to be wrapped.
* @exception std::runtime_error unable to create the socket.
*
* @warning
* After constructing a Socket using this method, the Socket instance owns
* the handle. When the instance is deleted, the underlying socket will
* be closed automatically.
*/
//-----------------------------------------------------------------------------

Socket::Socket(int file_descriptor)
: std::iostream(&buffer)
{
	// Remember and validate.

	sock = file_descriptor;
	owns = false;

	if (sock == INVALID_SOCKET)
		throw std::runtime_error("Cannot use socket");

	// Tell the file buffer about the handle.

	buffer.Attach(sock);
}


//-----------------------------------------------------------------------------
/**
* Closes the socket.
* Cleans up by closing the underlying socket. If there is any buffered
* data that has not yet been written, it is flushed before the socket is
* closed.
*/
//-----------------------------------------------------------------------------

Socket::~Socket()
{
	// Flush the buffer to make sure everything has been
	// written to the socket before we go away.

	buffer.pubsync();

	if (owns && (sock != INVALID_SOCKET))
		(void) close(sock);
}


//-----------------------------------------------------------------------------
/**
* Gets the handle of the underlying socket.
* This method returns the handle of the underlying socket.
* It is written as an operator to allow the Socket class to easily coexist
* with traditional socket functions.
* 
* @return the underlying handle.
*
* <B>Example usage:</B>
* @verbatim
* Socket socket("some_hostname", some_port);
* 
* if (socket.IsOk()
*     write(socket, "Hello", 5);
* @endverbatim
* 
* @warning Be very careful mixing read/writes with C++ stream operators "<<"
* and ">>" as the stream buffering may interfer with the expected input/output
* order.
*/
//-----------------------------------------------------------------------------

Socket::operator int() const
{
	return sock;
}


//-----------------------------------------------------------------------------
/*! \class LTXC::Cosmos::Socket::Buffer
* This class implements an IOStream buffer. It provides a line-buffered
* strategy that can be used when streaming to/from a socket. It supports
* both input (reading) and output (writing). This class is intended to be
* used with the LTXC::Socket IOStream class.
* 
* \par
* <B>Example usage:</B>
* \verbatim
* LTXC::Cosmos::Socket::Buffer buffer;
* std::iostream stream;
* 
* int fd = open("xyz", O_RDWR);
* buffer.Attach(fd);
* stream.init(&buffer);
* 
* stream << "Hello world!" << std::endl;
* \endverbatim
* 
* \sa LTXC::Cosmos::Socket
*/
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//! Default constructor.
/*! Initializes the private variables to acceptable defaults. The socket
	handle needs to be set to a real value by using the Attach() method
	before the buffer is first accessed. Otherwise any calls to read()/write()
	will fail (as expected) and the relevant calling method will return EOF.

	\sa Attach()
*/
//-----------------------------------------------------------------------------

Socket::Buffer::Buffer()
: std::streambuf()
{
	// Its ok to set the socket handle to invalid. It should be overwritten
	// by a real handle value using the Attach() method, but even if it isn't
	// the INVALID_SOCKET will work "correctly". Any calls to read()/write()
	// using -1 will fail as expected and the relevant calling method will
	// return EOF.

	sock = INVALID_SOCKET;

	// Tell our parent (the std::streambuf) about our "get" and "put"
	// buffers. The get buffer extends from the start of the get_buffer
	// to its end (which is pointed to by &_buffer[BUFFER_SIZE]). The
	// current location pointer within the get buffer is also set to
	// the end of the buffer to signify that the buffer is empty.
	// The put buffer is similar, but for some reason the interface
	// does not need to be told the current location within the buffer,
	// it always assumes that it is at the start of the buffer.

	setg(get_buffer, &get_buffer[BUFFER_SIZE], &get_buffer[BUFFER_SIZE]);
	setp(put_buffer, &put_buffer[BUFFER_SIZE]);
}


//-----------------------------------------------------------------------------
//! The destructor.
/*! This destructor does nothing. It assumes that the "put" buffer has already
	been flushed out to the socket.
*/
//-----------------------------------------------------------------------------

Socket::Buffer::~Buffer()
{
}


//-----------------------------------------------------------------------------
//! Tells the buffer what socket it should be talking to.
/*! This method tells the buffer what socket it should be talking to for
	reading or writing. If the socket has been opened for writing,
	then the stream insert operator "<<" can be used on the stream. If the
	socket has been opened for reading, then the stream extract operator
	">>" can be used. If the socket was opened for reading and writing,
	then both operators can be used on the stream.

	\param file_descriptor the socket handle to talk to.

	\warning
	This routine performs no validation of the socket handle parameter, it
	accepts any integer value (even for example -1 and MAXINT). However if an
	invalid socket handle was specified, the first time the stream is
	accessed it will return EOF.
*/
//-----------------------------------------------------------------------------

void Socket::Buffer::Attach(int file_descriptor)
{
	sock = file_descriptor;
}


//-----------------------------------------------------------------------------
//! Implements the overflow() interface required by our parent (std::streambuf) class.
/*! This method is called whenever the "put" buffer has filled up and needs to
	be emptied. It is emptied by writing the entire contents of the buffer to
	the socket.

	\param c the character to insert into the buffer after it has been emptied.

	\return the character that was passed in to us, or EOF if there was any
	write failure.

	\warning
	If the socket handle hasn't been initialized yet, EOF will be returned to
	the caller.
*/
//-----------------------------------------------------------------------------

int Socket::Buffer::overflow(int c)
{
	if (::write(sock, put_buffer, BUFFER_SIZE) != BUFFER_SIZE)
		return traits::eof();

	if (c != traits::eof())
	{
		// Reset the buffer and insert the character at the start
		// (hence call setp with &put_buffer[1] not &put_buffer[0].

		put_buffer[0] = c;
		setp(&put_buffer[1], &put_buffer[BUFFER_SIZE]);
	}

	return c;
}


//-----------------------------------------------------------------------------
//! Implements the sync() interface required by our parent (std::streambuf) class.
/*! This method is called whenever the parent class decides that the buffer
	should be written immediately. This will happen if the user explictly calls
	the IOStream's flush() method or if they write an endl to the stream.

	\return zero if everything was successful, or EOF if there was any write
	failure.

	\warning
	If the socket handle hasn't been initialized yet, EOF will be returned to
	the caller.

	\todo
	Handle EINTR for all reads and writes.
*/
//-----------------------------------------------------------------------------

int Socket::Buffer::sync()
{
	int len = pptr() - put_buffer;
	char *ptr = put_buffer;

	// Make sure we have something to flush out. When a Socket is being
	// deleted, it will call the buffer's pubsync() method (which then
	// calls this method). However, the underlying socket may already
	// have been disconnected at that time. Hence, we don't want to call
	// write() if we don't have to because the write would fail and then
	// we would incorrectly return eof (even though nothing had to be
	// written).

	while (len > 0)
	{
		int sent = ::write(sock, ptr, len);
		if (sent == SOCKET_ERROR)
			return traits::eof();

		len -= sent;
		ptr += sent;
	}

	// Reset the buffer back to the start.

	setp(put_buffer, &put_buffer[BUFFER_SIZE]);

	return 0;
}


//-----------------------------------------------------------------------------
//! Implements the underflow() interface required by our parent (std::streambuf) class.
/*! This method is called whenever the "get" buffer has emptied and needs to be
	filled in again. It is filled in by reading the contents of the socket into
	the buffer.

	\return the first character that was read, or EOF if there was any read
	failure.

	\warning
	If the socket handle hasn't been initialized yet, EOF will be returned to
	the caller.

	\sa uflow()
*/
//-----------------------------------------------------------------------------

int Socket::Buffer::underflow()
{
	int len = ::read(sock, get_buffer, BUFFER_SIZE);
	if ((len == 0) || (len == SOCKET_ERROR))
		return traits::eof();

	// Let our parent know how much we read.

	setg(get_buffer, get_buffer, &get_buffer[len]);

	// Return the first character read but don't increment the "get" buffer
	// because this routine isn't supposed to consume the character. Its
	// supposed to just leave it in the buffer so it can be read again.
	// This will happen if the user called the IOStreams peek() method.

	return (*get_buffer & 0xff);
}


//-----------------------------------------------------------------------------
//! Implements the showmanyc() interface required by our parent (std::streambuf) class.
/*! This method is called whenever the parent class wants to know how many
	characters are available to be read immediately. This is useful to know so
	that an IOStream's caller will know whether an input operation is going to
	stall waiting for input or not.

	\par
	This method returns how many characters are available that have not yet
	been read into the get buffer. It is not supposed to count characters that
	are already in the "get" buffer as our parent class can count them itself.

	\return the number of characters available to be read, or EOF if there was
	any failure.

	\warning
	If the socket handle hasn't been initialized yet, EOF will be returned to
	the caller.
*/
//-----------------------------------------------------------------------------

std::streamsize Socket::Buffer::showmanyc()
{
	// Is anything waiting on the socket?

	/*unsigned long len;
	if (ioctlsocket(sock, FIONREAD, &len) == -1)
		return (traits::eof());

	return (len);*/

        int i = 0;
        ::ioctl(sock, FIONREAD, &i);
        return i;
}

