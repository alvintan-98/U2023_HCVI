// sock_ipc.cxx     -   implementation of BSD4.3 based InterProcess Communication
//                      channel.
//
//              Copyright 1991, LTX Corporation, Westwood, MA
//                          All rights reserved.
//  Revision History
//  ~~~~~~~~~~~~~~~~
//  00-03-09    jhj     LTXun09436: Changed default location for sockets.
//  99-12-01    jhj     LTXun07690: Upgrade to handle Unix or internet
//                      sockets.  Added new constructors and methods to
//                      generically handle either type of connection.
//  99-04-22    jhj     LTXun03898:
//                        setup (TEXT*, INT, BOOL, STS&):
//                        setup (INT):
//                        make_connect_sock (STS&):
//                          Added calls to fcntl() after any sockets are created
//                          to prevent sockets from remaining open in processes
//                          that have been exec'd.
//  98-03-24    jrm     Added eEvxio(Debug), eFileio(Debug), eEvxioNicif, and
//                      eEvexecout services and removed eDev & relatives.
//  97-04-29    ero     SPR 9763: Added eSkillNicif services.
//  97-04-09    sherryl Changed remaining frees in msg_q to delete.
//  97-01-06    sherryl Fixed memory leak related to msg_q. enq_msg() changed
//                          malloc to new.
//  96-10-07    tomb    Resolve compilation messages reported by insight of
//                      insure++ 3.0 (SPR 9375).
//  96-04-26    bnk     Added ePifTcif, ePifTcifDebug, ePifNicif, ePifNicifDebug,
//                      ePifGpib services.
//  96-04-18    inna    SPR 8653: fixed compiler's warning message.
//  96-04-18    rjn     SPR 8308: In make_sock_file put null terminator in sockfiledir
//                          in correct position.
//  96-04-08    rjn     SPR 8308 - In make_sock_file changed mode in mkdir to 777 and
//                          umask to 0.
//  96-02-22    ctucker fixed purify errors in enq_msg.
//  96-01-22    ctucker SPR 7804 - added check for empty q when msg = CMD_DATA.
//  96-01-18    sherryl SPR 7815 - write_timeout now defaults to 0; added
//                      set_write_timeout(); fixed error msg
//  96-01-18    ctucker SPR 7804 - added initializer for msg_q in constructors.
//  96-01-17    ctucker SPR 7804 - added #include "include/cmd_text.h" to make print
//                          statements in print_msg_q more readable, and changed
//                          enq_msg to be more robust.
//  95-12-15    nonny   spr 6991 -  purify dlog_main (read and wr)
//  95-12-15    ctucker SPR 7804 - added functions enq_msg() and print_msg_q() to record
//                          and print the last ten dsp msgs that have come through the
//                            socket.
//  95-11-20    sherryl SPR 7815 - fixed logic errors in rd() and wr() functions
//                          and also added capability to wr() for NONBLOCKING sockets
//                          (which are used by the dlog access routines) to try writing
//                          for a period of time to a socket which would block
//  95-05-17    jfs     Added new private methods rd() and wr() for spr6668.
//  95-04-26    bkd     Added set_tcp_nodelay() member function.
//  95-03-23    jfs     Changed to reflect pushing the sock member and sid () method
//                        up to IPC.fd and IPC.sid() respectively. Also added the
//                        appropriate calls to use the timeout mechanism added there.
//  02-27-95    dano    Changed references to dspif to nicif so files and errors would no
//                          longer be misleading.
//  01-23-95    dano    Edited in a change by bkd that somehow did not get 'repl'ed during
//                          the id5.0 merge.  Here is the old comment:
//
//                          04-25-94    bkd     Added eTm case to switch(service) in
//                                                   get_service_name().
//
//  13-Dec-94   sherryl In setup (testername) check that /ltx/testers/<tester> exists
//  08-03-94    Ken     Fixed Sun compiler problem... STS_WARN is an action not a STS_CODE
//  25-May-94   alb     fixed gnu warnings: added prototypes for gethostname
//                      and mkdir
//  04-08-94    sherryl Modified make_sock_file to create the directory to hold the
//                          host/socket info file if it does not exist.
//  03-10-94    alski   Fixed mistake in the name for dspif in get_service_name.
//  11-02-94    alski   Made get_service_filename use get_service_name. Added
//                      support for the new debug services into get_service_name.
//                      Made get_service_filename check to see if the tester
//                      name provided is prefixed with "/ltx/testers/"
//  04-02-94    sherryl Changed include of sys/errno.h to errno.h to be POSIX compliant
//                          and so would compile on SUN.
//  02-02-94    dano    Reversed sense of return value of service_is_published() .
//  02-02-94    sherryl Set up includes so would compile on HP and Domain/OS bsd4.3.
//  02-02-94    judd    SOCK_IPC::read must set errno=0 on EOF.  EOF is not
//                      really an error condition.
//  24-01-94    Alski   #ifdef'd the socket headers for the APOLLO. This is
//                      because the APOLLO sysv compiler doesn't have the
//                      required headers for sockets.
//  17-01-94    judd    Changed SOCK_IPC::read to return UNIX_STS and not
//                      STS_ERROR when detecting EOF on a socket.
//  01-07-93    Alski   Added code to support host names that are specified as
//                      NULL. NULL hosts are now translated as being the local
//                      host (the host executing this process).
//  01-05-94    Alski   Fixed bug in CTOR SOCK_IPC (TEXT *, INT port, STS &).
//                      It was using the wrong scope of the port argument.
//                      Added code to simplify the publication of LTX service
//                      sockets.
//  07-13-93    JHP     Changed get_write_msg() to allocate enough room for the
//                      dsp_hdr
//  04-26-93    JHP     Added a the capability to add sockets to the filesystem
//                      by adding methods to create a file with the hostname and
//                      port number (for connection sockets) and to connect to
//                      a socket with such a file.  Also added close()
//  01-15-92    JHP     Fixed numerous bugs and limitations - now passes
//                      test_ipc_msg
//  03-14-91    jfs     Added no setup constructor.
//  01-08-91    jfs     Created.
//

#include <util/ltx_trans_path.h>

#include <sys/param.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
// #include <libc.h>
#include <sys/file.h>
#include <netinet/tcp.h>    // needed for TCP_NODELAY definition
#include <netdb.h>
#include <arpa/inet.h>
#include <fcntl.h>


#include "include/sock_ipc.hxx"
#include "include/files.h"
#include <unistd.h>
#include <sys/stat.h>

#include <cstdlib> 		// for system()
#include <sys/types.h>	// for getpid()
#include <unistd.h> 	// for getpid()
#include <sstream>		// for ostringstream

