// sock_ipc.hxx - BSD4.3 socket-based class for interprocess communication
//
//          Copyright 1991, LTX Corporation, Westwood, MA
//                      All rights reserved.
//
#ifdef CLASS_DOC
 NAME
    SOCK_IPC    socket interprocess communication class

 BASE CLASS
    IPC

 SYNOPSIS
    SOCK_IPC
        GENERIC MEMBERS
        ~~~~~~~~~~~~~~~
        VOID dbg (BOOL dbstate)

        SERVER MEMBERS
        ~~~~~~~~~~~~~~
        SOCK_IPC (INT sid);
        SOCK_IPC (VOID);
        VOID        publish_service (TEXT *tester_name, LTXService service,
                                     STS &sts)
        VOID        unpublish_service (TEXT *tester_name, LTXService service,
                                       STS &sts)
        VOID        make_connect_sock (LTXService service, STS &sts )
        VOID        make_connect_sock (INT domain,         STS &sts )
        INT         connect_domain()
        INT         connect_port()
        TEXT       *connect_path()
        VOID        setup (INT fd)

        SERVER AND CLIENT MEMBERS
        ~~~~~~~~~~~~~~~~~~~~~~~~~
         ~SOCK_IPC ()
        DSP_MSG    *read (STS &sts)
        DSP_MSG    *get_read_buff (LWORD &sz, LWORD &req_sz, STS &sts)
        DSP_MSG    *get_write_buff (LWORD &sz, LWORD &req_sz, STS &sts)
        VOID        write    (STS &sts)
        VOID        close (STS &sts)
        VOID        set_opt (STS &sts )
        VOID        set_write_timeout(INT timeout, STS &sts)


        CLIENT MEMBERS
        ~~~~~~~~~~~~~~
        SOCK_IPC (TEXT *tester_name, LTXService service, STS &sts)
        SOCK_IPC (TEXT *host, INT port, BOOL dbstate, STS &sts)
        SOCK_IPC (TEXT *sname, BOOL dbstate, STS &sts)
        BOOL        service_is_published (TEXT *tester_name, LTXService service)
        VOID        setup (TEXT *tester_name, LTXService service, STS &sts)
        VOID        setup (TEXT *host, INT port, BOOL dbstate, STS &sts)
        VOID        setup (TEXT *sname, BOOL dbstate, STS &sts)

 DATA TYPES
    DSP_MSG, DSP_HDR   (LTX IPC structures: See dsp_msg.h.)
    LTXService (Service Types: See ltx_services.h)

 DESCRIPTION
        SOCK_IPC is a class which implements an Interprocess Communication
    channel via BSD4.3 Sockets.  It uses UNIX File Ids to identify the
    socket.  Its primary functions are to read one DSP_MSG at a time from
    the socket or to write one DSP_MSG to the socket.  The get_?*_buff
    functions allow buffers of non-standard size to be allocated.

        Sockets are used to create a link between a server and a client. A
    server is a process on the network that is proving some form of information.
    A client talks to a server to access information and takes appropriate
    action. For example, the debugger talks to the DSPIF. The DSPIF acts like
    a router of information because it will pass on the debuggers request to
    the proper destination. In this example, the debugger is a client because
    it is requesting information from the DSPIF. The DSPIF is both a client and
    a server (a router). It is  providing information (server) to the debugger
    and asking (client) other processes for information. Both types of
    applications will construct sockets to talk to each other. The server
    creates what is called a "connection socket". This is a type of socket that
    allows other sockets to talk to the application. The client creates a
    socket that connects to this "connection socket".

        In order to create a socket, the client must know the host which is
    running the server and the "port" which is providing the connection. There
    are many diferent ways for the server to provide this information on the
    network. This could be done by reserving a service name in /etc/services
    (or NIS), by an X server, by the file system, by a special daemon, and
    many more. The important part is that the client and server agree on how
    to provide this information. The following describes how we will use
    special members in this class to achieve this. In brief, it is done by the
    server for a specific tester calling a member to publish the information
    for the service it provides and the client to access the server by
    providing the tester name and the requested service. The class will take
    care of the semantics of storing the information.

        There are special constructors and members that can be used for
    providing and accessing LTX services such as DSPIF, TCIF. These members
    provide a consistent way for servers to publish the required host/port
    information and a way for clients to access that info. Any members that
    reference "service" or "tester name" is a special member. Currently,
    the required information (when published) is placed into a file in the
    "ports" directory of the tester-s /ltx/testers directory (See examples
    below).

        The services provided in this manner are defined as an enumerated
    type in include/ltx_services.h. Although the class provides functionality
    to publish servers, it provides little support for writing server code.
    The basic system calls for socket servers such as listen(2), accept(2),
    etc. must still be used at a low level.

        Since providing LTX services is the most common use for this class,
    the programmer should use the service members and try and avoid the others.

        NOTE: The constructor does not allocate the read and write buffers;
    this is done when get_[read | write]_buff is called.  If read or write
    is called while the buffer pointers are NULL, a standard-sized DSP_MSG
    is allocated for the buffer involved.  This also occurs if a get_?*_buff
    routine is called with a zero requested size parameter.

        NOTE: Calls that have the hostname as an argument will accept NULL as
    a valid hostname. What they will do is use the local host.

 METHODS
    SERVER
    ~~~~~~
    SOCK_IPC (INT sid)

        Creates a SOCK_IPC using the socket specified by sid.  sid must be a
        point-to-point socket.

    VOID publish_service (TEXT *tester_name, LTXService service, STS &sts)

        Publishes the specified service for the specified tester that the
        socket was created for. It provides a method for a client to access
        LTX services by name.

    VOID unpublish_service (TEXT *tester_name, LTXService service, STS &sts)

        Removes the publication of the specified service on the specified
        tester. This is used to disallow connections from clients.

    VOID make_connect_sock (LTXService service, STS &sts );

        Creates a connection socket that can be used to listen for connection
        attempts and then to create point-to-point sockets.  The socket is
        created in the domain associated with the specified LTX service.  It
        makes the application that owns the SOCK_IPC become a server.

    VOID make_connect_sock (INT domain, STS &sts );

        Creates a connection socket that can be used to listen for connection
        attempts and then to create point-to-point sockets.  The socket is
        created in the specified domain (currently, only AF_UNIX and AF_INET
        are supported).  It makes the application that owns the SOCK_IPC become
        a server.

    INT connect_domain()

        Returns the domain of the connection socket (AF_UNIX or AF_INET).

    INT connect_port()

        Returns the port number of the connection socket (AF_INET sockets).

    TEXT *connect_path()

        Returns the path of the connection socket (AF_UNIX sockets).

    VOID setup (INT fd)

        Sets up the socket to use the specified file descriptor.  Closes any
        currently existing socket.  Performs the same function as the previous
        setup (except that it uses the specified file descriptor rather than
        opening the socket)


    SERVER/CLIENT
    ~~~~~~~~~~~~~
    DSP_MSG *read (STS &sts)

        read performs a blocking read of the size of a DSP_HDR into the
    read buffer on the socket.  It then reads a data section if the header-s
    length field is > 0. When satisfied, it returns a pointer to the read buffer.
    If the length in the received header is negative or larger than the space
    available, an error exit is taken via the STS parameter.

    DSP_MSG *get_read_buff (LWORD &sz, LWORD &req_sz, STS &sts)

        get_read_buff causes a read buffer of size req_sz to be allocated.  Sz
    is set to reflect the allocated size.  Req_sz = 0 causes a default buffer
    of sizeof (DSP_MSG) to be allocated.

    DSP_MSG *get_write_buff (LWORD &sz, LWORD &req_sz, STS &sts)
        get_write_buff causes a write buffer of size req_sz to be allocated.  Sz
    is set to reflect the allocated size.  Req_sz = 0 causes a default buffer
    of sizeof (DSP_MSG) to be allocated.

    VOID write (STS &sts)
        write sends the DSP_MSG at wmsg out the port.

    VOID close (STS &sts)

        Closes the socket

    VOID set_opt (STS &sts )

        Sets optimizations for the socket.  For AF_UNIX sockets, this currently
        does nothing.

        For AF_INET sockets, sets the TCP_NODELAY flag for the socket.  This
        stops the "50 ms delay during consecutive socket writes" problem on the
        Suns by telling TCP to immediately send outgoing messages (instead of
        buffering them) even while waiting for the ack for the first message.
        See function header comments for more information.

    VOID set_write_timeout(INT timeout, STS &sts)
        Set the timeout for writing to nonblocking sockets.  Default is 0 seconds.

    VOID set_special_id(LWORD id)

        Sets the special_id, which is used to store socket-related ids
        from other subsystems.  For example, in the X Toolkit, one can
        associate a callback with a socket by calling XtAppAddInput().
        This call returns an LWORD, which Xt typedefs to "InputId".
        When a socket is closed, this id is needed by the Xt function
        XtRemoveId() so that Xt can remove the callback.

    LWORD special_id()

        Returns the special id set by set_special_id().


    CLIENT
    ~~~~~~
    SOCK_IPC (TEXT *tester_name, LTXService service, STS &sts)

        Constructs a socket to a service provided by an LTX tester.
        This is the most common method or construction for LTX clients.

    SOCK_IPC (TEXT *host, INT port, BOOL dbstate, STS &sts)

        Construct a socket that is connected to the specified server. The
        server is specified by host and port number. The server must tell
        the client where it is and what port its listening socket is on.
        If the host is NULL, the local host will be used (gethostname()).

    SOCK_IPC (TEXT *sname, BOOL dbstate, STS &sts)

        Construct a socket that is connected to the specified server. The
        server is specified by the local Unix socket file.  The server must
        tell the client where the socket file is.

    BOOL service_is_published (TEXT *tester_name, LTXService service)

        Returns YES if the requested service is available for the specified
        tester. This does not need to be called be constructing a SOCK_IPC
        for a tester service since the tester service constructor will handle
        all of the error detection.

    VOID setup (TEXT *tester_name, LTXService service, STS &sts)

        Does the actual creation of the socket given an LTX service for a
        specified. This is called by the tester_name/service constructor.

    VOID setup (TEXT *host, INT port, BOOL dbstate, STS &sts)

        This function is called if the void argument constructor was used.
        It must be called before the SOCK_IPC is used. Failure to do so
        generates an unrecoverable error. It may also be called to close one
        socket connection and start another.  This may be necessary if the
        SOCK_IPC must serve more than one scope, i.e., be created in a
        subroutine and accessed outside of that routine. If the host is NULL,
        the local host will be used (gethostname()).

    VOID setup (TEXT *sname, BOOL dbstate, STS &sts )

        This function is called if the void argument constructor was used.
        It must be called before the SOCK_IPC is used. Failure to do so
        generates an unrecoverable error. It may also be called to close one
        socket connection and start another.  This may be necessary if the
        SOCK_IPC must serve more than one scope, i.e., be created in a
        subroutine and accessed outside of that routine.

