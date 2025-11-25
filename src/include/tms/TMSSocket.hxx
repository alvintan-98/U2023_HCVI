#ifndef TMSSOCKET_HXX
#define TMSSOCKET_HXX
//**************************************************************************
//
//             Copyright (C) LTX Corp. 1999.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Socket Classes for dealing with TMS. This set of classes
//               was created so that we could deal with sockets easily on
//               both the TMS and the Sparc.  Existing classes were either
//               tied to the Sparc or a bulky library.
//  History:     
//    03/31/99 EvB Created
//
//**************************************************************************

#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

#ifndef VXWORKS
#include <netdb.h>
#ifndef LINUX
#include <sys/conf.h>
#include <sys/filio.h>
#endif
#include <sys/ioctl.h>
#include <sys/socketvar.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/time.h>
#else
#include <hostLib.h>
#include <ioLib.h>
#include <sockLib.h>
#include <streams/stropts.h>
#include <net/socketvar.h>

typedef int socklen_t;
#endif

#include "ev_ns.hxx"

#ifndef SB_MAX
#define	SB_MAX		(64*1024)	/* max chars in sockbuf */
#endif

#ifndef LINUX_TARGET
#define LOCAL_HOST_IP    0x7F000001  // (127.0.0.1) 	Loopback
#else
#define SIM_HOST_IP      0x7F000001  // (127.0.0.1) 	Loopback
//	#define SIM_HOST_IP      0x9F4B3083  // (159.75.48.131) Loopback
#define LOCAL_HOST_IP    0xC0A80101  // (192.168.1.1) 	Server connection
#endif

#ifdef LINUX
#ifndef MAXHOSTNAMELEN
#define MAXHOSTNAMELEN	256
#endif
#endif

// List of classes 
class evt_SocketService;
class evt_SocketAddress;
class evt_SocketFullAddress;
class evt_StreamBuffer;
class evt_FileDescriptor;
class evt_TCPSocket;
class evt_SelectCallback;
class evt_SelectEntry;
class evt_Select;

// Callback Actions
enum evt_CallbackAction {
	CBA_Continue = 0,          // Continue processing, call any other remaining callbacks
	CBA_Stop = 1,              // Stop processing, block any remaining callbacks
	CBA_RemoveCallback = 2     // Remove this callback from the chain (NOTE: this
	                           //   does not remove a socket or fd from select.)
};

// File Descriptor Types
enum evt_FdType {
	FDT_Unknown = 0,
	FDT_FileDescriptor,
	FDT_Socket
};

// Callback types
typedef evt_CallbackAction (*evt_FdCallback) (evt_FileDescriptor&, evt_Select*);
typedef evt_CallbackAction (*evt_SockCallback) (evt_TCPSocket&, evt_Select*);

// ***************************** evt_SocketService ************************************

class evt_SocketService {
	private:
		int   service_port;
		char *service_name;
	public:
		// Default Constructor
		evt_SocketService(void) : service_port(0), service_name(NULL) { }

		// Constructor for Port specified as an INT
		evt_SocketService(int port) : service_name(NULL), service_port( htons( port ) ) { }

		// Copy Constructor for Port specified as an INT
		evt_SocketService& operator =(int port);

		// Constructor for Port specified as an STRING
		inline evt_SocketService(const char *port) : service_name(NULL) {
			operator =(port);
		}

		// Copy Constructor for Port specified as an STRING
		evt_SocketService& operator =(const char *port);

		// Copy Constructor
		inline evt_SocketService(const evt_SocketService &copy) : service_name(NULL) {
			operator =(copy);
		}

		// Copy operator
		evt_SocketService& operator =(const evt_SocketService &copy);

		// Get the port number
		inline int Port(void) /* future-const */ { 
			return service_port;
		}

		// Get the service name (only do this if we have to and then cache it)
		char* ServiceName(void);

		// Destructor
		~evt_SocketService(void) {
			if( service_name )
				delete service_name; 
		}
};

// ***************************** evt_SocketAddress ************************************

class evt_SocketAddress {
	private:
		struct in_addr          socket_addr;	// Socket Address Structure
		char                   *ip_number_str;	// The IP number as a string
		char                   *ip_name_str;	// The IP Address as a string
	public:

		// Construct a NULL address
		evt_SocketAddress();

		// Construct an address from an IP Value
		inline evt_SocketAddress(unsigned int addr) : ip_number_str(NULL),
				ip_name_str(NULL) {
			operator =(addr);
		}