static void checkIsFdLocked(int fd);
static void recordWriteFd(int fd);

using std::system;
using std::ostringstream;

#define STACK_DUMP_CMD "/usr/bin/pstack "
#define DEMANGLE_CMD   " | /usr/bin/c++filt"

void stack_dump();
void stack_dump()
{
	ostringstream cmd;
	cmd << STACK_DUMP_CMD << getpid() << DEMANGLE_CMD << " >> /tmp/stack_dump.txt";
	system(cmd.str().c_str());
}


//#ifdef ENVISION
//#include <Profiler/Region_Timer.hxx>
//#endif

/*-h-  SOCK_IPC::SOCK_IPC (TEXT *tester_name, LTXService service,
 *                                    STS &sts)
 *
 *    TEXT        *tester_name - the tester to get service for
 *    LTXService  service      - the type of service requested
 *    STS         &sts         - returned status
 *
 *    Establishes a socket connection to the specified tester and service.
 *    Used for clients to connect to servers.
 */
 SOCK_IPC::SOCK_IPC(const char *tester_name, LTXService service, STS &sts)
{
    init();
    setup (tester_name, service, sts);
}

/*-h- SOCK_IPC::SOCK_IPC (VOID)
 *
 *    Initializes the object, but does not establish a socket connection.
 */
 SOCK_IPC::SOCK_IPC (VOID)
{
    init();
}

/*-h-  SOCK_IPC::SOCK_IPC (INT sockid)
 *
 *    INT  sockid - file descriptor of socket to use
 *
 *    Establishes a socket connection to the specified socket. The sockid must
 *    refer to an already existing socket (generally one returned from an
 *    accept() call on a connection socket).  Used for servers to accept
 *    connections from clients.
 */
 SOCK_IPC::SOCK_IPC (INT sockid)
{
    init();
    setup (sockid);
}

/*-h-  SOCK_IPC::SOCK_IPC (TEXT *host, INT port, BOOL db, STS &sts)
 *
 *    TEXT  *host - hostname of machine that has created the connection socket
 *    INT   port  - port numer of the connection socket
 *    BOOL  db    - YES if debugging is on, NO otherwise
 *    STS   &sts  - returned status
 *
 *    Establishes an internet socket connection to the specified host and port.
 *    Used for clients to connect to servers.
 */
 SOCK_IPC::SOCK_IPC(const char *host, INT port, BOOL db, STS &sts)
{
    init();
    setup (host, port, db, sts);
}

/*-h-  SOCK_IPC::SOCK_IPC (TEXT *sname, BOOL db, STS &sts)
 *
 *    TEXT  *sname - name of Unix socket file
 *    BOOL  db     - YES if debugging is on, NO otherwise
 *    STS   &sts   - returned status
 *
 *    Establishes a Unix socket connection to the specified socket file.
 *    Used for clients to connect to servers.
 */
 SOCK_IPC::SOCK_IPC(const char *sname, BOOL db, STS &sts)
{
    init();
    setup (sname, db, sts);
}

/*-h- VOID SOCK_IPC::init (VOID)
 *
 *    Routine for performing common initialization for all constructors.
 */
VOID SOCK_IPC::init (VOID)
{
    INT temp;

    connect_sock = NO;
    memset (&addr, 0, sizeof(addr));
    debug = NO;
    rmsg = wmsg = (DSP_MSG *)NULL;
    rsz = wsz = 0;
    write_timeout = 0;
    msg_q_last = msg_q_back = 0;
    for (temp=0; temp < MAX_MSG_Q; temp++) {
        msg_q[temp] = (DBG_DSP_MSG *)NULL;
    } // end for
}


/*-h-   VOID setup (TEXT *tester_name, LTXService service, STS &sts)
 *
 *      TEXT        *tester_name - the tester to get service for
 *      LTXService  service      - the type of service requested
 *      STS         &sts         - returned status
 *
 *    Constructs a connection to the specified tester and service. It does this
 *    by finding the information for the tester service and calling the other
 *    setup function.
 */
VOID SOCK_IPC::setup(const char *tester_name, LTXService service, STS &sts)
    {
       TEXT    pathname [MAX_PNAME];

        // Make sure the tester exists
	const char *temp = ltx_transform_path("/opt/ltx/testers/%s");
	TEXT *szFmt = (is_pathname (tester_name) ?
                       (TEXT*)"%s" : (char *)temp);
        TEXT    testerpath[1024];
        sprintf ( testerpath, szFmt, tester_name);
	delete [] (char *) temp;
	if (debug) printf ("SOCK_IPC: Tester is %s\n", testerpath);
        if ( access (testerpath, F_OK) )
            {
            sts.error (STS_ERROR, "SOCK_IPC::setup: tester %s does not exist.", testerpath);
            return;
            }

        // Get the service information.
        sts.clear();
        get_service_filename (pathname, tester_name, service, sts);
        if (!sts.ok ())
            return;

        // Make sure the requested service is published first.
        if (!service_is_published (tester_name, service))
            {
                sts.error (STS_ERROR, "SOCK_IPC::setup: requested service \"%s\" is not published for tester %s",
                           get_service_name (service, sts), tester_name);
                return;
            }

        if (debug)
            fprintf(stderr, "%s %d: SOCK_IPC::setup(%s, %s)\n", __FILE__, __LINE__, tester_name, get_service_name(service,sts));
        // Setup the socket.
        setup (pathname, sts);
    }

/*-h-   VOID get_service_filename (TEXT *dest, TEXT *tester_name,
 *                                 LTXService service, STS &sts)
 *
 *      TEXT *dest         - where to put the filename [MAXPATHNAME]
 *      TEXT *tester_name  - the tester we want the service filename for
 *      LTXService service - the requested service
 *      STS &sts           - the return status
 *
 *      This routine forms the filename which contains the host/port information
 *      for a specific tester and service.
 */
VOID SOCK_IPC::get_service_filename(TEXT *dest, const char *tester_name,
                                     LTXService service, STS &sts)
    {
                const char *temp = ltx_transform_path("/opt/ltx/testers/%s/ports/%s");
                TEXT	*szFmt = (is_pathname (tester_name) ?
						  (TEXT*)"%s/ports/%s" : (char *) temp);

        // Form the pathname from the tester name and service.
	  sprintf (dest, szFmt, tester_name,
			   get_service_name (service, sts));
	  delete [] (char *) temp;

    }

