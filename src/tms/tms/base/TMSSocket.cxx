//**************************************************************************
//
//             Copyright (C) LTX Corp. 1999.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Socket Classes for dealing with TMS.  This set of classes
//               was created so that we could deal with sockets easily on
//               both the TMS and the Sparc.  Existing classes were either
//               tied to the Sparc or a bulky library.
//  History:     
//    03/31/99 EvB Created
//
//**************************************************************************

#include <RunTimeData.hxx>
#include <tms/TMSSocket.hxx>
#include <stdlib.h>
#include <errno.h>

static unsigned long local_ip_number = 0xFFFFFFFF;

static unsigned long GetLocalIPNumber(void) {
	if( local_ip_number == 0xFFFFFFFF ) {
		char buf[MAXHOSTNAMELEN];

		if( gethostname(buf, MAXHOSTNAMELEN) == -1 ) {
			return local_ip_number = 0;
		}

#ifdef VXWORKS
		unsigned long unix_addr = hostGetByName( (char*) buf);
	
		if( unix_addr == ERROR ) {
			return local_ip_number = 0;
		}

		local_ip_number = unix_addr;
#else
		char buf_host[1024];
		int rc, err;
		struct hostent hbuf;
		struct hostent *ent;

		rc = gethostbyname_r(buf, &hbuf, buf_host, 1024, &ent, &err);

		if (0 != rc || NULL == ent)
		{
			perror("GetLocalIPNumber : gethostbyname_r");
			return local_ip_number = 0;
		}

#if 0
		printf ( "  ==========>>>>>>>>>>>>>  hostent : length = %d  <<<<<<<<<<<<<==============\n",
				ent->h_length );
		char  **listPtr = ent->h_addr_list;
		int idx = 0;
		for ( struct in_addr *ptr = (struct in_addr *)(listPtr[ 0 ]); ptr != NULL;  idx++ )
		{
			ptr = (struct in_addr *)(listPtr[ idx ]);
			if ( ptr )
		printf ( "  ==========>>>>>>>>>  hostent : addr %d : %x  '%s'  <<<<<<<<<==============\n", 
					idx, *ptr, EV_NS( inet_ntoa( *ptr ) ) );
		}
#endif
		local_ip_number = *( (unsigned long*) ent->h_addr_list[0] );
#endif

	}
#ifndef LINUX_TARGET
	return local_ip_number;					//	network byte order
#else
#if	defined(PHASE_EXEC_LIB)
	if ( ! tr_sp->hwp_to_hw)
	{
		return local_ip_number;				//	network byte order
	}
	return htonl( LOCAL_HOST_IP );			//	network byte order
#elif defined ( PHASE_TMS_SIM )
	return local_ip_number;					//	network byte order
#else 
	return local_ip_number;					//	network byte order
#endif
#endif
}

// ***************************** evt_SocketService ************************************

// Copy Constructor for Port specified as an INT
evt_SocketService& evt_SocketService::
operator =(int port) {
	if( service_name )
		delete service_name;

	service_name = NULL;
	service_port = htons( port );

	return *this;
}

// Copy Constructor for Port specified as an STRING
evt_SocketService& evt_SocketService::
operator =(const char *port) {
	int portn = atoi(port);

	if( service_name )
		delete service_name;

#ifndef VXWORKS
	if( !portn ) {
		int rc;
		struct servent result_buf;
		struct servent *sent;
		char buf_serv[1024];

		rc = getservbyname_r(port, NULL, &result_buf, buf_serv, 1024, &sent);
		if (rc != 0)
		{
			errno = rc;
			fprintf(stderr, "error: evt_SocketService::operator = : getservbyname_r\n");
		}
		if( sent ) {
			// Get the port number
			service_port = sent->s_port;

			// Might as well get the name while we're here
			service_name = new char[strlen( sent->s_name )+1]; 
			strcpy( service_name, sent->s_name );

			// We are done
			return *this;
		}
	}
#endif
	service_port = portn;		//	since entry is character based, no byte swapping

	return *this;
}

// Copy operator
evt_SocketService& evt_SocketService::
operator =(const evt_SocketService &copy) {
	if (this==&copy) return *this;
	if( service_name )
		delete service_name;

	service_port = copy.service_port;
	service_name = new char[strlen( copy.service_name )+1]; 
	strcpy( service_name, copy.service_name );
	return *this;
}

// Get the service name (only do this if we have to and then cache it)
char* evt_SocketService::
ServiceName(void) /* future-const */ {
	if( service_name == NULL ) {
#ifndef VXWORKS
		char Buf[1024];
		struct servent serv_st, *sent;
		if (!getservbyport_r(service_port, NULL, &serv_st, Buf, 1024, &sent))
		{
			fprintf(stderr, "evt_SocketService::ServiceName : getservbyport_r failed");
			return NULL;
		}

		if( sent ) {
			service_name = new char[strlen( sent->s_name )+1]; 
			strcpy( service_name, sent->s_name );
		} else {
			service_name = new char[10];
			sprintf(service_name, "%d", service_port);
		}
#else
		service_name = new char[10];
		sprintf(service_name, "%d", service_port);
#endif
	}
	return service_name;
}

// ***************************** evt_SocketAddress ************************************
		
// Construct a NULL address
evt_SocketAddress::
evt_SocketAddress() : ip_number_str(NULL), ip_name_str(NULL) {
	socket_addr.s_addr = htonl( INADDR_ANY );
}

// Copy Construct an address from an IP Value
evt_SocketAddress& evt_SocketAddress::
operator =(unsigned long addr) {
	if( ip_number_str )	{
		delete ip_number_str;
		ip_number_str = NULL;
	}

	if( ip_name_str ) {
		delete[] ip_name_str;
		ip_name_str = NULL;
	}
	socket_addr.s_addr = htonl( addr );
	return *this;
}

evt_SocketAddress& evt_SocketAddress::
operator =(const char *addr) {
	unsigned long uladdr = (unsigned long) inet_addr( addr );
	if( uladdr != -1 ) {
		return operator =(uladdr);
	}

	if( ip_number_str )	{
		delete ip_number_str;
		ip_number_str = NULL;
	}

	if( ip_name_str ) {
		delete ip_name_str;
		ip_name_str = NULL;
	}
#ifdef VXWORKS
	unsigned long unix_addr = hostGetByName( (char*) addr);
	
	if( unix_addr == ERROR ) {
		socket_addr.s_addr = INADDR_ANY;
	} else {
		socket_addr.s_addr = unix_addr;

		ip_name_str = new char[ strlen( addr ) + 1 ];
		strcpy( ip_name_str, addr );
	}
#else
        char buf_host[1024];
        int rc, err;
        struct hostent hbuf;
        struct hostent *ent;

		rc = gethostbyname_r(addr, &hbuf, buf_host, 1024, &ent, &err);

        if (0 != rc || NULL == ent)
        {
            perror("evt_SocketAddress::operator = : gethostbyname_r");
            socket_addr.s_addr = INADDR_ANY;
        }
        else
        {
		socket_addr.s_addr = *( (unsigned long*) ent->h_addr_list[0] );

		// Might as well copy the name while we have it available
		if( ent->h_name ) {
			ip_name_str = new char[ strlen( ent->h_name ) + 1 ];
			strcpy( ip_name_str, ent->h_name );
		} else {
			ip_name_str = new char[ strlen( addr ) + 1 ];
			strcpy( ip_name_str, addr );
		}
	}
#endif
	return *this;
}

