// gui_server.hxx 
// Provides support for gui servers

// Revision History:
//
// 97-08-22  bobg     Initial coding.


#ifndef _GUI_SERVER_HXX
#define _GUI_SERVER_HXX

/*
#ifdef CLASSDOC

NAME
    GuiServer

BASE CLASSES
    None

SYNOPSIS
    See class definition

PUBLIC DATA TYPES
    GuiServer
    GuiServerCmdFn 

DESCRIPTION

    A GuiServer handles socket inputs from any number of clients who can 
dynamically connect and disconnect.  

    Currently, a GuiServer requires an XServer to be around (whether a
display is attached or not).  However, the code was written so a GuiServer
can move smoothly from XServer to no XServer.  The GuiServer's first 
customer, led, was written assuming an XServer would be around
(except for batch mode).  Some of led's code needs to be rewritten so
it can run without an XServer. 

WARNING:  Because led cannot function without an XServer, the GuiServer 
          code has only been tested with an XServer present.


    To use a GuiServer, the application must:

1) Create a GuiServer. 
   EXAMPLE (editor_if.cxx):

    ledServer = new GuiServer(led_server_cmd, printm, using_xserver, appContext);

2) Create a server socket.  
   EXAMPLE (led_server.cxx):

    BOOL success = ledServer->create_server_socket(tester_name, eCadence_h1);
    if (success)
        printm("Led server socket: Created successfully\n");
    else
        printm("Led server socket: Could not create\n");

3) Destroy the server socket.
   EXAMPLE (led_server.cxx):

    ledServer->destroy_server_socket();

4) Enter server's serverLoop.  
   NOTE: If the server socket has not been created, the server loop has the
         same functionality as XtAppMainLoop().
   EXAMPLE (editor_if.cxx):

    ledServer->serverLoop();


5) Supply a GuiServerCmdFn (GUI server command function) that is called from 
   within the serverLoop to execute commands for a client.  Note that this 
   function is the first argument in the call above.
   EXAMPLE (led_server.cxx):

    void led_server_cmd(SOCK_IPC *client_sock, DSP_HDR &hdr, IPC_MSG &msg)
    {
    ...  (see "led_server.cxx" for details) 
    }


IMPLEMENTATION

    Will be written later.

 
#endif // CLASSDOC
*/

#include <sys/types.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <X11/Intrinsic.h>

#include "include/ltx_std.hxx"
#include "include/sock_ipc.hxx"

#define  MAX_TESTER_NAME_SIZE  256  // See "editor_if.cxx" in get_args() for code handling "-tester" 

typedef void (*GuiServerCmdFn)(SOCK_IPC *sock, DSP_HDR &hdr, IPC_MSG &msg);


class GuiServer 
{
public:
    GuiServer(GuiServerCmdFn cfn, PrintFn pfn, 
                          BOOL use_gui, XtAppContext app);
    ~GuiServer();

    BOOL create_server_socket(TEXT *tname, LTXService serv);
    void destroy_server_socket();

    void serverLoop();

private:
    // Variables used by non-Gui and Gui part of server
    SOCK_IPC       *client[FD_SETSIZE];
    GuiServerCmdFn cmd_fn;
    PrintFn        print_fn;
    INT            server_sid;
    SOCK_IPC       *server_sock;
    BOOL           using_gui;
    LTXService     service;
    TEXT           tester_name[MAX_TESTER_NAME_SIZE];

    // Variables used only by Gui part of server
    XtAppContext   app_context;

    // Variables used only by non-Gui part of server
    INT            fd_last_read;
    INT            maxfd;
    fd_set         select_fds;

    // Private functions 
    void reset();
    void guiLoop();
    void nonGuiLoop();
    void startXtProcessing();
    void finishXtProcessing();

    // Private functions that add and remove sockets
    void addClient(SOCK_IPC *client_sock);
    void removeClient(SOCK_IPC *client_sock);
    void addCallbackToXt(SOCK_IPC *sock, XtInputCallbackProc acceptCallback);
    void removeCallbackFromXt(SOCK_IPC *sock);

    // Xt callbacks
    STATIC_MEMBER void acceptCallback(XtPointer server, int *, XtInputId *);
    STATIC_MEMBER void readCallback(XtPointer server, int *, XtInputId *);

    // These are private to prevent copying and assigment of GuiServers
    GuiServer(const GuiServer&);
    GuiServer& operator=(const GuiServer&);
};

#endif // _GUI_SERVER_HXX
