//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// mtp_dsp_server_dispatch.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef MTP_SOCK_IPC_SERVER_HXX
#define MTP_SOCK_IPC_SERVER_HXX

#include <mtplib/mtp_sock_ipc_dispatch.hxx>

class SockIpcServer
  : public CommandDispatch
{
  public:
    SockIpcServer(LTXService service, SOCK_IPC* socket,  mtp_sock_ipc_callback cb);
    virtual ~SockIpcServer();
    virtual DispatchStat Dispatch(IPC_MSG&,
                             int,
                             int&,
                             fd_set&,
                             int&,
                             STS& sts) const;
    virtual SockIpcServer* IsSockIpcServer() const { return (SockIpcServer*)this; }
    virtual int IsServer() const { return 1; }
  private:
    SOCK_IPC* Socket;
    mtp_sock_ipc_callback Callback;

    // Make sure nobody calls these.
    SockIpcServer();
    SockIpcServer(const SockIpcServer&);
    const SockIpcServer& operator=(const SockIpcServer&);
};



//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