// Return the IP numerical address value
unsigned long evt_SocketAddress::
IPValue(void) /* future-const */ {
	return socket_addr.s_addr;
}

// Return the IP Number
char* evt_SocketAddress::
IPNumber(void) /* future-const */ {
	// Only create this the first time we need it and cache it.
	if( ip_number_str == NULL ) {
		char buf[20];
		unsigned long ipv = ntohl( IPValue() );
		unsigned char *ip = (unsigned char*) &ipv;

		sprintf(buf, "%d.%d.%d.%d", ip[0], ip[1], ip[2], ip[3] );
		ip_number_str = new char[ strlen( buf ) + 1 ];
		strcpy( ip_number_str, buf );
	}
	return ip_number_str;
}

// Return the IP Name
char* evt_SocketAddress::
IPName(void) /* future-const */ {
	// Only create this the first time we need it and cache it.
	if( ip_name_str == NULL ) {
		if( IPValue() == 0x00000000 ) {
			ip_name_str = new char[ 10 ];
			strcpy( ip_name_str, "localhost" );
			return ip_name_str;
		}

#ifdef VXWORKS
		char host_name[MAXHOSTNAMELEN+1];
		if( hostGetByAddr( socket_addr.s_addr, (char*) &host_name ) == ERROR ) {
			IPNumber();
			ip_name_str = new char[ strlen( ip_number_str ) + 1 ];
			strcpy( ip_name_str, ip_number_str );
		} else {
			ip_name_str = new char[ strlen( host_name ) + 1 ];
			strcpy( ip_name_str, host_name );
		}
#else
		int err;
		struct hostent ret, *ent;
		char buf[1024];
		if (gethostbyaddr_r((char*) &socket_addr, sizeof(socket_addr), AF_INET, &ret, buf, 1024, &ent, &err))
		{
			fprintf(stderr, "evt_SocketAddress::IPName : gethostbyaddr_r failed");
			return IPNumber();
		}

		if( ent == NULL && errno == TRY_AGAIN ) {
			return IPNumber();
		} else if( ent == NULL || ent->h_name == NULL ) {
			IPNumber();
			ip_name_str = new char[ strlen( ip_number_str ) + 1 ];
			strcpy( ip_name_str, ip_number_str );
		} else {
			ip_name_str = new char[ strlen( ent->h_name ) + 1 ];
			strcpy( ip_name_str, ent->h_name );
		}
#endif
	}
	return ip_name_str;
}

evt_SocketAddress::
~evt_SocketAddress() {
	if( ip_number_str )
		delete ip_number_str;

	if( ip_name_str )
		delete ip_name_str;
}

// *************************** evt_SocketFullAddress *********************************

evt_SocketFullAddress& evt_SocketFullAddress::
operator =(struct sockaddr_in saddr) {
	if( fa_sock_addr ) {
		delete fa_sock_addr;
		fa_sock_addr = NULL;
	}

	fa_addr = saddr.sin_addr.s_addr;
	fa_service = saddr.sin_port;
	
	return *this;
}

struct sockaddr_in* evt_SocketFullAddress::
SockAddrIn(void) {
	if( fa_sock_addr == NULL )
		fa_sock_addr = new struct sockaddr_in;
	
	memset( fa_sock_addr, 0, sizeof( struct sockaddr_in ) );
	fa_sock_addr->sin_family = AF_INET;
	fa_sock_addr->sin_addr.s_addr = fa_addr.IPValue();
	fa_sock_addr->sin_port = fa_service.Port();

#if 0
	printf( "    $$$$$$$$$$$$$$$$$$   sin_family %x : sin_addr %x : sin_port %x <%d>\n", 
		fa_sock_addr->sin_family, fa_sock_addr->sin_addr.s_addr, fa_sock_addr->sin_port, fa_sock_addr->sin_port );
#endif

	return fa_sock_addr;
}

// Constructor (Local with port)
evt_SocketFullAddress& evt_SocketFullAddress::
operator =(int port) {
	if( fa_sock_addr ) {
		delete fa_sock_addr;
		fa_sock_addr = NULL;
	}

	fa_service = port;
	fa_addr = LOCAL_HOST_IP;
	return *this;
}

// Constructor (Local with port)
evt_SocketFullAddress& evt_SocketFullAddress::
operator =(const evt_SocketService serv) {
	if( fa_sock_addr ) {
		delete fa_sock_addr;
		fa_sock_addr = NULL;
	}

	fa_service = serv;
	fa_addr = LOCAL_HOST_IP;
	return *this;
}

// Constructor (Port and host as string)
evt_SocketFullAddress& evt_SocketFullAddress::
operator =(const char* host) {
	if( fa_sock_addr ) {
		delete fa_sock_addr;
		fa_sock_addr = NULL;
	}

	if( !host ) {
		fa_addr = (unsigned long)INADDR_ANY;
		return *this;
	}

	char *off;
	if( !( off = (char*) strchr(host, ' ') ) && !( off = (char*) strchr(host, ':') ) ) {
		fa_service = host;
		return *this;
	}

	char buf[4096];
	strncpy(buf, host, off - host);
	buf[off - host] = '\0';
	fa_addr = buf;
	strcpy(buf, off + 1 );
	fa_service = buf;

	return *this;
}

// Constructor (Copy)
evt_SocketFullAddress& evt_SocketFullAddress::
operator =(const evt_SocketFullAddress &copy) {
	if (this==&copy) return *this;
	if( fa_sock_addr ) {
		delete fa_sock_addr;
		fa_sock_addr = NULL;
	}

	fa_service = copy.fa_service;
	fa_addr = copy.fa_addr;
	return *this;
}

// ********************************* evt_Error ***************************************
		
// Default Destructor
evt_Error::
~evt_Error() {
	if( error_str )
            delete error_str;
        error_str = NULL;
}

// Set the error
void evt_Error::
SetError(int num) {
	if( error_str )
            delete error_str;
        error_str = NULL;
	error_errno = num;
	//print it out
	//	printf("Error: %s\n", strerror(error_errno));
}