/*-h- VOID setup (TEXT *host, INT port, BOOL db, STS &sts)
 *
 *    TEXT  *host - hostname of machine that has created the connection socket
 *    INT   port  - port numer of the connection socket
 *    BOOL  db    - YES if debugging is on, NO otherwise
 *    STS   &sts  - returned status
 *
 *    Establishes an internet socket connection to the specified host and port.
 *    Used for clients to connect to servers.
 */
VOID SOCK_IPC::setup(const char *host, INT port, BOOL db, STS &sts)
{
    TEXT           local_host[MAXHOSTNAMELEN+1];
    u_long         ip_addr;
    BYTE           *host_addr;
    INT            sock;

    debug = db;

//
//  create the AF_INET socket
//
    sock = socket (AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        sts.error (UNIX_STS, "SOCK_IPC::setup: Can't create AF_INET socket\n");
        return;
    } /* end if */

    if (debug) printf ("SOCK_IPC: Socket is %#x\n", sock);

//
//  if no host was specified, get the address of the local host
//
    char buf_host[1024];
    int rc, err;
    struct hostent hbuf;
    struct hostent *hp;

    char buf_host1[1024];
    struct hostent hbuf1;

    if (host == NULL) {

        if (gethostname(local_host, sizeof(local_host)) == -1) {
            sts.error (UNIX_STS,"SOCK_IPC::setup: Can't get local host name\n");
            ::close (sock);
            return;
        } // end if

		rc = gethostbyname_r(local_host, &hbuf, buf_host, 1024, &hp, &err);

        if (0 != rc || NULL == hp)
        {
//			perror("SOCK_IPC::setup : gethostbyname_r");
            return;
        }

//
//  otherwise, get the address of the specified host
//
    } else {
		rc = gethostbyname_r(host, &hbuf1, buf_host1, 1024, &hp, &err);

        if (0 != rc)
        {
			perror("SOCK_IPC::setup : gethostbyname_r");
            return;
        }
		int err;
		struct hostent ret;
		char buf[1024];

		if ((hp == NULL) && ((int)(ip_addr = inet_addr(host)) != -1))
		{
			if (gethostbyaddr_r((char*) &ip_addr, sizeof(ip_addr), AF_INET, &ret, buf, 1024, &hp, &err))
			{
//				fprintf(stderr, "SOCK_IPC::setup : gethostbyaddr_r failed");
				return;
			}
        } // end if
    } // end if

//
//  if no address could be found, bail out
//
    if (hp == NULL) {
        sts.error (UNIX_STS, "SOCK_IPC::setup: Unknown host \"%s\"\n", host);
        ::close (sock);
        return;
    } // end if

    if (debug) {
        host_addr = (BYTE *) hp->h_addr_list[0];
        printf ("host (%s):\n", host);
        printf ("    name       = %s\n", hp->h_name);
        printf ("    addrtype   = %d\n", hp->h_addrtype);
        printf ("    length     = %d\n", hp->h_length);
        printf ("    addr       = %d.%d.%d.%d\n",
                host_addr[0], host_addr[1], host_addr[2], host_addr[3]);
    } // end if

//
//  connect the socket to the specified host and port
//
    addr.family = AF_INET;
    addr.in.sin_port = htons(port);
    memcpy (&addr.in.sin_addr.s_addr, hp->h_addr_list[0], hp->h_length);

    if (connect(sock, (CAST_OK struct sockaddr *)&addr, sizeof(addr.in)) < 0) {
        sts.error (UNIX_STS, "SOCK_IPC::setup: Connecting socket to %s:%d\n",
                   host, port);
        ::close (sock);
        return;
    } // end if

    if (debug) printf ("Connected...\n");

//
//  save the socket information
//
    setup (sock);
    return;
}

/*-h- VOID setup (TEXT *sname, BOOL db, STS &sts)
 *
 *    TEXT  *sname - name of Unix socket file
 *    BOOL  db     - YES if debugging is on, NO otherwise
 *    STS   &sts   - returned status
 *
 *    Establishes a Unix socket connection to the specified socket file.
 *    Used for clients to connect to servers.
 */
VOID SOCK_IPC::setup(const char *sname, BOOL db, STS &sts)
{
    INT sock;

    debug = db;

//
//  create the AF_UNIX socket
//
    sock = socket (AF_UNIX, SOCK_STREAM, 0);
    if (sock < 0) {
        sts.error (UNIX_STS, "SOCK_IPC::setup: Can't create AF_UNIX socket\n");
        return;
    } /* end if */

    if (debug) printf ("SOCK_IPC: Socket is %#x\n", sock);

//
//  connect the socket to the specified socket name
//
    addr.family = AF_UNIX;
    strcpy (addr.un.sun_path, sname);

    if (connect(sock, (CAST_OK struct sockaddr *)&addr, sizeof(addr.un)) < 0) {
        sts.error (UNIX_STS,
                   "SOCK_IPC::setup: Connecting socket to \"%s\"\n", sname);
        ::close (sock);
        return;
    } // end if

    if (debug) printf ("Connected...\n");

//
//  save the socket information
//
    setup (sock);
    return;
}

/*-h- VOID SOCK_IPC::setup (INT sockid)
 *
 *    INT  sockid - file descriptor of socket to use
 *
 *    Sets up the object to use the specified socket.  Will close any currently
 *    open socket.
 */
VOID SOCK_IPC::setup (INT sockid)
{
    socklen_t length;
    STS sts;

    connect_sock = NO;

    set_sid (sockid, sts);
    if (rmsg) delete rmsg;
    if (wmsg) delete wmsg;
    rmsg = wmsg = (DSP_MSG *)NULL;
    rsz = wsz = 0;

    if (sockid > 0) {
        fcntl (sockid, F_SETFD, 1);
        length = sizeof(addr);
        getsockname (sockid, (CAST_OK struct sockaddr *)&addr, &length);
    } // end if

    set_opt(sts); // get rid of 50ms Nagle delay.

}

/*-h- BOOL SOCK_IPC::is_unix_socket (TEXT *fname, TEST *sname)
 *
 *    TEXT  *fname - name of file that contains socket info
 *    TEXT  *sname - actual socket file
 *
 *    Determines if the specified file is a Unix socket or a link to a Unix
 *    socket.  If the file is a socket file and sname is not NULL, sname is
 *    filled in to contain the actual socket file (in case fname is a link).
 */
