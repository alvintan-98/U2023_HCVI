/***************************************************************************
	Copyright (C) LTX 1997. All rights reserved.

	Module: cf_FATG2_CW_F.cxx

	Created: Henk Zantman

	Purpose: Calibration handlers for FATG1 EV_CW_FLOAT event

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:
        03-23-2000 -hfz- Created.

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

int32 wr_cal_FATG2_CW_F (reg_names,  int32 pin, tr_float_t value, int32 )
{
   tr_float_t offset = cxt -> CurrentFocusCal -> Get(pin, EVc_BFT_CT2, EVc_COMP_CW_FLOAT_DATA);

   if (offset == TR_NO_FLOAT)
      offset = ev_scal.GetTiming () -> GetCT2Cal(pin, EVc_COMP_CW_FLOAT_DATA);

   int32 binary_val = (int32) ((value - offset) * ev_conf.GetMarkerMulti ());

   return binary_val;
}

/* ***************************************************************************** */

tr_float_t rd_cal_FATG2_CW_F (reg_names, int32 pin, int32 value, int32 )
{
   tr_float_t offset = cxt -> CurrentFocusCal -> Get(pin, EVc_BFT_CT2, EVc_COMP_CW_FLOAT_DATA);

   if (offset == TR_NO_FLOAT)
      offset = ev_scal.GetTiming () -> GetCT2Cal(pin, EVc_COMP_CW_FLOAT_DATA);

   return (((tr_float_t) value / ev_conf.GetMarkerMulti ()) + offset);
}

/* ***************************************************************************** */

int32 ld_cal_FATG2_CW_F (struct ev_cal_table_t * cal_table, int32 pin, int32 )
{
   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_CT2, EVc_COMP_CW_FLOAT_DATA, cal_table -> cal_data1);

   return (0);
}

/* ***************************************************************************** */
/* FATG2_CW calibration */

