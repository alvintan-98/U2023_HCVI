/*
 *  This source file is the property of LTX Corporation.
 *             Copyright 1986, LTX Corporation
 */

/*
 * dsp_io_drvr.c -- contains the source for the routines which handle 
 *                all I/O communication with the dsp process.
 *
 *  Revision History: 
 *
 *  07-22-02    ming    ALIGNMENT: changed to use tc_msg.
 *  04-09-02    phud    Added CAST_OK to IO_BUF_HDR pointer conversions.
 *  04-08-02    phud    Added CAST_OK to IO_R_OPEN_T pointer cast.
 *  03-18-02    phud    Fixed DSP_MSG initialization.
 *  04-29-96    bkd     Fixed get_next_buf() to set hdr->data_siz to 0
 *                          if no data is read into dsp_buf.  This
 *                          causes the dsp_buf->status to be copied into status
 *                          param and the error condition to be passed upwards
 *                          to the caller.  (SPR 7863)
 *  10-09-90    JHP     Added support for mailboxes with separate input and 
 *                      output buffers
 */

#include <string.h>

#include "include/tc_main.ph"



extern MT_SOCK_IPC* nicif_sock_ptr;

#define NO_OBJECT 0

static DSP_HDR dspbuffer;
static DSP_HDR *dsp_buf   = {&dspbuffer}; 

