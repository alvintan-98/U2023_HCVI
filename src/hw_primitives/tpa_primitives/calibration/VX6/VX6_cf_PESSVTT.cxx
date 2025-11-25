/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: cf_PESSVTT.cxx

	Created: Nat Greco     08-26-2003

	Purpose: Calibration handlers for PESSVTT register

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

int32 wr_cal_PESSVTT(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct;

  ct = ev_scal.GetLevels()->GetVtt(pin);

  return((int32)((value - ct->cal_data1) * ct->cal_data2));
}

/* ***************************************************************************** */

tr_float_t rd_cal_PESSVTT(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct;

  ct = ev_scal.GetLevels()->GetVtt(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PESSVTT(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PESSVTT, pin, cal_table, range);
  return(0);
}
