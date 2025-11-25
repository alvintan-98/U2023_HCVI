/*
 * Copyright 2002, LTX Corporation, Westwood, MA

 * Author: Ming Hu
 *
 * tc_msg.cxx  --  This class handles all TC communications.
 *                 It provides TC specific functions on top of those of IPC_MSG.
 *                 It mainly replaces tc_dsplib.c and tc_io_mgmt.ph.
 *
 
 *   Revision History:
 *   ~~~~~~~~~~~~~~~~~
 *   2002-06-21  ming  Created.

 */


#include "include/tc_msg.hxx"
#include "include/tc_sockets.ph"
#include "include/sim_comm.h"

extern BOOL using_sim;

/* Write command, if close, send out.
 */
VOID TC_MSG::
write_cmd (WORD dest, WORD cmd, WORD head, LWORD status, BOOL close, IPC *sock)
    {
    STS sts(STS_MSG);

    if (sock == NULL) 
	sock = ev_write_ipc_sock(dest, cmd, head);

    if (sock != NULL)
        {
        sts.clear();
        write_msg(sock,dest,cmd,head,status,sts);
        if (close)
            close_write(sts);
        }
    /*    fprintf (stderr, "write_cmd TC_MSG.\n");
     */
    }

/* Write command and data, and send out.
 */
VOID TC_MSG::
write_data_close (WORD dest, WORD cmd, WORD head, VOID *data, LWORD len, LWORD status, IPC *sock)
    {
    if (sock == NULL) 
	sock = ev_write_ipc_sock(dest, cmd, head);

    if (sock == NULL)
        return;
    
    if (data != NULL)
        {
        STS sts(STS_MSG);
        
        sts.clear();
        write_msg (sock,dest,cmd,head,status,sts);
        write_data (data, len, sts);
        close_write (sts);
        }
    else /* no data */
        write_cmd (dest,cmd,head, status);
    /*    fprintf (stderr, "write_data_close TC_MSG.\n");
     */
    }

/* Write function used by others inside of TC_MSG.
 */
VOID TC_MSG::
write_msg (IPC *ipc, WORD dest, WORD cmd, WORD head, LWORD status, STS &sts)
    {
    IPC_MSG::write_msg(ipc,dest,cmd,head,status,sts);
    /*    fprintf (stderr, "write_msg TC_MSG.\n");
     */
    /*    if (debug_dbus)
        {
        printf ("To TCIF: %s\n", dsp_hdr_text (wbuf));
        }
    */
    }


VOID TC_MSG::
write_data (VOID *buf, LCOUNT size, STS &sts)
    {
    if (size > 0)
        IPC_MSG::write_data (buf, size, sts);
    }



/* Function that actually sends out DSP_MSG.
 */
VOID TC_MSG::
close_write (STS &sts)
    {
    IPC_MSG::close_write(sts);
    if (!sts.ok())  
        {
        fprintf(stderr, "Error in send_msg(): %s\n", sts.msg());
        error_exit();
        }
    /*    fprintf (stderr, "close_write TC_MSG.\n");
     */
    }



/* Read data.
 * Do not die on zero length read.
 */
BOOL TC_MSG::
read_data (VOID *buf, LCOUNT size, STS &sts, BOOL)
    {
    return IPC_MSG::read_data (buf,size,sts);
    }






/* Bad command.
 */
VOID TC_MSG::
bad_command (DSP_HDR *com)
    {
    fprintf(stderr, "ERROR: TC received bad command: %s (source=%d, head=0x%x)\n", 
           dsp_cmd_text(com->cmd), com->source, com->head);
    
    if (!(com->cmd & NO_REPLY_NEEDED))
        write_data_close (com->source, com->cmd + 1, com->head, NULL,
                          0, STS_UNKNOWN_CMD);
    }




/*-h- VOID ck_clear_last_dsp_cmd (msg)
**    
**    DSP_MSG   *msg;
**    
**    This routine is used to check for the need to clear the last dsp
**    command received to help with cleanup handling.
*/

/* Not used.
VOID TC_MSG::
ck_clear_last_dsp_cmd(DSP_MSG *msg)
    {
    if (msg->cmd == (last_dsp_cmd_gotten + 1))
        {
        last_dsp_cmd_gotten = CMD_DATA;
        }
    }
*/

