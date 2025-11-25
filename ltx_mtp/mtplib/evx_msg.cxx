//////////////////////////////////////////////////////////////////////
//             Copyright 1997, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// evx_msg.cxx  --  
// 
//   Revision History:
//   ~~~~~~~~~~~~~~~~~
//   99-12-15  jhj     LTXun07690: Changed close_write() to handle waiting for
//                     multiple services.
//
//////////////////////////////////////////////////////////////////////

#include <mtplib/evx_msg.hxx>
#include <mtplib/mtp_server.hxx>


VOID EVX_MSG::
close_write (SOCK_IPC* service, WORD pop_cmd, STS &sts)
{
    IPC_MSG::close_write(sts);
    if (sts.ok())
    {
        MTP_Server_ServerLoop *top_loop = MTP_Server_ServerLoop::Get_MTP_Server();
        if (top_loop)
        {
            SOCK_IPC *old_master = top_loop->GetMasterSock();
            top_loop->SetMasterSock(service);
            //top server loop already exist, check if this sid is in it's service
            int inset = 1; //default assume it's serviced
            fd_set old_fdset = top_loop->GetFdSet();
            if (!FD_ISSET(service->sid(), &old_fdset))
            {
                inset = 0; //set this for delete later
                top_loop->Add_Fd(service->sid()); //not serviced, add it
            }
            top_loop->Start_ServerLoop(*this, sts, pop_cmd);
            //got the pop_cmd, server loop stops, if originally not in the loop, delete it
            if (!inset)
            {
                top_loop->Delete_Fd(service->sid());
            }
            top_loop->SetMasterSock(old_master);
        }
        else
        {
            //local object
            MTP_Server_ServerLoop server_loop(service->sid());
            server_loop.SetMasterSock(service);
            server_loop.Start_ServerLoop(*this, sts, pop_cmd);
            //this local object will destruct after this so we don't care about this socket
        }
    }
}


VOID EVX_MSG::
close_write (WORD pop_cmd, STS &sts)
{
    SOCK_IPC *service = (SOCK_IPC *)this->wrt_ipc();
    //assert (service != NULL); //this has to be true
    //call the overloaded function directly
    close_write(service, pop_cmd, sts);
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//

