/* *****************************************************************************
    Copyright (C) LTX 1991.  All rights reserved.      

    File: 

    Created:  Mark Deome,  Date 8-13-91

    Purpose: RTTS routine for ev_get_markers. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
     1-25-95  vas  Revised to use EV_ALLPIN_WRITE macro
    06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
    02-07-05  nmr  This interface should not be used for VX6 as it has 4 dedicated
                   Drive and 4 dedicated Compare markers. If needed for VX6, the
                   interface needs to be changed. (At present disabled for VX6)

   ***************************************************************************** */
#include "rtts_stubs.h"
#include "reg_exceptions.h"

int32 ev_get_markers(tr_tpa_number , int32 pin_def, int32 time_set, tr_float_t *dt1, tr_float_t *dt2, tr_float_t *dt3, tr_float_t *dt4, tr_float_t *ct1, tr_float_t *ct2)

/* ***************************************************************************** */
/* Micromaster/DS RTTS */
/* ***************************************************************************** */
{

  RTTS_TRACE8(EV_GET_MARKERS,"ev_get_markers(%d, %d, %X, %X, %X, %X, %X, %X)",
		pin_def, time_set, dt1, dt2, dt3, dt4, ct1, ct2);


  RTTS_TRACE0(EV_GET_MARKERS,"ev_get_markers complete");
  return(TRUE);
}


#ifdef NGM
/* ***************************************************************************** */
/* NGM RTTS */
/* ***************************************************************************** */
void ev_get_markers()
{
  RTTS_TRACE0(EV_GET_MARKERS,"ev_get_markers()");

  RTTS_TRACE0(EV_GET_MARKERS,"ev_get_markers complete");
}

#endif		/* ifdef NGM */
