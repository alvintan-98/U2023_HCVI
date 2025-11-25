//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// mtp_dsp_msg_dispatch.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef MTP_DSP_MSG_DISPATCH_HXX
#define MTP_DSP_MSG_DISPATCH_HXX

#include "mtplib/mtp_command_dispatch.hxx"

class SOCK_IPC;

typedef int (*mtp_callback) (IPC_MSG &);

class DspMsgDispatch
  : public CommandDispatch
{
  public:
    DspMsgDispatch(LTXService service, SOCK_IPC* socket, mtp_callback cb);
    virtual ~DspMsgDispatch();
    virtual DispatchStat Dispatch(IPC_MSG& msg,
                             int pop_cmd,
                             int& return_status,
                             fd_set&,
                             int& num_fds,
                             STS& sts) const;
    // Downcasting function
    virtual DspMsgDispatch* IsDspMsgDispatch() const { return (DspMsgDispatch*)this; }
    virtual int IsServer() const { return 0; }
  private:
    SOCK_IPC* Socket;
    mtp_callback Callback;

    // Make sure nobody calls these
    DspMsgDispatch();
    DspMsgDispatch(const DspMsgDispatch&);
    const DspMsgDispatch& operator=(const DspMsgDispatch&);
};

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

