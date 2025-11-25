/***************************************************************************
	Copyright (C) LTX 1997. All rights reserved.

	Module: cf_FATG1_H.cxx

	Created: Michael P. Bruno

	Purpose: Calibration handlers for FATG1 EV_HIGH event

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


/* ***************************************************************************** */

int32 evGetSSRealDriveChannel(int32 channel, int32)
{
    int32 channel_used = channel;
    return channel_used;
}

/* ***************************************************************************** */

int32 wr_cal_FATG1_H (reg_names,  int32 pin, tr_float_t value, int32 /*eventnum*/)
{
   tr_float_t offset = cxt -> CurrentFocusCal -> Get(pin, EVc_BFT_T1, EVc_DRIVE_RISE_DATA);

   if (offset == TR_NO_FLOAT)
   {
      //If offset is not valid, return standard cal value
      offset = ev_scal.GetTiming () -> GetT1Cal(pin, EVc_DRIVE_RISE_DATA);
      RTTS_TRACE2(EV_CAL_DEBUG, "FATG1 FOCUS cal value (DRIVE_RISE) for pin %d is NULL,  STD cal = %g", pin, offset);
   }
   else
     RTTS_TRACE2(EV_CAL_DEBUG, "FATG1 FOCUS cal offset (DRIVE_RISE) for pin %d is %g", pin, offset);

   int32 binary_val = (int32) ((value - offset) * ev_conf.GetMarkerMulti ());
   RTTS_TRACE3(EV_CAL_DEBUG, "FATG1 binary value (DRIVE_RISE) for pin %d is 0x%X for an input value of %g", pin, binary_val, value);

   return binary_val;
}

/* ***************************************************************************** */

tr_float_t rd_cal_FATG1_H (reg_names, int32 pin, int32 value, int32 /*eventnum*/)
{
   tr_float_t offset = cxt -> CurrentFocusCal -> Get(pin, EVc_BFT_T1, EVc_DRIVE_RISE_DATA);

   if (offset == TR_NO_FLOAT)
   {
      offset = ev_scal.GetTiming () -> GetT1Cal(pin, EVc_DRIVE_RISE_DATA);
      RTTS_TRACE2(EV_CAL_DEBUG, "FATG1 FOCUS cal value (DRIVE_RISE) for pin %d is NULL,  STD cal = %g", pin, offset);
   }

   RTTS_TRACE3(EV_CAL_DEBUG, "FATG1 float read value (DRIVE_RISE) for pin %d is %g for an input value of 0x%X", pin, ((tr_float_t) value / ev_conf.GetMarkerMulti()) + offset, value);
   return (((tr_float_t) value / ev_conf.GetMarkerMulti ()) + offset);
}

/* ***************************************************************************** */

int32 ld_cal_FATG1_H (struct ev_cal_table_t * cal_table, int32 pin, int32 /*eventnum*/)
{
   /* Where eventnum = one of EVc_TimeCalDataIndex */
//   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_T1, eventnum, cal_table -> cal_data1);
   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_T1, EVc_DRIVE_RISE_DATA, cal_table -> cal_data1);

   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_FATG1_H_ON (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    return (wr_cal_FATG1_H (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_FATG1_H_ON (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    return (rd_cal_FATG1_H (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_FATG1_H_ON (struct ev_cal_table_t * /* cal_table */, int32 /* pin */, int32 /* eventnum */)
{
    // Not needed, as it uses ld_cal_FATG1_H () abd/or ld_cal_FATG1_ON_H () instead
    return 0;
}

/* ***************************************************************************** */
