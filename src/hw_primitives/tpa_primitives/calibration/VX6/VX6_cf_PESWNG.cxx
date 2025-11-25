/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: cf_PESWNG.cxx

	Created: Nat Greco     08-07-2003

	Purpose: Calibration handlers for PESWNG register

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:

 ***************************************************************************/
#include "tr_typedefs.h"
#include "reg_arrays.h"
#include "tester_config.h"
#include "standard_cal.h"
#include "tpa.h"
#include "primitives.h"
#include "reg_exceptions.h"

#include <math.h>

/* ***************************************************************************** */

int32 wr_cal_PESWNG(reg_names , int32 pin, tr_float_t value, int32 )
{
   struct ev_cal_table_t *ct;
   ct = ev_scal.GetLevels()->GetLVS(pin);
//   int32 offs = 0xc0 + (abs(PESWNG - 0x5800)*0x180);
   int32 val = 0;   
   val = (int32)((value - ct->cal_data1) * ct->cal_data2);
   int32 offs = 0x100 - (int32)(abs(val - 0x5800)*(float)0x180/(float)0x5800);

   return( val + offs );
}

/* ***************************************************************************** */

tr_float_t rd_cal_PESWNG(reg_names reg, int32 pin, int32 value, int32 )
{
   struct ev_cal_table_t *ct;
   ct = ev_scal.GetLevels()->GetLVS(pin);

   int32 offs = (int32)(abs(value - 0x5800)*((float)0x180/(float)0x5800)) - 0x100;   

   return(((value + offs) / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PESWNG(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
   ev_scal.GetLevels()->LoadCell(PESWNG, pin, cal_table, range);
   return(0);
}



