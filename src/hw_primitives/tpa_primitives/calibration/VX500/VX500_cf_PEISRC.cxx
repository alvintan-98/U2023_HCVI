/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: cf_PEISRC.cxx

	Created: Will Creek     09-28-93

	Purpose: Calibration handlers for PEISRC register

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

int32 wr_cal_PEISRC(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
  struct ev_cal_table_t *ct;

#if defined(VX4)
  int32 lr = ev_conf.GetLoadRange (pin);
  if ((lr == 0) && (value <= 25e-6))
    return 0;
  ct = (lr) ? ev_scal.GetLevels()->GetIolHi (pin) : ev_scal.GetLevels()->GetIolLo (pin);
#else
  ct = (ev_conf.GetLoadRange (pin)) ? ev_scal.GetLevels()->GetIolHi (pin) : ev_scal.GetLevels()->GetIolLo (pin);
#endif

  int32 int_data = (int32)((value - ct->cal_data1) * ct->cal_data2);

  
  if (int_data < 0)
     int_data = 0;

  return(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEISRC(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
  struct ev_cal_table_t *ct;

#if defined(VX4)
  if (value == 0)
    return 0.0;
#endif
  ct = (ev_conf.GetLoadRange (pin)) ? ev_scal.GetLevels()->GetIolHi (pin) : ev_scal.GetLevels()->GetIolLo (pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEISRC(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEISRC, pin, cal_table, range);
  return(0);
}