// Get an error string
char* evt_Error::
ErrorString(void) {
	if( !error_str ) {
        char szError[1024];
		return (char *)EV_NS(strerror_r(error_errno, szError, 1024));
	} else {
		return error_str;
	}
}

// ****************************** evt_StreamBuffer ************************************

void evt_StreamBuffer::
internal_write_data(evt_Select *sel) {
	// Send the data in the internal buffer if we have one
	if( stream_buf ) {
		internal_write_data(stream_buf, (int) ( stream_buf_ptr - stream_buf ), sel );

		// Reset the buffer pointer
		stream_buf_ptr = stream_buf;
	}
}

// Callback for ReadData
evt_CallbackAction WriteData_SelectCallback(evt_FileDescriptor &fd,
		evt_Select *) {
	int rv;

	// Read in a block of memory
	rv = write(fd.GetRawFd(), (char*) fd.filed_wbuf, fd.filed_wlen);

	// If we got an error, abort the socket
	if( ( rv < 1 && errno != EAGAIN ) || ( rv == 0 && fd.filed_wlen > 0 ) ) {
		// Set the error number
		fd.filed_err.SetError( errno );

        //if can not write, the server socket may be closed, we should exit from dpro simulator - yux 10/17/2002
#if !defined(VXWORKS) && !defined(PHASE_EXEC_LIB)
                if (rv == 0 && fd.filed_wlen > 0 ) //broken pipe
                    exit (0);
#else
                    
		// Abort the send
		fd.filed_wbuf = NULL;
		return evt_CallbackAction( CBA_Stop | CBA_RemoveCallback );
#endif
	}

	// Increase the internal pointer
	fd.filed_wbuf += rv;

	// Decrease the length
	fd.filed_wlen -= rv;
	
	// If we're done, set the buf to NULL to get out
	if( fd.filed_wlen == 0 ) {
		fd.filed_wbuf = NULL;
		return evt_CallbackAction( CBA_Stop | CBA_RemoveCallback );
	}

	return CBA_Stop;

}

void evt_StreamBuffer::
internal_write_data(char *buf, int len, evt_Select *sel) {
	// We have no data, we're done
	if( !len )
		return;

	if( sel ) {
		int rem_ent = 0;

		// Find entry
		evt_SelectEntry *ent = sel->Find(*stream_buf_parent);

        // Make a new entry if we need one
		if( !ent ) {
			ent = sel->Add( *stream_buf_parent );
			rem_ent = 1;
		}

		// Prime the pointers
		stream_buf_parent->filed_wbuf = buf;
		stream_buf_parent->filed_wlen = len;

		// Add our callback
		ent->InsertCallback( evt_WriteCallback, WriteData_SelectCallback );
		
		// Wait while we're still reading
		while( stream_buf_parent->filed_wbuf ) {
			sel->Wait();
		}

		// Remove our entry
		if( rem_ent )
			sel->Remove( *stream_buf_parent );

	} else {
		unsigned char *dptr = (unsigned char*) buf;
		int rv, rlen = len;

#if 0
		printf( "===>>> Write buf hex <len %d> :", len );
		int idx;
		len = ( len > 40 ) ? 40 : len;
		for ( idx = 0; idx < len; idx++ )
		{
			printf( "  %x", *(dptr + idx) & 0xFF );
		}
		printf( "\n" );
#endif

		// Get the specified size block of data
		do {
			// Read in a block of memory
			rv = write(stream_buf_parent->GetRawFd(), (char*) dptr, rlen);
	
			// If we got an error, abort the socket
			if( ( rv < 1 && errno != EAGAIN ) || ( rv == 0 && rlen > 0 ) ) {
				// Set the error number
				stream_buf_parent->filed_err.SetError( errno );
                                
                                //if can not write, the server socket may be closed, we should exit - yux 10/17/2002
#if !defined(VXWORKS) && !defined(PHASE_EXEC_LIB)
                                if (rv == 0 && rlen > 0 )
                                    exit (0);
#else
				// Abort the send
				return;
#endif
			}
	
			// Increase the internal pointer
			dptr += rv;
	
			// Decrease the length
			rlen -= rv;
		} while( rlen > 0 );
	}
}

void evt_StreamBuffer::
SetBufSize(int size) {
	if( stream_buf_size && ( size <= (int) ( stream_buf_ptr - stream_buf ) ) ) {
		// The buffer is already too big so write out all of our data.
		Sync();
	}

	// If we have no size, then don't allocate space
	if( !size ) {

		// Delete the buffer if we have it
		if( stream_buf )
			delete stream_buf;

		// Clear the pointer
		stream_buf = NULL;

	// If we aren't the same size as before, then resize
	} else if( size != stream_buf_size ) {
	
		// Allocate a new buffer
		char *new_buf = new char[size];

		// If we can't allocate it, fail
		if( !new_buf && size != 0 ) {
			stream_buf_parent->filed_err.SetError( ENOMEM );
			return;
		}
	
		if( !stream_buf_size || stream_buf_ptr == stream_buf ) { 
			// Delete the old buffer if there is one
			if( stream_buf )
				delete stream_buf;
	
			// reset the buffer variables to the new one
			stream_buf = stream_buf_ptr = new_buf;
		} else {
			// Copy the contents of the old buffer
			memcpy(new_buf, stream_buf, (int) ( stream_buf_ptr - stream_buf ) );
	
			// Relocate the buffer pointer
			stream_buf_ptr = stream_buf_ptr - stream_buf + new_buf;
	
			// Delete the old buffer
			delete stream_buf;
	
			// Set the internal buffer to the new one
			stream_buf = new_buf;
		}
		
		// Set the buffer size
		stream_buf_size = size;
	}
}
	
// Write data either to the buffer or directly
void evt_StreamBuffer::
WriteData(char *buf, int len, evt_Select *sel) {
	// If we have no buffer, directly write it
	if( !stream_buf_size ) {
		internal_write_data(buf, len, sel);
		return;
	}

	// Find out how much space we have remaining in the buffer
	int buf_remain = stream_buf_size - (int) ( stream_buf_ptr - stream_buf );

	// If it's not enough, fill the buffer and send what we can
	while( len >= buf_remain ) {
		// Copy the data to the remaining space in the buffer
		memcpy(stream_buf_ptr, buf, buf_remain);
		stream_buf_ptr += buf_remain;

		// Make sure the socket is open if it isn't then just escape
		if( stream_buf_parent->FdIsNull() )
			return;
		
		// Send the buffer
		internal_write_data(sel);

		// Fix buf and len to have the correct new values
		buf += buf_remain;
		len -= buf_remain;

		// Set buf_remain to the full buffer since we just emptied it.
		buf_remain = stream_buf_size;
	}

	// Put the remaining bit in the buffer
	memcpy(stream_buf_ptr, buf, len);

	// Update the buffer pointer
	stream_buf_ptr += len;
}
		
