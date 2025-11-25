/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: cf_PEVTERM.cxx

	Created: Masatoshi Kanzaki 04/28/99

	Purpose: Calibration handlers for PEVTERM register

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

int32 wr_cal_PEVTERM(reg_names ,
#if 0
		     int32 pin, tr_float_t value,
#else
		     int32, tr_float_t,
#endif
		     int32 )
{
#if 0
  struct ev_cal_table_t *ct;

  ct = ev_scal.GetLevels()->GetVtermHi(pin);

  return((int32)((value - ct->cal_data1) * ct->cal_data2));

#else
  return(0);
#endif
}

/* ***************************************************************************** */

#if 0
tr_float_t rd_cal_PEVTERM(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct;

  ct = ev_scal.GetLevels()->GetVtermHi(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));
}
#else
tr_float_t rd_cal_PEVTERM(reg_names, int32, int32, int32 )
{
  return 0;
}
#endif

/* ***************************************************************************** */

#if 0
int32 ld_cal_PEVTERM(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEVTERM, pin, cal_table, range);
  return 0;
}
#else
int32 ld_cal_PEVTERM(struct ev_cal_table_t *, int32, int32)
{
  return 0;
}
#endif
