//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// mtp_sock_ipc_dispatch.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#pragma once

#include "mtplib/mtp_command_dispatch.hxx"
#include <boost/thread/recursive_mutex.hpp>

class SOCK_IPC;

typedef BOOL (*mtp_sock_ipc_callback) (SOCK_IPC *);

class SockIpcDispatch
  : public CommandDispatch
{
  public:
    SockIpcDispatch(LTXService service, SOCK_IPC* socket, mtp_sock_ipc_callback cb);
    virtual ~SockIpcDispatch();
    virtual DispatchStat Dispatch(IPC_MSG& msg,
                             int pop_cmd,
                             int& return_status,
                             fd_set&,
                             int& num_fds,
                             STS& sts) const;
    // Downcasting function
    virtual SockIpcDispatch* IsSockIpcDispatch() const { return (SockIpcDispatch*)this; }
    virtual int IsServer() const { return 0; }
    // This mutex locks Dispatch so that it does not interfere with
    // other currently executing threads, such as UIPC
    // Note that this enforces Dispatches are serial
    // Uses boost instead of std because g++44 does not implement unique_lock
    static boost::recursive_mutex & DispatchMutex();
  private:
    SOCK_IPC* Socket;
    mtp_sock_ipc_callback Callback;

    // Make sure nobody calls these
    SockIpcDispatch();
    SockIpcDispatch(const SockIpcDispatch&);
    const SockIpcDispatch& operator=(const SockIpcDispatch&);
};

//
// Local Variables:
// c-file-style: "envision"
// End:
//
