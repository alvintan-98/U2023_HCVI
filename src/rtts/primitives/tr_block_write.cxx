/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: tr_block_write.cxx

    Created:  Mark Deome,  Date 4-3-90

    Purpose: RTTS routine for block_write RTLS. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	8-1-91	.MED.	Converted from trBlockW.c
	4-6-94   vas    Added tr_block_write_tpa()
      12-17-96   vas    Revised for Delta NT (SPR LTXtr08407).

   ***************************************************************************** */
#include "tester_config.h"
#include "rtts_stubs.h"


/* ***************************************************************************** */
/* Delta-Series - Micromaster RTTS */
/* ***************************************************************************** */

void tr_block_write(void *ptr, int32 size, int32 security_code)
{
  int32 ii;
  ev_block_array block = (ev_block_array)ptr;

  RTTS_TRACE2(TR_BLOCK_WRITE,"tr_block_write(0x%08x,%d)",ptr,size);

  int NumElems = size / sizeof(ev_block_struct_t);
  for (ii = 0; ii < NumElems; ii++)
    if (block[ii].f_value != TR_NO_FLOAT)		/* if floating point value */
      {
        TR_DEBUG3(TR_BLOCK_WRITE,BIT_1,0,"tr_write_float(%s,%d,%g)",reg_info[block[ii].reg_name].name,block[ii].pin_def,block[ii].f_value);
        tr_write_float(block[ii].reg_name,block[ii].pin_def,block[ii].f_value,security_code);
      } 
    else
      {
        TR_DEBUG3(TR_BLOCK_WRITE,BIT_1,0,"tr_write_int(%s,%d,0x%X)",reg_info[block[ii].reg_name].name,block[ii].pin_def,block[ii].i_value);
        tr_write_int(block[ii].reg_name,block[ii].pin_def,block[ii].i_value,security_code);
      }

  RTTS_TRACE0(TR_BLOCK_WRITE,"tr_block_write complete");
}


#ifdef NGM
/* ***************************************************************************** */
/* NGM RTTS */
/* ***************************************************************************** */
void tr_block_write()
{
  TR_DEBUG0(TR_BLOCK_WRITE,BIT_0,0,"tr_block_write(0x%X)");

  TR_DEBUG0(TR_BLOCK_WRITE,BIT_0,0,"tr_block_write complete");
}
#endif		/* ifdef NGM */