EXAMPLES

        // NIC Server Example
            SOCK_IPC server_ipc;
            STS sts;

            // Make the connection socket.
            server_ipc.make_connect_sock (sts);
            if (!sts.ok ())
                {
                    printf ("Error: %s\n", sts.msg ());
                    exit (1);
                }

            // Publish the DSPIF service for the tester "thor".
            server_ipc.publish_service ("thor", eDspif, sts);
            if (!sts.ok ())
                {
                    printf ("Error: %s\n", sts.msg ());
                    exit (1);
                }

            // Go into the server stuff.
            int new_sock;
            int done = 0;
            listen ( server_ipc.sid(), 5);

            while ( ! done )
                {
                new_sock = accept ( server_ipc.sid(), 0, 0);
                ... do the work until something sets "done" to 1...
                }

            // Unpublish the service so no one else can connect up
            server_ipc.unpublish_service ("thor", eDspif, sts);
            if (!sts.ok ())
                {
                    printf ("Error: %s\n", sts.msg ());
                }

            // Close the socket
            server_ipc.close();
            exit (1);


        // NIC Client Example
            // Create the socket connection to tester "thor" s DSPIF.
            STS sts;
            SOCK_IPC dspif_ipc ("thor", eDspif, sts);
            IPC_MSG msg;

            // Make sure that the connection was made to the tester.
            if (!sts.ok ())
                {
                    printf ("Error: %s\n", sts.msg ());
                    exit (1);
                }

            // Send something to tester "thor" s TC through its DSPIF.
            msg.write_cmd (dpsif_ipc, DEV_TC, ..., sts);
            if (!sts.ok ())
                {
                    printf ("Error: %s\n", sts.msg ());
                    exit (1);
                }