BOOL SOCK_IPC::is_unix_socket (TEXT *fname, TEXT *sname)
{
    struct stat statbuf;
    INT         result;
    BOOL        is_sock;

//
//  get status information from the file
//  determine if the file is a socket file
//
    if (stat(fname, &statbuf) != 0) return NO;
    is_sock = (S_ISFIFO(statbuf.st_mode) || S_ISSOCK(statbuf.st_mode));

//
//  get the socket file name if requested
//
    if (is_sock && sname) {
        result = readlink (fname, sname, MAX_PNAME-1);
        if (result > 0) {
            sname[result] = '\0';
        } else {
            strcpy (sname, fname);
        } // end if
    } // end if

    return is_sock;
}

/*-h- VOID SOCK_IPC::setup (TEXT *fname, STS &sts)
 *
 *    TEXT  *fname - name of file that contains socket info
 *    STS   &sts   - returned status
 *
 *    Constructs a connection to the specified socket file.  The file is either
 *    a link to a Unix socket file, or it is an actual file that contains host
 *    and port information for an internet socket.
 */
VOID SOCK_IPC::setup (TEXT *fname, STS &sts)
{
    TEXT   buf[MAX_PNAME];
    F_STRM f;
    TEXT   host[MAXHOSTNAMELEN+1];
    INT    port;

//
//  if the file is a socket file, connect to it
//
    if (is_unix_socket(fname, buf)) {
        setup (buf, NO, sts);

//
//  if the file is not a socket file, read the host/port info from it
//
    } else {

//
//      open the socket description file
//
        sts.clear();
        f.open (fname, "r", sts);
        if (!sts.ok()) return;

//
//      read in the hostname and port number
//
        f.readln (host, sizeof(host), sts, YES);
        if (!sts.ok()) return;

        f.readln (buf, sizeof(buf), sts, YES);
        if (!sts.ok()) return;
        port = atoi (buf);

        f.close (sts);
        if (!sts.ok()) return;

//
//      make the connection
//
        setup (host, port, NO, sts);

    } // end if
}

/*-h- SOCK_IPC  ~SOCK_IPC (void)
 *
 *    Deallocates the read buffer and write buffer if they have been allocated.
 *    The socket is closed in base class destructor.
 */
SOCK_IPC:: ~SOCK_IPC (void)
{
    INT temp;

    if (rmsg) delete (rmsg);
    if (wmsg) delete (wmsg);

    rmsg = wmsg = NULL;

    for (temp=0; temp < MAX_MSG_Q ; temp++) {
        if (msg_q[temp]) {
            delete[] msg_q[temp]->hdr;
            delete[] msg_q[temp];
            msg_q[temp] = NULL;
        } // end if
    } // end for

    if (connect_sock && (connect_domain() == AF_UNIX)) unlink (connect_path());

    return;
}


/*-h- VOID publish_service (TEXT *tester_name, LTXService service, STS &sts)
 *
 *     TEXT *tester_name    - the tester who's service is to be published
 *     LTXService service   - the service name to publish
 *     STS &sts             - the return  status
 *
 *    This routine writes a file in the specified tester's ports directory
 *    containing the information about the socket. This is only a valid
 *    call for connection sockets (servers).
 *
 */
VOID SOCK_IPC::publish_service (TEXT *tester_name, LTXService service, STS &sts)
    {
        TEXT     pathname [MAX_PNAME];

        // Make sure we are a connection socket.
        if (!connect_sock)
            {
                sts.error (STS_ERROR, "SOCK_IPC::publish_service: attempt to publish a non-connection socket for service \"%s\" on tester %s",
                           get_service_name (service, sts), tester_name);
                return;
            }

        // Get the service file name.
        sts.clear();
        get_service_filename (pathname, tester_name, service, sts);
        if (!sts.ok ())
            return;

        // Unpublish the service if it published now.
        if (service_is_published (tester_name, service))
            {
                unpublish_service (tester_name, service, sts);
                if (!sts.ok ())
                    return;
            }

        // Make the file.
        make_sock_file (pathname, sts);
    }

/*-h-   BOOL service_is_published (TEXT *tester_name, LTXService service)
 *
 *     TEXT *tester_name    - the tester who's service we are querying
 *     LTXService service   - the service to check
 *
 *     This routine returns a boolean indicating whether the requested service
 *     is currently published and accessable. Returns NO if the service
 *     requested is unknown or the publication is unreadable.
 */
BOOL SOCK_IPC::service_is_published(const char *tester_name, LTXService service)
    {
        TEXT        pathname [MAX_PNAME];
        STS         sts;

        // Get the service filename.
        sts.clear();
        get_service_filename (pathname, tester_name, service, sts);
        if (!sts.ok ())
            return (NO);

        // See if the file exists and is readable.
        return (ltx_access(pathname, F_OK) == 0);
    }

/*-h- VOID unpublish_service (TEXT *tester_name, LTXService service, STS &sts)
 *
 *     TEXT *tester_name    - the tester who's service is to be unpublished
 *     LTXService service   - the service name to unpublish
 *     STS &sts             - the return  status
 *
 *    This routine removes a file in the specified tester's ports directory
 *    containing the information about the socket. This is only a valid
 *    call for connection sockets (servers).
 *
 */
VOID SOCK_IPC::unpublish_service (TEXT *tester_name, LTXService service, STS &sts)
    {
    TEXT    pathname [MAX_PNAME];

    // Make sure we are a connection socket.
    if (!connect_sock)
        {
        sts.error (STS_ERROR, "SOCK_IPC::unpublish_service: can not unpublish a non-connection socket for service \"%s\" on tester %s",
                   get_service_name (service, sts), tester_name);
        return;
        }

    // Get the service file name.
    sts.clear();
    get_service_filename (pathname, tester_name, service, sts);
    if (!sts.ok ())
        return;

    // Delete the file.
    if (unlink (pathname) == -1)
        {
        sts.error (UNIX_STS, "SOCK_IPC::unpublish_service: failed to unpublish service \"%s\" on tester %s",
                   get_service_name (service, sts), tester_name);
        }
    }

/*-h- LCOUNT rd (VOID *buf, LCOUNT l, STS &sts)
 *
 *    rd reads l bytes from the socket into buf, handling short reads.
 *    Returns -1 on failure or number of bytes read on success.
 *    Since the Unix read function returns 0 at end of file, and we consider this
 *    and error, when 0 is returned from ::read we set the sts and return -1.
 */
