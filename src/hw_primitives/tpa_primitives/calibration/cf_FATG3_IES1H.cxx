/***************************************************************************
	Copyright (C) LTX 2003. All rights reserved.

	Module: cf_FATG3_IES1H.cxx

	Created: Michael P. Bruno

	Purpose: Calibration handlers for FATG3 EV_IES1_HIGH event

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:
        2003-06-11 -mpb- Created.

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

#if !defined(EVX_TYPES_HXX)
#endif

/* ***************************************************************************** */

int32 wr_cal_FATG3_IES1H (reg_names,  int32 pin, tr_float_t value, int32 /*eventnum*/)
{
   tr_float_t offset = cxt -> CurrentFocusCal -> Get(pin, EVc_BFT_CT3, EVc_COMP_ES1_HIGHI_DATA);

   if (offset == TR_NO_FLOAT)
      offset = ev_scal.GetTiming () -> GetCT3Cal(pin, EVc_COMP_ES1_HIGHI_DATA);

   int32 binary_val = (int32) ((value - offset) * ev_conf.GetMarkerMulti ());


   return binary_val;
}

/* ***************************************************************************** */

tr_float_t rd_cal_FATG3_IES1H (reg_names, int32 pin, int32 value, int32 /*eventnum*/)
{
   tr_float_t offset = cxt -> CurrentFocusCal -> Get(pin, EVc_BFT_CT3, EVc_COMP_ES1_HIGHI_DATA);

   if (offset == TR_NO_FLOAT)
      offset = ev_scal.GetTiming () -> GetCT3Cal(pin, EVc_COMP_ES1_HIGHI_DATA);


   return (((tr_float_t) value / ev_conf.GetMarkerMulti ()) + offset);
}

/* ***************************************************************************** */

int32 ld_cal_FATG3_IES1H (struct ev_cal_table_t * cal_table, int32 pin, int32 /*eventnum*/)
{
   /* Where eventnum = one of EVc_TimeCalDataIndex */
//   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_CT1, eventnum, cal_table -> cal_data1);
   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_CT3, EVc_COMP_ES1_HIGHI_DATA, cal_table -> cal_data1);

   return (0);
}
