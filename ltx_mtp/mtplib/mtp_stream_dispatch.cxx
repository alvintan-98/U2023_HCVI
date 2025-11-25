//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// mtp_stream_dispatch.cxx  --  
// 
//////////////////////////////////////////////////////////////////////

#include <mtplib/mtp_stream_dispatch.hxx>

StreamDispatch::
StreamDispatch(LTXService service, int sid, mtp_stream_callback scb)
  : CommandDispatch(),
    Callback(scb)
{
    Register(service,sid);
}

DispatchStat StreamDispatch::
Dispatch(IPC_MSG&,
         int,
         int& return_status,
         fd_set&,
         int&,
         STS& sts) const
{
    sts.clear();
    return_status = Callback(GetSid());
    return LOOP_CONT;
}


//
// Local Variables:
// c-file-style: "envision"
// End:
//