LCOUNT SOCK_IPC::rd (VOID *buf, LCOUNT l, STS &sts)
{
    LCOUNT k, n;
    FAST BYTE *p = (BYTE *)buf;
    LCOUNT tot = l;

    if (!buf)
    {
        sts.error (STS_ERROR, "SOCK_IPC::rd: fd %d - called with no buffer", sid());
        return (-1);
    }
    if (l < 0)
    {
        sts.error (STS_ERROR, "SOCK_IPC::rd: fd %d - called with bad length %d", sid(), l);
        return (-1);
    }

    checkIsFdLocked(sid());

    //loop until we read all data requested or error
    // loop_count is a count for the max number of trys
    // to read due to EINTR occuring.
    int loop_count = 0;
    for (k = n = 0; l; )
    {
        int ret = read_ready(sts);

        //check for timeout
        if (ret == 0)
        {
            sts.error (STS_ERROR, "SOCK_IPC::rd: fd %d  pid=%d - timeout reading %ld bytes; read %ld", sid(), getpid(), tot, n); // msh - changed from improper UNIX_STS
            return (-1);
        }
        else if (ret < 0)
        {
            return (-1); // error already recorded in sts
        }

        k = ::read (sid (), p, (unsigned) l);

        //if there was an error reading from the socket
        if (k < 0)
        {
            if (errno == EINTR || errno == EAGAIN) // try to read again if EINTR/EAGAIN occured
            {
                sts.error (STS_ERROR, "SOCK_IPC::rd: fd %d - interrupted read; errno=%d", sid(), errno); sts.clear(); // !!!debug - remove me
                if (loop_count++ < 10) { continue; };
            	sts.error (UNIX_STS, "SOCK_IPC::rd: fd %d Bailing out due to excessive EINTR/EAGAIN reading %ld bytes; read %ld", sid(), tot, n);
            }
            else { sts.error (UNIX_STS, "SOCK_IPC::rd: fd %d - error reading %ld bytes; read %ld", sid(), tot, n);  }
            return (-1);
        }
        //else if end of file encountered
        else if (k == 0)
        {
            sts.error (STS_SOCK_EOF, "SOCK_IPC::rd: fd %d - IPC Channel at EOF reading %ld bytes; read %ld", sid(), tot, n);
            return (-1);
        }
        p += k;
        l -= k;
        n += k;
    }
    return (n);
}

/*-h- DSP_MSG *read (STS &sts)
 *
 *    reads in a formatted DSP_MSG, header first, then data.  Returns
 *    pointer to buffer.
 */
DSP_MSG * SOCK_IPC::read (STS &sts)
    {
    FAST LCOUNT l;
    LCOUNT k;

    sts.clear();

    //allocate a read buffer if we don't already have one
    if (!rmsg)
        {
        rsz = sizeof (DSP_MSG);
        //rmsg = (DSP_MSG *) new BYTE [rsz];
        //memset(rmsg, 0, rsz);  //init to all 0
        rmsg = new DSP_MSG; //use class object initialization
        }
  // read in a DSP_HDR
    k = rd (rmsg, HDR_SIZE, sts);


 // if k is less than 0 return, sts was set in rd()
    if (k < 0)
      return (NULL);

  // msg_q - put msg on q
    if (debug)
        enq_msg(rmsg);

  // determine the number of data accompany the header
    l = (LCOUNT)rmsg->len;

  //validate the length
    if(l < 0 || l > (int)(rsz - HDR_SIZE))
        {
        sts.error (UNIX_STS,
            "SOCK_IPC::read(hdr): fd %d - data size (0x%X) too large or negative!", sid(), l);
        return (NULL);
        }

  // Now get the data
    if (l)
      {
        k = rd (&rmsg->data[0], l, sts);

      // if k is less than 0 return, sts was set in rd()
        if (k < 0)
          return (NULL);
      }
    return (rmsg);
    }


/*-h- LCOUNT wr (VOID *buf, LCOUNT l, STS &sts)
 *
 *    wr writes the data at buf out the socket, accounting for partial writes.
 *    If an error occurs during writing, the error exit is taken and -1 is
 *    returned. On success, it returns the count of bytes actually written.
 */
LCOUNT SOCK_IPC::wr (VOID *buf, LCOUNT l, STS &sts)
    {
    //#ifdef ENVISION
    //    Region_Timer rt( "SOCK_IPC::wr",
    //               __FILE__, __LINE__, 0 );
    //#endif
    LCOUNT& len = l; // can't stand the 'l'; looks like a '1'
    LCOUNT  n;

    sts.clear();

    if (!buf)
        {
        sts.error (UNIX_STS, "SOCK_IPC::wr: No write buffer!");
        return -1;
        }

    if (len < 0)
        {
        sts.error (UNIX_STS, "SOCK_IPC::wr: data size (0x%X) or negative!", len);
        return -1;
        }

  // If the socket was not set to NONBLOCKING then the write will never return until
  // all requested bytes are written or some other error occurs.
    errno = 0;
    for (;;)
    {
    //#ifdef ENVISION
    //    Region_Timer rt( "SOCK_IPC:: system write",
    //                     __FILE__, __LINE__, 0 );
    //#endif

        recordWriteFd(sid());
        n = ::write (sid(), buf, (unsigned int)len);
        if (n >= 0 || errno != EINTR) { break; }
        sts.error (STS_ERROR, "SOCK_IPC::wr: fd %d - interrupted blocking write; errno=%d", sid(), errno); sts.clear(); // !!!debug - remove me
    }

  // If  the write succeeded on the first try, return the number of bytes written.
    if ( n == len )
        return len;

  // If not all bytes written, and the write_timeout is not 0, try again.
  // For example, the dlog server sets the dlog access sockets to NONBLOCKING
  // (Apollo: O_NDELAY,  Sun: O_NONBLOCK) after they are opened.
    if ( write_timeout )
        {
      // We'll keep moving the pointer along the buffer for each successful
      // write, and keep track of the number of bytes left to write
        LCOUNT bytes_left   = (n == -1) ? len   : len - n;
        VOID *moving_ptr = (n == -1) ? buf : (BYTE *)buf + n;

        INT time_to_wait = write_timeout * 1000000; // set the wait time in microseconds
        while (time_to_wait > 0)
            {
          // Wait, then try again
            static struct timeval timeout;
            timeout.tv_sec = 0;
            timeout.tv_usec = 10000;    // wait 10 millisecs

            if (select(0, (fd_set *)NULL, (fd_set *)NULL, (fd_set *)NULL, &timeout) < 0)
                {
                if (errno == EINTR)
                {
                    sts.error (STS_ERROR, "SOCK_IPC::wr: fd %d - interrupted select; errno=%d", sid(), errno); sts.clear(); // !!!debug - remove me
                    continue;
                }
                sts.error(UNIX_STS, "SOCK_IPC::wr: fd %d - error calling select while waiting for room in socket", sid());
                return -1;
                }

          // reduce the time left to wait and try the write again
            time_to_wait -= 10000;
            n = ::write (sid(), moving_ptr, (unsigned int)bytes_left);

          // if we managed to write the rest, return here saying that all written
            if (n == bytes_left)
                return len;
            if (n < 0)
            {   if (errno != EINTR && errno != EAGAIN && errno != ENOSPC)
                {   n = len - bytes_left; break;
                }
                sts.error (STS_ERROR, "SOCK_IPC::wr: fd %d - interrupted write w/timeout; errno=%d", sid(), errno); sts.clear(); // !!!debug - remove me
            }
          // If we're here, move the pointer, reduce bytes left and loop again
            bytes_left  = (n == -1) ? bytes_left : bytes_left - n;
            moving_ptr  = (n == -1) ? moving_ptr : (BYTE *)moving_ptr + n;
            } // end while

        }

  // If we reach here, we could not write the buffer
    sts.error (UNIX_STS, "SOCK_IPC::wr: fd %d - error writing message of size %ld; wrote %ld bytes; timeout %d", sid(), len, (n < 0 ? 0 : n), write_timeout);
    return -1;

    }


