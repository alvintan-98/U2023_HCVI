/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: FX1_cf_PEISNK.cxx

	Created: Rajshri Kumar

	Purpose: Calibration handlers for PEISNK register, based on VX250_cf_PEISNK

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:

 ***************************************************************************/
#include "standard_cal.h"

#include <math.h>

/* ***************************************************************************** */

int32 wr_cal_PEISNK(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
  struct ev_cal_table_t *ct;

  ct = ev_scal.GetLevels()->GetIoh (pin);

  int32 int_data = (int32)((value - ct->cal_data1) * ct->cal_data2);

  if (int_data < 0)
    int_data = 0;
  
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEISNK(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
  struct ev_cal_table_t *ct;

  ct = ev_scal.GetLevels()->GetIoh (pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin)/ ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEISNK(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEISNK, pin, cal_table, range);
  return(0);
}