// Flush out the buffer without sending
void evt_StreamBuffer::
Flush(void) {
	if( stream_buf_size ) {
		// Reset the pointer to the beginning of the buffer
		stream_buf_ptr = stream_buf;
	}
	// TCP sockets do not need flushing
}

// Force the buffers to be written
void evt_StreamBuffer::
Sync(evt_Select *sel) {
	// If we're not software buffered, it's out of our hands.
	if( !stream_buf_size )
		return;

	// Send the data
	internal_write_data(sel);
}

// Destruct
evt_StreamBuffer::
~evt_StreamBuffer() {
	// Close the buffer if we have it
	if( stream_buf )
		delete stream_buf;
}

// ****************************** evt_FileDescriptor **********************************

// Default constructor (fd = -1)
evt_FileDescriptor::evt_FileDescriptor() : filed_fd(-1), filed_close_callback(NULL),
	filed_buf(*this) { }
// Constructor from an fd
evt_FileDescriptor::evt_FileDescriptor(int fd) : filed_fd(fd), filed_close_callback(NULL),
	filed_buf(*this) { }

// Constructor from another file descriptor
evt_FileDescriptor::evt_FileDescriptor(evt_FileDescriptor &other) : filed_buf(*this) 
{
	operator =(other);
}

// Copy constructor from another file descriptor
evt_FileDescriptor& evt_FileDescriptor::
operator =(evt_FileDescriptor &other) {
	filed_fd = other.filed_fd;
	filed_close_callback = other.filed_close_callback;
	return *this;
}

// Internal creation
void evt_FileDescriptor::
internal_create(void) { }

// Internal close
void evt_FileDescriptor::
internal_close(void) {
	if( !FdIsNull() ) {
		Flush();
		DoCloseCallback();
		SetFd(-1);
	}
}
		
// Do an exception callback
void evt_FileDescriptor::
DoCloseCallback(void) {
	if( filed_close_callback != NULL ) {
		filed_close_callback( *this, NULL );
	}
}

// Get the type of our fd
evt_FdType evt_FileDescriptor::
Type(void) {
	return FDT_FileDescriptor;
}

// Set the Fd to a new value
void evt_FileDescriptor::
SetFd(int fd) {
	filed_fd = fd;
}

// Read the file descriptor
int evt_FileDescriptor::
Fd(void) {
	return filed_fd;
}

// Read the file descriptor
int evt_FileDescriptor::
FdIsNull(void) {
	return filed_fd == -1;
}

// Set the Except Callback
void evt_FileDescriptor::
SetCloseCallback(evt_FdCallback &close_callback) {
	filed_close_callback = close_callback;
}

// This sets the software send buffer
void evt_FileDescriptor::
SetSendBufSize(int val) {
	filed_buf.SetBufSize(val);
}