/*-h- VOID write (STS &sts)
 *
 *    writes the formatted DSP_MSG assumed to be in wmsg header first, then data.
 *    If the length of the data field is greater than wsz or less than 0, an
 *    error exit is taken.
 */
VOID SOCK_IPC::write (STS &sts)
    {
    //#ifdef ENVISION
    //    Region_Timer rt( "SOCK_IPC::write",
    //               __FILE__, __LINE__, 0 );
    //#endif

    FAST INT l;

    sts.clear();

    if (!wmsg)
        {
        sts.error (STS_ERROR, "SOCK_IPC::write: No write buffer!\n");
        return;
        }
    l = wmsg->len;
    if ((l > wsz) || (l < 0))
        {
        sts.error (STS_ERROR,
               "SOCK_IPC::write: data size (0x%X) too large or negative!\n",
                       l);
        return;
        }

    //calculate the total size of the data (header + data)
    l += HDR_SIZE;

  //write the entire buffer
    wr ((VOID *)wmsg, l, sts);

  // msg_q - Put msg on msg q
    if (debug)
        enq_msg(wmsg);


  // Since wr() sets the sts to the appropriate error message if any, we don't need to
  // check it here.  Just return;

    return;

    }


/*-h- DSP_MSG *get_write_buff (LWORD &sz, LWORD &req_sz, STS &sts)
 *
 *    get_read_buff allocates req_sz BYTES for reading messages.  If req_sz
 *    is zero, it performs the default allocation.  In either event, the
 *    address of the allocated buffer is returned.  If there was already a
 *    read buffer, it is deallocated, causing any data in it to be lost.
 */
DSP_MSG * SOCK_IPC:: get_write_buff (LWORD &sz, LWORD &req_sz, STS &sts)
    {

    if (!wmsg)
        {
        wsz = req_sz ? req_sz : (sizeof (DSP_MSG) - sizeof (DSP_HDR));
        if (wsz > (sizeof (DSP_MSG) - sizeof (DSP_HDR)))
            {
            sts.error(STS_ERROR, "SOCK_IPC::get_write_buf: required buffer size (0x%X) too big.\n", wsz);
            return (NULL);
            }
        //wmsg = (DSP_MSG *)new BYTE[wsz + sizeof (DSP_HDR)];
        wmsg = new DSP_MSG; //use class object constructor
        if (!wmsg)
            {
            sts.error (UNIX_STS,
                       "SOCK_IPC::get_write_buff: new buffer size (0x%X) failed.\n", wsz);
            return (NULL);
            }
        }

    //init to zero
    //memset(wmsg, 0, wsz + sizeof(DSP_HDR)); //this is not necessary since we'll put stuff in the DSP_MSG anyway
    sz   = sizeof (DSP_MSG) - sizeof (DSP_HDR); //fixed one DSP_MSG data size
    return (wmsg);

    }

/*-h- VOID SOCK_IPC::make_connect_sock (LTXService service, STS &sts)
 *
 *    LTXService  service - the type of service requested
 *    STS         &sts    - returned status
 *
 *    Creates a connection socket that can be used to listen for connection
 *    attempts and then to create point-to-point sockets.  The socket is
 *    created in the domain associated with the specified service.
 *
 *    Before connection will actually be accepted, the socket must be
 *    identified as willing to accept connections and a queue limit for
 *    incoming connections must be set with listen(2).  It is not clear why
 *    this is not done here.
 *
 *    If an error occurs, a bad status is returned through sts.
 */
VOID SOCK_IPC::make_connect_sock (LTXService service, STS &sts)
{
    make_connect_sock (get_service_domain(service, sts), sts);
    return;
}

/*-h- VOID SOCK_IPC::make_connect_sock (INT domain, STS &sts)
 *
 *    INT  domain - connection domain (AF_UNIX, AF_INET)
 *    STS  &sts   - returned status
 *
 *    Creates a connection socket that can be used to listen for connection
 *    attempts and then to create point-to-point sockets.  The socket is
 *    created in the specified domain (currently, only AF_UNIX and AF_INET
 *    are supported).
 *
 *    Before connection will actually be accepted, the socket must be
 *    identified as willing to accept connections and a queue limit for
 *    incoming connections must be set with listen(2).  It is not clear why
 *    this is not done here.
 *
 *    If an error occurs, a bad status is returned through sts.
 */
