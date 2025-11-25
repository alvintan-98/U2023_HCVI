#ifdef CLASS_DOC 
 
NAME 
    RCL -   Remote Command Line
 
SYNOPSIS 
    RCL_CALLBACKPROC
        typedef VOID (* RCL_CALLBACKPROC) (TEXT *command,
                                           BOOL response_expected,
                                           RCL_IDENT ident);
 
    RCL_SERVER  
        RCL_SERVER (TEXT * tool_name, XtAppContext appContext, 
                                VOID_FUNC_TEXT command_callback);
        VOID        send (VOID *data, INT len, STS &sts,
                          BOOL end = NO);

    RCL         
         RCL  (TEXT * tool_name, STS sts);
        VOID         send (TEXT * command, BOOL response_expected = NO,
                           STS sts);
        VOID        *receive (STS sts);

DATA TYPES 
    RCL_IDENT        -   opaque RCL identifier
    RCL_CALLBACKPROC -   function with a text parameter, a boolean indicating
                         whether the client expects a response, and a RCL_IDENT
                         returning void
    
DESCRIPTION 
    The Remote Command Line facility is implemented in a server/client fashion.
    The class RCL_SERVER creates a remote command line (a server) in a tool.
    The class RCL is used to access the servers and, thereby, to send remote
    commands.

    In order for RCL_SERVER to work properly, any tool instantiating a server
    must have previously issued an XtInitialize call.  This is due to the fact
    that the remote command line is simply a socket that is monitored by the
    X toolkit.  (The socket is registered with the toolkit via 'XtAddInput'.)
    The application must also be in an event loop such that events on the
    socket are dispatched.

    RCL now supports a primitive two-way communication. The client sends down
    a command to a server and indicates whether it is expecting a response or
    not. The server receives the command and the indication of whether a
    response is expected or not.
        
    The "send" method in the server is the mechanism used to respond to the
    client. As the server calls send, a buffer will be built on the client side
    until the "send" method is called with the "end" parameter set to YES. At
    this point, the client will receive the entire response that it has been
    buffering. In other words, the server can call "send" any number of times
    to form a complete response as long as at some point it tells it to "end".
        
    Please note that the mechanism is layed out to do two-way communication,
    but the policy is not. It is left up to the application implementation as
    to how to handle the "protocol". A simple example is seen in test_rcl.
    If the user enters a command that begins with a ?, then he is expecting
    a response from the server. Likewise, if the server recieves a command that
    is expecting a response, it send an "OK" reply back. This is the same with
    Xlib, they have given you the tools to do something but havent told you
    how to do it (ask Sun about OpenWindows and OSF about Motif!).

METHODS 
 
    RCL_SERVER::RCL_SERVER (TEXT * tool_name, XtAppContext appContext, 
                                        VOID_FUNC_TEXT command_callback)
 
        This constructor creates a remote command line server.  The 'tool_name' is
        the name by which clients will access this server.  The 'appContext' denotes
        the application context within which the server will be run.  The 'command_callback' 
        function is called whenever a line of text arrives at the server.

    VOID RCL_SERVER::send (VOID *data, INT len, STS &sts,
                           BOOL end = NO)
	
        Builds a reply to a RCL command. It replys to whatever socket is
        currently open. It can be called multiple times to buffer the data
        until such a time that end is set and the transmission is ended.

    RCL::RCL (TEXT * tool_name)

        This constructor permits access to the remote command line server named 
        by 'tool_name'.

    void RCL::send (TEXT * command, BOOL response_expected = NO,
                    STS &sts)
    
        This member function is used to send a command to an RCL server.  The
        particular server was mentioned at the time the RCL object was instantiated.

    VOID *RCL::receive (STS &sts)
    
        This member function is used to receive a response from a RCL server.
        The particular server was mentioned at the time the RCL object was
        instantiated. The server MUST know that it is reply, otherwise the
        client will simply hang waiting for the response. The buffer returned
		must be freed using the free() system call.

EXAMPLES

    /*  NIF, say, creates a server for other tools to talk to and then 
     *  communicates with TIF via its remote command line.
     */

    XtToolkitInitialize ();
    const XtAppContext appContext = XtCreateApplicationContext ();
      :

    VOID cmd_callback (TEXT * command) { printf (command); };
    RCL_SERVER ("NIF", appContext, cmd_callback);

    RCL tif_rcl ("TIF");
    tif_rcl.send ("connect -t sim -hd 1");
    

KEYWORDS
    RCL         - remote command line server 

REVISION HISTORY 
    95-11-13    sherryl SPR 7785/7786 - added destructor for RCL so that the 
                        sock_ipc will be deleted and the file descriptor closed.
    94-Oct-07   wendy   Added info so that tools can know their socket port.
    94-Apr-25   alski   Added support to send and receive responses to commands.
                        This requires code on both the client and server.
                        Removed the OLD_STYLE stuff. Named the VOID_FUNC_TEXT to
                        be a RCL_CALLBACKPROC.
    94-Apr-07   alski   Added STS objects to RCL.
    91-Oct-06	judd	Added application_context for R4 reasons.
    00-000-00	judd	Created.

#endif

#ifndef RCL_HXX
#define RCL_HXX

#include <X11/Intrinsic.h>
#include "include/context.hxx" 
#include "include/sock_ipc.hxx"

        
        
///////////////
// Datatypes //
///////////////
typedef VOID *RCL_IDENT;
typedef VOID (* RCL_CALLBACKPROC) (TEXT *command, BOOL response_expected,
                                   RCL_IDENT ident);



//////////////////////////////////
// RCL - The Client-Side Object //
//////////////////////////////////
class RCL {
public:
    CTOR  RCL(const char *tool_name, STS &sts);
    DTOR ~RCL  ();
    VOID  send (TEXT * command, BOOL response_expected,
                STS &sts);
    VOID *receive (STS &sts);
private:
    SOCK_IPC * sock_ipc;
};



/////////////////////////////////////////
// RCL_SERVER - The Server-Side Object //
/////////////////////////////////////////
class RCL_SERVER {
public:
    INT sock_id;
    TEXT* host;
    TEXT info[256];


    CTOR  RCL_SERVER(const char *tool_name, XtAppContext appContext, 
                      RCL_CALLBACKPROC command_callback);
    DTOR ~RCL_SERVER ();

private:
    CONTEXT * context;
    TEXT * registryName;
    SOCK_IPC sock_ipc;
};

#endif // RCL_HXX