		// Copy Construct an address from an IP Value
		evt_SocketAddress& operator =(unsigned int addr);

		// Construct an address from a string
		inline evt_SocketAddress(const char *addr) : ip_number_str(NULL),
				ip_name_str(NULL) {
			operator =(addr);
		}

		// Copy Construct an address from a string
		evt_SocketAddress& operator =(const char *addr);

		// Return the IP numerical address value
		unsigned int IPValue(void);

		// Return the IP Number
		char* IPNumber(void);

		// Return the IP Name
		char* IPName(void);

		// Destructor
		~evt_SocketAddress();
};

// *************************** evt_SocketFullAddress *********************************

class evt_SocketFullAddress {
		friend class evt_TCPSocket;
	private:
		evt_SocketService   fa_service;	  // The service
		evt_SocketAddress   fa_addr;      // The address
		struct sockaddr_in *fa_sock_addr; // We need this to make things with sockets go easily
	
		inline evt_SocketFullAddress(struct sockaddr_in saddr) : fa_sock_addr(NULL) {
			operator =(saddr);
		}

		evt_SocketFullAddress& operator =(struct sockaddr_in saddr);
		
		struct sockaddr_in* SockAddrIn(void);
	public:
		// Default Constructor
		inline evt_SocketFullAddress() : fa_service(), fa_addr(), fa_sock_addr(NULL) { }

		// Constructor (Local with port)
		inline evt_SocketFullAddress(int port) : fa_service(port), fa_addr(LOCAL_HOST_IP),
			fa_sock_addr(NULL) { }

		// Constructor (Local with port)
		evt_SocketFullAddress& operator =(int port);

		// Constructor (Local with port)
		inline evt_SocketFullAddress(const evt_SocketService serv) : fa_service(serv),
			fa_addr(LOCAL_HOST_IP), fa_sock_addr(NULL) { }

		// Constructor (Local with port)
		evt_SocketFullAddress& operator =(const evt_SocketService serv);

		// Constructor (Addressed with seperate port)
		inline evt_SocketFullAddress(const char *addr, int port) : fa_service(port),
			fa_addr(addr), fa_sock_addr(NULL) { }
		
		// Constructor (Addressed with seperate port)
		inline evt_SocketFullAddress(const char *addr, const char *port) :
				fa_service(port), fa_addr(addr), fa_sock_addr(NULL) { }
		
		// Constructor (Addressed with seperate port)
		inline evt_SocketFullAddress(const char *addr, const evt_SocketService port) :
				fa_service(port), fa_addr(addr), fa_sock_addr(NULL) { }

		// Constructor (Addressed with seperate port)
		inline evt_SocketFullAddress(const evt_SocketAddress addr, int port) :
				fa_service(port), fa_addr(addr), fa_sock_addr(NULL) { }
		
		// Constructor (Addressed with seperate port)
		inline evt_SocketFullAddress(const evt_SocketAddress addr, const char *port) :
			fa_service(port), fa_addr(addr), fa_sock_addr(NULL) { }
		
		// Constructor (Addressed with seperate port)
		inline evt_SocketFullAddress(const evt_SocketAddress addr,
				const evt_SocketService port) : fa_service(port), fa_addr(addr),
				fa_sock_addr(NULL) { }
		
		// Constructor (Port and host as string)
		inline evt_SocketFullAddress(const char* host) : fa_service(), fa_addr(),
				fa_sock_addr(NULL) {
			operator =(host);
		}

		// Constructor (Port and host as string)
		evt_SocketFullAddress& operator =(const char* host);

		// Constructor (Copy)
		inline evt_SocketFullAddress(const evt_SocketFullAddress &copy) :
				fa_sock_addr(NULL) {
			fa_service = copy.fa_service;
			fa_addr = copy.fa_addr;
		}

		// Constructor (Copy)
		evt_SocketFullAddress& operator =(const evt_SocketFullAddress &copy);

		// Set the port
		inline void SetPort(int port) {
			fa_service = port;
		}

		// Set the port
		inline void SetPort(const char *port) {
			fa_service = port;
		}

		// Set the port
		inline void SetPort(const evt_SocketService port) {
			fa_service = port;
		}

		// Set the address
		inline void SetAddress(unsigned int addr) {
			fa_addr = addr;
		}
		
		// Set the address
		inline void SetAddress(const char *addr) {
			fa_addr = addr;
		}