VOID SOCK_IPC::make_connect_sock (INT domain, STS &sts)
{
// take out this change for compile warning; it seems it causes socket failure
#ifdef LINUX_TARGET
    TEXT ptr[20];
    INT itmp;
#else
    TEXT *ptr;
#endif
    socklen_t  length;
    INT  conn_sock;

//
//  initialize information according to the domain
//
    addr.family = (short)domain;
    switch (connect_domain()) {

        case AF_UNIX:
#ifdef LINUX_TARGET
            sprintf(ptr, "%s/%sXXXXXX", SOCK_IPC_TMP_DIR, SOCK_IPC_PREFIX);
            itmp = mkstemp(ptr);
            if(itmp == -1)
                {
                sts.error (STS_ERROR,
                       "SOCK_IPC::make_connect_sock: mkstemp failed (%d)\n",
                       itmp);
                return;
                }
            ::close(itmp);
            unlink(ptr);
            strcpy (addr.un.sun_path, ptr);
#else
            ptr = tempnam (SOCK_IPC_TMP_DIR, SOCK_IPC_PREFIX);
            strcpy (addr.un.sun_path, ptr);
	    // tempnam function uses malloc , so we have to use free not delete. SPR 13375.
            free (ptr);
#endif
            length = sizeof(addr.un);
            break;

        case AF_INET:
            addr.in.sin_port = 0;
            addr.in.sin_addr.s_addr = INADDR_ANY;
            length = sizeof(addr.in);
            break;

        default:
            sts.error (STS_ERROR,
                       "SOCK_IPC::make_connect_sock: Invalid domain (%d)\n",
                       domain);
            return;

    } /* end switch */

//
//  create the connection socket
//
    conn_sock = socket (connect_domain(), SOCK_STREAM, 0);
    if (conn_sock < 0) {
        sts.error (UNIX_STS,
                   "SOCK_IPC::make_connect_sock: Can't create socket\n");
        return;
    } /* end if */

//
//  automatically closes the open socket upon calling an exec() function
//
    while (fcntl (conn_sock, F_SETFD, 1) < 0)
    {    if (errno == EINTR) { continue; }
         sts.error (UNIX_STS,"SOCK_IPC::make_connect_sock: fcntl(conn_sock, F_SETFD) failed\n");
         return;
    }
//
//  bind the socket in the appropriate domain
//
    if (bind(conn_sock, (CAST_OK struct sockaddr *)&addr, length) != 0) {
        sts.error (UNIX_STS,
                   "SOCK_IPC::make_connect_sock: Can't bind to socket %d\n",
                   conn_sock);
        ::close (conn_sock);
        return;
    } // end if

//
//  get socket information
//
    if (getsockname(conn_sock, (CAST_OK struct sockaddr *)&addr, &length) != 0) {
        sts.error (UNIX_STS,
                   "SOCK_IPC::make_connect_sock: Can't get name of socket %d\n",
                   conn_sock);
        ::close (conn_sock);
        if (connect_domain() == AF_UNIX) unlink (connect_path());
        return;
    } // end if

//
//  save the socket id and indicate a connection socket
//
    if (connect_domain() == AF_UNIX) chmod (connect_path(), 0666);
    set_sid (conn_sock, sts);
    connect_sock = YES;
//    sts.error (STS_ERROR, "SOCK_IPC::make_connect_sock: fd %d - created %s domain socket", sid(), connect_domain()==AF_UNIX ? "UNIX" : "INET"); sts.clear(); // !!!debug - remove me
    return;
}

/*-h- VOID SOCK_IPC::make_sock_file (TEXT *fname, STS &sts)
 *
 *    TEXT  *fname - filename of socket file to create
 *    STS   &sts   - returned status
 *
 *    Creates a file named 'fname' relevant to the socket type.  If the
 *    socket is a UNIX socket, the file is linked to the actual socket file.
 *    If the socket is an INET socket, the file is created with the hostname
 *    on line 1 and the port number on line 2.  This allows other processes
 *    to easily access this socket through the filesystem (like mailboxes).
 *
 *    If the directory that the file should be in does not exist an attempt
 *    is made to create it.
 */
VOID SOCK_IPC::make_sock_file (TEXT *fname, STS &sts)
{
    TEXT    sockdir[MAX_PNAME];
    TEXT    *last_slash;
    mode_t  old_mask;
    INT     result;
    TEXT    host[MAXHOSTNAMELEN+1];
    F_STRM  f;

//
//  make sure the socket directory exists
//
    strcpy (sockdir, fname);
    last_slash = strrchr (sockdir, '/');
    *last_slash = '\0';
    old_mask = umask (0);
    result = mkdir (sockdir, 0777);
    umask (old_mask);
    if ((result != 0) && (errno != EEXIST)) {
        sts.error (UNIX_STS,
                   "SOCK_IPC::make_sock_file: Can't create directory \"%s\"\n",
                   sockdir);
        return;
    } // end if

//
//  blow away any old file
//
    if (unlink (fname) < 0 && errno != ENOENT)
    {	sts.error (UNIX_STS, "SOCK_IPC::make_sock_file: unlink failed for %s\n", fname);
    }
//
//  if the socket is a Unix socket, make a link to it
//
    if (connect_domain() == AF_UNIX) {
        if (symlink(connect_path(), fname) != 0) {
            sts.error (UNIX_STS,
                       "SOCK_IPC::make_sock_file: Can't create link \"%s\"\n",
                       fname);
            return;
        } // end if

//
//  otherwise, create the socket file with host/port information
//
    } else {

//
//      get the hostname of the local machine
//
        if (gethostname(host, sizeof(host)) != 0) {
            sts.error (UNIX_STS,
                       "SOCK_IPC::make_sock_file: Can't get local host name\n");
            return;
        } // end if

//
//      open the file
//
        sts.clear();
        f.open (fname, "w", sts);
        if (!sts.ok()) {
            sts.error (UNIX_STS,
                       "SOCK_IPC::make_sock_file: Can't create file \"%s\"\n",
                       fname);
            return;
        } // end if
        f.change_mode (0666);

//
//      write out the data
//
        f.printf ("%s\n", host);
        f.printf ("%d\n", connect_port());
        f.close (sts);

    } // end if
}

/*-h-   VOID SOCK_IPC::close (STS &sts)
 *
 *      STS     &sts        - returned status
 *
 *      closes the socket
 */
VOID SOCK_IPC::close (STS &sts)
{
    set_sid (0, sts);
}


/*-h- VOID SOCK_IPC::set_opt (STS &sts)
 *
 *    STS  &sts - returned status
 *
 *    Sets desired optimizations for the socket.  This should be called by
 *    processes at both ends of the socket connection if the optimizations are
 *    desired.  It is not clear why this is not done automatically.
 *
 *    If the socket it a Unix socket, it does nothing.
 *
 *    If the socket is an internet socket, it sets the TCP_NODELAY flag for the
 *    socket.  This stops the "50 ms delay during consecutive socket writes"
 *    problem on Suns by telling TCP to immediately send outgoing messages
 *    (instead of buffering them) even while waiting for the ack for the first
 *    message.  In certain cases, such as in heavy communication exchanges like
 *    between the TC and TM's, this 50 ms delay can cause *HUGE* execution time
 *    slowdowns of several minutes or more.
 */
