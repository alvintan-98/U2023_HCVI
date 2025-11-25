/*
 *             Copyright 2002, LTX Corporation, Westwood, MA
 *
 * Author: Ming Hu
 *
 * tc_msg.hxx  --  This class handles all TC communications.
 *                 It provides TC specific functions on top of those of IPC_MSG.
 *                 It mainly replaces tc_dsplib.c and tc_io_mgmt.ph.
 *
 *   Revision History:
 *   ~~~~~~~~~~~~~~~~~
 *   2002-06-21 ming   Created.
 *                     
 */
#ifndef TC_MSG_HXX
#define TC_MSG_HXX


#include "include/tc_cmds.h"
#include "include/cmd_text.h"
#include "mtplib/evx_msg.hxx"


class TC_MSG
  : public EVX_MSG
{
    WORD    last_dsp_cmd_gotten;
    WORD    last_dsp_cmd_source;
    WORD    last_dsp_cmd_heads;

    
public:
    TC_MSG ( WORD src, STRM *debug_strm = NULL )
        : EVX_MSG(src,debug_strm)
        {
        last_dsp_cmd_gotten = CMD_DATA;
        last_dsp_cmd_source = 0;
        last_dsp_cmd_heads  = NO_HEAD;
        }
    TC_MSG ( STRM *debug_strm = NULL )
        : EVX_MSG(debug_strm)
        {
        last_dsp_cmd_gotten = CMD_DATA;
        last_dsp_cmd_source = 0;
        last_dsp_cmd_heads  = NO_HEAD;
        }
    
    ~TC_MSG() {}

    VOID write_cmd (WORD dest,
                    WORD cmd,
                    WORD head,
                    LWORD status = 0,
                    BOOL close = YES,
		    IPC *sock = NULL);
    
    VOID write_data_close (WORD dest,
                           WORD cmd,
                           WORD head,
                           VOID *data,
                           LWORD len,
                           LWORD status = 0,
			   IPC *sock = NULL);
    
    virtual VOID write_msg (IPC *ipc,
                            WORD dest,
                            WORD cmd,
                            WORD head,
                            LWORD status,
                            STS &sts);

    virtual VOID write_data (VOID *buf, LCOUNT size, STS &sts );
    virtual VOID close_write (STS& sts );
    virtual VOID close_write (WORD pop_cmd, STS &sts ) { EVX_MSG::close_write(pop_cmd, sts); }
    virtual VOID close_write(SOCK_IPC *sock, WORD pop_cmd, STS &sts ) { EVX_MSG::close_write(sock, pop_cmd, sts); }

    virtual BOOL read_data (VOID *buf, LCOUNT size, STS &sts , BOOL eof_is_err = NO);

    VOID reply_nodata_msg (LWORD status, DSP_HDR *msg = NULL, WORD cmd = 0, BOOL close = YES);
    VOID reply_nodata_cmd (WORD cmd, LWORD status = 0, BOOL close = YES);
    

    VOID bad_command (DSP_HDR *msg);

    VOID ck_update_last_dsp_cmd (DSP_HDR *msg);
    /*   VOID ck_clear_last_dsp_cmd (DSP_HDR *msg);
     */
    VOID send_rpl_to_last_dsp_cmd (LWORD sts);

private:
    /* 
     * BEGIN: FIX VIRTUAL METHOD HIDING
     * The following are to remove warnings from -Woverloaded-virtual
     */
    VOID write_cmd (IPC *ipc, WORD dest, WORD i_cmd, WORD i_head, LWORD status, STS &sts ) {} /* fix for -Woverloaded-virtual */
    VOID write_msg (IPC *ipc, DSP_HDR &hdr) {} /* fix for -Woverloaded-virtual */
    VOID write_msg (IPC *ipc, DSP_HDR &hdr, STS &sts) {} /* fix for -Woverloaded-virtual */
    VOID write_msg (IPC *ipc, WORD dest, WORD cmd, WORD head, LWORD status) {} /* fix for -Woverloaded-virtual */
    VOID write_data (VOID *buf, LCOUNT size) {} /* fix for -Woverloaded-virtual */
    BOOL read_data (VOID *buf, LCOUNT size) { return false; } /* fix for -Woverloaded-virtual */
    VOID close_write () {} /* fix for -Woverloaded-virtual */
    /* 
     * END: FIX VIRTUAL METHOD HIDING
     */
};

#endif
