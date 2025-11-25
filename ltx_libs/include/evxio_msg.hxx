//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Ming Hu
// evxio_msg.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef EVXIO_MSG_HXX
#define EVXIO_MSG_HXX

#include "include/ltx_std.h"
#include "include/sts.hxx"
#include "include/ipc_msg.hxx"

class EVXIO_MSG
  : public IPC_MSG
{
    // NIC processes are different from others in that when they prepare the
    //  data, they do not exactly to whom (socks) the data will be sent. This is
    //  the reason we have following buffer.
    // Note: one DSP_MSG and only one.
    BYTE data_buf[MAX_MBUF];
    LCOUNT data_size;
    
public:
    EVXIO_MSG ( WORD src, STRM *debug_strm = NULL )
        : IPC_MSG(src,debug_strm)
        {
        init_data_buf();
        }
    
    EVXIO_MSG ( STRM *debug_strm = NULL )
        : IPC_MSG(debug_strm)
        {
        init_data_buf();
        }
    
    ~EVXIO_MSG() {}
    
    VOID read_msg_init (IPC *ipc, DSP_HDR &hdr, STS &sts);

    VOID send_msg (IPC *ipc, DSP_HDR &hdr, STS &sts);

    BOOL data_available (LCOUNT size);

    // Special functions
    VOID clear_seek (LCOUNT *seek);
    BYTE * seek_data (LCOUNT *nbytes, BOOL raw = FALSE);
    BYTE * check_data (LCOUNT len);
    
    VOID create_seek_data (WORD *len);
    VOID create_seek_data (VOID *buf, LCOUNT size);
    
private:
    VOID init_data_buf ();
};



//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

