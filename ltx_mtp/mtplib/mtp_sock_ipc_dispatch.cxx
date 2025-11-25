//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// mtp_sock_ipc_dispatch.cxx  --  
// 
//////////////////////////////////////////////////////////////////////

#include <mtplib/mtp_sock_ipc_dispatch.hxx>
#include <include/sock_ipc.hxx>
#include <iostream>
#include <boost/thread/lock_guard.hpp>
#include <boost/thread/recursive_mutex.hpp>

SockIpcDispatch::
SockIpcDispatch(LTXService service, SOCK_IPC* socket, mtp_sock_ipc_callback cb)
  : CommandDispatch(),
    Socket(socket),
    Callback(cb)
{
    Register(service,Socket->sid());
}

SockIpcDispatch::
~SockIpcDispatch()
{
    if (!is_ext_socket()) //only delete it if not ext socket
        delete Socket;
}

//Note: currently SockIpcDispatch is only used for tm simulator ebus connection
//and message dispatch, there's no server loop terminate condition, it should loop
//forever
DispatchStat SockIpcDispatch::
Dispatch(IPC_MSG&,
         int,
         int&,
         fd_set& tempSet,
         int&,
         STS& sts) const
{
    //just call the registered callback
    //Note: return 0 on OK, 1 to terminate the dispatch
    BOOL ret = FALSE;
    if (Callback)
    {
        boost::lock_guard<boost::recursive_mutex> lock(DispatchMutex());
        ret = Callback(Socket);
    }
    if (ret == FALSE)
    {
        //remove the socket
        FD_CLR(GetSid(),&tempSet);
        return DELETE_DISP;
    }
    return LOOP_CONT; //loop forever        
}

boost::recursive_mutex & SockIpcDispatch::DispatchMutex()
{
    static boost::recursive_mutex * instance = new boost::recursive_mutex;
    return *instance;
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//

