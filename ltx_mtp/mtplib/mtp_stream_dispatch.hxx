//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// mtp_stream_dispatch.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef MTP_STREAM_DISPATCH_HXX
#define MTP_STREAM_DISPATCH_HXX

#include <mtplib/mtp_command_dispatch.hxx>

typedef int (*mtp_stream_callback) (int);

class StreamDispatch
  : public CommandDispatch
{
  public:
    StreamDispatch(LTXService service, int sid, mtp_stream_callback scb);
    virtual ~StreamDispatch() {}
    virtual DispatchStat Dispatch(IPC_MSG&,
                             int,
                             int& return_status,
                             fd_set&,
                             int&,
                             STS& sts) const;
    // Downcasting function
    virtual StreamDispatch* IsStreamDispatch() const { return (StreamDispatch*)this; }
    virtual int IsServer() const { return 0; }
  private:
    mtp_stream_callback Callback;

    // Make sure nobody calls these.
    StreamDispatch();
    StreamDispatch(const StreamDispatch&);
    const StreamDispatch& operator=(const StreamDispatch&);
};

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

