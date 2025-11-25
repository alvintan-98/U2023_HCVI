//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// mtp_dsp_msg_dispatch.cxx  --  
// 
//////////////////////////////////////////////////////////////////////

#include <mtplib/mtp_client.hxx>
#include <include/status_msg.h>

DspMsgDispatch::
DspMsgDispatch(LTXService service, SOCK_IPC* socket, mtp_callback cb)
  : CommandDispatch(),
    Socket(socket),
    Callback(cb)
{
    Register(service,Socket->sid());
}

DspMsgDispatch::
~DspMsgDispatch()
{
    if (!is_ext_socket()) //only delete it if not ext socket
        delete Socket;
}

DispatchStat DspMsgDispatch::
Dispatch(IPC_MSG& msg,
         int pop_cmd,
         int& return_status,
         fd_set& tempSet,
         int&,
         STS& sts) const
{
    DSP_HDR hdr;
    DispatchStat rval = LOOP_CONT;
    sts.clear();
    msg.read_msg (Socket, hdr, sts);
    if (sts.ok())
    {
        if (hdr.cmd == pop_cmd)
        {            
            rval = REPLY_RCVD;
            //note: here we need to check the status of the replied command (e.g. if the
            //server does not understand the command, it will reply the command with a bad
            //status and followed with no data)
            if (hdr.status != STS_OK)
            {
                sts.error(hdr.status, dsp_status_msg(hdr.status));
            }
        }
        else if (Callback != NULL)
            return_status = Callback(msg);
        else
        {
            return_status = 1;
        }
    }
    else
        // couldn't read the header so it must must be a disconnect
    {
        FD_CLR(GetSid(),&tempSet);
        rval = DELETE_DISP; //indicate to delete the dispatch handler
        //ideally we should adjust the max number of fds here, wed don't do that for simplicity
    }
    return rval;
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//

