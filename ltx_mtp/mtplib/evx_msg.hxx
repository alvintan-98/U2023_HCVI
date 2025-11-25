//////////////////////////////////////////////////////////////////////
//             Copyright 1997, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// evx_msg.hxx  --  
// 
//   Revision History:
//   ~~~~~~~~~~~~~~~~~
//   99-12-15   jhj     LTXun07690: Changed close_write() to handle waiting for
//                      multiple services.
//   2003-12-18 yux     Revised and simplified this class to be used in the new process model
//                      where the system is better integrated and multi-thread oriented
//                      Fixed problem with MT socket services crossover, removed unnecessary
//                      functions (should be the same as in IPC_MSG)
//
//  Note: the purpose of this new EVX_MSG class (instead of using IPC_MSG) is that in it's close_write
//        function, it goes into a server loop waiting for any possible message before the reply and
//        handle it, it will return after get the reply. - yufeng
//
//////////////////////////////////////////////////////////////////////
#ifndef EVX_MSG_HXX
#define EVX_MSG_HXX

#include <include/sock_ipc.hxx>

class EVX_MSG
  : public IPC_MSG
{
  public:
     EVX_MSG ( WORD src, STRM *debug_strm = NULL )
      : IPC_MSG(src,debug_strm) {}
     EVX_MSG ( STRM *debug_strm = NULL )
      : IPC_MSG(debug_strm) {}

    ~EVX_MSG() {}

    //this function specifies an explicit socket to wait for reply
    virtual VOID close_write (SOCK_IPC* service, WORD pop_cmd, STS &sts);
    //this one is the same as the above one but no need for explicit 'sock_ipc'
    //it will use whatever socket it used for send message to wait for reply.
    virtual VOID close_write (WORD pop_cmd, STS &sts);

    virtual VOID close_write (STS &sts) { IPC_MSG::close_write(sts); }

    virtual VOID close_write () { IPC_MSG::close_write(); }
};


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

