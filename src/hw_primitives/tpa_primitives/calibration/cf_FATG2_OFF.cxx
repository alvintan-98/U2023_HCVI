/***************************************************************************
	Copyright (C) LTX 1997. All rights reserved.

	Module: cf_FATG2_OFF.cxx

	Created: Michael P. Bruno

	Purpose: Calibration handlers for FATG2 EV_OFF event

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:
        10-31-97 -mpb- Created.
        03/02/98 -mpb- Revised to use real cal factors.

 ***************************************************************************/
#if !defined(TR_TYPEDEFS)
#endif

#if !defined(TESTER_CONFIG_H)
#endif

#if !defined(STANDARD_CAL_H)
#endif

#if !defined(TPA_CONTEXT_H)
#include <tpa_context.h>
#endif

#if !defined(__EV_BFT_H__)
#endif

extern int32 evGetSSRealDriveChannel(int32 channel, int32 marker);	/* defined in cf_FATG1_H.cxx */

/* ***************************************************************************** */

int32 wr_cal_FATG2_OFF (reg_names,  int32 pin, tr_float_t value, int32 /*eventnum*/)
{
   tr_float_t offset = cxt -> CurrentFocusCal -> Get(pin, EVc_BFT_T2, EVc_DRIVE_OFF_DATA);

   if (offset == TR_NO_FLOAT)
      offset = ev_scal.GetTiming () -> GetT2Cal(pin, EVc_DRIVE_OFF_DATA);

   int32 binary_val = (int32) ((value - offset) * ev_conf.GetMarkerMulti ());

   return binary_val;
}

/* ***************************************************************************** */

tr_float_t rd_cal_FATG2_OFF (reg_names, int32 pin, int32 value, int32 /*eventnum*/)
{
   tr_float_t offset = cxt -> CurrentFocusCal -> Get(pin, EVc_BFT_T2, EVc_DRIVE_OFF_DATA);

   if (offset == TR_NO_FLOAT)
      //If offset is not valid, return standard cal value
      offset = ev_scal.GetTiming () -> GetT2Cal(pin, EVc_DRIVE_OFF_DATA);

   return (((tr_float_t) value / ev_conf.GetMarkerMulti ()) + offset);
}

/* ***************************************************************************** */

int32 ld_cal_FATG2_OFF (struct ev_cal_table_t * cal_table, int32 pin, int32 /*eventnum*/)
{
   /* Where eventnum = one of EVc_TimeCalDataIndex */
//   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_T2, EVc_DRIVE_OFF_DATAeventnum, cal_table -> cal_data1);
   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_T2, EVc_DRIVE_OFF_DATA, cal_table -> cal_data1);

   return (0);
}