		// Set the address
		inline void SetAddress(const evt_SocketAddress &addr) {
			fa_addr = addr;
		}

		// Return the IP Name
		inline char* IPName(void) /* future-const */ {
			return fa_addr.IPName();
		}

		// Return the IP numerical address value
		inline unsigned int IPValue(void) /* future-const */ {
			return fa_addr.IPValue();
		}

		// Return the IP Number
		inline char* IPNumber(void) /* future-const */ {
			return fa_addr.IPNumber();
		}

		// Get the port number
		inline int Port(void) /* future-const */ { 
			return fa_service.Port();
		}

		// Get the service name (only do this if we have to and then cache it)
		inline char* ServiceName(void) /* future-const */ {
			return fa_service.ServiceName();
		}

		// Destructor 
		inline ~evt_SocketFullAddress() {
			if( fa_sock_addr )
				delete fa_sock_addr;
		}
};

// ********************************* evt_Error ***************************************

class evt_Error {
	private:
		int   error_errno;	   // Storage space for error number
		char *error_str;	   // Storage space for extra error string (not usually used)
	public:
		// Default constructor
		evt_Error() : error_errno(0), error_str(NULL) { }

		// Default Destructor
		~evt_Error();

		// Set the error
		void SetError(int num);

		// Get the current error number for the socket
		inline int Error(void) {
			return error_errno;
		}

		// Clear the error
		inline void ClearError(void) {
			error_errno = 0;
		}

		// Get an error string
		char* ErrorString(void);
};

// ****************************** evt_StreamBuffer ************************************

// In essence this is part of the evt_TCPSocket, but seperating it out made it easier
// to write the code.  This is why it has intimate knowledge of the socket.  If we don't
// use software buffering, we run into problems with the Nagel data-collection algorithms,
// If we're not going high speed, this is okay, but in speed dependant applications this is
// a killer, often adding 200ms delays.

class evt_StreamBuffer {
	private:
		evt_StreamBuffer();                       // Keep this private so parent has to be passed.
	private:
		char                  *stream_buf;
		char                  *stream_buf_ptr;
		int                    stream_buf_size;
		evt_FileDescriptor	  *stream_buf_parent;
	private:
		void internal_write_data(evt_Select *sel);
		
		void internal_write_data(char *buf, int len, evt_Select *sel);
	public:
		
		evt_StreamBuffer(evt_FileDescriptor &parent) : stream_buf(NULL),
				stream_buf_ptr(NULL), stream_buf_size(0), stream_buf_parent(&parent) { }

		// Set the buffer size
		void SetBufSize(int size);

		// Get The Buffer size
		inline int GetBufSize(void) {
			return stream_buf_size;
		}

		// Write data either to the buffer or directly
		void WriteData(char *buf, int len, evt_Select *sel = NULL);

		// Force the buffers to be written
		void Sync(evt_Select *sel = NULL);

		// Flush out the buffer without sending
		void Flush(void);

		// Destruct the buffer
		~evt_StreamBuffer();
};

// ****************************** evt_FileDescriptor **********************************

class evt_FileDescriptor {
	friend class evt_StreamBuffer;
	friend class evt_Select;
	friend evt_CallbackAction ReadData_SelectCallback(evt_FileDescriptor &fd, evt_Select *my_select);
	friend evt_CallbackAction WriteData_SelectCallback(evt_FileDescriptor &fd, evt_Select *my_select);
	private:
		evt_FdCallback    filed_close_callback;    // Address of close callback
	protected:
		int               filed_fd;                // File descriptor number
		evt_Error         filed_err;               // Error handling
		evt_StreamBuffer  filed_buf;               // Stream Buffer
		char             *filed_rbuf;              // Read location for Select based IO
		int               filed_rlen;              // Read length for Select based IO
		char             *filed_wbuf;              // Write location for Select based IO
		int               filed_wlen;              // Write length for Select based IO
	protected:
		// Virtual internal routines
		virtual void internal_create(void);
		virtual void internal_close(void);

		// Do the callbacks
		virtual void DoCloseCallback(void);
		
		// Get the raw Fd... for speed
		inline int GetRawFd() { return filed_fd; }

		// Set an error
		inline void SetError(int err) {
			if( errno != EWOULDBLOCK )
				filed_err.SetError(err);
		}
	public:
		// Default constructor (fd = -1)
		evt_FileDescriptor();

		// Constructor from an fd
		evt_FileDescriptor(int fd);
		