SEE ALSO

    socket(2), bind(2), connect(2), accept(2), listen(2), IPC_MSG.

REVISION HISTORY
        00-03-09    jhj     LTXun09436: Changed default location for sockets.
        99-12-01    jhj     LTXun07690: Upgrade to handle Unix or internet
                            sockets.  Added new constructors and methods to
                            generically handle either type of connection.
        97-07-01    bobg    Added special_id0, set_special_id(), special_id().
        96-01-18    ctucker Removed msg_q_count and msg_q_front and added msg_q_last.
        96-01-17    sherryl Added STS to set_write_timeout() method.
        96-01-03    ctucker Added private func enq_msg() msg_q_count, msg_q_back
                                msg_q_front and public func print_msg_q.
        95-11-21    sherryl Added set_write_timeout() method.
        95-05-17    jfs     Added private methods rd() and wr() for handling
                                short reads and writes.
        95-04-26    bkd     Added set_tcp_nodelay() prototype and documentation.
        95-03-23    jfs     To add timeout control to prevent lockups when
                                the data source is locked:
                                Removed the sid() method to the IPC base class;
                                changed the deleted the sock member and put
                                its equivalent into fd on the IPC base class;
        05-02-94    Alski   Made the destructor virtual.
        04-08-94    sherryl Made get_service_name public.
                            Made server example more detailed.
        02-11-94    Alski   Added STS to get_service_name.
        02-04-94    judd    Fixed unterminated strings.
        01-07-94    Alski   Made the calls that create the socket by specifying
                            hostname accept a NULL hostname. In this case, the
                            member will lookup and use the local host.
        01-06-94    Alski   Separated the members into more of a client/server
                            association. Added support for the new method of
                            publishing and accessing LTX services by name.
                            Redocumented.
        04-26-93    JHP     Added a the capability to add sockets to the filesystem
                            by adding methods to create a file with the hostname and
                            port number (for connection sockets) and to connect to
                            a socket with such a file.  Also added close()
        01-15-92    JHP     Updated documentation, added constructor for a
                            socket that already exists, added make_connect_sock()
                            and connect_port()
        03-14-91    jfs     Added VOID constructor and publicized setup ();
        02-26-91    jfs     Added member function 'sid' to allow access to the
                                sock_ipc-s socket file descriptor for select().
        01-07-91    jfs     Created.

