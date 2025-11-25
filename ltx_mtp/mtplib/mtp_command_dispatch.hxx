//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// mtp_command_dispatch.hxx  --  
//
// This file is part of a common library (two versions of the same
// library - one for cadence, one for envision). Since it is used by
// EvTC, we need to make it thread safe and at the same time it can
// be linked by other non-MT applications. To make it completely thread
// safe, we need to make sure no two threads will listen on the same
// fd (socket) at the same time, which requires a lock (mutex) on each
// fd. However, doing so adds extra overhead to this library, which is
// a runtime penalty. Make it thread safe here is basically to enture
// we have the right design and right implementation. Once we have this
// delivered (to SQA and customer release), that means our design and
// implementation is correct, we can disable this protection.
//
// - yux 10/29/2002
//////////////////////////////////////////////////////////////////////
#ifndef MTP_COMMAND_DISPATCH_HXX
#define MTP_COMMAND_DISPATCH_HXX

#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <pthread.h>

#include "include/ltx_services.h"

const char* MTP_GetTesterName();

class DspMsgDispatch;
class DspMsgServer;
class StreamDispatch;
class SockIpcDispatch;
class SockIpcServer;

class IPC_MSG;

//define an enum to be used as command dispatch return status
enum DispatchStat
{
    REPLY_RCVD = 0, //received the expected reply (need to check if break loop)
    LOOP_CONT,      //nothing special, continue loop
    DELETE_DISP     //delete the current dispatch handler
};


class CommandDispatch
{
  public:
    CommandDispatch();
    virtual ~CommandDispatch();
    //changed the default backlog to be 50, big enough to accept lots of connections
    void Register(LTXService service, int sid, int backlog=50);
    virtual DispatchStat Dispatch(IPC_MSG& msg,
                             int pop_cmd,
                             int& return_status,
                             fd_set& tempSet,
                             int& num_fds,
                             STS& sts) const = 0;
    LTXService GetService() const { return Service; }
    int GetSid() const {return Sid; }
    virtual int IsServer() const = 0; //must be implemented by the derived classes
    static CommandDispatch* GetHandler(int sid) { return Handler[sid]; }
    static void SetHandler(int sid, CommandDispatch *handler) { Handler[sid] = handler; }
    static const fd_set& GetFDSet(LTXService service) { return fdSet[service]; }
    static int GetMaxFD(LTXService service) { return maxfd[service]; }
    static int InitFDSet(LTXServiceMask services, fd_set& tempSet);

    //call this function to lock the services, if it fail, that means some other thread
    //is using the service, and this is a fatal error - aborting process. It won't do
    //anything in non-MT applications
    static boolean TryLockService(LTXService service) { return (pthread_mutex_trylock(&ServiceLocks[service]) == 0); }
    static boolean UnLockService(LTXService service) { return (pthread_mutex_unlock(&ServiceLocks[service]) == 0); }
    static pthread_t GetServiceOwner(LTXService service) { return Threads[service]; }
    static void SetServiceOwner(LTXService service, pthread_t tid) { Threads[service] = tid; }
    
    boolean TryLockSid() { return pthread_mutex_trylock(&SidLock) == 0; }  //try lock file
    boolean UnLockSid() { return pthread_mutex_unlock(&SidLock) == 0; } //release the file lock

    //return the current lock count: 0 or 1
    int GetLockCount() const { return LockCount; }
    //if current lock count is 0, increase to 1 and return 1(yes), otherwise remains 1 and return 0(no)
    int IncreaseLockCount() { return (LockCount == 0) ? ++LockCount : 0; }
    //decrease lock count, only ok if current lock count is 1
    int DecreaseLockCount() { return --LockCount; }

    void SetSidOwner(pthread_t tid) { Thread = tid; }
    pthread_t GetSidOwner() const { return Thread; }

    //tell if it's a ext socket
    boolean is_ext_socket() const { return ext_socket; }
    void set_ext_socket(boolean ext) { ext_socket = ext; }

    boolean OK() { return (Error == FALSE); }
    
    //deal with MTP_Server_ServerLoop, if we really want this, we should
    //have an array of server loop indexed by the LockCount information
    //but that is too much
    //MTP_Server_ServerLoop * GetMtpServerLoop() const { return ServerLoop; }
    //void SetMtpServerLoop (const MTP_Server_ServerLoop *loop) { ServerLoop = loop; }
    
    // Safe Downcasting virtual functions.
    virtual DspMsgDispatch* IsDspMsgDispatch() const { return NULL; }
    virtual DspMsgServer* IsDspMsgServer() const { return NULL; }
    virtual StreamDispatch* IsStreamDispatch() const { return NULL; }
    virtual SockIpcDispatch* IsSockIpcDispatch() const { return NULL; }
    virtual SockIpcServer* IsSockIpcServer() const { return NULL; }


  protected:
    int Sid;
    LTXService Service;
    int Backlog;
    boolean ext_socket; //this flags if the handler is created outside of mtp_server
    //MTP_Server_ServerLoop *ServerLoop; //which server loop I'm in now
    //lock used to protect this file fd (for any fd)
    pthread_mutex_t SidLock;
    pthread_t Thread; //which thread is using this fd
    int LockCount; //this is to allow recursive lock
    boolean Error; //indicate if this command dispatch is created successfully

  private:
    static CommandDispatch* Handler[FD_SETSIZE];
    static fd_set fdSet[NUM_LTX_SERVICES];
    static int maxfd[NUM_LTX_SERVICES];
    //lock per service for pretection (lock on server), only one server for a service can be created
    static pthread_mutex_t ServiceLocks[NUM_LTX_SERVICES]; 
    static pthread_t Threads[NUM_LTX_SERVICES]; //which thread created the service

    //this lock is different, it is used to protect the update of maxfd, it's necessary
    static pthread_mutex_t fdSetLocks[NUM_LTX_SERVICES];
    
    // Make sure nobody calls these
    CommandDispatch(const CommandDispatch&);
    const CommandDispatch& operator=(const CommandDispatch&);
};


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