		// Constructor from another file descriptor
		evt_FileDescriptor(evt_FileDescriptor &other);
		
		// Copy constructor from another file descriptor
		evt_FileDescriptor& operator =(evt_FileDescriptor &other);

		// Default Destructor
		virtual ~evt_FileDescriptor(void) { }

		// Get the type of our fd
		virtual evt_FdType Type(void);

		// Set the Fd to a new value
		virtual void SetFd(int fd);

		// Read the file descriptor
		virtual int Fd(void);

		// Read the file descriptor
		virtual int FdIsNull(void);

		// Get the current error number for the socket
		virtual int Error(void) { return filed_err.Error(); }

		// Clear the error
		virtual void ClearError(void) { filed_err.ClearError(); }

		// Get an error string
		virtual char* ErrorString(void) { return filed_err.ErrorString(); }
		
		// Set the Close Callback
		virtual void SetCloseCallback(evt_FdCallback &close_callback);

		// This sets the software send buffer
		virtual void SetSendBufSize(int val);

		// This sets non-blocking mode
		virtual void SetNonBlocking(int val);

		// Read incoming socket traffic
		virtual void* ReadData(void *ptr, int len, evt_Select *sel = NULL);
		
		// Write the data to the socket/buffer
		virtual void WriteData(void *buf, int len, evt_Select *sel = NULL);

		// Synch the buffer with the real world
		virtual void Sync(evt_Select *sel = NULL);

		// Flush the buffer
		virtual void Flush(void);

		// Close the stream
		virtual void Close(void);
};

// ******************************** evt_TCPSocket *************************************

class evt_TCPSocket : public evt_FileDescriptor {
	friend class evt_StreamBuffer;
	private:
		enum evt_SocketFlags {
			SF_None = 0,
			SF_Bound = 1,
			SF_Listening = 2,
			SF_Connected = 4,
			SF_Closed = 8,
			SF_AutoClose = 16
		};

	private:
		evt_SocketFullAddress  socket_loc;        // Local side address
		evt_SocketFullAddress  socket_rem;        // Remote side address
		evt_SocketFlags        socket_flags;	  // status flags

	private:
		// Keep people from accidentally using these
		evt_TCPSocket(evt_TCPSocket&); 
		evt_TCPSocket& operator =(evt_TCPSocket&);
		
		// This is virtual, so we actually need a declaration.
		void SetFd(int) { }

		// Internal SetFd
		inline void SetFdInt(int fd) { evt_FileDescriptor::SetFd(fd); }
	private:
		void internal_create(void);

		void internal_bind(void);

		void internal_connect(void);

		void internal_close(void);

	public:
		// Constructor (Default)
		evt_TCPSocket();

		// Constructor (With local port)
		inline evt_TCPSocket(int port) : socket_loc(port) {
			internal_create();
		}

		// Constructor (With local port)
		inline evt_TCPSocket& operator =(int port);

		// Constructor (with an FD of an existing socket)
		// NOTE: Be very careful not to get port accidentally, you must explicitly convert it.
		evt_TCPSocket(evt_FileDescriptor fd);

		// Constructor (With local port)
		inline evt_TCPSocket(char *port) : socket_loc(port) {
			internal_create();
		}

		// Constructor (With local port)
		evt_TCPSocket& operator =(char *port);

		// Constructor (With local port)
		inline evt_TCPSocket(evt_SocketService port) : socket_loc(port) {
			internal_create();
		}

		// Constructor (With local port)
		evt_TCPSocket& operator =(evt_SocketService &port);
		
		// Access to the attributes of the local end of the socket
		inline evt_SocketFullAddress& Local(void) const {
			return (evt_SocketFullAddress&) socket_loc;
		}

		// Access to the attributes of the remote end of the socket
		inline evt_SocketFullAddress& Remote(void) const {
			return (evt_SocketFullAddress&) socket_rem;
		}

		// Get the type of our fd (virtual)
		evt_FdType Type(void);

		// This causes TCP to never delay and just send immediately
		void SetTCPNoDelay(int val);

		// This sets the socket send buffer
		void SetSocketSendBufSize(int val);

		// This sets the socket send buffer
		void SetSendBufSize(int val);

		// Is the socket open
		inline int IsOpen(void) {
			return !(socket_flags & SF_Closed);
		}

		// Is the socket open
		inline int IsConnected(void) {
			return (socket_flags & SF_Connected) != 0;
		}

		// Is the socket open
		inline int IsListening(void) {
			return (socket_flags & SF_Listening) != 0;
		}
		
		// Connect (localhost with port)
		inline void Connect(int port) {
			socket_rem = port;
			internal_connect();
		}

		// Connect (localhost with port)
		inline void Connect(const evt_SocketService port) {
			socket_rem = port;
			internal_connect();
		}

		// Connect (remote host)
		inline void Connect(const char *host, int port) {
			socket_rem = port;
			socket_rem.SetAddress(host);
			internal_connect();
		}

		// Connect (remote host)
		inline void Connect(const char *host, const char *port) {
			socket_rem = port;
			socket_rem.SetAddress(host);
			internal_connect();
		}
		
		// Connect (remote host)
		inline void Connect(const char *host, const evt_SocketService port) {
			socket_rem = port;
			socket_rem.SetAddress(host);
			internal_connect();
		}

		// Connect (remote host or local host with port)
		inline void Connect(const char *addr) {
			socket_rem = addr;
			internal_connect();
		}

		// Bind a socket
		void Bind(void) {
			internal_bind();
		}

		// Listen on bound port
		void Listen(void);

		// Accept a socket
		evt_TCPSocket *Accept(void);

		// Destructor call
		~evt_TCPSocket();
};

// ****************************** evt_SelectCallback ***********************************

#define EVT_NUM_CALLBACKS 3

enum evt_SelectCallbacks {
	evt_ReadCallback = 0,
	evt_WriteCallback,
	evt_ExceptCallback
};

class evt_SelectCallback {
	private:	
		// This should never get called
		evt_SelectCallback();
	private:
		union {
			evt_FdCallback   fd;
			evt_SockCallback sock;
		}                           scall_callback;	// Holder for the callback
		evt_SelectCallback         *scall_next;		// Chain to the next callback
		evt_SelectCallback         *scall_prev;		// Chain to the previous callback
		evt_SelectEntry            *scall_parent;	// Parent object
	private:
		// Remove ourself
		void internal_remove(void);

		// Find a callback in the list
		evt_SelectCallback* internal_find(void *find_call);

		// Insert ourself (If it's the beginning of the list, maintain the object as the beginning)
		evt_SelectCallback* internal_insert(void);

		// Append ourself
		evt_SelectCallback* internal_append(void);
	public:
		// Default constructor
		evt_SelectCallback(evt_SelectEntry &parent) : scall_parent(&parent),
				scall_next(NULL), scall_prev(NULL) {
			scall_callback.fd = NULL;
		}
	
		// Construct from a fd callback
		inline evt_SelectCallback(evt_SelectEntry &parent, evt_FdCallback fd_call) :
				scall_parent(&parent), scall_next(NULL), scall_prev(NULL) {
			operator=(fd_call);
		}
	
		// Construct from a socket callback
		inline evt_SelectCallback(evt_SelectEntry &parent, evt_SockCallback sock_call) :
				scall_parent(&parent), scall_next(NULL), scall_prev(NULL) {
			operator=(sock_call);
		}

		// Construct from a select callback
		inline evt_SelectCallback(evt_SelectEntry &parent, evt_SelectCallback &sel_call) :
				scall_parent(&parent), scall_next(NULL), scall_prev(NULL) {
			operator=(sel_call);
		}
		
		// Default destructor
		~evt_SelectCallback();

		// Copy from a FD callback
		evt_SelectCallback& operator =(evt_FdCallback fd_call);
	
		// Copy from a Socket Callback
		evt_SelectCallback& operator =(evt_SockCallback sock_call);

		// Copy from a Select Callback
		evt_SelectCallback& operator =(evt_SelectCallback &sel_call);
		
		// Get the next callback
		evt_SelectCallback* Next(void) {
			return scall_next;
		}
		// Remove an FD callback
		void Remove(evt_FdCallback fd_call);
		
		// Remove a socket callback
		void Remove(evt_SockCallback sock_call);
		
		// Replace an FD callback
		void Replace(evt_FdCallback ofd_call, evt_FdCallback nfd_call);
		
		// Replace a socket callback
		void Replace(evt_SockCallback osock_call, evt_SockCallback nsock_call);
		
		// Insert a callback from a FD callback
		void Insert(evt_FdCallback fd_call);

		// Insert a callback from a socket callback
		void Insert(evt_SockCallback sock_call);

		// Clear the callback
		void ClearCallback(void) {
			scall_callback.fd = NULL;
		}

