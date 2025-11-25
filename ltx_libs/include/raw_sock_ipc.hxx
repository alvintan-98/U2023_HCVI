// raw_sock_ipc.hxx - BSD4.3 socket-based class for interprocess communication
//
//          Copyright 1992, LTX Corporation, Westwood, MA
//                      All rights reserved.
//
#ifdef CLASS_DOC
 NAME
    RAW_SOCK_IPC    socket interprocess communication class

 BASE CLASS
    IPC

 SYNOPSIS
    RAW_SOCK_IPC  
        RAW_SOCK_IPC (INT sid)
        RAW_SOCK_IPC (TEXT *host, INT port)
        VOID        setup (INT fd)
        BYTE       *read (STS &sts = sts_die)
        VOID        write(STS &sts = sts_die)
        INT         make_connect_sock (STS &sts = sts_die)
        INT         connect_port() 


 DESCRIPTION
        RAW_SOCK_IPC is a class which implements an Interprocess Communication
    channel via BSD4.3 Sockets.  It uses UNIX File Ids to identify the
    socket.  Its primary functions are to read one DSP_MSG at a time from
    the socket or to write one DSP_MSG to the socket.  The get_?*_buff
    functions allow buffers of non-standard size to be allocated.
    
        The constructor does not allocate the read and write buffers; 
    this is done when get_[read | write]_buff is called.  If read or write
    is called while the buffer pointers are NULL, a standard-sized DSP_MSG
    is allocated for the buffer involved.  This also occurs if a get_?*_buff
    routine is called with a zero requested size parameter.
        
 METHODS
    RAW_SOCK_IPC (INT sid)
 
        Creates a RAW_SOCK_IPC using the socket specified by sid.  sid must be a point-to-point 
        socket.

    BYTE    *read     (STS &sts = sts_die);       read in DSP_MSG
      read performs a blocking read of the size of a DSP_HDR into the
    read buffer on the socket.  It then reads a data section if the headers
    length field is > 0. When satisfied, it returns a pointer to the read buffer.
    If the length in the received header is negative or larger than the space
    available, an error exit is taken via the STS parameter.

    BYTE      *get_read_buff  (LWORD &sz, LWORD &req_sz, STS &sts = sts_die);
        get_read_buff causes a read buffer of size req_sz to be allocated.  Sz
    is set to reflect the allocated size.  Req_sz = 0 causes a default buffer
    of sizeof 4096 to be allocated.
    
    BYTE      *get_write_buff (LWORD &sz, LWORD &req_sz, STS &sts = sts_die);
        get_write_buff causes a write buffer of size req_sz to be allocated.  Sz
    is set to reflect the allocated size.  Req_sz = 0 causes a default buffer
    of sizeof 4096 to be allocated.

    VOID        write    (STS &sts = sts_die);       write a message
        write sends the data at wmsg out the port.

    INT         sid ();
        returns the sockets file ID.
                        
    VOID        setup (TEXT *host, INT port, BOOL dbstate, STS &sts);
        This function is called if the void argument constructor was used.
    It must be called before the RAW_SOCK_IPC is used. Failure to do so generates
    an unrecoverable error. It may also be called to close one socket 
    connection and start another.  This may be necessary if the RAW_SOCK_IPC must
    serve more than one scope, i.e., be created in a subroutine and accessed 
    outside of that routine.

    VOID setup (INT fd) 
 
        Sets up the socket to use the specified file descriptor.  Closes any 
        currently existing socket.  Performs the same function as the previous 
        setup (except that it uses the specified file descriptor rather than 
        opening the socket)

    INT make_connect_sock (STS &sts = sts_die)
 
        Creates a socket used to create connections with other processes for 
        point-to-point communications.  Returns the port number of the socket 
        in the Internet domain. 

    INT connect_port() 
 
        Returns the port number of the connection socket

REVISION HISTORY

        10-05-94    JEC     Removed apostrophes from documentation, they caused
                            GNU compiler grief.
                            Removed #include <apollo/base.h>, not needed.
        04-10-92    SKIP    Created raw_sock_ipc.hxx from sock_ipc.hxx
        01-15-92    JHP     Updated documentation, added constructor for a 
                            socket that already exists, added make_connect_sock()
                            and connect_port()
        03-14-91    jfs     Added VOID constructor and publicized setup ();
        02-26-91    jfs     Added member function 'sid' to allow access to the
                                sock_ipcs socket file descriptor for select().
        01-07-91    jfs     Created.

#endif // CLASS_DOC
                                    

#ifndef RAW_SOCK_IPC_HXX
#define RAW_SOCK_IPC_HXX

class RAW_SOCK_IPC
    {
    BOOL    connect_sock;   // YES if this is a connection socket, NO if  
                            // normal (point-to-point) socket
    INT     port;           // port # of connection socket
    BOOL    debug;
    INT      sock;
public:
    RAW_SOCK_IPC (VOID);
    RAW_SOCK_IPC (INT sid);
    RAW_SOCK_IPC (TEXT *host, INT hostport, STS &sts = sts_die);
    RAW_SOCK_IPC (TEXT *host, INT hostport, BOOL dbstate, STS &sts = sts_die);
     ~RAW_SOCK_IPC ();
    VOID        setup (TEXT *host, INT inetport, BOOL dbstate, STS &sts = sts_die);
    VOID        setup (INT fd);
    VOID        read(BYTE *dest_buf,LWORD bytes_to_read, STS &sts = sts_die);
    VOID        write    (BYTE *src_buf, LWORD bytes_to_send, STS &sts = sts_die);
    VOID        dbg (BOOL dbstate = YES) {debug = dbstate;};
    INT         sid () {return sock;};
    INT         make_connect_sock (STS &sts = sts_die); 
    INT         connect_port() 
                    { return (port); }
    };


#endif // RAW_SOCK_IPC_HXX
