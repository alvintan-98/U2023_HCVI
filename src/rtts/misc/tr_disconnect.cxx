/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: tr_disconnect.cxx

    Created:  Mark Deome,  Date 4-3-90

    Purpose: RTTS routine for tr_disconnect. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:   5-25-93  wrd  Added DS code; Removed NGM stub
               4-14-95  vas  Revised to use EV_ALLPIN_WRITE macro
               1-02-97  vas  Revised for Delta NT (SPR LTXtr08407)
      06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)

   ***************************************************************************** */
#include "rtts_stubs.h"
#include "tpa_context.h"
/********************************************************************************/
/* DS RTTS                                                                      */
/********************************************************************************/
void tr_disconnect(int32 pin_def, int32 relay_cntl, tr_float_t delay)
{

  int32 perel_word = 0;

  RTTS_TRACE3(TR_DISCONNECT,"tr_disconnect(%d, 0x%X, %f)", pin_def, relay_cntl, delay);
 // Add code here
  RTTS_TRACE0(TR_DISCONNECT,"tr_disconnect complete");

}









