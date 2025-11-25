//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// mtp_dsp_server_dispatch.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef MTP_DSP_SERVER_DISPATCH_HXX
#define MTP_DSP_SERVER_DISPATCH_HXX

#include <mtplib/mtp_dsp_msg_dispatch.hxx>

class DspMsgServer
  : public CommandDispatch
{
  public:
    DspMsgServer(LTXService service, SOCK_IPC* socket,  mtp_callback cb);
    virtual ~DspMsgServer();
    virtual DispatchStat Dispatch(IPC_MSG&,
                             int,
                             int&,
                             fd_set&,
                             int&,
                             STS& sts) const;
    virtual DspMsgServer* IsDspMsgServer() const { return (DspMsgServer*)this; }
    virtual int IsServer() const { return 1; }
  private:
    SOCK_IPC* Socket;
    mtp_callback Callback;

    // Make sure nobody calls these.
    DspMsgServer();
    DspMsgServer(const DspMsgServer&);
    const DspMsgServer& operator=(const DspMsgServer&);
};



//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

