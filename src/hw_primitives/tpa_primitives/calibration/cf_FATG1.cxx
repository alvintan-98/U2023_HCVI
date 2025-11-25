/***************************************************************************
	Copyright (C) LTX 1997. All rights reserved.

	Module: cf_FATG1.cxx

	Created: Michael P. Bruno

	Purpose: Calibration handlers for FATG1

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:
        NOTE:  This exception will NOT use any cal factor.

	History:
        09-29-97 -mpb- Created.
        03/02/98 -mpb- Revised to use only default offset.

 ***************************************************************************/
#if !defined(TR_TYPEDEFS)
#endif

#if !defined(TESTER_CONFIG_H)
#endif

#if !defined(STANDARD_CAL_H)
#include <standard_cal.h>
#endif

#if !defined(TPA_CONTEXT_H)
#endif

#if !defined(__EV_BFT_H__)
#endif

/* ***************************************************************************** */

int32 wr_cal_FATG1 (reg_names, int32 /*pin*/, tr_float_t value, int32)
{
   /* NOTE:  Need parameter checking here ?? */
   tr_float_t offset = ev_conf.GetMarkerLSB () / 2;

   int32 binary_val = (int32) ((value - offset) * ev_conf.GetMarkerMulti ());

   return binary_val;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_FATG1 (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_FATG1 (reg_names, int32 /*pin*/, int32 value, int32 /*eventnum*/)
{
   tr_float_t offset = ev_conf.GetMarkerLSB () / 2;

   return (((tr_float_t) value / ev_conf.GetMarkerMulti ()) + offset);
}

/* ***************************************************************************** */

int32 ld_cal_FATG1 (struct ev_cal_table_t * cal_table, int32 pin, int32 eventnum)
{
   /* Where eventnum = one of EVc_TimeCalDataIndex */
   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_T1, eventnum, cal_table -> cal_data1);
   return (0);
}