// This sets non-blocking mode
void evt_FileDescriptor::
SetNonBlocking(int val) {
#ifdef VXWORKS
	if( ioctl(filed_fd, FIONBIO, val) == -1 ) {
#else	
	if( ioctl(filed_fd, FIONBIO, (int *) &val) == -1 ) {
#endif
		SetError( errno );
	}
}

// Callback for ReadData
evt_CallbackAction ReadData_SelectCallback(evt_FileDescriptor &fd, evt_Select *) {
	int rv;

	// Read in a block of memory
	rv = read(fd.GetRawFd(), (char*) fd.filed_rbuf, fd.filed_rlen);

	// If we got an error, abort the socket
	if( rv == 0 && fd.filed_rlen > 0 ) {
		// The socket is closed
            fd.SetError( EPIPE ); //broken pipe
                //when the server socket is closed, we should just die (i.e. the server crashed)
                //we should take this action at much higher level, however, since the original
                //code was very badly written, I have no choice - yux 10/17/2002
#if !defined(VXWORKS) && !defined(PHASE_EXEC_LIB)
            exit (0);
#else
		// Return a fail
		fd.filed_rbuf = NULL;
		return evt_CallbackAction( CBA_Stop | CBA_RemoveCallback );
#endif
	} else if( rv < 0 ) {
		// Set the error
		fd.SetError( errno );

		// Return a fail
		fd.filed_rbuf = NULL;
		return evt_CallbackAction( CBA_Stop | CBA_RemoveCallback );
	}

	// Increase the internal pointer
	fd.filed_rbuf += rv;

	// Decrease the length
	fd.filed_rlen -= rv;

	// If we're done, set the buf to NULL to get out
	if( fd.filed_rlen == 0 ) {
		fd.filed_rbuf = NULL;
		return evt_CallbackAction( CBA_Stop | CBA_RemoveCallback );
	}

	return CBA_Stop;
}

// Read data from the file descriptor
void* evt_FileDescriptor::
ReadData(void *ptr, int len, evt_Select *sel) {
	// Return null if there's no size to be read
	if( !len )
		return NULL;

	if( sel ) {
		int rem_ent = 0;

		// Find entry
		evt_SelectEntry *ent = sel->Find(*this);

		// Make a new entry if we need one
		if( !ent ) {
			ent = sel->Add( *this );
			rem_ent = 1;
		}
		
		// Prime the pointers
		filed_rbuf = (char*) ptr;
		filed_rlen = len;

		// Add our callback
		ent->InsertCallback( evt_ReadCallback, ReadData_SelectCallback );

		// Wait while we're still reading
		while( filed_rbuf ) {
			sel->Wait();
		}

		// Remove our entry
		if( rem_ent )
			sel->Remove( *this );

		// We passed
		return (filed_rlen ? NULL : ptr);
	} else {
		char *dptr = (char*) ptr;
		int rv, rlen = len;
	
		// Get the specified size block of data
		do {
			// Read in a block of memory
			rv = read(GetRawFd(), (char*) dptr, rlen);
	
			// If we got an error, abort the socket
			if( rv == 0 && rlen > 0 ) {
				// The socket is closed - broken pipe
				SetError( EPIPE );
                                //when the server socket is closed, we should just die (i.e. the server crashed)
                                //we should take this action at much higher level, however, since the original
                                //code was very badly written, I have no choice - yux 10/17/2002
#if !defined(VXWORKS) && !defined(PHASE_EXEC_LIB)
                                exit (0);
#else
				// Return a fail
				return NULL;
#endif
			} else if( rv < 0 ) {
				// Set the error, other errors, should not get, ignore now
				SetError( errno );
				
				// Return a fail
				return NULL;
			}
	
			// Increase the internal pointer
			dptr += rv;
	
			// Decrease the length
			rlen -= rv;
		} while( rlen > 0 );

		// We passed
		return ptr;
	}
}

// Write the data to the socket/buffer
void evt_FileDescriptor::
WriteData(void *buf, int len, evt_Select *sel) {
	filed_buf.WriteData( (char*) buf, len, sel);
}

// Flush the buffer
void evt_FileDescriptor::
Flush(void) {
	filed_buf.Flush();
}

// Synch the buffer with the real world
void evt_FileDescriptor::
Sync(evt_Select *sel) {
	filed_buf.Sync(sel);
}

// Close the file descriptor
void evt_FileDescriptor::
Close(void) {
	if( !FdIsNull() )
		Sync();
	this->internal_close();
	filed_err.ClearError();
}

// ******************************** evt_TCPSocket *************************************

// Constructor (Default)
evt_TCPSocket::
evt_TCPSocket() {
	internal_create();
}

evt_TCPSocket::
~evt_TCPSocket() {
	if( socket_flags & SF_AutoClose )
		Close();
}

void evt_TCPSocket::
internal_create(void) {
	if( FdIsNull() ) {
		socket_flags = SF_AutoClose;
		ClearError(); // Clear the errors
		
		// Create the socket
		SetFdInt( socket(PF_INET, SOCK_STREAM, 0) );
		if( FdIsNull() ) {
			SetError( errno );
			return;
		}
	}
}

void evt_TCPSocket::
internal_bind(void) {
	// Make sure we have a socket
	if( FdIsNull() )
		internal_create();

	// We're already bound
	if( socket_flags & SF_Bound )
		return;

	// Check the port number
	int locPort = ntohs( socket_loc.Port() );

	if( locPort < 0 || locPort > 65535 ) {
	   SetError( EADDRNOTAVAIL );
	   return;
	}

	// Set the address to 0.0.0.0
	socket_loc.SetAddress(( unsigned long ) INADDR_ANY );
	// Bind the port if we need to
	if( ::bind( GetRawFd(), (sockaddr*) socket_loc.SockAddrIn(), sizeof(sockaddr_in) ) == -1 ) {
		SetError( errno );
		return;
	}

	// Get the full name
	socklen_t len = sizeof(sockaddr_in);
	struct sockaddr_in our_new_sa;
	if( getsockname(GetRawFd(), (sockaddr*) &our_new_sa,&len ) == -1 ) {
		SetError( errno );
		internal_close();
		return;
	}

	// If the local IP is 0, fill it out
	if( our_new_sa.sin_addr.s_addr == 0 ) {
		our_new_sa.sin_addr.s_addr = GetLocalIPNumber();
	}

	// Feed this back to fill out the address totally
	socket_loc = our_new_sa;

	// Set the apropriate flags
	socket_flags = evt_SocketFlags( socket_flags | SF_Bound );
}

void evt_TCPSocket::
internal_connect(void) {

	// Make sure we are bound
	if( !( socket_flags & SF_Bound ) )
		internal_bind();

	// Open a connection
	if( connect(GetRawFd(), (struct sockaddr*) socket_rem.SockAddrIn(), 
													sizeof(sockaddr_in) ) == -1 ) {
		SetError( errno );
		return;
	}

	// Get the full peer name
	socklen_t len = sizeof(sockaddr_in);
	struct sockaddr_in our_new_sa;
	if( getpeername(GetRawFd(), (sockaddr*) &our_new_sa, &len ) == -1 ) {
		SetError( errno );
		internal_close();
		return;
	}

	// Feed this back to fill out the address totally
	socket_rem = our_new_sa;

	// Make the buffers match if the buf hasn't been set
	if( !filed_buf.GetBufSize() ) {
		int val;
		len = sizeof(val);
		if( getsockopt(GetRawFd(), SOL_SOCKET, SO_SNDBUF, (char*) &val,
			      &len ) == -1 ) {
			SetError( errno );
			internal_close();
			return;
		}
		filed_buf.SetBufSize(val);
	}

	// Set the apropriate flags
	socket_flags = evt_SocketFlags( socket_flags | SF_Connected );
}

void evt_TCPSocket::
internal_close(void) {
	if( !FdIsNull() ) {
		Flush();

		int val = 0;
		if( setsockopt(GetRawFd(), SOL_SOCKET, SO_LINGER, (char*) &val,
				sizeof(val)) == -1 ) {
			SetError( errno );
		}

		DoCloseCallback();
		// Shut down the socket, ensure data is sent
		shutdown(GetRawFd(),SHUT_RDWR);
		if( close( GetRawFd() ) == -1 ) {
			SetError( errno );
		}
		SetFdInt(-1);
		socket_loc = (char *)NULL;
		socket_rem = (char *)NULL;
		socket_flags = SF_Closed;
	}
}

// Constructor (wit af FD of an existing socket)
// NOTE: Be very careful not to get port accidentally (int vs. evt_SocketFd).
evt_TCPSocket::
evt_TCPSocket(evt_FileDescriptor fd) : evt_FileDescriptor(fd) {
	// Set the socket file descriptor
	ClearError(); // Clear the errors

	// This port is already bound and connected if we get it this way
	socket_flags = evt_SocketFlags( SF_Bound | SF_Connected );

	// Get the full peer name
	socklen_t len = sizeof(sockaddr_in);
	struct sockaddr_in our_new_sa;
	if( getpeername(GetRawFd(), (sockaddr*) &our_new_sa, &len ) == -1 ) {
		SetError( errno );
		internal_close();
		return;
	}
	socket_rem = our_new_sa;
	
	// Get the full name
	len = sizeof(sockaddr_in);
	if( getsockname(GetRawFd(), (sockaddr*) &our_new_sa, &len ) == -1 ) {
		SetError( errno );
		internal_close();
		return;
	}
	socket_loc = our_new_sa;

	// Make the buffers match if the buf hasn't been set
	int val;
	len = sizeof(val);
	if( getsockopt(GetRawFd(), SOL_SOCKET, SO_SNDBUF, (char*) &val,
			 &len ) == -1 ) {
		SetError( errno );
		internal_close();
		return;
	}
	filed_buf.SetBufSize(val);
}

// Constructor (With local port)
evt_TCPSocket& evt_TCPSocket::
operator =(int port) {
	internal_close();
	socket_loc = port;
	internal_create();
	return *this;
}

// Constructor (With local port)
evt_TCPSocket& evt_TCPSocket::
operator =(char *port) {
	internal_close();
	socket_loc = (char*) port;
	internal_create();
	return *this;
}

// Constructor (With local port)
evt_TCPSocket& evt_TCPSocket::
operator =(evt_SocketService &port) {
	internal_close();
	socket_loc = port;
	internal_create();
	return *this;
}

// Get the type of our fd
evt_FdType evt_TCPSocket::
Type(void) {
	return FDT_Socket;
}

// This causes TCP to never delay and just send immediately
void evt_TCPSocket::
SetTCPNoDelay(int val) {
	// Make sure we have a socket
	if( FdIsNull() )
		internal_create();
	
	if( setsockopt(GetRawFd(), IPPROTO_TCP, TCP_NODELAY, (char*) &val,
			sizeof(val)) == -1 ) {
		SetError( errno );
	}
}

// This sets the socket send buffer
void evt_TCPSocket::
SetSocketSendBufSize(int val) {
	// Make sure we have a socket
	if( FdIsNull() )
		internal_create();
	
	if( setsockopt(GetRawFd(), SOL_SOCKET, SO_SNDBUF, (char*) &val,
			sizeof(val)) == -1 ) {
		SetError( errno );
	}
}

// This sets the software send buffer
void evt_TCPSocket::
SetSendBufSize(int val) {
	// If we're not saying we have no send buffer, then set the socket buffer to
	// match... this will prevent Nagel algorithms from engaging.
	if( val != 0 ) {
		SetSocketSendBufSize(val > SB_MAX ? SB_MAX : val);
	}
	SetTCPNoDelay( val != 0 );
	filed_buf.SetBufSize(val);
}

// Listen on bound port
void evt_TCPSocket::
Listen(void) {
	// Make sure we are bound
	if( !( socket_flags & SF_Bound ) )
		internal_bind();

	// Begin Listening if we aren't already.
	if( !( socket_flags & SF_Listening ) ) {
		if( listen(GetRawFd(), SOMAXCONN ) == -1 ) {
			SetError( errno );
			internal_close();
			return;
		}
	}

	// We are listening
	socket_flags = evt_SocketFlags( socket_flags | SF_Listening );
}


// Accept a connection
evt_TCPSocket* evt_TCPSocket::
Accept(void) {

	// Make sure we are listening
	if( !( socket_flags & SF_Listening ) )
		Listen();

	// Wait for the socket to connect
	struct sockaddr_in in_addr;
	socklen_t addr_len = sizeof(sockaddr_in);
	int listen_fd = accept(GetRawFd(), (struct sockaddr*) &in_addr, &addr_len );

	// If we got an error, post it and return NULL
	if( listen_fd == -1 ) {
		SetError( errno );
		return NULL;
	}

	// Transform the fd into a evt_TCPSocket
	//evt_TCPSocket *new_sock = new evt_TCPSocket( evt_FileDescriptor(listen_fd) );
	evt_FileDescriptor temp(listen_fd);
	evt_TCPSocket *new_sock = new evt_TCPSocket(temp);

	// Set the socket to auto-close (we need to force this because it was
	// constructed with an fd)
	new_sock->socket_flags = evt_SocketFlags( new_sock->socket_flags | SF_AutoClose );

	// Return the new socket
	return new_sock;
}

// ****************************** evt_SelectCallback ***********************************
		
// Remove ourself (If it's the beginning of the list, maintain the object as the beginning)
void evt_SelectCallback::
internal_remove(void) {
	if( scall_prev == NULL ) {
		if( scall_next == NULL ) {
			// If we are the whole chain, then null ourself out
			ClearCallback();
		} else {
			// Relocate the next one to here if we're the beginning of the chain
			*this = *scall_next;
			scall_next->internal_remove();
		}
	} else {
		// Unlink ourself from the chain
		scall_prev->scall_next = scall_next;
		if( scall_next )
			scall_next->scall_prev = scall_prev;

		// Delete ourself
		delete this;
	}
}

// Find a callback in the list
evt_SelectCallback* evt_SelectCallback::
internal_find(void *find_call) {
	evt_SelectCallback *cur = this, *next;
	while( next = cur->scall_next ) {
		if( (void*) cur->scall_callback.fd == find_call )
			break;
		cur = next;
	}
	return cur;
}

// Insert ourself (If it's the beginning of the list, maintain the object as the beginning)
evt_SelectCallback* evt_SelectCallback::
internal_insert(void) {
	// Holder for the new callback
	evt_SelectCallback *call1, *call2;
	
	// If we are NULL, just use the current one
	if( scall_callback.fd == NULL ) {
		return this;
	}

	// If we're the beginning of the list
	if( scall_prev == NULL ) {
		// Create a new callback object (with our callback)
		call1 = this;
		call2 = new evt_SelectCallback(*scall_parent, *this);
	} else {
		// Create a new callback object (blank)
		call1 = new evt_SelectCallback(*scall_parent);
		call2 = this;
	}

	// If there's already a next, fill it out properly
	if( call1->scall_next ) {
		call1->scall_next->scall_prev = call2;
		call2->scall_next = call1->scall_next;
	}
	call1->scall_next = call2;
	call2->scall_prev = call1;
	
	// Return the new callback address
	return call1;
}

// Append ourself
evt_SelectCallback* evt_SelectCallback::
internal_append(void) {
	// If we are NULL, just use the current one
	if( scall_callback.fd == NULL ) {
		return this;
	}

	// Create a new callback object
	evt_SelectCallback *new_call = new evt_SelectCallback(*scall_parent);

	// If there's already a next, fill it out properly
	if( scall_next ) {
		scall_next->scall_prev = new_call;
		new_call->scall_next = scall_next;
	}
	new_call->scall_prev = this;
	scall_next = new_call;

	// Return the new callback address
	return new_call;
}

// Default destructor
evt_SelectCallback::
~evt_SelectCallback() {
	
}

// Copy from a FD callback
evt_SelectCallback& evt_SelectCallback::
operator =(evt_FdCallback fd_call) {
	scall_callback.fd = fd_call;
	return *this;
}

// Copy from a Socket Callback
evt_SelectCallback& evt_SelectCallback::
operator =(evt_SockCallback sock_call) {
	if( scall_parent->Type() == FDT_Socket ) {
		scall_callback.sock = sock_call;
	}
	return *this;
}

// Copy from a Select Callback
evt_SelectCallback& evt_SelectCallback::
operator =(evt_SelectCallback &sel_call) {
	// This copies out the callback, but nothing more.
	if( scall_parent->Type() == sel_call.scall_parent->Type() ) {
		// Doesn't matter which one in the union we pick
		scall_callback.sock = sel_call.scall_callback.sock;
	}
	return *this;
}

// Remove an FD callback
void evt_SelectCallback::
Remove(evt_FdCallback fd_call) {
	// Create a new callback object
	evt_SelectCallback *new_call = internal_find( (void*) fd_call );

	// If we got a result, nuke it
	if( new_call )
		new_call->internal_remove();
}

// Remove a socket callback
void evt_SelectCallback::
Remove(evt_SockCallback sock_call) {
	// Create a new callback object
	evt_SelectCallback *new_call = internal_find( (void*) sock_call );

	// If we got a result, nuke it
	if( new_call )
		new_call->internal_remove();
}

// Replace an FD callback
void evt_SelectCallback::
Replace(evt_FdCallback ofd_call, evt_FdCallback nfd_call) {
	// Create a new callback object
	evt_SelectCallback *old_call = internal_find( (void*) ofd_call );

	// If we got a result, nuke it
	if( old_call )
		*old_call = nfd_call;
}

// Replace a socket callback
void evt_SelectCallback::
Replace(evt_SockCallback osock_call, evt_SockCallback nsock_call) {
	// Create a new callback object
	evt_SelectCallback *old_call = internal_find( (void*) osock_call );

	// If we got a result, nuke it
	if( old_call )
		*old_call = nsock_call;
}

// Insert a callback from a FD callback
void evt_SelectCallback::
Insert(evt_FdCallback fd_call) {
	// Create a new callback object (with our callback)
	evt_SelectCallback *new_call = internal_insert();
	
	// Set our callback to the new one
	*new_call = fd_call;
}

// Insert a callback from a Socket callback
void evt_SelectCallback::
Insert(evt_SockCallback sock_call) {
	// Create a new callback object (with our callback)
	evt_SelectCallback *new_call = internal_insert();
	
	// Set our callback to the new one
	*new_call = sock_call;
}

// Do the callback
int evt_SelectCallback::
DoCallback(void *object) {
	evt_CallbackAction rval;
	evt_SelectCallback *curr_call = this, *next_call;
	int rv = -1;

	do {
		next_call = curr_call->Next();
		if( curr_call->scall_callback.fd != NULL ) {
			switch( curr_call->scall_parent->Type() ) {
				case FDT_FileDescriptor:					
					rval = curr_call->scall_callback.fd( *( (evt_FileDescriptor*) object ),
						curr_call->scall_parent->sent_parent );
					break;
				case FDT_Socket:
					rval = curr_call->scall_callback.sock( *( (evt_TCPSocket*) object ),
						curr_call->scall_parent->sent_parent );
					break;
				case FDT_Unknown:
				default:
					continue;
			}
			if( rval & CBA_RemoveCallback ) {
				curr_call->internal_remove();
			}
			if( rval & CBA_Stop ) {
				return 1;
			}
			rv = 0;
		}
   		curr_call = next_call;
	} while( curr_call );

	return rv;
}

// ******************************* evt_SelectEntry *************************************
		
// Create the select entry callback lookup tables
void evt_SelectEntry::
internal_create(void) {
	// Create the array of addresses
	sent_calls = new evt_SelectCallback*[EVT_NUM_CALLBACKS];

	// Fill the array with callbacks (we have to do this so we can use something
	// besides the default constructor)
	for(int iter=0;iter<EVT_NUM_CALLBACKS;iter++) {
		sent_calls[iter] = new evt_SelectCallback(*this);
	}
}

// Constructor for File descriptors
evt_SelectEntry::
evt_SelectEntry( evt_Select &parent, evt_FileDescriptor &fd ) : sent_parent(&parent) {
	internal_create();
	sent_obj.fd = &fd;
	sent_type = FDT_FileDescriptor;
}

// Constructor for TCP sockets 
evt_SelectEntry::
evt_SelectEntry( evt_Select &parent, evt_TCPSocket &sock ) : sent_parent(&parent) {
	internal_create();
	sent_obj.sock = &sock;
	sent_type = FDT_Socket;
}

// Default destructor
evt_SelectEntry::
~evt_SelectEntry() {
	// Remove all the callbacks
	for(int iter=0;iter<EVT_NUM_CALLBACKS;iter++) {
		delete sent_calls[iter];
	}

	// Remove the callback table
	delete sent_calls;
}

// Find out if this is a specified fd
int evt_SelectEntry::
operator ==(evt_FileDescriptor &fd) {
	return ( this != NULL && sent_obj.fd == &fd );
}

// Find out if this is a specified socket
int evt_SelectEntry::
operator ==(evt_TCPSocket &sock) {
	return ( this != NULL && sent_obj.sock == &sock );
}

// Do a specified callback
int evt_SelectEntry::
DoCallback(evt_SelectCallbacks type) {
	int rv;
	// Do the specified callback by calling into the table
	rv = sent_calls[type]->DoCallback( (void*) sent_obj.fd );

	// If nothing got called
	if( rv == -1 ) {
		sent_parent->internal_update_mask(*this, type, sent_calls[type]->IsActive() );
	}

	// Send back the return value we got
	return rv;
}

// Insert a specified callback (File Descriptor)
void evt_SelectEntry::
InsertCallback(evt_SelectCallbacks type, evt_FdCallback fd) {
	sent_calls[type]->Insert( fd );
	sent_parent->internal_update_mask(*this, type, sent_calls[type]->IsActive() );
}

// Insert a specified callback (TCP Socket)
void evt_SelectEntry::
InsertCallback(evt_SelectCallbacks type, evt_SockCallback sock) {
	sent_calls[type]->Insert( sock );
	sent_parent->internal_update_mask(*this, type, sent_calls[type]->IsActive() );
}

// ********************************** evt_Select ***************************************

#define SELECT_TABLE_INCR 4

// Update the internal masks
void evt_Select::
internal_update_mask(evt_SelectEntry &ent, evt_SelectCallbacks type, int active) {
	if( active )
		FD_SET( ent.Fd(), &select_masks[ type ] );
	else
		FD_CLR( ent.Fd(), &select_masks[ type ] );
}

// Pull out an element based on address
void evt_Select::
internal_remove(int off) {
	if( select_num < 1 || off >= select_num )
		return;

	// Delete the entry	
	delete select_ents[off];
	select_ents[off] = NULL;
	
	if( select_num == 1 ) {
		// This is it... just delete the list
		delete[] select_ents;
		select_ents = NULL;
		select_num = 0;
		select_next_ent = 0;
	} else {
		// Reduce the total number
		select_num--;

		// Reset the next entry if we need to
		if(off < select_next_ent)
			select_next_ent = off;
	}
}

// Do a selection with a timeout
int evt_Select::
internal_select(struct timeval *time_wait) {
	fd_set loc_select_masks[3];
	int rv, fd, found = 0, iter = 0, iter2;

	// Initialize the masks to have the proper sockets checked
	memcpy( &loc_select_masks, &select_masks, sizeof(fd_set) * 3 );

	// Do a select and wait for a reply
	if( ( rv = select(select_max_fd+1, &loc_select_masks[0],
			&loc_select_masks[1], &loc_select_masks[2], time_wait ) ) < 0 ) {
		select_error.SetError( errno );
		return -1;
	}

	// Call all the callbacks for active entries
	while( found < rv && iter < select_num ) {
		evt_SelectEntry *ent = select_ents[iter++];

		// Make sure this is a valid entry
		if( ent == NULL )
			continue;

		// Get the fd for this entry
		fd = ent->Fd();

		// Check for any callbacks that need to be executed for this entry
		for(iter2=0;iter2<EVT_NUM_CALLBACKS;iter2++) {
			if( FD_ISSET(fd, &loc_select_masks[iter2] ) ) {
				ent->DoCallback( evt_SelectCallbacks(iter2) );
				found++;
			}
		}
	}
	return rv - found;
}

// Resize the selection entry array
void evt_Select::
internal_resize_incr(void) {
	// Return if we're still smaller than the table
	if( select_num < select_tot_num )
		return;

	// if there's an array in existance
	if( select_ents ) {
		// Allocate a larger array
		evt_SelectEntry **new_fds = new evt_SelectEntry*[select_num+SELECT_TABLE_INCR];

		// Clear out the upper part
		memset(new_fds, 0, sizeof(evt_SelectEntry*) * ( SELECT_TABLE_INCR + select_num ));

		// Copy the old array into the new one
		memcpy(new_fds, select_ents, sizeof(evt_SelectEntry*) * select_num);

		// Delete the old one
		delete[] select_ents;

		// Set the pointer to the new one
		select_ents = new_fds;

		// Increase the total table size
		select_tot_num = select_num + SELECT_TABLE_INCR;
		
		// Increase the size counter
		select_num++;
	} else {
		// Set the pointer to a brand new array
		select_ents = new evt_SelectEntry*[SELECT_TABLE_INCR];

		// Clear out the upper part
		memset(select_ents, 0, sizeof(evt_SelectEntry*) * SELECT_TABLE_INCR);

		// Set the total table size
		select_tot_num = SELECT_TABLE_INCR;

		// Set the size pointer
		select_num = 0;
	}
}

// Find the next open entry space
void evt_Select::
internal_find_next_ent(void) {
	while(( select_next_ent < select_tot_num ) && ( select_ents[select_next_ent] != NULL )) {
		select_next_ent++;
	}
}

// Default constructor
evt_Select::
evt_Select() : select_ents(NULL), select_num(0), select_tot_num(0),
		select_max_fd(0), select_next_ent(0) {
	// Clear all the masks
	for(int iter=0;iter<EVT_NUM_CALLBACKS;iter++) {
		FD_ZERO( &select_masks[iter] );
	}

	// Set the timeout to nothing
	select_timeout.tv_sec = 0;
	select_timeout.tv_usec = 0;
}

// Add an fd to the select
evt_SelectEntry* evt_Select::
Add(evt_FileDescriptor &fd) {
	int ent_num = select_next_ent;
	
	// Resize if we need to
	internal_resize_incr();

	// Add the entry in
	select_ents[ent_num] = new evt_SelectEntry(*this, fd);

	// Increase the number
	select_num++;

	// Find the next entry
	internal_find_next_ent();
	
	// Warning: We need to do something like this on removal
	if( fd.Fd() > select_max_fd ) {
		select_max_fd = fd.Fd();
	}
	return select_ents[ent_num];
}

// Add a socket to the select
evt_SelectEntry* evt_Select::
Add(evt_TCPSocket &sock) {
	int ent_num = select_next_ent;
	
	// Resize if we need to
	internal_resize_incr();

	// Add the entry in
	select_ents[ent_num] = new evt_SelectEntry(*this, sock);

	// Increase the number
	select_num++;

	// Find the next entry
	internal_find_next_ent();
	
	// Warning: We need to do something like this on removal
	if( sock.Fd() > select_max_fd ) {
		select_max_fd = sock.Fd();
	}
	return select_ents[ent_num];
}

// Find an fd from the select
evt_SelectEntry* evt_Select::
Find(evt_FileDescriptor &fd) {
	for(int iter=0;iter<select_num;iter++) {
		if( *select_ents[iter] == fd ) {
			return select_ents[iter];
		}
	}
	return NULL;
}


// Remove an fd from the select
void evt_Select::
Remove(evt_FileDescriptor &fd) {
	for(int iter=0;iter<select_num;iter++) {
		if( *select_ents[iter] == fd ) {
			for(int iter2=0;iter2<EVT_NUM_CALLBACKS;iter2++) {
				internal_update_mask( *select_ents[iter], evt_SelectCallbacks(iter2), 0 );
			}

			internal_remove(iter);
		}
	}
}

// Remove a socket from the select
void evt_Select::
Remove(evt_TCPSocket &sock) {
	for(int iter=0;iter<select_num;iter++) {
		if( select_ents[iter] && ( *select_ents[iter] == sock )) {
			for(int iter2=0;iter2<EVT_NUM_CALLBACKS;iter2++) {
				internal_update_mask( *select_ents[iter], evt_SelectCallbacks(iter2), 0 );
			}

			internal_remove(iter);
		}
	}
}

// Set the timeoud on Select checks
void evt_Select::
SetTimeout(int sec, int usec) {
	select_timeout.tv_sec = sec;
	select_timeout.tv_usec = usec;
}

// Set this to 1 to ignore interrupts (0 to break out on interrupt)
void evt_Select::
SetIgnoreInterrupt(int val) {
	select_ignoreint = val;
}


// Wait for select data
void evt_Select::
Wait(void) {
#if !defined(VXWORKS)
	if( select_timeout.tv_sec || select_timeout.tv_usec ) {
		// Local version
		struct timeval loc_timeout, etime, ntime;
		double timeout;

		// Find the ending time
		gettimeofday( &etime, NULL );
		etime.tv_sec += select_timeout.tv_sec;
		etime.tv_usec += select_timeout.tv_usec;
		
		while(1) {
			// Get the time
			gettimeofday( &ntime, NULL );

			// Find the timeout
			timeout = ( etime.tv_sec - ntime.tv_sec ) + ( ( etime.tv_usec -
				ntime.tv_usec ) / 1000000.0 );

			// If we're at 0 or below, get out
			if( timeout <= 0.0 )
				break;

			// Build the local timeout
			loc_timeout.tv_sec = (int) timeout;
			loc_timeout.tv_usec = (long)(( timeout - (double) loc_timeout.tv_sec ) * 1000000.0);

			// Do the select
			internal_select( &loc_timeout );

			// Handle for interrupts
			if( Error() == EINTR ) {
				if( select_ignoreint ) {
					ClearError();
				} else {
					break;
				}
			}
		}

	} else {
		// Do the select
		while(1) {
			internal_select( NULL );

			// No interrupt, then we're done
			if( Error() != EINTR || !select_ignoreint )
				break;

			ClearError();
		} 
	}
#else
//	#warning No code to make evt_Select::Wait() timeout as it should under VxWorks.
	internal_select( NULL );
#endif
}

// Default destructor
evt_Select::
~evt_Select() {
	// NOTE**: We need to destruct all the entries too.
	if( select_ents ) {
		for(int iter=0;iter<select_num;iter++) {
			delete select_ents[iter];
		}
		delete select_ents;
	}
}

