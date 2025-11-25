//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// mtp_dsp_server_dispatch.cxx  --  
// 
//////////////////////////////////////////////////////////////////////

#include <mtplib/mtp_dsp_server_dispatch.hxx>
#include "include/sock_ipc.hxx"

DispatchStat DspMsgServer::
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
    //here this client dispatch is created in the same thread as the server,
    //add it into the server loop select call
    DspMsgDispatch *dispatch = new DspMsgDispatch(GetService(),
                             client_socket,
                             Callback);
    FD_SET(new_socket, &tempSet);
    num_fds = LTX_MAX(new_socket+1, num_fds);
    //note: we don't need to use lock here, since only this thread can
    //see this newly created dispatch object
    if (GetSidOwner()) //if the server has owner thread, the dispatch will belong to the same thread
    {
        dispatch->SetSidOwner (pthread_self());
        dispatch->IncreaseLockCount();
    }
    return LOOP_CONT;
}

DspMsgServer::
DspMsgServer(LTXService service, SOCK_IPC* socket,  mtp_callback cb)
  : CommandDispatch(),
    Socket(socket),
    Callback(cb)
{
    //server, try lock service, if fail, fatal programming error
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
            //hold the lock - has to unlock it to allow fork
            CommandDispatch::UnLockService(service);
        }
    }
    else
    {
        fprintf(stderr, "Fatal programming error: the service is started by another thread: %ld\n"
                "The same service can not be created more than 1 time, it has to be deleted first\n"
                "before recreate!\n", CommandDispatch::GetServiceOwner(service));
        Error = TRUE; //set error
    }
    
}

DspMsgServer::
~DspMsgServer()
{
    //if has valid service, then it is the owner
    if (GetService() != NO_LTX_SERVICE)
    {
        if (CommandDispatch::TryLockService(GetService()))
        {
            // we allow a thread that is not the owner to delete a server, pretect the call with sts
            STS sts;
            Socket->unpublish_service((char*)MTP_GetTesterName(), GetService(), sts);
            if (!is_ext_socket()) //only delete the socket if not ext socket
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

