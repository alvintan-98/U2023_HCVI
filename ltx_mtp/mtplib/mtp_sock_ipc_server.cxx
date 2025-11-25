//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// mtp_sock_ipc_server.cxx  --  
//
// Created by Yufeng Xiong based on mtp_dsp_server_dispatch.cxx, takes
// SOCK_IPC * in callback instead of IPC_MSG&
//////////////////////////////////////////////////////////////////////

#include <mtplib/mtp_sock_ipc_server.hxx>
#include "include/sock_ipc.hxx"

DispatchStat SockIpcServer::
Dispatch(IPC_MSG&,
         int,
         int&,
         fd_set& tempSet,
         int& num_fds,
         STS& /*sts*/) const
{
    //sts.clear();
    int new_socket = accept (GetSid(), 0, 0);
    SOCK_IPC *client_socket = new SOCK_IPC(new_socket);
    SockIpcDispatch *dispatch = new SockIpcDispatch(GetService(),
                             client_socket,
                             Callback);
    FD_SET(new_socket, &tempSet);
    num_fds = LTX_MAX(new_socket+1, num_fds);
    //newly created here, used in the same server loop, setup owner
    if (GetSidOwner()) //if the server has owner thread, the dispatch will belong to the same thread
    {
        dispatch->SetSidOwner (pthread_self());
        dispatch->IncreaseLockCount();
    }
    return LOOP_CONT;
}

SockIpcServer::
SockIpcServer(LTXService service, SOCK_IPC* socket,  mtp_sock_ipc_callback cb)
  : CommandDispatch(),
    Socket(socket),
    Callback(cb)
{
    //try lock service first
    if (CommandDispatch::TryLockService(service))
    {
        //check if it already has owner
        if (CommandDispatch::GetServiceOwner(service) &&
            CommandDispatch::GetServiceOwner(service) != pthread_self())
        {
            fprintf(stderr, "Fatal programming error: the service is already started by another thread: %ld\n"
                "The same service can not be created more than 1 time, it has to be deleted first\n"
                    "before recreate!\n", CommandDispatch::GetServiceOwner(service));
            CommandDispatch::UnLockService(service);
            Error = TRUE; //set error
        }

        else
        {
            if (!CommandDispatch::GetServiceOwner(service))
                CommandDispatch::SetServiceOwner(service, pthread_self());
            STS sts;
            Socket->make_connect_sock (service);
            Socket->publish_service ((char*)MTP_GetTesterName(),
                                     service, sts);
            Register(service, Socket->sid());
            //can not hold the lock here forever, in the case where this thread may start a
            //child process (lime TM simulators), if the parent still hold a lock, the fork
            //will cause a deadlock
            CommandDispatch::UnLockService(service);
        }
    }
    else
    {
        fprintf(stderr, "Fatal programming error: the service is starting by another thread: %ld\n"
                "The same service can not be created more than 1 time, it has to be deleted first\n"
                "before recreate!\n", CommandDispatch::GetServiceOwner(service));
        Error = TRUE; //set error
    }
    
}

SockIpcServer::
~SockIpcServer()
{
    //if has valid service, then it is the owner
    if (GetService() != NO_LTX_SERVICE)
    {
        if (CommandDispatch::TryLockService(GetService()))
        {
            // we allow a thread that is not the owner to delete a server, pretect the call with sts
            STS sts;
            Socket->unpublish_service((char*)MTP_GetTesterName(), GetService(), sts);
            if (!is_ext_socket()) //only delete it if not ext socket
                delete Socket;
            //release the lock on the service
            CommandDispatch::SetServiceOwner(GetService(), 0);
            CommandDispatch::UnLockService(GetService());
        }
        else
        {
            fprintf(stderr, "Fatal programming error: two thread are trying to delete the same service!\n");
        }
    }
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//

