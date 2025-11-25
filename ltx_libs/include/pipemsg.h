
/*  PIPEMSG.H  --   Used for communication between parent and child 
 *                  processes through unnamed pipes using DSP_MSG structures.
 * 
 *  Copyright 1996, LTX Corporation, Westwood, MA
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~
 *
 *  96-11-14   willr   Created 
 */

#ifndef PIPEMSG_H
#define PIPEMSG_H

#include <util/ltx_trans_path.h>
#include "include/dsp_msg.h"
#include "include/pipes.h"


int PipeSendMsg(int PipeId, DSP_MSG *dsp_msg);
int PipeGetMsg(int PipeId, DSP_MSG *dsp_msg);


#endif