		// Do the callback
		int DoCallback(void *object);

		// Is the callback active?
		int IsActive(void) { return scall_callback.fd != NULL; }
};

// ******************************* evt_SelectEntry *************************************

class evt_SelectEntry {
	friend class evt_SelectCallback;
	private:	
		// This should never get called
		evt_SelectEntry();
	private:
		union {
			evt_FileDescriptor *fd;
			evt_TCPSocket      *sock;
		}                             sent_obj;	      // Holder for the object
		evt_SelectCallback          **sent_calls;     // Callbacks
		evt_FdType                    sent_type;      // Type designator for callback
		evt_Select                   *sent_parent;    // Our parent
	private:
		// Create the select entry callback lookup tables
		void internal_create(void);
	public:

		// Constructor for File descriptors
		evt_SelectEntry( evt_Select &parent, evt_FileDescriptor &fd );

		// Constructor for TCP sockets 
		evt_SelectEntry( evt_Select &parent, evt_TCPSocket &sock );
		
		// Get the Fd
		int Fd(void) { return sent_obj.fd->Fd(); }

		// Default destructor
		~evt_SelectEntry();

		// Find out if this is a specified fd
		int operator ==(evt_FileDescriptor &fd);
		
		// Find out if this is a specified socket
		int operator ==(evt_TCPSocket &sock);
		
		// Find the callback/entry type
		evt_FdType Type() { return sent_type; }

		// Do a specified callback
		int DoCallback(evt_SelectCallbacks type);
		
		// Insert a specified callback (File Descriptor)
		void InsertCallback(evt_SelectCallbacks type, evt_FdCallback fd);

		// Insert a specified callback (TCP Socket)
		void InsertCallback(evt_SelectCallbacks type, evt_SockCallback sock);
		
		// Append a specified callback (File Descriptor)
		void AppendCallback(evt_SelectCallbacks type, evt_FdCallback fd);

		// Append a specified callback (TCP Socket)
		void AppendCallback(evt_SelectCallbacks type, evt_SockCallback sock);
};

// ********************************** evt_Select ***************************************

class evt_Select {
	friend class evt_SelectEntry;
	private:
		evt_SelectEntry **select_ents;               // These are our selection entries
		int               select_next_ent;           // Offset of the next open entry
		int               select_num;                // This is the number of fds
		int               select_tot_num;            // This is the number of fds we have space for
		fd_set            select_masks[EVT_NUM_CALLBACKS];  // The fd masks
		struct timeval    select_timeout;            // This is the default timeout
		evt_Error         select_error;              // Holder for any errors
		int               select_max_fd;             // Hold the max used fd
		int               select_ignoreint;          // Ignore interrupts?
	private:
		// Update the internal masks
		void internal_update_mask(evt_SelectEntry &ent, evt_SelectCallbacks type,
			int active);
		
		// Pull out an element based on address
		void internal_remove(int off);

		// Do a selection with a timeout
		int internal_select(struct timeval *time_wait);

		// Resize the selection entry array
		void internal_resize_incr(void);

		// Find the next open entry space
		void internal_find_next_ent(void);
	public:
		// Default constructor
		evt_Select();

		// Add an fd to the select
		evt_SelectEntry* Add(evt_FileDescriptor &fd);

		// Add a socket to the select
		evt_SelectEntry* Add(evt_TCPSocket &sock);

 		// Find an fd to the select
		evt_SelectEntry* Find(evt_FileDescriptor &fd);

		// Find a socket to the select
		evt_SelectEntry* Find(evt_TCPSocket &sock);
	 
		// Remove an fd from the select
		void Remove(evt_FileDescriptor &fd);

		// Remove a socket from the select
		void Remove(evt_TCPSocket &sock);

		// Find the number of elements in the select
		int Number(void) { return select_num; }

		// Get the current error number for the socket
		int Error(void) { return select_error.Error(); }

		// Clear the error
		void ClearError(void) { select_error.ClearError(); }

		// Get an error string
		char* ErrorString(void) { return select_error.ErrorString(); }
		
		// Set the timeoud on Select checks
		void SetTimeout(int sec, int usec);

		// Set this to 1 to ignore interrupts (0 to break out on interrupt)
		void SetIgnoreInterrupt(int val);

		// Do a check on select
		void Check(void);

		// Wait for select data
		void Wait(void);

		// Default destructor
		~evt_Select();
};

#endif /* TMSSOCKET_HXX */
