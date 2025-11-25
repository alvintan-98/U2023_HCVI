////////////////////////////////////////////////////////////////////////////////
// Copyright 1997, LTX Corporation, Westwood, MA
//
// Author:Mike Carney
// mtp_server.hxx--
//
// Description:
//
// The intent of the MTP_Server class is to encapsulate all of the code required
// to set up a socket server in MTP.This class makes heavy use of the sock_ipc
// class(described in /vobs/ltx_libs/include/sock_ipc.hxx).Also used is
// the LTXService(described in /vobs/ltx_libs/include/ltx_services.h).
//
// The consumer of this class is able to register a function for a service that
// will be called whenever there is activity on the socket for that service(the
// same callback can be registered for more than one service)
//
// Issues:
//
// - Need to keep a list of client_sockets for each service so that more than
//   one connection can be handled for each service 
// - Need to deal with a client closing the connection and reconnecting
// - How and where should this class be published ?
// - Why does select return a - 1 sometimes with this usage ?
// - Coding standard ?
// - Enhancements ?
//
//   Revision History:
//   ~~~~~~~~~~~~~~~~~
//   00-03-09  jhj     LTXun09436: Added ability to delete a callback.
//   00-01-27  jhj     LTXun07690: Added ability to disconnect a socket.
//   99-12-15  jhj     LTXun07690: Changed MTP_Server_ServerLoop() to handle
//                     waiting for multiple services.
//
//////////////////////////////////////////////////////////////////////////////////////////

#ifndef MTP_SERVER_HXX
#define MTP_SERVER_HXX

#include <stdlib.h>
#include "include/ipc_msg.hxx"
#include "mtplib/mtp_dsp_msg_dispatch.hxx"
#include "mtplib/mtp_sock_ipc_dispatch.hxx"


class IPC_MSG;

typedef int (*mtp_loop_condition) (int);

void MTP_Server_RegisterCallback (LTXService, mtp_callback);
// register a function to be called to deal with a particular
// LTXService.This should be called foreach service before the ServerLoop is
// entered for the first time.

void MTP_Server_RegisterSocket(LTXService service,
                               SOCK_IPC* the_socket,
                               mtp_callback callback,
                               boolean is_server,
			       boolean ext_socket = FALSE);

// This call is used by the mtp_client class to be able to register sockets that 
// the Ev_exec uses to communicate with led and tcif so that they can be shut
// down properly if the related server goes down and comes back up.
// Also used internally when a client of Ev_exec attaches to Ev_exec.
// returns TRUE with a successful registration, and FALSE otherwise.


void MTP_Server_DeleteSocket (SOCK_IPC *the_socket);

// This call is used to remove sockets from the select loop. It clears
// the fd from the fdSets.

//overloaded function, return the created SOCK_IPC
SOCK_IPC* MTP_Server_RegisterCallback (LTXService, mtp_sock_ipc_callback);
// register a function to be called to deal with a particular
// LTXService.This should be called foreach service before the ServerLoop is
// entered for the first time. The difference between the _RegisterCallback version
// is that this one takes a mtp_sock_ipc_callback


//overloaded function
void MTP_Server_RegisterSocket(LTXService service,
                               SOCK_IPC* the_socket,
                               mtp_sock_ipc_callback callback,
                               boolean is_server);

//maximum number of threads allowed in a process to have a MTP_Server_ServerLoop object
//one per-thread (20 is more than enough for our current thread model)
const int MAX_NUM_SERVERS = 20;

//changes:
// 1. MTP_Server_ServerLoop becomes a class, it's destructor becomes very useful in MT applications (e.g. EvTC)
// 2. make loop condition and timeout as arguments to the function, so it's usable
//    in MT applications. The default loop_condition arg is passed NULL, which means the
//    "default_loop_condition" will be used. The default timeout is NULL, which means wait forever

class MTP_Server_ServerLoop
{
  public:
    // This is the basic engine of the class. This is the top level call and the
    // intent is that the server loop will never return to the caller.

    //this one serves everything - suitable for non-MT apps
    MTP_Server_ServerLoop (mtp_loop_condition loop_condition = NULL,
                           struct timeval *timeout = NULL);

    //serves a given fd, used in local loop
    MTP_Server_ServerLoop(int fd,
                          mtp_loop_condition loop_condition = NULL,
                          struct timeval *timeout = NULL);


    MTP_Server_ServerLoop(LTXServiceMask services,
                          mtp_loop_condition loop_condition = NULL,
                          struct timeval *timeout = NULL);


    //find the MTP_Server for this thread
    static MTP_Server_ServerLoop *Get_MTP_Server();
    
    //use this one does the actual job
    //make the IPC_MSG& here so it's not a member of this class and will not be destructed in the destructor
    void Start_ServerLoop(IPC_MSG& msg, STS& sts, WORD pop_cmd = 0);
    void Start_ServerLoop(WORD source, STS& sts, WORD pop_cmd = 0)
        { IPC_MSG msg1(source); Start_ServerLoop(msg1, sts, pop_cmd); }
    //these two calls do not provide IPC_MSG and STS, use dummy ones internally (anonymous objects), no pop_cmd
    void Start_ServerLoop()
        { IPC_MSG msg1; STS sts1(STS_MSG); Start_ServerLoop (msg1, sts1); }
    void Start_ServerLoop(WORD source)
        { IPC_MSG msg1(source); STS sts1(STS_MSG); Start_ServerLoop (msg1, sts1); }            
    
    //destructor, release services
    ~MTP_Server_ServerLoop();

    //this is a handy function use to take out certain service or fd (or fdset) out from a server loop, this
    //needs to be done before going into server loop (i.e. before calling Start_ServerLoop), the reason we have
    //this is that there may be server loop that will serve all services except a particular service where another
    //server loop is serving
    void Add_Fd(int fd) { FD_SET(fd, &m_fdset); m_nfds = (fd >= m_nfds) ? (fd + 1) : m_nfds; }
    void Delete_Fd (int fd);

    /**
     * Inspect the fd_set and attempt to find and delete a badfd
     */
    void FixFdSet() ; 

    //loop condition
    mtp_loop_condition Get_Loop_Condition() const { return loop_condition; }
    //give default new condition as 'o', i.e. use the system default defined MTP_Server loop condition
    void Set_Loop_Condition(mtp_loop_condition new_condition = 0) { loop_condition = new_condition; }

    void Set_Exception_Callback(void (*new_exceptionCallback)(std::exception *)) { m_onExceptionCallback = new_exceptionCallback; }

    //timeout
    struct timeval * Get_Timeout() const { return timeout; }
    void Set_Timeout(struct timeval *tout);

    //handle fdset
    fd_set GetFdSet() const { return m_fdset; }
    int GetNumFdS() const { return m_nfds; }

    SOCK_IPC* GetMasterSock() const { return master_sock; }
    void SetMasterSock(SOCK_IPC *sock) { master_sock = sock; }
    
  private:

    pthread_t tid;  //the thread this server is created in
    fd_set m_fdset; //what fds I'm serving
    int    m_nfds;  //how many fds
    mtp_loop_condition loop_condition;
    struct timeval *timeout;
    void (*m_onExceptionCallback)(std::exception *exception);

    SOCK_IPC *master_sock; //the 'master' socket the current loop serves
    
    //a static array record all the MTP_Server_ServerLoop in all threads in a process
    //there should be only one server per thread (or per process if it's not multi-thread)
    //add a server to the array
    static void Add_MTP_Server(MTP_Server_ServerLoop *server);
    //delete a server from the array
    static void Delete_MTP_Server(MTP_Server_ServerLoop *server);
};


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif
