/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: ev_tester_start.cxx

    Created:  Mark Deome,  Date 5-13-90

    Purpose: RTTS routine for tr_tester_start, ev_dut_connections,
		and ev_dps_connections. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
        06-21-95  vas  Added write of cxt->init_hw_block
        12-20-96  vas  Revised for Delta NT (SPR LTXtr08407)
        07-17-97  vas  Revised for Delta NT (SPR LTXtr12059)
        07-25-97  vas  Removed obsolete RTTSs (SPR LTXtr12059)
	06-17-98  vas  Deleted obsolete cxt->init_hw_block (SPR LTXsj21499)

   ***************************************************************************** */
#include <tpa_context.h>
#include "rtts_stubs.h"
#include "utility_macros.h"

/* ***************************************************************************** */
/* ***************************************************************************** */
void tr_tester_start(int32 state)
{

  RTTS_TRACE1(TR_TESTER_START,"tr_tester_start(%d)", state);

  if (state == CONN)
    {
      if (cxt->init_dma_block != NULL)			/* if tester_start dma block is installed */
        tr_block_write(cxt->init_dma_block, cxt->init_dma_size * sizeof(ev_block_struct_t), TR_SECURITY_CODE);
    }

  if (state == DISCONN)
    {
      if (EV_ValidGroup(cxt->init_dcl_pins)) /* if valid DCL relay group */
          {
 	    tr_write_b(FAFMTMD,cxt->init_dcl_pins,0xA00);      // set to drive LOW / OFF
	    tr_write_b(PEPINFUN, cxt->init_dcl_pins, 0x8);  // normal
          }
    }

  RTTS_TRACE0(TR_TESTER_START,"tr_tester_start complete");
}