VOID SOCK_IPC::set_opt (STS &sts)
{
    signed int optval = (signed int)TRUE;
    int optlen = sizeof(optval);

	char buf_prot[1024];
	int rc;
	struct protoent protoent;
	static struct protoent *tcp_p_level;

	rc = getprotobyname_r("tcp", &protoent, buf_prot, 1024, &tcp_p_level);

	if (0 != rc || NULL == tcp_p_level)
	{
//		perror("SOCK_IPC::set_opt : getprotobyname_r");
		return;
	}

//	static struct protoent *tcp_p_level = getprotobyname("tcp"); //make it static so it's called only once, we can save time from calling this all the times - yux 05/27/2003

//
//  only set optimizations appropriate for the domain
//
    if (connect_domain() == AF_INET) {

//
//      TCP_NODELAY
//
    //tcp_p_level = getprotobyname("tcp");

	// Checking wether tcp_p_level is not null.
	if(tcp_p_level !=NULL) {
        	if (setsockopt(sid(), tcp_p_level->p_proto, TCP_NODELAY,
                       (char *)&optval, optlen) < 0) {
            	sts.error (UNIX_STS,
                       "SOCK_IPC::set_opt(): Error setting TCP_NODELAY.\n");
        	} // end if
	}

    } // end if
}

/*-h-   VOID SOCK_IPC::enq_msg(DSP_MSG *msg)
 *
 *      DSP_MSG    *msg    - msg to push on que
 *
 *      pushes dsp msg on que if it is a command and
 *      not just data
 */
VOID SOCK_IPC::enq_msg(DSP_MSG *msg)

    {

    if (msg->cmd == DSP_DATA)   //check for command or data
        {
        if (msg_q[msg_q_last] != NULL)
            {
            msg_q[msg_q_last]->cmd_count++;   //if data update len and count
            msg_q[msg_q_last]->cmd_len = msg_q[msg_q_last]->cmd_len + msg->len;
            msg_q[msg_q_last]->hdr->eoc = msg->eoc;
            }
        }
    else
        {
        if ( msg_q[msg_q_back] != NULL)    //delete any old msgs
            {
            delete [] ( msg_q[msg_q_back]->hdr );
            delete [] ( msg_q[msg_q_back] );
            }
        msg_q[msg_q_back] =  (DBG_DSP_MSG * ) new BYTE[sizeof (DBG_DSP_MSG)];
        msg_q[msg_q_back]->hdr = ( DSP_HDR *) new BYTE[sizeof (DSP_HDR)];

        msg_q[msg_q_back]->hdr->source = msg->source;
        msg_q[msg_q_back]->hdr->dest = msg->dest;
        msg_q[msg_q_back]->hdr->cmd = msg->cmd;
        msg_q[msg_q_back]->hdr->head = msg->head;
        msg_q[msg_q_back]->hdr->status = msg->status;
        msg_q[msg_q_back]->hdr->len = msg->len;
        msg_q[msg_q_back]->hdr->eoc = msg->eoc;

        msg_q[msg_q_back]->cmd_count = 1;
        msg_q[msg_q_back]->cmd_len = msg->len;
        msg_q_last = msg_q_back;
        msg_q_back = (msg_q_back+1) % MAX_MSG_Q;
        }

   }


/*-h- MT_SOCK_IPC::MT_SOCK_IPC(void)
 *
 *    Constructor.
 *    Initializes object, but does not establish socket connection.
 */
MT_SOCK_IPC::MT_SOCK_IPC(void):
    SOCK_IPC()
{
    in_fio_print = NO;
    pthread_mutex_init(&sock_lock, NULL);
}


/*-h- MT_SOCK_IPC::~MT_SOCK_IPC(void)
 *
 *    Destructor.
 */
MT_SOCK_IPC::~MT_SOCK_IPC(void)
{
    pthread_mutex_destroy(&sock_lock);
}


//-----------------------------------------------------------------------------
//
// Temporary check code. Remove someday.
//
//-----------------------------------------------------------------------------

#include <array>
#include <execinfo.h>
#include <mutex>
#include <pthread.h>
#include "comm_utils/TraceLog.h"
#include <map>

using namespace std;
using namespace stgcore::CommUtils;

static pthread_t threadIds[FD_SETSIZE];
static int counts[FD_SETSIZE];
static bool writeFds[FD_SETSIZE];
static mutex mtx;

namespace {
    map<pthread_t, array<bool, FD_SETSIZE>> & selectFds()
    {
        static map<pthread_t, array<bool, FD_SETSIZE>> * instance = new map<pthread_t, array<bool, FD_SETSIZE>>();
        return *instance;
    }
}


void recordLockedFd(int fd)
{
    lock_guard<mutex> lock(mtx);

    threadIds[fd] = pthread_self();
    ++counts[fd];
}


void recordUnlockedFd(int fd)
{
    lock_guard<mutex> lock(mtx);

    --counts[fd];
}


static void recordWriteFd(int fd)
{
    lock_guard<mutex> lock(mtx);

    writeFds[fd] = true;
}


void recordSelectFd(int size, const fd_set *fdset)
{
    lock_guard<mutex> lock(mtx);
    if (size >= FD_SETSIZE)
    {
        stgcore::CommUtils::TraceLog::error(__FUNCTION__) << __LINE__ << " size: " << size << " exceeds FD_SETSIZE: " << FD_SETSIZE << endl;
    }
    for (int i = 0; i < size; ++i)
    {
        if (FD_ISSET(i, fdset))
        {
            selectFds()[pthread_self()][i] = true;
            writeFds[i] = false;
        }
        else
            selectFds()[pthread_self()][i] = false;
    }
}


static void checkIsFdLocked(int fd)
{
    lock_guard<mutex> lock(mtx);

    // If there is no select waiting on the socket, then there is no need to
    // lock it. Ignore the current thread because we can't have a race
    // condition with ourselves.

    bool selected = false;
    for (auto it = selectFds().begin(); it != selectFds().end(); ++it)
    {
        if (it->first != pthread_self())
            selected |= it->second[fd];
    }

    if (selected == false)
        return;

    // If the socket hasn't been written to, then there is no need to lock it.

    if (writeFds[fd] == false)
        return;

    // If the socket is locked (counts > 0), and it was locked by the current
    // thread, then everything is ok.

    if ((counts[fd] > 0) &&
        (pthread_equal(threadIds[fd], pthread_self())))
        return;

    // If we get here then we are doing a read on a socket that select
    // is waiting on but we haven't locked it. This is the race condition
    // because we don't know which one (the select or the read) will get
    // the data.

    fprintf(stderr, "Socket race condition detected, please report this issue to XCERRA\n");
    TraceLog::error("sockets") << "Socket read is not locked" << endl;

    const int bufferSize = 200;
    static void *backtraceBuffer[bufferSize];

    int size = backtrace(backtraceBuffer, bufferSize);
    char **buffer = backtrace_symbols(backtraceBuffer, size);

    for (int i = 0; i < size; ++i)
        TraceLog::error("sockets") << buffer[i] << endl;

    free(buffer);
}

