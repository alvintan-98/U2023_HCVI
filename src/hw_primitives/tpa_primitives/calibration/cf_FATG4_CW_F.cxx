/***************************************************************************
	Copyright (C) LTX 1997. All rights reserved.

	Module: cf_FATG4_CW_F.cxx

	Created: Michael P. Bruno

	Purpose: Calibration handlers for FATG4 EV_CW_FLOAT event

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

#if !defined(EVX_TYPES_HXX)
#endif

/* ***************************************************************************** */

int32 wr_cal_FATG4_CW_F (reg_names,  int32 pin, tr_float_t value, int32 /*eventnum*/)
{
   tr_float_t offset = cxt -> CurrentFocusCal -> Get(pin, EVc_BFT_CT4, EVc_COMP_CW_FLOAT_DATA);

   if (offset == TR_NO_FLOAT)
      offset = ev_scal.GetTiming () -> GetCT4Cal(pin, EVc_COMP_CW_FLOAT_DATA);

   int32 binary_val = (int32) ((value - offset) * ev_conf.GetMarkerMulti ());


   return binary_val;
}

/* ***************************************************************************** */

tr_float_t rd_cal_FATG4_CW_F (reg_names, int32 pin, int32 value, int32 /*eventnum*/)
{
   tr_float_t offset = cxt -> CurrentFocusCal -> Get(pin, EVc_BFT_CT4, EVc_COMP_CW_FLOAT_DATA);

   if (offset == TR_NO_FLOAT)
      offset = ev_scal.GetTiming () -> GetCT4Cal(pin, EVc_COMP_CW_FLOAT_DATA);


   return (((tr_float_t) value / ev_conf.GetMarkerMulti ()) + offset);
}

/* ***************************************************************************** */

int32 ld_cal_FATG4_CW_F (struct ev_cal_table_t * cal_table, int32 pin, int32 /*eventnum*/)
{
   /* Where eventnum = one of EVc_TimeCalDataIndex */
//   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_CT2, eventnum, cal_table -> cal_data1);
   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_CT4, EVc_COMP_CW_FLOAT_DATA, cal_table -> cal_data1);

   return (0);
}

/* ***************************************************************************** */
/* FATG4_CW calibration */

