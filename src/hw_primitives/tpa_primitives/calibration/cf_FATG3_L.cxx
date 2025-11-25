/***************************************************************************
	Copyright (C) LTX 1997. All rights reserved.

	Module: cf_FATG3_L.cxx

	Created: Michael P. Bruno

	Purpose: Calibration handlers for FATG3 EV_LOW event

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

int32 wr_cal_FATG3_L (reg_names,  int32 pin, tr_float_t value, int32 /*eventnum*/)
{
   tr_float_t offset = cxt -> CurrentFocusCal -> Get(pin, EVc_BFT_T3, EVc_DRIVE_FALL_DATA);

   if (offset == TR_NO_FLOAT)
      offset = ev_scal.GetTiming () -> GetT3Cal(pin, EVc_DRIVE_FALL_DATA);

   int32 binary_val = (int32) ((value - offset) * ev_conf.GetMarkerMulti ());

   return binary_val;
}

/* ***************************************************************************** */

tr_float_t rd_cal_FATG3_L (reg_names, int32 pin, int32 value, int32 /*eventnum*/)
{
   tr_float_t offset = cxt -> CurrentFocusCal -> Get(pin, EVc_BFT_T3, EVc_DRIVE_FALL_DATA);

   if (offset == TR_NO_FLOAT)
      //If offset is not valid, return standard cal value
      offset = ev_scal.GetTiming () -> GetT3Cal(pin, EVc_DRIVE_FALL_DATA);

   return (((tr_float_t) value / ev_conf.GetMarkerMulti ()) + offset);
}

/* ***************************************************************************** */

int32 ld_cal_FATG3_L (struct ev_cal_table_t * cal_table, int32 pin, int32 /*eventnum*/)
{
   /* Where eventnum = one of EVc_TimeCalDataIndex */
//   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_T3, eventnum, cal_table -> cal_data1);
   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_T3, EVc_DRIVE_FALL_DATA, cal_table -> cal_data1);

   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_FATG3_L_ON (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    return (wr_cal_FATG3_L (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_FATG3_L_ON (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    return (rd_cal_FATG3_L (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_FATG3_L_ON (struct ev_cal_table_t * /* cal_table */, int32 /* pin */, int32 /* eventnum */)
{
    // Not needed, as it uses ld_cal_FATG3_L () and/or ld_cal_FATG3_ON_L () instead
    return 0;
}

/* ***************************************************************************** */