#endif // CLASS_DOC


#ifndef SOCK_IPC_HXX
#define SOCK_IPC_HXX

#include <sys/types.h>

#include <sys/socket.h>
#include <sys/un.h>
#include <netinet/in.h>
#include <pthread.h>

#include "include/ipc_msg.hxx"
#include "include/ltx_services.h"

#define SOCK_IPC_TMP_DIR "/tmp"
#define SOCK_IPC_PREFIX  "evxsk"

#define MAX_MSG_Q  10


typedef union { /* should have no endian issue; otherwise socket won't work */
    short family;
    struct sockaddr_un un;
    struct sockaddr_in in;
} SOCK_INFO;


class SOCK_IPC  : public IPC
    {
    BOOL    connect_sock;   // YES if this is a connection socket, NO if
                            // normal (point-to-point) socket
    SOCK_INFO addr;         // socket address information specific to the domain
    LWORD   special_id0;    // Used to store id's received from other systems
                            // (such as, the InputId from XtAppAddInput()).
    BOOL    debug;
    DSP_MSG *rmsg;
    LCOUNT   rsz;
    DSP_MSG *wmsg;
    LCOUNT   wsz;
    INT     write_timeout;
    DBG_DSP_MSG *msg_q[MAX_MSG_Q];
    COUNT   msg_q_last;
    COUNT   msg_q_back;
    VOID    init ();
    VOID    enq_msg (DSP_MSG *msg);

    VOID     get_service_filename(TEXT *dest, const char *tester_name,
                                   LTXService service, STS &sts );
    VOID     make_sock_file (TEXT *fname, STS &sts );
    BOOL     is_unix_socket (TEXT *fname, TEXT *sname = NULL);
    VOID     setup (TEXT *fname, STS &sts );

    LCOUNT   rd (VOID *buf, LCOUNT len, STS &sts );
    LCOUNT   wr (VOID *buf, LCOUNT len, STS &sts );
public:

    // Generic Members
    VOID        dbg (BOOL dbstate = YES) {debug = dbstate;};

    // Server Members
    SOCK_IPC (INT sid);
    SOCK_IPC (VOID);
    VOID        publish_service (TEXT *tester_name, LTXService service,
                                 STS &sts);
    VOID        publish_service (TEXT *tester_name, LTXService service)
        { STS sts(STS_DIE); publish_service(tester_name, service, sts); }
    VOID        unpublish_service (TEXT *tester_name, LTXService service,
                                   STS &sts);
    VOID        unpublish_service (TEXT *tester_name, LTXService service)
        { STS sts(STS_DIE); unpublish_service(tester_name, service, sts); }
    VOID        make_connect_sock (LTXService service, STS &sts);
    VOID        make_connect_sock (LTXService service)
        { STS sts(STS_DIE); make_connect_sock(service, sts); }
    VOID        make_connect_sock (INT domain, STS &sts);
    VOID        make_connect_sock (INT domain)
        { STS sts(STS_DIE); make_connect_sock(domain, sts); }

    INT         connect_domain() { return addr.family; }
    INT         connect_port()   { return (INT)ntohs(addr.in.sin_port); }
    TEXT       *connect_path()   { return (TEXT*)addr.un.sun_path; }
    VOID        setup (INT fd);

    // Server and Client Members.
    virtual  ~SOCK_IPC ();
    DSP_MSG    *read     (STS &sts);
    DSP_MSG    *read     ()
        { STS sts(STS_DIE); return read(sts); }
    DSP_MSG    *get_write_buff (LWORD &sz, LWORD &req_sz, STS &sts );
    VOID        write    (STS &sts );
    VOID        close (STS &sts);
    VOID        close ()
        { STS sts(STS_DIE); close(sts); }
    VOID        set_opt (STS &sts );
    VOID        set_special_id(LWORD id)
                    { special_id0 = id; }
    LWORD       special_id()
                    { return special_id0; }

    // Client Members
    SOCK_IPC (const char *tester_name, LTXService service,
                          STS &sts );
    SOCK_IPC (const char *host, INT port, BOOL dbstate,
                          STS &sts );
    SOCK_IPC (const char *sname, BOOL dbstate, STS &sts );
    BOOL        service_is_published(const char *tester_name, LTXService service);
    VOID        setup(const char *tester_name, LTXService service,
                       STS &sts );
    VOID        setup(const char *host, INT port, BOOL dbstate,
                       STS &sts );
    VOID        setup(const char *sname, BOOL dbstate, STS &sts);
    };


class MT_SOCK_IPC: public SOCK_IPC
{
public:
    MT_SOCK_IPC(void);
    ~MT_SOCK_IPC(void);

    // This call will block until lock becomes available
    int lock()   { return(pthread_mutex_lock(&sock_lock)); }

    // Unlocks a mutex if called by the owning thread
    int unlock() { return(pthread_mutex_unlock(&sock_lock)); }

    // Methods for nicif_sock_ptr handling synchronizing println
    void set_inside_fio_print(BOOL on)  { in_fio_print = on; }
    BOOL inside_fio_print()             { return in_fio_print; }

private:
    pthread_mutex_t sock_lock;
    BOOL            in_fio_print;  // For nicif_sock_ptr (see above)
};


#endif // SOCK_IPC_HXX
